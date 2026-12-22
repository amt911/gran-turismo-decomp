"""Write the functions whose code is a decompiled function's with other constants.

Two functions are the same code when every instruction is, apart from immediates, displacements, addresses and call targets
(`same_code`; branches must go to the same place). A pending function that is the same code as a decompiled one gets its source: the
registration row when the family has a macro of numbers (`GT_DECOMP_CONST(0x..u, 14808);`), else a copy of the body, each literal
replaced by the value the member has at the same place of its words (`tools.family_members.member_values`). A value that differs and
that no literal carries, or a literal that stands for two values that part, is refused, never guessed. `x - 12u` stands for -12 and
for 12: both must change alike. A shift amount is part of the instruction, so it never changes.

  .venv/bin/python -m tools.family_clone [--emitted FILE] [--skip FILE] [--max N]    # edits src/, prints what it wrote and refused

`--emitted` lists the addresses the recompiler has a function for (one per line): the others have nothing to be compared with.
The rows are drafts: the gate and the sabotage decide.
"""

from __future__ import annotations

import argparse
import re
from collections import Counter, defaultdict
from collections.abc import Mapping, Sequence
from pathlib import Path

from tools.family_rows import _format_like, _parse_literal
from tools.progress import LOAD_BASE, SHORTHAND_REGISTRATION

_M = 0xFFFFFFFF
_BRANCH_LIKELY = (0x14, 0x15, 0x16, 0x17)
_VFPU_ACCESS = (0x32, 0x35, 0x36, 0x3A, 0x3D, 0x3E)


class Refused(ValueError):
    """The member cannot be written from this template."""


def _key(words: Sequence[int], start: int) -> tuple[int, ...]:
    """The code without its constants: equal keys are the same code."""
    end = start + 4 * len(words)
    key = []
    for word in words:
        op = word >> 26
        if op == 2:
            target = (word & 0x3FFFFFF) << 2
            key.append(op << 26 | (1 + (target - start) // 4 if start <= target < end else 0))
        elif op == 3:
            key.append(op << 26)
        elif op >= 8 and op not in (0x10, 0x11, 0x12, 0x1C, 0x1F) and op not in _BRANCH_LIKELY:
            key.append(word & (0xFFFF0003 if op in _VFPU_ACCESS else 0xFFFF0000))
        else:
            key.append(word)
    return tuple(key)


def same_code(a: Sequence[int], a_start: int, b: Sequence[int], b_start: int) -> bool:
    return _key(a, a_start) == _key(b, b_start)


def unexplained(a: Sequence[int], a_relocs: Mapping[int, int], b: Sequence[int], b_relocs: Mapping[int, int],
                covered: set[int]) -> list[int]:
    """The word indexes where two functions of the same code differ and that no reported value was built from (`covered`). A `j` is no
    such difference: one that leaves the function is a value, one inside it goes to the same place (`same_code`)."""
    return [i for i, (x, y) in enumerate(zip(a, b))
            if i not in covered and x >> 26 != 2 and (x != y or a_relocs.get(i) != b_relocs.get(i))]


def _high_half(address: int) -> int:
    """What `lui` leaves in the register on the way to a static address."""
    return (address + 0x8000) & 0xFFFF0000


# A number that is no register index (gpr[4], G[4], fpr[12]), no part of a name or of a float, and in no comment.
_TOKEN = re.compile(r"(?P<skip>//[^\n]*|/\*.*?\*/|\"(?:[^\"\\]|\\.)*\"|\b(?:gpr|fpr|G|F|vfpu|vfpu_ctrl|fpr_bits|set_fpr_bits)\s*[\[(]\s*\d+u?\s*[\])]"
                    r"|\b0[xX][0-9A-Fa-f.]*[pP][+-]?\d+[fF]?|\b\d+\.\d*(?:[eE][+-]?\d+)?[fF]?|\b\d+[eE][+-]?\d+[fF]?)"
                    r"|(?<![\w.])(?P<number>0[xX][0-9A-Fa-f]+u?|\d+u?)(?![\w.])", re.DOTALL)


def clone_text(text: str, template_values: Sequence[int], member_values: Sequence[int], row: bool = False) -> str:
    """`text` with the template's values replaced by the member's. In a body (not a `row` of numbers) a value 0 that changes is refused:
    code leaves a displacement 0 out, so the zeros it does write are others."""
    if len(template_values) != len(member_values):
        raise Refused(f"{len(member_values)} values, the template has {len(template_values)}")
    if not row and any(old & _M == 0 != new & _M for old, new in zip(template_values, member_values)):
        raise Refused("a zero of the template changes")
    places: dict[int, set[int]] = defaultdict(set)
    for old, new in zip(template_values, member_values):
        places[old & _M].add(new & _M)
    carried: set[int] = set()
    halves: dict[int, set[int]] = defaultdict(set)  # a body may leave the `lui` half of an address in v0
    for old, new in zip(template_values, member_values):
        if 0x08800000 <= old & _M < 0x0A000000 and 0x08800000 <= new & _M < 0x0A000000:
            halves[_high_half(old & _M)].add(_high_half(new & _M))

    def replace(match: re.Match[str]) -> str:
        if match["skip"]:
            return match[0]
        literal = _parse_literal(match["number"])
        if literal is None or literal not in places and (row or literal not in halves):
            return match[0]
        before = text[:match.start()].rstrip()
        if before.endswith(("<<", ">>", "<<=", ">>=")):
            return match[0]
        opposite = -literal & _M if literal else None
        new = places.get(literal, set()) | {-value & _M for value in places.get(opposite, ())} | (set() if row else halves.get(literal, set()))
        if len(new) > 1:
            raise Refused(f"{match[0]} stands for values that part: {sorted(hex(v) for v in new)}")
        if new != {literal} and (before.endswith(("*", "%")) or text[match.end():].lstrip().startswith("*")):
            raise Refused(f"{match[0]} is a factor: the multiplication is in the instructions")
        carried.update({literal, opposite} - {None})
        value = next(iter(new))
        return match[0] if value == literal else _format_like(match["number"], value)

    out = _TOKEN.sub(replace, text)
    for old, new in zip(template_values, member_values):
        if old & _M != new & _M and old & _M not in carried:
            raise Refused(f"no literal carries 0x{old & _M:08X}, which is 0x{new & _M:08X} here")
    return out


_ROW = re.compile(r"^" + SHORTHAND_REGISTRATION, re.MULTILINE)


def body_of(source: str, entry: int) -> tuple[str, str | None]:
    """(the registration line of `entry`, its body or None when the row has only numbers)."""
    rows = [line for line in source.splitlines() if re.match(rf"[A-Z][A-Z0-9_]*\(\s*0x{entry:08X}u?\s*[,)]", line, re.IGNORECASE)
            and line.rstrip().endswith(";")]
    if len(rows) != 1:
        raise Refused(f"0x{entry:08X}: {len(rows)} one-line registrations")
    row = rows[0].rstrip()
    arguments = [a.strip() for a in row[row.index("(") + 1:row.rindex(")")].split(",")][1:]
    named = [a for a in arguments if _parse_literal(a) is None and a not in ("true", "false")]
    if not named:
        return row, None
    name = named[0].split("::")[-1]
    match = re.search(rf"^(?:static |inline )?void {re.escape(name)}\(", source, re.MULTILINE)
    if match is None or len(re.findall(rf"^(?:static |inline )?void {re.escape(name)}\([^;{{]*\{{", source, re.MULTILINE)) != 1:
        raise Refused(f"0x{entry:08X}: no body of {name} in the file that registers it")
    depth, at = 0, source.index("{", match.end())
    for end in range(at, len(source)):
        depth += {"{": 1, "}": -1}.get(source[end], 0)
        if depth == 0:
            return row, source[match.start():end + 1]
    raise Refused(f"0x{entry:08X}: the body of {name} does not end")


def insert_members(source: str, entry: int, members: Mapping[int, Sequence[int]], template_values: Sequence[int]) -> str:
    """`source` with each member written after its template; raises Refused for the first one that cannot be."""
    row, body = body_of(source, entry)
    rows, bodies = [], []
    for address, values in sorted(members.items()):
        head, tail = row[:row.index("(")], row[row.index("(") + 1:]
        if body is None:
            rest = tail[tail.index(",") if "," in tail else tail.rindex(")"):]
            rows.append(f"{head}(0x{address:08X}u{clone_text(rest, template_values, values, row=True)}")
            continue
        name = re.match(r"(?:static |inline )?void (\w+)\(", body)[1]
        bodies.append(re.sub(rf"\b{name}\b", f"func_{address:08X}", clone_text(body, template_values, values)))
        rows.append(re.sub(rf"\b{name}\b", f"func_{address:08X}", f"{head}(0x{address:08X}u{tail[tail.index(','):]}"))
    if bodies:
        name = re.match(r"(?:static |inline )?void (\w+)\(", body)[1]
        source = source.replace(body, body + f"\n// {name} with other constants:\n" + "\n".join(bodies), 1)
    return re.sub(rf"^{re.escape(row)}[ \t]*$", lambda m: m[0] + "\n" + "\n".join(rows), source, count=1, flags=re.MULTILINE)


def main(argv: Sequence[str] | None = None) -> int:  # pragma: no cover - reads the user's dump and edits src/
    from tools.family_members import TextImage, member_values
    from tools.family_rows import written_elsewhere
    from tools.progress import decompiled_functions, load_functions

    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    parser.add_argument("--src", type=Path, default=Path("src"))
    parser.add_argument("--emitted", type=Path)
    parser.add_argument("--skip", type=Path)
    parser.add_argument("--max", type=int, default=1 << 30)
    parser.add_argument("--templates", type=int, default=6, help="how many templates to try for one function")
    parser.add_argument("--written", type=Path, help="write the addresses of the new registrations here")
    parser.add_argument("--refused", type=Path, help="write the functions no template of their code could give here, with the reason")
    args = parser.parse_args(argv)

    def addresses(path: Path | None) -> set[int]:
        return {int(x, 16) for x in re.findall(r"\b(?:0x)?(08[0-9A-Fa-f]{6})\b", path.read_text())} if path else set()

    image = TextImage.from_elf(args.elf.read_bytes())
    sizes = {a: s for a, s in load_functions(args.functions).items() if image.base <= a < image.base + len(image.text)}
    paths = sorted(args.src.rglob("*.cpp"))
    texts = {path: path.read_text() for path in paths}
    done = decompiled_functions(args.src)
    where = {}
    for path, text in texts.items():
        for match in re.finditer(r"^[A-Z][A-Z0-9_]*\(\s*0x([0-9A-Fa-f]{8})u?\s*[,)]", text, re.MULTILINE):
            where.setdefault(int(match[1], 16) - LOAD_BASE, path)
    skip = {a - LOAD_BASE for a in addresses(args.skip) | written_elsewhere(texts.values())} - set(done)
    emitted = {a - LOAD_BASE for a in addresses(args.emitted)} if args.emitted else None

    def values(address: int) -> list[int]:
        words, relocs = image.function(address, sizes[address])
        return [v.value for v in member_values(words, address, relocs, image.segments, every=True)]

    def explain(template: int, member: int) -> None:
        a, a_relocs = image.function(template, sizes[template])
        b, b_relocs = image.function(member, sizes[member])
        covered = {i for v in member_values(a, template, a_relocs, image.segments, every=True) for i in v.sources}
        if left := unexplained(a, a_relocs, b, b_relocs, covered):
            raise Refused(f"no value explains the word {left[0]}")

    templates: dict[tuple[int, ...], list[int]] = defaultdict(list)
    for address in sorted(done):
        if address in sizes and address in where:
            templates[_key(image.function(address, sizes[address])[0], address)].append(address)
    chosen: dict[int, dict[int, list[int]]] = defaultdict(dict)
    refused: Counter[str] = Counter()
    refusals: list[str] = []
    no_template = 0
    bodies: dict[int, tuple[str, str | None] | Refused] = {}
    for address in sorted(set(sizes) - set(done) - skip):
        if emitted is not None and address not in emitted:
            continue
        key = _key(image.function(address, sizes[address])[0], address)
        if key not in templates:
            no_template += 1
            continue
        reason = ""
        ranked = []
        for template in templates[key]:
            if template not in bodies:
                try:
                    bodies[template] = body_of(texts[where[template]], template + LOAD_BASE)
                except Refused as problem:
                    bodies[template] = problem
            found = bodies[template]
            if isinstance(found, Refused):
                reason = "no usable template"
            else:
                ranked.append((len(found[1] or ""), template))
        for _, template in sorted(ranked)[:args.templates]:
            row, body = bodies[template]
            try:
                explain(template, address)
                clone_text(body if body is not None else row[row.index(",") if "," in row else -2:], values(template), values(address), row=body is None)
            except Refused as problem:
                reason = re.sub(r"0x[0-9A-Fa-f]+|\d+", "N", str(problem))
                continue
            chosen[template][address] = values(address)
            break
        else:
            refused[reason] += 1
            refusals.append(f"{address + LOAD_BASE:08X}\t{sizes[address]}\t{reason}\n")
        if sum(len(m) for m in chosen.values()) >= args.max:
            break
    written = []
    for template, members in chosen.items():
        path = where[template]
        texts[path] = insert_members(texts[path], template + LOAD_BASE, {a + LOAD_BASE: v for a, v in members.items()}, values(template))
        path.write_text(texts[path])
        written.extend(members)
    if args.written:
        args.written.write_text("".join(f"{a + LOAD_BASE:08X}\n" for a in sorted(written)))
    if args.refused:
        args.refused.write_text("".join(refusals))
    print(f"{len(written)} functions from {len(chosen)} templates in {len({where[t] for t in chosen})} files; "
          f"{no_template} have no template; {sum(refused.values())} refused")
    for reason, count in refused.most_common(12):
        print(f"  {count:5d}  {reason}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
