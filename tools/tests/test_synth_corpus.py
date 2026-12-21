from pathlib import Path

import pytest

from tools import synth_corpus as sc

GOOD = "08810010 12 3 reg:1=imm:0xFFFFFFFF word:0x80=live:1 block:3=77"


def test_valid_recipe_accepts_all_value_kinds():
    for line in (GOOD, "08810010 0 1", "08810010 5 1 reg:7=arena:0x40", "08810010 5 1 word:0x4=class:2",
                 "08810010 5 1 reg:1=arena:0x10A word:0x80=arena:0x103"):  # unaligned arena values: byte/halfword pointers
        assert sc.valid_recipe(line), line


@pytest.mark.parametrize("line", [
    "", "08810010 12", "8810010 12 3", "08810010 12 3 reg:8=imm:1", "08810010 12 3 word:0x3=imm:1", "08810010 12 3 bogus:1=imm:1",
    "08810010 12 3 reg:1=imm:zz", "0881001G 12 3", "08810010 x 3", "08810010 12 3 reg:1=imm:0x1FFFFFFFF",
])
def test_invalid_recipes_are_rejected(line):
    assert not sc.valid_recipe(line)


def test_address_of_reads_the_first_field():
    assert sc.address_of(GOOD) == 0x08810010


def test_from_log_takes_only_valid_corpus_lines():
    log = f"noise\n[corpus] {GOOD}\n[corpus] garbage line\n[decomp] other\n[corpus] 08810020 1 1\n"
    assert sc.from_log(log) == [GOOD, "08810020 1 1"]


def test_merge_dedupes_keeps_order_and_caps_per_function():
    old = ["08810010 1 1", "08810010 2 1"]
    new = ["08810010 2 1", "08810010 3 1", "08810010 4 1", "08810020 1 1"]
    merged = sc.merge(old, new, cap=3)
    assert [l for l in merged if l.startswith("08810010")] == ["08810010 1 1", "08810010 2 1", "08810010 3 1"]
    assert "08810020 1 1" in merged


def test_write_and_read_round_trip(tmp_path):
    lines = [GOOD, "08810020 1 1"]
    sc.write_corpus(tmp_path, lines)
    assert (tmp_path / "08810010.txt").read_text().startswith(f"# layout {sc.LAYOUT_VERSION}\n")
    assert sorted(sc.read_corpus(tmp_path)) == sorted(lines)


def test_read_skips_other_layouts_and_bad_lines(tmp_path):
    (tmp_path / "08810010.txt").write_text(f"# layout {sc.LAYOUT_VERSION + 1}\n{GOOD}\n")
    (tmp_path / "08810020.txt").write_text(f"# layout {sc.LAYOUT_VERSION}\n08810020 1 1\nnot a recipe\n")
    assert sc.read_corpus(tmp_path) == ["08810020 1 1"]


def test_read_of_a_missing_directory_is_empty(tmp_path):
    assert sc.read_corpus(tmp_path / "nope") == []


def test_main_merges_logs_into_the_directory(tmp_path):
    log = tmp_path / "run.log"
    log.write_text(f"[corpus] {GOOD}\n")
    out = tmp_path / "corpus"
    assert sc.main(["merge", str(out), str(log)]) == 0
    assert sc.read_corpus(out) == [GOOD]
    assert sc.main(["merge", str(out), str(log)]) == 0  # idempotent
    assert sc.read_corpus(out) == [GOOD]


def test_the_generator_header_is_written_and_another_generator_is_skipped(tmp_path):
    from tools import synth_corpus as sc

    sc.write_corpus(tmp_path, ["08900000 3 1"])
    text = (tmp_path / "08900000.txt").read_text()
    assert text.startswith("# layout 1\n# generator 1\n")
    assert sc.read_corpus(tmp_path) == ["08900000 3 1"]
    (tmp_path / "08900020.txt").write_text("# layout 1\n# generator 2\n08900020 3 1\n")
    (tmp_path / "08900040.txt").write_text("# layout 1\n08900040 3 1\n")  # no generator line: v1
    assert sc.read_corpus(tmp_path) == ["08900000 3 1", "08900040 3 1"]


def test_every_committed_corpus_line_is_valid():
    """A line the reader rejects is dropped without a message by the host too (FINDINGS), so its case never runs."""
    root = Path(__file__).resolve().parents[2] / "config" / "synth_corpus"
    bad = [f"{path.name}: {line}" for path in sorted(root.glob("*.txt")) for line in path.read_text().splitlines()
           if line.strip() and not line.startswith("#") and not sc.valid_recipe(line.strip())]
    assert bad == []


# ---- global: mutations (spec 2026-12-21-synth-small-gate-features-design.md B2)

GLOBAL = "0883976C 3 7 global:0x08CF2980=live:2"


def test_valid_recipe_accepts_global_mutations():
    assert sc.valid_recipe(GLOBAL)
    assert sc.valid_recipe("0883976C 3 7 reg:1=imm:5 global:0x08CF2980=imm:0 global:0x08CF2984=arena:0x40")
    assert sc.valid_recipe("0883976C 3 7 " + " ".join(f"global:0x08CF29{0x80 + 4 * i:02X}=imm:1" for i in range(4)))


@pytest.mark.parametrize("line", [
    "0883976C 3 7 global:0x08CF2982=imm:1",                          # unaligned
    "0883976C 3 7 global:0x08CF2980=imm:1 global:0x08CF2980=imm:2",  # the same address twice
    "0883976C 3 7 " + " ".join(f"global:0x08CF29{0x80 + 4 * i:02X}=imm:1" for i in range(5)),  # a fifth global
    "0883976C 3 7 global:0x08CF2980=oops:1",
    "0883976C 3 7 global:0x1FFFFFFFF=imm:1",
    "0883976C 3 7 global:0x08CF2980",
])
def test_invalid_global_mutations_are_rejected(line):
    assert not sc.valid_recipe(line)


def test_merge_keeps_two_recipes_that_differ_only_in_a_global():
    other = "0883976C 3 7 global:0x08CF2980=live:3"
    assert sc.merge([GLOBAL], [other, GLOBAL]) == [GLOBAL, other]


def test_a_global_recipe_survives_the_corpus_round_trip(tmp_path):
    sc.write_corpus(tmp_path, [GLOBAL, "0883976C 4 7"])
    assert sc.read_corpus(tmp_path) == [GLOBAL, "0883976C 4 7"]


def test_reply_mutation_is_valid_and_survives_a_merge(tmp_path):
    line = "08810010 3 1 reply:0=imm:0x80010001 reply:1=imm:0"
    assert sc.valid_recipe(line)
    assert not sc.valid_recipe("08810010 3 1 reply:0=arena:4")  # a reply is an immediate
    assert not sc.valid_recipe("08810010 3 1 reply:0=imm:0x1FFFFFFFF")
    sc.write_corpus(tmp_path, sc.merge([], [line]))
    assert sc.read_corpus(tmp_path) == [line]
