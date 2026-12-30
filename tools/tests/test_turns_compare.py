from pathlib import Path

import pytest

from tools.turns_compare import main, turns

LOG = """\
[boot] ready
[sched] user_main -> sound (276->277, thread-start) pc=0x08804220 prio=16 t=100
[pad] item 1
[sched] sound -> user_main (277->276, delay) pc=0x08C7A990 prio=32 t=250
[sched] user_main -> sound (276->277, semaphore 5) pc=0x08C7AA28 prio=16 t=300
"""


@pytest.fixture
def logs(tmp_path: Path):
    def write(*texts: str) -> list[str]:
        paths = [tmp_path / f"{i}.log" for i in range(len(texts))]
        for path, text in zip(paths, texts):
            path.write_text(text)
        return [str(path) for path in paths]
    return write


def test_a_turn_is_what_the_line_says_without_its_address(logs):
    assert turns(Path(logs(LOG)[0]))[0] == "user_main -> sound (276->277, thread-start) prio=16 t=100"
    assert len(turns(Path(logs(LOG)[0]))) == 3


def test_a_turn_written_into_the_line_of_another_message_counts(logs):
    assert len(turns(Path(logs(LOG.replace("item 1\n", "item 1"))[0]))) == 3


def test_equal_but_for_the_addresses(logs, capsys):
    assert main(logs(LOG, LOG.replace("08C7A990", "00000000").replace("item 1", "item 2"))) == 0
    assert "3 turns, all the same" in capsys.readouterr().out


def test_the_first_turn_that_is_not_the_same(logs, capsys):
    assert main(logs(LOG, LOG.replace("t=250", "t=251"))) == 1
    out = capsys.readouterr().out
    assert "turn 2 of 3 and 3" in out and "t=250" in out and "t=251" in out and "t=100" in out and "t=300" not in out


def test_another_name_or_order_of_threads_is_another_turn(logs):
    assert main(logs(LOG, LOG.replace("semaphore 5", "semaphore 6"))) == 1


def test_a_log_that_ends_before(logs, capsys):
    shorter = "\n".join(LOG.splitlines()[:-1]) + "\n"
    assert main(logs(LOG, shorter)) == 1
    assert "ends after 2" in capsys.readouterr().out
    assert main([*logs(LOG, shorter), "--shorter-by", "1"]) == 0


def test_a_run_that_was_cut_in_the_middle_of_a_line(logs):
    assert main([*logs(LOG, LOG + "[sched] sound -> us"), "--shorter-by", "1"]) == 0


def test_two_logs_without_turns_say_nothing(logs, capsys):
    assert main(logs("[boot]\n", "[boot]\n")) == 2
    assert "GT_SCHED_LOG" in capsys.readouterr().err


def test_a_log_without_the_address_is_compared_with_one_that_has_it(tmp_path):
    before, after = tmp_path / "before.log", tmp_path / "after.log"
    before.write_text("[sched] main -> gfx (1->2, delay) pc=0x08801234 prio=32 t=5\n")
    after.write_text("[sched] main -> gfx (1->2, delay) prio=32 t=5\n")
    assert main([str(before), str(after)]) == 0
