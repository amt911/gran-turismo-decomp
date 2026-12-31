# FACTS — gran-turismo-decomp

This is the repo's **shared working memory between agents**: facts **verified against the binary, the
repo or the running system** that a fresh agent would otherwise spend time rediscovering. Read it when
you start, append to it when you finish (see
[Agent orchestration](agents/agent-orchestration.md#agent-orchestration--parallel-where-its-free-batched-where-its-yours)).

Not here: gotchas that are *not* deducible from the binary or the code — those go in
[`FINDINGS.md`](FINDINGS.md). Decisions go in `AGENTS.md` or a spec. A line without `verified:` is a
rumour; one fact per line, newest first inside its group. Addresses are **ELF vaddr (base 0)** unless
the line says otherwise.

## Dump identity

- ISO `Gran Turismo (v2.0) [UCES-01245].iso` — 1,177,026,560 bytes, SHA1
  `c84473375e3cd000d8f14c5905e6514389fd6a40`, MD5 `4dc1b4d42e5081616d46538c629f42cb`.
  *(verified: `sha1sum`/`md5sum`/`stat`, 2026-10-09)*
- Volume id `GRANTURSIMO` (sic), publisher `SONY COMPUTER ENTERTAINMENT INC.`, preparer `POLYPHONY DIGITAL
  INC.`, ISO dated 2009-09-09. *(verified: `isoinfo -d`, 2026-10-09)*
- `PARAM.SFO`: DISC_ID `UCES01245`, DISC_VERSION `2.00`, PSP_SYSTEM_VER `5.55`, TITLE `Gran Turismo`.
  *(verified: `strings PARAM.SFO`, 2026-10-09)*
- `UMD_DATA.BIN` = `UCES-01245|7E69EEB8732AE407|0001|G`. *(verified: `cat`, 2026-10-09)*
- Volume serial of EU 2.0 per Nenkai's hub is `274199722` (EU 1.0: `272909914`). Not yet checked
  against our `GT.VOL` header. *(source: <https://nenkai.github.io/gt-modding-hub/builds/gtpsp/>, 2026-10-09)*

## Disc layout

- `PSP_GAME/SYSDIR/EBOOT.BIN` 7,058,320 B — encrypted `~PSP`, module name `PDIAPP`, tag `0xD9160BF0`,
  devkit field `0x05050010`. *(verified: `xxd` header, 2026-10-09)*
- `PSP_GAME/SYSDIR/BOOT.BIN` 7,057,972 B — **all zero bytes**; size equals the decrypted ELF. Useless.
  *(verified: `tr -d '\0' | wc -c` = 0, 2026-10-09)*
- `PSP_GAME/USRDIR/GT.VOL` 1,053,487,104 B — game data volume (assets, Adhoc scripts). Out of scope for
  the code decomp; tool: Nenkai's GTPSPVolTools. *(verified: `isoinfo -l`, 2026-10-09)*
  Read by `tools/gtvol.py`: 21,211 files in 313 table pages, data from 0xBF000 to the volume's end with no gap;
  the key table sits at ELF vaddr 0x48EBC0 (runtime 0x08C92BC0) in v2.00. 9,674 files are TXS3 texture sets,
  4,187 models (MDL3), 837 car files, 79 course packs (PACL). *(verified: listed and decompressed every file, 2026-12-11)*
- `PSP_GAME/USRDIR/MODULE/LIBSUPPREACC.PRX` — plain (unencrypted) ELF, Sony lib, `.comment` =
  `GCC: (GNU) 4.0.4+allegrex-2.2.3-psp-2.8.2`. *(verified: `readelf -h`, `strings`, 2026-10-09)*
- `PSP_GAME/USRDIR/MODULE/LIBFONT.PRX`, `PSMF.PRX` — Sony libs with a `~SCE` wrapper; pspdecrypt answers
  "Unknown input file format!". Out of scope. *(verified: ran pspdecrypt, 2026-10-09)*
- `PSP_GAME/SYSDIR/UPDATE/` — firmware updater (`EBOOT.BIN` module `updater`, `DATA.BIN`). Out of scope.
  *(verified: `xxd`, 2026-10-09)*

## Decrypted EBOOT (`PDIAPP`)

- Decrypted ELF: 7,057,972 B, SHA1 `8746583fa8298f6447132988a01b236a8c5994b0`, produced by pspdecrypt
  `c156627db7634d395c380c0a9589130f603307fc` ("Decryption successful for tag D9160BF0 with type 2").
  *(verified: ran it, `sha1sum`, 2026-10-09)*
- ELF type `0xFFA0` (PSP relocatable PRX), machine MIPS, `e_flags 0x10a23001` = MIPS-II, Allegrex mach,
  EABI32, noreorder. Entry `0x10c`. *(verified: `readelf -h`, 2026-10-09)*
- **197 section headers survive, with names** (`.text`, `.rodata`, `.rodata.0001`…`.0027`, `.data`,
  `.bss`, `.bss.0001`…`.0104`, `.ctors`, `.dtors`, `.eh_frame`, `.gcc_except_table`, `.sceStub.text`,
  `.lib.stub`, `.rodata.sceNid`, …). **No `.symtab`** — stripped. *(verified: `readelf -S -W`, 2026-10-09)*
- Segment 0 (RWE): vaddr `0x0`, size `0x4d8488`. Segment 1 (RW): vaddr `0x4d8500`, filesz `0x4e9c`,
  memsz `0x9afac`. Segment 2: PRX relocations, `0x1db5b8` bytes (8 B per entry). *(verified: `readelf -l`, 2026-10-09)*
- `.text` vaddr `0x28`, size `0x4767b4` (4,679,604 B, 1,169,901 words). `.init` at `0x0`, `.fini` at
  `0x4767dc`. *(verified: `readelf -S`, 2026-10-09)*
- `.data` `0x4d8500` (+`0x4e9c`); `.bss` `0x4dd400` (+`0x92cfc`); `.sbss` size 0.
  *(verified: `readelf -S`, 2026-10-09)*
- `.comment` holds three compilers, merged (cannot be attributed per object from this section alone):
  `GCC: (GNU) 4.0.4+allegrex-2.2.3-psp-2.8.2`, `GCC: (GNU) 3.3.6+allegrex-2.2.2-psp-1.15.3.internal`,
  `GCC: (GNU) 3.3.6+allegrex-2.2.2-psp-1.14.0`. Section `.gcc_compiled_long32` present.
  *(verified: `readelf -p .comment`, 2026-10-09)*
- **No `$gp`-relative loads/stores anywhere in `.text`** → built with `-G0`; don't configure a small-data
  base. `sceModuleInfo.gp` field reads `0xce90` (raw, pre-relocation). *(verified: raw-opcode scan +
  rabbitizer scan, both 0 hits, 2026-10-09)*
- `sceModuleInfo` at `0x477530`: name `PDIAPP`, attr `0x0`, exports `0x477244–0x477254`, imports
  `0x47725c–0x47752c`. *(verified: parsed struct, 2026-10-09)*
- C++ with exceptions in part of the code: `.ctors` `0x538` B (334 entries), `.dtors` `0x1c0` B (112),
  `.eh_frame` 48 CIEs / **774 FDEs covering only `0x3233c` B (4.4 %) of `.text`**, first non-init FDE at
  `0x356960`. So `.eh_frame` is *not* a general source of function boundaries.
  *(verified: parsed `.eh_frame`, 2026-10-09)*
- Game-side RTTI is absent: the only typeinfo names are libstdc++/`__cxxabiv1` ones; no `_Z` mangled
  strings. *(verified: `strings | grep`, 2026-10-09)*
- `jr $ra` count in `.text`: 28,218 → order of magnitude ~20–28k functions. *(verified: rabbitizer
  1.16.2 scan, 2026-10-09)*
- **35,954 functions in `.text`** (4,679,600 B without padding), not the 22,902 of Ghidra's list: 13,053 are missing from it (485,256 B)
  and 445 have another size. 6,791 of the 28,218 `jr $ra` are outside the functions Ghidra listed; 7,928 of the missing ones start at
  an address that a relocated data word holds (virtual tables). *(verified: `tools.function_list` walks the code of every function,
  jump tables through the relocations, 2026-12-22)*
- VFPU: 2,164 instructions (0.18 % of `.text`); 1,645 of them in `0x300000–0x3fffff`, none past
  `0x400000`. Top ops `lv.q`, `lv.s`, `sv.q`, `mtv`, `vmov.q`. *(verified: rabbitizer `R4000ALLEGREX`
  scan, 2026-10-09)*
- Source-file names left in strings: `sgxsys.c`, `sgxbmg.c`, `sgxres.c`, `sgxsnd.c`, `sgxsndnote.c`,
  `sgxseq.c`, `sgxport.c`, `sgxvo.c`, `sgxconf.c`, `sgxpsp.c` (SGX sound lib), `MMenuGameObjectManager.cpp`,
  `adhoc_system.cpp`. *(verified: `strings`, 2026-10-09)*
- Imports: 36 libraries, 329 functions — e.g. `ThreadManForUser` 43, `sceSasCore` 27, `sceMpeg` 26,
  `sceUtility` 17, `IoFileMgrForUser` 15, `sceNetAdhoc` 14, `sceAtrac3plus` 14, `sceGe_user` 7.
  *(verified: parsed `.lib.stub`, 2026-10-09)*

## Compilers (search + tests, strategy decision input)

- decomp.me `psp-gcc-1.3.1` = `GCC 3.3.3+allegrex-2.2.1-psp-1.3.1`; `psp-gcc-1.7.1` =
  `GCC 3.3.3+allegrex-2.2.2-psp-1.7.1`; both i386 Linux ELF, need `/usr/lib32/ld-linux.so.2` (present).
  *(verified: `strings`, `.ident` of a `-S` compile, 2026-10-09)*
- Library code in GT matching those compilers' libs verbatim (longest relocation-free run ≥ 12 words):
  libgcc 6/126, libc 1/514, libm 0/192, libstdc++ 3/333, libsupc++ 3/131 (1.7.1; 1.3.1 alike). Hits lie
  in `0x35e7a0–0x374388` → SDK library region. *(verified: byte search script, 2026-10-09)*
- `func_0012207C` (11 words, counter clamp) **matches byte for byte** with psp-gcc 1.7.1 `-O2 -G0` and
  `-Os -G0`; not with `-O1`. *(verified: compile → psp-as 1.3.1 → word compare, 2026-10-09)*
- `func_00013DD0` (21 words, ring-buffer index) does **not** match with 1.7.1 or 1.3.1 at
  `-O1/-O2/-Os/-O3`: the game computes `i * 148` with `sll`/`addu`, both compilers emit `mult`; delay
  slots filled differently. *(verified: same harness, 2026-10-09)*
- Game code uses `bnel`/branch-likely, `movz`, `move` as `addu rd, rs, $zero`; `ll`/`sc` refcount loops
  exist at `0x257930`, `0x257a28`. *(verified: rabbitizer disassembly, 2026-10-09)*

## PSPRecomp (strategy B base)

- Commit `f6e7d415c7f447b934cc3865a31eb725f353d659` (2026-08-13), MIT. Framework `src/` + `include/`:
  5,855 lines. VCS profile host layer `profiles/vcs/host`: 30,810 lines (DX12 GPU backend). 226
  `register_hle(lib, nid, …)` entries. *(verified: clone + `wc` + parse, 2026-10-09)*
- **GT's imports with an HLE in PSPRecomp (framework + VCS host): 151/329.** Complete: `sceCtrl` 3/3,
  `sceGe_user` 7/7, `sceDisplay` 4/4, `InterruptManager` 3/3, `sceSuspendForUser` 1/1. Partial:
  `ThreadManForUser` 32/43, `sceMpeg` 22/26, `sceSasCore` 21/27, `sceAudio` 11/12, `IoFileMgrForUser`
  9/15, `sceAtrac3plus` 7/14, `sceUmdUser` 6/9, `SysMemUserForUser` 5/11, `UtilsForUser` 5/8,
  `sceUtility` 4/17, `sceRtc` 4/5, `ModuleMgrForUser` 3/9, `scePower` 2/4, `LoadExecForUser` 1/2,
  `sceWlanDrv` 1/2. None: `sceLibFont` 11, `scePsmf` 13, `sceMp3` 12, `scesupPreAcc` 8,
  `Kernel_Library` 6, `StdioForUser` 3, `sceUsb` 4, `scePspNpDrm_user` 2, `sceImpose` 1, `sceHprm` 1,
  and all networking: `sceNet` 2, `sceNetInet` 2, `sceNetApctl` 6, `sceNetAdhoc` 14, `sceNetAdhocctl`
  11, `sceNetAdhocMatching` 11. *(verified: GT `.lib.stub` NIDs × `register_hle` literals, 2026-10-09)*
- lcs-recomp (the LCS port on PSPRecomp) builds on Linux with Vulkan, SDL2, FFmpeg. *(verified: its
  README, 2026-10-09)*

## Phase 1 tooling (verified 2026-10-09)

- `tools/setup.sh --with-ghidra`: first run ~18 s (543 MB Ghidra zip, SHA256 checked), second run
  0.3 s with everything `up to date` / `cached`. *(verified: ran twice)*
- `.venv` was created with **Python 3.13.15** (uv's pick), not the system 3.14. *(verified: pytest header)*
- `.venv/bin/python -m tools.extract`: real dump → `extracted/EBOOT.elf` with SHA1 `8746583f…94b0`
  in ~2 s; second run 0.04 s (skip path). `GT.VOL` is not extracted. *(verified: ran twice)*
- pytest: 23 passed (incl. the real-dump test), tools coverage 89 %. *(verified: ran it)*
- `rea doctor --provider ghidra` with `GHIDRA_INSTALL_DIR=tools/ghidra/ghidra_12.1.3_PUBLIC` and
  `JAVA_HOME=/usr/lib/jvm/java-27-openjdk`: Ghidra 12.1.3 healthy, Java 27 accepted. *(verified: ran it)*
- **REA 6.2.0 cannot open the EBOOT**: `analyze` → `target_unavailable` "unsupported ELF
  architecture" in 7 ms, also with `e_type` patched to `EXEC`; `elfArchitecture()` in
  `dist/domain/binaryTarget.js` admits only `e_machine` 3/62/40/183. *(verified: ran it + read the source)*
- Ghidra 12.1.3 + ghidra-allegrex v21.4 headless on `extracted/EBOOT.elf`: loader **PSP Executable
  (ELF)**, language **`Allegrex:LE:32:default`**, image base `0x00000000`, **23,208 functions**,
  1,132,862 instructions, VFPU decoded (1,122 matches of `lv.`/`sv.`/`vmov`/`vadd`/`vmul`/`vscl`/`mtv`/
  `mfv`), `adhoc_system.cpp` string at `0x4aea78`, `.text` `0x28` size `0x4767b4`. Total analysis
  154 s; JVM inside the cgroup scope, ~1 GB RSS early in the run. *(verified: analyzeHeadless + `Phase1Probe.java`)*

## Runtime (PPSSPP 1.20.4, verified 2026-10-09)

- **`PDIAPP` load base = `0x08804000`**: "Loadable Segment Copied to 08804000, size 004d8488",
  `.text` at `08804028` (= vaddr `0x28` + base), "Module entry: 0880410c" (= vaddr `0x10c` + base);
  memory block `08804000–08d77500` tagged `ELF/PDIAPP`. So **runtime = ELF vaddr + 0x08804000**.
  *(verified: `PPSSPPHeadless "<iso>" -l --timeout=15 --graphics=software`)*
- In 15 s headless the game boots into MPEG playback (thousands of `sceMpegAvcDecode`/`sceMpegGetAtracAu`
  calls, 55 `scePsmf` calls), opens `disc0:/PSP_GAME/USRDIR/GT.VOL` 98 times, and logs **0 unimplemented
  syscalls**. The 8 `scesupPreAcc` imports start unresolved and are resolved when `LIBSUPPREACC.PRX`
  loads. *(verified: same log)*
- `PPSSPPHeadless` and `PPSSPPSDL` are in Arch's `ppsspp` package; headless takes the ISO directly.
  *(verified: `pacman -Ql ppsspp`, ran it)*
- The headless log with `-l` is ~900k lines for 15 s; write it to disk, never to a terminal, and
  `/tmp` here is a 16 GB **tmpfs (RAM)** — put big logs elsewhere or delete them. *(verified: `df -h /tmp`)*

## Recompiler on GT (Phase 2 exploration, verified 2026-10-09)

- PSPRecomp `f6e7d41` framework builds on Linux with clang + Ninja in ~8 s; `psprecomp_tests` pass.
  *(verified: cmake/ctest)*
- `psp_analyze extracted/EBOOT.elf report.json 0x08804000` (0.7 s): PRX recognised, module `PDIAPP`, gp
  `0x08CE9390`, entry `0x0880410C`, **243,383 relocations, 0 unsupported/invalid** (R_MIPS_32 40,852,
  R_MIPS_26 115,535, HI16 40,516, LO16 46,480), 41,212 function seeds, 882,937 code labels, 11,330
  indirect call sites, 30,834 "unsupported instruction occurrences". *(verified: ran it)*
- Upstream `psp_recomp --auto` never finishes on GT: endless emission (RSS → 5.7 GB in 10 min, nothing
  written). gdb backtrace: `emit_function_source` → `ostringstream` growth. *(verified: gdb)*
- **lcs-recomp `ab91e87`** carries the fixes (import-call `break`, `valid_units`, linear text rewrites):
  `psp_recomp --auto … 0x08804000` → 39 units, 257,198 registered blocks, 329 import wrappers, 117 MB
  of C++ in ~30 s, under the 6 GB cap. Its framework tests pass when built alone (`--target
  psprecomp_tests`); its default build also compiles the LCS profile and fails without
  `vulkan/vulkan.h`. *(verified: ran it)*
- GT's generated units still fail to compile: `static_assert(ScalarRegister < 144u)` with `188`, and
  `local_pc` undeclared in `jr` lowering. *(verified: clang -fsyntax-only on generated_unit_0038)*
- Installed: `vulkan-icd-loader`, `sdl2-compat`, `ffmpeg`, `glslang`, `shaderc`; **missing
  `vulkan-headers`**. *(verified: pacman -Q)*

## gt_native boot (Phase 2a, verified 2026-10-09)

- 30 s headless run: ~82,800 import calls; trace_compare matches **235** calls in order with PPSSPP,
  then `sceGeListEnQueue` (PPSSPP) vs `sceKernelDelayThread` (ours); later a null+8 load at guest pc
  `0x08ADB53C` (unit 0090). *(verified: gt_native --max-seconds 30 --trace, trace_compare)*
- PPSSPP timings GT depends on: `sceUtilityLoadModule` suspends the caller ~25,000 us (4/4 loads);
  `scePowerSetClockFrequency` ~150,000 us; a repeated `sceCtrlReadBufferPositive` waits for the next
  pad sample ("ctrl buffer waited"). *(verified: context-switch deltas in ppsspp.log)*
- GT executes `mfv $zero, 255` (VFPU sync idiom) and `vi2uc.q`; `ll`/`sc`, `madd`, `addi`, `mfic`/
  `mtic` all appear on the boot path. A memset uses a computed jump into an unrolled store run
  (`lui/addiu/subu/jr $at`, func at vaddr `0x332018`). *(verified: run stops + rabbitizer/Ghidra)*
- The C string/memory routines sit together at vaddr `0x331ED0..0x332220`: `0x331ED0` strchrnul-style
  search (returns the NUL, never NULL), `0x331F60` strlen, `0x331FD8` strcmp, `0x332018` memset,
  `0x332170` memcmp (no NUL test, so not strncmp). Runtime = vaddr + `0x08804000`.
  *(verified: Ghidra + llvm-objdump disassembly, 2026-10-10)*
- Of 1,427 untranslated VFPU sites in generated code, 885 decode as INVALID (data analysed as code);
  real gaps left: `lv/sv{l,r}.q` (39), `vcrs.t` (1), and 480 `vsbn.s` of unclear reality.
  *(verified: rabbitizer over rt.unsupported markers)*

- `GT_SCHED_LOG=1 build/gt_native ...` prints one `[sched] A -> B (uid->uid, reason) pc=` line per
  thread switch. Compared with PPSSPP: there, vblank waiters wake on a vblank event ("entered
  vblank", "vblank start waited") and `sceDisplaySetMode` switches threads ("display mode"); in our
  LCS-derived kernel those waits are timed delays, so PDI:00000004/5 resume in a different order and
  the first `sceGeListEnQueue` is not reached at call 235. *(verified: both logs, 2026-10-09)*

## Adhoc bridge — starting map (verified 2026-10-10)

- Strings: `HADHOC` (vaddr `0x493bf0`, also `0x493c9c`, `0x493d2c`, `0x49418c`), `HModule` (dozens,
  from `0x493bf8`), `pdistd` (`0x493d34`), `pdistd::MMusic` (`0x49419c`). `onAdHocMatching*` strings
  (`0x49543c`…) belong to Sony's network ad-hoc matching, not to the Adhoc script VM.
  *(verified: strings -t x on the ELF)*
- `pdistd::MMusic` is passed as an argument (a1) by `FUN_00005980` (vaddr `0x5980`, runtime
  `0x08809980`); `pdistd` by `FUN_000017f8` (`0x17f8`, runtime `0x088057f8`). Both sit at the very start
  of `.text`, where the static initializers listed in `.ctors` (334 entries) live — likely the native
  module/class registrations Adhoc scripts see. *(verified: Ghidra RefsTo.java)*
- **Native registration** (verified 2026-10-10): an initializer creates its module (e.g.
  `FUN_00265b3c(.., "MLocale")`) and registers each script-callable function with
  `FUN_00382fb0(module, "getLanguage", fn)` (42 callers); class methods use `FUN_00383108(class,
  "name", fn)` (96 callers, → `FUN_0038305c`); `FUN_00382e98(module, "name", value)` (67 callers)
  registers constants. Extracted with `tools/ghidra_scripts/AdhocNatives.java` (P-code constants):
  **1,329 registrations, 1,313 distinct functions** (e.g. `MOrganizer` 161, `MSpecDB` 86,
  `MRaceOperator` 58). They seed `config/symbol_addrs.txt` (`tools/adhoc_symbols.py`).
  *(verified: Ghidra decompilation of FUN_00239394 / FUN_00382fb0 / FUN_00383108)*
- Next step: decompile the small natives first (names known), cross-check names with OpenAdhoc.

## Environment (this machine)

- Ghidra `12.1.2` at `/opt/ghidra` (Arch `extra` has nothing newer). ghidra-allegrex v21.4 ships only a
  build for Ghidra `12.1.3`; v21.3 covers up to `12.1`. *(verified: `pacman -Si`, GitHub releases API, 2026-10-09)*
- REA MCP `rea-agents` 6.2.0 connected; Ghidra provider `not_configured` until `GHIDRA_INSTALL_DIR` is set
  (user-scope registration has empty `env`). *(verified: `binary_session`, `claude mcp get rea`, 2026-10-09)*
- Present: `7z`, `isoinfo`, `python3` 3.14, `uv`, `java` 17, `gcc`, `clang`, `cargo`, `ninja`, `cmake`,
  `wine`, `docker`. Absent: PPSSPP, any MIPS binutils, `objdiff-cli`. *(verified: `command -v`, 2026-10-09)*
- 24 cores, 31 GiB RAM. *(verified: `nproc`, `free -h`, 2026-10-09)*

## Commands that work here

- `7z x -o<dir> <iso> -x'!PSP_GAME/USRDIR/GT.VOL'` — extracts the ISO without the 1 GB volume.
  `isoinfo -x` produced empty files here. *(verified: ran both, 2026-10-09)*
- `pspdecrypt -o <out.elf> EBOOT.BIN` — decrypts the game EBOOT (build: `make` in the repo; needs zlib +
  OpenSSL `libcrypto`). *(verified: ran it, 2026-10-09)*

## Adhoc class registration (verified 2026-10-13)

- Script classes register **methods** through `0x08B87108` and **attributes** through `0x08B878E8`,
  as `(class, name string, handler, handler)`. One attribute handler does both get and set. Example:
  MRaceParameter at `0x08847D64..`, names at `0x08C9CC0C..` (.rodata), 31 attributes and 28 methods.
  *(verified: generated code of unit 0008 plus the ELF strings; table in `config/symbol_addrs.txt`)*
- The engine-side RaceParameter is big-endian (be16/be32 fields), consistent with `MRaceParameter::pack`
  sending it online. *(verified: the getters' byte swaps, `src/game/race/race_parameter.cpp`)*
- The classes of the screens also register with **C++ pointers to methods** (2026-12-30, `tools.registered`): the code copies pairs {function, 0} from the
  read-only data to the stack and calls `register(owner, "text", &pair)` for a method or `register(owner, "text", &reads, &writes)` for an attribute. The function
  that enlists a class registers one pair for each **property of its file** in the same way: the function loads that property from a stream into a field. 856 pairs;
  they give 811 names of the game: `mWidget_load_scale`, `mWidget_get_visible`, `mWidget_set_visible`. All 207 functions registered as the one that reads give a value.
  `0x0897D534` enlists a plain object of settings (`MTextSetting`, `MMovieSetting`).
- MCarParameter (initializer `0x08854EB4`): 12 attributes (11 through `0x08B878E8`, `control_type` through `0x08B8D51C`) and 40 methods. The script object's first word
  points to the engine handle (`0x08854678`), the handle's first word to the data, and the data holds
  **three 384-byte car blocks from `+0x38`**, one selected by the signed byte at `+0x08`; the per-car
  accessors (quicktune_*, color, car code) all index with it. A spec struct hangs off `+0x4C8`
  (weight, power, torque, PP). *(verified: the engine accessors the handlers call,
  `src/game/car/car_parameter.cpp`, `include/gt/game/car_parameter.hpp`)*
- MCalendar (initializer `0x08818A04`): 1 attribute (`today`) and 12 methods. The script object holds the
  engine object at `+0x14`; the engine object starts with the day number (`0x08B1B2F4` year/month/day, the
  first day is 2009-10-01) and holds a ring of 100 events of 148 bytes from `+0x14`, with the count at
  `+0x10`. *(verified: the engine functions the handlers call, `src/game/calendar/calendar.cpp`)*
- MSpecDB: 86 static natives (registrar `0x08B86FB0`, handlers `0x0883A3D4..0x08841500`), no attributes. A car or
  course code is a 64-bit key, `(id, table number)` as `(low, high)`: table 0 for cars and 34 for courses
  (`CarCode32ToCarCode64` / `CourseCode32ToCourseCode64`); a car record is 32 bytes (price at `+0x08`,
  year `+0x0C`, category `+0x15`), a course record 28 bytes (condition `+0x14`, max entry `+0x15`); the
  maker table has 96 entries and the tuner table 114 (`getMakerSize` / `getTunerSize` store them). *(verified:
  the engine functions the natives call, `src/game/specdb/spec_db.cpp`)*
- MCarCollection (initializer `0x0881C3E8`): 34 methods. Its engine object (script object `+0x14`) holds the
  record array pointer at `+0x30` (34 bytes per car type: low nibble of byte `i + 2` is how many, high nibble
  flags), two 100-entry lists at `+0x34` and `+0x1C4`, and 30 favourite slots at `+0x354` that are
  CarParameter handles; `getOneCarMax` returns the constant 10. *(verified: the engine functions the natives
  call, `src/game/car/car_collection.cpp`)*
- MRaceOperator (initializer `0x0882506C`): 58 methods and 11 attributes. The script object's `+0x14` is the engine
  handle (`+0x00` data, `+0x04` organizer, `+0x08` lock); the data holds the slots (392 bytes each) at `+0x00`,
  their count at `+0x04`, `window_max` at `+0x0C`, the series (`+0x30`, `+0x34`, 64-bit course codes from `+0x38`),
  the race parameter at `+0x7C` and six 28-byte memory-plan blocks from `+0x90`. *(verified: the engine functions
  the attribute handlers call, `src/game/race/race_operator.cpp`)*
- MOrganizer (initializer `0x0882C2A8`): 161 methods and 12 attributes. The engine handle's first word points to a
  block of more than 17,000 bytes whose members are objects of their own: `+0x5AC` the session object most queries go
  through, `+0x5B4` the entries' list, `+0x5CC` the camera, `+0x600` the race display, `+0x3F58` the pause object,
  `+0x3F80` the replay buffer, `+0x3F88` the game condition, `+0x3F98` the sound target. *(verified: the engine
  functions the natives call, `src/game/race/organizer.cpp`)*
- MCarDriverParameter (initializer `0x0884E9D4`): 10 methods and 14 attributes. The script object's handle points
  to a 184-byte data: the driver aids are signed bytes at `+0x8D..+0x97` (`manual`, `assist_tcs`, `assist_asm`,
  `steering_assist_type`, `active_steering`, `active_brake_level`, `physics_pro`, `academy_flag`, `assist_4was`), the
  type (0 = human) and the word setPlayer stores and getControllerPort returns (`unk_A0`) are big-endian words at `+0x9C` / `+0xA0` (the `user_number` attribute is the plain word `+0x88`), and the AI level is the byte `+0xAF`.
  *(verified: the engine functions the handlers call, `src/game/car/car_driver_parameter.cpp`)*
- MUnit (initializer registers 28 methods, no attributes): the display units are six consecutive words of `.bss` from
  `0x08D6950C` (velocity `+0x00`: 0 = km/h, 1 = mph; power `+0x04`: index into PS, HP, BHP, ch, kW, CV, PF; torque
  `+0x08`: kgfm, ft-lb, Nm; rpm `+0x0C`; `+0x10` whose role is not established; temperature `+0x14`: K, deg.C,
  deg.F). The engine functions at `0x08B48BFC..0x08B497A0` take that address in a0; the internal units are m/s, PS,
  kgfm and m, and `0x08B49238` sets a whole set of units from a system number 0..13 (a language maps to one through
  the 14-pair table at `0x08C95494`). *(verified: the engine functions the natives call,
  `src/game/unit/unit_system.cpp`; `0x08B49238` is gate-verified for system 1 only; its 14 rows (systems 0..13, others behave as 0) were read from the jump table's stores and the other 13 never ran)*
- **Inside a harness case, nested calls run the recompiled originals**, so a decompiled child is not
  exercised by its decompiled parent's cases (a value sabotage of such an engine function went
  undetected). A child gets its own cases when the routes reach it outside the parent's cases (the
  parent runs unsampled and reaches the child's trampoline); a child reached only inside sampled parent
  calls, or never, has none, and stays unregistered. *(verified: sabotage of `get_car_price`)*

- **Code nothing reaches (2026-10-13, `tools.shapes`):** of the functions Ghidra lists inside `.text`, 2368
  are never emitted by the recompiler — no direct call or known function pointer reaches them — so no
  route can run them and no gate can verify a decompiled version (`[decomp] … no recompiled function at …,
  not installed` when one is registered). They stay out of the shape clusters. Evidence: the
  `runtime.register_function(0x…)` lines of `recomp/generated/` against `recomp/analysis/functions.tsv`.

## Page loads as screen signals (verified 2026-10-19)

- The game opens `disc0:/PSP_GAME/USRDIR/GT.VOL` once per handle (hundreds of `sceIoOpen`s by the main menu) and reads its entries at fixed
  absolute byte offsets (`sceIoLseek`, whence 0). Every page of the Adhoc UI is one entry loaded when the page is entered, so the **seek to
  its offset is a deterministic "this page is loading" event**: the same offsets, in the same order, in two `--decomp off` runs and in
  `--decomp on` (the race route's 12 waits are satisfied one after the other in both). A press 300 vblank waits after a page's seek landed on every
  page of the nine routes (from a press to the next page's seek takes 110-190, ~1250 for the race's own pages); the first load (the main menu,
  `0x1FA48900`) comes ~800 before the menu shows (the Welcome screen runs first, and in `--decomp on` the load comes ~350 earlier than in `off`
  while the screen does not), hence its margin: 1700 until 2026-10-23, 2300 since (under load the Welcome screen outran 1700 and the first press was lost: exit 97 in options, challenge2, manual). *(measured: `GT_IO_LOG=1` seeks with their vblank
  against `GT_FRAME_DUMP` frames, `off` and `on`, 2026-10-19)*
- Page offsets seen: `0x1CF2A980` the Single Player hub (every visit reloads it), `0x1CDB9140` Mode Selection, `0x1D04FC40` Race Options,
  `0x1D058440` the Drift Trial popup, `0x1CD6DB80` Car Selection, `0x1D0332C0` Car Settings, `0x1CD7D200` Track Selection, `0x1D043C80` Track Options,
  `0x1CC98CC0` the Starting Grid / a challenge's Start page, `0x1D19DB00` the race's own pages, `0x1CE62E80` / `0x1CE7D400` / `0x1CDF8540` the
  Driving Challenges map, a block and its list, `0x1CD2FF80` Ad Hoc Mode (and its Share & Trade level), `0x1CEF9300` its "WLAN switch is OFF" notice,
  `0x1D0FE780` the User Manual. Names for five of them have string evidence: guest RAM dumps at each screen hold `projects/gt5m/arcade/GB/TopRoot.gpb` (the
  hub), `DrivingModeRoot.gpb`, `RaceDetailPopup.gpb` and `CourseRoot.gpb` in the string pool near `0x08D62CE0` exactly when the matching seek had just
  happened. The others are named by the screen on the frame dump, not by a string. *(measured: `GT_RAM_DUMP`, `GT_IO_LOG`, frame dumps)*
- Not usable as a signal: GT.VOL offsets below `0x1000000` (the volume's table, read on every lookup), `0x08CF4070` (a monotonic id counter of an event
  queue, `src/game/unsorted/hot_leaves.cpp` func_0897783C), heap pointers (`0x0944CFB0` held a pointer to the page's background image path,
  right for each screen, but a heap address is whatever the allocator gave), and returns to a page that stays resident (the main menu after Ad Hoc Mode loads nothing).
  *(measured: RAM dumps at 20 vblanks of two runs, stable-and-deterministic words only)*

## The user's save and the savedata cipher (verified 2026-10-23)

- A real PSP save of GT (`UCES01245-GAMEDAT`: `GAME.DAT`, `PARAM.SFO`, `ICON0.PNG`, `PIC1.PNG`) is encrypted: `PARAM.SFO`'s
  `SAVEDATA_PARAMS` starts with `0x41`, and `SAVEDATA_FILE_LIST` keeps a 16-byte hash after each file's 13-byte name.
  GT passes a 16-byte key at param `+0x5DC` with `secureVersion` 0 at `+0x5EC`, built with SDK 5.x: the firmware's
  **mode 5**, which uses no console-bound (fuse) key, so any PSP's save decrypts. *(measured: the key logged from the
  savedata HLE; the hash computed by `tools/savedata.py` equals `PARAM.SFO`'s; the decrypted save boots to Day 25)*
- GT also scrambles its own payload (both the encrypted save and the plain save the HLE writes have entropy ~7.9);
  `func_08C4FE98` is a two-generator XOR over it (read from its asm).
- With a save the main menu loads `0x2458A6C0` instead of `0x1FA48900` (the Welcome screen's first-start page), with
  the cursor on Driving Challenges; the Single Player hub opens with its cursor on OK and Mode Selection on the last mode
  (the save's: Drift Trial). The other page offsets are the same as with an empty save. *(measured: `GT_IO_LOG` + frames)*
- Mode Selection's order with the save: Time Trial, Single Race, Drift Trial (from the left).

## Player car and the per-car input record (verified 2026-11-04)

Runtime addresses (ELF vaddr + `0x08804000`). All from `func_0894DD9C` (the physics step, `src/game/unsorted/hot_batch_123.cpp`),
its asm (`python -m tools.disasm 0894DD9C`) and `GT_PROBE` runs of the `race` and `circuit` pad routes (`--decomp off`,
4 cars, 1 human), plus RAM dumps (`GT_RAM_DUMP`) of the same routes. Probe code was a scratch patch of `host/probes.cpp`
(reverted, not committed): it printed the DD9C frame's registers `s2`/`s3` (world, car index) at the entry of `0x08948B78`.

- **One call of `0x0894DD9C(world)` steps all cars** (`world+8` = 4 cars, `world+4` = slots of `0x2100` bytes, car =
  slot + `0x2010`, `car+8` = the car's data, `world+0x10` = the controller). Called through the function table from
  `0x088E1FA4` (virtual slot `0x18` of the object at `s2+0x148`), so a hook on it sees every step (10 471 hits in `race`).
  *(observed: `generated_unit_0019.cpp:10421` `ctx.pc = 0x0894DD9C; return;`)*
- **Per car the mode is `controller->vtable[2](controller, i)`** (`0x08898FF8`): the controller `world+0x10` holds a list
  at `+0xC` (`func_088F8D58(list, i)` -> the car's *driver entry*; byte index at `list+0x24+i`, mask `list+0x2C`); mode 2 if
  the entry's virtual `+0x38` holds, 1 if `+0x60`/`+0x74` holds or the entry byte `+8` is set, else 0. Mode 0 and
  `car+8` byte `+3` != 4 -> `0x08948AE4` (zero record), controller slot `0xC` (= `0x08899094` -> entry virtual `+0x64` =
  `0x08896780`, fills the record from the pad device `entry+0x6C`), **`0x08948B78(record)`**, slot `0x10`, then
  **`0x08952B68(car, record)`**. Mode 1 -> `0x08952A5C`; mode 2 or kind 4 -> `0x089525A0`; no controller -> `0x08952B68` with
  the zero record. *(observed: asm + decompiled C++; `0x08898FF8` semantics read from `hot_leaves.cpp:15285`)*
- **The human car is the one whose driver entry has vtable `0x08CC1F60`** (AI cars: vtable `0x08CC1EA0`). In `race`/`circuit`
  with 4 cars, indices 0..2 were AI (`car+8` byte `+3` = 2, entry vtable `0x08CC1EA0`) and index 3 the player (byte `+3` = 0,
  vtable `0x08CC1F60`, pad device `entry+0x6C` = `0x094168D8`). `0x08948B78` was entered exactly once per step, always for
  index 3 (race: 10 471 of 10 471 steps; circuit: 2 889 of 2 889). The AI cars never reach `0x08948B78` (mode 1).
  *(measured: probe tally; entry/vtable fields read from the RAM dumps)*
- **Replay of the same session reuses the same world, controller, entry and car 3**, and still enters `0x08948B78` once per step
  with a (replayed) non-zero record (`+8` non-zero), so "called" does not separate live from replay. What changes is
  **driver entry byte `+0xA8`**: 0 while driving, 1 once the replay runs (`circuit`: 1 451 steps with `+0xA8` = 0, 1 349 with 1;
  `func_08896780` skips filling the record from the pad device when `+0xA8` is set; RAM dumps at vblank 18 000 / 18 500 show the
  flip together with `entry+0xFC` -> `0xFFFFFFFF`). *(measured; that `+0xA8` means "replay playback" is inferred from the
  timing against the route and the skipped pad fill - no code that sets it was read)*
- **Limits of the predicate below (read before relying on it):** the mask at `list+0x2C` is **not consulted** (it was clear in
  every run); with two or more human-class entries (adhoc, split screen) it is true for each and the mod refuses to inject (never
  observed); and "live vs replay" (`+0xA8`) rests on **a single replay** (the end of the `circuit` route), none of demo/attract
  replays, pause, photo mode or a time-trial ghost.
- **A replay is a re-simulation, counted from another point of the start countdown** (measured 2026-11-11, `--decomp off`, route `circuit`,
  rollover mod in log-only mode, `tools/mod_rollover_check.sh --replay --without-mod`): with the player's car paired by the mod's step count
  (steps of `0x0894DD9C` with that car, from 0 at the race and again from 0 when `+0xA8` turns 1), live and replay are identical while the car
  stands (steps 30-600: 0.000 m) and then differ by up to 3.17 m, proportional to the speed (0.28 m at 0.6 m/s ... 3.0 m at 13 m/s, back to
  0.07 m when it stops): a time shift, not other physics. Paired by the steps since a hit instead (rollover 0.3.0, a fake hit 30 steps
  after the car first moves, `--replay`), the replay's count is shifted -14 steps and the replayed car rolls exactly as live: 0.00 m over
  the 150 steps after the hit. So a mod that changes physics stays faithful in the replay if it acts there too, on events of the car's state
  rather than on step numbers. *(measured; the cause of the shift - which countdown step the replay starts from - is not read from code)*
- **Time Trial has a second human-class entry** (`perf_tt_newyork` with the user's save, 2026-11-04): entry 0 vtable `0x08CC1F60`,
  `+0xA8` = 0, pad device `+0x6C` = `0x094168D8`, `+0xF8` = 1; entry 1 also vtable `0x08CC1F60`, `+0xA8` = 0, but `+0x6C` = 0,
  `+0xF8` = 0, `+0x08` = `0x00010100` (inferred: the lap recorder/ghost - its role is not read from code). In `race` the single
  human entry has `+0x6C` = `0x094168D8`, `+0xF8` = 1. The predicate below therefore also requires `word(entry+0x6C) != 0`; with it
  exactly one car matches in Time Trial (mod check passes there, both `--decomp` modes). *(measured: entry dump per step)*
- **`0x08952B68`'s record is the one `0x08948B78` clamped** - *inferred* from the asm (both calls take `s6` = `sp+0x20`,
  `0x0894DEC8` / `0x08952B68` call at `0x0894DF80`; the decompiled one passes the same `input`), not compared at run time. Consequently
  writing the analog fields after the clamp reaches `0x08952B68` unchanged (confirmed indirectly: the pedals follow the injection).
- **Predicate** (guest memory only): `entry = word(list + 4 + (2*i + int8(list[0x24+i]))*4)` with `list = word(word(world+0x10)+0xC)`;
  player(i) = `word(entry) == 0x08CC1F60 && byte(entry+0xA8) == 0 && word(entry+0x6C) != 0` (the last term added for Time Trial, above) (matched exactly one car per step in `race`, and was 0 for the
  whole replay phase of `circuit`). `0x08948B78` receives only the record (a0), so a hook there needs `world` (a0 of
  `0x0894DD9C`, captured by a pre-hook on it) or the entry (a0 of `0x08896780`).
- **`0x08952B68` is called by a `goto` inside the recompiled unit that contains `0x0894DD9C`** (`generated_unit_0041.cpp:5338`),
  so in `--decomp off` (the default of `gt_native`) a function-table hook on it never fires (`GT_PROBE` hits = 0 for `0x08952B68`,
  `0x08952A5C`, `0x089525A0`); `0x08948B78` is reached through the table in both modes. With `--decomp on` DD9C is the C++ one and
  calls them through the table.
- **Input record at the entry of `0x08948B78`** (before the clamp): in `circuit`, with CROSS (accelerate) held, s16 `+8` was non-zero
  and `+0xA` and byte `+0` were never non-zero (the routes use no analog stick/trigger). This disagrees with the earlier recon's
  "`+0xA` = analog throttle, `+8` = brake (inferred)"; settled below: `+8` is the accelerator, `+0xA` the brake.

### Proving which car a `0x08948B78` call belongs to (Task 6, fix round 2)

The record (`sp_entry - 0x50`) is one stack buffer shared by every car of the `0x0894DD9C` loop, so its address proves nothing about
the car. Per car in mode 0 the step calls controller slot `0xC` = `0x08899094(controller, index, record)`: it fetches the car's driver
entry (`func_088F8D58(controller+0xC, index)`, asm `0x088990B8`) and calls the entry's virtual slot `0x64` = **`0x08896780(entry,
buffer, index)`** (`0x088990D4-0x088990D8`; `a0` = entry, `a2` = the car index), then copies the buffer into the record (`0x0892B5F4`,
`0x08899124`); `0x0894DD9C` then calls `0x08948B78(record)` (`0x0894DEC8`). So "a `0x08896780` call whose entry is the human entry
and whose index is the human car's index, followed by the clamp" proves the clamp's record is the player's. The caller's `s3` holds
the index only in the recompiled `0x0894DD9C` (`0x0894DE98`/`0x0894DEB0` use `s3` as the index); the decompiled one of `--decomp on`
does not keep it in a register, so a register check cannot be used in both modes. `0x08896780` is entered through the table in both
modes (the analog-pedals mod's hook on it fires: its check passes with `--decomp off` and `on`).

### Which thread pumps SDL events (measured 2026-11-04)

`GT_LOG_PUMP_THREAD=1` makes `host/gt_kernel.cpp` print the Linux tid that runs `display_window_pump()` (once); the analog-pedals mod
logs the tid of its `0x0894DD9C` hook with `GT_MOD_PEDALS_LOG=1`. `race` route, `gt_play` headless: `--decomp off` pump tid 525267 =
hook tid 525267; `--decomp on` pump tid 532357 = hook tid 532357. Both the same: mod hooks run on the SDL-pumping thread (the GE worker
is the only other thread and never touches input). The real controller/keyboard path was not driven headlessly (the dummy video
driver has no input source and no key-injection tool is installed); only SDL's state getters ran, with no controller present.

### Which record field is the accelerator and which the brake (measured 2026-11-04, Task 6)

Scratch diagnostic mod (not committed) hooking `0x0894DD9C` and `0x08948B78`, `race` pad prefix of `circuit`, then CROSS held
600 vblanks, SQUARE held 600, `--decomp off`, car `0x093E8B18` (index 3, `word(world+4) + 3*0x2100 + 0x2010`), pedals read at
`word(car+8) + off`:

| Button held | record s16 `+8` | `+0xA` | float `+0x530` | float `+0x538` | `+0x534` |
| --- | --- | --- | --- | --- | --- |
| none | 0 | 0 | 0 | 0 | 0 |
| CROSS (accelerate) | **1** | 0 | **1.0** | 0 | 1.0 |
| SQUARE (brake) | 0 | **1** | 0 | **1.0** | 0 |

So **`+8` = accelerator -> `car->constants+0x530` (-> `+0x534` effective throttle); `+0xA` = brake -> `+0x538`** - the earlier
recon's names for `+0x530` / `+0x538` ("brake" / "throttle") were swapped. A digital press is the value 1 without an analog flag
(`0x08952B68` scales `value << 12` when the flag is clear, `asm 0x08953F48-0x08953F80`). Analog flags in record byte 0, read from
`0x08952B68` (`python -m tools.disasm 08952B68`): **bit `0x02` makes `+8` analog** (raw `0..0x1000`; `0x08953F54-0x08953F60`, then
the analog branch `0x08954064`, which shapes it through `func_08960BE8` with a table chosen by byte0 bits `0x60`) and **bit `0x04`
makes `+0xA` analog** (`0x08954200-0x08954298`: target = `+0xA / 4096`, plus `(1 - x) * const[0x08CDE108]`, ramped into `+0x538`).
Bits `0x08` / `0x10` are the same switches for `+0xC` / `+0xE`.

Exact record -> pedal mapping of the analog path (`python -m tools.disasm 08952B68 08952B68:500`, `08960BE8`; runtime addresses):
- **Accelerator** (`+8`, byte0 bit `0x02`): `0x08953F48-0x08953F60` takes `raw = +8` unscaled when the flag is set (else `value << 12`);
  `0x08953FDC` sends the analog case to `0x08954064`; `x = raw * 2^-12` (`0x08954078-0x0895408C`, constant `0x3980...`); byte0 bits
  `0x60` choose the curve object (`0x08CF2FDC` when both clear, `0x08CF2FCC` for `0x20`, `0x08CF2FBC` for `0x40`;
  `0x08954084-0x089540DC`), evaluated by `func_08960BE8(object, 0)` with `f12 = x`: object type 3 gives `y = c*x^8 + c8*x`
  (`0x08960CC0-0x08960D04`). Runtime memory of `0x08CF2FDC` (read in game): type 3, `+4` = 0, `+8` (c8) = 0, `+0xC` (c) = 1.0, so
  **`y = x^8`**. Then `target = y + (1 - y) * 0.1` (`0x089540E0-0x089540FC`, 0.1 = float at `0x08CDE108`), and the pedal float `+0x530`
  ramps to `target` by the steps in the object at `sp+0x60` (`+0` up, `+4` down; `0x089540FC-0x08954204`, store `0x08954204`). `raw = 0`
  takes the release path (`0x08953FE4`/`0x08954064` -> `0x08954178`), pedal ramps to 0.
- **Brake** (`+0xA`, byte0 bit `0x04`): `0x08954200` tests the flag, `0x0895426C-0x08954280` `x = (+0xA & 0xFFFF) * 2^-12`;
  `x = 0` skips the floor (`0x08954294` -> `0x089542BC`), target 0, the pedal ramps down; else `target = x + (1 - x) * 0.1` (`0x0895429C-0x089542B4`), pedal `+0x538`
  ramps by the steps `+8` up / `+0xC` down (`0x089542BC-0x0895431C`, store `0x0895431C`).
- Consequences: both pedals jump to **at least 0.1** for any non-zero record (a pedal in (0, 0.1) cannot be produced); the inverse for a
  wanted pedal `p >= 0.1` is `x = ((p - 0.1) / 0.9)^(1/8)` (accelerator) or `(p - 0.1) / 0.9` (brake), `raw = round(x * 4096)`.
  Verified in game: with the inverse the player's pedals settle at 0.5 / 0.3 (`tools/mod_pedals_check.sh`).

Measured response before the inverse (fake 0.5 / 0.3 written straight as records): accelerator `0.5^8 = 0.0039` -> `0.1035`, brake
`0.3` -> `0.37`; AI cars untouched (their pedals vary independently of the injected values).

Where a post-`0x08952B68` hook would fire (`GT_PROBE`, `race` route, 230 s, mods off): `0x0894E9C0` (first of the drive chain,
a0 = car) has **hits 0 with `--decomp off`** (in-unit call) and **44 287 with `--decomp on`** (4 cars x 11 071 steps);
`0x08952B68` 0 / 11 071. With `--decomp on` the probes on `0x0894DD9C` / `0x08948B78` show 0 hits because the decompiled
versions replace the probed trampolines, so a probe cannot measure those in `on` mode (mods installed after the decomp
registrations do wrap them).

## Camera and the world-matrix upload (verified 2026-11-05..07, orbit-camera mod)

Runtime addresses (ELF vaddr + `0x08804000`). Evidence: camera spikes 1-2, then the `orbit-camera` mod and `tools/mod_camera_check.sh`
(`chase` route, frames compared with a run without the mod).

- **The GE never receives a view matrix** (VIEW uploads are identity). The game folds view x model on the CPU and uploads the product per
  object as the WORLD matrix (GE cmd `0x3A`, 4 rows x 3 floats), with a perspective projection (`m[11] = -1`) for 3D and an orthographic
  one (`m[11] = 0`) for the HUD. A world matrix of the race carries the model scale (a basis row of length ~100 on the car, not 1).
- `0x08B59508(this)` (GU class method, `this = 0x08D6CE00`, vtable slot `0x08CE0DD8`) is the lazy matrix flush: with `block = this+0x2E0`,
  bit 0 of `read16(block+0xD18)` -> `0x08B59210(this, 0x3A, word(block+0xD00))` (world), bit 1 -> `0x08B59194(this, 0x3E, word(block+0xD04))`
  (projection), bit 2 -> `0x08B59210(this, 0x40, word(block+0xD08))`. ~85 world uploads per physics step in a race.
- **Hook `0x08B59210`, not `0x08B59508`.** The recompiled `0x08B59508` reaches `0x08B59210` by `ctx.pc = 0x08B59210; return;` (generated
  unit 0106, label L_08B5954C), so the runtime runs it **after** a hook on `0x08B59508` returned: an edit-call-restore hook there restores
  the matrix before it is read. Measured: 695 k edits of the world matrix in a race (even all zeros) left every dumped frame byte-identical
  to the run without the mod, and the GE-list cursor `this+0x5C` did not move during `call_original`. `0x08B59210(this, cmd, ptr)` is a
  leaf that reads `ptr` (12 floats) and writes 13 words into the list, so edit-call-restore is complete there; with it the frames orbit
  (`--decomp off`; `on` below).
- **Scene object** `S = 0x09413E00` (this run): the argument a0 of `0x08928A80` (scene refresh, once per physics step; the only a0 seen in a
  race). `word(S+0x1FA4)` is the active camera (S itself in the chase view); its camera-to-world matrix is at `+0x10` (16 floats, row vectors,
  row 3 = eye). The static word `0x08D11F74` held S in a RAM dump (menus) but reads **0 during the race**, so there is no static chain: the
  mod takes S from the refresh's argument at run time.
- Player car position: `word(car+8)+0x10` (x, y, z; Y-up form `(x, z, -y)`), car from the player predicate (docs above: vtable `0x08CC1F60`,
  `+0xA8 == 0`, `+0x6C != 0`). In view space `p[r] = dot(row_r, carpos - eye)`: the car is at about `(0, -0.2, -4.5)` in the chase view.
- **SELECT cycles the camera view** (`chase` route: `race` + three SELECT presses at +2000/+3000/+4000 vblanks after the last page): the third
  press lands on the chase view (car seen from behind, low in the picture, ~(240, 200) of 480x272); the others are bumper/cockpit/hood views.
  `script done at vblank 17821` (~frame 8620 of the dumps, `GT_FRAME_EVERY=30`); chase frames are those from ~vblank 17970 on.
- Orbit sign: `M' = M * T(-p) * R_y(yaw) * T(p)` with `R_y = {c,0,s; 0,1,0; -s,0,c}` (row vectors): **+90 puts the camera on the car's right
  side** (the car is seen from its right, front pointing to the right of the picture), 180 from the front.

## Draw distance (verified 2026-11-07, `tools/mod_drawdist_check.sh`)

- The race world far plane is `word(0x0890E41C's a0 + 0xC)` (= `0x09EF1778 + 0xC`, 1200.0 in the race of the `chase` route), near `+4`
  (1.3). `0x0890E41C` calls `func_08AF4B4C(matrix, f12 = near, f13 = far)` at `0x0890E4AC` (return `0x0890E4B4`, mode 0, near scaled by
  `func_08B84A2C`) or `0x0890E4C8` (return `0x0890E4D0`); `func_08AF4B4C` only writes `m10 = -(f+n)/(f-n)` (+0x28) and
  `m14 = -2fn/(f-n)` (+0x38), so near = m14/(m10-1), far = m14/(m10+1). The other caller of `0x08AF4B4C` that is not `0x0890E41C`
  is the car reflection pass (`0x0889C014`, near 0.1, far 100). Observed in a probe hook: far 1200 at both `0x0890E41C` returns,
  100 at `0x0889C014`.
- With `--decomp on` the same hook sees the world call with `ra` = `0x160` / `0x148` (dispatcher artefacts), so the mod tells the world
  pass by its depth range (near < 5, far 300..6000; the reflection pass is 0.1 / 100), not by the return address.
- The game submits the same geometry whatever the far plane (one frame's GE list identical at 1200 and 8000): the far plane only clips.
  With far x2.5 the frames differ from the baseline in ~50 % of the route's race frames (far scenery visible in some views), at most
  0.1 % of the 3D area, near field changes <= 0.01 % (depth speckle).
- **`call_original` returns before the rest of the hooked function's body runs** (also in the pre-hook of `0x0890E41C`: scaling
  `self+0xC`, calling the original and restoring changed 0 of 647 frames, `--decomp off`; the persistent write changed 320): restore-after
  is not available for a function that does more than one call; hook the leaf that consumes the value instead.

## Car body state, wheel contacts and the physics step (verified 2026-11-07, reset-to-track mod)

Runtime addresses (ELF vaddr + `0x08804000`). Evidence: research probe (hook on `0x0894DD9C`, runs e1-e3b, r1-r3), then the `reset-to-track` mod
and `tools/mod_reset_check.sh`. Spec: `docs/superpowers/specs/2026-11-07-reset-to-track-design.md`.
- **`0x0894DD9C(world)` steps every car once per physics step**, 60 per second of game time; on the `race` route (`--decomp off`) that is ~0.48
  steps per vblank (~2 vblanks per step, deterministic but not exactly constant: `GT_PAD` times are vblanks, so a route cannot be written in steps).
  The race starts (the car answers the throttle) at step ~750.
  Player car = `word(world+4) + i*0x2100 + 0x2010` (the orbit-camera predicate: driver entry vtable `0x08CC1F60`, `+0xA8 == 0`, `+0x6C != 0`, exactly one).
  A hook there runs before the step, so what it writes is integrated that same step. It is dispatched in `--decomp off` and `on` alike.
- **Body state `K = word(car+8)`, Z-up** (the physics frame; the renderer's is Y-up): position `K+0x10/14/18`; basis rows `+0x1C/20/24`, `+0x28/2C/30`,
  `+0x34/38/3C` (up vector = the third row, `K+0x3C` = up.z); Euler angles `+0x6FC`, `+0x700` (tilt), `+0x704` (yaw, 1.571 at the `race` start);
  the rows are rebuilt from the angles by `0x0893C3E4` (called from `0x0893E0FC`); velocity `+0x6CC/6D0/6D4`, speed `+0x6C4` (m/s); angular rates
  `+0x6E4/6E8` (Euler) and `+0x6F0/6F4/6F8` (body); byte `+0x74B` is a flag (bit 2 clear in normal driving; its meaning is not known, the mod just requires it clear).
- **Wheel contact records** `word(car+0x10) + 0x38*i` (i = 0..3, four wheels): word `+0x2C` = surface, **0 on asphalt, `0x0300` off the track**
  (the only off-road value seen), recomputed each step. On the `race` route (throttle held from +1500) the car leaves the asphalt at the end of the
  straight and hits the barrier at step ~1830 (pos x ~ -447, speed 38 -> 17 m/s); contacts read `0x300` from there on.
- **Restoring a pose works from the step hook**: writing position, the three Euler angles, the three basis rows and zeroing velocity, speed and all rates
  puts the car back and it drives on normally (~10-step settle transient, rates up to ~0.6 for a few steps); without zeroing the rates the car keeps its
  spin. No racing line, checkpoint list or "recover car" routine was found (only license-test failure and pit logic).

### Reset-to-track: forward direction, the pad read, drivetrain (verified 2026-11-07)

- **Forward direction of the car body** (Z-up frame): `(-sin yaw, cos yaw)` with `yaw = K+0x704`. Evidence: the `race` run's crash, yaw 1.842 / vel
  (-15.94, -8.09) (cos 0.98) and yaw 2.208 / vel (-10.88, -9.07) (cos 0.998); on the straight yaw 1.571, vel (-35, 0) (cos 1.00, logged as
  `fwdcos`). The mod keeps a pose only if the horizontal velocity has cos > 0.9 with it and `|K+0x6F8| <= 0.6 rad/s` (not spinning, not backwards).
- **The pad read is a dispatched, hookable function: `0x08C7ABF0`**, the import stub `sceCtrl::0x1F803938` (sceCtrlReadBufferPositive):
  `a0` = buffer, `a1` = sample count (1 in GT), `v0` = samples read (but a read the host delays to the next vblank has already filled the buffer and the hook sees another `v0`: use `a1`); sample (16 B) word `+4` = buttons (PSP bits: Select `0x1`, Start `0x8`,
  Cross `0x4000`, Square `0x8000`). `GT_PROBE=0x08C7ABF0` hits 13799 (`--decomp off`) and 13763 (`on`) on the `race` route in 230 s (the
  stub is called from `0x08B33414`). A hook that clears a bit after `call_original` hides that button from the game (host buttons and `GT_PAD` presses
  alike, they are merged before the buffer is written). Player-car steps run at ~0.48 per vblank while the pad is read once per vblank per thread.
- **Drivetrain after a restore (gap, not identified):** the mod restores position, basis rows, Euler angles and zeroes velocity, speed and the
  rates; the gear, engine rpm and the previous-position fields were not located (no Ghidra pass). Observation: from rest the automatic gearbox
  re-launches normally (the throttle held after a reset reaches > 15 m/s in ~330 steps, the same as a start from the grid), so the gap does not
  show; the check requires that speed (a bogged-down gear would fail it).

## Rollovers: the dormant flag and the flip state machine (verified 2026-11-08, rollover mod)

Read from the asm (`tools.disasm`, a text scan for `0x74B`/`0x74C` accesses and for `jal` callers) and measured in game with the mod's log
(`tools/mod_rollover_check.sh`, `--decomp off` and `on` give the same numbers). **Observations** first, then **inferences**.

**Observations.**
- The flag word is `0x08CF2F08`; `0x0894CCB8` (3 instructions) returns it. Six callers, all `jal`: `0x0893E5A4` (in `0x0893E0FC`, the tilt clamp),
  `0x08945FEC` (in `0x08945F6C`), `0x0894E200` (in the step `0x0894DD9C`), `0x08956950` (in `0x08956930`), `0x08956BE8` (in `0x08956B20`, the Euler
  angle wrap to +-pi) and `0x08956F18` (in `0x08956EF4`, the contact-normal reset). A hook on `0x0894CCB8` sees them with `ra` = call site + 8
  (`0x0893E5AC`, `0x08945FF4`, `0x0894E208`, `0x08956958`, `0x08956BF0`, `0x08956F20`) in `--decomp off`; with `--decomp on` the callers are C++ and `ra`
  is a small site number (`0x140`, `0x150`, ...), so `ra` cannot name the caller there.
- `+0x6F4` is the **roll** rate (body rate about the forward axis), `+0x6F0` the pitch rate: a positive `+0x6F4` tips the up vector (`K+0x34/38/3C`)
  toward the **second basis row** `K+0x28/2C/30` (the lateral axis); the first row `K+0x1C/20/24` is the **forward** axis (the world velocity
  points along it: `vel/|vel|` equals the first row to 2 digits at several logged steps). Normal driving changes the velocity along the lateral axis by ~0.1-0.2 m/s
  per step; the `race` route's barrier hit at step ~1852 gives `-8.3` m/s lateral (and -14.6 forward) in one step.
- `0x08956930(car)` (called once per car from the step, `0x0894E414`), with the flag **clear**: `0x0895469C(car)`, `0x08960EF0(car)`, tail
  `0x0893C968(car)` (the normal pre-step pipeline). With the flag **set**: `f21` = the body's up vector dotted with `K+0x64/68/6C` (just `K+0x3C`
  when `K+0x6C < 0.5`); byte `b = K+0x74B`. No bit 1 (mask 2) and `f21 < 0.1`, or `f21 < 0.15` and the four wheel loads (`0x08955300(car,i)+0x54`)
  summing to 0: `b |= 6` and `0x089557CC(car, 120)` (sets the halfword `K+0x74C` to 120 only when it is <= 0). With mask 2 set: mask 4 is cleared
  once `f21 > 0.5`, set again below 0.15. **While mask 4 is set the normal pre-step pipeline is skipped**: `0x0893E0A4` runs instead and only writes
  `(K+0x10, -K+0x14, K+0x18 + 0.5)` into the first wheel contact record (`word(car+0x10)`, +0, +8, +4).
- The countdown: `0x08956E9C` decrements `K+0x74C` while > 0 (a value of 0x7FFF is left alone); at 0 it **zeroes the whole byte `K+0x74B`**
  and, when the world has two or more cars (`word(world+8) >= 2`), sets `K+0x74C = -180`; a negative value counts back up to 0. `0x08955774(car)`
  (called twice from `0x0895F7C0`, the car-pair loop) answers 1 when `K[2] != 0` or `K+0x74C < 0`: such a car is skipped in car-vs-car
  distance tests. **No caller of `0x08956E9C` was found (a text scan of `.text` for `jal`/`j`, for an address built by a `lui`/`addiu` relocation pair and for the address as a data word, 2026-11-08: none, for the flag setter `0x0894CC9C` neither; a jump through a computed register would not show), and in the flag-1 runs `K+0x74C` stays 120 and `K+0x74B` stays `02` for
  thousands of steps: the countdown is never run.** `K+0x74B` is cleared on a car reset by `0x08940BF8` (with `K+0x74C = 0`).
- `0x0894E200` (the step, flag set and mask 2 set): if `K+0x18 < K+0x48` then `K+0x18 = K+0x48 + 1e-4` and `K+0x6D4 = 0` (a ground-height clamp).
- **Measured with the flag forced on and the flip machine live** (`--decomp off`, a 9 rad/s roll rate at the barrier hit): `0x74B` goes `00 -> 06` as the car passes on its side; the car
  then **free-falls through the road** (height 6.8 -> 2.4 m with the road at ~5.5 m, velocity z to -9.4 m/s, no suspension: the pipeline is skipped);
  when `f21` passes 0.5 the byte drops to `02` and the car is **pushed up ~6.5 m in one step** (z 2.38 -> 8.85) with its attitude snapped to
  near upright; it repeated three times (each landing raised the roll rate 4.05 -> 6.59 -> 8.02 rad/s) before the car came to rest upright.
- **Measured with the flip machine kept asleep** (first version: the flag read 1 everywhere except in `0x08956930`; final: 1 only inside the body step `0x08956DC8`): the same hit rolls the car with
  a 12 rad/s drive (up.z -0.75 at the lowest, i.e. well past upside down), no height jump, `K+0x74B` stays 0, the springs and the wheels bring
  the car back upright and it drives on; `--decomp off` and `on` give the same lowest up.z.

**Inferences** (not shown by a test): the `0x08956930` machine is a leftover "overturned car" mode (freeze the car's forces while it lies on its
side, put it back on the ground, a 2 s timer, then 3 s of no car-car collisions) whose timer call and setter were removed from the shipped
game; the free fall is what it does when its timer never runs. **It is harmful as it stands** (the car sinks under the road and pops back
up), so the mod never lets it start (see the mod's README).

**Hook mechanics measured for the rollover mod (2026-11-08).** `0x08956DC8` (body motion, once per car per step) and `0x08956930` are dispatched
to hooks in `--decomp off` and `on`, but a hook on `0x0893E0FC` (the clamp) never fires in `--decomp off` (its caller is in the same recompiled
unit). A hook that sets a flag for its function's extent covers the callees' reader calls in `--decomp on` (C++ calls), **not** in `--decomp off`
(no reader ever saw the flag set), where `ra` (call site + 8: clamp `0x0893E5AC`, wrap `0x08956BF0`) is the working discriminator. The mod uses
both. **Lifting the flag for every reader (first version) changed pixels of a car settling on the grid before any hit** (the contact-normal
reset and the angle wrap take other paths with the flag set, not the tilt clamp: a car on the grid never reaches 35 degrees); lifting it only for
the body-step readers made a mod-on run with no hit byte-identical to no mod (`tools/mod_rollover_check.sh --toggle-off`, whole run, both modes).
**`0x08945F6C` is not inert under `--decomp on` with the flag set (2026-11-08).** In the asm its flag branch only matters when the flip state's mask 4 is
set (both paths reach `0x0894600C`), and `--decomp off` agrees (lifting only the clamp's and the wrap's readers gives a mod-on run byte-identical to
stock). With `--decomp on` and the flag lifted for the whole body step, frames differ from stock before any hit (a few pixels at ~vblank 13500, whole
frames from the race start); taking `0x08945F6C` out of the lifted extent (hook `on_contact_step`) makes the whole run identical. So the decompiled
`func_08945F6C` (or what it calls) behaves differently from the original with the flag set: a path the differential gate never ran (its cases all have
the flag at 0). Not investigated further here; the mod avoids it. **Follow-up for the decomp:** give `func_08945F6C` a flag-1 synthetic case.

## Cheats: the world step, AI cars and the F9 pad menu (measured 2026-11-08, cheats mod and mod API v2)

- **A hook on `0x0894DD9C` cannot read the state "after the step" with `--decomp off`.** A probe mod (hooks on the dispatched callees, enter/exit,
  AI car 0's `K+0x10` read each time) showed `call_original` of the `0x0894DD9C` hook returning before any of the step's work: the calls of the body
  (`0x08958AD8` per car, `0x08956DC8`, `0x0895F3BC`, `0x0895F7C0`, `0x08957154`, then `0x08B344E0`...) are dispatched **after** the hook returned, and AI car
  0's x changed between the exit of `0x08958AD8` and the entry of `0x08956DC8`, i.e. inside the step. So a post-step read in the hook sees the pre-step state (a
  first version of the cheats mod did nothing to AI cars because of this). What works in both modes: act at the **next** call's entry, where the state is the
  previous step's result (the mod keeps what it left as `base`). *(measured: `--decomp off`; `--decomp on` runs the same mod and passes the same checks.)*
- **The world step is a fixed step.** Its caller (`0x088E1F40..`) passes a float in `$f12` (`$f20`) and a 64-bit time in `a2/a3` to the object's virtual slot
  `0x18` (`0x0894DD9C`), but `0x0894DD9C` saves only `$f20` and reads no argument but `a0` (asm): there is no time step to scale. Slow motion is therefore the
  per-car interpolation `base + f*(now - base)` over position, basis rows, speed, velocity, angular rates and Euler angles (`K+0x10..0x18`, `0x1C..0x3C`,
  `0x6C4`, `0x6CC..0x6D4`, `0x6E4/6E8/6F0/6F4/6F8`, `0x6FC..0x704`). *(inferred from the asm, then measured by the check.)*
- **AI cars use the same body layout** as the player (K = word(car+8), no NaN in those fields in the 4-car `race` start; 3 AI cars, slots in `world+4`, driver entry
  vtable != `0x08CC1F60`). Frozen from step 860 they stay within 0.05 m while the player drives; they start moving (rolling start) before the GO at step ~750.
- **Slow motion is not a pure clock scale** (what the check measured): the speed->distance curve is within ~15% of the idle run's and the steps to climb between two
  speeds are 1/F times as many within 10% (0.5x) / 20% (0.25x): the throttle ramp and engine state are not slowed. AI cars covered 153 m against 432 m idle at the
  same step (0.5x) and 48 m (0.25x).
- **Threads.** The tick runs on whichever guest thread first reaches a vblank wait; guest threads are cooperative on one OS thread, but another thread can be waiting in the middle of a decompiled function and the GE worker thread reads guest memory meanwhile (docs/MODS.md). `call_guest` from the tick was exercised in game with a read-only native only (`0x0894CCB8`, answered 0); no setter has been called that way.
- **Pad menu.** `sceCtrlReadBufferPositive` (HLE in `host/gt_kernel.cpp`) merges host + GT_PAD buttons; the filter runs there, once per vblank for edges.
  The game's accelerator `K+0x530` follows a pad change with a lag of ~20 log lines (40 steps), so a judge must skip that settling.
- **Which chord does the game not use? None of the pairs tried.** No-mod runs of the `cheats` route with one extra 6-vblank press at race +1800 (frames vs a run
  without it, first difference at the press in every case): SELECT+START, L+R, TRIANGLE+CIRCLE and L+R+SELECT+START all change the frames. So any chord leaks into the
  game when its buttons are not pressed in the same vblank; the filter hides both chord buttons from the vblank the chord completes (SELECT+START chosen: Select is
  already the reset-to-track key, Start only pauses, and both are on the PSP's small-button side, so a simultaneous press is natural). Review fix (2026-11-08): a hand presses the two buttons a few
  vblanks apart, so a lone chord button is held back 8 vblanks (and replayed late, with its real length, if released first; docs/MODS.md); only a stagger past the window leaks
  (Select: a tap for reset-to-track, the camera view changes; Start: a pause).

## Road query and the wheel contact records (research 2026-11-08, `reset-to-track` 0.2.0 design; runtime addresses)

Observed in the research worktree (`call_guest` of the query from a vblank tick, values compared with the game's own records):
- `word(car + 0x10) + 0x38 * i` (i = 0..3) are the four wheel road-query records: floats `+0x00` x, `+0x04` height the query starts from, `+0x08` **-y** (Y-up frame), **`+0x0C` ground height there**; word `+0x2C` = surface:
  low byte `+0x2C` 1 = no road found (the height is a fallback), byte `+0x2D` = surface type (0 asphalt, 2/3 off-track terrain, which has a real height), `+0x2E/+0x2F` flags; words `+0x30/+0x34` = the hint pair that is
  also `K+0x690/+0x694`. The surface word is `0` on asphalt and `0x0300` off track (above), so its low byte is 0 for both.
- The query is `fn = word(word(obj) + 8)` with `obj = word(word(car) + 0x14)`, called `fn(obj, record)` once per wheel from `0x0894DD9C` (`0x0894DE90`), by the placement `0x0894106C` and by `0x08956EF4`; v0 = 1 hit / 0 no road;
  it is a vertical ray down from the given height (from below the road: no hit). From the tick its results matched the game's (-0.267 vs -0.267 m at the grid).
- Body rows: first row `K+0x1C` forward, second `K+0x28` right, third `K+0x34` up; the basis is left-handed (FACTS "Rollovers": f x l = -u).
Not verified: block-size or lifetime guarantees of anything the query touches (see FINDINGS: not frame-neutral from a tick).

## Rollover body box (research 2026-11-08, rollover mod 0.2.0; runtime addresses)

Evidence: the research worktree `build/gt_play` runs on the `rollover` pad route (`--decomp off`), `tools/mod_rollover_check.sh` (`BOX`, `BOXSIZE`, `WMEAS` log lines).
- **Ground under the car.** The four wheel road-query records `word(car + 0x10) + 0x38 * i` (layout: FACTS "Road query and the wheel contact records") keep a valid ground height while the car is on its roof:
  during the tumble `K+0x48` (mean ground height under the body, set in `0x08945F6C` from the four wheel heights at `+0xBC` of `K+0x70+0x118*i`) follows the real road (3.0 -> 3.3 m with the origin at 3.6-3.9 m).
  The mod uses the records whose byte `+0x2C` is 0 (the low byte of the surface word: 0 on asphalt and on off-track terrain `0x0300`, which has a height too; 1 = no road found).
- **Car record** `word(car + 0xC)`: `+0x08` 1.783 = body **width** (the car-car pair test averages it as a radius), `+0x18` 2.442 wheel base, `+0x1C` 1.434 track, `+0x30..+0x3C` = +-0.719 (half track), `+0x40/+0x44` = +0.879 (front axle ahead of the
  origin), `+0x48/+0x4C` = -1.563 (rear axle behind it) on the logged car. The wheel records agree (axle midpoint 0.342 m behind the origin). **Width `+0x08` and height `+0x0C`** (2026-12-27, asm of
  the function that fills the record): both are the car data's halfwords `+0x16` and `+0x18` in millimetres times 0.001, next to the tracks (`+0x1C`, `+0x1E`), and the drag is 0.5 x one float (at +0x29C of another object; the air density, by its place) x (`+0x08` x `+0x0C`) x
  the byte `+0x42` / 100, unless the data gives the area itself (`+0x40`, cm2). **No body length was found**; the rollover mod's box (length 0.8 x wheel base clamped
  1.7-2.6, width track/2+0.12 clamped 0.75-1.1, floor -0.03, roof +0.8 over the origin) is a heuristic, not a game fact. The front/rear order of the wheel records (0,1 front; 2,3 rear) is inferred from the first two sharing the larger axle x.
- **Body rates.** `+0x6F4` = roll about the forward row (FACTS "Rollovers"). Pitch `+0x6F0` and yaw `+0x6F8`: **not established.** The mod logs `WMEAS` lines (world angular velocity from the change of the basis rows over one step,
  projected on f, l, u, next to the three rates). Least squares over 2129 steps of the rollover tumble (2026-11-09): roll rate = 1.46 f + 1.37 u (R2 0.96; the rates are not plain body-axis components), pitch rate = 0.52 l - 0.75 u (R2 0.73),
  yaw rate = -0.22 f - 0.64 u (R2 0.37; |pitch|, |yaw| <= 1.6 rad/s against 10.5 for roll). No clean axis or sign for pitch and yaw; the mod assumes l and u with sign + and writes them back (without those writes the same tumble ends with the origin
  2.57 m up instead of 1.43 m). The basis (f, l = right, u) is left-handed; `bodybox_test` runs the drops with a left-handed basis too.
- **Box response** (measured, shipped defaults): deepest of the 8 box corners vs the ground plane, in the tumble: stock (box off, log measuring only) -1.02 m, box on -0.20 m (the first tilted step; the roof then -0.05..-0.10); origin height over the
  plane 0.64 m stock, 1.43 m with the box (geometry: half-diagonal of the cross-section 1.16 m, a nose corner higher); 62 state lines before the first impact byte-identical with and without the box. Without the speed cap (`box_kick_cap` 20) the origin rises 2.5 m and the body sinks 0.75 m; with the cap the car ends on its roof (stock and no-cap runs end upright).

## Replay recording of the player's input (measured 2026-11-09, analog-pedals 0.2.0; runtime addresses)

Evidence: `tools.disasm 08896780`, the mod's log on the `circuit_analog` route (`tools/mod_pedals_check.sh --replay`).
- `0x08896780(entry, temp, index)` (driver entry vtable slot 0x64) fills the step's input record: live (`entry+0xA8 == 0`) it gets the pad
  record (`0x0892BB10`) and copies it into `temp` with `0x0892B4B0(dest, src)` (calls at `0x088967D4`, `0x08896804`, `0x0889682C`; the
  first two also run `0x0892B440(temp)` and force `+0xE` / `+0xA` to 1). While `entry+0xA9` is set it records `temp` into the replay
  stream `entry+0x70` (`0x08895A88` at `0x08896848`); in a replay (`+0xA8 != 0`) `0x08895544` plays the stream back instead.
- So a value written into the record later (the clamp `0x08948B78`, where analog-pedals 0.1.0 injected) drives the live car but is not
  in the replay. Measured: injected 0.6 throttle, live 0.6; replay 0.0 and the car stands still; injecting into `temp` right after the
  copy: replay 0.6, the car moves (top 14.3 m/s).
- In the recompiled build a hook on `0x08896780` does not wrap the body's calls (a flag set before `call_original` is already clear
  when the copy's hook runs), and hooks on `0x08895A88` / `0x0889608C` never fire (0 calls in the run). With `--decomp off` the copy's
  `$ra` is `0x08896834` (also `0x088967DC` / `0x0889680C` on the other paths); with `--decomp on` it is junk (`0x188`: the decompiled
  `0x08896780` does not set `$ra`), so the mod recognises the copy by its destination only (`temp` of the human's fill, once per fill).

## Money and cars: probe findings so far (2026-11-08, piece 2 of the cheat menu; WIP)

Scratch probe mods (not committed) scanning guest RAM from the vblank tick, `--decomp off`, API-v2 host, save copies only.
- **The live balance is the word at `0x08F6AC00`.** An empty save starts with 100000 there; after `buy.pad` (DeLorean, 42,440 Cr) the same word reads 57560 (scans every 600 vblanks:
  100000 up to vblank 11400, 57560 at 12000). The user's save (copy) reads `0x3B9AC9FF` = 999,999,999 there after loading. Layout around it (words from `0x08F6ABE0`): `+0` value (low word of a 64-bit value),
  `+4` 0 (high word), `+8` `0x00020100` (type/flags of the script value), `+0xC` 1, `+0x10` 2 or 3 (a reference count?). The earlier candidate `0x09069E3C` is **not** a mirror: it holds unrelated, changing heap data
  (scrambled-looking words with the save loaded, strings later). Other words equal to 100000 (`0x08C93968`, `0x08C93A14`, `0x08EF6B5C`, `0x0939A518`...) are constants and never changed on the purchase. The address was the same in an empty-save and in the user's-save
  run (deterministic heap), but that is not proof for every path: a mod must check `+4 == 0`, `+8 == 0x00020100` and value <= 999,999,999 before writing. **Not proven yet:** that a value the mod writes survives the game's autosave and a reload, and that it is what the dealer reads on the next purchase
  (the purchase path did write it: 100000 -> 57560, then the game wrote `GAME.DAT` in `GT_SAVEDATA_DIR` by itself).
- **Persistence probe (2026-11-10, scratch mod, `buy.pad` then `save_garage.pad` on the same savedata dir, `--decomp off`):**
  a write of 500000 at vblank 10000 passed the layout checks and the purchase then took 42,440 from it (457560 in RAM:
  the dealer reads and writes this cell). After a restart on that save the cell read 100000 in both the probed run and a
  control run without the mod (plain purchase: 57560 in RAM, 100000 after the reload). So `buy.pad` ends before any save
  that holds the purchase. **Proven with the game's own save** (`options.pad`: Options, "Save changes?" yes): 500000
  written at vblank 3000, the route saved, and after a restart on that save the cell read 100000 until the save loaded and
  500000 after it (21 samples). The cell is what the game saves; a mod-written balance persists once the game saves.
  The `+8` word is **not** a fixed type: `0x00020100` in a new game, `0x01030000` from the moment the game saves (and in
  every loaded save) in all six probe runs; a writer must accept both and nothing else.
- **Engine add for cars: `0x0881B758(core, 0, code_low, code_high, colour)`** (`core` = `0x0881B068(collection)`, the engine object whose `+0x30` is the record array): refuses (returns 0) when the car already has 10 (`0x0881A8C0`), otherwise sets the record's halfword `+0` to the code, increments the byte `colour + 2`,
  and the counters `core+4` (types, only for a first car of that type) and `core+8` (all cars), and returns 1. The native `MCarCollection::addCar` (`0x0881CDC4`) wraps it and then calls `0x0881AC84` (the newly-gained list). Car code of index i: `0x0893119C(i, buf, 0x100)` writes the label, `0x08930170(buf)` returns the code pair in v0/v1;
  `0x08931090()` is the number of cars. A guest scratch buffer is needed for `buf`: idea, lower the tick context's `sp` by 1 KiB for the tick and offer the space through the API (not built).
- **`0x0894DD9C` (world step) and `0x0890E41C` (world draw) run in the garage as well as in races** (the `save_garage` route: both called in two segments, vblanks 15010..16245 and 17030..17646 on that run), so they cannot tell a race from a menu. In a race the step stops being called when the game is paused (`cheats.pad` + START: the last call came ~10 vblanks after the pause).
  "Never mid-race" therefore needs another signal; not found yet.

## Car to model link: the player's body blobs (verified 2026-11-14, deformation SDK; runtime addresses)

Evidence: probe mods on the `rollover` race route (`--decomp off`, 4 cars), logs read offline; `tools.disasm` of the callers of the blob draw leaf. Not run in a time trial; four cars, all four links checked.
- **Static chain.** `0x08B550A8` (blob draw leaf) has one direct caller, `0x08B5358C(model_entry, ctx)` (draws one 32-byte model entry: blob = word(entry + 0)); that is reached through the thunk `0x08B537CC` from `0x08AF8490` / `0x08AF8BB4(container, index)` (entry = word(container + 0xA8) + index * 32), and those from the display-program interpreter `0x08C426A0` (a bytecode over a container's 48-byte nodes at word(container + 0x30), program at node + 0x18). The containers have the magic **"3LDM"** (`0x4D444C33`) at +0 (a "MDL3" model file); +0x14 = number of 32-byte part entries.
- **Car -> container (measured, 4 of 4 cars).** `0x0889BAB0(a0)`, called once per car per frame: `P = word(a0 + 4)` is the car's view; `word(P + 0xB04)` is its driver entry (the human's has vtable `0x08CC1F60`), `word(entry + 0xC)` is the car object, `K = word(car + 8)`; the car's model container is `word(word(P + 0x20) + 8)` and was the one `0x08AF8BB4` drew in every case (cars 0-3: `0x08F95180`, `0x08FFAB00`, `0x0906C800`, `0x090D1000` for the player in that run). Addresses are per run.
- **Parts.** The player's container had 30 entries (`+0x14 = 0x1E`) of which 20 parse as meshes (formats `0x122` and `0x112`; the biggest: 446 and 398 prim vertices, i.e. the shell). Each blob is normalised to the full s16 range in its own frame (the scale is in the part's node transform), so a contact point has to be mapped per part.
- **The body draw is not inside `0x0889BAB0`.** Draws of a car's blobs happen outside it (all 60,000 logged draws saw no enclosing car call), so the hook cannot mark "drawing the player"; ownership by container is used instead (a container shared by two cars cannot be dented per car).
- SDK: `GT_HOOK_CAR_DRAW`, `draw_car_model`, `model_blobs` (`host/game_state.cpp`, tests `game_state`, `mod_services`).

### Container per car, parts with several vertex arrays (measured 2026-11-14, `rollover` route, 4 cars)

- **One container per car.** The car-draw hook (`0x0889BAB0`) saw 4 cars and 4 different containers: `car 093E7FE8 (player) -> 090D1000`, `093E5EE8 -> 09068080`, `093E3DE8 -> 09002D00`, `093E1CE8 -> 08F9D680`. So a mod may edit the player's container in place and restore it; a container drawn by two cars is still refused by the mod.
- **Entries.** The player's container has 30 entries (`0x090E5B70 + 32 * i`, blob = word(entry)). Only some parse with `parse_blob`: the others have **several VADRs** (`V090EB894 T130 P... V090EC528 T130 P...`) or a format change inside a VADR; blob `0x090EB4D0`, `0x090F1700`, `0x090F3490` (the ones drawn but "missing" from the part table) are entries 13, 22 and 24, not nested lists. Their CALLs only point at texture/material blocks (`0x090E4xxx`, `0x090D4xxx`).
- **Runs.** A run = a VADR (or a VTYPE change inside one) followed by PRIMs that continue it. `gt::mesh::parse_runs` lists the runs of a known format (`0x122`, `0x130`, `0x112`); VTYPE `0x118` (stride unknown) runs are skipped. The player's model has 38 runs, 12 of >= 100 vertices.
- SDK: `model_runs`, `run_vertex`, `run_set_vertex`, `on_switch_off` (`host/mesh_blob.*`, `host/game_state.*`, `host/mod_services.*`; tests `mesh_blob`, `mod_services`).

### VRAM copies of the model parts (measured 2026-11-15, `rollover` route after the barrier hit)

- The leaf `0x08B550A8` is also called with blobs in VRAM (`0x041BC000`..`0x041FFFFF`, 62 distinct in the first 60 logged, plus a few RAM ones): command list AND vertices there (`V=041C...`). Their vertex arrays equal the container entries' (same count, VTYPE and first vertex) for entries `0x090FADD0`, `0x090FB250`, `0x090EFEB0`, `0x090F08B0`, `0x090F1700`, `0x090F2BD0`, `0x090FAC60`, `0x090FAD10`, `0x090F0C20`, `0x090F1020`; the big body entries `0x090EB4D0`, `0x090F3490` and `0x090F1700` are drawn from RAM.
- SDK: `blob_runs` (runs of any blob, e.g. a VRAM one the mesh-draw hook sees) and the mod matches them by content. Container -> VRAM copier not identified.

### Part entries of the model container (measured 2026-11-15)

Entry `i` of the player's container = 32 bytes at `word(model + 0xA8) + 32 * i`: `+0` blob, `+4` its end/first vertex array, `+8` size in bytes, `+0xC` = (vertex count << 16) | primitive count, `+0x10` a pointer into `.data` (`0x08D697DC`, `0x08D69BCC`, `0x08D69C74`...) or 0, `+0x14` (counts), `+0x18` `0x481` / `0x49F` (flags), `+0x1C` `0xCC` or 0. **No bounding box, scale or translation** in the entry: each part is normalised to the full s16 range in its own frame, and the part -> body transform is not in the entry (maybe behind the `.data` pointer, not read). The container header (`+0`): `"3LDM"`, `0x0002A580` (size), `0x090D1000` (itself), `0x80000002`, 6, `0x1E` (entries).

### Car draw matrix: one matrix for every part, the car's box (measured 2026-11-15, `rollover` route, chase view)

- Before each `0x08B550A8` call the display list under construction (cursor = `word(0x08D6CE00 + 0x5C)`) holds `WORLDN` (0x3A) + 12 `WORLDD` (0x3B, a float's top 24 bits): `GT_MOD API draw_matrix` reads the last such block. Every part of the player's car (`0x090EB4D0`, `0x090F3490`, `0x090F1700`, `0x090E8230`, `0x090EA0B0`, `0x090EFEB0`, `0x090FB250`) saw the SAME matrix in the same frame (rows `-0.8919 0 0 | 0 0.6844 0.2205 | 0 0.5871 -1.8218 | 0 0.6964 -4.6005`, slowly changing with the car and the camera).
- Reading: rows 0..2 are the model's x, y, z axes scaled by the half extents of the car's box, times the camera's rotation; the row lengths are **0.8919 / 0.7190 / 1.914 m** = half width, half height, half length of the Peugeot 206 (1.78 x 1.44 x 3.83 m). So the s16 positions of ALL parts are in ONE frame: full s16 range (+-32767) = the half extents. (The earlier belief "each part is normalised in its own frame" was wrong; it made overlapping layers move by different amounts: the roof stripes.)
- Orientation, from the chase camera (looking along the car's forward): local +z maps to view -z, i.e. away from the camera = the car's forward; local +y up. From the matrix alone local +x looked like the car's LEFT, but **front-view probes (2026-11-15) showed the opposite**: vertices with box x < -0.6 appear on the screen's right when the car is seen from the front, i.e. they are the car's LEFT; so **forward = +z, right = +x, up = +y**. (The matrix reading of left/right was wrong, probably a mirrored view or handedness in how the matrix is composed; the probes win.)
- SDK: `draw_matrix` (in a `GT_HOOK_MESH_DRAW` hook), `run_normal` / `run_set_normal` (s8 normals at +4 of 0x122 and +2 of 0x130 vertices). The mod computes the dent in metres in that frame (`deformation/src/deform_logic.*`, unit-tested) and tilts the normals.

## Collision code for dent contact points: static search (2026-11-14) — **NOT FOUND: no contact point, normal or impulse located**

Question (crash-deformation spec, open question 3): does the game have a collision routine whose contact point / normal / penetration a
mod can read? Method: Ghidra 12.1.3 headless (`Decompile.java`, `RefsTo.java`, existing `ghidra/gt.gpr`, no re-import) and `tools.disasm`
scans of every function of the EBOOT (writers of `K+0x6CC..0x6D4`, relocated references to strings, vtable walks). **No runtime run**
(a PR verdict gate was using the heavy slice). Runtime addresses. **Result: the Δv approximation stays the only usable signal**; what was
ruled out is listed so nobody re-reads it. Confidence in each line is marked.

**Observations**
- **Writers of the body velocity `K+0x6CC/6D0/6D4`** (a scan of all functions with `sw`/`swc1` at those offsets): `0x0893E0FC` (body step: gravity
  and the wheel forces, `v += dt * F/m`, mass `K+0x5DC`), `0x0894AA7C` (zeroes `0x6C8..0x6D0`, `0x6F8`, and the force accumulators `0x6A4/0x6B4/0x6B8/0x6C0`
  when the car is nearly stopped, `|0x6C4| < 0.2778 m/s`, and otherwise adds `dt*(0x6B4*row0 + 0x6B8*row1)`), `0x0895A2F8` (only cars with `K+3 == 4`, from
  `0x08958F20`), `0x0893CBCC`, `0x08940610`, `0x08940BF8` (car reset), and the step `0x0894DD9C` itself (`0x0894E1E8`, `0x0894E248`: the world+0x18 copy-back
  and the ground clamp below). **None of them is an impulse from a wall or another car**; no function in `0x08930000-0x08970000` computes a contact
  normal, a penetration depth or an impulse (no function there combines a distance test with a velocity write).
- **`world+0x18` is not a collision solver.** `0x0894DD9C` copies each car's position `K+0x10..18`, velocity `K+0x6CC..`, angles `+0x6FC/700/704`, rates
  `+0x6F0/6F4/6F8`, the hint pair `+0x690/694` and dt (`0x0895549C` = `K+0x4F4`) into a record from `world->vtable[0x18]` (object at `world+0x18`), calls its `vtable[0x1C]`,
  and copies back position, velocity, yaw (`+0x704`) and yaw rate (`+0x6F8`) only. The object is the 0x24-byte class with vtable `0x08CC2F18`
  (constructor `0x088AFA88`, created at `0x088A2EE0`, stored in `world+0x18` at `0x088A2150`): slot `0x18` = `records + i*0x40` (`0x088AF324`), slot `0x1C`
  (`0x088AF9F4`) loops `0x088AF3C8(i)`, and the per-car update `0x088AF350` does `rec[0..2] += rec[+0x38] * rec[+0xC..]` (position advanced by a velocity
  and a time). With `world+0x18 == 0` the step does the plain `pos += dt*vel`, `yaw += dt*yawrate`. *(Inference, medium: a replay / dead-reckoning
  buffer; its users were not traced. In either reading it only moves cars along their own velocity.)*
- **The car-pair loop `0x0895F7C0` (called by the step, `0x0894E4D8`) is not contact resolution.** It zeroes `K+0x67C` of every car, then for each pair of live cars
  (skipping cars where `0x08955774` answers 1; skipping pairs whose byte `+0xC & 0x10` differs) takes the distance of the two origins and skips pairs farther than **200.0**
  (`0x4348` in `0x0895F95C`), calls `0x0895F4EC(a, b)` both ways (second only when car b's `K+3 != 4`), then clamps `K+0x67C` to 1.0. `0x0895F4EC` reads the
  5-slot position history ring (`K+0x618 + 0x3C*i`, head `K+0x678`, counter `K+0x679`, tick `K+0x67A` 1..20, filled by `0x0895F3BC`), tests a closest-approach parameter
  in `[0, 1.1]` against a radius `(car_record+0x8 of both)/2 = 0.5*(1.783+1.783)` and **only stores to `K+0x67C`**. `0x089572C4` copies `K+0x67C` to `K+0x680` and
  weights the drag coefficients (`car_record+0x1400..1408`, `K+0x37C`) with `1 - K+0x67C`. *(Inference, medium: `K+0x67C` is a slipstream / drafting
  factor behind another car; the stores and the reader are observed, the name is not. No normal or point is kept.)*
- **`HIT_WALL`, `HIT_WALL_HARD`, `HIT_CAR`, `HIT_CAR_HARD`, `CRASHCAR`, `CRASHWALL`, `ALONGWALL`, `COURSE_OUT`, `PYLON`, `SPIN_*`** are **Adhoc enum names**, not engine symbols: name/value
  pairs in `.data` (`CRASHCAR=1, CRASHCAR2=2, CRASHWALL=3, ALONGWALL=4, SHORTCUT=5` at vaddr `0x4d8628`; `COURSE_OUT=1, HIT_WALL_HARD=2, HIT_CAR_HARD=3, HIT_CAR=4,
  PYLON=5, HIT_WALL=6, SPIN_FULL=7, ...` at `0x4d88c0`; strings at `0x49a648`, `0x49aa34`), reached through the script binder, no code references them directly.
  They name penalty classes of the Adhoc rules; the code that classifies a hit was not located (the Adhoc side may read a native that is not among those searched).
- **`disable_collision`** (`0x08C9CD6C`, bound at `0x08848018`, native at `0x0884A7EC`) reads/writes the byte **`word(obj)+0x55`** through `0x088D4DD4` / `0x088D4DE4`;
  the readers of that byte in the physics code were not found in this pass (`0x088DDB6C` and `0x088E0CB8` only serialise it for the script). So it is a script-visible
  flag whose effect on the pair loop is **unverified**.
- Wheel structs are `K + 0x70 + 0x118*i` (`0x08955300(car, i)`; `+0x54` load, `+0xD8/+0xE0` forces); the body integrator `0x0893E0FC` builds the force vector only from them
  and gravity. A barrier hit (FACTS "Rollovers": -8.3 m/s lateral in one step) therefore has to arrive through these terms, the road/terrain query (`word(word(obj)+8)`, wheel
  records `word(car+0x10)+0x38*i`) or a virtual call of the step that was not read (`jalr` at `0x0894DE20`, `0x0894DEC0`, `0x0894DEE0`, `0x0894E0CC`, `0x0894E170`, `0x0894E1BC`,
  `0x0894E548`). **Not established.**

**What a mod can use per step (no contact point exists in the state)**
- The state at the **next** call of the step hook is the previous step's result (FACTS "Cheats": no post-step read). Keep `v_prev` (`K+0x6CC..6D4`) and `speed_prev` (`K+0x6C4`);
  `dv = v - v_prev` in world axes, rotate into the body frame with the rows `K+0x1C/0x28/0x34`: forward component = frontal load, lateral component = side load; the wheel records'
  surface word (`0x300` off track) and the yaw-rate jump (`K+0x6F8`) tell wall from ground, but car-vs-car vs wall needs the other cars' positions (distance below ~`car_record+0x8`).
  A contact **point** can only be approximated: `-dv` direction in the body frame, at the body surface (box from the wheel records, FACTS "Rollover body box"). Confidence: high that
  this is all the state offers, medium that the engine has no exact point (the unread virtual calls above could hold one).

**Not done / next if the exact point is wanted**: (1) a `GT_RAM_DUMP` pair of one step before and after the barrier hit, diffed over the 0x2100-byte car slot, to see which fields
change in that step; (2) read the virtual calls listed above (the controller object `world+0x10`, `0x08946EC0`, `0x0894A15C`, `0x0894F6C8`, `0x0894E9C0`, `0x0894B310`, `0x0895DD80`).

## Rollover physics research (2026-11-18, spec `2026-11-18-rollover-physics-design.md` step 0; runtime addresses)

Evidence: throwaway probe mods (not committed) on the `rollover` pad route, `--decomp off`, headless; frames of the same race moments compared byte for byte and read as pictures.
**Observations** first, then what they decide.

**1. Is writing the pose at `GT_HOOK_CAR_DRAW` enough to show it? No: it changes nothing on screen.** A probe wrote roll 3.0 rad (position and yaw kept, basis rows and Euler angles consistent) on the
car at the grid, steps 150-260, in four variants: none (`f0`), before the world step only (`f1`), before the step and again at `0x0889BAB0` before `call_original` (`f3`), at the car draw only (`f2`).
- `f1` and `f3`: the dumped frame at the same vblank is **byte-identical** (`cmp`): the draw-point write has no effect on the picture.
- In both the picture shows the world (the chase camera follows the car) rolled ~30 degrees, not 172: the game's step clamped the roll (tilt clamp 0.611 rad, then the springs; K+0x700 read 0.524 at
  the first mesh draw of the car) and the camera and the car's model matrix (`draw_matrix`) were built from that **post-step state, before the car-draw hook runs**. The same matrix is seen in `f1` and `f3`
  (12 floats equal at steps 140, 200, 240), the K the hook then saw (`eul` roll 3.0) is not what was drawn.
- `f2` (draw-time write only): the picture differs from `f0` (the car's roll in the picture comes from the next step's clamp of the persistent 3.0), again not a 172-degree car.
- So the state the renderer (camera included) reads is K **after the world step**. The mod therefore writes the simulated pose **before** the step with the tilt clamp lifted (`tilt_free`), so the game's step
  leaves it almost as written (rates zero: no rotation added), and what is drawn is the simulation's pose plus one step of the game's own motion. A write at the car-draw hook adds nothing and is not used. A post-step
  hook that rewrote K before the camera reads it was not looked for (the camera/view update that precedes `0x0889BAB0` was not identified); the in-game check (`kd`: the pose the game reports at the start of a step
  against the one written) measures how much the step moves the pose.

**2. Road query at arbitrary points: not offered (`ground_height` is not in API 7).** `call_guest` is allowed only from the vblank tick (it refuses hooks), where the road query is known not to be
frame-neutral (docs/FINDINGS.md "`call_guest` of the road query from a mod tick is not frame-neutral": byte-identity runs diverged with the query run and its result ignored). Not re-measured. The simulation uses the plane
through the four wheel records' ground heights (`car_wheel_contacts`), the same as the body box of rollover 0.2-0.4.

**3. Angular rates.** The rate fields (`+0x6E4/6E8/6F0/6F4/6F8`) are not clean body-axis components (FACTS "Rollover body box": R2 0.37-0.96 against the basis change). `car_set_pose` writes **zero** in all five, the only
value proven to leave a written pose alone in the next step (FACTS "Car body state": restoring a pose); the simulation owns the angular velocity and the game is only told the pose. `angular_velocity` is validated and unused.

**4. Barrier geometry.** No new Ghidra pass (not cheap; the 2026-11-14 static search, FACTS "Collision code for dent contact points ... NOT FOUND", stands). A barrier hit enters the simulation as the
velocity change the game's own collision gave in one step (`dv`), applied as an impulse `m dv` at a point on the hull side (the direction of `-dv`, `hit_height` of the way up from the floor).

**5. The Euler convention** (asm of `0x0893C3E4`, read 2026-11-18; transcribed in `host/game_state.cpp` `euler_to_rows`; proven by a round trip over 34 112 angle triples including the poles, `host/tests/game_state_test.cpp`).
`s`/`c` = sin/cos, indices 1 pitch (`K+0x6FC`), 2 roll (`K+0x700`), 3 yaw (`K+0x704`): forward row `(-s3 c1, c3 c1, s1)`, right row `(c3 c2 - s1 s2 s3, s3 c2 + s1 s2 c3, -c1 s2)`, up row
`(c3 s2 + s1 c2 s3, s3 s2 - s1 c2 c3, c1 c2)`. Yaw 1.571 gives forward `(-1, 0, 0)` (the race start's velocity direction), up.z = `c1 c2`, and the basis is left-handed (forward x right = -up) at every angle.
The inverse is unique for pitch in [-pi/2, pi/2]; at the pole (forward vertical) yaw and roll are one degree of freedom and the host puts it all in yaw.


## View cycle: the game's SELECT list (2026-11-20, extra-cameras mod; static reading + one probe run, `--decomp off`)

- **Scene object S** (the a0 of `0x08928A80`, FACTS "Camera and the world-matrix upload"): `S+0x1F70 + 4 * i` (i = 0..12) are the 13 camera objects (`S[0x1F70]` is S itself, the chase camera), `S+0x1FA4` the active one, `S+0x1FB4` the previous one,
  `S+0x1FA8` / `S+0x1FB8` the index / mode set by `0x08927148(S, index)` and `0x08927550(S, mode, ...)`, `S+0x1FCF` a lock byte (non-zero: nothing changes).
- **A view list** `{+0 entries (8 bytes each: camera index, parameter), +4 count, +8 position, +0xC previous position}`. `0x08927D14(S, list)` (`tools.disasm 08927D14`; decompiled emitter form in `src/game/unsorted/hot_batch_294.cpp`, not registered):
  tests the input device (`0x089273D8(S)` -> object; vtable slot `0xC` with button id `1`, else `0x40`), and, when it fires and `S+0x1FB0 >= 0`, moves `list+8` by -1 (button `0x40` held) or +1, wraps over `list+4`, calls `0x08927BE4`, then
  `0x089274C8(S, list)`, which stores `S[0x1F70 + 4 * entries[pos].camera]` into `S+0x1FA4` (and `S+0x1FB4` = the old one, calls the camera's vtable slot `0x18` with the entry's parameter), then `list+0xC = list+8`.
- **Which calls are dispatched** (probe mod hooking `0x08927148`, `0x08927550`, `0x089274C8`, `0x089281E4`, `0x08927D14`; `chase` route = the race and three SELECT presses): `0x089274C8` is called 4 times in the run: once from `0x08928278` (mode change)
  and **three times with `ra = 0x08927E1C` (the call inside `0x08927D14`), one per press** (list `0x09415F84`); `0x08927D14` itself logged no position change, i.e. it is reached in-unit (no hook sees it). So the mod hooks `0x089274C8`: `pos != prev` is a press.
  (The probe's `vblank_index` was 0 because a v1 probe has no tick; the correspondence press <-> call is by count and by `ra`, confirmed by the mod's `CYCLE` lines in `tools/mod_cameras_check.sh --cycle`.)

## Mechanical damage: what moves the car (measured 2026-11-19, mechanical-damage mod, `rollover` route, `--decomp off`; runtime addresses)

Evidence: the mod's per-step log (`GT_MOD_DAMAGE_LOG=1`, `tools/mod_damage_check.sh`); the route holds the accelerator from the race start (the pedal reaches 1.0 at step ~767).
- **The pedal float `K'+0x530` is ramped between world steps**: the logged value before and after each step is the same, and it moves 1/15 per step toward 0 or 1 (0.200, 0.267, ... 1.000 on a press; 1.000, 0.933, ... 0.000 on a release).
  Written scaled (x 0.62) before a step with `car_set_state` it changes **nothing**: speed at steps 850 / 1000 / 1090 identical to the undamaged run to 3 decimals. The drive chain (`0x0894E9C0`, the block at `0x0894FD00-0x0894FDE0`
  that stores `+0x534` from `+0x530`, the speed `+0x6C4` / `+0x6C0` and the table at `word(unit)+0x3A8..0x3B0`) derives its own effective throttle `+0x534` inside the step. A scaled pedal left in place compounds: the ramp adds 1/15 to the
  scaled value, scaling again pins it (0.62^n -> 0.175 measured).
- **Velocity and speed written BEFORE the step are integrated** (the cheats mod's nitro does it): bleeding `(1 - s) x` the previous step's engine gain before each step gives the net gain `s x` the undamaged one.
- **Sign of the yaw rate:** `+0x6F8` > 0 turns the car to ITS LEFT (forward = (-sin yaw, cos yaw); at yaw 1.571 forward = -x and right = +y, so a positive rate moves the car toward -y); the mod subtracts the bias for a hit from the right.
- **A yaw-rate bias added after the step persists**: `rates[4]` (`+0x6F8`) + bias x gain / 60 per step (bias 0.06, gain 6) gave 0.026 / 0.035 rad/s at 11 / 17 m/s with full alignment damage (the mod uses gain 10).
- **A speed cap written after each step holds**: with cap 25 m/s the logged speed sits at 25.04 (the engine's gain of the next step, 0.04 m/s, on top).
- The undamaged run is deterministic step for step (the same speed at the same step number in two runs, `--decomp off`): comparisons are by steps since the accelerator was pressed.
## Mod draw API: Step 0 research (2026-11-18, spec `2026-11-18-mod-draw-api-design.md`; runtime addresses)

Probes (research-only, raw guest addresses, deleted after use: not kept in the repo as mod examples; see git history of PR 667); `tools/mod_draw_probe/probe.cpp` is the API probe, runs of the `chase` route (`--decomp off`, vblank 18500 = chase view,
frames dumped every 30 vblanks, GE trace `GT_GE_LOG=18500`). The machine ran at load average 40-70 during all of it: times below are upper bounds.

**1. Overlay cost, ~200 primitives** (`build/mod_draw_raster_tests bench`: 60 text lines of 14 characters, 100 rects, 40 lines, 30 passes after a warm-up):

| output | mean | worst |
| --- | --- | --- |
| 480 x 272 | 0.62 ms | 0.87 ms |
| 960 x 544 | 2.30 ms | 3.16 ms |
| 1920 x 1088 | 7.83 ms | 8.98 ms |
| 3840 x 2176 | 34.6 ms | 39.5 ms |

It runs on the picture worker (lcs patch 0070's design), never on the present thread: up to 1080p one pass fits a 60 Hz frame, at 4K a telemetry overlay that changes every
vblank lags (the presenter shows the newest finished picture, the game is never blocked). The present thread only copies the finished picture into the staging buffer and
uploads it when its version changed (1080p: 8 MB, ~1 ms); an identical resubmitted list keeps its version (no rasterization, no upload). A mod that wants 4K smoothness should
draw fewer text lines or let the host rasterize at a capped size (not done).

**2. Where the HUD begins in the display list** (probe on the two matrix-upload leaves, FACTS "Camera and the world-matrix upload"; one frame at vblank 18500, chase view):
- A race frame is ONE display list (`0x08D20490`, 6725 `PRIM`s in the GE trace, 97 % of them reached through `CALL` of model blobs). The 3D scene is every draw after a **perspective**
  projection upload (`0x08B59194`, cmd `0x3E`, `m[11] = -1`, `m[10] = -1.002`; `m[14]` = -2.687 for the world pass and -67.163 for another pass, FACTS "Draw distance").
- The **last projection upload of the frame is orthographic**: `m[0] = 0.004 (2/480)`, `m[5] = -0.007 (-2/272)`, `m[10] = -0.020`, `m[11] = 0`, `m[14] = -1`, `m[15] = 1`, at list offset `+0x1E08` from the
  frame's first world upload, followed by 7 world uploads (the HUD elements) and the textured sprites of the HUD (RAM textures `0x09EF....`, `0x0916....`, `0x093E....`; the scene's textures are in VRAM
  `0x04......`). Order seen: `WORLD x1, PROJ (persp), MATRIX 0x40, WORLD x1, PROJ, WORLD x3, PROJ, WORLD x60 (the cars and the scenery), PROJ, WORLD x7, PROJ (ortho) ...HUD`.
- So the grade can stop at the projection switch: everything drawn before the first orthographic projection of the frame is the 3D scene (the sky, track and cars), everything after is the HUD
  (the trace's `fb` field printed 0 for every prim, so which render target those HUD prims draw into, the display buffer or the offscreen 0x0CC000 buffer of FINDINGS "GPU: menus magnified, HUD behind a
  black layer", was not read: the projection switch is the marker either way).
- **Not implemented:** the present-pass grade (API 8 `scene_grade`) grades the finished picture, the HUD included. Excluding the HUD needs the GPU backend to grade its colour target when the
  first orthographic projection of a frame arrives (a render-pass split in `ge_gpu_backend_vulkan.cpp`) and the software renderer to grade its framebuffer at the same GE command. The marker is known;
  the work is the backend split.

**3. Car draw replay: WORKS** (a throwaway probe, API 5 only, `chase` route, frames compared with a run without the probe, GE trace at vblank 18500):
- In a `GT_HOOK_MESH_DRAW` hook, for a part whose `draw_matrix` looks like the car's box (three orthogonal rows 0.892 / 0.719 / 1.914 long = half extents of the player's Peugeot, translation (0, 0.70, -4.60) in view space in the
  chase view): `call_original`; append `WORLDN (0x3A000000)` + 12 `WORLDD (0x3B000000 | float_bits >> 8)` at the list cursor `word(0x08D6CE00 + 0x5C)` with the translation row shifted by +2.5 m in
  VIEW space, advance the cursor by 52; restore a0 (the blob); `call_original` again; append the original matrix again; set v0 = the cursor. Result: a second, correctly lit and textured copy of the
  car 2.5 m to the car's right, the HUD and the rest of the frame unchanged (7286 prims in the list vs 6725; ~100 replayed part draws per frame, 380 k in a 420 s run, no slowdown noticed).
  Because the view is folded into WORLD on the CPU, a shift of the translation row is a shift in view space; a pose in the physics frame needs the camera (FACTS "Camera", `S+0x10`) to map it.
- Pitfall: the leaf clobbers a0 (FINDINGS 2026-11-18). No list-space check exists in the leaf (`0x08B550A8` has no bounds test); 28 extra words per replayed part were fine.
- Translucency (stencil ref 0x80 screen-door, or a host blend) was **not** tried; the pose mapping, the car-part identification (blob membership through `model_blobs` / `blob_runs`, as the deformation mod does) and alpha are what
  `draw_car_pose` still needs.

## Synthetic scripted imports (2026-12-21)

- NIDs: sceKernelDelayThread `0xCEADEB47`, DelayThreadCB `0x68DA9E36`, sceIoWrite `0x42EC03AC`, sceIoRead `0x6A638D83` (scripted); WaitSema `0x4E3A1105`, WaitSemaCB `0x6D212BAC`, SignalSema `0x3F53E640` (recordable, scripted when refused).
- Import stubs seen in the pilots: `0x08C7AA20` = sceKernelWaitSema, `0x08C7AA08` = sceKernelSignalSema, `0x08C7A988` = sceKernelDelayThread.
- `0x08AEED10`: globals at `0x08D41AD0`: +0x4F0, +0x4F4, +0x4F8 semaphore ids, +0x500 record ring (32-byte records), +0x504 its length (0 in every scene), +0x508 write index, +0x510 counter.

## Signatures of the functions (2026-12-25)

`tools/signatures.py` computes them from the asm into `config/signatures.tsv`; a second script, written apart on the text of the
disassembly, gives the same arguments and results for 35,965 of the 35,987 decompiled functions, before the results that open functions
declare are added (18 of the others differ only in what a
callee behind a pointer is taken to read).

- Every caller is known for 14,195 functions of 36,009: something calls them directly and their address is in no relocated data word and in
  no `lui` / low half pair.
- For 7,489 of those no caller reads `$v0`, `$v1` or `$f0`, not even by returning it: they return nothing, whatever their registration says.
- 3,483 functions with callers nobody knows are registered with a result that some path to their return never sets (nor any callee on it), so
  the register holds what was there by chance and they return nothing either. Of all functions whose result a known caller does use, only 3 can
  leave it unset: `08804514` (empty), `08B62260` and `08B733F0` (the end of a catch), so the rule fits the code the compilers wrote.
- 5,968 functions may hand an argument on to a callee behind a pointer; the table gives both counts.
- 355 functions read an argument register that some caller never set (for 280 of them, no caller does): the copy of an empty object, such as the
  comparator of a `lower_bound` (`08C40C04`), or the save area of a function with `...`. They are no parameters, nor are they in the callers
  that only hand them on. With them out, the calls in `src/` that pass fewer arguments than the callee takes go from 2,411 to 1,371 of 64,928.
- 32 functions have no path to a return (they end in a throw or an abort), e.g. `08AD093C`, `08B17104`, `08B5A960`.

## What the host answers to the game (2026-12-28)

- The game imports 329 functions of Sony's libraries. Until 2026-12-28 the host answered 228 of them; a call to one of the other 101 stopped the
  program ("Missing HLE import"). Now it answers all: `.venv/bin/python -m tools.host_answers` prints those that it does not, and a tool test runs it.
  *(verified: the ELF's `.lib.stub` table against the sources of `gt_host_objs`. A search in `host/` alone gives 122: 21 of the answers of `sceSasCore`
  are in lcs-recomp's `lcs_sas.cpp`, which is compiled in too.)*
- Where the 101 are: network 45, sound 17 (MP3 11, `sceSasCore` 5, `sceAudio` 1), modules 13 (8 of them `scesupPreAcc`), files 9, dialogs 9, USB 4, and one each of
  memory, threads, alarms and fonts.
- 74 of them are for things that this host does not have, and give the error of Sony's library for it (`host/absent_answers.cpp`, each with its file and
  line in PPSSPP v1.20.4). The first one that the game calls on each way in says no: `sceNetAdhocctlInit` and `sceNetApctlInit` (the wireless switch is off,
  as `sceWlanGetSwitchState` already says), `sceUsbStart`, `sceMp3ReserveMp3Handle`.
- Making, renaming and deleting files is for real, but only inside the folder of the saved games (`host/saves_folder.cpp`).
- The console's own message and network dialogs are not drawn: the message goes to the log and the dialog closes as if the player had pressed cancel
  (`host/utility_dialog.cpp`). The game asks for the message in `08ACC2BC` / `08ACC504` and for the network in `08ACBACC`.
- The game's program, as `sceKernelQueryModuleInfo` gives it: 2 parts, 0x47723C bytes of code, 0x66036 of data, 0x95F0C of variables that start at 0.
  *(measured: `own_module_tests extracted/EBOOT.elf`)*

## How the game registers the classes of its scripts (2026-12-30)

- `ClassRecord_enlist` (`08A92114`) gets a record, the name of the class as text, the bytes of an object, and three functions (one makes the class, one fills it, one ends it). It is called 199 times, once for each class.
  *(verified: read from the program by `tools.classes`; `config/classes.tsv` has them all)*
- The class is kept 0x14 bytes after its record. The place `0x24` of the method table (`get_class`) gives it, and each class has one table. The function that fills a class asks for the one of its parent; only `hObject` has none.
  *(verified: the 198 parents are the ones that the running game has in memory at +0x38 of each class)*
- The bytes are the size of the whole object. *(verified: in the 136 classes whose allocation is in the code, the same number is asked for)*
- All the classes have the same meaning in the first places of the method table: 00 destroys, 04 destroys and frees, 14 gives the size of the object, 24 its class, 30 to 58 its value as each type of number, 70 and 74 read and write an item,
  7C is the length. `config/class_places.tsv` has them with what each one rests on. *(verified: place 14 gives the registered size in the 199 classes; place 04 calls one function more than place 00 in all of them)*
