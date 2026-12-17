# Reproducing the review

[Home](../README.md) · [Evidence index](review.md)

## Without hardware or memory dumps

Run from the repository root with Python 3.11 or newer. The optional viewer check uses Node.js.

```sh
python tools/verify.py
node tests/viewer.js
```

The first command verifies the tracked release payload against SHA-256, checks local documentation links and cross-checks the function index with the embedded viewer data. The Node test exercises filters, address searches and all 905 functions using a lightweight DOM stub. For layout inspection open the HTML files locally.

## Ghidra

1. Use Ghidra 12.1.4, the version used for this snapshot. Create a local non-shared project.
2. Import [the packed program](../ghidra/LIBERO_CS_V434_live23.gzf) through **File → Import File**. Open it in CodeBrowser. Keep an untouched copy before running additional analysis.
3. Verify `ARM:LE:32:Cortex`, default compiler, little-endian, base `08000000`. Press **G** and enter `0802A370`. Open the Decompiler window and compare it with the [listing](../exports/LIBERO_listing.tsv).
4. To export again, add the repository's `ghidra` folder to the Script Manager directories and run [Review23.java](../ghidra/Review23.java) under LIBERO. Choose an empty output folder. The script checks the FLASH digest and reads the open program. The portable directory chooser was added after the original export.
5. Compare the resulting files to [exports](../exports/). Remove the `LIBERO_` prefix when matching names. The published `LIBERO_live23_pseudo.c` corresponds to `pseudo.c`. Differences in line endings and decompiler versions may affect text comparisons.

The packed program preserves the verified db.23 database. Later review notes and corrections are in the English browser and evidence tables.

| TSV | Columns in order |
|---|---|
| functions | Entry, name, body bytes, decompiler status |
| listing | Address, instruction size, owner, instruction |
| calls | Site, owner, destination |
| data | Address, byte count, Ghidra type |
| meta | Entry, signature, signature source, no-return flag |

## Original-image tests

Install [the pinned dependencies](../requirements.txt) in a virtual environment. The default input directory is [inputs](../inputs/). Both original captures are included. An alternative directory can be passed explicitly. Without EEPROM the runner skips the STOP test. Keep additional captures outside Git.

```sh
python -m pip install -r requirements.txt
python tools/emulate.py
```

| Input | Size | SHA-256 |
|---|---:|---|
| flash-0x08.bin | 196608 | `d07a0346c046f3e053f263b88f0142416b8a6fdc77689bdce63cb2daacc2c0e5` |
| 0x0808.bin | 6144 | `c37bda76f941d5ff625a7571c6f06a60d53dec1753c3ec01c380f54a11a8c288` |

The runner checks input digests before copying images to a temporary directory. Each test starts in its own process. Generated CSV reports are compared with the checked-in evidence. The suite uses emulated RAM and peripherals and never opens a physical USB device. Run with assertions enabled.

The twelve checks cover startup, runtime helpers, kinetic temperature, calendar conversion, division, 64-bit comparisons, floating-point flags, unsigned conversions, LCD, log pages, full-image consistency and the original STOP scenarios. The STOP test contains twelve scenarios of its own.
