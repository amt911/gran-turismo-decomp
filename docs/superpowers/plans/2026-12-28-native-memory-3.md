# Native memory, part 3: variables, text and tables

**Goal:** the code says `g_08D69174` and `text_08CDB1A0`, with their types, where today it says `word(game, 0x08D69174u)` and a number.

**Spec:** [native memory](../specs/2026-12-28-native-memory-design.md), approved by the user on 2026-12-28.

**Measured (2026-12-28, after part 2):** the sources write 32,456 addresses of data, 12,402 different ones.

| Where | Addresses | What they are |
| --- | --- | --- |
| `.rodata` and its parts | about 8,700 | 7,132 in the first, mostly texts and constants; 1,110 method tables in `.rodata.0012` |
| `.data` | 480 | 217 read or written with one width |
| `.bss` and its parts | about 2,200 | 841 read or written; 603 given to a function that says their type |
| `.sceStub.text` | 328 | the imported functions of the system |
| nothing known | 684 | to be looked at: the heap's first bytes, numbers that only look like an address |

## Decisions

- **A generated table and headers**, as with the structs: `config/globals.tsv` (address, kind, name, evidence) and `include/gt/globals/08D6.hpp`.
  `tools/globals.py` computes the table from the code, and keeps what the table has already: a correction is written there (no second table by hand). The names with evidence of `config/symbol_addrs.txt` are used.
- **A variable is an object without storage**, `inline constexpr Global<u32, 0x08D69174u> g_08D69174{};`, that reads, assigns and gives its address (`&g_08D69174` is
  a `Ptr<u32>`). In the checked form it goes through the memory of the comparison, in the plain form it is the variable at its place. The same line serves both.
- **Kinds:** a number of one width; a struct, by the function that takes it; an array, when an index is added; a text (`Text`, bytes that end in zero); a method
  table (`Methods`); an imported function. What has none stays a number and is listed.
- **No contents in the repo.** A header says where a text is, never what it says. The contents come from the player's copy.
- **A number that is not an address stays a number.** An address is taken as one when it is read or written, given to a function that uses it as one, or the
  ELF has a relocation for it. The relocations decide: a constant that the original loads without one is no address.

## Tasks

### 1. `Global<T, Address>` (`include/gt/globals.hpp`)
- [x] Test in the three forms: read, assign, `+=`, `->` of a struct, `[]` of an array, `&`, `bits` of a float. The same instructions as `word(game, 0x…)`.

### 2. The table (`tools/globals.py`)
- [x] Tests first: each kind, two widths at an address, a struct that contains another address, a number without a relocation.
- [x] `--check`, as `tools.types`.

### 3. The conversion
- [x] `tools/globals.py --write`: every use of an address with a name. What a comment says stays.
- [x] `tools.same_code`: the same instructions; what differs goes to random inputs.

### 4. The comparison and the pull request
- [x] `tools/both_forms.sh`, three routes; a sabotage: one variable somewhere else is told apart.
- [x] Results in the spec, FINDINGS, the workflow document; full verdict.

## What came out (2026-12-28)

- 12,898 names: 4,996 texts, 1,706 tables of methods, 4,759 variables and 1,437 rows of data without a known length. About 30,000 uses in the code have one now. The system's
  functions keep their numbers: they are the next plan (`2026-12-28-platform-1-system-by-name.md`).
- 31,388 of 32,851 functions compile to the same instructions. The other 1,463 ran with random inputs against the original and the form before: 1,452 without a new
  difference; 11 do not run in that tool and were read side by side (names in the place of numbers, nothing else).
- A build that refuses a silent conversion between a word and a float (`-Werror=implicit-int-float-conversion`, `-Werror=float-conversion`): with a type on each variable, that
  mistake would have been easy to make and hard to see.
- Both forms leave the same in 22 routes: race (171 files), garage (191), saved game (232), and 19 more on the laptop, from 110 to 313 files each. With one variable eight bytes away in the plain form (`g_08CF6648`), the race ends all the
  same and exactly its two words differ, in each of the ten copies of the memory from vblank 3,000 on. (Not four bytes: there is another variable there.)
