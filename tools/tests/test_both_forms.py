"""tools/both_forms.sh with a script in the place of the game: what it says when the list of the calls to the system is cut, and when the sound is another."""

import os
import shutil
import subprocess
from pathlib import Path

import pytest

SCRIPT = Path(__file__).resolve().parents[1] / "both_forms.sh"

# Leaves twelve pictures, the sound of a channel and a list of ten calls cut at the limit, as host/main.cpp does.
GAME = """#!/usr/bin/env bash
while [ $# -gt 0 ]; do case $1 in --trace) trace=$2; shift ;; --trace-limit) limit=$2; shift ;; esac; shift; done
mkdir -p "$GT_FRAME_DUMP"; for i in $(seq 12); do echo "$i" > "$GT_FRAME_DUMP/$i"; done
for i in $(seq 0 9); do [ "$i" -lt "$limit" ] && echo "$i 0x08c7a898"; done > "$trace"
mkdir -p "$GT_AUDIO_DUMP"; echo "${SOUND:-the same}" > "$GT_AUDIO_DUMP/channel_0.wav"
echo "[pad] script done"; echo "Traced 10 import calls to $trace"
"""


@pytest.fixture
def tree(tmp_path: Path) -> Path:
    (tmp_path / "tools").mkdir()
    shutil.copy(SCRIPT, tmp_path / "tools")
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
    env = {**os.environ, "PATH": f"{tree / 'bin'}:{os.environ['PATH']}", **more}
    return subprocess.run(["bash", str(tree / "tools" / "both_forms.sh"), "garage"], env=env, text=True, capture_output=True, timeout=60)


def test_the_whole_list_of_calls_is_compared(tree: Path) -> None:
    done = compare(tree)
    assert done.returncode == 0, done.stdout + done.stderr
    assert "13 files and 10 calls to the system, the same" in done.stdout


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
