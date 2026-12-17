# Original memory captures

These are the byte-for-byte inputs for the private LIBERO CS 4.34 analysis. Preserve the original filenames when restoring the backup.

| File | Base address | Bytes | Use |
|---|---|---:|---|
| [flash-0x08.bin](flash-0x08.bin) | 0x08000000 | 196,608 | Original FLASH imported into Ghidra and used for instruction emulation |
| [0x0808.bin](0x0808.bin) | 0x08080000 | 6,144 | Separate EEPROM image used to check the captured operating state and STOP scenarios |

The EEPROM is a separate address range. Keep the two files separate. These images represent a used unit and may contain private data. They are archival inputs, not factory defaults.

Run `python tools/verify.py` from the repository root to check [SHA-256 digests](../SHA256SUMS). The [reproduction guide](../docs/reproduce.md) describes the optional emulation tests. The packed [Ghidra program](../ghidra/LIBERO_CS_V434_live23.gzf) preserves the analysis database.
