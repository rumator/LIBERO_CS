# Measurements, statistics and report generation

[Home](../README.md) · [Temperature model](../models/temperature.c) · [Numeric tests](../tests/kinetic_test.py)

## Numerical path

The independent model starts with an accumulated ADC reading at `0802BAA2`. Feeding a single 12-bit conversion into that model changes the scale. Sensor faults, alarms, ADC setup and physical calibration are separate concerns.

At `08022568` finite resistance is floored at approximately 0.01 Ω before taking its natural logarithm. With `L = ln(R)`, the reconstructed Steinhart–Hart expression is `1 / (A + B·L + C·L³)` in kelvin. Nine synthetic coefficient cases checked this calculation.

Mean kinetic temperature follows two stages in the observed implementation.

```text
R = 0.00831446
0801F190   sum += exp(-E / (R * (T - 0.05)))
0801F1F6   result = -E / (R * ln(sum / count)) + 0.05
```

With E = 83.1446, a single 273.15 K input returned 273.15 K. Four identical 298.15 K inputs returned 298.15 K. The sequence 265, 288, 300 and 311 K returned about 301.09123 K.

## Log page layout

| Relative offset | Bytes | Interpretation |
|---|---:|---|
| 00 | 4 | Magic AA55A501 |
| 04 | 4 | Sequence number |
| 08 | 4 | First sample time |
| 0C | 4 | Interval |
| 10 | 220 | 110 packed 16-bit samples |
| EC | 2 | Stored sample count |
| EE | 14 | Trailer and markers, two auxiliary readings still uncertain |
| FC | 4 | CRC of the preceding 252 bytes |

The total capacity is 24,200 samples. At ten minutes per sample the nominal duration is 168 days, 1 hour and 20 minutes. The original capture has four pages with valid CRCs and 216 all-zero pages. Treat an odd final sample separately because the writer packs pairs into words. Ring position and sample count are distinct.

The PDF plot path tests bit 13 separately and extracts the low **12 bits** with a left and right shift by 20 at `0801A5A2–0801A5A4`. An early estimate used a 13-bit mask. That estimate can incorrectly include bit 12. The independent mode 4 model computes `((word & 0x0FFF) / 10.0) - 273.2` in °C before display rounding. The unit converter at `0801E848` expects an already extracted value. Inspect status flags before converting a raw word. Exact rounding and all flag meanings remain open.

## Reconstructing the report

Start at `0801CF44` for report context, `0801B89C` for string emission and `0801D624` for stream handling. The tail has cross-reference metadata. Treating the report as a contiguous FLASH file would put its start in executable code. FAT data, templates and rendering callbacks explain why a simple slice fails.

Six plot callbacks at `0801A094–0801A0AB` are copied to the stack in the code at `08019EA2–08019EB8`. The plotter at `0801FA6A` uses them for axes and curve construction. At `0801F998`, a 20-byte point copy is followed by conditional clamping against context bounds at +4 and +8 when the first context word is 1. This copy length does not establish the size of the full working structure.

A FAT directory record spans 32 bytes. The attribute at offset 11 follows the 8.3 name. Including that byte in a filename was an earlier extraction error. The real PDF command string at `0802F090` also starts two bytes later than an early string scan suggested. The preceding bytes encode the return from `app_copy_ram_ranges`.
