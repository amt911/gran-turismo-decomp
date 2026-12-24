"""tools/verdict.sh: the gate and synthetic CPU sets come from GT_GATE_CPUS / GT_SYNTH_CPUS (desktop halves by default).

Runs the script with `taskset` and the heavy steps replaced by stubs that record their arguments, in a scratch tree."""
import os
import re
import subprocess
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def run_verdict(tmp_path: Path, env_extra: dict[str, str], fail_fetches: int = 0, scope: str = "synthetic",
                keep_scope: bool = False, gate_has_only: bool = True, keep_pytest: bool = False,
                left: dict[str, str] | None = None, written: dict[str, str] | None = None, printed: list[str] | None = None) -> list[str]:
    tree = tmp_path / "tree"
    bindir = tmp_path / "bin"
    bindir.mkdir()
    calls = tmp_path / "calls.txt"
    # A tree that is a git repo with an origin branch, so the script's fetch/checkout succeed.
    origin = tmp_path / "origin"
    subprocess.run(["git", "init", "-q", "-b", "main", str(origin)], check=True)
    subprocess.run(["git", "-C", str(origin), "-c", "user.email=t@t", "-c", "user.name=t", "commit", "-q", "--allow-empty", "-m", "x"], check=True)
    subprocess.run(["git", "clone", "-q", str(origin), str(tree)], check=True)
    for name in ("taskset", "systemd-run", "ctest", "cmake"):
        stub = bindir / name
        stub.write_text(f'#!/bin/sh\necho "{name} $*" >> {calls}\n'
                        + (f'echo "jobs=${{GT_SYNTH_JOBS:-unset}} $*" >> {calls}.jobs\n' if name == "taskset" else ""))
        stub.chmod(0o755)
    if fail_fetches:  # a git that fails its first N fetches, as a concurrent verdict's ref lock does (verdict 615)
        real_git = subprocess.run(["sh", "-c", "command -v git"], capture_output=True, text=True, check=True).stdout.strip()
        count = tmp_path / "fetches"
        git = bindir / "git"
        git.write_text(f'#!/bin/sh\nif [ "$1" = fetch ]; then n=$(cat {count} 2>/dev/null || echo 0); echo $((n + 1)) > {count}\n'
                       f'  [ "$n" -lt {fail_fetches} ] && {{ echo "error: cannot lock ref" >&2; exit 1; }}; fi\nexec {real_git} "$@"\n')
        git.chmod(0o755)
    (tree / "tools").mkdir()
    # the tree's decomp_gate.py: verdict.sh passes `full --only` only when it has the argument
    (tree / "tools" / "decomp_gate.py").write_text('full.add_argument("--only")\n' if gate_has_only else "")
    for name in ("setup.sh", "cpu_lock.sh", "pad_route.sh"):
        stub = tree / "tools" / name
        # cpu_lock.sh records the boot route's GT_PAD_EXIT_AFTER (the boot runs through it)
        record = f'echo "cpu_lock exit_after=${{GT_PAD_EXIT_AFTER:-unset}} $*" >> {calls}\n' if name == "cpu_lock.sh" else ""
        stub.write_text(f"#!/bin/sh\n{record}exit 0\n")
        stub.chmod(0o755)
    venv = tree / ".venv" / "bin"
    venv.mkdir(parents=True)
    for name in ("python", "pytest"):
        stub = venv / name
        # tools.verdict_scope answers `scope` ("synthetic" by default) so the synthetic groups run too
        stub.write_text(f'#!/bin/sh\ncase "$*" in *verdict_scope*) echo "scope $*" >> {calls}; echo "{scope}";; esac\nexit 0\n')
        stub.chmod(0o755)
    (tree / "game_files" / "UCES01245-GAMEDAT").mkdir(parents=True)
    # logs an earlier verdict of the same PR left (`left`), and those this run's synthetic groups write (`written`)
    analysis = tree / "recomp" / "analysis"
    analysis.mkdir(parents=True)
    for name, text in (left or {}).items():
        (analysis / name).write_text(text)
    for name, text in (written or {}).items():
        (tmp_path / name).write_text(text)
        with (bindir / "taskset").open("a") as stub:
            stub.write(f'case "$*" in *"decomp_gate synth "*) cp {tmp_path / name} {analysis / name};; esac\n')
    # The caller's own GT_GATE_CPUS / GT_SYNTH_CPUS / GT_VERDICT_SCOPE must not leak in (the runners export them: verdicts
    # 580 and 846).
    base = {k: v for k, v in os.environ.items() if k not in ("GT_GATE_CPUS", "GT_SYNTH_CPUS", "GT_VERDICT_SCOPE", "GT_SYNTH_JOBS", "GT_VERIFY_SYNTH_GROUPS")}
    env = dict(base, PATH=f"{bindir}:{os.environ['PATH']}", GT_VERIFY_TREE=str(tree), **env_extra)
    run = subprocess.run(["bash", str(REPO / "tools" / "verdict.sh"), "main", "t"], env=env, cwd=tree, capture_output=True, text=True, timeout=60)
    if printed is not None:
        printed += run.stdout.splitlines()
    lines = calls.read_text().splitlines() if calls.exists() else []
    gates = [line for line in lines if line.startswith("taskset") and (keep_pytest or ".venv/bin/pytest" not in line)]
    return gates + [line for line in lines if keep_scope and line.startswith("scope ")]


def test_defaults_split_the_desktop(tmp_path):
    lines = run_verdict(tmp_path, {})
    # gate + eleven scenes, one at a time (every function installed), each on all the CPUs with a worker per CPU: the gate waits for
    # them. With 35,987 functions two scenes of six workers met the 30-minute lock cap (verdict 1604).
    gate = [line for line in lines if "decomp_gate full" in line]
    synth = [line for line in lines if "decomp_gate full" not in line]
    assert len(gate) == 1 and gate[0].startswith("taskset -c 6-11,18-23 ")
    cpus = os.cpu_count()
    assert len(synth) == 11 and all(line.startswith(f"taskset -c 0-{cpus - 1} ") for line in synth)
    jobs = [line for line in (tmp_path / "calls.txt.jobs").read_text().splitlines() if "decomp_gate synth" in line]
    assert len(jobs) == 11 and all(line.startswith(f"jobs={cpus} ") for line in jobs)


def test_a_scoped_verdict_keeps_the_halves_and_the_default_workers(tmp_path):
    synth = [line for line in run_verdict(tmp_path, {}, scope="only 2") if "decomp_gate synth" in line]
    assert len(synth) == 3 and all(line.startswith("taskset -c 0-5,12-17 ") for line in synth)
    assert all(line.startswith("jobs=unset ") for line in (tmp_path / "calls.txt.jobs").read_text().splitlines())


def test_overlapped_full_scenes_stay_off_the_gates_cpus(tmp_path):
    synth = [line for line in run_verdict(tmp_path, {"GT_VERIFY_OVERLAP": "1"}) if "decomp_gate synth" in line]
    assert len(synth) == 11 and all(line.startswith("taskset -c 0-5,12-17 ") for line in synth)


def test_environment_overrides_both_sets(tmp_path):
    lines = run_verdict(tmp_path, {"GT_GATE_CPUS": "0-11", "GT_SYNTH_CPUS": "0-11"})
    assert len(lines) == 12 and all(line.startswith("taskset -c 0-11 ") for line in lines)


def test_a_failed_fetch_is_retried(tmp_path):
    # two verdicts share one object store; a fetch that loses the ref lock must not end the verdict as "no branch"
    assert len(run_verdict(tmp_path, {"GT_FETCH_RETRY_S": "0"}, fail_fetches=2)) == 12


def test_a_fetch_that_keeps_failing_still_stops(tmp_path):
    assert run_verdict(tmp_path, {"GT_FETCH_RETRY_S": "0"}, fail_fetches=9) == []


def test_synth_groups_override(tmp_path):
    # GT_VERIFY_SYNTH_GROUPS replaces the scene groups: one group, one synthetic taskset line
    lines = run_verdict(tmp_path, {"GT_VERIFY_SYNTH_GROUPS": "dealer,race"})
    assert len(lines) == 2 and "GT_SYNTH_ROUTE" not in lines[1]


def test_boot_budget_defaults_to_600_and_is_overridable(tmp_path):
    text = (REPO / "tools" / "verdict.sh").read_text()
    assert 'tools/pad_route.sh save_garage "${GT_VERIFY_BOOT_SECONDS:-600}"' in text


def test_boot_ends_a_minute_after_the_script(tmp_path):
    # The boot check passes on "script done"; without GT_PAD_EXIT_AFTER the route idled to its wall-clock budget
    # (verdict 837: script done at 6 min of game, the step took 20 min).
    run_verdict(tmp_path, {})
    boot = [line for line in (tmp_path / "calls.txt").read_text().splitlines() if line.startswith("cpu_lock") and "verdict boot" in line]
    assert len(boot) == 1 and boot[0].startswith("cpu_lock exit_after=3600 ")


def test_boot_exit_after_can_be_overridden(tmp_path):
    run_verdict(tmp_path, {"GT_VERIFY_BOOT_EXIT_AFTER": "60"})
    boot = [line for line in (tmp_path / "calls.txt").read_text().splitlines() if line.startswith("cpu_lock") and "verdict boot" in line]
    assert len(boot) == 1 and boot[0].startswith("cpu_lock exit_after=60 ")


def test_synth_installs_every_function_by_default(tmp_path):
    synth = [line for line in run_verdict(tmp_path, {}) if "decomp_gate synth" in line]
    assert len(synth) == 11 and not any("--only" in line for line in synth)


def test_synth_installs_only_the_prs_functions_when_the_scope_says_so(tmp_path):
    # tools.verdict_scope "only N": the PR changes only decomp sources / shapes, so each group installs that list
    synth = [line for line in run_verdict(tmp_path, {}, scope="only 2") if "decomp_gate synth" in line]
    assert len(synth) == 3 and all(re.search(r"--only @\S*synth_only\.txt", line) for line in synth)


def test_skip_scope_runs_no_synth(tmp_path):
    assert [line for line in run_verdict(tmp_path, {}, scope="skip") if "decomp_gate synth" in line] == []


def test_scope_tool_can_come_from_the_verdict_branch(tmp_path):
    lines = run_verdict(tmp_path, {"GT_VERDICT_SCOPE": "/x/verdict_scope.py"}, keep_scope=True)
    scope = [line for line in lines if line.startswith("scope ")]
    assert len(scope) == 1 and scope[0].startswith("scope /x/verdict_scope.py origin/main HEAD --only-file ")


def test_scope_tool_defaults_to_the_trees_module(tmp_path):
    scope = [line for line in run_verdict(tmp_path, {}, keep_scope=True) if line.startswith("scope ")]
    assert len(scope) == 1 and scope[0].startswith("scope -m tools.verdict_scope origin/main HEAD --only-file ")


def test_gate_installs_only_the_prs_functions_when_the_scope_says_so(tmp_path):
    gate = [line for line in run_verdict(tmp_path, {}, scope="only 2") if "decomp_gate full" in line]
    assert len(gate) == 1 and re.search(r"decomp_gate full vt --only @\S*synth_only\.txt", gate[0])


def test_gate_installs_every_function_otherwise(tmp_path):
    for scope in ("synthetic", "skip"):
        (tmp_path / scope).mkdir()
        gate = [line for line in run_verdict(tmp_path / scope, {}, scope=scope) if "decomp_gate full" in line]
        assert len(gate) == 1 and "--only" not in gate[0], scope


def test_gate_keeps_every_function_when_the_tree_cannot_take_only(tmp_path):
    gate = [line for line in run_verdict(tmp_path, {}, scope="only 2", gate_has_only=False) if "decomp_gate full" in line]
    assert len(gate) == 1 and "--only" not in gate[0]


def test_pytest_runs_on_the_synthetic_cpus(tmp_path):
    """pytest runs beside the synthetic groups and the gate (about 4 min less per verdict), on the synthetic CPUs."""
    lines = run_verdict(tmp_path, {}, keep_pytest=True)
    pytest = [line for line in lines if ".venv/bin/pytest" in line]
    assert len(pytest) == 1 and pytest[0].startswith("taskset -c 0-5,12-17 ")


def test_full_scope_gate_waits_for_the_synthetic_groups(tmp_path):
    """Every function installed: the groups take up to ~30 min, so the gate waits for them (verdict 846 lost three
    groups to the lock cap beside the gate)."""
    lines = [line for line in run_verdict(tmp_path, {}, scope="synthetic") if "decomp_gate" in line]
    assert [("full" in line) for line in lines] == [False] * 11 + [True]


OLD = "[decomp] gt::game::func_08B10598 @0x08B10598: compared 3, equal 1, mismatched 2, not comparable 1\n"
NEW = "[decomp] gt::game::func_0893CF04 @0x0893CF04: compared 3, equal 2, mismatched 1, not comparable 13\n"


def test_a_synthetic_group_counts_its_own_scenes_only(tmp_path):
    """The scene `challenge` and the route `challenge_pass` share a prefix: verdict 1617 reported a mismatch of the route."""
    printed: list[str] = []
    run_verdict(tmp_path, {"GT_VERIFY_SYNTH_GROUPS": "garage,challenge challenge"}, printed=printed,
                written={"gt_diff_vt_challenge_challenge.log": NEW, "gt_diff_vt_garage_challenge.log": NEW, "gt_diff_vt_challenge_pass.log": OLD})
    assert [line.strip() for line in printed if line.startswith("mismatched:")] == ["mismatched: @0x0893CF04"] * 2


def test_logs_of_an_earlier_verdict_of_the_pr_are_gone(tmp_path):
    """A group that never starts must not be reported with the log the PR's earlier verdict left."""
    printed: list[str] = []
    run_verdict(tmp_path, {"GT_VERIFY_SYNTH_GROUPS": "challenge"}, printed=printed,
                left={"gt_diff_vt_challenge_challenge.log": OLD + "[decomp] synthetic: 5 functions in 3 s\n", "gt_diff_vt2_race.log": OLD})
    assert [line.strip() for line in printed if line.startswith(("mismatched:", "[decomp]"))] == ["mismatched:"]
    assert (tmp_path / "tree/recomp/analysis/gt_diff_vt2_race.log").exists()  # another PR's logs stay
