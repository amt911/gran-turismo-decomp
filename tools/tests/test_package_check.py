"""The package for players (tools/package_check.py), with small programs compiled here."""

import hashlib
import shutil
import subprocess

import pytest

from tools import package_check
from tools.package_check import check, check_game, check_names, main

SYSTEM = ["libc.so.6", "libm.so.6", "ld-linux-x86-64.so.2"]
needs_compiler = pytest.mark.skipif(not (shutil.which("cc") and shutil.which("objdump")), reason="no compiler")


def build(path, source, *options):
    path.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(["cc", "-x", "c", "-", "-o", str(path), *options], input=source, text=True, check=True)


@pytest.fixture
def package(tmp_path, monkeypatch):
    monkeypatch.setattr(package_check, "OLDEST_C_LIBRARY", (99, 0))
    folder = tmp_path / "package"
    build(folder / "lib/libours.so.1", "int ours(void) { return 1; }", "-shared", "-fPIC", "-Wl,-soname,libours.so.1", "-Wl,-rpath,$ORIGIN")
    build(folder / "game", "int ours(void); int main(void) { return ours(); }", "-x", "none", str(folder / "lib/libours.so.1"), "-Wl,-rpath,$ORIGIN/lib")
    (folder / "settings.ini").write_text("[Display]\n")
    return folder


LIST = ["game", "settings.ini", "lib/*.so*", "?extra.txt"]


@needs_compiler
def test_a_good_package(package):
    assert check(package, LIST, SYSTEM, homes=()) == []


def test_names():
    assert check_names(["game", "notes.txt"], ["game", "settings.ini", "?extra.txt"]) == ["notes.txt: is not in the list of what a package has", "settings.ini: is missing"]


@needs_compiler
def test_a_library_left_out(package):
    (package / "lib/libours.so.1").unlink()
    assert "game: needs libours.so.1, which is neither inside nor of the system" in check(package, LIST, SYSTEM, homes=())


@needs_compiler
def test_a_program_that_looks_elsewhere(package):
    build(package / "game", "int ours(void); int main(void) { return ours(); }", "-x", "none", str(package / "lib/libours.so.1"), "-Wl,-rpath,/usr/local/lib")
    assert check(package, LIST, SYSTEM, homes=()) == ["game: looks for its libraries in ['/usr/local/lib'], not in $ORIGIN/lib"]


@needs_compiler
def test_a_c_library_that_is_too_new(package, monkeypatch):
    monkeypatch.setattr(package_check, "OLDEST_C_LIBRARY", (2, 1))
    assert any(line.startswith("game: needs the C library 2.") for line in check(package, LIST, SYSTEM, homes=()))


@needs_compiler
def test_a_path_of_the_builder_and_a_link_out(package, tmp_path):
    (package / "settings.ini").write_text("fonts=/home/somebody/fonts\n")
    (tmp_path / "out").write_text("x")
    (package / "extra.txt").symlink_to(tmp_path / "out")
    wrong = check(package, LIST, SYSTEM, homes=("/home/",))
    assert "settings.ini: names /home/… of the computer that built it" in wrong
    assert "extra.txt: points out of the package" in wrong


@pytest.mark.parametrize("data", [b"~PSP1234", b"\0PBP", b"\0PSF", b"CISO", b"\x7fELF\x01\x01" + bytes(12) + b"\x08\0", bytes(32769) + b"CD001"])
def test_files_of_the_game_by_how_they_start(data):
    assert len(check_game("x", data)) == 1


def test_files_of_the_game_by_their_hash(monkeypatch):
    monkeypatch.setitem(package_check.GAME_HASHES, hashlib.sha1(b"a game").hexdigest(), "the disc")
    assert check_game("x", b"a game") == ["x: is the disc"]
    assert check_game("x", b"\x7fELF\x02\x01" + bytes(12) + b"\x3e\0") == []


def test_command(tmp_path, capsys):
    assert main([str(tmp_path)]) == 1
    assert "turismo-pc: is missing" in capsys.readouterr().out
