"""tools.equiv.table_rows: a row of a table macro becomes a function of its own."""
from __future__ import annotations

from pathlib import Path

import pytest

from tools.equiv.__main__ import _registration
from tools.equiv.table_rows import single_row

# The tables of src/core before their functions got real parameters, with two rows of each kind.
SRC = Path(__file__).resolve().parent / "data" / "table_rows"


def one(name: str, address: int) -> str:
    text = single_row(address, (SRC / name).read_text())
    assert text is not None
    return text


def first_row(name: str, macro: str) -> tuple[int, list[str]]:
    line = next(l for l in (SRC / name).read_text().splitlines() if l.startswith(f"{macro}(0x"))
    entry, *rest = line[len(macro) + 1:line.index(")")].split(", ")
    return int(entry.rstrip("u"), 16), rest


def test_a_thunk_row_continues_in_its_own_target():
    address, (target,) = first_row("thunks.cpp", "GT_DECOMP_THUNK")
    text = one("thunks.cpp", address)
    assert f"tail_call(ctx, static_cast<std::uint32_t>(({target})), {{}});" in text
    assert _registration(address, text) == ("jump_thunk", "gt::core", "Word")


@pytest.mark.parametrize("name, macro, function, fields", [
    ("accessors.cpp", "GT_DECOMP_FIELD", "field_getter", ["{0}", "0u"]),
    ("accessors.cpp", "GT_DECOMP_FORWARD", "member_forward", ["{0}", "{1}"]),
    ("forwarders.cpp", "GT_DECOMP_STORE_JUMP", "store_and_jump", ["{1}", "{0}"]),
    ("destructors.cpp", "GT_DECOMP_DESTROY", "destroy_then", ["{0}", "0u", "{1}", "{2}"]),
])
def test_a_row_of_a_struct_table_carries_its_constants_in_field_order(name, macro, function, fields):
    address, arguments = first_row(name, macro)
    text = one(name, address)
    row = next(l for l in text.splitlines() if "static const" in l and " row{" in l)
    values = [part.split(">(", 1)[1].rstrip(")").lstrip("(") for part in row[row.index("{") + 1:row.rindex("}")].split(", ")]
    assert values == [f.format(*arguments) for f in fields]
    assert _registration(address, text)[0] == function


def test_the_other_rows_and_the_table_are_gone():
    address, _ = first_row("thunks.cpp", "GT_DECOMP_THUNK")
    text = one("thunks.cpp", address)
    code = "\n".join(line.split("//")[0] for line in text.splitlines())
    registered = [line for line in code.splitlines() if line.startswith("GT_DECOMP")]
    assert len(registered) == 1 and "thunk_table" not in code and "Registrar {" not in code


def test_an_address_that_is_no_row_of_the_file():
    assert single_row(0x08B00001, (SRC / "thunks.cpp").read_text()) is None
    assert single_row(0x08B00000, "GT_DECOMP(0x08B00000u, gt::f, gt::ReturnKind::Word);\n") is None


def test_a_row_with_the_wrong_number_of_arguments_is_an_error():
    text = (SRC / "thunks.cpp").read_text() + "GT_DECOMP_THUNK(0x08B00000u);\n"
    with pytest.raises(ValueError, match="takes 2 arguments, not 1"):
        single_row(0x08B00000, text)
