"""The first half of tools.direct_calls for the functions written before the structured rewrites: says their bodies in the vocabulary
of include/gt/game/structured.hpp, gives them their parameters with tools.direct_calls and moves them to src/game/unsorted/fn_XXXXXXXX.cpp,
one file per 16 KiB of code.

    .venv/bin/python -m tools.direct_calls_older [--dry-run] [--only ADDR,...] src/game/unsorted/hot_batch_201.cpp ...
    .venv/bin/python -m tools.signature_header

The files give their helpers names of their own, so a helper is known by what its definition says, never by its name. A function that
uses anything else stays where it is, with the reason.
"""

import argparse
import dataclasses
import functools
import re
import sys
from collections import ChainMap, Counter
from collections.abc import Iterable, Mapping, Sequence
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass
from itertools import repeat
from pathlib import Path

from tools.direct_calls import (_ANY_CALL, _CALLS, _HEAD, _NO_CALLS, Converted, Function, Left, Shared, Table, _apply, _pure, _with_comment, arguments, closing, convert_shared, load_table,
                                in_block, masked, parse, scope_end, walk, _target)
from tools.direct_calls_families import made_functions
from tools.signature_header import KINDS
from tools.signatures import Signature

STRUCTURED = (Path("include/gt/game/structured.hpp"), Path("include/gt/game/hot_common.hpp"))
OUT = Path("src/game/unsorted")
_DEFINITION = re.compile(r"^[ \t]*(?:(?:static|inline|constexpr|\[\[maybe_unused\]\]) )*(?P<type>(?:const )?[\w:]+)[ &]+(?P<name>\w+)\((?P<parameters>(?:[^{;]|\{\})*)\)\s*(?:noexcept )?\{",
                         re.MULTILINE)
_INLINE_LINES = 14  # a longer body that functions share stays shared


def plain_types(text: str) -> str:
    """The type and namespace names as structured.hpp has them."""
    text = re.sub(r"\bstd::(u?)int(8|16|32|64)_t\b", lambda m: f"{'u' if m[1] else 's'}{m[2]}", text)
    text = re.sub(r"\b(u?)int(8|16|32|64)_t\b", lambda m: f"{'u' if m[1] else 's'}{m[2]}", text)
    # `gt::trunc_word` stays: some files have a helper of that name, which ends with the call to it
    text = re.sub(r"(?<!\w)(?:::)?(?:psprecomp|gt)::(?!guest|trunc_word\b)", "", text)
    text = re.sub(r"\b(?:game::)?(?:hot|structured)::", "", text)
    return re.sub(r"\bgame::(?=guest::)", "", text).replace("gt::guest::", "guest::")


# ---- Helpers, by what they do

def definitions(text: str) -> dict[str, list[tuple[re.Match, str]]]:
    """name -> its definitions (match, body with braces) in a masked text. Functions of the game are not helpers."""
    found: dict[str, list[tuple[re.Match, str]]] = {}
    for match in _DEFINITION.finditer(text):
        if not match["name"].startswith("func_") and match["name"] not in ("if", "for", "while", "switch"):
            found.setdefault(match["name"], []).append((match, text[match.end() - 1:closing(text, match.end() - 1) + 1]))
    return found


def parameters_of(text: str) -> list[tuple[str, str]]:
    """(type, name) of each parameter."""
    pairs = []
    for one in arguments(re.sub(r"\s+", " ", text)):
        one = one.split(" = ")[0]
        match = re.fullmatch(r"(.*?[ &]+)(\w+)", one)
        pairs.append((match[1].strip(), match[2]) if match else (one, ""))
    return pairs


def meaning(match: re.Match, body: str) -> str:
    """A definition without what does not change it: specifiers, names of parameters, casts to the size a load or a store has."""
    parameters = parameters_of(plain_types(match["parameters"]))
    text = plain_types(re.sub(r"\s+", " ", body))
    for number, (_, name) in enumerate(parameters):
        if name:
            text = re.sub(rf"(?<![\w.]){name}\b", f"${number}", text)
    kinds = ",".join(kind.replace("const ", "").replace(" &", "") for kind, _ in parameters)
    return f"{plain_types(match['type'])}({kinds}){text}".replace("static_cast<u32>($1)", "$1")


def known_helpers(sources: Sequence[str]) -> dict[str, str]:
    """meaning -> name, of the helpers of the vocabulary."""
    known = {}
    for source in sources:
        for name, found in definitions(masked(source)).items():
            for match, body in found:
                known.setdefault(meaning(match, body), name)
    known["u32(Runtime,u32){ return static_cast<u8>($0.memory().load8($1)); }"] = "u8_at"
    known["void(Runtime,u32,u32){ $0.memory().store8($1, static_cast<u8>($2)); }"] = "put8"
    known["void(AllegrexContext,u32){ $0.pc = $1; }"] = "tail_call"
    known["u32(u32){ return static_cast<u32>(static_cast<s32>($0)); }"] = "u32"
    known["u32(Runtime,AllegrexContext,u32,u32,std::initializer_list<u32>){ $1.gpr[3] = word($0, $2); $1.gpr[2] = word($0, $1.gpr[3] + $3); return call_set($0, $1, $1.gpr[2], $4); }"] = "call_virtual"
    return known


_ARGUMENTS = re.compile(r"(?:unsigned|u32) \w+ = (?:4|12)u; for \(const (?:u32|float|auto) \w+ : \$[34]\) (?:\{ )?(?:if \(\w+ <= (?:11|15|19)u\) )?\$1\.[gf]pr\[\w+\+\+\] = \w+;(?: \})?")
_KEEPS = re.compile(r"\$1\.gpr\[2\] = (?:\w+\.v0|call_guest)|take\(\$1, \w+\)")


def call_helper(match: re.Match, body: str, callers: Mapping[tuple[str, int], "CallHelper"]) -> "CallHelper | None":
    """What a helper that only calls (context, target, arguments, floats) gives back, None when it does anything else."""
    kinds = [kind.replace("const ", "") for kind, _ in parameters_of(plain_types(match["parameters"]))]
    virtual = kinds[:4] == ["Runtime &", "AllegrexContext &", "u32", "u32"]
    if virtual:
        kinds.pop(3)
    if kinds[:3] != ["Runtime &", "AllegrexContext &", "u32"] or kinds[3:] not in ([], ["std::initializer_list<u32>"], ["std::initializer_list<u32>", "std::initializer_list<float>"]):
        return None
    text = meaning(match, body)
    text = text[text.index("{") + 1:-1].strip()
    sets = _ARGUMENTS.search(text) is not None
    text = _ARGUMENTS.sub("", text).strip()
    text = re.sub(r"\breg = 12u; for \(const float \w+ : \$[34]\) \$1\.fpr\[reg\+\+\] = \w+; ", "", text)
    pointer = text.startswith("$1.gpr[2] = $2; ")
    text = text.removeprefix("$1.gpr[2] = $2; ")
    text = re.sub(r"^take\(\$1, (call_guest\([^;]*\))\); return \$1\.gpr\[2\];$", r"$1.gpr[2] = \1; return $1.gpr[2];", text)
    text = re.sub(r"(= call_\w+\([^;]*;) \$1\.gpr\[2\] = (\w+)\.v0; \$1\.gpr\[3\] = \2\.v1; (?:\$1\.gpr\[5\] = \2\.a1; )?\$1\.fpr\[0\] = \2\.f0;", r"\1 take($1, \2);", text)
    given = plain_types(match["type"])
    if given not in ("void", "u32", "float", "GuestResult"):
        return None
    if virtual:
        return virtual_helper(text, given, sets, callers)
    passed = r"\$0, \$1, \$2(?:, \$3)?(?:, \$4|, \{\})*"
    text = re.sub(r"^call_here\(\$0, \$1, \$2\); return \$1\.gpr\[2\];$", "$1.gpr[2] = call_guest($0, $1, $2, $3); return $1.gpr[2];", text)
    inner = re.search(rf"\b(\w+)\({passed}\)(\.v0|\.f0)?", text)
    below = None if inner is None else callers.get((inner[1], 2 if "$4" in inner[0] or "{}" in inner[0] else 1 if "$3" in inner[0] else 0)) or callers.get((inner[1], 2))
    if inner is not None and inner[1] == "call_indirect" and below is None:
        below = CallHelper("GuestResult", True, False, "call_pointer")
    if inner is None or inner[1] != "call_guest" and below is None:
        return None
    rest = text[:inner.start()] + "CALL" + (inner[2] or "") + text[inner.end():]
    if inner[1] == "call_guest":
        keeps = _KEEPS.search(rest) is not None or re.search(r"\$1\.gpr\[2\] = CALL", rest) is not None
        simple = re.fullmatch(r"(?:const )?GuestResult (\w+) = CALL; (?:take\(\$1, \1\); |\$1\.[gf]pr\[(?:2|3|5|0)\] = \1\.(?:v0|v1|f0|a1); ?)*(?:return \1(?:\.v0|\.f0)?;)?", rest)
        simple = simple or re.fullmatch(r"\$1\.gpr\[2\] = CALL(?:\.v0)?;(?: return \$1\.gpr\[2\];)?|return CALL(?:\.v0|\.f0)?;|CALL;", rest)
    else:
        keeps, sets = below.keeps, sets or below.sets
        simple = re.fullmatch(r"(?:return )?CALL(?:\.v0|\.f0)?;", rest)
    if not simple:
        return None
    form = "call" if below is None else below.form
    return CallHelper(given, keeps, sets, "call_pointer" if pointer and form == "call" else form)


def virtual_helper(text: str, given: str, sets: bool, callers: Mapping[tuple[str, int], "CallHelper"]) -> "CallHelper | None":
    """The same of one that takes an object and a place in its table of methods."""
    text = re.sub(r"const u32 (\w+) = ([^;]*); ", lambda m: f"<{m[1]}={m[2]}>", text)
    named = dict(re.findall(r"<(\w+)=([^>]*)>", text))
    text = re.sub(r"<[^>]*>", "", text)
    if re.search(rf"\$1\.gpr\[2\] = (?:word\(\$0, \$2\)|{'|'.join([name for name, value in named.items() if value == 'word($0, $2)'] or ['-'])}); ", text):
        return None  # v0 holds the table, not the method: another one than call_virtual
    text = re.sub(r"\$1\.gpr\[(?:2|3|25)\] = (?:\w+|word\(\$0, (?:\$2|\$1\.gpr\[3\] \+ \$3|\w+ \+ \$3)\)); ", "", text)
    call = re.search(r"\b(\w+)\(\$0, \$1, (.*?), \$4(?:, \$5|, \{\})*\)", text)
    if call is None or not (call[1] in ("call_guest", "call_indirect") or any(name == call[1] for name, _ in callers)):
        return None
    target = call[2]
    for _ in range(3):
        target = re.sub(r"\b([a-z]\w*)\b(?!\()", lambda m: named.get(m[1], m[1]), target)
    if target not in ("word($0, word($0, $2) + $3)", "$1.gpr[2]", "word($0, $1.gpr[3] + $3)"):
        return None
    rest = text[:call.start()] + "CALL" + text[call.end():]
    if not re.fullmatch(r"(?:return )?CALL(?:\.v0|\.f0)?;|\$1\.gpr\[2\] = CALL(?:\.v0)?;(?: return \$1\.gpr\[2\];)?|(?:const )?GuestResult (\w+) = CALL; "
                        r"(?:take\(\$1, \1\); |\$1\.[gf]pr\[(?:2|3|5|0)\] = \1\.(?:v0|v1|f0|a1); ?)*(?:return \1(?:\.v0|\.f0)?;)?", rest):
        return None
    keeps = call[1] != "call_guest" or _KEEPS.search(text) is not None or "$1.gpr[2] = " in rest
    return CallHelper(given, keeps, sets, "call_virtual")


@dataclass(frozen=True)
class CallHelper:
    gives: str  # void, u32, float, GuestResult
    keeps: bool  # leaves the result in the registers
    sets: bool  # leaves the arguments in the registers
    form: str = "call"  # or call_pointer, call_virtual


# ---- A body in the vocabulary

def _memory(text: str) -> str:
    text = re.sub(r"\brt\.memory\(\)\.load32\(", "word(rt, ", text)
    text = re.sub(r"\brt\.memory\(\)\.load(8|16)\(", r"u\1_at(rt, ", text)
    text = re.sub(r"\brt\.memory\(\)\.store32\(", "put(rt, ", text)
    return re.sub(r"\brt\.memory\(\)\.store(8|16)\(", r"put\1(rt, ", text)


def _simple_assignments(text: str) -> str:
    """`a = b = X;` and `a += X;` of registers, as assignments of one register."""
    register = r"ctx\.[gf]pr\[\d+\]"
    while True:
        clean = masked(text)
        edits = []
        for node in walk(parse(clean, 0)[0]):
            if node.kind != "plain":
                continue
            twice = re.match(rf"((?:{register}|[\w ]+?) = )({register}) = (?!=)", clean[node.start:node.end])
            changed = re.match(rf"({register}) ([-+*/|&^]|<<|>>)= ", clean[node.start:node.end])
            if twice:
                value = text[node.start + twice.end():node.end - 1]
                new = f"{twice[2]} = {value}; {twice[1]}{twice[2]};"
            elif changed:
                new = f"{changed[1]} = {changed[1]} {changed[2]} ({text[node.start + changed.end():node.end - 1]});"
            else:
                continue
            edits.append((node.start, node.end, new if node.parent.kind == "block" else f"{{ {new} }}"))
        if not edits:
            return text
        text = _apply(text, edits)


_PLACES = [*(f"gpr[{n}]" for n in (3, 12, 13, 14, 15, 24, 25)), *(f"fpr[{n}]" for n in range(1, 12))]


def _places(text: str, result: str) -> str:
    """The registers that only keep something between two calls are variables; the ones nobody reads go."""
    text = re.sub(r"\bput\(rt, \w+\.at\(\w+\), ctx\.gpr\[31\]\);", ";", text)  # where to go back to
    kept = re.search(r"const u32 (\w+) = ctx\.gpr\[31\];", text)
    if kept and len(re.findall(rf"\b{kept[1]}\b", text)) == 2 and f"ctx.gpr[31] = {kept[1]};" in text:
        text = text.replace(kept[0], ";").replace(f"ctx.gpr[31] = {kept[1]};", ";")
    frames = re.findall(r"^    (?:const )?GuestFrame (\w+)\(ctx, ", text, re.MULTILINE)
    early = re.search(r"^( *)const u32 (\w+) = ctx\.gpr\[29\];[^\n]*\n", text, re.MULTILINE)
    opening = re.search(r"^( *)(?:const )?GuestFrame (\w+)\(ctx, (\w+)\);[^\n]*\n", text, re.MULTILINE)
    if early and opening and early.end() <= opening.start() and early[1] == opening[1] and not re.search(rf"\b{early[2]}\b", text[early.end():opening.start()]):
        text = text[:early.start()] + text[early.end():opening.end()] + f"{early[1]}const u32 {early[2]} = {opening[2]}.at({opening[3]});\n" + text[opening.end():]
    if len(frames) == 1 and len(re.findall(r"\bGuestFrame \w+\(", text)) == 1:
        opened = re.search(r"\bGuestFrame \w+\([^;]*;", text).end()
        text = text[:opened] + re.sub(r"ctx\.gpr\[29\](?! *=(?!=))", f"{frames[0]}.at(0u)", text[opened:])
    for register in [*_PLACES, *["fpr[0]"] * (result != "float")]:
        if register not in text or result == "pair" and register == "gpr[3]":
            continue
        spot = re.escape(f"ctx.{register}")
        reads = [m.start() for m in re.finditer(spot + r"(?! *=(?!=))", text)]
        writes = [text.index(";", m.end()) for m in re.finditer(spot + r" *=(?!=)", text)]  # where they are done: what they say may read it first
        if not reads:
            if register == "fpr[0]":  # what an empty callee gives back
                if re.search(r"\.f0\b|\bcall_virtual_float\(", text):  # read here, or by the helper that makes the call
                    text = re.sub(r"\bctx\.fpr\[0\] = (?![^;]*\.f0;)([^;()]*|\w+(?:<float>)?\(0x\w+\));", r"float_before(rt, \1);", text)
                continue
            if register == "gpr[3]" and re.search(r"\.v1\b", re.sub(r"ctx\.gpr\[3\] = \w+\.v1;", "", text)):
                text = re.sub(r"\bctx\.gpr\[3\] = ([^;]*);", r"high_word_before(rt, \1);", text)  # the method may leave it
                continue
            clean, edits = masked(text), []
            for node in walk(parse(clean, 0)[0]):
                match = re.match(spot + r" = ", clean[node.start:node.end]) if node.kind == "plain" else None
                if match:
                    value = text[node.start + match.end():node.end - 1]
                    edits.append((node.start, node.end, ";" if _pure(value) and "(rt, ctx" not in value else f"{value};"))
            text = _apply(text, edits)
            continue
        calls = [closing(masked(text), m.end(1)) for m in _ANY_CALL.finditer(text) if text[m.end() - 1] != "." and text[m.end():m.end() + 1] != "." and m[1] not in _NO_CALLS and not re.search(r"(?:GuestFrame|Saved) $", text[:m.start()])]
        if all(any(w < read and not any(w < call < read for call in calls) for w in writes) for read in reads):
            kind, name = ("u32", f"kept_{'v1' if register == 'gpr[3]' else 'r' + register[4:-1]}") if register[0] == "g" else ("float", f"kept_f{register[4:-1]}")
            text = "{\n    " + f"{kind} {name} = 0{'u' if kind == 'u32' else '.0f'};" + re.sub(spot, name, text)[1:]
        elif register == "gpr[3]" and not writes:
            text = re.sub(spot, "given_high(ctx)", text)
    return re.sub(r"(?m)^ *;\n", "", text)


_LATER = re.compile(r"\b(\w+)\((?=(?:rt, )?ctx, )|\bctx\.gpr\[2\] =(?!=)")


def _past_else(clean: str, at: int) -> int:
    """Where the code goes on after the branch an offset is in: past the other branch."""
    end = scope_end(clean, at)
    other = re.compile(r"\}\s*else\b").match(clean, end)
    return parse(clean, other.end())[1] if other else min(end + 1, len(clean))


def _low_words_before(text: str, result: str, file: "File") -> str:
    """What v0 holds at a call through a pointer is the result of an empty callee: the pointer itself (`call_pointer`) or another value."""
    kept = re.findall(r"\bctx\.fpr\[0\] = ([^;]*);", text)
    last = re.search(r"\b(?:gt::)?tail_call\((?:rt, )?ctx, (?!0x)", text)
    if result == "float" and last and len(kept) == 1 and re.fullmatch(r"-?[\d.]+f|(?:float_of|std::bit_cast<float>)\(0x\w+\)", kept[0]) and "ctx.fpr[0]" in text[:last.start()]:
        write = re.search(r"\bctx\.fpr\[0\] = ", text)
        inside = scope_end(masked(text), write.start()) < last.start() and text[:write.start()].rstrip()[-1:] in ("{", "}", ";")  # on one of the ways only
        place = write.start() if inside else last.start()
        text = text[:place] + f"float_before(rt, {kept[0]}); " + text[place:]
    at = 0
    while write := re.compile(r"\bctx\.gpr\[2\] = ([^;]*);").search(masked(text), at):
        value, at = text[write.start(1):write.end(1)], write.end()
        clean = masked(text)
        after = _LATER.search(clean, at)
        if after is not None and after.start() > scope_end(clean, at):
            after = _LATER.search(clean, _past_else(clean, at))
        if after is None or after[1] is None or re.search(r"\(rt, ctx[,)]", value) or not _pure(value):
            continue
        given = arguments(text[after.end():closing(masked(text), after.end() - 1)])
        tail = after[1] == "tail_call"
        forms = {helper.form for (name, _), helper in file.calls.items() if name == after[1]} | ({"call"} if after[1] == "call_guest" else set())
        if len(given) < 3 - tail or not tail and forms != {"call"}:
            continue
        target = given[1 if tail else 2]
        opening = re.split(r"[;{}]", masked(text)[:after.start()])[-1]
        kept = result != "void" and after[1] != "call_guest"  # the call leaves its result in the register, where the end or a later line may take it
        used = result != "void" if tail else kept or re.search(r"=|\breturn\b|\(\s*$", opening.replace("(void)", "")) is not None
        if not used or re.fullmatch(r"0x[0-9A-Fa-f]+u?", target) or target in file.constants:
            continue
        if not tail and " ".join(target.split()) in (" ".join(value.split()), "ctx.gpr[2]"):
            place = text.index(target, after.end())
            text = text[:after.end(1)] + "__pointer" + text[after.end(1):place] + (target if "ctx" in value else value) + text[place + len(target):]
        else:
            before = f"low_word_before(rt, {value}); "
            alone = clean[:write.start()].rstrip()[-1:] in ("{", "}", ";")
            text = text[:write.start()] + ("" if alone else "{ ") + before + text[write.start():write.end()] + ("" if alone else " }") + text[write.end():]
            at = write.end() + len(before)
    return text


def _dead_results(text: str, registers: Sequence[str]) -> str:
    """The body without what it leaves in a result register that is not its own, when it does not read that itself."""
    for register in registers:
        clean = masked(text)
        if not re.search(rf"\bctx\.{register}(?! *=(?!=))", clean):
            edits = []
            for node in walk(parse(clean, 0)[0]):
                match = re.match(rf"ctx\.{register} = ", clean[node.start:node.end]) if node.kind == "plain" else None
                if match and _pure(text[node.start + match.end():node.end - 1]):
                    edits.append((node.start, node.end, "" if in_block(node) else "{}"))
            text = _apply(text, edits) if edits else text
    return text


def _registers(text: str) -> str:
    """Reads of the argument registers become argument(ctx, n), writes become statements of their own."""
    text = re.sub(r"^ *(?:auto|(?:const )?auto) ?& ?(\w+) = ctx\.gpr;\n", "", text, flags=re.MULTILINE)
    text = re.sub(r"\bctx\.gpr\[(\d+)\](?! *=(?!=))", lambda m: f"argument(ctx, {int(m[1]) - 4})" if 4 <= int(m[1]) <= 11 else "given(ctx)" if m[1] == "2" else m[0], text)
    text = re.sub(r"\bctx\.fpr\[(\d+)\](?! *=(?!=))",
                  lambda m: f"float_argument(ctx, {int(m[1]) - 12})" if 12 <= int(m[1]) <= 19 else "given_float(ctx)" if m[1] == "0" else m[0], text)
    clean = masked(text)
    root, _ = parse(clean, 0)
    edits = []
    names: Counter = Counter()
    for node in walk(root):
        match = re.match(r"ctx\.(gpr|fpr)\[(\d+)\] = ", clean[node.start:node.end]) if node.kind == "plain" else None
        if match is None:
            continue
        file, number, value = match[1], int(match[2]), text[node.start + match.end():node.end - 1]
        if re.match(r"ctx\.", value):
            raise Left("sets two registers at once")
        if file == "gpr" and number == 2:
            new = f"give(ctx, {value});"
        elif file == "fpr" and number == 0:
            new = f"give_float(ctx, {value});"
        elif file == "gpr" and 4 <= number <= 11 or file == "fpr" and 12 <= number <= 19:
            letter, index = ("a", number - 4) if file == "gpr" else ("f", number - 12)
            if re.fullmatch(r"0x[0-9A-Fa-f]+u?|\d+u?|\w+", value) or not in_block(node):
                new = f"pass_{letter}(ctx, {index}, {value});"
            else:
                names[f"{letter}{index}"] += 1
                name = f"next_{letter}{index}" + (f"_{names[f'{letter}{index}']}" if names[f"{letter}{index}"] > 1 else "")
                indent = " " * (node.start - text.rfind("\n", 0, node.start) - 1)
                new = f"const {'u32' if letter == 'a' else 'float'} {name} = {value};\n{indent}pass_{letter}(ctx, {index}, {name});"
        else:
            continue
        edits.append((node.start, node.end, new))
    return _apply(text, edits)


def _pairs(text: str, wide: bool) -> str:
    """v1: the high word of a 64-bit result, otherwise nothing anybody reads."""
    if wide:
        text = re.sub(r"give\(ctx, ([^;]*)\);\s*ctx\.gpr\[3\] = ([^;]*);", r"give_pair(ctx, \1, \2);", text)
        return re.sub(r"ctx\.gpr\[3\] = ([^;]*);\s*give\(ctx, ([^;]*)\);", r"give_pair(ctx, \2, \1);", text)
    return re.sub(r"^ *ctx\.gpr\[3\] = ([^;]*);[^\n]*\n", lambda m: "" if _pure(m[1]) and "(rt, ctx" not in m[1] else m[0], text, flags=re.MULTILINE)


def _single_declarations(text: str) -> str:
    """`const u32 a = argument(ctx, 0), b = ...;` one by one, so that each can become a parameter."""
    clean = masked(text)
    root, _ = parse(clean, 0)
    edits = []
    for node in walk(root):
        match = re.match(r"((?:const )?)(u32|s32|float|auto) (?=\w+ = )", clean[node.start:node.end]) if node.kind == "plain" else None
        if match is None or "argument(ctx" not in clean[node.start:node.end]:
            continue
        inside = text[node.start + match.end():node.end - 1]
        parts = arguments(inside)
        kind = match[2]
        if kind == "auto":
            if not all(re.fullmatch(r"\w+ = argument\(ctx, \d+\)", part) for part in parts):
                continue
            kind = "u32"
        if len(parts) == 1 and match[2] != "auto" or node.parent.kind != "block":
            continue
        indent = " " * (node.start - text.rfind("\n", 0, node.start) - 1)
        edits.append((node.start, node.end, f"\n{indent}".join(f"{match[1]}{kind} {part};" for part in parts)))
    return _apply(text, edits)


@dataclass(frozen=True)
class File:
    text: str
    clean: str
    names: Mapping[str, str]  # helper of the file -> its name in the vocabulary
    constants: Mapping[str, tuple[str, str]]  # name -> type, value
    macros: frozenset[str]  # load8, store8... of the runtime named rt
    calls: Mapping[tuple[str, int], CallHelper]  # (name, lists of arguments it takes)
    values: Mapping[str, tuple[list[str], str]]  # helper that is one expression -> parameters, expression
    bodies: Mapping[str, "Body"]  # helper that can be written out
    helpers: Mapping[str, list[tuple[re.Match, str]]]  # the others, with their definitions
    pieces: Mapping[str, tuple[int, str]]  # struct, enumeration or table -> place, text
    table: Table
    vocabulary: frozenset[str]
    extras: dict  # name -> Extra or the reason it stays, as they are asked for


@dataclass(frozen=True)
class Body:
    parameters: list[tuple[str, str]]  # after the context
    defaults: list[str | None]
    own: str  # the parameters as they are written, ", u32 setter, bool twice = false"
    text: str

    def given(self, name: str, written: str) -> list[str]:
        given = arguments(written)
        given += [value for value in self.defaults[len(given):] if value is not None]
        if len(given) != len(self.parameters):
            raise Left(f"{name} has arguments by default")
        return given


@dataclass(frozen=True)
class Extra:
    """Something of the old file that a function goes on using: a helper, a structure, a table."""
    at: int
    text: str
    needs: frozenset[str]
    pages: frozenset[str] = frozenset()
    game: bool = False  # takes the game now, not the runtime and the context
    gives: str = ""  # the kind of result it returns and leaves in the register
    leaves: frozenset[str] = frozenset()  # the argument registers it changes
    reads: tuple[str, ...] = ()  # the arguments of its caller that it reads: they are its first parameters now


_PIECE = re.compile(r"^(?:(?P<type>(?:struct|class|enum(?: class)?) (?P<a>\w+)[^;{(]*\{)|(?:static |inline )*(?:constexpr|const) [\w:<>, ]+? (?P<b>\w+)(?:\[\w*\])* ?(?:= ?)?\{)", re.MULTILINE)


def pieces_of(text: str, clean: str) -> dict[str, tuple[int, str]]:
    found = {}
    for match in _PIECE.finditer(clean):
        end = clean.index(";", closing(clean, match.end() - 1)) + 1
        found[match["a"] or match["b"]] = (match.start(), text[match.start():end])
    return found


def known_ones(found: Mapping[str, list[tuple[re.Match, str]]], known: Mapping[str, str]) -> tuple[dict[str, str], dict[tuple[str, int], CallHelper]]:
    """The helpers that are one of the vocabulary, and the ones that only call."""
    names: dict[str, str] = {}
    calls: dict[tuple[str, int], CallHelper] = {}
    for _ in range(3):  # a helper may use one that is defined with it
        for name, all_ in found.items():
            kinds = {known.get(meaning(match, body)) for match, body in all_}
            if len(kinds) == 1 and None not in kinds:
                names[name] = kinds.pop()
                continue
            for match, body in all_:
                lists = len(parameters_of(match["parameters"])) - 3
                helper = call_helper(match, body, calls)
                if helper is not None:
                    calls[name, lists] = helper
                elif (name, lists) in calls:
                    del calls[name, lists]
    return names, calls


def named_apart(text: str, known: Mapping[str, str], vocabulary: frozenset[str]) -> tuple:
    """The file with other names for its helpers that are called as one of the vocabulary and are something else."""
    while True:
        found = definitions(masked(text))
        names, calls = known_ones(found, known)
        called = {name for name, _ in calls}
        other = [name for name in found if name in vocabulary and name not in names and name not in called]
        if not other:
            return text, names, calls, found
        for name in other:
            text = re.sub(rf"(?<![\w.:]){name}(?=\()|(?<=\bauto ){name}(?= = \[)", f"own_{name}", text)


def read_file(text: str, known: Mapping[str, str], table: Table, vocabulary: frozenset[str]) -> File:
    text, names, calls, found = named_apart(text, known, vocabulary)
    clean = masked(text)
    values: dict[str, tuple[list[str], str]] = {}
    bodies = {}
    helpers = {}
    called = {name for name, _ in calls}
    for name, all_ in found.items():
        if name in names or name in called and all((name, len(parameters_of(m["parameters"])) - 3) in calls for m, _ in all_):
            continue
        if name not in called:
            helpers[name] = all_
        match, body = all_[0]
        raw = [re.sub(r"\s+", " ", one) for one in arguments(plain_types(match["parameters"]))]
        parameters = parameters_of(plain_types(match["parameters"]))
        one = re.fullmatch(r"\{\s*return ([^;{][^;]*);\s*\}", body)
        value = text[match.end() - 1 + one.start(1):match.end() - 1 + one.end(1)] if one else ""
        if len(all_) > 1:
            continue
        if one and "AllegrexContext" not in match["parameters"] and all(n for _, n in parameters):
            values[name] = ([n for _, n in parameters], plain_types(value) if plain_types(match["type"]) != "u8" else f"static_cast<u8>({plain_types(value)})")
        elif plain_types(match["type"]) == "void" and [k for k, _ in parameters[:2]] == ["Runtime &", "AllegrexContext &"] \
                and parameters[0][1] in ("", "rt") and parameters[1][1] == "ctx":
            start = match.end() - 1
            defaults = [one.split(" = ", 1)[1] if " = " in one else None for one in raw[2:]]
            bodies[name] = Body(parameters[2:], defaults, "".join(f", {one}" for one in raw[2:]), text[start:start + len(body)])
    constants = {m[2]: (plain_types(m[1]), m[3]) for m in
                 re.finditer(r"^(?:static |inline )*constexpr ((?:std::)?(?:u?int32_t|float)|u32|s32) (\w+) = ([^;{]*);", clean, re.MULTILINE)}
    macros = frozenset(re.findall(r"^#define ((?:load|store)(?:8|16|32))\([^)]*\) rt\.memory\(\)\.\1\(", clean, re.MULTILINE))
    return File(text, clean, names, constants, macros, calls, values, bodies, helpers, pieces_of(text, clean), table, vocabulary, {})


def substituted(shared: str, parameters: Sequence[tuple[str, str]], given: Sequence[str]) -> tuple[str, str]:
    """(declarations, body) of a helper with what it is given in the place of its parameters."""
    first = ""
    for (kind, name), value in zip(parameters, given, strict=True):
        if not name:
            continue
        simple = re.fullmatch(r"-?(?:0x[0-9A-Fa-f]+|\d+)u?|-?\d+\.\d*f?|true|false|[\w:]+", value)
        inside = re.fullmatch(r"[a-z]\w*", value) and value not in ("true", "false") and re.search(rf"\b(?:u8|u16|u32|s32|float|bool|auto|GuestFrame) [&]?{value}\b", shared)
        if re.search(rf"\b{name}\b", value) and value != name:
            shared = re.sub(rf"(?<![\w.]){name}\b", f"{name}_given", shared)
            name = f"{name}_given"
        if simple and not inside and not re.search(rf"(?<![\w.]){name} (?:[-+*/|&^]|<<|>>)?= |[+-]{{2}}{name}\b|\b{name}[+-]{{2}}", shared):
            shared = re.sub(rf"(?<![\w.]){name}\b", value, shared)
        else:
            first += f"\n    {kind} {name} = {value};"
    return first, shared


def written_out(body: str, file: File) -> str:
    """A body with the helpers that stand for statements of it written out."""
    for _ in range(4):
        clean = masked(body)
        whole = re.fullmatch(r"\{\s*(\w+)\(rt, ctx((?:, [^;]*)?)\);\s*\}", clean)
        if whole and whole[1] in file.bodies:
            parameters, shared = file.bodies[whole[1]].parameters, file.bodies[whole[1]].text
            given = file.bodies[whole[1]].given(whole[1], body[whole.start(2) + 2:whole.end(2)])
            if shared.count("\n") > _INLINE_LINES:
                raise Left("a long body that functions share")
            first, shared = substituted(shared, parameters, given)
            body = "{" + first + shared[1:]
            continue
        edits = []
        for node in walk(parse(clean, 0)[0]):
            match = re.fullmatch(r"(\w+)\(rt, ctx((?:, .*)?)\);", clean[node.start:node.end], re.DOTALL) if node.kind == "plain" else None
            if match is None or match[1] not in file.bodies:
                continue
            parameters, shared = file.bodies[match[1]].parameters, file.bodies[match[1]].text
            if re.search(r"\breturn\b", masked(shared)) or shared.count("\n") > _INLINE_LINES:
                continue
            given = file.bodies[match[1]].given(match[1], body[node.start + match.start(2) + 2:node.start + match.end(2)])
            first, shared = substituted(shared, parameters, given)
            inside = first + shared[1:-1].rstrip()
            indent = " " * (node.start - body.rfind("\n", 0, node.start) - 1)
            single = len(parse(masked("{" + inside + "}"), 0)[0].children) == 1
            edits.append((node.start, node.end, inside.strip() if single else "{" + inside.replace("\n", "\n" + indent) + f"\n{indent}}}"))
        if not edits:
            return body
        body = _apply(body, edits)
    return body


def values_written_out(text: str, file: File) -> str:
    """The helpers that are one expression, as that expression."""
    at = 0
    while file.values:
        match = re.compile(r"(?<![\w.:])(" + "|".join(file.values) + r")\(").search(masked(text), at)
        if match is None:
            return text
        end = closing(masked(text), match.end() - 1)
        parameters, value = file.values[match[1]]
        given = arguments(text[match.end():end])
        if len(given) != len(parameters) or any(len(re.findall(rf"\b{name}\b", value)) > 1 and not re.fullmatch(r"[\w:]+", one) for name, one in zip(parameters, given, strict=True)):
            at = match.end()
            continue
        spots = {name: one if re.fullmatch(r"[\w:]+|\w+\([^()]*\)", one) else f"({one})" for name, one in zip(parameters, given, strict=True)}
        value = re.sub(r"(?<![\w.])(" + "|".join(parameters or ["-"]) + r")\b", lambda m, spots=spots: spots[m[1]], value)
        value = value if re.fullmatch(r"[\w:<>]+\(.*\)", value) and closing(value, value.index("(")) == len(value) - 1 else f"({value})"
        text = text[:match.start()] + value + text[end + 1:]
        at = match.start()
    return text


def on_lines(text: str) -> str:
    """A body that was written on one line, with a line for each statement."""
    if text.startswith("{\n"):
        return text
    clean = masked(text)
    parts = [text[node.start:node.end] for node in parse(clean, 0)[0].children] if "//" not in text.split("\n")[0] else [text[1:-1].strip()]
    return "{\n    " + "\n    ".join(parts) + "\n}"


def with_constants(text: str, file: File) -> str:
    """The constants of the file: the address in a call, a constant of the body elsewhere."""
    for _ in range(3):  # one may be made of others
        text = re.sub(r"(\((?:rt, )?ctx, )(k\w+)(?=[,)])", lambda m: m[1] + file.constants[m[2]][1] if m[2] in file.constants and re.fullmatch(r"0x[0-9A-Fa-f]{8}u?", file.constants[m[2]][1]) else m[0], text)
        used = [name for name in dict.fromkeys(re.findall(r"(?<![\w.:])k[A-Z]\w*", masked(text))) if name in file.constants and not re.search(rf"\bconst(?:expr)? [^;]*\b{name}(?:\[\w*\])? ?[={{]", text)]
        if not used:
            break
        text = "{" + "".join(f"\n    constexpr {file.constants[name][0]} {name} = {plain_types(file.constants[name][1])};" for name in used) + text[1:]
    return text


def _saved_registers(text: str) -> str:
    """The registers a function saves (s0 to s7, fp, f20 on) are variables of its own; what puts them back at the end goes."""
    text = re.sub(r"^ *(?:const )?Saved\w*(?:<[^;]*>)? \w+\s*[({](?:rt, )?ctx\b[^;]*;[ \t]*(?://[^\n]*)?\n", "", text, flags=re.MULTILINE)
    text = re.sub(r"(?<=[{;]) *(?:const )?Saved\w*(?:<[^;]*>)? \w+\s*[({](?:rt, )?ctx\b[^;]*;", "", text)
    for kept in re.finditer(r"\b(?:const )?(?:u32|float) (\w+) = (ctx\.(?:gpr\[(?:1[6-9]|2[0-3]|30)\]|fpr\[(?:2\d|3[01])\]));", text):
        if len(re.findall(rf"\b{kept[1]}\b", text)) == 2 and f"{kept[2]} = {kept[1]};" in text:
            text = text.replace(kept[0], ";").replace(f"{kept[2]} = {kept[1]};", ";")
    if "callees of the original see this function's saved registers" in text:
        raise Left("sets saved registers for a callee")  # most bodies that set them only copy the original
    names = {}
    for register in dict.fromkeys(re.findall(r"ctx\.(gpr\[(?:1[6-9]|2[0-3]|30)\]|fpr\[(?:2\d|3[01])\])", text)):
        file, number = register[0], int(register[4:-1])
        name = f"kept_{'fp' if number == 30 else f's{number - 16}'}" if file == "g" else f"kept_f{number}"
        name = name if not re.search(rf"\b{name}\b", text) else f"{name}_reg"
        names[register] = (name, "u32" if file == "g" else "float")
        text = text.replace(f"ctx.{register}", name)
    return "{" + "".join(f"\n    {kind} {name} = 0{'u' if kind == 'u32' else '.0f'};" for name, kind in names.values()) + text[1:] if names else text


_KNOWN_WORDS = set("""if else for while do switch case default return break continue const constexpr static auto bool float double int unsigned char true false void
    u8 u16 u32 u64 s8 s16 s32 s64 std rt ctx static_cast bit_cast guest gt sizeof nullptr struct frame Runtime AllegrexContext GuestFrame GuestResult array span size_t pair
    nearest_word truncated_word ceiling_word floor_word low_word_before high_word_before float_before call_whole call_pointer_whole call_virtual_whole quiet_call_whole quiet_call_pointer_whole
    hot vfpu min max swap sqrt sqrtf fabs abs isnan isinf clamp floor ceil bit_cast numeric_limits infinity quiet_NaN countl_zero popcount byteswap initializer_list __builtin_bswap16 __builtin_bswap32 call_full quiet_call_full quiet_call_wide quiet_call_pointer
    call call_float call_full call_wide call_pointer call_virtual tail_call quiet_call quiet_call_float argument float_argument give give_float give_pair given given_high
    given_float pass_a pass_f kept kept_float""".split())


def _strangers(text: str, vocabulary: frozenset[str]) -> set[str]:
    """The names of the body that the new file would not have by itself."""
    clean = re.sub(r"\bstd::(?=(?:initializer_list|array|span|size_t)\b)", "", masked(text))
    clean = re.sub(r"(?<=[.])\w+|(?<=::)\w+|\bguest::\w+|\bstd::\w+|\b0x\w+|\b\d[\w.]*", " ", clean)
    own = set(re.findall(r"\b(?:u8|u16|u32|u64|s8|s16|s32|s64|float|double|bool|auto|int|unsigned|char|size_t|array<[^;()]*>|initializer_list<\w+>|[A-Z]\w*(?:<[^;()]*>)?) ?[&*]{0,2} ?(\w+)(?=\s*(?:[=;,)({\[:]|$))", clean))
    own |= {name for line in re.findall(r"\b(?:u8|u16|u32|u64|s8|s16|s32|s64|float|bool|auto) (\w+(?: = [^;]*|\[[^;]*)?, [^;]*);", clean) for name in re.findall(r"(?:^|, )(\w+)(?= =|[,\[]|$)", line)}
    own |= {name for line in re.findall(r"\bauto &?\[([^\]]*)\]", clean) for name in re.findall(r"\w+", line)}
    return {name for name in re.findall(r"[A-Za-z_]\w*", clean) if name not in own and name not in _KNOWN_WORDS and name not in vocabulary}


@functools.lru_cache(maxsize=2)
def _vector_names(text: str) -> tuple[list[str], list[str]]:
    """The other names a file has for gt::vfpu, and the names it takes out of it."""
    outside = "\n".join(line for line in text.splitlines() if line.startswith(("namespace", "using")))
    return re.findall(r"^namespace (\w+) = (?:gt::)?vfpu;", outside, re.MULTILINE), re.findall(r"^using (?:gt::)?vfpu::(\w+);", outside, re.MULTILINE)


def _plain_returns(text: str) -> str:
    """`return call(..);` of a function that returns nothing: the statement and the return."""
    clean = masked(text)
    edits = []
    for node in walk(parse(clean, 0)[0]):
        if node.kind == "return" and (match := re.match(r"return\s+(void\()?", clean[node.start:node.end])):
            start = node.start + match.end()
            end = closing(clean, start - 1) if match[1] else node.end - 1
            edits.append((node.start, node.end, f"{{ {text[start:end]}; return; }}"))
    return _apply(text, edits) if edits else text


def to_vocabulary(body: str, file: File, result: str, own: Iterable[str] = (), gives: str | None = None) -> tuple[str, frozenset[str]]:
    """(the body, the names of the old file it goes on using). `result`: what the function returns, as in the table. `own`: its parameters.
    `gives`: the type a helper returns, None for a function."""
    text = with_constants(written_out(_plain_returns(body) if gives in (None, "void") else body, file), file)
    aliases, names = _vector_names(file.text)
    for alias in {*aliases, *re.findall(r"\bnamespace (\w+) = (?:gt::)?vfpu;", text)}:
        text = re.sub(rf"(?<![\w:]){alias}::", "vfpu::", re.sub(rf"[ \t]*\bnamespace {alias} = (?:gt::)?vfpu;[^\n]*\n?", "", text))
    for name in {*names, *re.findall(r"\busing (?:gt::)?vfpu::(\w+);", text)}:
        text = re.sub(rf"(?<![\w:.]){name}\b", f"vfpu::{name}", text)
    text = text.replace("gt::vfpu::", "vfpu::")
    text = re.sub(r"\busing vfpu::\w+;", "", text)
    text = re.sub(r"\bgame\b(?! *::)", "game_object", text)
    for name in ("argument", "pair", "given", "give"):
        if re.search(rf"\b(?:u8|u16|u32|s32|float|auto) (?:[^;(]*, )?{name}\b(?!\()", masked(text)):
            text = re.sub(rf"(?<![\w.]){name}\b" + ("" if re.search(rf"\bauto {name} = \[", text) else r"(?!\()"),
                          next(n for n in (f"{name}_value", *(f"{name}_value_{count}" for count in range(2, 99))) if not re.search(rf"\b{n}\b", text)), text)
    text = re.sub(r"ctx\.gpr\[2\] = (\w+)\.v0;\s*ctx\.gpr\[3\] = \1\.v1;\s*(?:ctx\.gpr\[5\] = \1\.a1;\s*)?ctx\.fpr\[0\] = \1\.f0;", r"take(ctx, \1);", text)
    for name in file.macros:
        text = re.sub(rf"(?<![\w.]){name}\(", f"rt.memory().{name}(", text)
    text = on_lines(text)
    text = with_constants(_memory(values_written_out(plain_types(text), file)), file)
    text = re.sub(r"static_cast<s8>\(u8_at\(rt, ([^()]*)\)\)", r"s8_at(rt, \1)", text)
    text = re.sub(r"static_cast<s16>\(u16_at\(rt, ([^()]*)\)\)", r"s16_at(rt, \1)", text)
    text = re.sub(r"static_cast<s32>\((s8|s16)_at\(rt, ([^()]*)\)\)", r"\1_at(rt, \2)", text)
    for name in sorted(set(re.findall(r"(?<![\w.:])(\w+)\(", masked(text)))):
        if name in file.names:
            text = re.sub(rf"(?<![\w.:]){name}\(", f"{file.names[name]}(", text)
    text = re.sub(r"(?<![\w:])(kGuState|kGuFlags|kGuListPointer|kGuCommandBlock|kGuBlock2|psp_mul)\b", lambda m: m[0] if m[0] in file.constants or m[0] in file.helpers else f"hot::{m[0]}", text)
    text = _taken(text, result, file)
    text = re.sub(r"(?<![\w.])G\[", "ctx.gpr[", text)
    text = re.sub(r"\bctx\.set_fpr_bits\((\d+)u?, ([^;]*)\);", r"ctx.fpr[\1] = float_of(\2);", text)
    text = re.sub(r"\bctx\.fpu_float_to_word_ct<(\d)u?>\(", lambda m: ("nearest_word", "truncated_word", "ceiling_word", "floor_word")[int(m[1])] + "(", text)
    text = re.sub(r"\bctx\.fpu_float_to_word\(([^;(),]*(?:\([^;()]*\)[^;(),]*)*), (\d)u?\)", lambda m: ("nearest_word", "truncated_word", "ceiling_word", "floor_word")[int(m[2])] + f"({m[1]})", text)
    text = _simple_assignments(re.sub(r"(ctx\.[gf]pr\[\d+)u\]", r"\1]", text))
    text = _places(_low_words_before(_saved_registers(text), result, file), result)
    if gives is None:
        text = _dead_results(text, [r"gpr\[2\]"] * (result in ("float", "void")) + [r"fpr\[0\]"] * (result != "float"))
    text = _registers(text)
    text = _pairs(text, result == "pair")
    text = _results_of_calls(text, file, gives == "GuestResult")
    text = _single_declarations(text)
    needs = _strangers(text, file.vocabulary).difference(own)
    for name in sorted(needs):
        if name not in file.helpers and name not in file.pieces:
            raise Left(f"uses {name}")
    return text, frozenset(needs)


def _taken(text: str, result: str, file: File) -> str:
    """`take(ctx, both)`: all the registers of a result, of which the function returns one."""
    clean = re.sub(r"(?<![\w.])G\[", "ctx.gpr[", masked(text))
    low, high, real = (re.search(rf"\bctx\.{register}(?! *=(?!=))", clean) or result in own
                       for register, own in ((r"gpr\[2u?\]", ("u32", "pair")), (r"gpr\[3u?\]", ("pair",)), (r"fpr\[0u?\]", ("float",))))
    gives = (r"give_pair(ctx, \1.v0, \1.v1);" if high else r"give(ctx, \1.v0);" if low else "") + (r" give_float(ctx, \1.f0);" if real else "")
    text = re.sub(r"\btake\(ctx, (\w+)\);", gives.strip() or ";", text)
    while match := re.search(r"\btake\(ctx, (\w+)\((?=rt, ctx, )", masked(text)):
        end = closing(masked(text), match.end() - 1)
        if match[1] != "call_guest" and not any(name == match[1] for name, _ in file.calls) or not re.match(r"\)\s*;", text[end + 1:]):
            raise Left(f"takes the result of {match[1]}")
        text = text[:match.start()] + "call_full_kept(" + text[match.end():end + 1] + text[end + 2:]
    return re.sub(r"(?m)^ *;\n", "", text)


class Helper(Function):
    """A helper of the old file that takes the context: the same calls, returns of its own, no parameters in registers. One that
    returns nothing returns what it leaves in the result register when there is one on every path (`result`)."""
    returns_nothing = False

    def __init__(self, name: str, body: str, table: Table, gives: Mapping[str, str], result: str = "void"):
        nothing = Signature(0, result, 8, 8, 8, 8, "-", False)
        super().__init__(0, "", body, dataclasses.replace(table, signatures=ChainMap({0: nothing}, table.signatures)), set(), gives)
        self.name = name

    def _own_registers(self) -> dict[str, int]:
        return {kind: 1 + max((int(m) for m in re.findall(rf"(?<!\w){reader}\(ctx, (\d+)u?\)", self.text)), default=-1)
                for kind, reader in (("a", "argument"), ("f", "float_argument"))}

    def parameters(self) -> None:
        super().parameters()
        readers = [f"argument(ctx, {n})" for n in range(8)] + [f"float_argument(ctx, {n})" for n in range(8)]
        self.reads = tuple(reader for reader, (_, taken) in zip(readers, self.takes, strict=True) if taken)
        self.takes = [(kind, taken) for kind, taken in self.takes if taken]


def extra(name: str, file: File) -> Extra:
    """What a function needs of the old file, in the new vocabulary."""
    if name not in file.extras:
        file.extras[name] = "uses itself"
        try:
            file.extras[name] = _extra(name, file)
        except Left as reason:
            file.extras[name] = str(reason)
    if isinstance(file.extras[name], str):
        raise Left(f"uses {name}, which {file.extras[name]}")
    return file.extras[name]


def _extra(name: str, file: File) -> Extra:
    if name in file.pieces:
        at, text = file.pieces[name]
        text = plain_types(text)
        if "AllegrexContext" in text or "Runtime" in text:
            raise Left("holds the context")
        fields = set(re.findall(r"\b(\w+)(?=\s*(?:;|=|\{|,|\}))", masked(text)))
        needs = {one for one in _strangers(text, file.vocabulary) if one != name and (one in file.pieces or one in file.constants or one in file.helpers)} - (fields - set(file.pieces) - set(file.constants))
        constants = sorted(needs & set(file.constants))
        text = "".join(f"constexpr {file.constants[one][0]} {one} = {plain_types(file.constants[one][1])};\n" for one in constants) + text
        return Extra(at, text, frozenset(needs - set(constants)))
    text, needs, pages, game, gives, reads, leaves = "", set(), set(), False, "", (), set()
    for match, masked_body in file.helpers[name]:
        kind = plain_types(match["type"])
        reference = " &" if "&" in file.clean[match.end("type"):match.start("name")] else ""
        raw = [re.sub(r"\s+", " ", one) for one in arguments(plain_types(match["parameters"]))]
        body = file.text[match.end() - 1:match.end() - 1 + len(masked_body)]
        if re.search(r"^template[^\n]*\n?$", file.clean[file.clean.rfind("\n", 0, max(match.start() - 1, 0)) + 1:match.start()]):
            raise Left("is a template")
        context = any("AllegrexContext" in one for one in raw)
        if context and raw[:2] != ["Runtime &rt", "AllegrexContext &ctx"]:
            raise Left("takes the context in another way")
        own = raw[2:] if context else raw
        names = {one.split(" = ")[0].split()[-1].lstrip("&*") for one in own}
        body, more = to_vocabulary(body, file, "void" if kind == "void" else "u32", names, kind)
        if len(file.helpers[name]) > 1 and len({tuple(k for k, _ in parameters_of(plain_types(m["parameters"]))) for m, _ in file.helpers[name]}) < len(file.helpers[name]):
            raise Left("is defined twice")
        needs |= {one for one in more | _strangers("; ".join([*(kind_ for kind_, _ in parameters_of(", ".join(own))), kind]), file.vocabulary) if one not in names}
        if context:
            game = True
            known = {one: extra(one, file).gives for one in more if one in file.helpers and one != name}
            changed = {one: extra(one, file).leaves for one in known}
            leaves |= left_changed(body, changed)
            body = with_reads(body, {one: extra(one, file).reads for one in known})
            ways = ("u32", "float", "void") if kind == "void" and len(file.helpers[name]) == 1 else ("void",)
            if kind == "u32" and len(file.helpers[name]) == 1 and _returns_what_it_gives(body):
                gives = "Word"
            for result in ways:
                try:
                    helper = Helper(name, body, file.table, known, result)
                    helper.leaves = changed
                    converted = helper.converted_body()
                    break
                except Left:
                    if result == "void":
                        raise
            if result != "void":
                kind, gives = result, KINDS[result]
            body = converted
            pages |= helper.pages - {"0000"}
            own = [re.sub(r"\bGuestFrame\b", "Frame", one) for one in own]
            first = "Game &game" if re.search(r"\bgame\b", body) else "Game &"
            if helper.reads and len(file.helpers[name]) > 1:
                raise Left("reads the arguments of its caller")
            if helper.reads and re.search(rf"(?<![\w.]){name}\(game\b", body):
                raise Left("calls itself with what it leaves in the registers")
            reads = helper.reads
            own = [first, *(f"{k} {n}" for k, n in helper.takes), *own]
        text += ("\n" if text else "") + f"{kind}{reference} {name}({', '.join(own)}) {body}\n"
    needs.discard(name)
    for one in sorted(needs):
        if one not in file.helpers and one not in file.pieces:
            raise Left(f"uses {one}")
        extra(one, file)
    return Extra(file.helpers[name][0][0].start(), text, frozenset(needs), frozenset(pages), game, gives, frozenset(leaves), reads)


def left_changed(body: str, helpers: Mapping[str, frozenset[str]]) -> set[str]:
    """The argument registers that a body with the context changes: those it passes something in."""
    clean = masked(body)
    changed = {f"{one[1]}{one[2]}" for one in re.finditer(r"\bpass_([af])\(ctx, (\d+)", clean)}
    for match in _ANY_CALL.finditer(clean):
        if match[1] in helpers:
            changed |= helpers[match[1]]
        elif match[1] in _CALLS:
            parts = [part for part in arguments(body[match.end():closing(clean, match.end(1))]) if part.startswith("{")]
            for letter, part in zip("af", parts, strict=False):
                changed |= {f"{letter}{n}" for n in range(len(arguments(part[1:-1])))}
    return changed


def _returns_what_it_gives(body: str) -> bool:
    """Whether a helper that returns a word leaves that same word in the register."""
    clean = masked(body)
    for match in re.finditer(r"\breturn ([^;]*);", clean):
        value = body[match.start(1):match.end(1)]
        call = re.match(r"(?:call|call_pointer|call_virtual)\(", value)
        if not (value == "given(ctx)" or call and closing(clean[match.start(1):match.end(1)], call.end() - 1) == len(value) - 1 or body[:match.start()].rstrip().endswith(f"give(ctx, {value});")):
            return False
    return "return" in clean


def with_reads(text: str, reads: Mapping[str, tuple[str, ...]]) -> str:
    """The calls of helpers that read the registers of their caller, with those as arguments."""
    for name, wanted in reads.items():
        if wanted:
            text = re.sub(rf"(?<![\w.]){name}\(rt, ctx\b", f"{name}(rt, ctx, {', '.join(wanted)}", text)
    return text


def all_extras(needs: Iterable[str], file: File) -> dict[str, Extra]:
    found: dict[str, Extra] = {}
    waiting = list(needs)
    while waiting:
        name = waiting.pop()
        if name not in found:
            found[name] = extra(name, file)
            waiting += found[name].needs
    return found


def with_game(text: str, extras: Mapping[str, Extra]) -> str:
    names = "|".join(name for name, one in extras.items() if one.game)
    return re.sub(rf"(?<![\w.])({names})\(game\.rt, game\.ctx\b", r"\1(game", text) if names else text


def _results_of_calls(text: str, file: File, whole: bool = False) -> str:
    """Every call helper is `call`, `call_float` or `call_full` afterwards, and one that keeps nothing in the registers a `quiet_` one."""
    if re.search(r"\bGuestResult \w+ = \[", text):
        raise Left("has a lambda that gives a whole result")
    helpers = {**file.calls, **{("call_guest", lists): CallHelper("GuestResult" if lists == 2 else "u32", False, False) for lists in range(3)},
               **{("call_guest_kept", lists): CallHelper("GuestResult", True, False) for lists in range(3)}}
    names = "|".join(sorted({name for name, _ in helpers}, key=len, reverse=True))
    text = text.replace("call_full_kept(", "call_guest_kept(").replace("hot::call_indirect(", "call_indirect(")
    helpers |= {("call_indirect", lists): CallHelper("GuestResult" if lists == 2 else "u32", True, False, "call_pointer") for lists in range(3) if ("call_indirect", lists) not in helpers}
    helpers |= {("call_full", lists): CallHelper("GuestResult", True, True) for lists in range(3) if ("call_full", lists) not in helpers}
    helpers |= {(f"{name}__pointer", lists): dataclasses.replace(helper, form="call_pointer") for (name, lists), helper in helpers.items() if helper.form == "call"}
    names = "|".join(f"{name}__pointer" for name in sorted({name.removesuffix("__pointer") for name, _ in helpers}, key=len, reverse=True)) + f"|{names}|call_indirect|call_full"
    for name in re.findall(r"\bGuestResult (\w+)(?: = \{\}|\{\})?;", text):  # one that several calls set
        members = {m[1] for m in re.finditer(rf"\b{name}\.(\w+)", text)}
        if len(members) == 1 and members <= {"v0", "f0"}:
            member = members.pop()
            text = re.sub(rf"\bGuestResult {name}(?: = \{{\}}|\{{\}})?;", f"{'u32' if member == 'v0' else 'float'} {name} = {'0u' if member == 'v0' else '0.0f'};", text)
            text = re.sub(rf"\b{name}\.{member}\b", name, text)
            at = 0
            while found := re.compile(rf"\b{name} = (?:{names})\(").search(masked(text), at):
                at = closing(masked(text), found.end() - 1) + 1
                text = text[:at] + f".{member}" + text[at:]
    at = 0
    while True:
        match = re.compile(rf"(?<![\w.:])({names})\((?=rt, ctx, )").search(masked(text), at)
        if match is None:
            return text
        end = closing(masked(text), match.end() - 1) + 1
        lists = len(arguments(text[match.end():end - 1])) - 3
        options = [helpers[match[1], n] for n in range(lists, 4) if (match[1], n) in helpers]  # the rest have a default
        if not options:
            raise Left(f"uses {match[1]}")
        helper = options[0]
        member = re.match(r"\s*\.(v0|v1|f0|a1)\b", text[end:])
        gives, quiet = helper.gives, "" if helper.keeps else "quiet_"
        if member or re.search(r"\bGuestResult \w+ =\s*$", text[:match.start()]):
            gives = "GuestResult"
        before = re.search(r"const (?:GuestResult|auto) (\w+) =\s*$", text[:match.start()]) if gives == "GuestResult" and not member else None
        if before:
            stop = scope_end(masked(text), end)
            uses = {m[1] or "" for m in re.finditer(rf"\b{before[1]}\b(?:\.(\w+))?", masked(text[end:stop]))}
            if uses not in ({"v0"}, {"f0"}) and (helper.form != "call" or _target(arguments(text[match.end():end - 1])[2], file.table) not in file.table.signatures):
                name = f"{quiet if helper.form != 'call_virtual' else ''}{helper.form}_whole("
                start = f"{text[:before.start()]}const GuestResult {before[1]} = {name}"
                text, at = start + text[match.end():], len(start)
                continue
            if helper.form == "call" and uses != {"v0"} and uses != {"f0"}:
                start = text[:before.start()] + f"const GuestResult {before[1]} = {quiet}call_full("
                text, at = start + text[match.end():], len(start)
                continue
            if uses not in ({"v0"}, {"f0"}):
                raise Left("keeps a whole result of a call through a pointer")
            one = uses.pop()
            start = text[:before.start()] + f"const {'u32' if one == 'v0' else 'float'} {before[1]} = "
            rest = text[match.start():end] + f".{one}" + re.sub(rf"\b{before[1]}\.{one}\b", before[1], text[end:stop]) + text[stop:]
            text, at = start + rest, len(start)
            continue
        into = re.search(r"\b(\w+)(?: =)?\s*$", text[:match.start()]) if gives == "GuestResult" and not member else None
        if into and (whole if into[1] == "return" else re.search(rf"\bGuestResult {into[1]}\b", text)):
            name = f"{quiet if helper.form != 'call_virtual' else ''}{helper.form}_whole("
            text = text[:match.start()] + name + text[match.end():]
            at = match.start() + len(name)
            continue
        if gives == "GuestResult" and member:
            if member[1] in ("v1", "a1"):
                raise Left(f"takes only {member[1]} of a result")
            gives = "u32" if member[1] == "v0" else "float"
            text = text[:end] + text[end + member.end():]
        if helper.form == "call":
            name = quiet + ("call_float" if gives == "float" else "call")
        elif helper.form == "call_pointer":
            name = quiet + helper.form
        else:
            name = helper.form
        if gives == "float" and helper.form != "call":
            text = text[:end] + ".f0" + text[end:]
        text = text[:match.start()] + name + "(" + text[match.end():]
        at = match.start() + len(name) + 1


# ---- Files

_REGISTRATION = re.compile(r"^[ \t]*[A-Z][A-Z0-9_]*\(0x([0-9A-F]{8})u?, (?:[\w:]+::)?func_\1(?:, (?:(?:gt::)?ReturnKind::)?\w+)?\);?[^\n]*(?:\n|\Z)", re.MULTILINE)


@dataclass
class Local:
    """The functions of an old file that go on sharing something: a new file of their own."""
    parts: dict[str, tuple[int, str]]  # helper, structure or table -> place, text
    functions: list[Converted]
    pages: set[str]

    def add(self, functions: Iterable[Converted], extras: Mapping[str, Extra], helper: tuple[str, int, str] | None = None) -> None:
        self.parts |= {name: (one.at, with_game(one.text, extras)) for name, one in extras.items()}
        self.pages |= {page for one in extras.values() for page in one.pages}
        if helper:
            self.parts[helper[0]] = (helper[1], with_game(helper[2], extras))
        for one in functions:
            self.functions.append(dataclasses.replace(one, text=with_game(one.text, extras)))
            self.pages |= one.pages


def _unwrapped(name: str, own: str, file: File) -> tuple[str, str]:
    """The helper that a helper of one statement calls, and the arguments of that call."""
    while name in file.bodies:
        body = file.bodies[name]
        if not re.fullmatch(r"\{\s*\w+\(rt, ctx(?:, [^;]*)?\);\s*\}", masked(body.text)):
            break
        try:
            first, inner = substituted(body.text, body.parameters, body.given(name, own[2:]))
        except Left:
            break
        whole = re.fullmatch(r"\{\s*(\w+)\(rt, ctx((?:, [^;]*)?)\);\s*\}", masked(inner))
        if first or whole[1] not in file.bodies:
            break
        name, own = whole[1], inner[whole.start(2):whole.end(2)]
    return name, own


def families(file: File, local: Local, ready: Mapping[int, tuple[int, int]], only: set[int] | None) -> dict[int, str]:
    """The helpers with a long body that are all there is of several functions registered here."""
    users: dict[str, dict[int, str]] = {}
    comments = {}
    left = {}
    for match in _HEAD.finditer(file.clean):
        address, body = int(match[1], 16), file.clean[match.end() - 1:closing(file.clean, match.end() - 1) + 1]
        whole = re.fullmatch(r"\{\s*(\w+)\(rt, ctx((?:, [^;]*)?)\);\s*\}", body)
        name, own = _unwrapped(whole[1], file.text[match.end() - 1 + whole.start(2):match.end() - 1 + whole.end(2)], file) if whole else ("", "")
        if name in file.bodies and file.bodies[name].text.count("\n") > _INLINE_LINES and address in ready and (only is None or address in only):
            users.setdefault(name, {})[address] = own
            comments[address] = comment_of(file, match.start(), address)
    for name, them in users.items():
        body = file.bodies[name]
        definition = next(m for m, _ in definitions(file.clean)[name])
        comment = comment_of(file, definition.start(), None)
        for number, result in enumerate(sorted({file.table.signatures[address].result for address in them})):  # some return something, some do not
            some = {address: with_values(own, file) for address, own in them.items() if file.table.signatures[address].result == result}
            try:
                text, needs = to_vocabulary(body.text, file, result, [n for _, n in body.parameters])
                needs = {one for one in needs | _strangers("; ".join(kind for kind, _ in body.parameters), file.vocabulary)} - {n for _, n in body.parameters}
                needs |= {one for own in some.values() for one in _strangers(own, file.vocabulary) if one in file.pieces or one in file.helpers}
                extras = all_extras(needs, file)
                text = with_reads(text, {one: e.reads for one, e in extras.items()})
                alone = len(re.findall(rf"\b{name}\(", file.clean)) == len(them) + 1
                new_name = name if number == 0 and alone else f"{name}_{result}"
                helper, functions = convert_shared(Shared(new_name, (0, 0), comment, body.own, text, some), comments, file.table, set())
                local.add(functions, extras, (new_name, definition.start(), helper.replace("\nstatic ", "\n", 1) if comment else helper.removeprefix("static ")))
            except Left as reason:
                left |= dict.fromkeys(some, f"in {name}: {reason}")
    return left


def comment_of(file: File, at: int, address: int | None) -> str:
    """The comment before a definition, without the headings of functions that were there before."""
    lines = plain_types(file.text[_with_comment(file.text, at):at]).splitlines(True)
    return "".join(line for line in lines if not re.match(r"// -{2,} *(?:0x|func_)[0-9A-F]{8}", line) or address is not None and f"{address:08X}" in line)


def with_values(own: str, file: File) -> str:
    return re.sub(r"\bk[A-Z]\w*", lambda m: file.constants[m[0]][1] if m[0] in file.constants else m[0], plain_types(own))


_ALIAS = re.compile(r"^([ \t]*[A-Z][A-Z0-9_]*\(0x([0-9A-F]{8})u?, (?:[\w:]+::)?)func_(?!\2)([0-9A-F]{8})(?=[,)])", re.MULTILINE)


def each_its_body(text: str) -> str:
    """The file with a body for each function that is another one: `{ func_B(rt, ctx); }`, or a registration that names func_B."""
    clean = masked(text)
    spans = {match[1]: (match.end() - 1, closing(clean, match.end() - 1) + 1) for match in _HEAD.finditer(clean)}

    def body_of(name: str, seen: frozenset[str] = frozenset()) -> str:
        body = text[slice(*spans[name])]
        other = re.fullmatch(r"\{\s*func_([0-9A-F]{8})\(rt, ctx\);\s*\}", body)
        return body_of(other[1], seen | {name}) if other and other[1] in spans and other[1] not in seen | {name} else body

    edits = [(start, end, body_of(name)) for name, (start, end) in spans.items()]
    for match in _ALIAS.finditer(clean):
        if match[2] not in spans and match[3] in spans:
            edits += [(match.start(3), match.end(3), match[2])]
            after = spans[match[3]][1]
            edits += [(after, after, f"\n\nvoid func_{match[2]}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {body_of(match[3])}")]
    for start, end, new in sorted(edits, reverse=True):
        text = text[:start] + new + text[end:]
    return text


def without(text: str, gone: set[int]) -> str:
    """The file as it was, without the definitions and the registrations of some functions."""
    clean = masked(text)
    cuts = []
    for match in _HEAD.finditer(clean):
        if int(match[1], 16) in gone:
            end = closing(clean, match.end() - 1) + 1
            cuts.append((_with_comment(text, match.start()), end + len(re.match(r"\n*", text[end:])[0])))
    own = {}  # a function with a name of its own -> its definition
    for match in re.finditer(r"^[ \t]*[A-Z][A-Z0-9_]*\(0x([0-9A-F]{8})u?, (?:\w+::)*([A-Za-z_]\w*)(?:,\s+(?:(?:gt::)?ReturnKind::)?\w+)?\);?[^\n]*(?:\n|\Z)", text, re.MULTILINE):
        if int(match[1], 16) not in gone:
            continue
        cuts.append(match.span())
        head = None if match[2].startswith("func_") else re.search(rf"^(?:static )?void {match[2]}\([^()]*Context &[^()]*\) \{{", clean, re.MULTILINE)
        if head:
            end = closing(clean, head.end() - 1) + 1
            own[match[2]] = (_with_comment(text, head.start()), end + len(re.match(r"\n*", text[end:])[0]))
    while used := {name for name in own  # one that a function which stays calls: the body stays, only the registration goes
                   if any(not any(start <= use.start() < end for start, end in [*cuts, *own.values()]) for use in re.finditer(rf"\b{name}\b", clean))}:
        own = {name: span for name, span in own.items() if name not in used}
    cuts += own.values()
    cuts += [one.span for one in made_functions(text) if one.address in gone]
    for start, end in sorted(cuts, reverse=True):
        text = text[:start] + text[end:]
    return text


def convert_file(text: str, known: Mapping[str, str], table: Table, only: set[int] | None = None,
                 vocabulary: frozenset[str] = frozenset()) -> tuple[str, list[Converted], Local, dict[int, str]]:
    """(the file without the functions that leave, those that stand alone, those that share something, the ones that stay -> why)."""
    original = text
    file = read_file(each_its_body(text), known, table, vocabulary)
    text = file.text
    alone: list[Converted] = []
    local = Local({}, [], set())
    left: dict[int, str] = {}
    registrations: dict[int, list[tuple[int, int]]] = {}
    for match in _REGISTRATION.finditer(text):
        registrations.setdefault(int(match[1], 16), []).append(match.span())
    refused = families(file, local, {address: spans[0] for address, spans in registrations.items() if len(spans) == 1 and address in table.signatures}, only)
    moved = {one.address for one in local.functions}
    registered = {one[1] or one[2] for one in re.finditer(r"^[ \t]*[A-Z][A-Z0-9_]*\((?:0x)?([0-9A-F]{8})|(?<=\bfunc_)([0-9A-F]{8})(?=,)", re.sub(r"//[^\n]*", "", text), re.MULTILINE)}
    for match in _HEAD.finditer(file.clean):
        address = int(match[1], 16)
        if only is not None and address not in only:
            continue
        registration = registrations.get(address, [])
        end = closing(file.clean, match.end() - 1) + 1
        try:
            if f"{address:08X}" not in registered:
                raise Left("is not registered here: an old body, main uses another one")
            if address not in table.signatures or len(registration) != 1:
                raise Left("is registered in another way")
            if address in refused:
                raise Left(refused[address])
            if address not in moved:
                body, needs = to_vocabulary(text[match.end() - 1:end], file, table.signatures[address].result)
                extras = all_extras(needs, file)
                body = with_reads(body, {name: e.reads for name, e in extras.items()})
                one = Function(address, comment_of(file, match.start(), address), body, table, set(), {name: e.gives for name, e in extras.items() if e.gives},
                               {name: e.leaves for name, e in extras.items() if e.game}).convert()
                if extras:
                    local.add([one], extras)
                else:
                    alone.append(one)
        except Left as reason:
            left[address] = str(reason)
    for one in made_functions(text):
        if only is not None and one.address not in only:
            continue
        try:
            if one.address not in table.signatures:
                raise Left("is in no line of the table")
            alone.append(Function(one.address, one.comment, one.body, table, set()).convert())
        except Left as reason:
            left[one.address] = str(reason)
    while True:
        gone = {one.address for one in (*alone, *local.functions)}
        text = without(original, gone)
        still = {int(name, 16) for name in re.findall(r"\bfunc_([0-9A-F]{8})\b", re.sub(r"//[^\n]*", "", text))} & gone
        if not still:
            return text, alone, local, left
        left |= dict.fromkeys(still, "is the body of a function that stays")
        alone = [one for one in alone if one.address not in still]
        local.functions[:] = [one for one in local.functions if one.address not in still]


def _standard(text: str) -> str:
    names = [name for name, uses in (("algorithm", r"std::(?:min|max|clamp|swap)\b"), ("array", r"std::array\b"), ("bit", r"std::(?:bit_cast|countl_zero|popcount|byteswap)"),
                                     ("cmath", r"std::(?:is\w+|f?abs|sqrtf?|floor|ceil)\b"), ("limits", r"std::numeric_limits")) if re.search(uses, text)]
    vector = '#include "gt/vfpu.hpp"\n' if "vfpu::" in text else ""
    return vector + ("\n" + "".join(f"#include <{name}>\n" for name in names) if names else "")


def local_file(local: Local) -> str:
    parts = "\n".join(text.rstrip("\n") + "\n" for _, text in sorted(local.parts.values()))
    functions = "\n".join(one.text for one in sorted(local.functions, key=lambda one: one.address))
    includes = "".join(f'#include "gt/functions/{page}.hpp"\n' for page in sorted(local.pages)) + '#include "gt/game/typed.hpp"\n' + _standard(parts + functions)
    return (f"// Functions that share the helpers of this file.\n{includes}\nnamespace gt::game {{\n\nusing namespace structured;\n\nnamespace {{\n\n{parts}\n}} // namespace\n\n"
            f"{functions}\n}} // namespace gt::game\n")


def new_file(first: int, functions: Sequence[Converted], old: str = "") -> str:
    """fn_XXXXXXXX.cpp with these functions, and the ones it had."""
    bodies = {int(one[:8], 16): "\n" + text for one, text in _parts(old)} | {one.address: "\n" + one.text for one in functions}
    joined = "".join(bodies[address] for address in sorted(bodies))
    pages = sorted(set().union(*(one.pages for one in functions), re.findall(r'^#include "gt/functions/(\w+)\.hpp"', old, re.MULTILINE)))
    includes = "".join(f'#include "gt/functions/{page}.hpp"\n' for page in pages) + '#include "gt/game/typed.hpp"\n'
    includes += _standard(joined)
    return f"// Functions from {first:08X} on, in address order.\n{includes}\nnamespace gt::game {{\n\nusing namespace structured;\n{joined}\n}} // namespace gt::game\n"


def _parts(old: str) -> list[tuple[str, str]]:
    """(address, comment and definition) of the functions of a fn_ file."""
    clean = masked(old)
    parts = []
    for match in re.finditer(r"^GT_FUNCTION\(0x([0-9A-F]{8})u", clean, re.MULTILINE):
        end = closing(clean, clean.index("{", closing(clean, match.start() + len("GT_FUNCTION")))) + 1
        parts.append((match[1], old[_with_comment(old, match.start()):end] + "\n"))
    return parts


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.direct_calls_older", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="+", type=Path)
    parser.add_argument("--only", help="runtime addresses, separated by commas, or @FILE with one per line")
    parser.add_argument("--dry-run", action="store_true", help="print, change nothing")
    parser.add_argument("--out", type=Path, default=OUT)
    args = parser.parse_args(argv)
    only = None
    if args.only:
        only = {int(name, 16) for name in (Path(args.only[1:]).read_text().split() if args.only.startswith("@") else args.only.split(","))}
    table = load_table()
    known = known_helpers([path.read_text() for path in STRUCTURED])
    vocabulary = frozenset(known.values()) | {name for path in STRUCTURED for name in definitions(masked(path.read_text()))}
    everything: list[Converted] = []
    together: list[Local] = []
    stay = 0
    with ProcessPoolExecutor(min(6, len(args.files))) as pool:
        results = list(pool.map(convert_file, [path.read_text() for path in args.files], *map(repeat, (known, table, only, vocabulary)), chunksize=8))
    for path, (text, alone, local, left) in zip(args.files, results, strict=True):
        everything += alone
        together += [local] if local.functions else []
        stay += len(left)
        for address, reason in left.items():
            print(f"{path}: func_{address:08X} left: {reason}")
        if (alone or local.functions) and not args.dry_run:
            path.write_text(text)
    if not args.dry_run:
        groups: dict[int, list[Converted]] = {}
        for one in everything:
            groups.setdefault(one.address & ~0x3FFF, []).append(one)
        for first, functions in groups.items():
            path = args.out / f"fn_{first:08X}.cpp"
            path.write_text(new_file(first, functions, path.read_text() if path.exists() else ""))
        for local in together:
            path = args.out / f"local_{min(one.address for one in local.functions):08X}.cpp"
            if path.exists():
                raise SystemExit(f"{path} is there already")
            path.write_text(local_file(local))
    shared_count = sum(len(local.functions) for local in together)
    print(f"direct calls, older functions: {len(everything) + shared_count} converted ({shared_count} in {len(together)} files with helpers of their own), {stay} left")
    return 0


if __name__ == "__main__":
    sys.exit(main())
