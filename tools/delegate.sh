#!/usr/bin/env bash
# tools/delegate.sh [-C DIR] [-t TITLE] PROMPT : hand one decomp task to the delegate LLM (DeepSeek V4.1 Flash through
# OpenRouter, via opencode) and print its final answer. User decisions 2026-11-20 (CLAUDE.md § User decisions, 2026-11-20).
#
# The delegate works like Claude does: full access, in DIR (default: the current directory, normally the caller's own
# worktree), with permissions auto-approved (`opencode run --auto`). It reads AGENTS.md there like any agent; the hard
# limits below are prepended to every prompt as well. Its result is still a draft until the caller's gates pass.
# --standalone: a private server per session, so ending this script ends the session. Without it the session ran on
# in the shared opencode background service after its client was killed, and kept running gates and committing.
# Every session is logged (start and end) to $GT_DELEGATE_LOG so the orchestrating session can tell the user when one is open.
# Exit status: the answer on stdout with 0; 2 when the delegate is unavailable (no credit, auth, rate limit, network,
# empty answer): the caller stops delegating, asks the user, and does the work itself.
# Exit 3 when the session hit GT_DELEGATE_TIMEOUT (seconds, default 7200 since 2026-11-25: draft-only sessions take 10-60 min and one hung 4 h; a batch with gates can set more): not an
# outage, the work so far is in DIR. GT_DELEGATE_MODEL overrides the model.
set -uo pipefail
# A flag left by an out-of-credit session stops new sessions at once (exit 2) until the user tops up and removes it.
dir=$PWD title="gt-delegate"
while getopts "C:t:" o; do case $o in C) dir=$OPTARG ;; t) title=$OPTARG ;; *) exit 64 ;; esac; done
shift $((OPTIND - 1))
[ $# -eq 1 ] && [ -n "$1" ] || { echo "usage: tools/delegate.sh [-C DIR] [-t TITLE] PROMPT" >&2; exit 64; }
model=${GT_DELEGATE_MODEL:-opencode-go/deepseek-v4.1-flash}
# Per-worktree engine (user 2026-11-24: balance opencode-go with an OpenRouter preset): the first line of
# $GT_DELEGATE_ENGINE_DIR/<worktree name> names the model for that worktree, read at each call so it changes without restarts.
ef=${GT_DELEGATE_ENGINE_DIR:-/home/andres/repos/gt-ops/engine}/$(basename "$dir")
[ -z "${GT_DELEGATE_MODEL:-}" ] && [ -s "$ef" ] && model=$(head -1 "$ef")
# The out-of-credit flag is per provider (2026-11-25: an OpenRouter error flagged credit and stopped the opencode-go
# sessions too): /tmp/claude-1000/delegate-no-credit-<provider>, the model's first path part.
case "${GT_DELEGATE_ENGINE:-opencode}" in claude) prov=claude ;; codex) prov=codex ;; *) prov=${model%%/*} ;; esac
nocredit=${GT_DELEGATE_NOCREDIT:-/tmp/claude-1000/delegate-no-credit-$prov}
# the flag expires after an hour: OpenRouter's "Provider returned error" (11 retries) also set it, and that one passes
[ -f "$nocredit" ] && [ $(( $(date +%s) - $(stat -c %Y "$nocredit") )) -gt ${GT_DELEGATE_NOCREDIT_TTL:-3600} ] && rm -f "$nocredit"
[ -f "$nocredit" ] && [ "${GT_DELEGATE_FORCE:-0}" != 1 ] && { echo "delegate: out of credit ($(cat "$nocredit")); remove the flag after topping up" >&2; exit 2; }
log=${GT_DELEGATE_LOG:-/home/andres/repos/gt-ops/out/opencode-sessions.log}
mkdir -p "$(dirname "$log")"
# The session sees an empty /mnt: the rule "do not access /mnt/veracrypt64" was only text, and sessions kept running `find / -name runtime.hpp`
# (seen 2026-12-22; nothing was mounted then). No bwrap, no session.
command -v bwrap > /dev/null || { echo "delegate: bwrap is missing, /mnt cannot be hidden" >&2; exit 2; }
jail=(bwrap --dev-bind / / --tmpfs /mnt --die-with-parent)
limits='Hard limits (they bind you exactly like they bind Claude in this repo; AGENTS.md has the rest):
- Never merge anything, never push main, never force-push. Push only feature branches you were told to push.
- Search only inside this worktree, never `find /` or `grep -r /`. The psprecomp headers (runtime.hpp, allegrex_context.hpp, guest_memory.hpp) are in tools/src/lcs-recomp/include/psprecomp.
- Heavy jobs (recomp, builds, gates, pytest with workers) run inside the gt-heavy.slice memory cgroup (AGENTS.md); builds with clang at -j4.
- You only WRITE code: draft, build, static audits (tools.frame_audit, literal_check, sp_loads, arg_reads), local commit. Do NOT run tools.decomp_gate (no gate, synth, coverage, sabotage): Claude verifies after you.
- Kill only processes you started (no pkill -f). Never commit game data, recompiler output or the local CMakeLists GT_PREBUILT_GENERATED change. Do not access /mnt/veracrypt64.
- Decompiled bodies are hand-written structured C (named locals, G[n] only at the call boundary); a function is done only when its gate passes.

Task:
'
err=$(mktemp); trap 'rm -f "$err"' EXIT
echo "$(date '+%F %T') START pid=$$ dir=$dir title=$title model=$(case "${GT_DELEGATE_ENGINE:-opencode}" in claude) echo "claude/${GT_DELEGATE_CLAUDE_MODEL:-sonnet}" ;; codex) echo "codex/${GT_DELEGATE_CODEX_MODEL:-gpt-6.2-sol}/${GT_DELEGATE_CODEX_EFFORT:-low}" ;; *) echo $model ;; esac)" >> "$log"
if [ "${GT_DELEGATE_ENGINE:-opencode}" = claude ]; then
  # Claude as a drafter (user, 2026-11-20): same draft-only dynamic as the fast delegate, via the Claude Code CLI.
  # No MCP servers and no skills (2026-11-25: every session started ~20 user-scope MCP servers - rea, playwright, shadcn,
  # inkscape... - whose tool definitions went out with every request; the user saw the Sonnet usage climb).
  out=$(cd "$dir" && timeout "${GT_DELEGATE_TIMEOUT:-7200}" "${jail[@]}" claude -p --model "${GT_DELEGATE_CLAUDE_MODEL:-sonnet}" --strict-mcp-config --mcp-config '{"mcpServers":{}}' --disable-slash-commands --dangerously-skip-permissions "$limits$1" 2>"$err")
elif [ "${GT_DELEGATE_ENGINE:-opencode}" = codex ]; then
  # Codex as a drafter (user, 2026-11-25: "dos agentes codex gpt 6.2 sol ... effort low"): no MCP servers (its config has
  # rea, playwright, shadcn...), approvals and sandbox off like the other engines' --auto.
  out=$(cd "$dir" && timeout "${GT_DELEGATE_TIMEOUT:-7200}" codex exec -m "${GT_DELEGATE_CODEX_MODEL:-gpt-6.2-sol}" -c model_reasoning_effort="${GT_DELEGATE_CODEX_EFFORT:-low}" -c 'mcp_servers={}' --dangerously-bypass-approvals-and-sandbox --skip-git-repo-check -C "$dir" "$limits$1" 2>"$err" </dev/null)
else
  out=$(cd "$dir" && timeout "${GT_DELEGATE_TIMEOUT:-7200}" "${jail[@]}" opencode run --standalone --auto -m "$model" --title "$title" "$limits$1" 2>"$err")
fi
rc=$?
echo "$(date '+%F %T') END   pid=$$ rc=$rc title=$title" >> "$log"
[ $rc -eq 124 ] && { echo "delegate session timed out; its work so far is in $dir" >&2; exit 3; }
if [ $rc -ne 0 ] || [ -z "${out//[[:space:]]/}" ]; then
  echo "delegate unavailable (exit $rc): $(tail -3 "$err" | tr '\n' ' ')" >&2
  # Out of credit (OpenRouter 402 / "insufficient credits"): flag it so every loop stops starting sessions.
  if [ $rc -ne 143 ] && [ $rc -ne 137 ] && grep -qiE '\b402\b|insufficient|credit|balance|quota|payment|usage limit|hit your' "$err" <<<"$out"; then
    echo "$(date '+%F %T') $(tail -2 "$err" | tr '\n' ' ')" > "$nocredit"
    echo "$(date '+%F %T') NOCREDIT title=$title" >> "$log"
  fi
  exit 2
fi
[ -f "$nocredit" ] && rm -f "$nocredit"
printf '%s\n' "$out"
