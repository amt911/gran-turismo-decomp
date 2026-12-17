from pathlib import Path

from tools.texture_pack_folder import main, move_into_folder

INI = """[options]
version = 1

[hashes]
00000000aaaaaaaa11111111 = crs/c006x/00000000aaaaaaaa11111111.png
00000000bbbbbbbb22222222 = 00000000cccccccc33333333.png

[hashranges]
"""


def pack(tmp_path: Path) -> Path:
    (tmp_path / "crs/c006x").mkdir(parents=True)
    (tmp_path / "crs/c006x/00000000aaaaaaaa11111111.png").write_bytes(b"course")
    (tmp_path / "00000000cccccccc33333333.png").write_bytes(b"paint")
    (tmp_path / "00000000dddddddd44444444.png").write_bytes(b"menu")
    (tmp_path / "vram").mkdir()
    (tmp_path / "vram/00000000eeeeeeee55555555.png").write_bytes(b"drawn")
    (tmp_path / "textures.ini").write_text(INI)
    return tmp_path


def test_root_pictures_move_and_every_name_follows(tmp_path):
    p = pack(tmp_path)
    assert move_into_folder(p, "garaje") == 2
    assert sorted(x.name for x in p.glob("*.png")) == []
    assert (p / "garaje/00000000cccccccc33333333.png").read_bytes() == b"paint"
    lines = (p / "textures.ini").read_text().splitlines()
    hashes = lines[lines.index("[hashes]") + 1:lines.index("[hashranges]")]
    assert "00000000aaaaaaaa11111111 = crs/c006x/00000000aaaaaaaa11111111.png" in hashes
    assert "00000000bbbbbbbb22222222 = garaje/00000000cccccccc33333333.png" in hashes
    assert "00000000cccccccc33333333 = garaje/00000000cccccccc33333333.png" in hashes
    assert "00000000dddddddd44444444 = garaje/00000000dddddddd44444444.png" in hashes
    assert (p / "vram/00000000eeeeeeee55555555.png").exists()


def test_a_second_run_changes_nothing(tmp_path):
    p = pack(tmp_path)
    move_into_folder(p, "garaje")
    before = (p / "textures.ini").read_text()
    assert move_into_folder(p, "garaje") == 0
    assert (p / "textures.ini").read_text() == before


def test_a_picture_already_in_the_folder_is_not_overwritten(tmp_path):
    p = pack(tmp_path)
    (p / "garaje").mkdir()
    (p / "garaje/00000000dddddddd44444444.png").write_bytes(b"retouched")
    move_into_folder(p, "garaje")
    assert (p / "garaje/00000000dddddddd44444444.png").read_bytes() == b"retouched"
    assert not (p / "00000000dddddddd44444444.png").exists()


def test_main(tmp_path, capsys):
    p = pack(tmp_path)
    assert main([str(p), "garaje"]) == 0
    assert "2 pictures" in capsys.readouterr().out
    assert main([str(tmp_path / "missing"), "garaje"]) == 2
