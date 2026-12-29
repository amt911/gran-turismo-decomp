import shutil
import subprocess
from pathlib import Path

import pytest

from tools import types_header
from tools.types_header import declared, pages, places, read_classes, structs

TABLE = """# a comment
class\tCar\t0x18\t08940000
field\tCar\t0x0\t*Wheel\tspare
field\tCar\t0x4\tWheel[1]\twheels
field\tCar\t0x14\t*float\tcurve
class\tWheel\t0x10\t08950010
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


def test_the_names_of_structs_that_are_written_by_hand():
    table = TABLE + "parameter\t08950000\t0\trender::State\nresult\t08950000\trender::Light\nclass\tRim\t0x4\t08950020\nfield\tRim\t0x0\t*render::Light[2]\tf0\n"
    text = pages(table)["declared.hpp"]
    assert "namespace gt::render {\n\nGT_STRUCT_DECLARE(Light);\nGT_STRUCT_DECLARE(State);\n\n}  // namespace gt::render\n" in text and "render::State" not in text
    assert "gt::render" not in pages(TABLE)["declared.hpp"]


def test_one_header_per_64_kb_and_what_others_have_inside_in_a_shared_one():
    table = TABLE + "class\tRim\t0x4\t08950020\nfield\tRim\t0x0\t*Wheel\tf0\nclass\tVector3\t0xc\t00000000\nfield\tVector3\t0x0\tfloat\tx\n"
    text = pages(table)
    assert sorted(text) == ["0894.hpp", "0895.hpp", "declared.hpp", "shared.hpp"]
    assert "GT_STRUCT(Car," in text["0894.hpp"] and "GT_STRUCT(Rim," in text["0895.hpp"] and "GT_STRUCT(Wheel," in text["shared.hpp"] and "GT_STRUCT(Vector3," in text["shared.hpp"]
    assert '#include "gt/types/shared.hpp"' in text["0894.hpp"] and '#include "gt/types/declared.hpp"' in text["shared.hpp"]


def test_a_struct_inside_itself_is_refused():
    with pytest.raises(ValueError, match="A is inside itself"):
        structs(read_classes("class\tA\t0x4\t08940000\nfield\tA\t0x0\tB\tf0\nclass\tB\t0x4\t08940000\nfield\tB\t0x0\tA\tf0\n"))


def test_the_command_writes_and_checks(tmp_path: Path, monkeypatch, capsys):
    monkeypatch.setattr(types_header, "ROOT", tmp_path)
    (tmp_path / "config").mkdir()
    (tmp_path / "config/types.tsv").write_text(TABLE)
    assert types_header.main(["--check"]) == 1 and "out of date" in capsys.readouterr().out
    assert types_header.main([]) == 0 and types_header.main(["--check"]) == 0
    header = tmp_path / "include/gt/types/0894.hpp"
    header.write_text(header.read_text() + "\n")
    assert types_header.main(["--check"]) == 1
    assert types_header.main([]) == 0
    (header.parent / "car_physics.hpp").write_text("// from another version\n")
    assert types_header.main(["--check"]) == 1 and types_header.main([]) == 0
    assert not (header.parent / "car_physics.hpp").exists()


def test_the_headers_of_this_repository_are_up_to_date():
    assert types_header.main(["--check"]) == 0


def test_the_places_of_the_fields_are_said_to_the_compiler():
    text = places(TABLE)
    assert text.startswith("#define GT_PLAIN_MEMORY\n") and '#include "gt/types/0894.hpp"' in text
    assert "PLACE(Car, wheels, 0x4, 16);" in text and "PLACE(Car, spare, 0x0, 4);" in text and "PLACE(Wheel, sides, 0x4, 8);" in text and "PLACE(Wheel, fC, 0xc, 1);" in text
    assert "static_assert(sizeof(Car) == 0x18);" in text


def compiled(text: str, include: Path, tmp_path: Path) -> str:
    compiler = shutil.which("clang++")
    if compiler is None:
        pytest.skip("no clang++")
    (tmp_path / "places.cpp").write_text(text)
    root = types_header.ROOT
    run = subprocess.run([compiler, "-std=c++20", "-w", "-fsyntax-only", f"-I{include}", f"-I{root}/include", f"-I{root}/tools/src/lcs-recomp/include", str(tmp_path / "places.cpp")],
                         capture_output=True, text=True, check=False)
    return run.stderr


def test_a_field_in_another_place_does_not_compile(tmp_path: Path):
    out = tmp_path / "gt/types"
    out.mkdir(parents=True)
    for name, text in pages(TABLE).items():
        (out / name).write_text(text)
    assert compiled(places(TABLE), tmp_path, tmp_path) == ""
    assert "static assertion failed" in compiled(places(TABLE.replace("0xc\tu8\tfC", "0xd\tu8\tfC")), tmp_path, tmp_path)
    assert "static assertion failed" in compiled(places(TABLE.replace("0xc\tu8\tfC", "0xc\tu16\tfC")), tmp_path, tmp_path)


def test_every_field_of_this_repository_is_in_its_place_without_the_checks(tmp_path: Path):
    """The checked form gives each field its place; the plain one leaves that to the compiler, which could put it in another."""
    assert compiled(places((types_header.ROOT / types_header.TABLE).read_text()), types_header.ROOT / "include", tmp_path) == ""
