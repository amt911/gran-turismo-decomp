from pathlib import Path

import pytest

from tools import scripted_sabotage as sab

REPORT = ("[decomp] f @0x08AEED10: compared {c}, equal {e}, mismatched {m}, not comparable 0 (calls 1, cases that changed memory 0, "
          "nested in 0 equal / 0 mismatched cases)\n")


@pytest.mark.parametrize("variant", sab.VARIANTS, ids=lambda v: v.name)
def test_every_variant_applies_once_to_the_real_pilots_and_changes_them(variant):
    source = sab.PILOTS.read_text()
    patched = sab.apply(source, variant)
    assert patched != source


def test_an_edit_that_no_longer_matches_is_an_error():
    variant = sab.Variant("x", 0, (("no such text", ""),), "")
    with pytest.raises(ValueError, match="found 0"):
        sab.apply("something else", variant)
    with pytest.raises(ValueError, match="found 2"):
        sab.apply("a a", sab.Variant("x", 0, (("a", "b"),), ""))


def test_verdict_pins_a_mismatch_and_flags_a_run_that_stayed_equal():
    assert sab.verdict(REPORT.format(c=8, e=7, m=1), 0x08AEED10, "mismatch") is None
    assert "expected a mismatch" in sab.verdict(REPORT.format(c=8, e=8, m=0), 0x08AEED10, "mismatch")
    assert "not in the report" in sab.verdict("", 0x08AEED10, "mismatch")


def test_verdict_for_the_feature_switched_off_wants_no_comparison():
    assert sab.verdict(REPORT.format(c=0, e=0, m=0), 0x08AEED10, "uncompared") is None
    assert "expected no comparison" in sab.verdict(REPORT.format(c=8, e=8, m=0), 0x08AEED10, "uncompared")
