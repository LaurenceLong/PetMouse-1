"""Rebuild the PM1 offline model. Run with Python 3.10 or later."""
# SPDX-License-Identifier: MIT
from base64 import b64encode
from hashlib import sha256
from pathlib import Path
import argparse
import json


def main():
    here = Path(__file__).resolve().parent
    root = here.parent
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--output", type=Path, default=root / "PM1-Model.html")
    ap.add_argument("--replace", action="store_true", help="replace the selected output")
    ap.add_argument("--check", action="store_true", help="compare the rebuild with the reference digest")
    args = ap.parse_args()
    with (here / "model.html.in").open("rb") as source:
        data = source.read()
    assets = [(b"@@SURFACE@@", ["board.png"]), (b"@@MESH@@", ["mesh-01.bin", "mesh-02.bin"])]
    target = json.loads((here / "assets.json").read_text(encoding="utf-8"))
    for marker, names in assets:
        if data.count(marker) != 1:
            raise SystemExit("Expected one " + marker.decode())
        parts = []
        for name in names:
            block = (here / name).read_bytes()
            if args.check and sha256(block).hexdigest() != target[name]:
                raise SystemExit("Asset checksum failed for " + name)
            parts.append(block)
        data = data.replace(marker, b64encode(b"".join(parts)))
    if args.check:
        if sha256(data).hexdigest() != target["release_sha256"]:
            raise SystemExit("Viewer differs from the release build")
        print("Offline model matches the release build")
        return
    if not (args.output.parent / "START.html").exists():
        data = data.replace(b'<a class="back" href="START.html">', b'<a class="back" href="README.md">')
        data = data.replace("← Collection".encode(), "← Readme".encode())
    with args.output.open("wb" if args.replace else "xb") as f:
        f.write(data)
    print("Open", args.output, "in a WebGL 2 browser")


if __name__ == "__main__":
    main()
