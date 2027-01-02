"""Writes include/gt/functions/: one C++ declaration per function of the game, in one header per 64 KiB of code.

    .venv/bin/python -m tools.signature_header          # after config/signatures.tsv, a name or a GT_FUNCTION definition changes
    .venv/bin/python -m tools.signature_header --check

A function that src/ defines with GT_FUNCTION is declared with the names of its parameters there and can be called directly; the others
are declared from config/signatures.tsv and called through the dispatcher (host/direct_call.hpp). Names come from
config/symbol_addrs.txt, `::` written as `_`.
"""

import argparse
import re
import sys
from collections import Counter
from collections.abc import Iterable, Mapping, Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.signatures import TABLE, Signature, read_table

OUT = Path("include/gt/functions")
SYMBOLS = Path("config/symbol_addrs.txt")
TYPES = '#include "gt/types/declared.hpp"\n'
KINDS = {"void": "Void", "u32": "Word", "float": "Float", "pair": "DoubleWord"}  # gt::ReturnKind
_DEFINITION = re.compile(r"^GT_FUNCTION\(\s*0x([0-9A-Fa-f]{8})u?,\s*(\w+),\s*(\w+),\s*(\([^()]*\))\)", re.MULTILINE)
_SYMBOL = re.compile(r"^([A-Za-z_][\w:]*) = 0x([0-9A-Fa-f]{8});", re.MULTILINE)
_PARAMETER = re.compile(r"(u32|s32|float|Ptr<[\w:]+>|math::Vector|math::Matrix)(?: (\w+))?")  # a Ptr: an address of a struct of include/gt/types
_VECTORS = ("math::Vector", "math::Matrix")  # in registers of their own, which the table of signatures does not count


@dataclass(frozen=True)
class Definition:
    address: int
    name: str
    kind: str
    parameters: tuple[tuple[str, str], ...]  # type and name, without the Game


def with_marked(text: str, mark: str, block: str) -> str:
    """The text with the block in place of the lines that carry the mark: where the first one was, or at the end. Each table keeps its place in
    config/symbol_addrs.txt, so writing one of them does not move the lines of another."""
    lines = text.splitlines(keepends=True)
    first = next((i for i, line in enumerate(lines) if mark in line), len(lines))
    return "".join(lines[:first]) + block + "".join(line for line in lines[first:] if mark not in line)


def parameters(text: str) -> tuple[tuple[str, str], ...]:
    """Type and name of each one. One without a name, which the body does not use, gets that of its register: a0.., f0.."""
    first, *rest = (" ".join(p.split()) for p in text.strip("()").split(","))
    if first not in ("Game &game", "Game &"):
        raise ValueError(f"{text}: the list starts with Game &game")
    out = []
    for one in rest:
        match = _PARAMETER.fullmatch(one)
        if match is None:
            raise ValueError(f"{text}: {one} is no u32, s32, float, Ptr of a struct, math::Vector or math::Matrix")
        if match[1] in _VECTORS and match[2] is None:
            raise ValueError(f"{text}: a {match[1]} has a name")
        number = sum((kind == "float") == (match[1] == "float") for kind, _ in out if kind not in _VECTORS)
        out.append((match[1], match[2] or f"{'f' if match[1] == 'float' else 'a'}{number}"))
    return tuple(out)


def definitions(source: str) -> dict[int, Definition]:
    found: dict[int, Definition] = {}
    for match in _DEFINITION.finditer(source):
        address = int(match[1], 16)
        if address in found:
            raise ValueError(f"{address:08X} is defined twice")
        found[address] = Definition(address, match[2], match[3], parameters(match[4]))
    return found


def identifiers(symbols: str, addresses: Iterable[int]) -> dict[int, str]:
    """The C++ name of each function. Two symbols that read the same carry their address."""
    named = {int(address, 16): name.replace("::", "_") for name, address in _SYMBOL.findall(symbols)}
    uses = Counter(named.values())
    return {a: f"func_{a:08X}" if a not in named else named[a] if uses[named[a]] == 1 else f"{named[a]}_{a:08X}" for a in addresses}


def _check(definition: Definition, signature: Signature, name: str) -> None:
    where = f"{definition.address:08X}"
    floats = sum(kind == "float" for kind, _ in definition.parameters)
    ints = len(definition.parameters) - floats - sum(kind in _VECTORS for kind, _ in definition.parameters)
    if definition.name != name:
        raise ValueError(f"{where} is called {definition.name}, {SYMBOLS} says {name}")
    if definition.kind != KINDS[signature.result]:
        raise ValueError(f"{where} returns {definition.kind}, the table says {KINDS[signature.result]}")
    if (ints, floats) != (signature.ints, signature.floats):
        raise ValueError(f"{where} takes {ints} integers and {floats} float{'s' * (floats != 1)}, the table says "
                         f"{signature.ints} and {signature.floats}")


def pages(table: Mapping[int, Signature], names: Mapping[int, str], defined: Mapping[int, Definition]) -> dict[str, str]:
    """File name -> text."""
    for address, definition in defined.items():
        if address not in table:
            raise ValueError(f"{address:08X} is in no line of the table")
        _check(definition, table[address], names[address])
    lines: dict[str, list[str]] = {}
    for address in sorted(table):
        signature = table[address]
        plain = [("u32", f"a{i}") for i in range(signature.ints)] + [("float", f"f{i}") for i in range(signature.floats)]
        takes = defined[address].parameters if address in defined else plain
        macro = "GT_DECLARE" if address in defined else "GT_DECLARE_GUEST"
        typed = ", ".join(["Game &game", *(f"{kind} {name}" for kind, name in takes)] + ["auto... more"] * signature.variadic)
        passed = ", ".join(["game", *(name for _, name in takes)] + ["more..."] * signature.variadic)
        named = ""
        if signature.variadic and address in defined:  # the body has the named parameters and finds the others in their registers
            macro, named = "GT_DECLARE_VARIADIC", f", ({typed.removesuffix(', auto... more')}), ({passed.removesuffix(', more...')})"
        lines.setdefault(f"{address >> 16:04X}.hpp", []).append(
            f"{macro}(0x{address:08X}u, {names[address]}, {KINDS[signature.result]}, ({typed}), ({passed}){named})\n")
    return {name: f"// Written by tools/signature_header.py; do not edit it.\n// The functions from {name[:4]}0000 on.\n#pragma once\n\n"
                  f'#include "direct_call.hpp"\n{TYPES if "Ptr<" in "".join(body) else ""}\nnamespace gt::game {{\n\nusing u32 = std::uint32_t;\nusing s32 = std::int32_t;\n\n'
                  f"{''.join(body)}\n}} // namespace gt::game\n" for name, body in lines.items()}


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.signature_header", description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true", help="exit 1 when the headers are not what the table and src/ give")
    parser.add_argument("--src", type=Path, default=Path("src"))
    parser.add_argument("--table", type=Path, default=TABLE)
    parser.add_argument("--out", type=Path, default=OUT)
    args = parser.parse_args(argv)
    table = read_table(args.table)
    try:
        # One text, so that an address defined in two files is found too.
        defined = definitions("\n".join(path.read_text() for path in sorted(args.src.rglob("*.cpp"))))
        text = pages(table, identifiers(SYMBOLS.read_text(), table), defined)
    except ValueError as error:
        print(f"signature_header: {error}", file=sys.stderr)
        return 1
    have = {path.name: path.read_text() for path in args.out.glob("*.hpp")}
    if args.check:
        print(f"{args.out}: {'up to date' if have == text else 'out of date, run python -m tools.signature_header'}")
        return 0 if have == text else 1
    args.out.mkdir(parents=True, exist_ok=True)
    for name in have.keys() - text.keys():
        (args.out / name).unlink()
    for name in (n for n in text if have.get(n) != text[n]):  # an unchanged header keeps its date: nothing to compile again
        (args.out / name).write_text(text[name])
    print(f"{args.out}: {len(table)} functions, {len(defined)} converted, {len(text)} headers")
    return 0


if __name__ == "__main__":
    sys.exit(main())
