# ELPRO LIBERO CS · firmware 4.34

A reverse-engineering notebook for one STM32 temperature logger. Start with a function name, follow its Thumb instructions and compare the reconstruction with the original bytes in Ghidra.

**Snapshot** · Ghidra db.23 · ARM little-endian Cortex · 192 KiB FLASH · 905 functions · 46,454 instructions

> **Private research data.** The original FLASH and EEPROM captures contain device-specific information and may include shipment records and access-control data. The Ghidra archive also embeds FLASH. Keep this repository private. Review the archive and all generated files before redistributing them.

## Start here

| I want to… | Open |
|---|---|
| Browse assembly and pseudocode side by side | [Offline code browser](viewers/code.html) |
| Toggle LCD segments and inspect register bits | [LCD simulator](viewers/lcd.html) |
| Follow startup through the first application loop | [Architecture and memory map](docs/architecture.md) |
| Trace measurements into storage and PDF | [Measurements and reports](docs/measurements.md) |
| Understand STOP, USB and display behavior | [Device behavior](docs/behavior.md) |
| Continue analysis in Ghidra or rerun tests | [Reproduction guide](docs/reproduce.md) |
| Check evidence, corrections and unresolved questions | [Review and file index](docs/review.md) |

Download the repository or clone it locally. Open the two HTML files in a browser from disk. GitHub's file viewer shows their source. Both viewers work offline and require no connected logger.

```sh
git clone https://github.com/rumator/LIBERO_CS.git
cd LIBERO_CS
python tools/verify.py
```

## A first walkthrough

Search for `0802A370` in the code browser. This opens `app_init`. Follow `app_state_loop` at `0802A3F6`, then look at `state_stop` at `0802B108`. Compare the state changes with the [twelve traces](analysis/LIBERO_original_STOP.csv). For the report generator, searching `FUN_0801cf44` opens `pdf_prepare_report_context`.

```mermaid
flowchart LR
  A[Boot vectors] --> B[Clock and RAM setup]
  B --> C[Boot decision]
  C --> D[Application startup]
  D --> E[State loop]
  E --> F[Sampling and statistics]
  F --> G[Log pages]
  G --> H[PDF and virtual media]
  E --> H
  E --> I[LCD RAM]
```

The diagram shows subsystem relationships. The [listing](exports/LIBERO_listing.tsv) and [call review](analysis/LIBERO_call_review.csv) provide instruction-level evidence.

## What was verified

| Check | Result |
|---|---:|
| Instruction decoding compared with Capstone | 46,454 |
| Direct branch and call targets | 9,174 |
| PC-relative loads and address calculations emulated | 2,706 |
| Switch cases emulated | 377 across 18 tables |
| Decompiler results | 823 clean, 82 with warnings, 0 failures |
| FLASH regions with matching CRC | 4 of 4 |

Names, inferred types and comments reflect the analysis. The [C-like output](exports/LIBERO_live23_pseudo.c) is a decompiler transcript. It cannot be built as firmware. Hardware timing, physical LCD wiring and sensor accuracy remain outside the scope of these checks.

## Repository layout

- [inputs](inputs/) contains the two unmodified captures used for this analysis.
- [ghidra](ghidra/) holds the verified packed program and a read-only export script.
- [exports](exports/) preserves function boundaries, data, signatures, assembly, flow references and pseudocode.
- [analysis](analysis/) contains the evidence tables. CSV files use semicolons and a header. TSV exports have no header.
- [models](models/) contains the independent temperature calculation.
- [tests](tests/) and [tools](tools/) contain local checks and the emulator runner.
- [SHA256SUMS](SHA256SUMS) records the release files. The check covers the archive as a binary file.

The published snapshot consolidates earlier analysis passes. The backup includes both original binary inputs. Superseded project copies, experimental programming images and separately extracted shipment reports are excluded. No firmware licensing rights are asserted.
