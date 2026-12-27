from pathlib import Path

import pytest

from tools import types_header
from tools.types_header import declared, read_classes, structs

TABLE = """# a comment
class\tCar\t0x18
field\tCar\t0x0\t*Wheel\tspare
field\tCar\t0x4\tWheel[1]\twheels
field\tCar\t0x14\t*float\tcurve
class\tWheel\t0x10
field\tWheel\t0x0\tfloat\tload
field\tWheel\t0x4\t*Wheel[2]\tsides
field\tWheel\t0xc\tu8\tfC
parameter\t08940000\t0\tCar
"""


def test_a_struct_after_the_ones_inside_it():
    text = structs(read_classes(TABLE))
    assert text.index("GT_STRUCT(Wheel, 0x10) {") < text.index("GT_STRUCT(Car, 0x18) {")
    assert """GT_STRUCT(Wheel, 0x10) {
    GT_STRUCT_BEGIN(Wheel, 0x10)
    GT_MEMBER(float, load, 0x0);
    GT_MEMBER(Ptr<Wheel>[2], sides, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};
""" in text
    assert "GT_MEMBER(Ptr<Wheel>, spare, 0x0);" in text and "GT_MEMBER(Ptr<float>, curve, 0x14);" in text and "GT_MEMBER(Wheel[1], wheels, 0x4);" in text
    assert '#include "gt/types/declared.hpp"' in text and "namespace gt::game {" in text


def test_the_names_alone():
    text = declared(read_classes(TABLE))
    assert text.index("GT_STRUCT_DECLARE(Car);") < text.index("GT_STRUCT_DECLARE(Wheel);") and '#include "gt/memory.hpp"' in text and "GT_MEMBER" not in text


def test_a_struct_inside_itself_is_refused():
    with pytest.raises(ValueError, match="A is inside itself"):
        structs(read_classes("class\tA\t0x4\nfield\tA\t0x0\tB\tf0\nclass\tB\t0x4\nfield\tB\t0x0\tA\tf0\n"))


def test_the_command_writes_and_checks(tmp_path: Path, monkeypatch, capsys):
    monkeypatch.setattr(types_header, "ROOT", tmp_path)
    (tmp_path / "config").mkdir()
    (tmp_path / "config/types.tsv").write_text(TABLE)
    assert types_header.main(["--check"]) == 1 and "out of date" in capsys.readouterr().out
    assert types_header.main([]) == 0 and types_header.main(["--check"]) == 0
    header = tmp_path / "include/gt/types/car_physics.hpp"
    header.write_text(header.read_text() + "\n")
    assert types_header.main(["--check"]) == 1


def test_the_headers_of_this_repository_are_up_to_date():
    assert types_header.main(["--check"]) == 0
