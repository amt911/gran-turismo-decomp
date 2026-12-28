"""config/platform.tsv: the functions of the PSP's system that the game imports, with their names, arguments and results.

The number of a system function is the start of the SHA-1 of its name, so a name can be proven (`sha1`); a line whose name does not give its number says
where the name comes from. Read by tools.platform_names (the headers and the calls), tools.signatures and tools.call_audit (what an import reads).
"""

from __future__ import annotations

import hashlib
from collections.abc import Mapping
from dataclasses import dataclass
from pathlib import Path

TABLE = Path("config/platform.tsv")
WIDE = ("s64", "u64")


@dataclass(frozen=True)
class Import:
    stub: int
    library: str
    number: int
    name: str  # Sony's; empty when nobody published it
    proof: str  # `sha1`, or where the name and the arguments come from
    area: str
    result: str
    arguments: tuple[tuple[str, str], ...] | None  # type and name; None when nobody published them
    cxx: str

    def registers(self) -> list[int]:
        """The argument registers that it reads, as numbers from 0 (a0): a number of 64 bits takes two, the first of them even."""
        taken: list[int] = []
        place = 0
        for kind, _ in self.arguments or ():
            place += place % 2 if kind in WIDE else 0
            count = 2 if kind in WIDE else 1
            taken += range(place, place + count)
            place += count
        return [r for r in taken if r < 8]


def number_of(name: str) -> int:
    return int.from_bytes(hashlib.sha1(name.encode()).digest()[:4], "little")


def read_table(text: str) -> dict[int, Import]:
    table = {}
    for line in text.splitlines():
        if not line or line.startswith("#"):
            continue
        stub, library, number, name, proof, area, result, arguments, cxx = line.split("\t")
        taken = None if arguments == "?" else () if arguments == "-" else tuple(tuple(a.split(" ")) for a in arguments.split(", "))
        table[int(stub, 16)] = Import(int(stub, 16), library, int(number, 16), "" if name == "?" else name, proof, area, result, taken, cxx)  # type: ignore[arg-type]
    return table


def table_text(table: Mapping[int, Import]) -> str:
    lines = ["# The functions of the PSP's system that the game imports (tools/platform_names.py). Proof `sha1`: the name gives the number. `?`: nobody published it. "
             "Result: s32 where a negative number is an error; a size, an address, a time or a set of bits is u32.",
             "# stub\tlibrary\tnumber\tSony's name\tproof\tarea\tresult\targuments\tname in the code"]
    for _, i in sorted(table.items()):
        arguments = "?" if i.arguments is None else ", ".join(" ".join(a) for a in i.arguments) or "-"
        lines.append(f"{i.stub:08X}\t{i.library}\t{i.number:08X}\t{i.name or '?'}\t{i.proof}\t{i.area}\t{i.result}\t{arguments}\t{i.cxx}")
    return "\n".join(lines) + "\n"
