"""One-off reset: drop generated sources and their manifest entries.

derive_trivial.py writes recovered source files either flat (older layout) or
under decomp/src/<translation unit>/ (current layout, one function per file).
This removes both layouts together with the manifest entries that point at
them, so the generator can be re-run from a clean state. Handwritten
recovered sources are never touched.
"""

import json
from pathlib import Path
import shutil

GENERATED_STEMS = [
    "c_area", "c_audience", "c_efc01", "c_effect", "c_effect_common",
    "c_em_controller", "c_emnpc_core", "c_light", "c_motion_base",
    "c_screen_effect", "com_damage", "em01", "om07", "pl00", "pl_common",
]
GENERATED_FILES = [f"{stem}.cpp" for stem in GENERATED_STEMS]

source_dir = Path("decomp/src")
removed = 0
for name in GENERATED_FILES:
    path = source_dir / name
    if path.exists():
        path.unlink()
        removed += 1
for stem in GENERATED_STEMS:
    path = source_dir / stem
    if path.is_dir():
        shutil.rmtree(path)
        removed += 1


def is_generated(entry):
    parts = Path(entry["variants"][0]["source"]).parts
    return (len(parts) >= 3 and parts[0] == ".." and parts[1] == "src"
            and Path(parts[2]).stem in GENERATED_STEMS)


manifest_path = Path("decomp/config/retail-functions.json")
manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
before = len(manifest["functions"])
manifest["functions"] = [
    entry for entry in manifest["functions"] if not is_generated(entry)
]
manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"removed {removed} generated paths; manifest functions "
      f"{before} -> {len(manifest['functions'])}")
