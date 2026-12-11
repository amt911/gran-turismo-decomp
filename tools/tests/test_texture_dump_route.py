"""tools.texture_dump_route: the pad route that opens every car of the garage for GT_TEXTURE_DUMP."""

import pytest

from tools import texture_dump_route as tdr

MAKERS = """\
# comment
AC Cars 1
Acura 3

Alfa Romeo 2
"""


def test_read_makers_skips_comments_and_blank_lines():
    assert tdr.read_makers(MAKERS) == [("AC Cars", 1), ("Acura", 3), ("Alfa Romeo", 2)]


def test_read_makers_refuses_a_line_without_a_count():
    with pytest.raises(ValueError, match="line 2"):
        tdr.read_makers("AC Cars 1\nAcura\n")


def test_read_makers_refuses_a_maker_without_cars():
    with pytest.raises(ValueError, match="no cars"):
        tdr.read_makers("AC Cars 0\n")


def buttons(events):
    return [button for _, button in events]


def test_every_car_is_opened_once_column_by_column():
    t = tdr.Timing(view=100, back=15, move=20, folder=50)
    events = tdr.events([("A", 5)], t)
    # five cars or more: two rows. Open the folder; columns 1 and 2: top car, DOWN, bottom car, UP, RIGHT;
    # column 3: top car only; back to the grid
    column = ["CROSS", "CIRCLE", "DOWN", "CROSS", "CIRCLE", "UP", "RIGHT"]
    assert buttons(events) == ["CROSS"] + column * 2 + ["CROSS", "CIRCLE", "CIRCLE"]
    assert buttons(events).count("CROSS") == 1 + 5


def test_up_to_four_cars_sit_in_one_row():
    # measured 2026-12-11: folders of 1-4 cars have one row (UP from it reaches the folder's header); 5, 7, 8 have two
    t = tdr.Timing(view=100, back=15, move=20, folder=50)
    events = tdr.events([("A", 3)], t)
    assert buttons(events) == ["CROSS", "CROSS", "CIRCLE", "RIGHT", "CROSS", "CIRCLE", "RIGHT", "CROSS", "CIRCLE",
                               "CIRCLE"]
    assert "UP" not in buttons(events) and "DOWN" not in buttons(events)


def test_times_follow_the_timing_and_only_grow():
    t = tdr.Timing(view=100, back=15, move=20, folder=50)
    events = tdr.events([("A", 1)], t, start=500)
    assert events == [(500, "CROSS"), (550, "CROSS"), (650, "CIRCLE"), (665, "CIRCLE")]


def test_makers_are_walked_column_by_column_in_the_grid():
    t = tdr.Timing(view=100, back=15, move=20, folder=50)
    events = tdr.events([("A", 1), ("B", 1), ("C", 1)], t)
    names = buttons(events)
    # A (top) -> DOWN -> B (bottom) -> UP, RIGHT -> C (top of the next column); no move after the last maker
    assert names == ["CROSS", "CROSS", "CIRCLE", "CIRCLE", "DOWN",
                     "CROSS", "CROSS", "CIRCLE", "CIRCLE", "UP", "RIGHT",
                     "CROSS", "CROSS", "CIRCLE", "CIRCLE"]
    times = [time for time, _ in events]
    assert times == sorted(times) and len(set(times)) == len(times)


def test_route_starts_at_the_garage_and_holds_each_press():
    text = tdr.route([("A", 1)], tdr.Timing(view=100, back=15, move=20, folder=50))
    lines = [line for line in text.splitlines() if line and not line.startswith("#")]
    assert lines[:3] == tdr.PREFIX
    assert lines[3] == "WAIT:seek=0x1cd6db80,684:CROSS:12,734:CROSS:12,834:CIRCLE:12,849:CIRCLE:12"


def test_presses_are_far_enough_apart_for_the_hold():
    with pytest.raises(ValueError, match="hold"):
        tdr.Timing(view=100, back=15, move=5, folder=50)


def test_main_writes_the_route(tmp_path, capsys):
    makers = tmp_path / "makers.txt"
    makers.write_text("A 2\n")
    out = tmp_path / "garage.pad"
    assert tdr.main(["--makers", str(makers), "--out", str(out), "--view", "120"]) == 0
    assert "WAIT:seek=0x1cd6db80" in out.read_text()
    assert "2 cars of 1 makers" in capsys.readouterr().out


def test_car_views_lists_when_each_car_is_on_screen():
    t = tdr.Timing(view=100, back=15, move=20, folder=50)
    events = tdr.events([("A", 2)], t, start=0)
    # folder at 0, first car CROSS at 50 (view until 150), DOWN at 165, second car CROSS at 185
    assert tdr.car_views(events) == [(50, 150), (185, 285)]


def ppm(path, right_band):
    """A 480x272 frame whose right edge (x >= 440) has the grey level `right_band` and the rest 200."""
    row = bytes([200] * 3 * 440 + [right_band] * 3 * 40)
    path.write_bytes(b"P6\n480 272\n255\n" + row * 272)


def test_a_car_view_is_told_from_a_folder_by_its_dark_right_edge(tmp_path):
    ppm(tmp_path / "car.ppm", 5)
    ppm(tmp_path / "folder.ppm", 90)
    assert tdr.is_car_view(tmp_path / "car.ppm")
    assert not tdr.is_car_view(tmp_path / "folder.ppm")


def write_run(tmp_path, makers, timing, garage_at, dark):
    """A run directory as tools/pad_route.sh leaves it: run.log with the garage WAIT, frames every 30 vblanks; the
    frames of the car views listed in `dark` show a car view, all others a folder."""
    route = tmp_path / "run.pad"
    route.write_text(tdr.route(makers, timing))
    (tmp_path / "run.log").write_text(f"[pad] WAIT seek=483842944 satisfied at vblank {garage_at} (waited 1)\n")
    frames = tmp_path / "frames"
    frames.mkdir()
    views = tdr.car_views(tdr.events(makers, timing))
    needed = {(garage_at + end - 20) // 30: index in dark for index, (_, end) in enumerate(views)}
    for number in range(1, max(needed) + 2):
        ppm(frames / f"frame_{number:06d}.ppm", 5 if needed.get(number) else 90)
    return route


def test_check_passes_when_every_car_view_is_on_screen(tmp_path, capsys):
    timing = tdr.Timing()
    route = write_run(tmp_path, [("A", 2), ("B", 1)], timing, 6622, dark={0, 1, 2})
    assert tdr.main(["--check", str(tmp_path), "--route", str(route)]) == 0
    assert "3 of 3 car views on screen" in capsys.readouterr().out


def test_check_fails_and_names_the_first_car_out_of_step(tmp_path, capsys):
    timing = tdr.Timing()
    route = write_run(tmp_path, [("A", 2), ("B", 1)], timing, 6622, dark={0})
    assert tdr.main(["--check", str(tmp_path), "--route", str(route)]) == 1
    assert "first out of step: car view 2" in capsys.readouterr().out


def test_check_fails_without_the_garage_wait(tmp_path, capsys):
    route = tmp_path / "run.pad"
    route.write_text(tdr.route([("A", 1)], tdr.Timing()))
    (tmp_path / "run.log").write_text("nothing\n")
    assert tdr.main(["--check", str(tmp_path), "--route", str(route)]) == 1
    assert "never reached the garage" in capsys.readouterr().out


def test_main_limits_the_makers_for_a_trial(tmp_path):
    makers = tmp_path / "makers.txt"
    makers.write_text("A 2\nB 1\nC 1\n")
    out = tmp_path / "garage.pad"
    tdr.main(["--makers", str(makers), "--out", str(out), "--to", "1"])
    walk = out.read_text().splitlines()[-1]
    assert walk.count("CROSS") == 1 + 2


def test_a_run_from_a_later_maker_first_walks_the_grid_to_it():
    t = tdr.Timing(view=100, back=15, move=20, folder=50)
    makers = [("A", 1), ("B", 1), ("C", 1), ("D", 1)]
    # maker 3 is the bottom of the grid's second column: RIGHT once, DOWN once, then its folder
    events = tdr.events(makers, t, first=3)
    assert buttons(events) == ["RIGHT", "DOWN", "CROSS", "CROSS", "CIRCLE", "CIRCLE"]
    # maker 2 (top of the second column) is left with DOWN, as a top maker is
    assert buttons(tdr.events(makers, t, first=2, last=4))[:3] == ["RIGHT", "CROSS", "CROSS"]
    assert buttons(tdr.events(makers, t, first=2, last=4)).count("DOWN") == 1


def test_main_splits_the_tour_into_runs(tmp_path, capsys):
    makers = tmp_path / "makers.txt"
    makers.write_text("A 30\nB 30\nC 30\nD 5\n")
    out = tmp_path / "runs"
    assert tdr.main(["--makers", str(makers), "--out", str(out), "--cars-per-run", "50"]) == 0
    runs = sorted(out.glob("*.pad"))
    # a run takes whole makers until it holds at least 50 cars
    assert [run.name for run in runs] == ["run00_makers00-01.pad", "run01_makers02-03.pad"]
    assert "2 runs" in capsys.readouterr().out


def test_the_default_timing_waits_out_the_slow_transitions():
    # measured 2026-12-11: a car's model is read up to 140 vblanks after CROSS; leaving its view takes over 80
    timing = tdr.Timing()
    assert timing.view >= 200 and timing.back >= 120
