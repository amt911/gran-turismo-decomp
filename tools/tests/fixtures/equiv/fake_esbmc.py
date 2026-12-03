#!/usr/bin/env python3
"""A stand-in for ESBMC in test_equiv_run.py. FAKE_ESBMC picks the behaviour; the arguments say which run it is."""
import os
import subprocess
import sys
import time

mode = os.environ.get("FAKE_ESBMC", "equal")
args = sys.argv[1:]
log = os.environ.get("FAKE_ESBMC_LOG")
if log:
    with open(log, "a") as handle:
        handle.write(" ".join(args) + "\n")
if "--unwinding-assertions" in args:  # as ESBMC 8.8: unwinding assertions are on unless --no-unwinding-assertions
    print("ERROR: Invalid command line: unrecognised option '--unwinding-assertions'")
    sys.exit(1)
complete = "--no-unwinding-assertions" not in args
twin = "-DEQUIV_SABOTAGE" in args or "-DEQUIV_REACH" in args
trace = "--result-only" not in args
SUCCESS, FAILURE = "VERIFICATION SUCCESSFUL", "VERIFICATION FAILED"

if mode == "sleep":
    child = subprocess.Popen(["sleep", "60"])
    with open(os.environ["FAKE_PIDFILE"], "w") as handle:
        handle.write(str(child.pid))
    time.sleep(60)
elif mode == "parse_error":
    print("Parsing h.cpp\nh.cpp:3:5: error: use of undeclared identifier 'call_here'\nPARSING ERROR")
    sys.exit(6)
elif mode == "crash":
    print("ERROR: uncaught exception [bitwuzla]: invalid call")
    sys.exit(70)
elif mode == "different":
    if trace:
        print("Building error trace\n" + "State 1 file h.cpp line 1\n  x = 1\n" * 20000)
        print('Violated property:\n  file h.cpp line 900 column 5 function main\n'
              '  assertion co.gpr[2] == cd.gpr[2] && "equiv: v0"\n')
    print(FAILURE)
    sys.exit(1)
elif mode == "vacuous":
    print(SUCCESS)
else:  # equal, bounded
    if twin:
        print(FAILURE)
        sys.exit(1)
    if complete and mode == "bounded":
        print("unwinding assertion loop 3\n" + FAILURE)
        sys.exit(1)
    print(SUCCESS)
