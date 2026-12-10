"""One-off reset: drop the store-derived sources and their manifest entries.

derive_stores.py writes one recovered source file per store function under
decomp/src/<translation unit>/ and appends the matching manifest entries.
This removes both, plus the accumulated roots and methods files, so the
generator can be re-run from a clean state. Entries marked `handwritten` are
kept even when their source includes the emitted header. Handwritten recovered
sources and the layout-independent sources written by derive_trivial.py are
never touched otherwise, because they do not include
decomp/src/include/recovered_types.h.
"""

import json
from pathlib import Path
import shutil

manifest_path = Path("decomp/config/retail-functions.json")
manifest = json.loads(manifest_path.read_text(encoding="utf-8"))


def uses_emitted_header(entry):
    return any("../src/include/recovered_types.h" in variant.get("inputs", [])
               for variant in entry["variants"])


kept = []
removed_files = set()
removed_entries = []
for entry in manifest["functions"]:
    if uses_emitted_header(entry) and not entry.get("handwritten"):
        removed_files.add(entry["variants"][0]["source"])
        removed_entries.append({"address": entry["address"],
                                "size": entry["size"],
                                "symbol": entry["symbol"]})
    else:
        kept.append(entry)
manifest["functions"] = kept
manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

# Keep the removed ranges so a later generator run can prove it re-derived all
# of them: a regression that makes a previously verified function underivable
# must show up as a loss instead of quietly shrinking the manifest.
backup = Path("decomp/build/removed-store-entries.json")
backup.parent.mkdir(parents=True, exist_ok=True)
ledger = Path("decomp/build/retail-functions.results.json")
exact = set()
if ledger.exists():
    try:
        state = json.loads(ledger.read_text(encoding="utf-8"))
        exact = {entry["id"] for entry in state.get("functions", [])
                 if (entry.get("best") or {}).get("match")}
    except (ValueError, KeyError, TypeError):
        exact = set()
for entry in removed_entries:
    identifier = f"{int(entry['address'], 0):#x}:{entry['size']}"
    entry["verified"] = identifier in exact
backup.write_text(json.dumps(removed_entries, indent=2) + "\n", encoding="utf-8")

deleted = 0
for source in sorted(removed_files):
    relative = Path(source).relative_to("../src")
    path = Path("decomp/src") / relative
    if path.exists():
        path.unlink()
        deleted += 1
        if path.parent != Path("decomp/src") and not any(path.parent.iterdir()):
            path.parent.rmdir()

for name in ("recovered-roots.json", "recovered-methods.json",
             "recovered-members.json"):
    path = Path("decomp/config") / name
    if path.exists():
        path.unlink()

print(f"removed {deleted} store sources; manifest functions now "
      f"{len(manifest['functions'])}")
