"""tools.texture_pack_dedupe: identical pictures of a texture dump become one PNG plus [hashes] aliases."""

from tools import texture_pack_dedupe as tpd

INI = "[options]\nversion = 1\n\n[hashes]\n\n[hashranges]\n"
A = "00000000aaaaaaaa00000001"
B = "00000000aaaaaaaa00000002"
C = "00000000bbbbbbbb00000003"


def pack(tmp_path, files):
    (tmp_path / "textures.ini").write_text(INI)
    for stem, content in files.items():
        (tmp_path / f"{stem}.png").write_bytes(content)
    return tmp_path


def test_identical_pictures_keep_one_file_and_alias_the_others(tmp_path):
    p = pack(tmp_path, {A: b"same", B: b"same", C: b"other"})
    assert tpd.dedupe(p) == (1, 1)  # one group, one alias
    assert sorted(f.name for f in p.glob("*.png")) == [f"{A}.png", f"{C}.png"]
    ini = (p / "textures.ini").read_text()
    assert f"{B} = {A}.png\n" in ini
    # the alias sits in the [hashes] section, before the next section
    assert ini.index("[hashes]") < ini.index(B) < ini.index("[hashranges]")


def test_a_second_run_changes_nothing(tmp_path):
    p = pack(tmp_path, {A: b"same", B: b"same"})
    tpd.dedupe(p)
    before = (p / "textures.ini").read_text()
    assert tpd.dedupe(p) == (0, 0)
    assert (p / "textures.ini").read_text() == before


def test_a_new_copy_of_an_aliased_picture_joins_its_group(tmp_path):
    p = pack(tmp_path, {A: b"same", B: b"same"})
    tpd.dedupe(p)
    d = "00000000aaaaaaaa00000004"
    (p / f"{d}.png").write_bytes(b"same")
    assert tpd.dedupe(p) == (1, 1)
    assert f"{d} = {A}.png\n" in (p / "textures.ini").read_text()
    assert not (p / f"{d}.png").exists()


def test_vram_pictures_are_left_alone(tmp_path):
    p = pack(tmp_path, {A: b"same"})
    (p / "vram").mkdir()
    (p / "vram" / f"{B}.png").write_bytes(b"same")
    assert tpd.dedupe(p) == (0, 0)
    assert (p / "vram" / f"{B}.png").exists()


def test_an_ini_without_a_hashes_section_gets_one(tmp_path):
    p = tmp_path
    (p / "textures.ini").write_text("[options]\nversion = 1\n")
    (p / f"{A}.png").write_bytes(b"same")
    (p / f"{B}.png").write_bytes(b"same")
    tpd.dedupe(p)
    ini = (p / "textures.ini").read_text()
    assert ini.index("[hashes]") < ini.index(f"{B} = {A}.png")


def test_main_reports(tmp_path, capsys):
    p = pack(tmp_path, {A: b"same", B: b"same", C: b"other"})
    assert tpd.main([str(p)]) == 0
    assert "1 duplicate" in capsys.readouterr().out


def test_main_refuses_a_folder_without_textures_ini(tmp_path, capsys):
    assert tpd.main([str(tmp_path)]) == 2
