# Reverse engineering — REA, Ghidra, PPSSPP, and names

> Part of `AGENTS.md`, kept in its own file so `AGENTS.md` fits the 32 KiB Codex reads by
> default. Its rules bind all the same: `AGENTS.md` lists the hard ones in *Rules by topic* and
> says when to read this file. Edit the rule here, not a copy of it.

## The target you open

Always the **decrypted ELF** (`extracted/EBOOT.elf`, SHA1 `8746583f…94b0`), never the encrypted
`EBOOT.BIN` and never `BOOT.BIN` (zero-filled). Check the hash before trusting any analysis — a
different file gives confident, wrong answers.

## REA (MCP) — not usable on the EBOOT yet

**REA 6.2.0 rejects MIPS ELFs** ("unsupported ELF architecture", whitelist x86/x86_64/ARM/ARM64 —
FINDINGS), so it cannot open `extracted/EBOOT.elf` with any provider. Until a REA release admits
`e_machine` 8, the game binary is analysed with **Ghidra directly** (next section). What follows
applies to whatever REA *can* open, and to the EBOOT the day it can:

- Invoke the **`reverse-engineer-anything`** skill first; it routes the question to the right tool:
  `open_binary` with the absolute path, then focused tools — `search_strings`, `search_procedures`,
  `procedure_pseudo_code`, `procedure_assembly`, `xrefs`, `procedure_callers` / `procedure_callees`,
  `read_bytes`.
- **Requires the Ghidra provider** — see `CLAUDE.md` (registration with `GHIDRA_INSTALL_DIR`) and
  [toolchain](toolchain.md#ghidra--ghidra-allegrex) (ghidra-allegrex for Allegrex/VFPU/PRX). Without
  ghidra-allegrex, treat any VFPU region and any relocation-dependent pointer as unknown.
- **Summary first, then focused follow-ups**; never repeat an identical call. Big results
  (`binary_session` is ~200 KB) are read with `jq` from the saved file, never inline.
- **Every conclusion separates observation, inference and unknown**, and cites the REA Evidence IDs.
  Pseudocode is an analysis artifact, not source.
- **Annotations made in REA** (`set_address_name`, `annotate_native_function`) are session state. What
  is worth keeping goes to `config/symbol_addrs.txt` with its evidence; the REA session is disposable.
- **One open binary per session, `close_binary` when done.** The Ghidra JVM REA starts is outside any
  `systemd-run` scope you create — see `AGENTS.md` § memory cgroup.

## Names from the Adhoc bridge

`config/symbol_addrs.txt` starts from GT's own Adhoc native registrations (each script-callable
function is registered with its name). Regenerate after improving the extractor:

```bash
systemd-run --user --scope -p MemoryHigh=11G -p MemoryMax=12G -p MemorySwapMax=0 -- \
  env JAVA_HOME=/usr/lib/jvm/java-27-openjdk MAXMEM=4G tools/ghidra/ghidra_12.1.3_PUBLIC/support/analyzeHeadless \
  ghidra gt -process EBOOT.elf -noanalysis -readOnly -scriptPath tools/ghidra_scripts \
  -postScript AdhocNatives.java $PWD/recomp/analysis/adhoc_natives.tsv 0x382fb0 0x383108
.venv/bin/python -m tools.adhoc_symbols recomp/analysis/adhoc_natives.tsv > config/symbol_addrs.txt
```

Hand-made names go in the same file with their evidence; a generated name that turns out wrong is
fixed in the generator or overridden there, never in a second list.

## Ghidra directly — the current engine for the EBOOT

Repo-local Ghidra 12.1.3 + ghidra-allegrex v21.4 (`tools/setup.sh --with-ghidra`). Headless import +
analysis + a probe script is in `AGENTS.md` § Commands (~154 s); it picks the **PSP Executable (ELF)**
loader and the **`Allegrex:LE:32:default`** language by itself, finds 23,208 functions and decodes
VFPU (FACTS). The GCC exception analyzer logs ~389 "Error creating LSDA" lines — noise, see FINDINGS.
For long interactive sessions (struct editing, data types), the same Ghidra's GUI (`ghidraRun`). The Ghidra
project (`ghidra/`, gitignored) is an **exclusive resource**: one process holds its lock. Export what
matters (names, types) to the repo's text files; the `.gpr`/`.rep` is never the source of truth.

## Addresses — two spaces, one offset

- **ELF vaddr (base 0)** — what FACTS, `func_XXXXXXXX` names and `config/symbol_addrs.txt` use; it
  is stable whatever base a loader picks.
- **Runtime / guest address** — what PPSSPP, cheat databases, PSPRecomp's guest memory (to verify)
  and Ghidra-with-base-`0x08804000` show:
  `runtime = vaddr + load_base`, with `load_base` = **`0x08804000`** — measured in PPSSPP 1.20.4 on
  2026-10-09 (FACTS § Runtime).
- Always say which space an address is in when you write it down.

## Naming — a name needs evidence

A name is a claim. Acceptable evidence, strongest first:

1. **Import NIDs** — `.rodata.sceNid` + `.lib.stub` resolve to Sony function names through psplibdoc;
   these are exact.
2. **Strings the code uses** — assert messages, log formats, file names (`adhoc_system.cpp`,
   `MMenuGameObjectManager.cpp`, `sgx*.c` are in the binary).
3. **Adhoc bindings** — the native side registers functions the scripts call; OpenAdhoc's script
   source gives their names. *(Hypothesis to confirm on the first binding table found.)*
4. **Decompiled neighbours** — a callee whose role is fixed by its already-decompiled callers.
5. **Runtime observation** in PPSSPP (what changes when it runs).

Format in `config/symbol_addrs.txt` *(planned)*: one symbol per line with a trailing comment holding the
evidence, e.g. `sceKernelDelayThread = 0x004768A0; // NID 0xCEADEB47 (psplibdoc)` (illustrative line,
address not real). Unknowns keep `func_XXXXXXXX` / `D_XXXXXXXX` (ELF vaddr).

## External sources — useful, not authoritative

- **Nenkai's GT Modding Hub** (<https://nenkai.github.io/gt-modding-hub/builds/gtpsp/>): GT PSP is a
  stripped GT5-branch engine (`gt5m`), little-endian formats, single EBOOT, "next to no leftover debug
  functionality".
- **OpenAdhoc** (<https://github.com/Nenkai/OpenAdhoc>): script-side source, 100 % for GT PSP.
- **GTAdhocToolchain** (<https://github.com/Nenkai/GTAdhocToolchain>): Adhoc bytecode v12 compiler and
  disassembler.
- **CWCheat/PPSSPP patches** for UCES01245 exist (hub) — runtime addresses, convert before use.
- **Other LLMs, forums, press** — leads only. The binary decides; a claim enters FACTS after it has been
  checked against our ELF.

## PPSSPP — the runtime oracle

Not installed yet. Use: `PPSSPPHeadless --debugger=<port>` (websocket debugger, breaks at start) or the
GUI with "Allow remote debugger". Feed it the user's ISO from `game_files/`, never a copy inside the
repo. A PPSSPP instance is an exclusive resource (one agent per instance/port). Details of runtime
checks: [runtime verification](runtime-verification.md).

### Whose is this function (`config/classes.tsv`)

The game names 199 classes itself (`mWidget`, `hString`), with their method table, parent and size. `tools.classes --check` reads them from the program again; `--structs` gives their structs the name and lists the
ones that fit no class. A struct that a parent and its child share is on that list on purpose: do not name it after one of them.

### What the game registers with a name (`tools/registered.py`)

`tools.registered --write` adds to `config/names.tsv` the attributes and methods that the game registers for its scripts, what makes, fills and gives each class, and the methods of the places in `config/class_places.tsv`.
To name a place of the method tables for a whole family of classes: read it in several classes, add its line, and run it again, then `tools.names --write`.

### Functions that every class has in the same shape (`tools/shape_names.py`)

One line of `config/shapes.tsv` names all the functions of a shape: an example, a function that it calls (by its word), and the word for this one. The class comes from the function called. Run
`tools.shape_names --write` and then `tools.names --write`. It also finds the constructors. A class that nobody knows is `Class_` and its method table; `tools.progress` counts those apart.

### The classes of the C++ library (`tools/library_names.py`)

The program keeps the type names of 59 classes of libstdc++ and libsupc++ (`St9exception`): the word before a method table points to the type, and the type to its name. `config/library_places.tsv` has the
method of each place, in the order of the public library. `tools.library_names --write`, then `tools.names --write`. The game's own classes have no type names (FACTS).

### Names that a model wrote (2026-12-30)

About 14,000 names of `config/names.tsv` say `read by a model` in their evidence. Claude Sonnet 5.6 wrote them, from the functions that call nobody upwards, with the code and three calls of each. Then
another model (DeepSeek V4.1 Flash) got part of the functions (about 2,600 of the names that are in the table) with three names, or three wrong ones, and chose; it chose the same name 97 times of
100, and a name that it did not choose was left out. The evidence
says when it read that one (`a second one chose it among three`) and how sure the first was. The functions with 20 callers or more were read by hand.

**They say what the code does, and not that the game calls it so.** A name with a doubt is changed in the table. Left out: what the model called a guess, a name without a class that more than three functions
would have, and the constructors and destructors of nobody knows what.

### The fields that the game itself names (`tools/field_names.py`)

A function that the game registers as the one that loads, reads or writes an attribute says which field it is, when the value comes from one field of the object or goes there: `self->scale_x`. The tool writes
`field` lines in `config/types_by_hand.tsv`, with the functions that say it, for the structs of the class and of its children (`tools.classes --join` joins the structs of a class first). A flag inside a
word, a field of a part, and a value that is looked up on the way (`operation_type_name` keeps a number) give no name. `--write` also changes the sources, where the compiler misses the old name.

### The fields that a model named (2026-12-30)

About 6,000 `field` lines of `config/types_by_hand.tsv` say `read by a model` or give what the model saw. DeepSeek V4.1 Flash got each field of the structs that three functions or more use, with the lines of the functions that read and write
it. In a second pass the same model chose among several names without knowing which one was the first: the same one 96 times of 100. When all the names on offer were wrong it said so 75 times of 100,
so a doubt is worth reading. The fields of `CarState` were read by hand. `tools.field_names --from FILE --write` takes such a list (struct, field, name, why) and leaves out the names that
say nothing, two fields with one name, and structs that no function receives.

### The variables of the program (`config/global_names.tsv`)

`tools.global_names --write` puts the names in `config/globals.tsv`, its headers and the sources; `--from FILE` adds more (address, name, why). A name keeps the word in front (`g_`, `data_`, `table_`,
`methods_`), so it never hides behind a variable of the function. 199 tables of methods have the class of `config/classes.tsv`: `methods_of_mWidget`. About 1,300 variables that two functions or more use were
named by DeepSeek V4.1 Flash. In a second pass it chose the same name in 1,058 of 1,079, and when no name was right it said so 247 times of 273. The others keep their address.

### Giving a function a name (`config/names.tsv`)

One line for each: address, name, class (`-` for none), kind and evidence. Three kinds, always counted apart: `game` (a text or a table of the program says it), `library`
(its source is public: libstdc++, newlib) and `ours` (what its code does, in our words). Then `.venv/bin/python -m tools.names --write` puts the name in every source that
defines, calls or mentions it, and `--check` says whether the table and the sources agree. Never rename by hand. After a conflict: take main's sources and run `--write`.
`.venv/bin/python -m tools.same_code --base COMMIT` has to say `same` for every function afterwards; run it once with all the files, it shares the work out by itself.
A name that comes from what a function does is read twice, and the function is called when there is a doubt: comparing instructions says nothing about a name (FINDINGS, `08B52A48`).

