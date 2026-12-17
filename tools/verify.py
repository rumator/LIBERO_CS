"""Check the release without a logger, Ghidra or external dependencies."""
from pathlib import Path
import hashlib, json, re, sys

if not __debug__:
    sys.exit("Run without -O")
root = Path(__file__).resolve().parents[1]
manifest = (root / "SHA256SUMS").read_text(encoding="utf-8").splitlines()
for line in manifest:
    digest, filename = line.split("  ", 1)
    data = (root / filename).read_bytes()
    assert hashlib.sha256(data).hexdigest() == digest, filename
    if filename.endswith(".md"):
        for link in re.findall(r"\]\(([^)]+)\)", data.decode("utf8")):
            if not link.startswith(("https://", "#")):
                assert ((root / filename).parent / link.split("#")[0]).exists(), link

html = (root / "viewers/code.html").read_text(encoding="utf8")
db = json.loads(html.split("const db=", 1)[1].split(", el=id=>", 1)[0])
index = (root / "exports/LIBERO_functions.tsv").read_text().splitlines()
assert len(index) == len(db) == 905
for row in index:
    entry, name, size, state = row.split("\t")
    assert db[entry][:3] == [name, size, state], name
assert sum(len(v[7].splitlines()) for v in db.values()) == 46454
print(f"Verified {len(manifest)} files, {len(index)} functions and 46454 instructions.")
