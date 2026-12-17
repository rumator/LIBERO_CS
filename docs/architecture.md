# Architecture and memory map

[Home](../README.md) · [Memory intervals](../analysis/LIBERO_memory.csv) · [Function index](../exports/LIBERO_functions.tsv)

Addresses are hexadecimal CPU addresses unless an offset is explicitly stated. The FLASH image starts at `08000000`. To convert a FLASH address to an input file offset, subtract that base. A Thumb pointer stores bit zero set. The listing shows its even instruction address.

## FLASH

| Inclusive range | Role | Evidence |
|---|---|---|
| 08000000–08007FFF | Bootloader | CRC 643F5547 |
| 08008000–080082FF | Profile, first region | CRC 5807D96A |
| 08008300–08008CFF | Profile, second region | CRC 231A8719 |
| 08008D00–08008FFF | Zero-filled area | 768 bytes |
| 08009000–08016BFF | Measurement pages | 220 × 256 bytes |
| 08016C00–08017FFF | PDF tail and zero-filled space | Report metadata and EOF marker |
| 08018000–0802FFFF | Application | CRC 72265769 |

Each listed region CRC covers every word before the last word of that region. The algorithm loads little-endian 32-bit words, starts at `FFFFFFFF`, shifts left with polynomial `04C11DB7` and applies no final inversion. See [the implementation](../tests/pages.py).

## Startup

| Stage | Bootloader | Application |
|---|---|---|
| Vector base | 08000000 | 08018000 |
| Initial stack pointer | 20003AB8 | 20004BE8 |
| Reset handler | 080070F0 | 0802F220 |
| Clock and VTOR setup | 08006E4C | 0802EDA8 |
| Process stack setup | 080070D4 | 0802F1CC |
| Runtime start | 0800709C | 0802F194 |
| RAM initialization | 0800702C | 0802F0BC |
| Main entry | 08006A16 | 0802A370 |

Each reset entry loads two Thumb addresses. The second transfer is a tail branch. The process stack setup pushes `FEF5EDA5` twice. The [startup experiment](../tests/startup_test.py) filled RAM with a sentinel pattern before checking copies and zeroing byte by byte.

| Image | Copy source | Copy length | Destination | Zeroed range |
|---|---|---:|---|---|
| Boot | 08007130 | 0x270 | 20000000 | 20000270–200032B7 |
| App | 0802F2B0 | 0x174 | 20000000 | 20000174–200043E7 |

The boot copy includes code through `08007285`, literals and other initial data. At `08006564` the live transfer enters SRAM. The graph counts the SRAM destination and its FLASH source once. The application copy source is relative to the table word at `0802F168` plus `0x148`. Optional error-handler slots at `200032B0` and `200043E0` are initially zero. A later write could change them.

## EEPROM observations

The supplied EEPROM is 6,144 bytes with inferred base `08080000`. Offsets below refer to that separate image. They describe the captured unit.

| Offset | Observed content |
|---|---|
| 0200–02FF | V0.11 version field and numeric table |
| 0600–077F | V4.34 version, model, identity and dates |
| 0780–087F | Diagnostic marker, pairs of words and trailing fields |
| 0C00–0D7F | Operating record, timing, statistics, state and checksum |

Manufacturing metadata alone cannot establish calibration validity or remaining battery life. The exact MCU variant remains tentative. Peripheral naming follows the STM32L0 register layout. A loaded peripheral base in [the MMIO table](../analysis/LIBERO_mmio.csv) needs a subsequent memory access before it can establish a register read or write.

## Timing

The boot and application SysTick helpers at `08003AEE` and `08022BF4` divide core frequency by 1,000 and check the reload value against the 24-bit limit. This identifies the intended time base. Oscillator accuracy was not measured.
