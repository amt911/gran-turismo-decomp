import subprocess
import sys
from pathlib import Path

from tools.verdict_scope import needs_synthetic

RENDERER_PATCH = "--- a/lcs/host/ge_renderer.cpp\n+++ b/lcs/host/ge_renderer.cpp\n@@ -1 +1 @@\n"
RUNTIME_PATCH = "--- a/include/psprecomp/guest_memory.hpp\n+++ b/include/psprecomp/guest_memory.hpp\n"


def read(path):
    return {"tools/patches/lcs-recomp/0063-ge-stencil.patch": RENDERER_PATCH,
            "tools/patches/lcs-recomp/0060-mem.patch": RUNTIME_PATCH}.get(path)


def test_decomp_source_needs_synthetic():
    assert needs_synthetic(["src/game/unsorted/hot_batch_400.cpp", "README.md"], read)


def test_headers_harness_and_build_need_synthetic():
    for path in ["include/gt/guest.hpp", "host/guest_call.cpp", "tools/decomp_gate.py", "CMakeLists.txt",
                 "config/symbol_addrs.txt", "tools/patches/lcs-recomp/0060-mem.patch"]:
        assert needs_synthetic([path], read), path


def test_unreadable_patch_needs_synthetic():
    assert needs_synthetic(["tools/patches/lcs-recomp/0099-unknown.patch"], read)


def test_docs_mods_routes_and_renderer_skip_it():
    assert not needs_synthetic(["docs/FACTS.md", "README.md", "AGENTS.md", "config/pad_routes/x.pad",
                                "tools/mod_pedals_check.py", "tools/tests/test_mod_pedals_check.py",
                                "host/mod_store.cpp", "host/tests/mod_store_test.cpp", "host/ge_trace.cpp",
                                "tools/patches/lcs-recomp/0063-ge-stencil.patch"], read)


READING_TOOLS = ["disasm", "call_audit", "family_members", "family_clone", "signatures"]


def test_the_disassembler_and_the_call_audit_skip_it():
    # PR 1597 changed only the first two, and its verdict compared every function in all eleven scenes until they timed out.
    assert not needs_synthetic([f"tools/{name}.py" for name in READING_TOOLS]
                               + [f"tools/tests/test_{name}.py" for name in READING_TOOLS], read)


def test_the_comparison_of_both_forms_skips_it():
    # It is run by hand over two finished builds. If something of the build or the gate starts to call it, take it out of verdict_scope.SKIP.
    assert not needs_synthetic(["tools/both_forms.sh"], read)
    root = Path(__file__).resolve().parents[2]
    code = [root / "CMakeLists.txt", *root.glob("tools/*.py"), *root.glob("tools/*.sh"), *root.glob("cmake/*"), *root.glob("host/*.cpp")]
    names = [p.name for p in code if p.is_file() and "both_forms" in p.read_text(errors="replace")]
    assert sorted(names) == ["both_forms.sh", "verdict_scope.py"]


def test_nothing_the_build_or_the_gate_runs_imports_them():
    # The reason they may skip it. If this fails, take the module out of verdict_scope.SKIP.
    code = "import sys, tools.extract, tools.recomp, tools.decomp_gate, tools.savedata; print(*sys.modules)"
    loaded = subprocess.run([sys.executable, "-c", code], capture_output=True, text=True, check=True).stdout.split()
    assert "tools.decomp_gate" in loaded
    assert not {f"tools.{name}" for name in READING_TOOLS} & set(loaded)
    assert not [name for name in loaded if name == "tools.equiv" or name.startswith("tools.equiv.")]


def test_the_prover_and_the_constant_reader_skip():
    assert not needs_synthetic(["tools/family_members.py", "tools/equiv/table_rows.py", "tools/equiv/include/equiv_oracle.hpp"], read)
    assert needs_synthetic(["tools/decomp_gate.py"], read)


def test_empty_diff_skips():
    assert not needs_synthetic([], read)


# --- only_functions: the synthetic gate limited to the PR's own functions (user 2026-11-24: "y no se pueden acelerar mas
# las verificaciones"; each scene spent 650-950 s comparing all ~17.5k registered functions, verdict 842).
from tools.verdict_scope import only_functions

BATCH = "NEW7(0x0880A000u, func_0880A000, Word);\nNEW7(0x0880A0A0u, func_0880A0A0, Word);\n"
REWRITE = "HOT(0x08C0FFEEu, func_08C0FFEE);\n// mentions 0x08800000 in a comment\n"


def heads(path):
    return {"src/game/unsorted/new_batch_main_7.cpp": BATCH, "src/game/unsorted/hot_batch_3.cpp": REWRITE,
            "config/synth_shapes.txt": "0x0880A000 reg:a0=ptr\n0x08900000 reg:a1=ptr\n0x08C0FFEE reg:a2=ptr\n",
            "src/game/unsorted/x.hpp": "// a header the batch files include\n"}.get(path)


def bases(path):
    return {"config/synth_shapes.txt": "0x08900000 reg:a1=ptr\n"}.get(path)


def test_decomp_files_give_their_registrations():
    got = only_functions(["src/game/unsorted/new_batch_main_7.cpp", "src/game/unsorted/hot_batch_3.cpp", "README.md"],
                         heads, bases)
    assert got == [0x0880A000, 0x0880A0A0, 0x08C0FFEE]


def test_new_shape_lines_add_their_address():
    assert only_functions(["config/synth_shapes.txt"], heads, bases) == [0x0880A000, 0x08C0FFEE]


def test_anything_else_runs_every_function():
    for path in ["include/gt/game/hot_common.hpp", "host/guest_call.cpp", "tools/decomp_gate.py", "CMakeLists.txt",
                 "src/game/unsorted/x.hpp", "config/extra_seeds.txt", "tools/patches/lcs-recomp/0060-mem.patch"]:
        # every one of these exists on BASE (a header new in the PR is the PR's own: see the test below)
        assert only_functions(["src/game/unsorted/new_batch_main_7.cpp", path], heads,
                              lambda p: "old\n" if p == path else bases(p)) is None, path


def test_deleted_file_or_nothing_registered_runs_every_function():
    assert only_functions(["src/game/unsorted/gone.cpp"], heads, bases) is None
    assert only_functions(["README.md"], heads, bases) is None


OLD_FILE = "GT_DECOMPILED(0x0880B000u, func_0880B000)\nGT_DECOMPILED(0x0880B0A0u, func_0880B0A0)\n"


def _moved(*sources):
    """Readers for a PR that deletes old.cpp and changes the given sources."""
    head = {f"src/game/unsorted/st_{n}.cpp": text for n, text in enumerate(sources)}
    return ["src/game/unsorted/old.cpp", *head], head.get, {"src/game/unsorted/old.cpp": OLD_FILE}.get


def test_a_deleted_source_whose_functions_all_moved_gives_the_changed_sources_functions():
    first, second = OLD_FILE.splitlines()
    paths, head, base = _moved(first, second + "\nGT_DECOMPILED(0x0880C000u, func_0880C000)\n")
    assert only_functions(paths, head, base) == [0x0880B000, 0x0880B0A0, 0x0880C000]


def test_a_deleted_source_that_takes_a_function_with_it_runs_every_function():
    paths, head, base = _moved(OLD_FILE.splitlines()[0])
    assert only_functions(paths, head, base) is None


def test_a_deleted_source_without_functions_or_outside_the_game_runs_every_function():
    moved = {"src/game/unsorted/st_0.cpp": OLD_FILE}
    for path, text in (("src/game/unsorted/helpers.cpp", "int shared;\n"), ("src/runtime/old.cpp", OLD_FILE)):
        assert only_functions([path, *moved], moved.get, {path: text}.get) is None


SHARED = """#include "a.hpp"
namespace {
// Toward zero.
constexpr u32 trunc_w(float value) {
    return static_cast<u32>(value);
}
u32 byte_of(u32 a) { return a & 0xFFu; }
template <typename T>
T twice(T value) {
    return value + value;
}
}  // namespace
void func_0880B000(Runtime &rt,
                   AllegrexContext &ctx) {
    G[2] = trunc_w(1.0f) + twice(2u);
}
void func_0880B0A0(Runtime &rt, AllegrexContext &ctx) {
    G[2] = byte_of(G[4]);
}
GT_DECOMPILED(0x0880B000u, func_0880B000);
GT_DECOMPILED(0x0880B0A0u, func_0880B0A0);
"""
MOVED_ONE = "GT_DECOMPILED(0x0880B000u, func_0880B000);\n"


def _cut(source, *parts):
    for part in parts:
        assert source.count(part) == 1
        source = source.replace(part, "")
    return source


FIRST_BODY = SHARED[SHARED.index("void func_0880B000"):SHARED.index("void func_0880B0A0")]
TRUNC = SHARED[SHARED.index("// Toward zero."):SHARED.index("u32 byte_of")]
TWICE = SHARED[SHARED.index("template"):SHARED.index("}  // namespace")]


def _lost(head_text, new=MOVED_ONE):
    paths = ["src/game/unsorted/shared.cpp", "src/game/unsorted/st_0.cpp"]
    return only_functions(paths, {paths[0]: head_text, paths[1]: new}.get, {paths[0]: SHARED}.get)


def test_a_source_that_only_lost_functions_and_their_helpers_leaves_its_others_alone():
    assert _lost(_cut(SHARED, FIRST_BODY, MOVED_ONE)) == [0x0880B000]
    assert _lost(_cut(SHARED, FIRST_BODY, MOVED_ONE, TRUNC, TWICE)) == [0x0880B000]


def test_a_source_that_lost_a_function_nobody_registers_runs_every_function():
    assert _lost(_cut(SHARED, FIRST_BODY, MOVED_ONE), "GT_DECOMPILED(0x0880C000u, func_0880C000);\n") is None


def test_a_lost_helper_whose_name_is_still_used_gives_every_registration_of_the_file():
    # another overload (here or in a header) takes its place: the functions that stay may do something else
    head = _cut(SHARED, FIRST_BODY, MOVED_ONE, "u32 byte_of(u32 a) { return a & 0xFFu; }\n")
    assert _lost(head) == [0x0880B000, 0x0880B0A0]


def test_a_loss_beside_any_other_change_gives_every_registration_of_the_file():
    head = _cut(SHARED, FIRST_BODY, MOVED_ONE).replace("byte_of(G[4])", "byte_of(G[5])")
    assert _lost(head) == [0x0880B000, 0x0880B0A0]
    for line in ("using namespace other;\n", "bool operator==(A a, A b) { return true; }\n", "    G[2] = byte_of(G[4]);\n"):
        base = SHARED.replace("}  // namespace\n", "}  // namespace\n" + line) if line[0] != " " else SHARED
        head = _cut(base, FIRST_BODY, MOVED_ONE, line)
        paths = ["src/game/unsorted/shared.cpp", "src/game/unsorted/st_0.cpp"]
        assert only_functions(paths, {paths[0]: head, paths[1]: MOVED_ONE}.get, {paths[0]: base}.get) == [0x0880B000, 0x0880B0A0]


def test_a_list_longer_than_one_environment_string_runs_every_function():
    # the gate hands the list over in GT_DECOMP_ONLY, 11 bytes an address; Linux takes 128 KiB (verdict 1617 started nothing)
    from tools.decomp_gate import gate_env
    from tools.verdict_scope import MOST_FUNCTIONS
    rows = [f"GT_DECOMPILED(0x{0x08804000 + 4 * n:08X}u, f{n});\n" for n in range(MOST_FUNCTIONS + 1)]
    path = "src/game/unsorted/st_0.cpp"
    most = only_functions([path], {path: "".join(rows[:-1])}.get, {}.get)
    assert len(most) == MOST_FUNCTIONS
    assert len("GT_DECOMP_ONLY=" + gate_env("full", most, None, {})["GT_DECOMP_ONLY"]) < 128 * 1024
    assert only_functions([path], {path: "".join(rows)}.get, {}.get) is None


def test_cli_writes_the_list(tmp_path, monkeypatch):
    import tools.verdict_scope as vs
    monkeypatch.setattr(vs, "_changed", lambda base, head: ["src/game/unsorted/new_batch_main_7.cpp"])
    monkeypatch.setattr(vs, "_reader", lambda ref: heads if ref == "HEAD" else bases)
    out = tmp_path / "only.txt"
    printed = []
    monkeypatch.setattr("builtins.print", lambda *a: printed.append(" ".join(map(str, a))))
    assert vs.main(["x", "BASE", "HEAD", "--only-file", str(out)]) == 0
    assert printed == ["only 2"] and out.read_text() == "0x0880A000\n0x0880A0A0\n"


def test_cli_without_only_file_keeps_the_old_answer(monkeypatch):
    import tools.verdict_scope as vs
    monkeypatch.setattr(vs, "_changed", lambda base, head: ["src/game/unsorted/new_batch_main_7.cpp"])
    monkeypatch.setattr(vs, "_reader", lambda ref: heads if ref == "HEAD" else bases)
    printed = []
    monkeypatch.setattr("builtins.print", lambda *a: printed.append(" ".join(map(str, a))))
    vs.main(["x", "BASE", "HEAD"])
    assert printed == ["synthetic"]


def test_a_functions_corpus_recipe_adds_that_function():
    """config/synth_corpus/<ADDR>.txt holds one function's synthetic inputs (PR 817 ran every function for them)."""
    got = only_functions(["src/game/unsorted/new_batch_main_7.cpp", "config/synth_corpus/08A1A968.txt"], heads, bases)
    assert got == [0x0880A000, 0x0880A0A0, 0x08A1A968]
    assert only_functions(["config/synth_corpus/README.md"], heads, bases) is None


def test_a_header_new_in_the_pr_only_reaches_the_prs_own_sources():
    """A header BASE does not have can only be included by files the PR changes (PR 721's hot_v2.hpp ran every function)."""
    def head(path):
        return {"include/gt/game/hot_v9.hpp": "#pragma once\n"}.get(path) or heads(path)
    got = only_functions(["src/game/unsorted/new_batch_main_7.cpp", "include/gt/game/hot_v9.hpp"], head, bases)
    assert got == [0x0880A000, 0x0880A0A0]
    # a header main already has is shared code: every function, as before
    assert only_functions(["src/game/unsorted/new_batch_main_7.cpp", "include/gt/game/hot_common.hpp"], heads,
                          lambda p: "old\n" if p == "include/gt/game/hot_common.hpp" else bases(p)) is None


def test_the_proof_list_is_not_seen_by_the_synthetic_gate():
    """config/proven.txt is read only by tools/progress.py; proven batches ran every function (verdict 1438)."""
    got = only_functions(["src/game/unsorted/new_batch_main_7.cpp", "config/proven.txt"], heads, bases)
    assert got == [0x0880A000, 0x0880A0A0]
    assert not needs_synthetic(["config/proven.txt"], read)


def test_the_fuzz_list_is_not_seen_by_the_synthetic_gate():
    """config/fuzzed.txt, like config/proven.txt, is read only by tools/progress.py."""
    got = only_functions(["src/game/unsorted/new_batch_main_7.cpp", "config/fuzzed.txt"], heads, bases)
    assert got == [0x0880A000, 0x0880A0A0]
    assert not needs_synthetic(["config/fuzzed.txt"], read)


def test_the_scripted_list_is_not_seen_by_the_synthetic_gate():
    """config/scripted.txt, the list of functions verified through scripted imports, is read only by tools/progress.py."""
    got = only_functions(["src/game/unsorted/new_batch_main_7.cpp", "config/scripted.txt"], heads, bases)
    assert got == [0x0880A000, 0x0880A0A0]
    assert not needs_synthetic(["config/scripted.txt"], read)


PROGRESS = '''"""Progress."""
import re

LOAD_BASE = 0x08804000
_NAME = r"[A-Z]+"
_REGISTRATION = re.compile(_NAME)


def load_functions(path):
    return {}


def registered_addresses(source):
    return [m for m in _REGISTRATION.finditer(source)]


def decompiled_functions(src):
    return {a - LOAD_BASE: "game" for p in src for a in registered_addresses(p)}
'''


def _progress_change(old, new):
    changed = PROGRESS.replace(old, new)
    assert changed != PROGRESS
    return (lambda path: changed if path == "tools/progress.py" else None,
            lambda path: PROGRESS if path == "tools/progress.py" else None)


def test_the_report_part_of_progress_is_not_seen_by_the_gate():
    head, base = _progress_change("return {}", 'return {1: 2}  # what the report counts')
    assert not needs_synthetic(["tools/progress.py"], head, base)
    assert only_functions(["tools/progress.py", "src/game/a.cpp"], lambda p: "GT_DECOMP(0x08804028u, f, Word);\n" if p == "src/game/a.cpp" else head(p),
                          base) == [0x08804028]


def test_what_the_recompiler_reads_from_progress_needs_synthetic():
    for old, new in (("[A-Z]+", "[A-Z_]+"), ("0x08804000", "0x08800000"), ("- LOAD_BASE", "+ LOAD_BASE"), ("finditer", "findall")):
        head, base = _progress_change(old, new)
        assert needs_synthetic(["tools/progress.py"], head, base), old
    head, base = _progress_change("return {}", "return {1: 2}")
    assert needs_synthetic(["tools/progress.py"], head, lambda path: None)  # not readable: the safe side
    assert needs_synthetic(["tools/progress.py"], lambda path: "def broken(", base)
    assert needs_synthetic(["tools/progress.py"], head)


def test_the_build_and_the_gate_use_only_those_names_of_progress():
    import ast
    from pathlib import Path

    from tools.verdict_scope import PROGRESS_NAMES

    tools = Path(__file__).resolve().parents[1]
    used = set()
    for name in ("recomp", "decomp_gate", "extract", "savedata", "synth_corpus", "synth_v2", "synth_reach", "gate_coverage", "eh_frames",
                 "import_stubs"):
        for node in ast.walk(ast.parse((tools / f"{name}.py").read_text())):
            if isinstance(node, ast.ImportFrom) and node.module == "tools.progress":
                used.update(alias.name for alias in node.names)
    assert used and used <= set(PROGRESS_NAMES)


def test_the_completed_function_list_and_the_tool_tests_are_not_seen_by_the_gate():
    assert not needs_synthetic(["config/function_list.txt", "tools/function_list.py", "tools/progress_map.py",
                                "tools/tests/test_function_list.py", "tools/tests/test_progress.py"], read)


# --- a source that only gained functions: 6,799 rows in 146 shared files made a list of 18,504 (2026-12-22), past the 128 KB one
# environment string can hold, and the other 11,705 cannot have changed.
OLD_SOURCE = """namespace gt {
void func_08800010(Runtime &rt, Context &ctx) {
    put(rt, ctx.gpr[4], 1u);
}
} // namespace gt
HOT(0x08800010u, func_08800010, Word);
GT_CONST(0x08800030u, 5);
"""
ADDED = OLD_SOURCE.replace("}\n} // namespace gt", "}\n// func_08800010 with other constants:\nvoid func_08800050(Runtime &rt, Context &ctx) {\n"
                           "    put(rt, ctx.gpr[4], 2u);\n}\nvoid func_08800060(Runtime &rt, Context &ctx) { put(rt, 0u, 1u); }\n} // namespace gt")
ADDED = ADDED.replace("GT_CONST(0x08800030u, 5);\n", "GT_CONST(0x08800030u, 5);\nGT_CONST(0x08800070u, 6);\nHOT(0x08800050u, func_08800050, Word);\n"
                      "HOT(0x08800060u, func_08800060, Word);\n")


def _only(head, base=OLD_SOURCE):
    return only_functions(["src/game/a.cpp"], lambda p: head, lambda p: base)


def test_a_source_that_only_gained_functions_gives_those():
    assert ADDED != OLD_SOURCE
    assert _only(ADDED) == [0x08800050, 0x08800060, 0x08800070]


def test_any_other_added_line_gives_every_registration_of_the_file():
    everything = [0x08800010, 0x08800030, 0x08800050, 0x08800060, 0x08800070]
    for line in ("constexpr u32 kTable = 4u;\n", "void helper(Runtime &rt) {\n}\n", "#define HOT2(a) HOT(a)\n", "using namespace x;\n"):
        assert _only(ADDED.replace("namespace gt {\n", "namespace gt {\n" + line)) == everything, line


def test_a_removed_or_changed_line_gives_every_registration_of_the_file():
    everything = [0x08800010, 0x08800030, 0x08800050, 0x08800060, 0x08800070]
    assert _only(ADDED.replace("ctx.gpr[4], 1u);", "ctx.gpr[4], 3u);")) == everything


def test_comments_are_no_change_but_a_continued_one_is():
    note = OLD_SOURCE.replace("    put(rt, ctx.gpr[4], 1u);\n", "    // a note\n    put(rt, ctx.gpr[4], 1u);\n") + "GT_CONST(0x08800070u, 6);\n"
    assert _only(note) == [0x08800070]
    assert _only(note.replace("// a note", "// a note \\")) == [0x08800010, 0x08800030, 0x08800070]


def test_a_function_put_between_an_old_one_and_the_line_it_belongs_to_gives_every_registration():
    base = OLD_SOURCE.replace("void func_08800010", "template <int N>\nvoid func_08800010")
    new = "void func_08800050(Runtime &rt, Context &ctx) { put(rt, 0u, 2u); }\n"
    rows = "HOT(0x08800050u, func_08800050, Word);\n"
    assert _only(base.replace("template <int N>\n", "template <int N>\n" + new) + rows, base) == [0x08800010, 0x08800030, 0x08800050]
    assert _only(base.replace("template <int N>\n", new + "template <int N>\n") + rows, base) == [0x08800050]


def test_a_source_outside_the_game_counts_only_when_it_gained_functions():
    """src/core/*.cpp hold the rows of the smallest families; a change of a macro there reaches every row."""
    assert only_functions(["src/core/leaves.cpp"], lambda p: ADDED, lambda p: OLD_SOURCE) == [0x08800050, 0x08800060, 0x08800070]
    assert only_functions(["src/core/leaves.cpp"], lambda p: ADDED.replace("1u);", "3u);", 1), lambda p: OLD_SOURCE) is None
    assert only_functions(["src/core/new.cpp"], lambda p: ADDED, lambda p: None) is None


def test_the_tool_that_writes_family_members_is_not_seen_by_the_gate():
    assert not needs_synthetic(["tools/family_clone.py", "tools/tests/test_family_clone.py"], read)


PAGE = """#pragma once
GT_DECLARE_GUEST(0x08801000u, func_08801000, Word, (Game &game, u32 a0), (game, a0))
GT_DECLARE(0x08801010u, func_08801010, Void, (Game &game), (game))
"""
PAGE_PATH = "include/gt/functions/0880.hpp"
CALLER = "src/game/unsorted/fn_08804000.cpp"
CALLER_TEXT = "GT_FUNCTION(0x08804000u, func_08804000, Word, (Game &game, u32 a0)) {\n    return func_08801000(game, a0);\n}\n"


def _page_scope(new, users=lambda names: [CALLER], extra=()):
    head = {PAGE_PATH: new, CALLER: CALLER_TEXT, **dict(extra)}
    return only_functions([PAGE_PATH, *dict(extra)], head.get, {PAGE_PATH: PAGE, CALLER: CALLER_TEXT}.get, users)


def test_a_function_that_gets_real_parameters_and_names_leaves_its_callers_alone():
    new = PAGE.replace("GT_DECLARE_GUEST", "GT_DECLARE").replace("u32 a0), (game, a0", "u32 car), (game, car")
    body = {"src/game/unsorted/fn_08801000.cpp": "GT_FUNCTION(0x08801000u, func_08801000, Word, (Game &game, u32 car)) {\n    return car;\n}\n"}
    assert _page_scope(new, extra=body) == [0x08801000]


def test_another_parameter_type_or_kind_adds_the_functions_that_call_it():
    asked = []
    assert _page_scope(PAGE.replace("u32 a0", "s32 a0"), lambda names: asked.append(names) or [CALLER]) == [0x08804000]
    assert asked == [{"func_08801000"}]
    assert _page_scope(PAGE.replace("Void", "Word")) == [0x08804000]


def test_a_page_of_declarations_that_changes_in_any_other_way_runs_every_function():
    assert _page_scope(PAGE + "using s32 = int;\n") is None
    assert _page_scope(PAGE.replace("u32 a0", "s32 a0"), lambda names: None) is None


def test_a_file_that_gained_a_function_with_real_parameters_gives_that_one():
    path = "src/game/unsorted/fn_08804000.cpp"
    more = CALLER_TEXT + "\nGT_FUNCTION(0x08804010u, func_08804010, Void, (Game &game)) {\n    if (word(game, 4u) != 0u) {\n        put(game, 4u, 0u);\n    }\n}\n"
    assert only_functions([path], {path: more}.get, {path: CALLER_TEXT}.get) == [0x08804010]
