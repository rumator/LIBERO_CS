# Device behavior

[Home](../README.md) · [STOP traces](../analysis/LIBERO_original_STOP.csv) · [LCD simulator](../viewers/lcd.html)

## What happens after a measurement

The supplied EEPROM represents a completed measurement. Twelve simulated cases with the original FLASH and EEPROM all followed **STOP → PDF → STOP**. These included short, long, held and repeated button events, a reboot, repeated connections, bus reset and transport reset.

| Code | Observation |
|---|---|
| 0801E268, 0801E95C | Read the saved state after validating its record. |
| 0802B59C, 0802B108 | Restore state 4, substate 3. Event mask 0x11 permits the short event and USB attachment. |
| 080230E4, 0802AA44 | The mask filters the long event. Attachment takes priority. |
| 0802B1A4, 08022D64 | Attachment enters state 5, substate 3 and prepares PDF media. |
| 080202B8, 080203F8 | The captured profile presents 512-byte logical blocks with write protection. The configuration parser was not reached. |
| 0802AAB4 | Disconnect restores state 4. |

No supported path from that captured STOP state back to configuration was demonstrated. Behavior with a separately modified laboratory image cannot establish a capability of the original profile. The observed hardware experiment with an altered EEPROM reached CONF, recorded a new run and produced a report. A transient E012 was seen while a programmer was connected. Operation resumed after disconnection. The observations do not establish its cause or prove remaining battery life.

The model injects events and substitutes parts of USB, RTC, peripheral access, sample reading, diagnostics, CRC and PDF generation. It checks the emulated operating record and state after connection and removal. It cannot rule out every possible hardware event.

## Distinguishing reset paths

A brief BLDR indication precedes the boot decision. The application loads the BLDR constant at `08024FFC` and compares it at `08024FFE`. The bootloader compares RSET at `0800549C`. Both classifications depend on session state. The existence of these tags does not imply access from PDF media.

The system reset helpers at `08001436`, `08006A04` and `08025C46` wrote SYSRESETREQ in emulation. USB peripheral deinitialization, bus reset and MSC transport reset affect narrower layers. None of those tests demonstrated profile initialization.

## USB structure

The USB controller base is `40005C00`. PCD contexts begin at `20002CE0` and `20003890`. Each has eight IN entries from +0x28 and eight OUT entries from +0x108, with 28 bytes per entry. The device link is at +0x230 and the reverse link at +0x220.

The boot MSC buffer holds 512 bytes and the application buffer holds 2,048. Buffer capacity and advertised block size are separate fields. CBW/CSW offsets are +0x20C/+0x22C in boot and +0x80C/+0x82C in the application. See [46 callback entries](../analysis/LIBERO_usb_callbacks.csv).

## Display

The [LCD experiment](../tests/lcd.py) compares both images over 256 character inputs and four digit positions. Search `0802412C` for glyphs, `08024588` for numbers, `08024640` for symbols and `08024794` for refresh. D0 is the rightmost position. Text is left aligned and numbers are right aligned.

Symbols 6 and 7 share COM3.0 with COM2.0 or COM1.0. The inferred check and cross assignments come from call sites. COM3.14 is active during HardFault. The physical shape remains unknown. The fault display encodes 28 saved PC bits in groups of seven in G, C, D, E, F, A, B order from the right. Ordinary E-codes use text glyphs.

A profile ID such as C001, a CONF display and a particular reset route are separate observations. A configuration report and a measurement report also serve different purposes. The original interface distinguishes configuration protection from data access protection.
