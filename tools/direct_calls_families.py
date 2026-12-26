"""The functions that src/core and src/game/adhoc make with a macro and a table (`GT_DECOMP_FIELD(0x08805618u, 0x18)`), as functions
of their own with real parameters: `return word(game, self + 0x18u);`. Used by tools.direct_calls_older on every file it is given.
"""

import re
from collections.abc import Iterator, Mapping
from dataclasses import dataclass

_SELF = "const u32 self = argument(ctx, 0);\n"
_INNER = _SELF + "const u32 inner = word(rt, self + $1);\n"
# What each macro stands for, in the vocabulary of include/gt/game/structured.hpp: $1, $2... are its arguments after the address.
BODIES: Mapping[str, str] = {
    "EMPTY": "",
    "ZERO": "give(ctx, 0u);",
    "CONST": "give(ctx, $1);",
    "GETTER": "give(ctx, word(rt, $1));",
    "THUNK": "tail_call(ctx, $1, {});",
    "FIELD": _SELF + "give(ctx, word(rt, self + $1));",
    "FIELD_PLUS": _SELF + "give(ctx, word(rt, self + $1) + $2);",
    "FORWARD": _SELF + "tail_call(ctx, $2, {word(rt, self + $1)});",
    "DEREF": _SELF + "give(ctx, word(rt, word(rt, self) + $1));",
    "DEREF_FLOAT": _SELF + "give_float(ctx, float_at(rt, word(rt, self + $1) + $2));",
    "PTR_MEMBER_ADDRESS": _SELF + "give(ctx, word(rt, self + $1) + $2);",
    "PTR_FIELD_GETTER": _INNER + "give(ctx, word(rt, inner + $2));",
    "PTR_BYTE_GETTER": _INNER + "give(ctx, u8_at(rt, inner + $2));",
    "PTR_SIGNED_BYTE_GETTER": _INNER + "give(ctx, static_cast<u32>(s8_at(rt, inner + $2)));",
    "PTR_FLOAT_GETTER": _INNER + "give_float(ctx, float_at(rt, inner + $2));",
    "PTR_SET_FIELD": _SELF + "const u32 value = argument(ctx, 1);\nconst u32 inner = word(rt, self + $1);\nput(rt, inner + $2, value);\ngive(ctx, word(rt, self + $1));",
    "PTR_SET_BYTE": _SELF + "const u32 value = argument(ctx, 1);\nconst u32 inner = word(rt, self + $1);\nput8(rt, inner + $2, value);\ngive(ctx, word(rt, self + $1));",
    "PTR_SET_FLOAT": _SELF + "const float value = float_argument(ctx, 0);\nconst u32 inner = word(rt, self + $1);\nput_float(rt, inner + $2, value);\ngive(ctx, word(rt, self + $1));",
    "SET_TWO_FIELDS": _SELF + "const u32 second = argument(ctx, 1);\nconst u32 first = argument(ctx, 2);\nput(rt, self + $1, first);\nput(rt, self + $2, second);",
    "MEMBER_ADDRESS": _SELF + "give(ctx, self + $1);",
    "SET_FIELD": _SELF + "const u32 value = argument(ctx, 1);\nput(rt, self + $1, value);",
    "BYTE_GETTER": _SELF + "give(ctx, u8_at(rt, self + $1));",
    "FLOAT_GETTER": _SELF + "give_float(ctx, float_at(rt, self + $1));",
    "CLEAR_FIELD": _SELF + "put(rt, self + $1, 0u);",
    "CLEAR_BYTE": _SELF + "put8(rt, self + $1, 0u);",
    "SET_BYTE": _SELF + "const u32 value = argument(ctx, 1);\nput8(rt, self + $1, value);",
    "RETURN_FIRST_ARG": "const u32 first = argument(ctx, 0);\ngive(ctx, first);",
    "RETURN_SECOND_ARG": "const u32 second = argument(ctx, 1);\ngive(ctx, second);",
    "RETURN_PAIR": "const u32 low = argument(ctx, 0);\nconst u32 high = argument(ctx, 1);\ngive_pair(ctx, low, high);",
    "CALL_RETURN": "GuestFrame frame(ctx, 0x10u);\ncall(rt, ctx, $1);",
    "CALL_RETURN_SELF": _SELF + "GuestFrame frame(ctx, 0x10u);\ncall(rt, ctx, $1, {self});\ngive(ctx, self);",
    "CALL_THEN": "u32 made = 0u;\n{\n    GuestFrame frame(ctx, 0x10u);\n    made = call(rt, ctx, $1);\n}\ntail_call(ctx, $2, {made});",
    "STORE_JUMP": _SELF + "put(rt, self, $1);\ntail_call(ctx, $2, {self});",
    "CONSTRUCT": _SELF + "GuestFrame frame(ctx, 0x10u);\ncall(rt, ctx, $1, {self});\nput(rt, self, $2);\ngive(ctx, $2);",
    "STRIDE_WALK": "u32 cursor = argument(ctx, 0);\nconst u32 last = argument(ctx, 1);\nwhile (cursor != last) cursor += $1;",
    "FREE_LIST_PUSH": "const u32 node = argument(ctx, 0);\nif (node != 0u) {\n    put(rt, node + $2, word(rt, $1));\n    put(rt, $1, node);\n}\ngive(ctx, word(rt, $1));",
    "TREE_CLEAR": "GuestFrame frame(ctx, 0x10u);\nconst u32 tree = call(rt, ctx, $1);\ncall(rt, ctx, $2, {tree, word(rt, tree + 8u)});\nconst u32 header = tree + 4u;\n"
                  "put(rt, tree + 0x10u, header);  // rightmost\nput(rt, tree + 0x14u, 0u);      // count\nput(rt, tree + 0xCu, header);   // leftmost\n"
                  "put(rt, tree + 8u, 0u);         // root\ngive(ctx, header);",
    "DESTROY": _SELF + "put(rt, self, $1);\n{\n    GuestFrame frame(ctx, 0x10u);\n    call(rt, ctx, $2, {self});\n}\ntail_call(ctx, $3, {self});",
    "DESTROY_MEMBER": _SELF + "put(rt, self, $1);\n{\n    GuestFrame frame(ctx, 0x10u);\n    call(rt, ctx, $3, {self + $2});\n}\ntail_call(ctx, $4, {self});",
    "MAKE": "const u32 out = argument(ctx, 0);\nGuestFrame frame(ctx, 0x20u);\nconst u32 object = call(rt, ctx, $3, {$1, $2});\ncall(rt, ctx, $4, {object});\n"
            "put(rt, frame.at(0u), object);\ncall(rt, ctx, $5, {out, frame.at(0u)});",
    "ASSIGN_MAKE": "const u32 out = argument(ctx, 0);\nGuestFrame frame(ctx, 0x20u);\nconst u32 made = frame.at(0u);\ncall(rt, ctx, $1, {made});\n"
                   "if (out != made) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, made)});\ncall(rt, ctx, 0x08A5B9ECu, {made});",
    "HOLDER_VIRTUAL": "const u32 holder = argument(ctx, 0);\nif (holder == 0u) return;\nconst u32 object = word(rt, holder);\nif (object == 0u) return;\n"
                      "tail_call(ctx, word(rt, word(rt, object) + $1), {object, holder});",
    "AS_CLASS": "const u32 out = argument(ctx, 0);\nconst u32 source = argument(ctx, 1);\ncall(rt, ctx, $1, {out, 0x08CF6ED8u});  // a holder that holds nothing\n"
                "tail_call(ctx, $2, {out, source});",
    "TRY_CAST": "const u32 out = argument(ctx, 0);\nconst u32 source = argument(ctx, 1);\nGuestFrame frame(ctx, 0x10u);\nconst u32 object = word(rt, source);\n"
                "give(ctx, 0u);\nif (object == 0u) return;\nconst u32 type = call(rt, ctx, $1);\nif (call(rt, ctx, 0x08A76F20u, {object, type}) == 0u) {\n    give(ctx, 0u);\n    return;\n}\n"
                "call(rt, ctx, 0x08A5BAD8u, {out, word(rt, source)});\ngive(ctx, 1u);",
    "CAST": "const u32 out = argument(ctx, 0);\nconst u32 source = argument(ctx, 1);\nconst u32 object = word(rt, source);\nif (object == 0u) {\n    call(rt, ctx, 0x08A5BAD8u, {out, 0u});\n"
            "    give(ctx, 1u);\n    return;\n}\nconst u32 type = call(rt, ctx, $1, {out, 0u});\nif (call(rt, ctx, 0x08A76F20u, {object, type}) != 0u) {\n"
            "    call(rt, ctx, 0x08A5BAD8u, {out, word(rt, source)});\n    give(ctx, 1u);\n    return;\n}\nGuestFrame frame(ctx, 0x30u);\nconst u32 made = frame.at(0u);\n"
            "call(rt, ctx, $2, {made, $3});\nu32 holds = 0u;\nconst u32 value = word(rt, made);\nif (value != 0u) {\n    call(rt, ctx, 0x08A5BAD8u, {out, value});\n    holds = 1u;\n}\n"
            "call(rt, ctx, 0x08A5B9ECu, {made});\ngive(ctx, holds);",
}
_USE = re.compile(r"^GT_DECOMP_(" + "|".join(sorted(BODIES, key=len, reverse=True)) + r")\((0x[0-9A-F]{8})u?((?:, [^;]*?)?)\);?[ \t]*(//[^\n]*)?\n", re.MULTILINE)


@dataclass(frozen=True)
class Made:
    address: int
    span: tuple[int, int]
    comment: str
    body: str


def _unsigned(value: str) -> str:
    """A number as the offsets are written: 0x18u."""
    number = re.fullmatch(r"(-?)(0x[0-9A-Fa-f]+|\d+)[uU]?", value)
    if not number:
        return value
    as_word = int(number[1] + "1") * int(number[2], 0) & 0xFFFFFFFF
    return f"{number[2]}u" if not number[1] else f"0x{as_word:X}u"


def made_functions(text: str) -> Iterator[Made]:
    for match in _USE.finditer(text):
        values = [_unsigned(one.strip()) for one in match[3].split(",")[1:]]
        if match[1] == "CAST":
            values[2] = "source" if values[2] == "true" else "type"
        body = re.sub(r"\$(\d)", lambda m, values=values: values[int(m[1]) - 1], BODIES[match[1]])
        body = body.replace(" + 0u)", ")").replace(" + 0x0u)", ")").replace("(rt, self + 0u,", "(rt, self,").replace("(rt, self + 0x0u,", "(rt, self,")
        inside = "".join(f"    {line}\n" for line in body.split("\n")) if body else ""
        yield Made(int(match[2], 16), match.span(), f"{match[4]}\n" if match[4] else "", f"{{\n{inside}}}")
