"""tools.eh_audit: a decompiled body's frame against the FDE the guest unwinder reads (synthetic bytes only)."""

from pathlib import Path

import pytest

from tools import eh_audit
from tools.eh_frames import Fde
from tools.progress import LOAD_BASE

ADDR = 0x08B5A960
# What the FDE of a 0x40-byte frame that saves s0, s1 and ra says (offsets from the CFA).
FDE = Fde(ADDR - LOAD_BASE, 0x80, 0x40, {16: -0x10, 17: -0x0C, 31: -0x08})  # slots 0x30, 0x34, 0x38


def body(address: int, text: str) -> str:
    return f"void func_{address:08X}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {{\n{text}\n}}\n"


GOOD = """    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x30u), G[16]);
    put(rt, frame.at(0x34u), ctx.gpr[17]);
    put(rt, frame.at(0x38u), G[31]);
    call(rt, ctx, 0x08B62498u, {});"""


def audit(source: str, fde: Fde = FDE) -> list[eh_audit.Finding]:
    return eh_audit.audit_source(source, {fde.start: fde}, "x.cpp")


def test_a_body_with_the_fde_layout_passes():
    assert audit(body(ADDR, GOOD)) == []


def test_the_summary_counts_decompiled_functions_with_an_fde():
    source = body(ADDR, GOOD) + "GT_DECOMP(0x08B5A960u, f, Word);\nGT_DECOMP(0x08B5A994u, g, Word);\n"
    assert eh_audit.registered_with_fde(source, {FDE.start: FDE}) == [ADDR]


def test_sabotage_a_wrong_layout_is_flagged():
    # The planted bugs: the s0 slot moved, the ra slot missing, the frame a size off. Each must be found.
    moved = GOOD.replace("0x30u", "0x28u")
    assert [(f.kind, f.detail) for f in audit(body(ADDR, moved))] == [("unsaved", "s0 (r16) at +0x30, stored at +0x28")]
    no_ra = GOOD.replace("    put(rt, frame.at(0x38u), G[31]);\n", "")
    assert [f.kind for f in audit(body(ADDR, no_ra))] == ["unsaved"]
    assert "ra (r31) at +0x38" in audit(body(ADDR, no_ra))[0].detail
    wrong_size = GOOD.replace("0x40u", "0x30u")
    assert [f.kind for f in audit(body(ADDR, wrong_size))] == ["frame-size"]


def test_a_body_without_a_frame_is_flagged_once():
    found = audit(body(ADDR, "    call(rt, ctx, 0x08B62498u, {});"))
    assert [f.kind for f in found] == ["no-frame"]


def test_saved_slots_given_as_a_list_count():
    text = """    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u},
                                 {31u, 0x38u}});"""
    assert audit(body(ADDR, text)) == []


def test_stores_inside_a_helper_that_gets_the_frame_count():
    helper = """void spill(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    put(rt, frame.at(0x30u), G[16]);
    put(rt, frame.at(0x34u), G[17]);
    put(rt, frame.at(0x38u), G[31]);
}
"""
    source = helper + body(ADDR, "    GuestFrame frame(ctx, 0x40u);\n    spill(rt, ctx, frame);")
    assert audit(source) == []


def test_a_register_stored_at_another_slot_says_where():
    text = GOOD.replace("put(rt, frame.at(0x34u), ctx.gpr[17]);", "put(rt, frame.at(0x3Cu), ctx.gpr[17]);")
    found = audit(body(ADDR, text))
    assert found[0].kind == "unsaved" and "stored at +0x3C" in found[0].detail


def test_variable_frames_and_non_literal_sizes_are_not_judged():
    variable = Fde(FDE.start, 0x80, 0x40, {16: -0x10}, variable=True)
    assert audit(body(ADDR, "    call(rt, ctx, 0x08B62498u, {});"), variable) == []
    assert audit(body(ADDR, "    GuestFrame frame(ctx, kSize);")) == []  # reported as unaudited, not as a finding
    assert eh_audit.unaudited(body(ADDR, "    GuestFrame frame(ctx, kSize);"), {FDE.start: FDE}) == [ADDR]


def test_a_function_without_an_fde_is_ignored():
    assert eh_audit.audit_source(body(0x08804028, "    G[2] = 1u;"), {FDE.start: FDE}, "x.cpp") == []


def test_format_and_main(tmp_path: Path, monkeypatch, capsys):
    good, bad = tmp_path / "good.cpp", tmp_path / "bad.cpp"
    good.write_text(body(ADDR, GOOD) + f"GT_DECOMP(0x{ADDR:08X}u, func_{ADDR:08X}, Word);\n")
    bad.write_text(body(ADDR, GOOD.replace("0x40u", "0x20u")) + f"GT_DECOMP(0x{ADDR:08X}u, func_{ADDR:08X}, Word);\n")
    monkeypatch.setattr(eh_audit, "load_fdes", lambda elf: [FDE])
    monkeypatch.setattr(eh_audit, "load_throwing", lambda elf, tsv: {FDE.start})
    assert eh_audit.main([str(good)]) == 0
    assert "1 decompiled functions with an FDE" in capsys.readouterr().out
    assert eh_audit.main([str(bad)]) == 1
    out = capsys.readouterr().out
    assert f"{bad}: func_{ADDR:08X} frame-size" in out
    assert "1 findings (1 in functions that reach the throw)" in out


def test_main_reports_the_default_tree(monkeypatch, tmp_path, capsys):
    monkeypatch.chdir(tmp_path)
    (tmp_path / "src").mkdir()
    (tmp_path / "src" / "a.cpp").write_text(body(ADDR, GOOD))
    monkeypatch.setattr(eh_audit, "load_fdes", lambda elf: [FDE])
    monkeypatch.setattr(eh_audit, "load_throwing", lambda elf, tsv: set())
    assert eh_audit.main([]) == 0
    assert "1 files" in capsys.readouterr().out


@pytest.mark.needs_dump
def test_real_tree_counts_fdes():
    if not Path("extracted/EBOOT.elf").exists():
        pytest.skip("no dump")
    fdes = eh_audit.load_fdes(Path("extracted/EBOOT.elf"))
    assert len(fdes) == 774


JAL = lambda target: 0x0C000000 | (target >> 2)  # noqa: E731
J = lambda target: 0x08000000 | (target >> 2)  # noqa: E731


def test_call_targets_take_jal_and_j_but_not_self():
    words = [0x27BDFFF0, JAL(0x2000), J(0x3000), JAL(0x1000), 0x03E00008]
    assert eh_audit.call_targets(words, 0x1000) == {0x2000, 0x3000}


def test_reaching_follows_callers_transitively_and_stops_on_cycles():
    graph = {0x10: {0x20}, 0x20: {0x30}, 0x30: {0x20}, 0x40: {0x50}, 0x60: {0x30}}
    assert eh_audit.reaching(graph, 0x30) == {0x30, 0x10, 0x20, 0x60}


def test_a_throwing_function_is_marked_in_its_findings():
    wrong = GOOD.replace("0x40u", "0x30u")
    found = eh_audit.audit_source(body(ADDR, wrong), {FDE.start: FDE}, "x.cpp", {FDE.start})
    assert found[0].throws and str(found[0]).endswith("[reaches throw]")


def test_audited_lists_bodies_with_a_fixed_frame_fde():
    variable = Fde(0x1000, 0x40, 0x10, {}, variable=True)
    fdes = {FDE.start: FDE, variable.start: variable}
    source = body(ADDR, GOOD) + body(variable.start + LOAD_BASE, "    G[2] = 0u;") + body(0x08804028, "    G[2] = 0u;")
    assert eh_audit.audited(source, fdes) == [ADDR]
