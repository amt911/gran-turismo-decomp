"""Compare the instructions of each decompiled function before and after a change that must not change them.

Typing the memory only changes how a field is written (`word(game, self + 0x14u)` becomes `self->f14`), so most functions compile to the
same instructions, and one that does cannot behave differently (docs/superpowers/specs/2026-12-27-typed-memory-design.md).

    .venv/bin/python -m tools.same_code --base origin/main [FILE.cpp ...]     # default: the sources that differ from the commit

Prints one line per function: `same`; `moved` (the same blocks and jumps, laid out in another order: still to be checked by other means);
`different`; or `missing` (in one side only, an error). A helper counts for every function that calls it. A function is known by its address: it may
have moved to another source, or have another name.

Both sides are compiled with the memory behind one pointer (gt/game_memory.hpp), so an access through the `game` parameter and one through a
Ptr<T> can come out equal.
"""

from __future__ import annotations

import argparse
import functools
import hashlib
import re
import subprocess
import sys
from collections import Counter
from collections.abc import Callable, Iterable, Mapping, Sequence
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path
from types import MappingProxyType

ROOT = Path(__file__).resolve().parents[1]
FRAMEWORK = ROOT / "tools/src/lcs-recomp/include"
CACHE = Path.home() / ".cache/gt-same-code"
# The last one: a variable of another source is read as one of the same source.
FLAGS = ["-std=c++20", "-O2", "-fwrapv", "-w", "-S", "-g0", "-fdirect-access-external-data"]
JOBS = 4

_REGISTERED = re.compile(r"^GT_FUNCTION\(0x([0-9A-F]{8})u,\s*(\w+)", re.MULTILINE)
_VARIABLE = re.compile(r"^GT_[A-Z]+\(.*, (\w+), 0x([0-9A-F]{8})u\);", re.MULTILINE)  # include/gt/globals
_DEFINITION = re.compile(r"^#define GT_FUNCTION\((?:.*\\\n)*.*\n", re.MULTILINE)
_ACCESSOR = re.compile(r"(\bmemory\(\) (?:const )?noexcept \{ return )memory_;")
_LABEL = re.compile(r"^([\w.$]+):")
_LOCAL = re.compile(r"\.L[\w.$]+")
_BLOCK = re.compile(r"\.LBB\d+_\d+")
_SYMBOL = re.compile(r"(?<![\w.%$])[A-Za-z_][\w.]*")
_CONDITION = re.compile(r"j(?!mp)(\w+)\s+(\.LBB\w+)$")
_NOT = {"ne": "e", "ge": "l", "g": "le", "ae": "b", "a": "be", "ns": "s", "np": "p", "no": "o"}  # the condition kept → its opposite
RANK = {"same": 0, "moved": 1, "different": 2, "missing": 3}


@dataclass
class Code:
    """One function: its instructions and block labels in order, with the constants it reads written out."""

    lines: list[str] = field(default_factory=list)
    marks: dict[str, int] = field(default_factory=dict)  # labels of the exception table → instruction they stand before
    handlers: list[str] = field(default_factory=list)
    calls: set[str] = field(default_factory=set)

    def linear(self) -> list[str]:
        number = {line[:-1]: f"B{i}" for i, line in enumerate(x for x in self.lines if _is_block(x))}
        others: dict[str, str] = {}

        def name(m: re.Match[str]) -> str:
            if m[0] in number:
                return number[m[0]]
            return f"@{self.marks[m[0]]}" if m[0] in self.marks else others.setdefault(m[0], f"L{len(others)}")

        return [_LOCAL.sub(name, line) for line in [*self.lines, *self.handlers]]

    def graph(self) -> list[str]:
        """The blocks in the order the jumps reach them, so that it does not depend on where they are placed."""
        blocks: dict[str, tuple[list[str], str]] = {}  # name → instructions, what follows
        name, body = "entry", []
        for n, line in enumerate([*self.lines, "end:"]):
            following = f"after {n}"
            if _is_block(line) or line == "end:":
                blocks[name] = (body, line[:-1])
                name, body = line[:-1], []
            elif m := _CONDITION.match(line):
                kept, (yes, no) = (m[1], (m[2], following)) if m[1] not in _NOT else (_NOT[m[1]], (following, m[2]))
                blocks[name] = ([*body, f"if {kept} \0{yes}\0"], no)
                name, body = following, []
            elif m := re.match(r"jmp\s+(\.LBB\w+)$", line):
                blocks[name] = (body, m[1])
                name, body = following, []
            elif re.match(r"(jmp|ret)", line):
                blocks[name] = ([*body, line], "")
                name, body = following, []
            else:
                body.append(line)

        def forward(name: str) -> str:
            seen = set()
            while name in blocks and not blocks[name][0] and blocks[name][1] and name not in seen:
                seen.add(name)
                name = blocks[name][1]
            return name

        number: dict[str, int] = {}
        order: list[str] = []

        def visit(name: str) -> str:
            name = forward(name)
            if name not in number:
                number[name] = len(number)
                order.append(name)
            return f"B{number[name]}"

        out: list[str] = []
        for root in ["entry", *(x for x in blocks if x.startswith(".LBB"))]:
            if forward(root) in number:
                continue
            visit(root)
            while len(out) < len(order):
                block = order[len(out)]
                body, following = blocks.get(block, ([block], ""))
                text = "\n".join(body)
                text = re.sub(r"\0([^\0]+)\0|(\.LBB\d+_\d+)", lambda m: visit(m[1] or m[2]), text)
                out.append(text + (f"\n-> {visit(following)}" if following else ""))
        return out


def _numbered(address: int) -> str:
    return f"func_{address:08X}"


def _is_block(line: str) -> bool:
    return line.startswith(".LBB") and line.endswith(":")


def _demangled(text: str, addresses: Mapping[str, int]) -> str:
    """`addresses`: of the functions with a name of their own, which are written as the others: func_ADDRESS."""
    names = sorted(set(re.findall(r"\b_Z[\w$]+", text)))
    if not names:
        return text
    plain, full = (subprocess.run(["c++filt", *flag], input="\n".join(names), capture_output=True, text=True, check=True).stdout.splitlines()
                   for flag in (["-p"], []))

    def untyped(signature: str) -> str:
        while (typed := re.sub(r"\bgt::Ptr<[^<>]*>", "unsigned int", signature)) != signature:
            signature = typed
        return signature

    def numbered(m: re.Match[str]) -> str:
        """A name, or one of the parts that the macro makes of it: NAME_body. The whole name first: `draw_entry` is a name too."""
        if m[0] in addresses:
            return _numbered(addresses[m[0]])
        name, _, part = m[0].rpartition("_")
        return f"{_numbered(addresses[name])}_{part}" if part in ("body", "direct", "entry") and name in addresses else m[0]

    def by_address(text: str, before: str = "") -> str:
        """`before`: what comes after the name of a function there."""
        return re.sub(rf"\b\w+\b(?={before})", numbered, text)

    def readable(name: str, whole: str) -> str:
        # A lambda or a table inside a function has the parameters of that one in its name, and a type of a function is among the parameters.
        parameters, name = by_address(untyped(whole.replace(name, "", 1)), r"\("), by_address(untyped(name), "<")  # "<": say<int>
        inside = name.replace("(anonymous namespace)", "anon").replace("::", ".")  # `gt.tick` ends in the name `tick`, `gt.engine_tick` does not
        within, dot, last = inside.rpartition(".")
        if (known := by_address(last)) != last:
            inside = within + dot + known
        elif dot:  # a lambda or a table: the function it is in is before
            inside = by_address(within, r"\(") + dot + last
        head, less, given = inside.partition("<")  # with_words<Holder_copy>
        inside = head + less + by_address(given)
        return re.sub(r"[^\w.]+", "_", inside).strip("_") + "__of__" + re.sub(r"\W+", "_", parameters.replace("(anonymous namespace)", "anon")).strip("_")

    table = {m: readable(p, f) for m, p, f in zip(names, plain, full, strict=True)}
    return re.sub(r"\b_Z[\w$]+", lambda m: table[m[0]], text)


def parse(assembly: str, addresses: Mapping[str, int] = MappingProxyType({})) -> dict[str, Code]:
    """The functions of clang's assembly by name. A Ptr<T> parameter counts as the address it was, so giving it a type is not a change."""
    text = _demangled(assembly, addresses)
    objects = set(re.findall(r"\.type\s+([\w.$]+),@object", text))
    functions: dict[str, Code] = {}
    data: dict[str, list[str]] = {}
    tables: dict[str, str] = {}  # function → label of its exception table
    code: Code | None = None
    content: list[str] | None = None
    name = ""
    for raw in text.splitlines():
        line = raw.strip() if ".asci" in raw else raw.split("#")[0].strip().replace("@PLT", "")  # @PLT: the one that is called is in another source
        if not line:
            continue
        if m := _LABEL.match(line):
            label = m[1]
            if label.startswith(".L") and code is not None and content is None:
                if label.startswith(".LBB"):
                    code.lines.append(f"{label}:")
                elif not label.startswith(".Lfunc_end"):
                    code.marks[label] = len(code.lines)
                continue
            if label.startswith(".L") and content is not None and label.startswith((".Lcst", ".Lttbase")):
                content.append(label)
            elif label.startswith(".L") or label in objects or label.startswith("GCC_except_table"):
                content = data.setdefault(label, [])
            else:
                name, code, content = label, functions.setdefault(label, Code()), None
        elif line.startswith((".section", ".text", ".data", ".bss")):
            if line.startswith(".text") or ".text" in line:
                content = None
            else:
                content = []
        elif line.startswith(".cfi_lsda"):
            tables[name] = line.split()[-1]
        elif content is not None:
            if not line.startswith((".p2align", ".size", ".type", ".globl", ".weak", ".hidden", ".local")):
                content.append(re.sub(r"\s+", " ", line))
        elif code is not None and not line.startswith("."):
            code.lines.append(re.sub(r"\s+", " ", line))
    for name, code in functions.items():
        lines = []
        for line in code.lines:
            if _is_block(line):
                lines.append(line)
                continue
            line = _written_out(line, data)
            code.calls |= {symbol for symbol in _SYMBOL.findall(line) if symbol in functions}  # in a table of functions too
            lines.append(line)
        code.lines = lines
        code.handlers = [x.replace(tables[name], "table") for x in data.get(tables[name], [])] if name in tables else []
    return functions


def _written_out(line: str, data: Mapping[str, list[str]], within: tuple[str, ...] = ()) -> str:
    """The line with what each constant, text or table it reads holds."""

    def content(m: re.Match[str]) -> str:
        label = m[0]
        if label.split("__of__")[0].endswith("_direct"):  # whether a function may be called directly: the same wherever it is defined
            return label
        if label not in data or label in within:
            return "self" if label in within else label
        held = "; ".join(_written_out(x, data, (*within, label)) for x in data[label])
        return f"{'' if label.startswith('.L') else label}{{{held}}}"

    return re.sub(r"(?<![\w%$\"])\.?[A-Za-z_][\w.$]*", content, line)


def _find(functions: Mapping[str, Code], name: str) -> str | None:
    """The symbol of a registered function: the macro calls its body NAME_body."""
    wanted = re.compile(rf"(?:[\w.]*\.)?{name}(_body)?(?:__of__\w*)?$")
    found = [(m[1] is None, x) for x in functions if (m := wanted.match(x))]
    return min(found, key=lambda one: one[0])[1] if found else None


def compare(old: Mapping[str, Code], new: Mapping[str, Code], names: Iterable[str], others: Iterable[str] = ()) -> dict[str, str]:
    """`others`: more registered functions of the source. What they do is said in their own line, and not in that of a function that calls them."""
    names = list(names)
    pairs = {name: (_find(old, name), _find(new, name)) for name in names}
    own = {b for _, b in pairs.values() if b} | {b for name in others if (b := _find(new, name))}
    direct = {}
    for symbol in new:
        before = next((a for a, b in pairs.values() if b == symbol), symbol) if symbol in own else symbol
        if before not in old:
            direct[symbol] = "missing"
        elif old[before].linear() == new[symbol].linear():
            direct[symbol] = "same"
        else:
            direct[symbol] = "moved" if old[before].graph() == new[symbol].graph() else "different"

    def judged(symbol: str) -> str:
        seen, todo, worst = {symbol}, [symbol], direct[symbol]
        while todo:
            for callee in new[todo.pop()].calls - seen - own:
                seen.add(callee)
                todo.append(callee)
                worst = max(worst, "different" if direct[callee] == "missing" else direct[callee], key=RANK.__getitem__)
        return worst

    return {name: judged(b) if a and b else "missing" for name, (a, b) in pairs.items()}


def registered(source: str) -> dict[str, int]:
    return {m[2]: int(m[1], 16) for m in _REGISTERED.finditer(source)}


def overlay(framework: Path, destination: Path) -> None:
    """The runtime's header with its memory behind the pointer of gt/game_memory.hpp."""
    text, found = _ACCESSOR.subn(r"\1*::gt::detail::memory;", (framework / "psprecomp/runtime.hpp").read_text())
    if not found:
        raise ValueError("runtime.hpp has no `memory() noexcept { return memory_; }` to replace")
    target = destination / "psprecomp/runtime.hpp"
    target.parent.mkdir(parents=True, exist_ok=True)
    text = text.replace("#pragma once\n", '#pragma once\n#include "gt/game_memory.hpp"\n', 1)
    if not target.exists() or target.read_text() != text:
        target.write_text(text)


def _git(*arguments: str) -> bytes:
    return subprocess.run(["git", "-C", str(ROOT), *arguments], check=True, capture_output=True).stdout


def _tree(base: str) -> Path:
    """The sources and headers of a commit, unpacked once."""
    commit = _git("rev-parse", f"{base}^{{commit}}").decode().strip()
    tree = CACHE / commit
    if not (tree / "ready").exists():
        tree.mkdir(parents=True, exist_ok=True)
        subprocess.run(["tar", "-x", "-C", str(tree)], input=_git("archive", commit, "src", "include", "host"), check=True)
        (tree / "ready").touch()
    return tree


def _includes(tree: Path) -> list[str]:
    places = [CACHE / "overlay", tree / "host", tree / "include", ROOT / "include", FRAMEWORK, FRAMEWORK.parents[1] / "stb", FRAMEWORK.parents[1] / "xxhash"]
    return [f"-I{x}" for x in places]


@functools.cache
def _headers(tree: Path) -> Path | None:
    """The headers of the game compiled once for all the sources of one side: they are nine tenths of the time of a source (docs/FINDINGS.md)."""
    include = tree / "include"
    if not (include / "gt/game/typed.hpp").exists():
        return None
    names = ["gt/game/typed.hpp", "gt/vector_math.hpp", *sorted(str(x.relative_to(include)) for kind in ("types", "functions", "globals") for x in (include / "gt" / kind).glob("*.hpp"))]
    text = "".join(f'#include "{name}"\n' for name in names)
    read = [*sorted(include.rglob("*.hpp")), *sorted((tree / "host").glob("*.hpp")), *sorted((CACHE / "overlay").rglob("*.hpp"))]
    key = hashlib.sha256("\0".join([text, *FLAGS, *(x.read_text() for x in read)]).encode()).hexdigest()[:16]
    place = CACHE / "headers" / hashlib.sha256(str(tree).encode()).hexdigest()[:16]
    made = place / f"{key}.pch"
    if made.exists():
        return made
    place.mkdir(parents=True, exist_ok=True)
    for old in place.iterdir():  # half a gigabyte each
        old.unlink()
    (place / "all.hpp").write_text(text)
    done = subprocess.run(["clang++", *(x for x in FLAGS if x != "-S"), *_includes(tree), "-x", "c++-header", "-fpch-instantiate-templates", "-Xclang", "-fno-pch-timestamp",
                           str(place / "all.hpp"), "-o", str(place / "new")], capture_output=True, text=True)
    if done.returncode:
        raise RuntimeError(f"the headers of {tree} do not compile:\n{done.stderr[:2000]}")
    (place / "new").rename(made)
    return made


@functools.cache
def _definition(tree: Path) -> Path | None:
    """GT_FUNCTION again, with a body that the compiler may not look into from another function (`weak`): what comes out of a function does not depend
    on which others are in its source."""
    header = tree / "host/direct_call.hpp"
    if not header.exists():
        return None
    macro = _DEFINITION.search(header.read_text())
    text, found = re.subn(r"(?m)^( *)(\S.*\bname##_body parameters)$", r"\1[[gnu::weak]] \2", macro[0]) if macro else ("", 0)
    if not found:
        raise RuntimeError(f"{header} has no GT_FUNCTION that ends in the body")
    made = CACHE / "headers" / f"{hashlib.sha256(text.encode()).hexdigest()[:16]}.hpp"
    made.parent.mkdir(parents=True, exist_ok=True)
    made.write_text(f'#include "direct_call.hpp"\n#undef GT_FUNCTION\n{text}')
    return made


def _assembly(tree: Path, source: str, keep: bool) -> str:
    headers, definition = _headers(tree), _definition(tree)
    command = ["clang++", *FLAGS, *_includes(tree), *(["-include-pch", str(headers)] if headers else []),
               *(["-include", str(definition)] if definition else []), str(tree / source), "-o", "-"]
    kept = tree / "assembly" / (hashlib.sha256(repr(command).encode()).hexdigest()[:20] + ".s")
    if keep and kept.exists():
        return kept.read_text()
    done = subprocess.run(command, capture_output=True, text=True)
    if done.returncode:
        raise RuntimeError(f"{tree / source} does not compile:\n{done.stderr[:2000]}")
    if keep:
        kept.parent.mkdir(exist_ok=True)
        kept.write_text(done.stdout)
    return done.stdout


@functools.cache
def _sources(tree: Path) -> dict[str, dict[str, int]]:
    """The registered functions of each source of a tree."""
    return {str(path.relative_to(tree)): registered(path.read_text()) for path in sorted((tree / "src").rglob("*.cpp"))}


@functools.cache
def _addresses(tree: Path) -> dict[str, int]:
    """Of the functions with a name and of all the variables of the game: neither name is part of the code."""
    variables = {name: int(address, 16) for page in (tree / "include/gt/globals").glob("*.hpp") for name, address in _VARIABLE.findall(page.read_text())}
    return variables | {name: address for names in _sources(tree).values() for name, address in names.items() if name != _numbered(address)}


@functools.cache
def _before(base: Path, source: str) -> dict[str, Code]:
    return parse(_assembly(base, source, True), _addresses(base))


def compare_file(base: Path, source: str) -> list[tuple[int, str]]:
    """The functions that the source has now, each with its code of before, wherever it was, and the ones that it had and are nowhere now."""
    place = {address: where for where, names in _sources(base).items() for address in names.values()}
    now = {address for names in _sources(ROOT).values() for address in names.values()}
    mine = set(_sources(ROOT).get(source, {}).values())
    verdicts = {address: "missing" for address in {*mine, *_sources(base).get(source, {}).values()} if address not in place or address not in now}
    if mine - verdicts.keys():
        new = parse(_assembly(ROOT, source, False), _addresses(ROOT))
        for where in sorted({place[address] for address in mine - verdicts.keys()}):
            these = {_numbered(address): address for address in mine if place.get(address) == where}
            verdicts |= {these[name]: verdict for name, verdict in compare(_before(base, where), new, these, map(_numbered, mine)).items()}
    return sorted(verdicts.items())


def main(argv: Sequence[str] | None = None, compare_one: Callable[[Path, str], list[tuple[int, str]]] = compare_file) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", required=True, help="commit to compare with")
    parser.add_argument("files", nargs="*")
    options = parser.parse_args(argv)
    files = options.files or [x for x in _git("diff", "--name-only", options.base, "--", "src").decode().split() if x.endswith(".cpp")]
    if not options.files:
        headers = [x for x in _git("diff", "--name-only", options.base, "--", "include", "host").decode().split() if x.endswith(".hpp")]
        if headers:
            print(f"{len(headers)} header{'s' if len(headers) > 1 else ''} changed too: a source that only includes them is compared when it is named", file=sys.stderr)
    if not files:
        print("nothing to compare: no source differs from the commit", file=sys.stderr)
        return 2
    base = _tree(options.base)
    overlay(FRAMEWORK, CACHE / "overlay")
    for kept in (_headers, _definition, _sources, _addresses, _before):
        kept.cache_clear()
    try:
        for tree in (base, ROOT):
            _headers(tree)
    except RuntimeError as error:
        print(error, file=sys.stderr)
        return 1
    total: Counter[str] = Counter()
    failed = 0

    def one(source: str) -> list[tuple[int, str]] | RuntimeError:
        try:
            return compare_one(base, source)
        except RuntimeError as error:
            return error

    with ThreadPoolExecutor(JOBS) as pool:
        for source, result in zip(files, pool.map(one, files), strict=True):
            if isinstance(result, RuntimeError):
                print(result, file=sys.stderr)
                failed += 1
                continue
            for address, verdict in result:
                print(f"{address:08X} {verdict} {source}")
                total[verdict] += 1
    print(f"{total.total()} functions: " + ", ".join(f"{total[x]} {x}" for x in RANK) + (f", {failed} sources DO NOT COMPILE" if failed else ""))
    return 1 if failed or total["missing"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
