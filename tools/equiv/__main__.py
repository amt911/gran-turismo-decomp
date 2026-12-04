"""python -m tools.equiv: prove a decompiled function equal to its recompiled original for all inputs.

    .venv/bin/python -m tools.equiv ADDRESS [--file SRC] [--unwind N] [--timeout S] [--sabotage] [--why]
    .venv/bin/python -m tools.equiv --batch LIST --summary TSV [...]      # LIST: one "ADDRESS [SRC]" per line

Prints the verdict and writes recomp/analysis/equiv/<ADDRESS>.json (the work files, game-derived, go in
recomp/analysis/equiv/<ADDRESS>/). Exit code: 0 PROVEN, 1 DIFFERENT, 2 UNKNOWN (a batch exits 0; its summary says).
Spec: docs/superpowers/specs/2026-12-03-formal-equivalence-design.md.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path

from tools import equiv
from tools.equiv.extract import extract_function, find_unit
from tools.equiv.harness import KINDS, ReturnKind, make_harness
from tools.equiv.run import Verdict, check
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


def reduce_source(text: str, keep_symbol: str) -> str:
    """The file with every other registered function's body replaced by a call through the oracle (spec decision 1):
    a direct C++ call to another decompiled function counts as a call to its address. Helpers and the rest stay."""
    stubs = {symbol: address for symbol, address in _registered_symbols(text).items() if symbol != keep_symbol}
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


def prove(address: int, repo: Path, recomp: Path, file: Path | None, unwind: int, timeout: int,
          sabotage: bool, why: bool = False, complete: bool = True, slice_name: str = "gt-heavy.slice") -> Verdict:
    try:
        path, symbol, namespace, kind = locate(address, repo, file)
    except LookupError as error:
        return Verdict("UNKNOWN", unwind=unwind, reason=str(error))
    functions = {vaddr + LOAD_BASE: size for vaddr, size in load_functions(recomp / "analysis" / "functions.tsv").items()}
    if address not in functions:
        return Verdict("UNKNOWN", unwind=unwind, reason=f"{address:08X} is not in functions.tsv")
    end = address + functions[address]
    unit = find_unit(recomp / "generated", address)
    if unit is None:
        return Verdict("UNKNOWN", unwind=unwind, reason=f"no generated unit holds L_{address:08X}")
    original = extract_function(unit.read_text(errors="replace"), address, end, frozenset(functions))
    if original.unsupported:
        return Verdict("UNKNOWN", unwind=unwind, reason="unsupported: " + "; ".join(original.unsupported[:5]))
    work = recomp / "analysis" / "equiv" / f"{address:08X}"
    work.mkdir(parents=True, exist_ok=True)
    decompiled = work / "decomp.cpp"
    reduced = reduce_source(path.read_text(errors="replace"), symbol)
    decompiled.write_text(reduced)
    vfpu = "vfpu" in original.code or "vfpu" in reduced
    program = (f'#include "{decompiled}"\n' + original.code +
               make_harness(original, symbol, namespace, kind, address, end, sabotage=sabotage, model_vfpu=vfpu))
    includes = [equiv.INCLUDE_DIR, repo / "include", repo / "host", equiv.RECOMP_INCLUDE_DIR, path.parent]
    return check(program, includes, equiv.ESBMC, unwind=unwind, timeout=timeout, workdir=work, explain=why,
                 complete=complete, slice_name=slice_name)


def _record(address: int, verdict: Verdict, recomp: Path, version: str) -> None:
    folder = recomp / "analysis" / "equiv"
    folder.mkdir(parents=True, exist_ok=True)
    (folder / f"{address:08X}.json").write_text(json.dumps({
        "address": f"{address:08X}", "verdict": verdict.verdict, "complete": verdict.complete,
        "unwind": verdict.unwind, "tool": "esbmc", "tool_version": version, "seconds": verdict.seconds,
        "reason": verdict.reason, "counterexample": verdict.counterexample}, indent=2) + "\n")


def _line(address: int, verdict: Verdict) -> str:
    kind = (" (complete)" if verdict.complete else f" (bounded, unwind {verdict.unwind})") \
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
    recomp = args.recomp or args.repo / "recomp"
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
    for address, file in jobs:
        recorded = recomp / "analysis" / "equiv" / f"{address:08X}.json"
        if args.resume and recorded.exists():
            previous = json.loads(recorded.read_text()).get("verdict")
            if previous in ("PROVEN", "DIFFERENT"):
                print(f"{address:08X} skipped ({previous} already)", flush=True)
                if not args.batch:
                    return 0 if previous == "PROVEN" else 1
                continue
        verdict = prove(address, args.repo, recomp, file, args.unwind, args.timeout, args.sabotage, args.why,
                        not args.skip_complete, args.slice)
        _record(address, verdict, recomp, version)
        print(_line(address, verdict), flush=True)
        results.append((address, verdict))
    if args.batch:
        if args.summary:
            rows = ["address\tverdict\tcomplete\tseconds\treason"]
            rows += [f"{a:08X}\t{v.verdict}\t{int(v.complete)}\t{v.seconds}\t{v.reason.replace(chr(9), ' ')}"
                     for a, v in results]
            args.summary.write_text("\n".join(rows) + "\n")
        count = {kind: sum(v.verdict == kind for _, v in results) for kind in ("PROVEN", "DIFFERENT", "UNKNOWN")}
        complete = sum(v.verdict == "PROVEN" and v.complete for _, v in results)
        print(f"PROVEN {count['PROVEN']} (complete {complete}), DIFFERENT {count['DIFFERENT']}, UNKNOWN {count['UNKNOWN']}")
        return 0
    return {"PROVEN": 0, "DIFFERENT": 1, "UNKNOWN": 2}[results[0][1].verdict]


if __name__ == "__main__":
    sys.exit(main())
