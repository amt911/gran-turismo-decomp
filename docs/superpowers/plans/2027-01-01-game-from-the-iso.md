# The game from the ISO Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (one session, no subagents). Steps use checkbox (`- [ ]`) syntax.

**Goal:** `gt_play --game GAME.iso` plays, with nothing extracted before: it checks the disc, decrypts the executable once and reads everything else from the ISO.

**Architecture:** phase 3 of the app's design, without its window. A reader of ISO 9660 gives each file of the disc as a piece of the ISO; `host/platform/files.cpp` opens a piece like a
file. A first start checks the SHA1 of the ISO, runs `pspdecrypt` as a program apart and keeps the ELF in the player's data folder. No recompiler and no compiler: the played build has no recompiled code
(`2026-12-31-without-recompiled-code.md`), so what the design calls "option A" is not needed any more.

**Spec:** `docs/superpowers/specs/2026-11-11-standalone-app-design.md` (approved on 2026-11-12), section 2.

## Global Constraints
- The dump is known by its hash: ISO `c84473375e3cd000d8f14c5905e6514389fd6a40`, ELF `8746583fa8298f6447132988a01b236a8c5994b0`. Another one is refused with a text that says which is supported.
- `pspdecrypt` is GPL-3.0: run, never linked.
- Data folder: `$XDG_DATA_HOME/turismo-pc`, or `~/.local/share/turismo-pc`.
- A folder for `--game` works as today. The gates use the folder.
- No game data in the tests: they write a small ISO of their own.

## Review Focus
- An ISO that is cut short or has a wrong table: a text, not a crash or an endless loop.
- A read past the end of a file must not give the bytes of the next one.
- The program is closed in the middle of the decryption: the next start does it again.
- The ISO moved or changed since the last start.
- Names in other letters (`disc0:/psp_game/usrdir/gt.vol`), and `;1` after a name.

### Task 1: the reader of the disc
**Files:** `host/iso_disc.hpp`, `host/iso_disc.cpp`, `host/tests/iso_disc_test.cpp`, `CMakeLists.txt`.
**Interfaces:** `gt::IsoDisc(std::filesystem::path)` (throws `std::runtime_error`); `struct Entry {std::string name; bool directory; std::uint64_t start, bytes; std::time_t written;}`; `const Entry *find(std::string_view inside) const`; `std::vector<const Entry *> list(std::string_view inside) const`, by name.
- [x] Test with an ISO made in the test: a file in the root, one in a folder, other letters, `;1`, an empty file, a directory of two sectors, a missing name; a table that points at itself or outside is refused.
- [x] The reader. The whole table is read once.

### Task 2: the game's files come from it
**Files:** `host/platform/files.cpp`, its header and test.
**Interfaces:** `host::play_from(std::shared_ptr<const IsoDisc>)`; without it, the folder.
- [x] Test: open, read, seek (from the start, here and the end), a read past the end, `getstat`, a directory, a place by its sector: the same answers from a folder and from an ISO with the same files.
- [x] An open file has a start and a length; a directory entry has a name, a kind and a length. Writing to the disc is refused.

### Task 3: the first start
**Files:** `host/first_start.{hpp,cpp}`, tests, `host/main.cpp`.
**Interfaces:** `std::string gt::sha1_of(std::istream &, const std::function<void(std::uint64_t)> &progress)`; `std::filesystem::path gt::first_start::elf_from(const IsoDisc &, data folder, pspdecrypt program)`.
- [x] SHA1 test with the three examples of FIPS 180 and a file longer than one read.
- [x] Test with a false decrypter: a good one, one that fails, one with another result; a second start does not run it again.
- [x] The size and the date of the ISO are kept with its hash: it is read whole once.

### Task 4: checks
- [x] Garage, race, dealer and saved game from the ISO and from the folder, with one program: 783 files (pictures, sound, saves, memory) and every read the same.
- [x] A fault on purpose is seen: one bit wrong in each large read, and the garage ends with 12 of 192 files different (sound, memory). Each read one sector late was no proof: the game stopped at the first one.
- [x] `docs/COMPILAR.md`, ROADMAP; the design says that option A is not needed any more. One pull request.
