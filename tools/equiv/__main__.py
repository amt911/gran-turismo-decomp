"""python -m tools.equiv: prove a decompiled function equal to its recompiled original for all inputs.

    .venv/bin/python -m tools.equiv ADDRESS [--file SRC] [--unwind N] [--timeout S] [--sabotage] [--why]
    .venv/bin/python -m tools.equiv --batch LIST --summary TSV [...]      # LIST: one "ADDRESS [SRC]" per line

Prints the verdict and writes recomp/analysis/equiv/<ADDRESS>.json (the work files, game-derived, go in
recomp/analysis/equiv/<ADDRESS>/). Exit code: 0 PROVEN, 1 DIFFERENT, 2 UNKNOWN (a batch exits 0; its summary says).
Spec: docs/superpowers/specs/2026-12-03-formal-equivalence-design.md.
"""
from __future__ import annotations

import argparse
import functools
import hashlib
import json
import re
import subprocess
import sys
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path

from tools import equiv
from tools.equiv.extract import extract_function, find_unit, register_jump_kinds, register_jumps_are_tail_calls, \
    registers_as_locals
from tools.equiv.tables import Rodata, function_tables
from tools.equiv.harness import KINDS, ReturnKind, make_harness
from tools.equiv.run import Verdict, check
from tools.equiv.callees import keep_masks
from tools.equiv.table_rows import single_row
from tools.family_members import TextImage
from tools.import_stubs import stub_range
from tools.progress import LOAD_BASE, load_functions, registered_addresses

MACRO_DEFINITION = re.compile(
    r"^#define\s+(\w+)\(address,\s*(\w+)(?:,\s*kind)?\)\s*(?:\\\s*\n\s*)?GT_DECOMP(?:_NESTED)?\(address,\s*"
    r"((?:\w+::)*)\2,\s*(?:gt::)?ReturnKind::(\w+)\)", re.MULTILINE)
DEFINITION = re.compile(
    r"^#define\s+(\w+)\(address,\s*(\w+),\s*kind\)\s*(?:\\\s*\n\s*)?GT_DECOMP(?:_NESTED)?\(address,\s*"
    r"((?:\w+::)*)\2,\s*(?:gt::)?ReturnKind::kind\)", re.MULTILINE)
DEFINITION = re.compile(
    r"^[ \t]*(?:static\s+|inline\s+)*void\s+(\w+)\((?:psprecomp::)?Runtime\s*&\s*\w*,\s*"
    r"(?:psprecomp::)?AllegrexContext\s*&\s*\w*\)\s*\{", re.MULTILINE)


def _registration(address: int, text: str) -> tuple[str, str, str] | None:
    """(symbol, namespace, kind) of the registration of `address` in a source text."""
    hex_address = f"0x{address:08X}"
    typed = re.search(rf"^GT_FUNCTION\({hex_address}u?, (\w+), (\w+),", text, re.MULTILINE | re.IGNORECASE)
    if typed:
        return f"{typed[1]}_entry", "gt::game", typed[2]
    direct = re.search(rf"^\s*GT_DECOMP(?:_NESTED)?\(\s*{hex_address}u?\s*,\s*((?:\w+::)*)(\w+)\s*,\s*"
                       rf"(?:gt::)?ReturnKind::(\w+)\s*\)", text, re.MULTILINE | re.IGNORECASE)
    if direct:
        return direct.group(2), direct.group(1).rstrip(":"), direct.group(3)
    shorthand = re.search(rf"^\s*([A-Z][A-Z0-9_]*)\(\s*{hex_address}u?\s*,\s*(\w+)\s*(?:,\s*(\w+)\s*)?\)", text,
                          re.MULTILINE | re.IGNORECASE)
    if shorthand:
        for macro in MACRO_DEFINITION.finditer(text):
            if macro.group(1) == shorthand.group(1):
                # the kind is the call's third argument, or fixed in the macro (`ReturnKind::Word`)
                kind = shorthand.group(3) if macro.group(4) == "kind" else macro.group(4)
                return shorthand.group(2), macro.group(3).rstrip(":"), kind
    return None


def locate(address: int, repo: Path, file: Path | None = None) -> tuple[Path, str, str, ReturnKind]:
    """(source file, symbol, namespace, return kind) from the function's registration (LookupError if none)."""
    candidates = [file] if file else sorted((repo / "src").rglob("*.cpp"))
    for path in candidates:
        text = path.read_text(errors="replace")
        if file is None and address not in registered_addresses(text):
            continue
        found = _registration(address, text)
        if found and found[2] in KINDS:
            return path, found[0], found[1], found[2]  # type: ignore[return-value]
        alone = single_row(address, text)
        row = _registration(address, alone) if alone else None
        if row and row[2] in KINDS:
            return path, row[0], row[1], row[2]  # type: ignore[return-value]
        if file is None:
            raise LookupError(f"{address:08X} is registered in {path} by a macro tools.equiv cannot read")
    raise LookupError(f"{address:08X} is not registered (GT_DECOMP or a shorthand) in {file or repo / 'src'}")


def _body_end(text: str, open_brace: int) -> int:
    """Index just past the brace that closes the one at `open_brace` (skips strings, chars and comments)."""
    depth, i = 0, open_brace
    while i < len(text):
        c = text[i]
        if c in "\"'":
            i += 1
            while i < len(text) and text[i] != c:
                i += 2 if text[i] == "\\" else 1
        elif text.startswith("//", i):
            i = text.find("\n", i)
            if i < 0:
                return len(text)
        elif text.startswith("/*", i):
            i = text.find("*/", i) + 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return len(text)


def _registered_symbols(text: str) -> dict[str, int]:
    symbols: dict[str, int] = {}
    for address in registered_addresses(text):
        found = _registration(address, text)
        if found:
            symbols[found[0]] = address
    return symbols


TYPED_DEFINITION = re.compile(r"^GT_FUNCTION\(0x[0-9A-Fa-f]{8}u?, (\w+), \w+,\s*\([^()]*\)\) \{", re.MULTILINE)
PAGE = re.compile(r'^#include "(gt/functions/\w+\.hpp)"\n', re.MULTILINE)


HEADER = re.compile(r'^#include "(gt/[\w/]+\.hpp)"', re.MULTILINE)


def _pages_of_its_headers(text: str, include: Path) -> set[str]:
    """The headers of include/gt/functions that the file's other headers bring whole: declaring their functions again would not compile."""
    pages: set[str] = set()
    seen: set[str] = set()
    todo = [name for name in HEADER.findall(text) if not name.startswith("gt/functions/")]
    while todo:
        name = todo.pop()
        if name in seen or not (include / name).is_file():
            continue
        seen.add(name)
        for inner in HEADER.findall((include / name).read_text()):
            if inner.startswith("gt/functions/"):
                pages.add(inner)
            else:
                todo.append(inner)
    return pages


def _only_called(text: str, include: Path) -> str:
    """The file with the declarations it uses in place of the headers of include/gt/functions, which declare every function of the game."""
    whole = _pages_of_its_headers(text, include)
    names = PAGE.findall(text)
    if not names or not all((include / name).is_file() for name in names):
        return text
    pages = [include / name for name in names if name not in whole]
    used = set(re.findall(r"\w+", re.sub(r"//[^\n]*", "", text)))
    lines = [line for page in pages for line in page.read_text().splitlines()
             if (found := re.match(r"GT_DECLARE(?:_GUEST|_VARIADIC)?\(0x[0-9A-F]{8}u, (\w+),", line)) and found[1] in used]
    types = '#include "gt/types/declared.hpp"\n' if any("Ptr<" in line for line in lines) else ""
    declared = f'#include "direct_call.hpp"\n{types}' 'namespace gt::game {\nusing u32 = std::uint32_t;\nusing s32 = std::int32_t;\n' + "\n".join(lines) + "\n}\n"
    at = PAGE.search(text).start()
    return text[:at] + declared + PAGE.sub("", text[at:])


def reduce_source(text: str, keep_symbol: str, include: Path | None = None) -> str:
    """The file with every other registered function's body replaced by a call through the oracle (spec decision 1):
    a direct C++ call to another decompiled function counts as a call to its address. Helpers and the rest stay."""
    stubs = {symbol: address for symbol, address in _registered_symbols(text).items() if symbol != keep_symbol}
    for match in reversed(list(TYPED_DEFINITION.finditer(text))):  # their calls go through the oracle already
        if f"{match[1]}_entry" != keep_symbol:
            text = text[:match.start()] + text[_body_end(text, match.end() - 1):]
    if include is not None:
        text = _only_called(text, include)
    out, last = [], 0
    for match in DEFINITION.finditer(text):
        address = stubs.get(match.group(1))
        if address is None:
            continue
        end = _body_end(text, match.end() - 1)
        indent = re.match(r"[ \t]*", match.group(0)).group(0)
        out.append(text[last:match.start()])
        out.append(
            f"{indent}void {match.group(1)}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {{"
            f"  // tools.equiv: a registered function, called through the oracle\n"
            f"{indent}    const gt::GuestResult result = equiv_decomp_call(rt, ctx, 0x{address:08X}u);\n"
            f"{indent}    ctx.gpr[2] = result.v0;\n"
            f"{indent}    ctx.gpr[3] = result.v1;\n"
            f"{indent}    ctx.fpr[0] = result.f0;\n"
            f"{indent}}}")
        last = end
    out.append(text[last:])
    return '#include "equiv_oracle.hpp"\n' + "".join(out)


def tool_version(tool: Path) -> str:
    try:
        output = subprocess.run([str(tool), "--version"], capture_output=True, text=True, timeout=60).stdout
    except (OSError, subprocess.TimeoutExpired):
        return ""
    found = re.search(r"(\d+\.\d+(?:\.\d+)?)", output)
    return found.group(1) if found else output.strip()


def _digest(*parts: str) -> str:
    digest = hashlib.sha256()
    for part in parts:
        digest.update(part.encode())
        digest.update(b"\0")
    return digest.hexdigest()


def _headers() -> str:
    """The verification headers' text: a change to the model is a change to what a verdict proved."""
    return "".join(path.name + path.read_text() for path in sorted(equiv.INCLUDE_DIR.glob("*.hpp")))


@functools.lru_cache(maxsize=2)
def _text_image(elf: Path) -> TextImage:
    return TextImage.from_elf(elf.read_bytes())


def is_import_stub(repo: Path, address: int) -> bool:
    """Whether `address` lies in `.sceStub.text` of REPO/extracted/EBOOT.elf: `jr $ra; nop` on disk, the HLE import at
    run time, so never a decompilation target (tools.import_stubs). Without the ELF, no."""
    elf = repo / "extracted" / "EBOOT.elf"
    if not elf.is_file():
        return False
    start, end = _stub_range(elf)
    return start <= address < end


@functools.lru_cache(maxsize=2)
def _stub_range(elf: Path) -> tuple[int, int]:
    return stub_range(elf.read_bytes())


def callee_keep_masks(repo: Path, code: str) -> dict[int, int]:
    """The result registers each statically known callee of the original never writes (tools.equiv.callees); without
    the ELF none, which is the precise-but-weaker model (every callee writes them)."""
    elf = repo / "extracted" / "EBOOT.elf"
    if not elf.is_file():
        return {}
    return keep_masks(repo, code, _text_image(elf), _stub_range(elf))


def register_tail_calls_of(repo: Path, address: int, size: int) -> bool:
    """Whether the function's register jumps (`jr` not via $ra) are tail calls, read from its asm in
    REPO/extracted/EBOOT.elf (register_jumps_are_tail_calls); without the ELF, no (they stay unsupported)."""
    elf = repo / "extracted" / "EBOOT.elf"
    if not elf.is_file():
        return False
    words, relocs = _text_image(elf).function(address - LOAD_BASE, size)
    return register_jumps_are_tail_calls(words, relocs, address)


def tail_jumps_of(repo: Path, address: int, size: int) -> list[bool] | None:
    """Per `jr` not via $ra of the function (register_jump_kinds), whether it is a tail call, when the function holds
    both tail calls and other register jumps (a switch beside a virtual call, 08B114CC); else None (the all-or-nothing
    register_tail_calls_of reading applies). Without the ELF, None."""
    elf = repo / "extracted" / "EBOOT.elf"
    if not elf.is_file():
        return None
    words, relocs = _text_image(elf).function(address - LOAD_BASE, size)
    kinds = register_jump_kinds(words, relocs, address)
    return kinds if any(kinds) and not all(kinds) else None


FLOAT_USE = re.compile(r"\b(?:fpr|vfpu\w*|fcr31|float|double|float_at|put_float|psp_\w+)\b")


def uses_float_operations(original: str, decompiled: str) -> bool:
    """Whether either side may compute with floats (an FPU/VFPU register, a float type or a float helper): then a proof
    needs the NaN hazard run (tools.equiv.run). Integer-only code never reaches a float operation."""
    return bool(FLOAT_USE.search(original) or FLOAT_USE.search(decompiled))


@functools.lru_cache(maxsize=2)
def _rodata(elf: Path) -> Rodata:
    return Rodata.from_elf(elf.read_bytes())


def jump_tables_of(repo: Path, address: int, size: int) -> dict[int, int]:
    """The jump tables the function's relocated addresses point at (tools.equiv.tables); none without the ELF."""
    elf = repo / "extracted" / "EBOOT.elf"
    if not elf.is_file():
        return {}
    words, relocs = _text_image(elf).function(address - LOAD_BASE, size)
    return function_tables(_rodata(elf), words, relocs, address)


def later_units(generated: Path, unit: Path, count: int = 2) -> list[str]:
    """The texts of the generated units after `unit`: a function can run past the end of its unit."""
    match = re.fullmatch(r"(generated_unit_)(\d+)(\.cpp)", unit.name)
    if not match:
        return []
    paths = [generated / f"{match[1]}{int(match[2]) + n:0{len(match[2])}d}{match[3]}" for n in range(1, count + 1)]
    return [path.read_text(errors="replace") for path in paths if path.is_file()]


def function_end(functions: dict[int, int], address: int) -> int:
    """Where the function at `address` ends: functions.tsv's size, cut at the next function's start when that lies
    inside it (the list has overlapping entries, 08864A74 covers the function that follows it)."""
    end = address + functions[address]
    return min([end, *(other for other in functions if address < other < end)])


@dataclass
class Program:
    """A harness program ready for a checker: what prove() hands ESBMC and tools.equiv.fuzz compiles natively."""
    program: str
    includes: list[Path]
    work: Path
    symbol: str
    float_operations: bool
    digest_parts: tuple[str, ...]
    falls_into: list[int]


def build_program(address: int, repo: Path, recomp: Path, file: Path | None, sabotage: bool,
                  unwind: int = 8) -> Program | Verdict:
    """The harness program for one function, or the UNKNOWN verdict that stops before one exists."""
    if is_import_stub(repo, address):
        return Verdict("UNKNOWN", unwind=unwind, reason="unsupported: import stub (.sceStub.text), the HLE import at run "
                       "time: not a decompilation target")
    try:
        path, symbol, namespace, kind = locate(address, repo, file)
    except LookupError as error:
        return Verdict("UNKNOWN", unwind=unwind, reason=str(error))
    functions = {vaddr + LOAD_BASE: size for vaddr, size in load_functions(recomp / "analysis" / "functions.tsv").items()}
    if address not in functions:
        return Verdict("UNKNOWN", unwind=unwind, reason=f"{address:08X} is not in functions.tsv")
    end = function_end(functions, address)
    unit = find_unit(recomp / "generated", address)
    if unit is None:
        return Verdict("UNKNOWN", unwind=unwind, reason=f"no generated unit holds L_{address:08X}")
    original = extract_function(unit.read_text(errors="replace"), address, end, frozenset(functions),
                                register_tail_calls=register_tail_calls_of(repo, address, end - address),
                                tail_jumps=tail_jumps_of(repo, address, end - address),
                                outside_is_tail=True, tables=jump_tables_of(repo, address, end - address),
                                later_units=later_units(recomp / "generated", unit))
    if original.unsupported:
        return Verdict("UNKNOWN", unwind=unwind, reason="unsupported: " + "; ".join(original.unsupported[:5]))
    work = recomp / "analysis" / "equiv" / f"{address:08X}"
    work.mkdir(parents=True, exist_ok=True)
    decompiled = work / "decomp.cpp"
    text = path.read_text(errors="replace")
    reduced = reduce_source(single_row(address, text) or text, symbol, repo / "include")
    decompiled.write_text(reduced)
    vfpu = "vfpu" in original.code or "vfpu" in reduced
    harness = make_harness(original, symbol, namespace, kind, address, end, sabotage=sabotage, model_vfpu=vfpu,
                           keep_masks=callee_keep_masks(repo, original.code))
    code = registers_as_locals(original.code)  # loops the checker can unwind to their trip count
    program = original.prelude + f'#include "{decompiled}"\n' + code + harness
    includes = [equiv.INCLUDE_DIR, repo / "include", repo / "host", equiv.RECOMP_INCLUDE_DIR, path.parent]
    return Program(program=program, includes=includes, work=work, symbol=symbol,
                   float_operations=uses_float_operations(original.code, reduced),
                   digest_parts=(reduced, original.prelude, code, harness), falls_into=list(original.falls_into))


def prove(address: int, repo: Path, recomp: Path, file: Path | None, unwind: int, timeout: int,
          sabotage: bool, why: bool = False, complete: bool = True, slice_name: str = "gt-heavy.slice",
          previous: dict | None = None) -> Verdict:
    """The verdict for one function. `previous` (a recorded verdict, --resume) is returned as is when it decided the
    same sources: the reduced decompiled file, the extracted original, the harness and the verification headers."""
    built = build_program(address, repo, recomp, file, sabotage, unwind)
    if isinstance(built, Verdict):
        return built
    digest = _digest(*built.digest_parts, str(unwind), _headers())
    if previous and previous.get("digest") == digest and previous.get("verdict") in ("PROVEN", "DIFFERENT"):
        return Verdict(previous["verdict"], complete=previous.get("complete", False), unwind=previous.get("unwind", 0),
                       seconds=previous.get("seconds", 0.0), reason=previous.get("reason", ""),
                       calls=previous.get("calls", 0), unwindset=previous.get("unwindset", ""), digest=digest,
                       resumed=True)
    verdict = check(built.program, built.includes, equiv.ESBMC, unwind=unwind, timeout=timeout, workdir=built.work,
                    explain=why, complete=complete, slice_name=slice_name, float_operations=built.float_operations)
    verdict.digest = digest
    if verdict.verdict == "DIFFERENT" and built.falls_into:
        # the model has the original go on at the next function after the call returns; a callee that never returns
        # (a throw) makes a decompiled side that ends there equal in practice, so this difference may be no difference
        verdict.verdict = "UNKNOWN"
        verdict.reason = (f"differs from the original, which goes on at {built.falls_into[0]:08X} after a call that "
                          f"may never return; not shown to be a real difference: {verdict.reason}")
    return verdict


def _record_path(address: int, recomp: Path, sabotage: bool) -> Path:
    """A function's verdict file; a sabotage run has its own, so it never replaces the function's verdict."""
    return recomp / "analysis" / "equiv" / f"{address:08X}{'.sabotage' if sabotage else ''}.json"


def _record(path: Path, address: int, verdict: Verdict, version: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({
        "address": f"{address:08X}", "verdict": verdict.verdict, "complete": verdict.complete,
        "unwind": verdict.unwind, "unwindset": verdict.unwindset, "calls": verdict.calls, "tool": "esbmc",
        "tool_version": version,
        "seconds": verdict.seconds, "reason": verdict.reason, "counterexample": verdict.counterexample,
        "digest": verdict.digest}, indent=2) + "\n")


def _line(address: int, verdict: Verdict) -> str:
    loops = f", loops {verdict.unwindset}" if verdict.unwindset else ""
    kind = (" (complete)" if verdict.complete else f" (bounded, unwind {verdict.unwind}{loops})") \
        if verdict.verdict == "PROVEN" else ""
    reason = f": {verdict.reason}" if verdict.reason else ""
    return f"{address:08X} {verdict.verdict}{kind} {verdict.seconds} s{reason}"


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="python -m tools.equiv", description=__doc__.split("\n")[0])
    parser.add_argument("address", nargs="?", help="runtime address (hex)")
    parser.add_argument("--file", type=Path, help="source file holding the decompiled function (default: under src/)")
    parser.add_argument("--unwind", type=int, default=8)
    parser.add_argument("--timeout", type=int, default=300, help="seconds per model-checker run")
    parser.add_argument("--sabotage", action="store_true", help="flip s0 at the decompiled entry (must be DIFFERENT)")
    parser.add_argument("--why", action="store_true",
                        help="for DIFFERENT, name the failed equality (bisection: a few more checker runs)")
    parser.add_argument("--skip-complete", action="store_true",
                        help="no complete run: a proof stays bounded (a big batch; bounded counts as verified)")
    parser.add_argument("--resume", action="store_true",
                        help="skip functions whose verdict file says PROVEN or DIFFERENT (UNKNOWN ones run again)")
    parser.add_argument("--batch", type=Path, help='file of "ADDRESS [SRC]" lines')
    parser.add_argument("--summary", type=Path, help="TSV written by --batch")
    parser.add_argument("--repo", type=Path, default=equiv.REPO)
    parser.add_argument("--recomp", type=Path, help="recompiler output (default: REPO/recomp)")
    parser.add_argument("--slice", default="gt-heavy.slice",
                        help="systemd slice of the model-checker runs (a helper's batches: their own, beside verdicts)")
    args = parser.parse_args(argv)
    if (args.address is None) == (args.batch is None):
        parser.error("give one ADDRESS or --batch LIST")
    args.repo = args.repo.resolve()
    recomp = (args.recomp or args.repo / "recomp").resolve()  # the harness includes decomp.cpp by this path
    version = tool_version(equiv.ESBMC)
    jobs: list[tuple[int, Path | None]] = []
    if args.batch:
        for line in args.batch.read_text().splitlines():
            fields = line.split()
            if fields and not fields[0].startswith("#"):
                jobs.append((int(fields[0], 16), Path(fields[1]) if len(fields) > 1 else None))
    else:
        jobs.append((int(args.address, 16), args.file))
    results: list[tuple[int, Verdict]] = []
    if args.batch and args.summary:  # a row per function as it is decided, so a killed batch keeps its rows
        args.summary.write_text("address\tverdict\tcomplete\tseconds\treason\tresumed\n")
    for address, file in jobs:
        recorded = _record_path(address, recomp, args.sabotage)
        previous = None
        if args.resume and recorded.exists():
            try:
                previous = json.loads(recorded.read_text())
            except ValueError:
                previous = None
        try:
            verdict = prove(address, args.repo, recomp, file, args.unwind, args.timeout, args.sabotage, args.why,
                            not args.skip_complete, args.slice, previous)
        except Exception as error:  # one function the tool cannot handle must not stop a batch of thousands
            verdict = Verdict("UNKNOWN", reason=f"internal error: {type(error).__name__}: {error}")
        if verdict.resumed:
            print(f"{address:08X} skipped ({verdict.verdict} already)", flush=True)
        else:
            _record(recorded, address, verdict, version)
            print(_line(address, verdict), flush=True)
        results.append((address, verdict))
        if args.batch and args.summary:
            with args.summary.open("a") as summary:
                summary.write(f"{address:08X}\t{verdict.verdict}\t{int(verdict.complete)}\t{verdict.seconds}\t"
                              f"{verdict.reason.replace(chr(9), ' ')}\t{int(verdict.resumed)}\n")
    if args.batch:
        count = {kind: sum(v.verdict == kind for _, v in results) for kind in ("PROVEN", "DIFFERENT", "UNKNOWN")}
        complete = sum(v.verdict == "PROVEN" and v.complete for _, v in results)
        print(f"PROVEN {count['PROVEN']} (complete {complete}), DIFFERENT {count['DIFFERENT']}, UNKNOWN {count['UNKNOWN']}")
        return 0
    return {"PROVEN": 0, "DIFFERENT": 1, "UNKNOWN": 2}[results[0][1].verdict]


if __name__ == "__main__":
    sys.exit(main())
