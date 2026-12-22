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
