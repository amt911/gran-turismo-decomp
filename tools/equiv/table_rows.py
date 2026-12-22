"""One row of a table macro (src/core/{accessors,thunks,forwarders,destructors}.cpp) as a function of its own.

Those files register hundreds of functions with one body, which looks its constants up in a table by ctx.pc
(`thunk_table().at(ctx.pc)`). The model checker needs neither the table nor the other rows: `single_row` gives the
file's text with the look-up replaced by the row's constants, no other registration, and a plain GT_DECOMP for the
address.
"""
from __future__ import annotations

import re

_DEFINE = re.compile(r"^#define\s+(\w+)\(([^)]*)\)((?:[^\n]*\\\n)*[^\n]*)\n", re.MULTILINE)
_TABLE = re.compile(r"^std::unordered_map<std::uint32_t, ([\w:]+)> &(\w+)\(\) \{\n.*?^\}\n", re.MULTILINE | re.DOTALL)
_REGISTRAR = re.compile(r"^struct (\w+Registrar) \{\n.*?^\};\n", re.MULTILINE | re.DOTALL)
_ROW = re.compile(r"^(GT_DECOMP_[A-Z_]+)\(\s*0x([0-9A-F]{8})u\s*(?:,([^\n]*))?\);[^\n]*\n", re.MULTILINE | re.IGNORECASE)


def _arguments(text: str) -> list[str]:
    """The top-level comma-separated parts of a macro call's or an initialiser's text."""
    parts, depth, start = [], 0, 0
    for i, c in enumerate(text):
        depth += (c in "({") - (c in ")}")
        if c == "," and depth == 0:
            parts.append(text[start:i].strip())
            start = i + 1
    return [*parts, text[start:].strip()]


def _expand(name: str, arguments: list[str], macros: dict[str, tuple[list[str], str]]) -> str:
    """The text of a macro call, expanded until no macro of the file is left at its start."""
    parameters, body = macros[name]
    if len(parameters) != len(arguments):
        raise ValueError(f"{name} takes {len(parameters)} arguments, not {len(arguments)}")
    values = dict(zip(parameters, arguments))
    text = re.sub(r"\b\w+\b", lambda m: values.get(m[0], m[0]), body.replace("\\\n", " ")).strip()
    inner = re.fullmatch(r"(\w+)\((.*)\)", text, re.DOTALL)
    return _expand(inner[1], _arguments(inner[2]), macros) if inner and inner[1] in macros else text


def single_row(address: int, text: str) -> str | None:
    """The file's text with only `address` registered and its constants in place of the table, or None when `address`
    is not a row of a table macro of this file."""
    row = next((m for m in _ROW.finditer(text) if int(m[2], 16) == address), None)
    table = _TABLE.search(text)
    macros = {m[1]: ([p.strip() for p in m[2].split(",")], m[3]) for m in _DEFINE.finditer(text)}
    if row is None or table is None or row[1] not in macros:
        return None
    expanded = _expand(row[1], [f"0x{address:08X}u", *(_arguments(row[3]) if row[3] else [])], macros)
    parts = re.fullmatch(r"static const [\w:]+Registrar .*?\)\{(.*)\};\s*(GT_DECOMP\(.*\))", expanded, re.DOTALL)
    if parts is None:
        return None
    constants = _arguments(parts[1])[1:]  # without the entry
    if len(constants) == 1 and constants[0].startswith("{"):
        constants = _arguments(constants[0][1:-1])
    lookup = f"{table[2]}().at(ctx.pc)"
    if lookup not in text:
        return None
    kind = table[1]
    value = f"static_cast<{kind}>({constants[0]})" if kind.startswith("std::") else f"equiv_row_{table[2]}()"
    out = text
    if not kind.startswith("std::"):
        fields = re.search(rf"^struct {kind} \{{\n(.*?)^\}};\n", text, re.MULTILINE | re.DOTALL)
        types = re.findall(r"^\s+([\w:]+) \w+;", fields[1], re.MULTILINE) if fields else []
        if len(types) != len(constants):
            return None
        initialiser = ", ".join(f"static_cast<{t}>({c})" for t, c in zip(types, constants))
        row_function = f"const {kind} &equiv_row_{table[2]}() {{\n    static const {kind} row{{{initialiser}}};\n    return row;\n}}\n"
    else:
        row_function = ""
    out = _ROW.sub("", out)
    out = _TABLE.sub(lambda _: row_function, out)
    out = _REGISTRAR.sub("", out)
    return out.replace(lookup, value) + f"\n{parts[2]};\n"
