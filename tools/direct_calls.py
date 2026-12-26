"""Gives the structured rewrites their real parameters: `void func_X(Runtime &rt, AllegrexContext &ctx)` becomes a GT_FUNCTION with
the parameters and the result of config/signatures.tsv, and its calls become C++ calls (docs/superpowers/plans/2026-12-25-direct-calls.md).

    .venv/bin/python -m tools.direct_calls src/game/unsorted/st_08850854.cpp ...      # rewrites the files, prints what it left and why
    .venv/bin/python -m tools.direct_calls --dry-run --only ADDR,ADDR... FILE...
    .venv/bin/python -m tools.signature_header                                        # afterwards: the declarations

It changes the form, never what a function does, and leaves alone what it cannot read: registers by number, helpers of the file that
read the arguments themselves, a result that no statement of its own sets. The compiler then checks every call and the gate every body.
"""

import argparse
import dataclasses
import re
import sys
from collections import Counter
from collections.abc import Callable, Iterator, Mapping, Sequence
from dataclasses import dataclass, field, replace
from pathlib import Path

from tools.signature_header import KINDS, SYMBOLS, identifiers
from tools.signatures import TABLE, Signature, read_table

GUEST_SYMBOLS = Path("include/gt/game/guest_symbols.hpp")
_HEAD = re.compile(r"^(?:static )?void func_([0-9A-F]{8})\((?:psprecomp::)?Runtime &(?:rt)?, (?:psprecomp::)?AllegrexContext &(?:ctx)?\) \{", re.MULTILINE)
_HELPER = re.compile(r"^(?:static |inline |\[\[maybe_unused\]\] )*[\w:<>]+ (\w+)\((?:psprecomp::)?Runtime &\w*,\s*(?:psprecomp::)?AllegrexContext &\w*", re.MULTILINE)
_CALL = re.compile(r"\b(?:quiet_)?(call|call_float|call_wide|call_pointer|call_virtual|call_whole|call_pointer_whole|call_virtual_whole)\(rt, ctx, ")
_POINTERS = ("call_pointer", "call_virtual", "call_pointer_whole", "call_virtual_whole")
_CALLS = ("call", "call_float", "call_wide", "tail_call", "call_whole", *_POINTERS)  # _whole: the GuestResult, not one register of it
_QUIET = {"quiet_call": "call", "quiet_call_float": "call_float", "quiet_call_wide": "call_wide", "quiet_call_pointer": "call_pointer",
          "quiet_call_whole": "call_whole", "quiet_call_pointer_whole": "call_pointer_whole"}  # the older call_guest: nothing stays in the registers
_REGISTERS = re.compile(r"(?<!\w)ctx\.\w+|\b[GF]\[|\bgiven(?:_high)?\(|throw_call|release\(\)|leave_by_throw|GuestVarFrame|VisibleRegisters|SavedAndReloaded|"
                        r"Held\w*|call_full|call_guest|\bgoto\b")
_GAME_HELPERS = "count_up|count_down|retain_block|release_block"  # include/gt/game/typed.hpp has them for a Game


class Left(Exception):
    """Why a function keeps its old form."""


# ---- Text

def masked(text: str) -> str:
    """The text with its comments and strings blanked, at the same offsets."""
    return re.sub(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])'",
                  lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.DOTALL)


def closing(text: str, at: int) -> int:
    """The index of the bracket that closes the one at `at`."""
    depth = 0
    for index in range(at, len(text)):
        depth += (text[index] in "([{") - (text[index] in ")]}")
        if depth == 0:
            return index
    raise Left("a bracket without its pair")


def scope_end(text: str, at: int) -> int:
    """The index of the bracket that closes the block an offset is in."""
    depth = 0
    for index in range(at, len(text)):
        depth += (text[index] == "{") - (text[index] == "}")
        if depth < 0:
            return index
    return len(text)


def arguments(text: str) -> list[str]:
    """The comma-separated parts of an argument list, without the brackets and the comments."""
    parts, depth, start = [], 0, 0
    text = re.sub(r"(\"(?:\\.|[^\"\\\n])*\")|[ \t]*//[^\n]*|/\*.*?\*/", lambda m: m[1] or "", text, flags=re.DOTALL) if "//" in text or "/*" in text else text
    for index, char in enumerate(masked(text)):
        depth += (char in "([{") - (char in ")]}")
        if char == "," and depth == 0:
            parts.append(text[start:index].strip())
            start = index + 1
    last = text[start:].strip()
    return [*parts, last] if last or parts else []


# ---- Statements

@dataclass
class Node:
    kind: str  # block, if, loop, do, switch, label, return, break, continue, plain
    start: int
    end: int
    head: tuple[int, int] = (0, 0)  # the condition
    children: list["Node"] = field(default_factory=list)
    parent: "Node | None" = None


def parse(text: str, at: int) -> tuple[Node, int]:
    """The statement that starts at `at` (masked text) and the offset after it."""
    while text[at].isspace():
        at += 1
    if text[at] == "{":
        node, index = Node("block", at, 0), at + 1
        while True:
            while text[index].isspace():
                index += 1
            if text[index] == "}":
                node.end = index + 1
                return node, index + 1
            child, index = parse(text, index)
            child.parent = node
            node.children.append(child)
    word = re.compile(r"\w+").match(text, at)
    name = word[0] if word else ""
    if name in ("if", "for", "while", "switch"):
        opening = text.index("(", at)
        head = (opening + 1, closing(text, opening))
        node = Node({"if": "if", "switch": "switch"}.get(name, "loop"), at, 0, head)
        child, index = parse(text, head[1] + 1)
        node.children.append(child)
        after = re.compile(r"\s*else\b").match(text, index)
        if name == "if" and after:
            child, index = parse(text, after.end())
            node.children.append(child)
    elif name == "do":
        node = Node("do", at, 0)
        child, index = parse(text, at + 2)
        node.children.append(child)
        opening = text.index("(", index)
        node.head = (opening + 1, closing(text, opening))
        index = text.index(";", node.head[1]) + 1
    elif name in ("case", "default"):
        index = re.compile(r"[^:]*(?:::[^:]*)*:(?!:)").match(text, at).end()
        node = Node("label", at, 0)
    else:
        index = at
        while text[index] != ";":
            index = closing(text, index) + 1 if text[index] in "([{" else index + 1
        index += 1
        node = Node(name if name in ("return", "break", "continue") else "plain", at, 0)
    node.end = index
    for child in node.children:
        child.parent = node
    return node, index


def walk(node: Node) -> Iterator[Node]:
    yield node
    for child in node.children:
        yield from walk(child)


# ---- What a register holds: the statements that may have set it last

def in_block(node: Node) -> bool:
    """Whether a variable can be declared there: under a case it would be in the way of the next one."""
    return node.parent is not None and node.parent.kind == "block" and (node.parent.parent is None or node.parent.parent.kind != "switch")


@dataclass(frozen=True)
class Source:
    register: str  # result, a0.., f0..
    at: int  # offset of the statement or the call that set it, -1: the caller did
    value: str | None  # an expression with the value, None when only the register has it
    how: str = "passed"  # results: give, call (a statement of its own), tail, named, nested, lost; arguments: passed, before a call


State = frozenset[Source]
Event = tuple[int, Callable[[State], State]]  # where in the text, and what it does to the registers


def may_not_run(text: str, start: int, at: int) -> bool:
    """Whether what ends at an offset is the second half of an `&&` or an `||`, or one side of a `?`, in the statement that starts there."""
    if at < len(text) and text[at] == ")":  # the call itself: what comes before its name
        at += 1
    while at > start:
        at -= 1
        if text[at] in ")]}":
            depth = 1
            while depth and at > start:
                at -= 1
                depth += (text[at] in ")]}") - (text[at] in "([{")
        elif text[at] == "?" or text[at - 1:at + 1] in ("&&", "||"):
            return True
    return False


class Flow:
    """Runs the events of the statements of one body over every path, until nothing new comes in."""

    def __init__(self, text: str, body: Node, events: Callable[[Node, int, int], list[Event]], start: State):
        self.text, self.events = text, events
        self.exits: dict[int, tuple[Node | None, State]] = {}
        end = self.run(body, start)
        if end is not None:
            self.exits[body.end - 1] = (None, end)

    def pass_through(self, node: Node, head: bool, state: State) -> State:
        start, end = node.head if head else (node.start, node.end)
        for at, change in sorted(self.events(node, start, end), key=lambda event: event[0]):
            state = change(state) | (state if may_not_run(self.text, start, at) else frozenset())
        return state

    def run(self, node: Node, state: State | None, jumps: dict[str, State] | None = None) -> State | None:
        jumps = jumps if jumps is not None else {}
        if state is None and node.kind != "label":
            return None
        if node.kind == "block":
            for child in node.children:
                state = self.run(child, state, jumps)
            return state
        if node.kind == "return":
            state = self.pass_through(node, False, state)
            self.exits[node.start] = (node, self.exits.get(node.start, (node, frozenset()))[1] | state)
            return None
        if node.kind in ("break", "continue"):
            jumps[node.kind] = jumps.get(node.kind, frozenset()) | state
            return None
        if node.kind == "plain":
            return self.pass_through(node, False, state)
        if node.kind == "if":
            state = self.pass_through(node, True, state)
            ways = [self.run(child, state, jumps) for child in node.children] + ([state] if len(node.children) == 1 else [])
            left = [way for way in ways if way is not None]
            return frozenset().union(*left) if left else None
        if node.kind == "switch":
            return self._switch(node, self.pass_through(node, True, state), jumps)
        return self._loop(node, state)

    def _switch(self, node: Node, state: State, jumps: dict[str, State]) -> State | None:
        inner: dict[str, State] = {}
        current: State | None = None
        has_default = False
        for child in node.children[0].children:
            if child.kind == "label":
                current = (current or frozenset()) | state
                has_default |= self.text.startswith("default", child.start)
            else:
                current = self.run(child, current, inner)
        if "continue" in inner:
            jumps["continue"] = jumps.get("continue", frozenset()) | inner["continue"]
        left = [way for way in (current, inner.get("break"), None if has_default else state) if way is not None]
        return frozenset().union(*left) if left else None

    def _loop(self, node: Node, state: State) -> State | None:
        endless = node.kind == "loop" and re.fullmatch(r"\s*(?:true|[^;]*;\s*;[^;]*)\s*", self.text[slice(*node.head)]) is not None
        out: State | None = None
        while True:  # a second round sees what the first one leaves
            before, inner = state, {}
            if node.kind == "loop":
                state = self.pass_through(node, True, state)
                if not endless:
                    out = (out or frozenset()) | state
            ways = [way for way in (self.run(node.children[0], state, inner), inner.get("continue")) if way is not None]
            after = frozenset().union(*ways) if ways else None
            if node.kind == "do" and after is not None:
                after = self.pass_through(node, True, after)
                out = (out or frozenset()) | after
            if "break" in inner:
                out = (out or frozenset()) | inner["break"]
            state = before | (after or frozenset())
            if state == before:
                return out


def _called(state: State) -> State:
    """After a call no register holds what was put there for the next one."""
    return frozenset(replace(source, how="before a call") for source in state)


def replaced(state: State, source: Source) -> State:
    return frozenset(s for s in state if s.register != source.register) | {source}


# ---- One function

@dataclass(frozen=True)
class Table:
    signatures: Mapping[int, Signature]
    names: Mapping[int, str]
    symbols: Mapping[str, int]  # guest::NAME -> address
    by_name: dict[str, str] = field(default_factory=dict)  # name -> address in hexadecimal

    def __post_init__(self) -> None:
        if not self.by_name:
            self.by_name.update((name, f"{address:08X}") for address, name in self.names.items())


@dataclass(frozen=True)
class Converted:
    address: int
    text: str
    pages: frozenset[str]


def _target(text: str, table: Table) -> int | None:
    literal = re.fullmatch(r"0x([0-9A-Fa-f]{8})u?", text)
    if literal:
        return int(literal[1], 16)
    symbol = re.fullmatch(r"(?:gt::)?(?:game::)?guest::(\w+)", text)
    return table.symbols.get(symbol[1]) if symbol else None


def before_pointers(body: str, table: Table) -> str:
    """`give(ctx, X);` right before a call through a pointer is no result of this function: it is what the callee finds in v0 (`give_pair`: and
    in v1), and what one that sets no result, or only a word, leaves as its own. `call_pointer` puts the pointer itself in v0."""
    body = re.sub(r"( *give(?:_pair)?\(ctx, [^;{}]*\);\n)((?: *const \w+ \w+ = (?:(?!\bctx\b)[^;{}])*;(?: *//[^\n]*)?\n)+)(?= *(?:const \w+ \w+ = |return |\w+ = )?(?:tail_call|call|call_float|call_wide|call_pointer)\()",
                  r"\2\1", body)
    text, edits = masked(body), []
    for match in re.finditer(r"\b(give|give_pair)\(ctx, ", text):
        close = closing(text, text.index("(", match.start()))
        after = re.compile(r";\s*([^;{}]*?)\b(call|call_float|call_wide|call_full|call_pointer|call_virtual|tail_call)\((?=(?:rt, )?ctx, )").match(text, close + 1)
        if after is None or "(rt, ctx" in after[1]:
            continue
        parts = arguments(body[after.end():closing(text, after.end() - 1)])
        target, values = parts[1 if after[2] == "tail_call" else 2], arguments(body[match.end():close])
        if after[2] == "call_virtual" or _target(target, table) is not None or not all(_pure(value) for value in values):
            continue
        same = " ".join(target.split()) in (" ".join(values[0].split()), "given(ctx)")
        if after[2] == "tail_call":  # `_last_call` looks at the `give`
            edits.append((match.start(), close + 2, f"give(ctx, {values[0]});"))
            continue
        wide = re.search(r"\bgiven_high\(ctx\)|\.v1\b|\bcall_wide\(", text[close:]) is not None
        high = [f"high_word_before(rt, {values[1]});"] if len(values) > 1 and wide else []
        indent = "\n" + " " * (match.start() - text.rfind("\n", 0, match.start()) - 1)
        if after[2] == "call" and same:
            edits.append((after.start(2), after.end(2), "call_pointer"))
        said = body[:match.start()].rstrip().endswith(f"low_word_before(rt, {values[0]});")  # tools.direct_calls_older wrote it
        low = [] if said or after[2] == "call_pointer" or same and after[2] == "call" else [f"low_word_before(rt, {values[0]});"]
        later = re.compile(r"\bgive(?:_pair)?\(ctx, ").search(text, close)
        read = re.search(r"\bgiven(?:_high)?\(ctx\)", text[close:later.start() if later else len(text)]) is not None  # by this function too
        read = read or re.search(r"\bif \(|&&|\|\||\?", after[1]) is not None  # a way without the call leaves it as the result
        new = indent.join([*high, *low, *[body[match.start():close + 2]] * read])
        edits.append((match.start(), close + 2 if new else re.compile(r"\s*").match(text, close + 2).end(), new))
    return _apply(body, edits) if edits else body


def _starts(before: str) -> bool:
    """Whether a call after this text is a statement of its own."""
    return re.search(r"(?:[{};)]|\belse|\bdo|(?:\bcase [^:?;]*|\bdefault):)\s*$", before) is not None


def _list(text: str) -> list[str]:
    if not (text.startswith("{") and text.endswith("}")):
        raise Left("arguments that are no list")
    return arguments(text[1:-1])


_ONLY_VALUES = frozenset("""word float_at u8_at s8_at u16_at s16_at s32_at unaligned_word argument float_argument given given_high given_float give give_pair give_float
    signed_of bits_of float_of high_product high_product_signed quotient remainder bit_field with_bit_field whole_number nearest_word truncated_word ceiling_word floor_word
    pair psp_mul at load8 load16 load32 float u8 u16 u32 u64 s8 s16 s32 s64 min max abs fabs sqrt sqrtf floor ceil trunc isnan isinf signbit countl_zero""".split())


def _pure(text: str) -> bool:
    """Whether an expression does nothing but give its value. A function that is not known to only do that counts as one that does more."""
    return not re.search(r"[^=!<>]=(?!=)|\+\+|--", text) and _ONLY_VALUES.issuperset(re.findall(r"\b(\w+)\(", text))


_ANY_CALL = re.compile(r"(?<![\w.])(\w+)\((?:rt, )?ctx\b(?:, )?")
_FIRST_STUB = 0x08C7A7DC  # where the code of the game ends and the stubs of the imports start
_DOES_NOTHING = 0x08A5BB7C  # `jr $ra`: what is left of the checks for null, so the result register keeps what it had
_NO_CALLS = {"argument", "float_argument", "frame", "saved", "give", "give_pair", "give_float", "given", "given_high", "given_float", "pass_a", "pass_f"}
_GIVES = {"Word": "give", "DoubleWord": "give_pair", "Float": "give_float"}
_TYPES = {"Word": "u32", "DoubleWord": "u64", "Float": "float"}


class Function:
    returns_nothing = True  # the C++ function of the old form
    whole = False  # whether a call through a pointer counts as one that gives 64 bits: the GuestResult has them

    def __init__(self, address: int, comment: str, body: str, table: Table, unreadable_helpers: set[str],
                 gives: Mapping[str, str] | None = None, leaves: Mapping[str, frozenset[str]] | None = None):
        self.address, self.comment, self.table = address, comment, table
        self.signature = table.signatures[address]
        self.kind = KINDS[self.signature.result]
        if self.signature.variadic:
            raise Left("takes `...`")
        self.body = re.sub(r"\b(?:gt::)+((?:game::structured::)?(?:tail_call|call|call_guest|GuestFrame|argument|give)\b)", r"\1", body)
        self.unreadable = unreadable_helpers
        self.gives = gives or {}  # helper -> the kind of result it returns, which is also the one it leaves in the register
        self.leaves = leaves or {}  # helper -> the argument registers it changes; one that is not here may change them all
        self.pages = {f"{address >> 16:04X}"}
        self.body = re.sub(r"^( *)\w+\.~GuestFrame\(\);\n(?=\s*tail_call\()", "", self.body, flags=re.MULTILINE)  # the last call does it
        self.body = re.sub(r"^( *)\(void\)(?=call\w*\()", r"\1", self.body, flags=re.MULTILINE)
        self.body = before_pointers(self.body, table)
        self.parse()
        if "GuestResult" in self.body:
            self.leftovers_of_calls()
            self.whole_results()
            self.parse()

    def leftovers_of_calls(self) -> None:
        """`call(.., {x, both.a1})` of a function with one argument: the second is what an earlier call left there."""
        while True:
            for match in _CALL.finditer(self.text):
                parts = arguments(self.body[match.end():closing(self.text, self.text.index("(", match.start()))])
                wanted = self.table.signatures.get(_target(parts[0], self.table)) if match[1] not in _POINTERS else None
                if wanted is None or len(parts) < 2 or not parts[1].startswith("{"):
                    continue
                listed = _list(parts[1])
                if len(listed) > wanted.ints and re.fullmatch(r"\w+\.a1", listed[-1]):
                    at = self.body.index(listed[-1], match.end())
                    self.change([(self.text.rindex("," if len(listed) > 1 else "{", 0, at) + (len(listed) == 1), at + len(listed[-1]), "")])
                    break
            else:
                return

    def whole_results(self) -> None:
        """`const GuestResult both = call_full(...)`: the call of the word, the float or the 64 bits that the body takes of it."""
        at = 0
        while found := re.compile(r"const GuestResult (\w+) = (quiet_)?call_full\(").search(self.body, at):
            quiet = found[2] or ""
            name, close = found[1], closing(self.body, found.end() - 1)
            end = scope_end(masked(self.body), close)
            rest, others = self.body[found.end():end], self.body[end:]
            uses = {m[1] or "v0" for m in re.finditer(rf"\b{name}\b(?:\.(\w+))?", masked(rest))}
            target = _target(arguments(self.body[found.end():close])[2], self.table)
            kind = KINDS[self.table.signatures[target].result] if target in self.table.signatures else ""
            unset = {"Word": ("f0",), "Float": ("v0", "v1"), "Void": ("v0", "v1", "f0")}.get(kind, ())
            for member in uses & set(unset):  # what the callee does not give goes nowhere but to the register
                form = "give_float" if member == "f0" else "give"
                gone = re.compile(rf"(?<=[;{{}}])(\s*){form}\(ctx, {name}\.{member}\);")
                if len(re.findall(rf"\b{name}\.{member}\b", rest)) == len(gone.findall(rest)):
                    rest, quiet = gone.sub(r"\1", rest), ""
                    uses = uses - {member}
            wide = target in self.table.signatures and KINDS[self.table.signatures[target].result] == "DoubleWord"
            if "v1" in uses and wide and uses <= {"v0", "v1"}:
                rest = re.sub(rf"\b{name}\.v1\b", f"static_cast<u32>({name} >> 32)", re.sub(rf"\b{name}\.v0\b", f"static_cast<u32>({name})", rest))
                start = f"const u64 {name} = {quiet}call_wide("
            elif len(uses) <= 1 and uses <= {"v0", "f0"}:
                rest = re.sub(rf"\b{name}\.[vf]0\b", name, rest)
                start = f"const float {name} = {quiet}call_float(" if uses == {"f0"} else f"const u32 {name} = {quiet}call(" if uses else f"{quiet}call("
            else:
                start = found[0]
            self.body = self.body[:found.start()] + start + rest + others
            at = found.start() + len(start)

    def parse(self) -> None:
        self.text = masked(self.body)
        self.lambdas = self._lambdas()
        self.root, _ = parse(self.text, 0)

    def change(self, edits: Sequence[tuple[int, int, str]]) -> None:
        if edits:
            self.body = _apply(self.body, edits)
            self.parse()

    def convert(self) -> Converted:
        text = self.converted_body()
        takes = "".join(f", {kind} {name}".rstrip() for kind, name in self.takes)
        header = f"GT_FUNCTION(0x{self.address:08X}u, {self.table.names[self.address]}, {self.kind}, (Game &{'game' if 'game' in text else ''}{takes}))"
        if len(header) > 138:
            header = header.replace(f"{self.kind}, (Game", f"{self.kind},\n            (Game", 1)
        return Converted(self.address, f"{self.comment}{header} {text}\n", frozenset(self.pages))

    def converted_body(self) -> str:
        """The new body. Counting the calls before and after is the last check that none was dropped on the way."""
        if "a callee of the original sees this function's registers" in self.comment + self.body:
            raise Left("leaves registers for a callee")
        if self.returns_nothing and any(node.kind == "return" and self.text[node.start:node.end] != "return;" for node in walk(self.root)):
            raise Left("returns a value")
        targets = re.compile(r"\b(?:quiet_)?(?:call|call_float|call_wide|call_full|call_whole|tail_call)\((?:rt, )?ctx, 0x(08[0-9A-F]{6})u")
        before = Counter(targets.findall(self.text)) + Counter(name for name, first, last in self.lambdas if self._calls(first, last) or "put" in self.text[first:last] for _ in re.findall(rf"(?<![\w.]){name}\(", self.text))
        text = self._converted_body()
        clean = masked(text)
        after = Counter(self.table.by_name.get(name, name) for name in re.findall(r"(?<![\w.])(\w+)\(", clean)) + Counter(re.findall(r"\bcall_address\(game, 0x(08[0-9A-F]{6})u", clean))
        for one, count in before.items():
            if after[one] < count:
                raise Left(f"a call of {one} got lost")
        return text

    def _converted_body(self) -> str:
        for name in re.findall(r"\b(\w+)\(rt, ctx\b", self.text):
            if name in self.unreadable:
                raise Left(f"the helper {name} reads or sets registers")
        self.high_words()
        self.held_results()
        if "given_float(ctx)" in self.text:
            self.held_results("given_float", "Float")
        found = _REGISTERS.search(self.text)
        if found:
            raise Left(f"uses {found[0]}")
        self.silent_arguments()
        self.results()
        if re.search(r"\bpair\((?!ctx)", self.text) and re.search(r"\b(?:u32|u64) pair\b", self.text):
            raise Left("has a variable called pair")
        self.change([(0, len(self.body), self.expressions(self.body))])
        self.parameters()
        text = re.sub(r"\[(?:&rt, &ctx|&ctx, &rt|&rt)(?=[,\]])", "[&game", self.body)  # what a lambda takes along
        text = re.sub(r"\bGuestFrame (\w+)\(ctx, ", r"Frame \1(game, ", text)
        text = re.sub(rf"\b({_GAME_HELPERS})\(rt, ctx, ", r"\1(game, ", text)
        text = re.sub(r"^ *\(void\)(?:rt|ctx);\n", "", text, flags=re.MULTILINE)
        text = re.sub(r"\(rt, ctx\b", "(game.rt, game.ctx", text)
        text = re.sub(r"(\bvfpu::\w+\()ctx\b", r"\1game.ctx", text)
        text = re.sub(r"(\b\w+\()rt\b", r"\1game", text)
        text = re.sub(r"(?<![\w.])rt\b(?!:)", "game.rt", text)
        other = re.search(r"(?<![\w.])ctx\b", masked(text))
        if other:
            line = text[text.rfind("\n", 0, other.start()) + 1:].split("\n")[0].strip()
            raise Left(f"the registers in `{line[:90]}`")
        return self.tidy(text)

    def _calls(self, start: int, end: int) -> list[tuple[str, int, int, int]]:
        """(name, start, start of the arguments, closing bracket) of what runs with the registers in a span."""
        found = []
        for match in _ANY_CALL.finditer(self.text, start, end):
            if self.text.endswith("vfpu::", 0, match.start()):
                continue  # the vector unit has registers of its own
            if match[1] not in _NO_CALLS and not re.search(r"(?:GuestFrame|Saved) $", self.text[:match.start()]):
                found.append((match[1], match.start(), match.end(), closing(self.text, match.end(1))))
        return found

    # -- arguments that the original leaves in their registers

    def _passed(self, name: str, at: int, end: int) -> tuple[list[str], list[str]]:
        """The written integer and float arguments of a call."""
        parts = arguments(self.body[at:end])[2 if name.startswith("call_virtual") else 1:]
        return (*[_list(part) if part.startswith("{") else [] for part in parts], [], [])[:2]

    def silent_arguments(self) -> None:
        """Writes the arguments that a call leaves out because the register still holds them, and the ones read after a call."""
        reads: dict[int, tuple[str, set[Source]]] = {}
        calls: dict[int, tuple[int, dict[str, set[Source]]]] = {}
        passes: list[tuple[int, int, str]] = []

        def events(node: Node, start: int, end: int) -> list[Event]:
            found: list[Event] = []
            for name, begin, at, close in self._calls(start, end):
                quiet, name = name in _QUIET, _QUIET.get(name, name)
                if name not in _CALLS:
                    if name not in _GAME_HELPERS.split("|"):
                        found.append((close, lambda state, begin=begin, changed=self.leaves.get(name):
                                      _called(frozenset(Source(s.register, begin, None) if changed is None or s.register in changed else s for s in state))))
                    continue
                ints, floats = self._passed(name, at, close)
                target = _target(arguments(self.body[at:close])[0], self.table) if name not in _POINTERS else None
                wanted = self.table.signatures.get(target)
                if wanted is None and all(part.startswith("{") for part in arguments(self.body[at:close])[2 if name.startswith("call_virtual") else 1:]):
                    found.append((close - 1, lambda state, begin=begin, close=close, given=(len(ints), len(floats)): self._to_a_pointer(state, begin, close, given, calls)))
                elif wanted is None:
                    found.append((close - 1, self._list_of_a_caller))
                found.append((close, lambda state, begin=begin, close=close, ints=ints, floats=floats, wanted=wanted, quiet=quiet:
                              _called(self._after_call(state, begin, close, ints, floats, wanted, calls, quiet))))
            passed = re.match(r"pass_([af])\(ctx, (\d+), ", self.text[start:end])
            if passed:
                source = Source(f"{passed[1]}{passed[2]}", start, self.body[start + passed.end():end - 2], "set")
                found.append((end, lambda state, source=source: replaced(state, source)))
                passes.append((start, end, ""))
            for match in re.compile(r"(?<!\w)(float_)?argument\(ctx, (\w+)\)").finditer(self.text, start, end):
                register = ("f" if match[1] else "a") + match[2].rstrip("u")
                found.append((match.start(), lambda state, at=match.start(), register=register: self._read(state, at, register, reads)))
            return found

        Flow(self.text, self.root, events, frozenset(Source(f"{kind}{number}", -1, None) for kind in "af" for number in range(8)))
        edits = []
        for at, (register, sources) in reads.items():
            if {s.at for s in sources} != {-1}:
                edits.append((at, closing(self.text, self.text.index("(", at)) + 1, self._value(sources, at, f"reads {register}")))
        for close, (count, missing) in calls.items():
            for kind in "af":
                values = [self._value(sources, close, f"does not pass {register}") for register, sources in missing.items() if register[0] == kind]
                if values:
                    edits.append(self._added(close, kind, values))
        self.change(edits + [(start, end, self._nothing(self._statement(start))) for start, end, _ in set(passes)])

    @staticmethod
    def _read(state: State, at: int, register: str, reads: dict) -> State:
        reads.setdefault(at, (register, set()))[1].update(s for s in state if s.register == register)
        return state

    @staticmethod
    def _after_call(state: State, begin: int, close: int, ints: list[str], floats: list[str], wanted: Signature | None, calls: dict, quiet: bool) -> State:
        if wanted is not None:
            for kind, given, count in (("a", len(ints), wanted.ints), ("f", len(floats), wanted.floats)):
                for number in range(given, count):
                    register = f"{kind}{number}"
                    calls.setdefault(close, (begin, {}))[1].setdefault(register, set()).update(s for s in state if s.register == register)
        for kind, values in () if quiet else (("a", ints), ("f", floats)):
            for number, value in enumerate(values[:8]):
                state = replaced(state, Source(f"{kind}{number}", begin, value))
        return state

    def _own_registers(self) -> dict[str, int]:
        """How many arguments of each kind come in."""
        return {"a": self.signature.ints, "f": self.signature.floats}

    def _to_a_pointer(self, state: State, begin: int, close: int, given: tuple[int, int], calls: dict) -> State:
        """What a call to nobody knows whom passes and does not write down: the registers that this body set since the last call and,
        when it writes nothing down at all or does nothing else with them, its own arguments that are still there."""
        for (kind, own), written in zip(self._own_registers().items(), given, strict=True):
            held = {}
            for number in range(written, 8):
                register = f"{kind}{number}"
                sources = {s for s in state if s.register == register}
                fresh = {s for s in sources if s.how != "before a call"}
                if any(s.at != -1 for s in fresh):
                    held[number] = fresh  # on a path that did not set it, what is passed does not matter
                elif fresh and fresh == sources and number < own and (given == (0, 0) or not self._reads(kind, number)):
                    held[number] = fresh
            for number in range(written, max(held, default=-1) + 1):
                register = f"{kind}{number}"
                sources = {s for s in state if s.register == register}
                untouched = bool(sources) and all(s.at == -1 and s.how != "before a call" for s in sources)
                if untouched and number >= own:
                    break  # what the caller left there passes through, and what comes after it is left over from something else
                still = sources if untouched else None
                calls.setdefault(close, (begin, {}))[1].setdefault(register, set()).update(
                    held.get(number) or still or {Source(register, begin, "0u" if kind == "a" else "0.0f")})
        return state

    @staticmethod
    def _list_of_a_caller(state: State) -> State:
        """A helper that hands on `arguments`: nobody sees here how many there are, so a register set beside them cannot join them."""
        if any(s.at != -1 and s.how == "set" for s in state):
            raise Left("sets a register beside a list of arguments that it only hands on")
        return state

    def _reads(self, kind: str, number: int) -> bool:
        return re.search(rf"(?<!\w){'argument' if kind == 'a' else 'float_argument'}\(ctx, {number}u?\)", self.text) is not None

    def _value(self, sources: set[Source], at: int, what: str) -> str:
        """What a register holds at an offset, as an expression that means the same there."""
        if not sources:
            raise Left(f"{what} on a path that does not end")
        if {s.at for s in sources} == {-1}:
            name = next(iter(sources)).register
            return f"{'float_' if name[0] == 'f' else ''}argument(ctx, {name[1:]})"
        values = {s.value for s in sources}
        if len(values) > 1 or None in values or any(s.at == -1 for s in sources):
            raise Left(f"{what}, which holds different things")
        value = values.pop()
        if any(self._changed(value, 0, s.at) for s in sources):
            raise Left(f"{what}, a value of an argument register that had changed")
        if re.fullmatch(r"(?:float_)?argument\(ctx, \d+u?\)", value) or self._holds(value, at):
            return value
        raise Left(f"{what}, set by an earlier call to `{value[:40]}`")

    def _added(self, close: int, kind: str, values: list[str]) -> tuple[int, int, str]:
        """The edit that puts arguments at the end of a list of the call that closes there."""
        opening = close
        depth = 0
        while True:  # back to the bracket of the call
            depth += (self.text[opening] in ")]}") - (self.text[opening] in "([{")
            if depth == 0:
                break
            opening -= 1
        lists = [m for m in range(opening + 1, close) if self.text[m] == "{" and self._level(opening, m) == 1]
        joined = ", ".join(values)
        wanted = 0 if kind == "a" else 1
        if len(lists) > wanted:
            end = closing(self.text, lists[wanted])
            empty = not self.text[lists[wanted] + 1:end].strip()
            return end, end, joined if empty else f", {joined}"
        return close, close, (", {}" if wanted == 1 and not lists else "") + f", {{{joined}}}"

    def _level(self, start: int, at: int) -> int:
        return sum((c in "([{") - (c in ")]}") for c in self.text[start:at])

    def _changed(self, value: str, start: int, end: int) -> bool:
        """Whether a statement between two offsets, or in the same loop as the second one, sets an argument register that an expression reads."""
        loops = [node for node in walk(self.root) if node.kind in ("loop", "do") and node.start <= end < node.end]
        for reader, setter in (("argument", "pass_a"), ("float_argument", "pass_f")):
            for number in set(re.findall(rf"(?<!\w){reader}\(ctx, (\d+)u?\)", value)):
                for match in re.finditer(rf"\b{setter}\(ctx, {number}, ", self.text):
                    if start < match.start() < end or any(node.start < match.start() < node.end for node in loops):
                        return True
        return False

    def _holds(self, value: str, at: int) -> bool:
        """Whether an expression written earlier means the same at an offset: literals, constants and variables that never change."""
        if re.search(r"\w+\((?!ctx, \d+u?\))", re.sub(r"\b(?:frame\.at|float_of|bits_of|signed_of|static_cast<\w+>)\(", "(", value)):
            return False
        for name in set(re.findall(r"(?<![\w.])[a-z_]\w*\b(?!\s*[(<])", re.sub(r"0x[0-9A-Fa-f]+u?|\b\d[\w.]*|static_cast<\w+>|argument\(ctx, \d+u?\)", " ", value))):
            declared = [n for n in walk(self.root) if n.kind == "plain" and
                        re.match(rf"(?:const |constexpr )(?:u32|s32|float|u64|GuestResult) (?:[^;(]*?, )?{name} = ", self.text[n.start:n.end])]
            if len(declared) != 1 or not declared[0].parent.start < at < declared[0].parent.end or declared[0].end > at:
                return False
        return True

    # -- the result

    def _result_events(self, kind: str) -> Callable[[Node, int, int], list[Event]]:
        """What sets the result register of a kind of function."""
        def events(node: Node, start: int, end: int) -> list[Event]:
            head = (start, end) != (node.start, node.end)
            text = self.text[start:end]
            given = re.match(r"(give|give_pair|give_float)\(ctx, ", text)
            if given and not head:
                inside = arguments(self.body[start + given.end():closing(self.text, start + given.end(1))])
                if given[1] == _GIVES[kind] or (given[1], kind) == ("give_pair", "Word"):
                    value = f"pair({inside[0]}, {inside[1]})" if kind == "DoubleWord" else inside[0]
                    source = Source("result", start, value, "give")
                    return [*self._call_events(kind, node, start, end), (end, lambda state: replaced(state, source))]
                if {given[1], _GIVES[kind]} != {"give", "give_float"} and "Float" != kind:
                    return [(end, lambda state: replaced(state, Source("result", start, None, "lost")))]
            return self._call_events(kind, node, start, end)
        return events

    def _call_events(self, kind: str, node: Node, start: int, end: int) -> list[Event]:
        found: list[Event] = []
        lambdas = self.lambdas
        for name, begin, at, close in self._calls(start, end):
            if any(first < begin < last for _, first, last in lambdas):
                continue  # it runs when somebody calls the lambda
            source = self._call_source(kind, node, name, begin, at, close, (start, end) != (node.start, node.end))
            if source is not None:
                found.append((close, lambda state, source=source: replaced(state, source)))
        for name, first, last in lambdas:
            if self._calls(first, last):
                for match in re.compile(rf"(?<![\w.]){name}\(").finditer(self.text, start, end):
                    found.append((match.end(), lambda state, at=match.start(): replaced(state, Source("result", at, None, "lost"))))
        return found

    def _lambdas(self) -> list[tuple[str, int, int]]:
        """(name, start, end) of the bodies of the lambdas."""
        found = []
        for match in re.finditer(r"\bauto (\w+) = \[[^\]]*\]\s*(?:\([^)]*\))?[^{;]*\{", self.text):
            found.append((match[1], match.end() - 1, closing(self.text, match.end() - 1)))
        return found

    def _call_source(self, kind: str, node: Node, name: str, begin: int, at: int, close: int, head: bool) -> Source | None:
        lost = Source("result", begin, None, "lost")
        if name in _QUIET:
            return None
        if self.gives.get(name) == kind:
            target = None
        elif name not in _CALLS or name.endswith("_whole"):
            return lost
        else:
            target = _target(arguments(self.body[at:close])[0], self.table) if name not in _POINTERS else None
        if target == _DOES_NOTHING:
            return None
        if name in self.gives:
            pass
        elif target in self.table.signatures:
            result = KINDS[self.table.signatures[target].result]
            if result != kind and (result, kind) != ("DoubleWord", "Word"):
                return lost
        elif kind == "DoubleWord" and not self.whole:
            return lost
        alone = self.text[close + 1:node.end] == ";" and not head
        if alone and begin == node.start:
            return Source("result", begin, None, "tail" if name == "tail_call" else "call")
        named = re.fullmatch(r"(?:const )?(u32|float|u64) (\w+) = ", self.text[node.start:begin])
        if alone and named and named[1] == _TYPES[kind]:
            return Source("result", begin, named[2], "named")
        if named and named[1] == "float" and kind != "Float":
            return lost
        if alone and named and (named[1], kind) == ("u64", "Word"):  # the variable has both words, the result is the low one
            return Source("result", begin, f"static_cast<u32>({named[2]})", "named")
        if (kind == "Float") != (name == "call_float") and name not in self.gives and (kind == "Float" or target not in self.table.signatures):
            return lost
        return Source("result", begin, None, "nested") if name != "tail_call" else lost

    def _kept(self, source: Source, name: str, still: str = "", kind: str = "") -> list[tuple[int, int, str]]:
        """The edits that put the result of a statement in a variable that is there already. `still`: what goes on giving it."""
        node = self._statement(source.at)
        if source.how == "give":
            new = f"{name} = {source.value};" + (f" {still}(ctx, {name});" if still else "")
            return [(node.start, node.end, new if not still or node.parent.kind == "block" else f"{{ {new} }}")]
        if source.how == "named":
            return [(node.end, node.end, f" {name} = {source.value};")]
        if source.how == "nested":
            close = closing(self.text, self.text.index("(", source.at)) + 1
            form = self.text[source.at:self.text.index("(", source.at)]
            return [(source.at, source.at, f"({name} = "), (close, close, (self._float_of(kind or self.kind, form, source.at) or [(0, 0, "")])[0][2] + ")")]
        form = self.text[source.at:self.text.index("(", source.at)]
        return [(source.at, source.at + len(form), f"{name} = {'call_float' if (kind or self.kind) == 'Float' and form == 'call' else form}"),
                *self._float_of(kind or self.kind, form, source.at)]

    def _float_of(self, kind: str, form: str, at: int) -> list[tuple[int, int, str]]:
        """The edit that takes the float of a call through a pointer, which gives all its results at once."""
        close = closing(self.text, self.text.index("(", at)) + 1
        return [(close, close, ".f0")] if kind == "Float" and form in ("call_pointer", "call_virtual") else []

    def _statement(self, at: int) -> Node:
        return [n for n in walk(self.root) if n.kind in ("plain", "return") and n.start <= at < n.end or
                n.head[0] <= at < n.head[1]][-1]

    def held_results(self, read_as: str = "given", kind: str = "Word") -> None:
        """`given(ctx)`, the result of the last call: its variable, or a new one."""
        type_, zero = ("u32", "0u") if kind == "Word" else ("float", "0.0f")
        while True:
            reads: dict[int, set[Source]] = {}

            def events(node: Node, start: int, end: int, reads: dict = reads) -> list[Event]:
                found = self._result_events(kind)(node, start, end)
                for match in re.compile(rf"(?<!\w){read_as}\(ctx\)").finditer(self.text, start, end):
                    def read(state: State, at: int = match.start()) -> State:
                        reads.setdefault(at, set()).update(state)
                        return state
                    found.append((match.start(), read))
                return found

            Flow(self.text, self.root, events, frozenset({Source("result", -1, None, "lost")}))
            if not reads:
                return
            at, sources = min(reads.items())
            length = len(f"{read_as}(ctx)")
            if any(s.how in ("lost", "tail") for s in sources):
                raise Left("reads a result that no statement holds")
            only = next(iter(sources)) if len(sources) == 1 else None
            if only is not None and only.how in ("give", "named") and self._holds(only.value, at) and not self._changed(only.value, only.at, at):
                self.change([(at, at + length, only.value if re.fullmatch(r"\w+", only.value) else f"({only.value})")])
                continue
            name = next(n for n in ("answer", *(f"answer_{count}" for count in range(2, 99))) if not re.search(rf"\b{n}\b", self.text))
            same = [(m.start(), m.end(), name) for m in re.finditer(rf"(?<!\w){read_as}\(ctx\)", self.text) if reads.get(m.start()) == sources]
            node = self._statement(only.at) if only is not None else None
            if only is not None and only.how == "call" and in_block(node) and all(node.parent.start < s[0] < node.parent.end for s in same):
                call = self.text[only.at:self.text.index("(", only.at)]
                self.change([*same, (only.at, only.at + len(call), f"const {type_} {name} = {'call_float' if kind == 'Float' and call == 'call' else call}"),
                             *self._float_of(kind, call, only.at)])
            else:
                self.change([*same, (1, 1, f"\n    {type_} {name} = {zero};"), *(edit for s in sources for edit in self._kept(s, name, _GIVES[kind], kind))])

    def high_words(self) -> None:
        """`given_high(ctx)`, the high word of a result of 64 bits: the call gives both to a variable."""
        while "given_high(ctx)" in self.text:
            reads: dict[int, tuple[str, set[Source]]] = {}

            def events(node: Node, start: int, end: int, reads: dict = reads) -> list[Event]:
                found = self._result_events("DoubleWord")(node, start, end)
                for match in re.compile(r"(?<!\w)(given|given_high)\(ctx\)").finditer(self.text, start, end):
                    def read(state: State, at: int = match.start(), what: str = match[1]) -> State:
                        reads.setdefault(at, (what, set()))[1].update(state)
                        return state
                    found.append((match.start(), read))
                return found

            self.whole = True
            Flow(self.text, self.root, events, frozenset({Source("result", -1, None, "lost")}))
            self.whole = False
            sources = next((sources for what, sources in reads.values() if what == "given_high"), set())
            only = next(iter(sources)) if len(sources) == 1 else None
            if only is None or only.how not in ("call", "nested") or not re.compile(r"call(?:_pointer|_virtual)?\(").match(self.text, only.at):
                raise Left("reads the high word of a result that no statement holds")
            form = self.text[only.at:self.text.index("(", only.at)]
            opening = only.at + len(form)
            pointer = form in _POINTERS or _target(arguments(self.body[self.text.index("ctx, ", opening) + 5:closing(self.text, opening)])[0], self.table) not in self.table.signatures
            name = next(n for n in ("both", *(f"both_{count}" for count in range(2, 99))) if not re.search(rf"\b{n}\b", self.text))
            low, high = (f"{name}.v0", f"{name}.v1") if pointer else (f"static_cast<u32>({name})", f"static_cast<u32>({name} >> 32)")
            type_, new = ("GuestResult", f"{form}_whole") if pointer else ("u64", "call_wide")
            edits = [(at, at + len(f"{what}(ctx)"), high if what == "given_high" else low)
                     for at, (what, found) in reads.items() if found == sources]
            node = self._statement(only.at)
            inside = in_block(node) and all(node.parent.start < at < node.parent.end for at, _, _ in edits)
            named = re.fullmatch(r"(const )?u32 (\w+) = ", self.text[node.start:only.at])
            alone = self.text[closing(self.text, opening) + 1:node.end] == ";"
            indent = " " * (node.start - self.text.rfind("\n", 0, node.start) - 1)
            if inside and only.how == "call":
                edits.append((only.at, opening, f"const {type_} {name} = {new}"))
            elif inside and named and alone:
                edits += [(node.start, opening, f"const {type_} {name} = {new}"), (node.end, node.end, f"\n{indent}{named[0]}{low};")]
            else:
                close = closing(self.text, opening) + 1
                edits += [(1, 1, f"\n    GuestResult {name}{{}};" if pointer else f"\n    u64 {name} = 0u;"),
                          (only.at, opening, f"{'(' if pointer else 'static_cast<u32>('}{name} = {new}" if only.how == "nested" else f"{name} = {new}"),
                          (close, close, (").v0" if pointer else ")") if only.how == "nested" else "")]
            self.change(edits)

    def _next_call(self, node: Node) -> Node | None:
        """The statement with the next call after this one, on the way out of the blocks and the branches it is in."""
        while node.parent is not None:
            if node.parent.kind == "block":
                for later in node.parent.children[node.parent.children.index(node) + 1:]:
                    text = self.text[later.start:later.end]
                    if re.match(r"give(?:_pair)?\(", text) or any(m[1] not in _NO_CALLS for m in _ANY_CALL.finditer(text)):
                        return later
                    if later.kind in ("return", "break", "continue"):
                        return None
            elif node.parent.kind != "if":
                return None
            node = node.parent
        return None

    def before_last_calls(self) -> None:
        """`give(ctx, X);` at the end of a branch, when the function ends with a call through a pointer after it: what that one finds in v0."""
        edits = []
        for node in walk(self.root) if self.kind != "Void" else ():
            source = self.body[node.start:node.end]
            match = re.fullmatch(r"give\(ctx, (.*)\);", source, re.S) if node.kind == "plain" and node.parent.kind == "block" else None
            later = self._next_call(node) if match and _pure(match[1]) else None
            if later is None or later.parent is node.parent or not self.text.startswith("tail_call(ctx, ", later.start):
                continue
            if _target(arguments(self.body[later.start + len("tail_call(ctx, "):closing(self.text, later.start + len("tail_call"))])[0], self.table) is None:
                edits.append((node.start, node.end, f"low_word_before(rt, {match[1]});"))
        self.change(edits)

    def results(self) -> None:
        self.before_last_calls()
        if self.kind == "Void":
            edits = []
            for node in walk(self.root):
                source = self.body[node.start:node.end]
                if node.kind == "plain" and re.match(r"give(?:_pair|_float)?\(ctx, ", source):
                    edits.append((node.start, node.end, self._effects(node)))
                elif node.kind == "plain" and source.startswith("tail_call("):
                    edits.append((node.start, node.end, self._last_call(node)))
            self.change(edits)
            return
        flow = Flow(self.text, self.root, self._result_events(self.kind), frozenset({Source("result", -1, None, "unset")}))
        if "quiet_" in self.text and any(s.how == "unset" for _, state in flow.exits.values() for s in state):
            self.change([(m.start(), m.end(), "") for m in re.finditer(r"\bquiet_(?=call)", self.text)])  # the last call's result is all there is
            flow = Flow(self.text, self.root, self._result_events(self.kind), frozenset({Source("result", -1, None, "unset")}))
        self._check(flow)
        edits, variable = [], set()
        held = next(n for n in ("result", "returned", "given_back") if not re.search(rf"\b{n}\b", self.text))
        returned: set[Source] = set()
        ends: list[tuple[int, int, str]] = []
        for place, (node, state) in flow.exits.items():
            late = {s for s in state if s.how in ("named", "nested") or not self._leads_to(self._statement(s.at), node)}
            for s in state - late:
                statement = self._statement(s.at)
                edits.append((statement.start, statement.end, f"return {s.value};" if s.how == "give" else self._last_call(statement) if s.how == "tail"
                              else f"return {self.body[statement.start:statement.end]}"))
                returned.add(s)
            if not late:
                ends += [(node.start, node.end, "")] if node is not None else []
                continue
            only = next(iter(late)) if len(late) == 1 else None
            if only is not None and only.how in ("give", "named") and self._holds(only.value, place):
                value = only.value
                if only.how == "give":
                    returned.add(only)
                    edits.append((*self._span(only), self._nothing(self._statement(only.at))))
            else:
                value = held
                variable |= late
            ends.append((node.start, node.end, f"return {value};") if node is not None else (place, place, f"    return {value};\n"))
        if variable:
            if variable & returned or any(s.how == "tail" for s in variable):
                raise Left("a result that two ways out need in two forms")
            edits += [edit for s in variable for edit in self._kept(s, held)]
            edits.append((1, 1, {"Word": f"\n    u32 {held} = 0u;", "Float": f"\n    float {held} = 0.0f;", "DoubleWord": f"\n    u64 {held} = 0u;"}[self.kind]))
        touched = {start for start, end, _ in edits if end > start}
        for node in walk(self.root):  # what a later statement overwrites
            source = self.text[node.start:node.end]
            if node.kind == "plain" and node.start not in touched:
                if re.match(r"give(?:_pair|_float)?\(ctx, ", source):
                    edits.append((node.start, node.end, self._effects(node)))
                elif source.startswith("tail_call("):
                    raise Left("a last call that something follows")
        self.change(edits + ends)

    def _check(self, flow: Flow) -> None:
        for _, state in flow.exits.values():
            for source in state:
                if source.how == "unset":
                    raise Left("a way out where nothing sets the result")
                if source.how == "lost":
                    raise Left(f"a result that only the register holds after `{' '.join(self.body[source.at:].split())[:60]}`")

    @staticmethod
    def _nothing(node: Node) -> str:
        """What stays in the place of a statement: an if without braces needs a body."""
        return "" if node.parent is None or node.parent.kind == "block" else "{}"

    def _effects(self, node: Node) -> str:
        """`give(ctx, X);` without a result: what X does besides giving its value."""
        source = self.body[node.start:node.end]
        inside = [part for part in arguments(source[source.index(",") + 1:closing(masked(source), source.index("("))]) if not _pure(part)]
        calls = [" ".join(f"{part if re.match(r'(?:quiet_)?call|tail_call', part) else f'(void)({part})'};" for part in inside)]
        return (calls[0] if len(inside) < 2 or in_block(node) else f"{{ {calls[0]} }}") or self._nothing(node)

    def _span(self, source: Source) -> tuple[int, int]:
        node = self._statement(source.at)
        return node.start, node.end

    def _leads_to(self, node: Node, way_out: Node | None) -> bool:
        """Whether nothing runs between a statement and that way out (None: the end of the body)."""
        while node.parent is not None:
            parent = node.parent
            if parent.kind == "block":
                index = parent.children.index(node)
                if index + 1 < len(parent.children):
                    return way_out is parent.children[index + 1]
            elif parent.kind != "if":
                return False
            node = parent
        return way_out is None

    def _left_in_v0(self, node: Node) -> str | None:
        """X of a `give(ctx, X);` right before a last call through a pointer: what an empty callee gives back as its result."""
        if node.parent is None or node.parent.kind != "block":
            return None
        index = node.parent.children.index(node)
        found = index and re.fullmatch(r"give\(ctx, (.*)\);", self.body[node.parent.children[index - 1].start:node.parent.children[index - 1].end], re.S)
        return found[1] if found and _pure(found[1]) else None

    def _last_call(self, node: Node) -> str:
        """`tail_call(ctx, F, {..})` as the call at the end of the body, on the stack as the caller left it."""
        source = self.body[node.start:node.end]
        target = arguments(source[len("tail_call(ctx, "):closing(source, len("tail_call"))])[0]
        pointer = _target(target, self.table) is None
        before = self._left_in_v0(node) if pointer and self.kind != "Void" else None
        same = before is not None and " ".join(before.split()) == " ".join(target.split())
        form = "call_float" if self.kind == "Float" and not pointer else "call_pointer" if same else "call"
        call = source.replace("tail_call(ctx, ", f"{form}(rt, ctx, ", 1)
        if pointer and self.kind == "Float":
            call = call[:-1] + ".f0;"
        frames, scope = [], node.parent
        while scope is not None:
            if scope.kind == "block":
                frames += [m[1] for c in scope.children if c.start < node.start
                           for m in re.finditer(r"^GuestFrame (\w+)\(", self.text[c.start:c.end])]
            scope = scope.parent
        if len(frames) > 1:
            raise Left("a last call under two frames")
        if frames and re.search(rf"\b{frames[0]}\b", source):
            raise Left("a last call with arguments from the frame")
        call = call if self.kind == "Void" else f"return {call}"
        indent = " " * (node.start - self.text.rfind("\n", 0, node.start) - 1)
        index = node.parent.children.index(node) if before is not None else 0
        said = index > 1 and self.body[node.parent.children[index - 2].start:node.parent.children[index - 2].end] == f"low_word_before(rt, {before});"
        if before is not None and not same and not said:  # it has a statement before it, so it is in a block
            call = f"low_word_before(rt, {before});\n{indent}{call}"
        if not frames:
            return call
        if node.parent.kind == "block":
            return f"{frames[0]}.close();\n{indent}{call}"
        return f"{{ {frames[0]}.close(); {call} }}"

    # -- calls

    def expressions(self, text: str) -> str:
        """The calls of a text, the inner ones first."""
        done, at = [], 0
        while True:
            match = _CALL.search(text, at)
            if match is None:
                return "".join(done) + text[at:]
            end = closing(masked(text), match.end(1))
            taken = not (text[end + 1:end + 2] == ";" and _starts(masked(text[:match.start()])))
            member = text.startswith(".f0", end + 1)
            done.append(text[at:match.start()] + self.call(match[1], arguments(text[match.end():end]), taken and not member))
            at = end + 1

    def call(self, form: str, parts: list[str], used: bool) -> str:
        fixed = 2 if form.startswith("call_virtual") else 1
        address = _target(parts[0], self.table) if form not in _POINTERS else None
        if any(re.fullmatch(r"[a-z]\w*", part) for part in parts[fixed:]) and address not in self.table.signatures:  # a list of whoever calls this helper
            name = form.removesuffix("_whole") if form in _POINTERS else "call_address"
            end = "" if form.endswith("_whole") else ".f0" if form == "call_float" else ".v0" if used else ""
            return f"{name}(game, {', '.join(self.expressions(part) for part in parts)}){end}"
        lists = [[self.expressions(one) for one in _list(part)] for part in parts[fixed:]]
        ints, floats = [*lists, [], []][:2]
        signature = self.table.signatures.get(address)
        if signature is None and address is not None and address < _FIRST_STUB and any(known < address for known in self.table.signatures):
            raise Left(f"calls {address:08X}, which is the middle of a function: it may read registers that are no arguments")
        if signature is not None:
            for group, wanted, what in ((ints, signature.ints, "argument"), (floats, signature.floats, "float argument")):
                if not (signature.variadic and group is ints):
                    if any(not _pure(extra) or _CALLED.search(extra) for extra in group[wanted:]):
                        raise Left(f"an extra {what} of {address:08X} that does something")
                    del group[wanted:]
                if len(group) < wanted:
                    raise Left(f"passes {len(group)} {what}s to {address:08X}, which takes {wanted}")
        passed = ints + floats
        if any(_CALLED.search(one) for one in passed) and sum("(game" in one or "(rt" in one for one in passed) > 1:
            raise Left("a call among arguments that read memory")  # C++ leaves their order open
        if signature is None or form == "call_whole":
            where = ", ".join(self.expressions(part) for part in parts[:fixed])
            listed = "{" + ", ".join(ints) + "}" + (", {" + ", ".join(floats) + "}" if floats else "")
            if form == "call_wide":
                raise Left("a wide call through a pointer")
            name = form.removesuffix("_whole") if form in _POINTERS else "call_address"
            return f"{name}(game, {where}, {listed})" + ("" if form.endswith("_whole") else (".f0" if form == "call_float" else ".v0") if used or form == "call_float" else "")
        kind = KINDS[signature.result]
        if used:
            wants = {"call": ("Word", "DoubleWord"), "call_float": ("Float",), "call_wide": ("DoubleWord",)}[form]
            if kind not in wants and not (kind == self.kind == "Float" and form == "call"):
                raise Left(f"takes a result of {address:08X}, which returns {kind}")
        self.pages.add(f"{address >> 16:04X}")
        text = f"{self.table.names[address]}({', '.join(['game', *ints, *floats])})"
        return f"static_cast<u32>({text})" if used and form == "call" and kind == "DoubleWord" and self.kind != "DoubleWord" else text

    # -- parameters

    def _list_for_a_pointer(self, at: int) -> int | None:
        """Where the argument list around `at` ends, when it is one of a call to nobody knows whom."""
        begin = self._opening(at)
        call = self._opening(begin)
        name = re.search(r"(\w+)$", self.text[:call])
        if self.text[begin] != "{" or self.text[call] != "(" or not name or name[1] not in (*_CALLS, "call_address"):
            return None
        target = next(part for part in arguments(self.text[call + 1:closing(self.text, call)]) if part not in ("rt", "ctx", "game"))
        known = name[1] not in _POINTERS and _target(target, self.table) is not None
        return None if known else closing(self.text, begin)

    def _opening(self, at: int) -> int:
        """The bracket that is open at `at`."""
        depth = 0
        for index in range(at - 1, -1, -1):
            depth += (self.text[index] in ")}]") - (self.text[index] in "({[")
            if depth < 0:
                return index
        raise Left("a bracket that nothing opens")

    def leftovers(self) -> None:
        """An argument register that the function does not have, only passed on at the end of a list: whatever was there."""
        for reader, count in (("argument", self.signature.ints), ("float_argument", self.signature.floats)):
            for number in sorted({int(m[1]) for m in re.finditer(rf"(?<!\w){reader}\(ctx, (\d+)u?\)", self.text)}, reverse=True):
                if number < count:
                    continue
                self.change([(m.start(), m.end(), "") for m in re.finditer(rf", {reader}\(ctx, {number}u?\)(?=\}})", self.text)])
                edits = []
                for m in re.finditer(rf"[{{,] ?({reader}\(ctx, {number}u?\))(?=, )", self.text):
                    end = self._list_for_a_pointer(m.start(1))
                    # Nobody knows whether that callee reads it, so the register stays as it is. A callee that is known does not read it.
                    edits.append((m.start() + (self.text[m.start()] == "{"), end, "") if end else (*m.span(1), "0u" if reader == "argument" else "0.0f"))
                self.change(edits)
                named = re.search(rf"^ *(?:const )?(?:u32|float) (\w+) = {reader}\(ctx, {number}u?\);[^\n]*\n", self.text, re.MULTILINE)
                if named and len(re.findall(rf"\b{named[1]}\b", self.text)) == 1 + len(re.findall(rf", {named[1]}(?=\}})|\(void\){named[1]};", self.text)):
                    rest = [m for m in re.finditer(rf", {named[1]}(?=\}})|\(void\){named[1]};", self.text)]
                    self.change([(named.start(), named.end(), ""), *((m.start(), m.end(), "") for m in rest)])

    def parameters(self) -> None:
        """The arguments the body still reads get the names of the variables they went to."""
        self.leftovers()
        self.takes: list[tuple[str, str]] = []
        edits: list[tuple[int, int, str]] = []
        text = self.text
        for reader, count, letter, kind in (("argument", self.signature.ints, "a", "u32"), ("float_argument", self.signature.floats, "f", "float")):
            uses = list(re.finditer(rf"(?<!\w){reader}\(ctx, (\w+)\)", text))
            if any(not re.fullmatch(r"\d+u?", m[1]) for m in uses):
                raise Left("an argument with a computed number")
            for number in {int(m[1].rstrip("u")) for m in uses}:
                if number >= count:
                    raise Left(f"reads {reader} {number}, the table gives it {count}")
            for number in range(count):
                here = [m for m in uses if int(m[1].rstrip("u")) == number]
                name, type_ = "", kind
                for m in here:
                    whole = re.compile(rf"^    (const )?(u32|s32|float) (\w+) = (signed_of\(|static_cast<s32>\()?{reader}\(ctx, {number}u?\)(\))?;\n", re.MULTILINE)
                    match = whole.match(text, text.rfind("\n", 0, m.start()) + 1)
                    if match and bool(match[4]) == bool(match[5]) and (match[2] == "s32") == bool(match[4]) and (match[1] or len(here) == 1):
                        name, type_ = match[3], match[2]
                        edits.append((match.start(), match.end(), ""))
                        here = [other for other in here if other is not m]
                        break
                if here:
                    if not name:
                        name = f"{letter}{number}"
                        name = next(n for n in (name, f"{name}_given", f"{name}_passed") if not re.search(rf"\b{n}\b", text))
                    value = f"static_cast<u32>({name})" if type_ == "s32" else name
                    edits += [(m.start(), m.end(), value) for m in here]
                self.takes.append((type_, name))
        self.change(edits)

    # -- what is left over

    def tidy(self, text: str) -> str:
        """Drops the variables nobody reads any more, the empty lines and the empty branches."""
        text = re.sub(r"^[ \t]*const \w+ (\w+) = \1;[^\n]*\n", "", text, flags=re.MULTILINE)  # an inner name for the value of the same name outside
        while True:
            before = text
            text = re.sub(r"[ \t]+$", "", text, flags=re.MULTILINE)
            text = re.sub(r"\{\n(?:[ \t]*\n)+", "{\n", text)
            text = re.sub(r"\n(?:[ \t]*\n)+(?=[ \t]*\})", "\n", text)
            text = re.sub(r"\s*\belse \{\s*\}", "", text)
            for match in re.finditer(r"^ *if \(([^\n]*)\) \{\s*\}\n(?! *else)", text, flags=re.MULTILINE):
                if _pure(match[1]) and not re.search(r"\w+\(game[,)]", _without_reads(match[1])):
                    text = text[:match.start()] + text[match.end():]
                    break
            text = re.sub(r"\n    return;\n\}$", "\n}", text)
            clean = masked(text)
            for match in re.finditer(r"^( *)(?:const |constexpr )?(?:u32|s32|u64|float|bool) (\w+)(?: = ([^;]*))?;[^\n]*\n", clean, flags=re.MULTILINE):
                uses = re.findall(rf"\b{match[2]}\b", clean)
                sets = [m for m in re.finditer(rf"^( *)({match[2]}) = ([^;]*);[^\n]*\n", clean, re.MULTILINE) if m.start() > match.start()]
                kept = [_effect(m[3] or "") for m in (match, *sets)]
                if len(uses) == 1 + len(sets) and None not in kept:
                    for found, effect in reversed(list(zip((match, *sets), kept, strict=True))):
                        text = text[:found.start()] + (f"{found[1]}{effect};\n" if effect else "") + text[found.end():]
                    break
            if text == before:
                return text


_CALLED = re.compile(r"\bfunc_[0-9A-F]{8}\(|\bcall_\w+\(|\bcall\(")


def _effect(value: str) -> str | None:
    """What stays of an expression whose value nobody takes: nothing, or its call; None when it is more than that."""
    if _pure(value) and not re.search(r"\w+\(game[,)]", _without_reads(value)):
        return ""
    call = re.match(r"\w+(?=\(game[,)])", value)
    if call and _pure(re.sub(r"^\w+", "", value)):
        end = closing(value, call.end()) + 1
        return value[:end] if value[end:] in ("", ".v0", ".f0") else None
    return None


def _without_reads(text: str) -> str:
    return re.sub(r"\b(?:word|float_at|[us](?:8|16|32)_at|unaligned_word)\(game, ", "(", text)


def _apply(text: str, edits: Sequence[tuple[int, int, str]]) -> str:
    """The text with each span replaced. A line that an edit leaves empty goes."""
    for start, end, new in sorted(set(edits), key=lambda e: (e[0], e[1]), reverse=True):
        if new == "" and end > start:
            line, stop = text.rfind("\n", 0, start) + 1, text.find("\n", end)
            if not text[line:start].strip() and not text[end:stop].strip() and stop >= 0:
                start, end = line, stop + 1
        text = text[:start] + new + text[end:]
    return text


# ---- One file

@dataclass(frozen=True)
class Shared:
    """A helper that is the whole body of several functions."""
    name: str
    span: tuple[int, int]
    comment: str
    own: str  # its parameters after the context, ", u32 setter"
    body: str
    users: Mapping[int, str]  # function -> what it passes for them, ", 0x08B0F06Cu"


def shared_bodies(text: str, clean: str, unreadable: set[str]) -> list[Shared]:
    bodies = {int(m[1], 16): clean[m.end() - 1:closing(clean, m.end() - 1) + 1] for m in _HEAD.finditer(clean)}
    found = []
    for match in re.finditer(r"^(?:static |inline |\[\[maybe_unused\]\] )*void (\w+)\((?:psprecomp::)?Runtime &rt, (?:psprecomp::)?AllegrexContext &ctx([^)]*)\) \{", clean, re.MULTILINE):
        name = match[1]
        if name not in unreadable or name.startswith("func_"):
            continue
        whole = re.compile(rf"\{{\s*{name}\(rt, ctx((?:, [^;]*)?)\);\s*\}}")  # one statement, nothing after it
        users = {address: whole.fullmatch(body) for address, body in bodies.items() if re.search(rf"\b{name}\(", body)}
        if users and all(users.values()) and len(re.findall(rf"\b{name}\(", clean)) == len(users) + 1:
            start = _with_comment(text, match.start())
            end = closing(clean, match.end() - 1) + 1
            found.append(Shared(name, (start, end + len(re.match(r"\n*", text[end:])[0])), text[start:match.start()], match[2],
                                text[match.end() - 1:end], {address: user[1] for address, user in users.items()}))
    return found


def _with_comment(text: str, start: int) -> int:
    while start and text[start - 1] == "\n" and text.startswith("//", text.rfind("\n", 0, start - 1) + 1):
        start = text.rfind("\n", 0, start - 1) + 1
    return start


def convert_shared(shared: Shared, comments: Mapping[int, str], table: Table, unreadable: set[str]) -> tuple[str, list[Converted]]:
    """The helper with real parameters, and the functions that are it."""
    signatures = [table.signatures[address] for address in shared.users]
    results = {one.result for one in signatures if KINDS[one.result] != "Void"}
    if len(results) > 1:
        raise Left(f"the helper {shared.name} is the body of functions with different results")
    widest = dataclasses.replace(signatures[0], result=results.pop() if results else signatures[0].result,
                                 ints=max(one.ints for one in signatures), floats=max(one.floats for one in signatures))
    function = Function(min(shared.users), shared.comment, shared.body, dataclasses.replace(table, signatures={**table.signatures, min(shared.users): widest}),
                        unreadable - {shared.name})
    body = function.converted_body()
    ints, floats = function.takes[:widest.ints], function.takes[widest.ints:]
    taken = [(kind, name) for kind, name in function.takes if name]
    result = {"Void": "void", **_TYPES}[function.kind]
    helper = f"{shared.comment}static {result} {shared.name}(Game &game{''.join(f', {k} {n}' for k, n in taken)}{shared.own}) {body}\n"
    users = []
    for address, own in shared.users.items():
        signature = table.signatures[address]
        if any(name for _, name in ints[signature.ints:] + floats[signature.floats:]):
            raise Left(f"the helper {shared.name} reads an argument that {address:08X} does not have")
        own_ints, own_floats = list(ints[:signature.ints]), list(floats[:signature.floats])
        for number in {int(n) for n in re.findall(r"(?<!\w)argument\(ctx, (\d+)u?\)", own)}:
            if number >= signature.ints:
                raise Left(f"reads argument {number}, the table gives it {signature.ints}")
            own_ints[number] = (own_ints[number][0], own_ints[number][1] or f"a{number}")
            value = own_ints[number][1] if own_ints[number][0] == "u32" else f"static_cast<u32>({own_ints[number][1]})"
            own = re.sub(rf"(?<!\w)argument\(ctx, {number}u?\)", value, own)
        own = re.sub(r"(\b\w+\()rt\b(?!, ctx)", r"\1game", own)
        if re.search(r"\b(?:rt|ctx)\b", own):
            raise Left(f"passes{own[:60]} to {shared.name}")
        takes = "".join(f", {kind} {name}".rstrip() for kind, name in own_ints + own_floats)
        call = f"{shared.name}(game{''.join(f', {name}' for _, name in taken)}{own});"
        kind = KINDS[signature.result]
        text = (f"{comments[address]}GT_FUNCTION(0x{address:08X}u, {table.names[address]}, {kind}, (Game &game{takes})) {{\n"
                f"    {'' if kind == 'Void' else 'return '}{call}\n}}\n")
        users.append(Converted(address, text, frozenset(function.pages | {f"{address >> 16:04X}"})))
    return helper, users


def convert_file(text: str, table: Table, only: set[int] | None = None) -> tuple[str, list[int], dict[int, str]]:
    """(new text, the functions it converted, the ones it left -> why)."""
    clean = masked(text)
    unreadable = set()
    for match in _HELPER.finditer(clean):
        if not match[1].startswith("func_"):
            opening = clean.index("(", match.end(1))
            brace = clean.find("{", closing(clean, opening))
            body = clean[brace:closing(clean, brace) + 1] if brace >= 0 else ""
            if re.search(r"ctx\.(?!gpr\[2\] = |gpr\[3\] = |fpr\[0\] = )\w+|\b[GF]\[|\bargument\(|\bgiven\w*\(|tail_call|release\(\)", body):
                unreadable.add(match[1])
    done: list[Converted] = []
    left: dict[int, str] = {}
    cuts: list[tuple[int, int]] = []
    helpers: list[str] = []
    ready: dict[int, Converted] = {}
    refused: dict[int, str] = {}
    for shared in shared_bodies(text, clean, unreadable):
        registered = all(address in table.signatures and re.search(rf"^GT_DECOMP\(0x{address:08X}u, ", text, re.MULTILINE) for address in shared.users)
        if not registered or only is not None and not set(shared.users) <= only:
            continue
        comments = {int(m[1], 16): text[_with_comment(text, m.start()):m.start()] for m in _HEAD.finditer(clean)}
        try:
            helper, users = convert_shared(shared, comments, table, unreadable)
        except Left as reason:
            refused |= dict.fromkeys(shared.users, f"in {shared.name}: {reason}")
            continue
        helpers.append(helper)
        cuts.append(shared.span)
        ready |= {user.address: user for user in users}
    for match in _HEAD.finditer(clean):
        address = int(match[1], 16)
        line = re.search(rf"^GT_DECOMP\(0x{match[1]}u, [\w:]+, gt::ReturnKind::\w+\);\n", text, re.MULTILINE)
        if only is not None and address not in only:
            continue
        end = closing(clean, match.end() - 1) + 1
        try:
            if address not in table.signatures or line is None:
                raise Left("is registered in another way" if line is None else "is in no line of the table")
            if address in refused:
                raise Left(refused[address])
            start = _with_comment(text, match.start())
            done.append(ready[address] if address in ready else Function(address, text[start:match.start()], text[match.end() - 1:end], table, unreadable).convert())
        except Left as reason:
            left[address] = str(reason)
            continue
        cuts += [(start, end + len(re.match(r"\n*", text[end:])[0])), line.span()]
    if not done:
        return text, [], left
    for start, end in sorted(cuts, reverse=True):
        text = text[:start] + text[end:]
    return _placed(text, done, helpers), [one.address for one in done], left


_BLOCK = "namespace gt::game {\n\nusing namespace structured;\n"


def _placed(text: str, done: Sequence[Converted], helpers: Sequence[str] = ()) -> str:
    """The converted functions behind the namespace of the file, in gt::game, where their declarations are."""
    emptied = r"^namespace gt::game \{\nnamespace (\w+) \{\n(?:\s*using namespace [^\n]*\n|\s*namespace \{\s*\} // namespace\n)*\s*\} // namespace \1\n\} // namespace gt::game\n+"
    text = re.sub(emptied, "", text, flags=re.MULTILINE)
    inner = re.search(r"^namespace (\w+) \{\n", text, re.MULTILINE)
    uses = "".join(f"using namespace {m};\n" for m in dict.fromkeys(re.findall(r"^namespace (\w+) \{$", text, re.MULTILINE))) if inner else ""
    pages = sorted(set().union(*(one.pages for one in done)))
    include = "".join(f'#include "gt/functions/{page}.hpp"\n' for page in pages) + '#include "gt/game/typed.hpp"\n'
    have = set(re.findall(r'^#include "[^"]+"\n', text, re.MULTILINE))
    first = text.index('#include "')
    text = text[:first] + "".join(line for line in include.splitlines(True) if line not in have) + text[first:]
    bodies = "\n".join([*helpers, *(one.text for one in sorted(done, key=lambda one: one.address))])
    block = f"{_BLOCK}{uses}\n{bodies}\n}} // namespace gt::game\n"
    registrations = re.search(r"^(?:#define|GT_DECOMP)", text, re.MULTILINE)
    if registrations:
        return text[:registrations.start()] + block + "\n" + text[registrations.start():]
    return text.rstrip("\n") + "\n\n" + block


def load_table(signatures: Path = TABLE, symbols: Path = SYMBOLS, guest: Path = GUEST_SYMBOLS) -> Table:
    table = read_table(signatures)
    constants = re.findall(r"constexpr std::uint32_t (\w+) = 0x([0-9A-Fa-f]{8})u", guest.read_text())
    return Table(table, identifiers(symbols.read_text(), table), {name: int(address, 16) for name, address in constants})


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.direct_calls", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="+", type=Path)
    parser.add_argument("--only", help="runtime addresses, separated by commas, or @FILE with one per line")
    parser.add_argument("--dry-run", action="store_true", help="print, change nothing")
    parser.add_argument("--quiet", action="store_true", help="print the reasons counted instead of one line per function")
    args = parser.parse_args(argv)
    only = None
    if args.only:
        names = Path(args.only[1:]).read_text().split() if args.only.startswith("@") else args.only.split(",")
        only = {int(name, 16) for name in names}
    table = load_table()
    total, why = 0, Counter()
    for path in args.files:
        text, done, left = convert_file(path.read_text(), table, only)
        total += len(done)
        if done and not args.dry_run:
            path.write_text(text)
        for address, reason in left.items():
            why[re.sub(r"\b[0-9A-F]{8}\b|\d+", "N", reason)] += 1
            if not args.quiet:
                print(f"{path}: func_{address:08X} left: {reason}")
    for reason, count in why.most_common() if args.quiet else ():
        print(f"{count:6d}  {reason}")
    print(f"direct calls: {total} converted, {sum(why.values())} left")
    return 0


if __name__ == "__main__":
    sys.exit(main())
