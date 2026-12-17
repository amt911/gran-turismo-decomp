# Extra routes: recorded routes below the gate's threshold (short design)

Status: approved by the user in the chat, 2026-12-04 ("venga vale").

## Why

The user records pad routes by playing (`tools/record_route.sh`). A route joins the gate's `ROUTES` only when it reaches
at least 20 functions no gate route reaches. Every gate route runs in every verdict, so a route that adds 10 makes all
verdicts slower for little. Without a place to keep it, though, a recording and the functions only it reaches were lost:
`challenge_pass` reaches 10.

## Decision

- A route that replays (`tools.pad_record check`) but reaches fewer than 20 new functions is kept as an **extra route**.
  `tools.pad_record reach NAME --write` writes `config/extra_routes/NAME.txt`. Its first line gives `seconds=` (the
  script's end plus 10 %, as `ROUTES`), and the rest lists the runtime addresses it reaches that no gate route does.
- A gate (`fast`, `full`, the route `sabotage` and `coverage`) adds an extra route only when it installs one of the
  route's functions (`--only`), or when it installs every function. A PR that changes shared code runs every function,
  so it runs every extra route as well. The verdict needs no change: it already passes `--only` for decomp-only PRs.
- Extra routes are not run by the synthetic gate or the probe baseline.

## Approaches considered

1. **Extra routes chosen by the functions a gate installs (chosen).** Only the PR that needs a route pays for it, and
   no recording is lost.
2. Lower the threshold. Every verdict would pay for every small route.
3. Prove those functions formally instead (`tools.equiv`). This stays available, but it does not help with what the
   model leaves out, such as the VFPU or register jumps.

## Left to the builder

`tools.decomp_gate report TAG` re-reads only the gate's own routes. A re-report of a run with extra routes leaves them
out (a smaller report, never a false failure).
