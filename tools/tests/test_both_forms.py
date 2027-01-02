"""tools/both_forms.sh with a script in the place of the game: what it says when the list of the calls to the system is cut, and when the sound or a list
of commands of the graphics chip is another."""

import os
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

SCRIPT = Path(__file__).resolve().parents[1] / "both_forms.sh"

# Leaves twelve pictures, the sound of a channel and a list of ten calls cut at the limit, as host/main.cpp does.
GAME = """#!/usr/bin/env bash
while [ $# -gt 0 ]; do case $1 in --trace) trace=$2; shift ;; --trace-limit) limit=$2; shift ;; esac; shift; done
mkdir -p "$GT_FRAME_DUMP"; for i in $(seq 12); do echo "$i" > "$GT_FRAME_DUMP/$i"; done
for i in $(seq 0 9); do [ "$i" -lt "$limit" ] && echo "$i 0x08c7a898"; done > "$trace"
mkdir -p "$GT_AUDIO_DUMP"; echo "${SOUND:-the same}" > "$GT_AUDIO_DUMP/channel_0.wav"
[ -n "${NO_LISTS:-}" ] || for i in 0 1 2; do echo "$i vblank $((i + 7)) list 08900000 words 9 hash 000000000000000$i finished"; done > "$GT_LIST_LOG"
for i in 1 2 3; do [ -z "${GT_SCHED_LOG:-}" ] || echo "[sched] a -> b (1->2, delay) prio=32 t=$i"; done
echo "[pad] script done"; echo "Traced 10 import calls to $trace"
"""


@pytest.fixture
def tree(tmp_path: Path) -> Path:
    (tmp_path / "tools").mkdir()
    for script in (SCRIPT, SCRIPT.with_name("turns_compare.py")):
        shutil.copy(script, tmp_path / "tools")
    routes = tmp_path / "config" / "pad_routes"
    routes.mkdir(parents=True)
    (routes / "garage.pad").write_text("600:START,\n")
    for build in ("build", "build-plain"):
        (tmp_path / build).mkdir()
        game = tmp_path / build / "gt_native"
        game.write_text(GAME)
        game.chmod(0o755)
    (tmp_path / "build-plain" / "CMakeCache.txt").write_text("GT_PLAIN_MEMORY:BOOL=ON\n")
    # The memory limit of the real runs is not what is tested, and a machine without systemd has none.
    fake = tmp_path / "bin" / "systemd-run"
    fake.parent.mkdir()
    fake.write_text('#!/usr/bin/env bash\nwhile [ "$1" != -- ]; do shift; done; shift; exec "$@"\n')
    fake.chmod(0o755)
    return tmp_path


def compare(tree: Path, **more: str) -> subprocess.CompletedProcess[str]:
    env = {**os.environ, "PATH": f"{tree / 'bin'}:{os.environ['PATH']}", "GT_PYTHON": sys.executable, **more}
    return subprocess.run(["bash", str(tree / "tools" / "both_forms.sh"), "garage"], env=env, text=True, capture_output=True, timeout=60)


def test_the_whole_list_of_calls_is_compared(tree: Path) -> None:
    done = compare(tree)
    assert done.returncode == 0, done.stdout + done.stderr
    assert "13 files, 10 calls to the system and 3 lists of commands, the same" in done.stdout


def test_a_list_that_was_cut_is_not_the_same(tree: Path) -> None:
    done = compare(tree, GT_FORMS_CALLS="4")
    assert done.returncode == 1, done.stdout + done.stderr
    assert "only 4 of its 10 calls to the system were written" in done.stdout


def test_another_sound_is_not_the_same(tree: Path) -> None:
    plain = tree / "build-plain" / "gt_native"
    plain.write_text(plain.read_text().replace("the same", "another"))
    done = compare(tree)
    assert done.returncode == 1, done.stdout + done.stderr
    assert "0 differ between two runs of the checked form, 1 in the plain one" in done.stdout
    assert "audio/channel_0.wav" in done.stdout


def test_the_first_list_of_commands_that_differs_is_named(tree: Path) -> None:
    plain = tree / "build-plain" / "gt_native"
    plain.write_text(plain.read_text().replace("hash 000000000000000$i", "hash 000000000000000$((i > 0 ? 9 : 0))"))
    done = compare(tree)
    assert done.returncode == 1, done.stdout + done.stderr
    assert "the lists of commands: the first is list 1, of vblank 8 (2 of 3 differ)" in done.stdout


def test_the_lists_are_told_before_the_files(tree: Path) -> None:
    """Six lines are shown for each route: a wrong command also changes more than six pictures."""
    plain = tree / "build-plain" / "gt_native"
    plain.write_text(plain.read_text().replace("hash 000000000000000$i", "hash 1").replace('echo "$i" > "$GT_FRAME_DUMP', 'echo "x" > "$GT_FRAME_DUMP'))
    done = compare(tree)
    assert "the lists of commands: the first is list 0, of vblank 7 (3 of 3 differ)" in done.stdout, done.stdout


def test_the_first_turn_of_a_thread_that_differs_is_told(tree: Path) -> None:
    plain = tree / "build-plain" / "gt_native"
    plain.write_text(plain.read_text().replace("prio=32 t=$i", "prio=32 t=$((i > 1 ? 9 : 1))"))
    done = compare(tree)
    assert done.returncode == 1, done.stdout + done.stderr
    assert "the turns of the threads: " in done.stdout and "t=9" in done.stdout


def test_a_list_too_many_is_not_the_same(tree: Path) -> None:
    plain = tree / "build-plain" / "gt_native"
    plain.write_text(plain.read_text().replace("for i in 0 1 2;", "for i in 0 1 2 3;"))
    done = compare(tree)
    assert done.returncode == 1, done.stdout + done.stderr
    assert "the lists of commands: 3 and 4" in done.stdout


def test_two_runs_without_lists_are_not_the_same(tree: Path) -> None:
    done = compare(tree, NO_LISTS="1")
    assert done.returncode == 1, done.stdout + done.stderr
    assert "the lists of commands: none was written" in done.stdout


@pytest.fixture
def card(tree: Path) -> Path:
    """The program with the graphics card, which writes what each picture gives to the card too."""
    for build in ("build", "build-plain"):
        game = tree / build / "gt_play"
        game.write_text(
            GAME
            + 'for i in 0 1 2; do echo "$i vblank $((i + 7)) draws 4 000000000000000$i"; done > "$GT_DRAW_LOG"\n'
            + 'cp "$PSPRECOMP_CONFIG" "$(dirname "$GT_DRAW_LOG")/settings"; echo "$SDL_VIDEODRIVER $GT_NO_MODS $GT_GPU_NO_DROP $GT_FRAMESKIP $LCS_GE_ASYNC" > "$(dirname "$GT_DRAW_LOG")/how"\n'
        )
        game.chmod(0o755)
    return tree


def test_what_the_graphics_card_gets_is_compared(card: Path) -> None:
    done = compare(card, GT_FORMS_PROGRAM="gt_play")
    assert done.returncode == 0, done.stdout + done.stderr
    assert "3 lists of commands and 3 pictures of the graphics card, the same" in done.stdout
    for run in ("first.garage", "plain.garage"):  # no window, no mods, and no picture left out because the machine is late; and drawn at once: a
        # texture that the game changes while another thread draws makes two runs different
        (folder,) = card.glob(f"build-plain/both-forms.*/{run}")
        assert (folder / "how").read_text().split() == ["offscreen", "1", "1", "0", "0"]
        assert "NativeGE=true" in (folder / "settings").read_text().splitlines()


def test_the_first_picture_that_differs_is_named(card: Path) -> None:
    plain = card / "build-plain" / "gt_play"
    plain.write_text(plain.read_text().replace("draws 4 000000000000000$i", "draws 4 000000000000000$((i > 0 ? 9 : 0))"))
    done = compare(card, GT_FORMS_PROGRAM="gt_play")
    assert done.returncode == 1, done.stdout + done.stderr
    assert "the pictures of the graphics card: the first is picture 1, of vblank 8 (2 of 3 differ)" in done.stdout


def test_two_runs_without_pictures_are_not_the_same(card: Path) -> None:
    for build in ("build", "build-plain"):
        game = card / build / "gt_play"
        game.write_text(game.read_text().replace("for i in 0 1 2; do echo \"$i vblank $((i + 7)) draws", "for i in; do echo \"$i vblank $((i + 7)) draws"))
    done = compare(card, GT_FORMS_PROGRAM="gt_play")
    assert done.returncode == 1, done.stdout + done.stderr
    assert "the pictures of the graphics card: none was written" in done.stdout


def test_two_builds_of_one_form_are_compared_only_when_asked(tree: Path) -> None:
    (tree / "build-plain" / "CMakeCache.txt").write_text("GT_PLAIN_MEMORY:BOOL=OFF\n")
    done = compare(tree)
    assert done.returncode == 2 and "is not the plain form" in done.stdout
    done = compare(tree, GT_FORMS_CHANGE="1")
    assert done.returncode == 0, done.stdout + done.stderr


def test_before_and_after_a_change_the_whole_memory_counts(tree: Path) -> None:
    """The checked form keeps the variables of its functions in the memory of the game: with two of them nothing is left out, not even the stacks."""
    (tree / "build-plain" / "CMakeCache.txt").write_text("GT_PLAIN_MEMORY:BOOL=OFF\n")
    for build in ("build", "build-plain"):
        game = tree / build / "gt_native"
        game.write_text(game.read_text() + f'mkdir -p "${{GT_RAM_DUMP%%:*}}"; echo {build} > "${{GT_RAM_DUMP%%:*}}/ram_1.bin"\n')
    done = compare(tree, GT_FORMS_CHANGE="1", GT_PYTHON="true")  # what leaves the stacks out would say that they are the same
    assert done.returncode == 1, done.stdout + done.stderr
    assert "ram/ram_1.bin" in done.stdout


def test_two_forms_are_not_a_change(tree: Path) -> None:
    done = compare(tree, GT_FORMS_CHANGE="1")
    assert done.returncode == 2 and "are not of the same form" in done.stdout


DIRECT = """grep -q Direct=true "$PSPRECOMP_CONFIG" && direct=1
[ -z "${direct:-}" ] || rm -f "$GT_LIST_LOG"
ram=${GT_RAM_DUMP%%:*}; mkdir -p "$ram"; : > "$ram/stacks_1.txt"
[ -z "${direct:-}" ] || echo "8800000 8800004" > "$ram/lists_1.txt"
{ printf "${direct:+DRAW}"; [ -n "${direct:-}" ] || printf LIST; printf "%s" "${direct:+$AFTER}${direct:-REST}"; } | sed "s/1$/REST/" | head -c 8 > "$ram/ram_1.bin"
"""


def test_the_same_program_with_lists_and_without(card: Path) -> None:
    """GT_FORMS_DIRECT=1: the second one draws without lists. There are none to compare, and their memory is left out: the rest is not."""
    (card / "build-plain" / "CMakeCache.txt").write_text("GT_PLAIN_MEMORY:BOOL=OFF\n")
    for build in ("build", "build-plain"):
        game = card / build / "gt_play"
        game.write_text(game.read_text() + DIRECT)
    same = {"GT_FORMS_PROGRAM": "gt_play", "GT_FORMS_CHANGE": "1", "GT_PYTHON": sys.executable, "PYTHONPATH": str(SCRIPT.parents[1])}
    done = compare(card, **same)
    assert done.returncode == 0, done.stdout + done.stderr
    done = compare(card, GT_FORMS_DIRECT="1", **same)
    assert done.returncode == 0, done.stdout + done.stderr
    assert "3 pictures of the graphics card, the same" in done.stdout
    done = compare(card, GT_FORMS_DIRECT="1", AFTER="x", **same)
    assert done.returncode == 1, done.stdout + done.stderr
    assert "ram/ram_1.bin: 1 words differ" in done.stdout


def test_without_lists_only_with_the_graphics_card(tree: Path) -> None:
    done = compare(tree, GT_FORMS_DIRECT="1")
    assert done.returncode == 2 and "gt_play" in done.stdout


@pytest.mark.parametrize(("route", "has"), [("garage", False), ("save_garage", True), ("perf_race", True)])
def test_the_routes_that_need_the_saved_game_have_it(tree: Path, route: str, has: bool) -> None:
    saved = tree / "game_files" / "UCES01245-GAMEDAT"
    saved.mkdir(parents=True)
    (saved / "PARAM.SFO").write_text("x")
    shutil.copy(tree / "config/pad_routes/garage.pad", tree / f"config/pad_routes/{route}.pad") if route != "garage" else None
    done = subprocess.run(["bash", str(tree / "tools" / "both_forms.sh"), route], env={**os.environ, "PATH": f"{tree / 'bin'}:{os.environ['PATH']}"},
                          text=True, capture_output=True, timeout=60)
    out = Path(done.stdout.split("logs and dumps: ")[1].splitlines()[0])
    assert (out / f"first.{route}" / "save" / "UCES01245-GAMEDAT" / "PARAM.SFO").is_file() is has


def test_a_program_of_another_processor_starts_through_its_runner(tree: Path) -> None:
    runner = tree / "bin" / "emulator"
    runner.write_text(f'#!/usr/bin/env bash\necho "$1 $2" >> "{tree}/started"\nexec "$@"\n')
    runner.chmod(0o755)
    done = compare(tree, GT_FORMS_RUNNER="emulator")
    assert done.returncode == 0, done.stdout + done.stderr
    assert (tree / "started").read_text().splitlines() == ["build-plain/gt_native --max-seconds"]


def test_a_runner_with_arguments(tree: Path) -> None:
    done = compare(tree, GT_FORMS_RUNNER="env SOUND=another")
    assert done.returncode == 1, done.stdout + done.stderr
    assert "audio/channel_0.wav" in done.stdout
