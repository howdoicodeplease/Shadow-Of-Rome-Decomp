"""Run a matching experiment on decomp.me's hosted compiler.

Creates a scratch with the given target assembly, source and compiler, compiles
it there, and reports the score plus the differing instructions. This is how a
compiler build that cannot be licensed locally (2.4 and the 3.0.1b* series) can
still be tested against retail code.
"""

import argparse
import json
import urllib.error
import urllib.request

BASE = "https://www.decomp.me/api"


def post(path, payload, token=None):
    request = urllib.request.Request(
        BASE + path, data=json.dumps(payload).encode(),
        headers={"Content-Type": "application/json",
                 **({"Authorization": f"Bearer {token}"} if token else {})},
        method="POST")
    with urllib.request.urlopen(request, timeout=120) as response:
        return json.load(response)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="mwcps2-2.4-001213")
    parser.add_argument("--flags", default="-O3")
    parser.add_argument("--target", required=True, help="file with target asm")
    parser.add_argument("--source", required=True, help="file with C/C++")
    parser.add_argument("--name", default="shadow-of-rome-probe")
    args = parser.parse_args()

    target = open(args.target, encoding="utf-8").read()
    source = open(args.source, encoding="utf-8").read()
    scratch = post("/scratch", {
        "platform": "ps2",
        "compiler": args.compiler,
        "compiler_flags": args.flags,
        "source_code": source,
        "target_asm": target,
        "name": args.name,
    })
    token = scratch["claim_token"]
    result = post(f"/scratch/{scratch['slug']}/compile", {}, token)
    diff = result["diff_output"]
    print(f"scratch https://www.decomp.me/scratch/{scratch['slug']}")
    print(f"compiler {args.compiler} {args.flags}")
    print(f"score {diff['current_score']} / {diff['max_score']}")
    for row in diff["rows"]:
        base = row.get("base") or {}
        current = row.get("current") or {}
        base_text = "".join(part.get("text", "") for part in base.get("text", []))
        cur = current.get("text")
        cur_text = ("".join(p.get("text", "") for p in cur)
                    if isinstance(cur, list) else "")
        if base_text.strip() != cur_text.strip():
            print(f"   {base_text.strip():28s} | {cur_text.strip()}")


if __name__ == "__main__":
    main()
