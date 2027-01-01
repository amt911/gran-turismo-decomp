from pathlib import Path

from tools.slow_pictures import Run, main, read, slowest


def log(path: Path, gaps_ms: dict[int, float], last: int = 1000, usual_ms: float = 5.0, repeat: bool = False) -> Path:
    """A GT_FRAME_LOG with a picture at each even vblank; `gaps_ms`: how long those took."""
    now, lines = 0.0, ["S 1 2 3"]
    for vblank in range(0, last + 1, 2):
        now += gaps_ms.get(vblank, usual_ms) * 1000
        line = f"P {int(now)} {vblank} 0 1 1 0 900"
        lines += [line, line] if repeat else [line]
    path.write_text("\n".join(lines) + "\n")
    return path


def test_read_gives_the_time_of_each_picture(tmp_path: Path):
    run = read(log(tmp_path / "a", {500: 40.0}))
    assert run.took[500] == 40.0 and run.took[502] == 5.0 and run.last == 1000


def test_a_vblank_written_twice_counts_once(tmp_path: Path):
    run = read(log(tmp_path / "a", {500: 40.0}, repeat=True))
    assert run.took[500] == 40.0


def test_only_what_repeats_is_slow(tmp_path: Path):
    runs = [read(log(tmp_path / "a", {500: 40.0, 600: 90.0})), read(log(tmp_path / "b", {500: 50.0, 700: 80.0}))]
    assert slowest(runs, tail=1000)[:2] == [(500, 40.0), (1000, 5.0)]


def test_what_comes_before_the_race_is_left_out(tmp_path: Path):
    assert slowest([read(log(tmp_path / "a", {100: 40.0}))], tail=500)[0][1] == 5.0


def test_runs_that_did_not_get_as_far_are_compared_in_what_both_have():
    assert slowest([Run({10: 3.0, 20: 9.0}, 20), Run({10: 4.0}, 10)], tail=100) == [(10, 3.0)]


def test_main_says_which_picture_is_too_slow(tmp_path: Path, capsys):
    paths = [str(log(tmp_path / name, {500: 40.0})) for name in "ab"]
    assert main([*paths, "--limit", "20", "--tail", "1000"]) == 1
    assert "500" in capsys.readouterr().out
    assert main([*paths, "--limit", "45", "--tail", "1000"]) == 0


def test_a_run_that_ends_early_is_a_failure(tmp_path: Path, capsys):
    path = str(log(tmp_path / "a", {}))
    assert main([path, "--limit", "20", "--reaches", "1001"]) == 2
    assert "1000" in capsys.readouterr().out
    assert main([path, "--limit", "20", "--reaches", "1000"]) == 0


def test_an_empty_log_is_a_failure(tmp_path: Path, capsys):
    (tmp_path / "a").write_text("")
    assert main([str(tmp_path / "a")]) == 2
