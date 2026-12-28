"""Stack frames that become variables of the program: `Frame frame(game, 0x20u);` as `GT_FRAME(0x20u);` (include/gt/locals.hpp).

In the plain form of the game's memory a GT_FRAME is an array of the function, in this program's own stack. A frame has to stay in the emulated
stack when somebody else finds things there by the stack pointer: a function that takes more arguments than fit in registers, and
whoever calls it. The original says which ones do (a load past the end of its own frame). A call through a pointer that has all eight registers
taken, in a function that writes at the bottom of its frame, counts as such a call too, and so does one to a variadic function with all of them
taken: it keeps the registers at the end of its own frame and reads on from there, through a pointer. The game also finds out which thread is running
by looking for the address of a local variable in its table of stacks.

A frame that is a GT_FRAME already and has to stay becomes a GT_SHARED_FRAME: the same, in the emulated stack in both forms.

Usage (from the repository root): .venv/bin/python -m tools.native_frames [--write] [FILE.cpp ...]
Prints each frame that it leaves and why, and the totals.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from collections.abc import Callable, Collection, Iterable, Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path

from tools.frame_audit import asm_frame
from tools.types import masked

_FRAME = re.compile(r"\b(?:const )?(?:gt::)?Frame (\w+)\(game, ([^;]*)\);|\bGT_FRAME\(([^;]*)\);")
_DECLARED = re.compile(r"^GT_DECLARE(?:_VARIADIC)?\(0x([0-9A-F]{8})u, (\w+),", re.M)
_FUNCTION = re.compile(r"^GT_FUNCTION\(0x([0-9A-F]{8})u,", re.M)
_NUMBER = re.compile(r"0x[0-9A-Fa-f]+u?|\d+u?")
_POINTER_CALL = re.compile(r"\bcall_(?:virtual|address|pointer|table|slot|guest)\(")
_TAKES_A_FRAME = r"\b(?:Saved|SavedAndReloaded|SavedFloats) \w+\((?:game\.rt, game\.ctx|game), {name},|\bsave_floats\(game, {name},"
_LOADS = frozenset({0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x31, 0x32, 0x35, 0x36})
_SP = 29
_HOST_READS = frozenset({0x08AF1524})  # the layer loop: the mods' camera finds the view's scratch matrix in its frame (host/mod_camera.cpp)
_THREAD_OF = 0x08B2E13C  # looks an address up in the table of the threads' stacks (0x08D68DC0): "who am I" is asked with a local's address


@dataclass
class Outcome:
    text: str
    converted: int = 0
    left: list[tuple[int, str]] = field(default_factory=list)  # the function (0: a helper) and why


def stack_readers(addresses: Iterable[int], words_of: Callable[[int], Sequence[int] | None]) -> set[int]:
    """The functions of the original that read their caller's frame, or work out an address in it."""
    readers = set()
    for address in addresses:
        words = words_of(address) or ()
        size = asm_frame(words) or 0
        for word in words:
            operation, base, target, offset = word >> 26, word >> 21 & 31, word >> 16 & 31, word & 0xFFFF
            if base == _SP and offset < 0x8000 and offset >= size and (operation in _LOADS or operation == 9 and target != _SP):
                readers.add(address)
                break
    return readers


def variadics(addresses: Iterable[int], words_of: Callable[[int], Sequence[int] | None]) -> set[int]:
    """The functions of the original that keep t3, the last register of the arguments, in the last word of their frame: a list goes on after it."""
    found = set()
    for address in addresses:
        words = words_of(address) or ()
        if (size := asm_frame(words) or 0) and 0xAFAB0000 | size - 4 in words:
            found.add(address)
    return found


def _closing(text: str, at: int) -> int:
    """The end of the block that `at` is in."""
    depth = 0
    for i in range(at, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth < 0:
                return i
    return len(text)


def _list_after(text: str, at: int) -> int:
    """How many values the first `{...}` of the call that opens at `at` has."""
    depth = count = 0
    inside = False
    for i in range(at, len(text)):
        c = text[i]
        if c in "({[":
            depth += 1
            if c == "{" and depth == 2:
                inside, count = True, 1
        elif c in ")}]":
            depth -= 1
            if inside and depth == 1:
                return count
            if depth == 0:
                return 0
        elif c == "," and inside and depth == 2:
            count += 1
    return 0


def _arguments(text: str, at: int) -> int:
    """How many values the call that opens at `at` has."""
    depth, count = 0, 1
    for i in range(at, len(text)):
        c = text[i]
        depth += (c in "({[") - (c in ")}]")
        if depth == 0:
            return count
        count += c == "," and depth == 1
    return count


def _shared(address: int, code: str, readers: Collection[int], variadic: Mapping[int, str], names: Mapping[str, int]) -> str | None:
    """Who else finds things in the frame by the stack pointer."""
    if address in readers:
        return "it takes arguments from its caller's frame"
    if address in variadic:
        return "it is variadic"
    if address in _HOST_READS:
        return "the host reads its frame"
    for m in re.finditer(r"\b(func_([0-9A-F]{8})|[a-z]\w*)\(|\b0x(08[0-9A-F]{6})u?\b", code):
        called = int(m[2] or m[3], 16) if m[2] or m[3] else names.get(m[1])
        if called in readers:
            return f"{m[1] or f'func_{m[3]}'} takes arguments from this frame"
    if re.search(rf"\bfunc_{_THREAD_OF:08X}\(game, frame\.at\(", code):
        return f"func_{_THREAD_OF:08X} looks for the thread that owns this frame"
    for m in re.finditer(r"\b(\w+)\(game, ", code):
        if m[1] in variadic.values() and _arguments(code, m.end(1)) > 8:  # the game and eight registers
            return f"{m[1]} may take arguments from this frame"
    return None


def _why_not(address: int, name: str, size: str, code: str, readers: Collection[int], variadic: Mapping[int, str], names: Mapping[str, int]) -> str | None:
    """Why the frame has to stay; `code` is what follows it in its block."""
    if not _NUMBER.fullmatch(size):
        return f"its size is worked out: {size}"
    if why := _shared(address, code, readers, variadic, names):
        return why
    offsets = [int(o.rstrip("u"), 0) for o in re.findall(rf"\b{name}\.at\(({_NUMBER.pattern})\)", code)]
    if past := [o for o in offsets if o >= int(size.rstrip("u"), 0)]:
        return f"it names a place past its end: {past[0]:#x}"
    if 0 in offsets and any(_list_after(code, m.end() - 1) >= 8 for m in _POINTER_CALL.finditer(code)):
        return "a call through a pointer may take arguments from this frame"
    rest = re.sub(_TAKES_A_FRAME.replace("{name}", name), "", re.sub(rf"\b{name}\.(?:at|close)\(|\(void\){name};", "", code))
    if use := re.search(rf"[\w:.]*[^\w]?\b{name}\b", rest):
        return f"the frame itself is passed on: {use[0].strip()}"
    return None


def convert(source: str, readers: Collection[int], variadic: Mapping[int, str] = {}, names: Mapping[str, int] = {}) -> Outcome:
    done = Outcome(source)
    clean = masked(source)
    starts = [(m.start(), int(m[1], 16)) for m in _FUNCTION.finditer(clean)]
    for m in reversed(list(_FRAME.finditer(clean))):
        before = [a for at, a in starts if at < m.start()]
        body_start = clean.rfind("\n}\n", 0, m.start())
        inside = bool(before) and [at for at, _ in starts if at < m.start()][-1] > body_start
        address = before[-1] if inside else 0
        end = _closing(clean, m.end())
        name, size, code = m[1], m[2], clean[m.end():end]
        if m[3]:
            if why := _shared(address, code, readers, variadic, names):
                done.left.append((address, why))
                done.text = done.text[:m.start()] + f"GT_SHARED_FRAME({m[3]});" + done.text[m.end():]
            continue
        why = _why_not(address, name, size, code, readers, variadic, names)
        whole = clean[max(body_start, 0):clean.find("\n}\n", m.end())]
        if why is None and re.search(r"\bnew \(\w+\) Frame\(", whole):
            why = "it is below a frame that is left open"
        if why is None and name != "frame" and re.search(r"\bframe\b", whole):
            why = f"the name frame is taken: {name}"
        if why is not None:
            done.left.append((address, why))
            continue
        body = done.text[m.end():end]
        for use in reversed(list(re.finditer(rf"^[ \t]*\(void\){name};[^\n]*\n|\b{name}\b", code, re.M))):
            body = body[:use.start()] + ("" if use[0] != name else "frame") + body[use.end():]
        done.text = done.text[:m.start()] + f"GT_FRAME({size});" + body + done.text[end:]
        done.converted += 1
    done.left.reverse()
    return done


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - reads the dump
    from tools.call_audit import _load_words_of
    from tools.progress import LOAD_BASE, load_functions
    parser = argparse.ArgumentParser(prog="tools.native_frames", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions-tsv", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    addresses, words_of = [a + LOAD_BASE for a in load_functions(args.functions_tsv)], _load_words_of(args.elf, args.functions_tsv)
    readers = stack_readers(addresses, words_of)
    names = {m[2]: int(m[1], 16) for path in Path("include/gt/functions").glob("*.hpp") for m in _DECLARED.finditer(path.read_text())}
    known = {a: name for name, a in names.items()}
    variadic = {a: known.get(a, f"func_{a:08X}") for a in variadics(addresses, words_of)}
    converted, why = 0, Counter[str]()
    for path in args.files or sorted(Path("src").rglob("*.cpp")):
        source = path.read_text()
        done = convert(source, readers, variadic, names)
        converted += done.converted
        for address, reason in done.left:
            why[re.sub(r"func_[0-9A-F]{8}|: .*", "", reason)] += 1
            print(f"{path.name}: {f'func_{address:08X}' if address else 'a helper'}: {reason}")
        if args.write and done.text != source:
            path.write_text(done.text)
    print(f"{converted} frames converted, {sum(why.values())} left; {len(readers)} functions of the original read their caller's frame, {len(variadic)} are variadic")
    for reason, count in why.most_common():
        print(f"  {count} {reason}")
    return 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
