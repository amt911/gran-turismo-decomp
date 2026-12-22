# Plan: the synthetic gate compares functions that end in a throw (narrowed design)

Spec: `../specs/2026-12-21-synth-exceptions-design.md`, stage 2 plus the narrowed stage 1 (Decisions, 2026-12-22).

1. `GuestFrame::release()` and `throw_call()`: the throw is a tail call with the original's `ra`, the frame left in place
   (test: `host/tests/guest_call_test.cpp`).
2. `tools.eh_frames` writes `recomp/analysis/eh_rows.tsv`; `tools.decomp_gate` writes it before a gate
   (tests: `test_eh_frames.py`, `test_decomp_gate.py`).
3. `host/unwind_input.{hpp,cpp}`, pure: table, capture of what the unwinder reads, the verdict on two captures
   (test: `host/tests/unwind_input_test.cpp`).
4. `host/diff_harness.cpp`: synthetic mode hooks 0x08B758A4; `GT_SYNTH_UNWIND=off` installs no hook.
5. Weaker tier, counted apart: `[unwound] CASES EQUAL` child line, report line, `tools.decomp_gate` tier list.
6. Pilots 08B5A960/994/9C8/9FC, then 08B5AA30, then the other nine wrappers; sabotages (a)-(d); audits.
7. Dealer regression with and without the change; ctest; pytest; docs; push.
