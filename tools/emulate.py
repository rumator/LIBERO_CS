"""Run each firmware experiment in a fresh process with temporary input copies."""
from pathlib import Path
import tempfile, sys, subprocess, shutil, hashlib

if not __debug__:
    sys.exit("Run without -O so assertions are active")
root = Path(__file__).resolve().parents[1]
images = Path(sys.argv[1]) if len(sys.argv) > 1 else root / "inputs"
with tempfile.TemporaryDirectory() as tmp:
    for fn, digest in [
        ("flash-0x08.bin", "d07a0346c046f3e053f263b88f0142416b8a6fdc77689bdce63cb2daacc2c0e5"),
        ("0x0808.bin", "c37bda76f941d5ff625a7571c6f06a60d53dec1753c3ec01c380f54a11a8c288")
    ]:
        if fn == "0x0808.bin" and not (images / fn).exists():
            continue
        assert hashlib.sha256((images / fn).read_bytes()).hexdigest() == digest, fn
        shutil.copyfile(images / fn, Path(tmp) / fn)
    for name in "startup_test runtime_test kinetic_test calendar_test division compare64 flags unsigned_test lcd pages full_image stop".split():
        if name == "stop" and not (Path(tmp) / "0x0808.bin").exists():
            print("SKIP stop (original EEPROM absent)")
            continue
        result = subprocess.run([sys.executable, str(root / "tests" / (name + ".py"))], cwd=tmp, stdout=subprocess.PIPE)
        result.check_returncode()
        print("PASS", name)
    for report in Path(tmp).glob("LIBERO_*.csv"):
        assert report.read_text(encoding="utf-8-sig") == (root / "analysis" / report.name).read_text(encoding="utf-8-sig"), report.name
