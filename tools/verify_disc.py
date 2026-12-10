"""Compare the retail ISO boot file with the local reference ELF."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess


def extract(tar, iso, name):
    return subprocess.run(
        [tar, "-xOf", str(iso), "--", name], check=True, capture_output=True, timeout=60,
    ).stdout


def boot_configuration(data):
    fields = {}
    for line in data.decode("ascii").splitlines():
        key, separator, value = line.partition("=")
        key = key.strip().upper()
        if separator and key in ("BOOT2", "VER", "VMODE"):
            if key in fields:
                raise ValueError(f"duplicate {key} in SYSTEM.CNF")
            fields[key] = value.strip()
    boot = re.fullmatch(r"cdrom0:\\([A-Z0-9][A-Z0-9_.-]*);1", fields.get("BOOT2", ""), re.I)
    if not boot:
        raise ValueError("SYSTEM.CNF does not name a root-level PS2 boot file")
    return boot[1], fields


def verify(iso, reference, system_cnf, tar):
    config = extract(tar, iso, "SYSTEM.CNF")
    entry, fields = boot_configuration(config)
    embedded = extract(tar, iso, entry)
    expected = reference.read_bytes()
    result = {
        "iso": iso.name, "iso_bytes": iso.stat().st_size,
        "boot_entry": entry, "boot_configuration": fields,
        "system_cnf_sha256": hashlib.sha256(config).hexdigest(),
        "boot_elf_bytes": len(embedded), "boot_elf_sha256": hashlib.sha256(embedded).hexdigest(),
        "reference_sha256": hashlib.sha256(expected).hexdigest(),
        "boot_elf_matches_reference": embedded == expected,
    }
    if system_cnf:
        result["system_cnf_matches_reference"] = config == system_cnf.read_bytes()
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("iso", type=Path)
    parser.add_argument("reference", type=Path)
    parser.add_argument("--system-cnf", type=Path)
    parser.add_argument("--tar", default="tar", help="path to ISO-capable bsdtar")
    args = parser.parse_args()
    try:
        result = verify(args.iso, args.reference, args.system_cnf, args.tar)
    except subprocess.CalledProcessError as error:
        parser.exit(2, f"error: {error.stderr.decode(errors='replace').strip()}\n")
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(2, f"error: {error}\n")
    print(json.dumps(result, indent=2))
    parser.exit(int(not (result["boot_elf_matches_reference"]
                         and result.get("system_cnf_matches_reference", True))))
