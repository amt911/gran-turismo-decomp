# The game on an ARM processor Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** the played program, compiled for Android on 64-bit ARM, runs its unit tests and three whole routes in an emulator on the PC and does what the PC's does.

**Architecture:** the Android compiler (NDK) makes static programs, which `qemu-aarch64` runs on the PC with Android's own C library inside and without an Android system. Only `gt_native` (no window, pictures in software) is needed. The thread change gets an ARM version; the PC keeps `ucontext`.

**Tech Stack:** NDK r30 (30.0.16248370), CMake + Ninja, qemu-user, FFmpeg 9.0.3, OpenSSL.

**Spec:** `docs/superpowers/specs/2027-01-01-android-design.md`, step 1.

## Global Constraints

- Android 10 (API 29), `arm64-v8a`; memory pages of 4 KB and of 16 KB.
- The PC's program does not change: the objects of `src/` are the same before and after, except where Task 2 finds a conversion without a defined result.
- The played form: `-DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF`.
- Nothing of the game, and no compiler, in git. Every download pinned with its SHA-256.
- Builds on the helper machines, never beside a verdict.

## Review Focus

- An exception thrown in a game thread and caught outside it: it arrives (ARM unwinds through our assembly). Task 1.
- A thread that keeps floating-point numbers across a turn: they are the same when it returns (ARM keeps `d8`-`d15`). Task 1.
- A page of 16 KB: the guard page below a stack is whole and the stack starts after it. Task 1.
- A number too large for an integer, or "not a number", turned into an integer. Task 2.
- A text byte over 127 compared with a negative number (`char` has no sign on ARM). Task 2.

---

### Task 1: The turn of a thread on ARM

**Files:** Create `host/platform/stack_switch.hpp`. Modify `host/platform/turns.cpp`. Test `host/tests/turns_test.cpp`.

**Interfaces:** Produces `gt::turns::Place` (where a stack goes on), `void prepare(Place &, char *low, std::size_t bytes, void (*begin)())`, `void change(Place &from, Place &to)`. With `ucontext` on the PC, in assembly when `__aarch64__`. `GT_TURNS_UCONTEXT` forces the first.

- [x] Tests `floating_numbers_are_kept` (two threads, eight `double` each alive across 100 turns, each sums its own). It passes on the PC, and has to fail on ARM when the lines that keep `d8`-`d15` are taken out.
- [x] Move the `ucontext` calls behind `Place`; the page size comes from `sysconf`.
- [x] The ARM version: keep `x19`-`x30`, `sp`, `d8`-`d15`, `fpcr`; the first entry has `x29` and `x30` at 0 and says to the unwinder that there is nobody above.
- [x] `turns_tests` on the PC: all pass. Commit.

Done on 2027-01-02 in the emulator: `turns_tests` and `turns_tests placed` pass; without `d8`-`d15` the new test fails, without `x19` the program stops. Without the line for the
unwinder nothing fails, because the first function of a stack catches everything. No test of its own for the guard page: `depth` reads each stack from its low end, and faults there when
the page is larger than what was set apart; it needs a system with pages of 16 KB to say so.

### Task 2: The same arithmetic

**Files:** Modify `CMakeLists.txt`, the places found in `src/` and `include/`. Test `host/tests/arithmetic_test.cpp`.

- [x] Test: with `volatile` operands `a = 1 + 2^-12`, `a * a - (1 + 2^-11)` is `0.0f` (one rounding per operation; joined it would be `2^-24`); `static_cast<char>(0xFF) < 0`; `trunc_word` of `3e9f`, `-3e9f` and NaN is `0x7FFFFFFF`, `0x80000000`, `0x7FFFFFFF`.
- [x] `add_compile_options(-ffp-contract=off -fsigned-char)`, for ARM only. On the PC 2,667 of the 2,741 objects are the same with and without them, and 74 are not: without
  any joined operation, `-ffp-contract` still changes the order and the grouping in which clang writes the sums. The results are the same, but so that the PC's program does not change at all it does not get them.
- [x] Build the played form with `-fsanitize=float-cast-overflow` and play the routes. 587 conversions in 194 files have the check, and in eight routes (`race garage save_garage drift dirt dealer buy
  challenge`) none gets a number that does not fit; a small program with one that does is told, so the check works. It says nothing of the conversions that no route reaches.
- [x] So no function changes. ARM's own instruction gives the largest integer for a number that is too large, as the console's; `-fno-strict-float-cast-overflow` keeps clang from assuming that it
  never happens. Left different: "not a number" gives 0 on ARM and 0x7FFFFFFF on the console.

### Task 3: The Android compiler and its libraries

**Files:** Modify `tools/setup.sh` (`--with-android`), `.gitignore`. Create `tools/android_libraries.sh`, `config/android.sha256`.

**Interfaces:** Produces `tools/android/ndk` and `tools/android/arm64` (prefix, with `lib/pkgconfig`).

- [ ] `tools/setup.sh --with-android`: NDK r30 by SHA-256, then FFmpeg (the options of `tools/package/libraries.sh`) and OpenSSL's `libcrypto`, static. A second run does nothing.
- [ ] `cmake --preset`-like line in `docs/COMPILAR.md`: the NDK's toolchain file, `ANDROID_ABI=arm64-v8a`, `ANDROID_PLATFORM=android-29`, `-static`, `PKG_CONFIG_LIBDIR` of the prefix, `CMAKE_CROSSCOMPILING_EMULATOR=qemu-aarch64`.
- [ ] `gt_native` and the tests that need neither SDL2, Vulkan nor D-Bus build. Commit.

### Task 4: The unit tests on ARM

- [ ] `ctest` of that build in the emulator. Each failure is a fault of ours or has its cause written in `docs/FINDINGS.md`; a test that cannot be built for Android is listed there by name.
- [ ] Faults on purpose: without `d8`-`d15`, without `-ffp-contract=off`, without `-fsigned-char`: each one is detected by a test. Commit.

### Task 5: Whole routes

**Files:** Modify `tools/both_forms.sh` (`GT_FORMS_RUNNER=COMMAND`, put before the second program). Test `tools/tests/test_both_forms.py`.

- [ ] Test: with a false program and `GT_FORMS_RUNNER`, only the second one is started through it.
- [ ] `GT_FORMS_CHANGE=1 GT_FORMS_RUNNER=qemu-aarch64` with `race garage save_garage`, both with `-DGT_FRAME_PATTERN=ON`: the same calls to the system, turns, lists, sound, saved files and pictures. In the memory, each word that differs is an address of a stack, and it is shown.
- [ ] The three routes again with `GT_POINTER_BASE`.
- [ ] A fault on purpose (`-ffp-contract=fast`) is told apart.
- [ ] FINDINGS, FACTS, ROADMAP, `docs/COMPILAR.md`; the whole verification of the PC; PR.
