# Evidence and corrections

[Home](../README.md) · [Reproduce the checks](reproduce.md)

## Reading the evidence

The Ghidra export is the reference for function boundaries. Capstone provided a second decode of every defined instruction. Unicorn executed selected original instructions, including each table dispatch from its address calculation, and the runner compared the resulting PC, access size and slot. The tests do not execute every possible path through every function.

| Question | Evidence |
|---|---|
| What covers a FLASH byte? | [4,125 memory intervals](../analysis/LIBERO_memory.csv) and [defined data](../exports/LIBERO_data.tsv) |
| What did Ghidra decode? | [Instructions](../exports/LIBERO_listing.tsv), [function index](../exports/LIBERO_functions.tsv), [signatures](../exports/LIBERO_meta.tsv) |
| What is the decompiler's confidence signal? | [Status by function](../analysis/LIBERO_live23_audit.csv), [warning evidence](../analysis/LIBERO_warning_evidence.csv) |
| Which calls cross functions? | [Raw flow references](../exports/LIBERO_calls.tsv), [classified edges](../analysis/LIBERO_call_review.csv) |
| How are indirect targets inferred? | [Indirect sites](../analysis/LIBERO_indirect.csv), [switch entries](../analysis/LIBERO_switch.csv), [USB tables](../analysis/LIBERO_usb_callbacks.csv) |
| Can a vector lead here? | [Candidate paths](../analysis/LIBERO_paths.csv) and [local stack frames](../analysis/LIBERO_stack.csv) |
| What does a literal refer to? | [PC-relative references](../analysis/LIBERO_pc_refs.csv) and [peripheral constants](../analysis/LIBERO_mmio.csv) |
| Where can C obscure register semantics? | [Register notes](../analysis/LIBERO_registers.csv), [partial registers](../analysis/LIBERO_register_parts.csv), [flag branches](../analysis/LIBERO_float_branches.csv) |

## Reconciliation

- The final listing has **46,454** instructions. An earlier count missed the return at `0802F08E`. Defined instructions occupy 100,842 bytes and data occupies 94,858. The remaining 908 comprise 780 zero bytes, 124 bytes of NOP patterns and four isolated bytes.
- Of 2,706 PC-relative references, 2,451 load words and 255 calculate addresses. Fifteen address calculations refer to empty strings at `08006D74`, `0801C8C8`, `0801CF04`, `0801D7D4`, `0801DFB0` and `0802E78C`. The string tests establish the first NUL at each location. The map retains the original Ghidra classification.
- The listing contains 3,956 BL instructions and the flow export has 3,903 entries. They share 3,863 inter-function calls. A further 93 BL targets stay within their owner. The flow export adds 40 references from 39 other branch sites. The label “external BL” means outside the calling function.
- The indirect-site inventory includes 96 BLX, 20 BX through registers other than LR and 18 ADD-to-PC sites. BX at `08006564`, `080070F6` and `0802F226` transfers control onward. Stack analysis counts those separately from returns. The largest observed local frame is 376 bytes in `stats_update_zone_durations`. Interrupt nesting and full call-chain usage are separate questions.
- Candidate paths from vectors reach 902 functions. Three alternative entries lack a demonstrated path — `u64_to_f64`, `f32_trunc_u64_sat` and `f64_trunc_u64_sat`. A 424-byte match across the two images supports the interpretation of `08002E78` as two isolated instructions, without proving reachability.

## Decompiler pitfalls

The 82 functions with warnings account for 105 records at 103 instruction addresses. At `0800319E` and `080257EC`, a signed division wrapper and the unsigned implementation share the same warning evidence. The instruction belongs to the unsigned implementation.

For 32-bit division R0 holds the quotient and R1 the remainder. For 64-bit division those pairs are R1:R0 and R3:R2. The tests omit zero divisors and signed minimum divided by −1. A floating-point helper at `08023AA4` communicates through APSR. For finite x and y the subsequent BHI tests y > x. The instruction stream takes precedence over C expressions that lose these flags.

Thirty-five functions have `in_rN`, `extraout_rN` or `unaff_rN` references. Another filter identifies 32 functions with `in_register_*` fragments. The sets may overlap.

## Limits

The original source symbols, complete type information and hardware traces were unavailable. Recovered names are working interpretations. The verified image is one capture. A matching checksum establishes byte integrity under the selected algorithm, without establishing authenticity or calibration.
