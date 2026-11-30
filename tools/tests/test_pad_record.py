"""Tests for tools/pad_record.py: a pad recording (GT_PAD_RECORD) turned into a pad route (spec 2026-11-30)."""

from __future__ import annotations

import pytest

from tools import pad_record as pr

PAGES = pr.load_pages("# pages\n0x1fa48900 main menu\n0x1cdb3240 Car Dealerships\n0x1cd65580 a car's page\n")
HEAD = "# gt-pad-record 1 git=x save=empty clock=1700000000 decomp=off\n"


def rec(body: str, head: str = HEAD) -> pr.Recording:
    return pr.parse_recording(head + body)


def lines(route: str) -> list[str]:
    return [line for line in route.splitlines() if line and not line.startswith("#")]


def test_parse_header_and_lines():
    r = rec("P 10 00004000 128 128\nS 20 0x1fa48900\n")
    assert r.header["clock"] == "1700000000" and r.header["save"] == "empty"
    assert r.pads == [(10, 0x4000, 128, 128)] and r.seeks == [(20, 0x1FA48900)] and not r.truncated


def test_truncated_last_line_is_ignored():
    r = rec("P 10 00004000 128 128\nS 20 0x1fa4")
    assert r.truncated and r.seeks == []
    r2 = rec("P 10 00004000 128 128\nP 1")
    assert r2.truncated and r2.pads == [(10, 0x4000, 128, 128)]


def test_malformed_middle_line_raises():
    with pytest.raises(ValueError):
        rec("P 10 zz 1 2\nS 20 0x1\n")


def test_simple_press_before_any_anchor_keeps_absolute_time():
    r = rec("P 100 00004000 128 128\nP 106 00000000 128 128\nS 500 0x1fa48900\n")
    out = pr.convert(r, PAGES, "t", save=False)
    assert lines(out.text)[0] == "100:CROSS:6,"


def test_anchor_times_count_from_the_anchor():
    r = rec("S 500 0x1fa48900\nP 520 00004000 128 128\nP 530 00000000 128 128\n")
    out = pr.convert(r, PAGES, "t", save=False)
    assert "WAIT:seek=0x1fa48900,20:CROSS:10," in lines(out.text)
    assert out.anchors == [0x1FA48900]


def test_hold_split_across_anchor():
    r = rec("P 480 00004000 128 128\nS 500 0x1fa48900\nP 560 00000000 128 128\n")
    body = lines(pr.convert(r, PAGES, "t", save=False).text)
    assert body[0] == "480:CROSS:20+,"
    assert body[1] == "WAIT:seek=0x1fa48900,0:CROSS:60,"


def test_hold_across_two_anchors():
    r = rec("P 480 00004000 128 128\nS 500 0x1fa48900\nS 600 0x1cdb3240\nP 700 00000000 128 128\n")
    body = lines(pr.convert(r, PAGES, "t", save=False).text)
    assert body == ["480:CROSS:20+,", "WAIT:seek=0x1fa48900,0:CROSS:100+,", "WAIT:seek=0x1cdb3240,0:CROSS:100,"]


def test_analog_hold_until_the_next_change():
    r = rec("S 500 0x1fa48900\nP 600 00000000 200 128\nP 640 00000000 128 128\n")
    assert "WAIT:seek=0x1fa48900,100:ANALOG=200/128:40," in lines(pr.convert(r, PAGES, "t", save=False).text)


def test_unclosed_press_ends_at_the_last_recorded_vblank():
    r = rec("S 500 0x1fa48900\nP 520 00004000 128 128\nS 580 0x1234\n")
    assert "WAIT:seek=0x1fa48900,20:CROSS:60," in lines(pr.convert(r, PAGES, "t", save=False).text)


def test_no_anchor_raises():
    with pytest.raises(ValueError, match="no listed page"):
        pr.convert(rec("P 10 00004000 128 128\nS 20 0x1234\n"), PAGES, "t", save=False)


def test_save_prefix_and_mismatch():
    user = HEAD.replace("save=empty", "save=user")
    assert pr.convert(rec("S 5 0x1fa48900\n", user), PAGES, "x", save=True).route_name == "save_x"
    with pytest.raises(ValueError):
        pr.convert(rec("S 5 0x1fa48900\n"), PAGES, "x", save=True)
    with pytest.raises(ValueError):
        pr.convert(rec("S 5 0x1fa48900\n", user), PAGES, "x", save=False)


def test_unknown_page_reported():
    r = rec("S 500 0x1fa48900\nS 700 0x1d0000c0\nP 900 00004000 128 128\nP 905 00000000 128 128\n")
    assert pr.convert(r, PAGES, "t", save=False).unknown_pages == [0x1D0000C0]


def test_inputs_after_the_last_anchor_are_kept():
    """No trimming: the buy route's presses on its last page came 796+ vblanks after the load (real recording)."""
    r = rec("S 500 0x1fa48900\nP 520 00004000 128 128\nP 526 00000000 128 128\n"
            "P 1300 00002000 128 128\nP 1306 00000000 128 128\n")
    body = lines(pr.convert(r, PAGES, "t", save=False).text)
    assert body == ["WAIT:seek=0x1fa48900,20:CROSS:6,800:CIRCLE:6,"]


def test_data_reads_far_from_every_page_are_not_suggested():
    r = rec("S 500 0x1fa48900\nS 700 0x000a1340\nP 900 00004000 128 128\nP 905 00000000 128 128\n")
    assert pr.convert(r, PAGES, "t", save=False).unknown_pages == []


def test_duplicate_seek_within_30_counts_once():
    r = rec("S 500 0x1fa48900\nS 520 0x1fa48900\nP 540 00004000 128 128\nP 546 00000000 128 128\n")
    out = pr.convert(r, PAGES, "t", save=False)
    assert out.anchors == [0x1FA48900] and "WAIT:seek=0x1fa48900,40:CROSS:6," in lines(out.text)


def test_long_idle_before_a_page_widens_the_wait_timeout():
    r = rec("S 500 0x1fa48900\nP 520 00004000 128 128\nP 526 00000000 128 128\nS 30526 0x1cdb3240\n")
    body = lines(pr.convert(r, PAGES, "t", save=False).text)
    assert body[1].startswith("WAIT:seek=0x1cdb3240:61200,")


def test_route_header_carries_clock_and_anchors():
    out = pr.convert(rec("S 500 0x1fa48900\n"), PAGES, "t", save=False)
    assert "# pad-record clock=1700000000 anchors=0x1fa48900" in out.text
