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
elif mode == "nan_hazard":  # proves, twins fail, but a float operation can see a NaN (the --nan-check run)
    if twin or "--nan-check" in args:
        print(FAILURE)
        sys.exit(1)
    print(SUCCESS)
elif mode == "different":
    bounds = {a.split("=")[0]: int(a.split("=")[1]) for a in args if a.startswith(("-DEQUIV_ONLY_LO=", "-DEQUIV_ONLY_HI="))}
    failing = int(os.environ.get("FAKE_FAILING_ID", "2"))
    if bounds and not bounds["-DEQUIV_ONLY_LO"] <= failing < bounds["-DEQUIV_ONLY_HI"]:
        print(SUCCESS)
        sys.exit(0)
    print(FAILURE)
    sys.exit(1)
elif mode in ("table_only", "table_and_more", "table_unclear"):
    # a different verdict whose only cause is the out-of-table lookup (the twin that prunes it passes)
    if "-DEQUIV_NO_TABLE_FAIL" in args:
        if mode == "table_unclear":
            time.sleep(60)
        print(FAILURE if mode == "table_and_more" else SUCCESS)
        sys.exit(1 if mode == "table_and_more" else 0)
    print(FAILURE)
    sys.exit(1)
elif mode == "loopy":  # a loop needs 20 trips: the end is reachable only from --unwind 20
    unwind = int(args[args.index("--unwind") + 1])
    if ("-DEQUIV_REACH" in args and unwind >= 20) or "-DEQUIV_SABOTAGE" in args:
        print(FAILURE)
        sys.exit(1)
    print(SUCCESS)
elif mode == "helper_loops":
    # a helper's fixed loops (7: its constructor, 8: its destructor, only reached once 7 is past) need FAKE_TRIPS + 1
    # passes, 9 by default, or they block the end; data loop 3 is always cut (symbolic trips) and the proof runs out
    # of memory above 8, as a loop with a call per trip
    passes = int(os.environ.get("FAKE_TRIPS", "8")) + 1
    unwind = int(args[args.index("--unwind") + 1])
    limits = dict(item.split(":") for item in args[args.index("--unwindset") + 1].split(",")) \
        if "--unwindset" in args else {}
    limit = {loop: int(limits.get(str(loop), unwind)) for loop in (3, 7, 8)}
    print(f"Not unwinding loop 3 iteration {limit[3]}   file h.cpp line 4 function data", file=sys.stderr)
    blocked = next((loop for loop in (7, 8) if limit[loop] < passes), None)
    if blocked is not None:
        print(f"Not unwinding loop {blocked} iteration {limit[blocked]}   file h.cpp line 9 function helper",
              file=sys.stderr)
    if limit[3] > 8 and not twin:  # the data loop past 8: the proof runs out of memory
        print("Encoding remaining VCC(s) using bit-vector/floating-point arithmetic")
        sys.exit(137)
    if twin and blocked is None:
        print(FAILURE)
        sys.exit(1)
    print(SUCCESS)
elif mode == "many_calls":  # 33 calls: the end is reachable only with the oracle's call bound at 64
    if ("-DEQUIV_REACH" in args and "-DEQUIV_MAX_CALLS=64" in args) or "-DEQUIV_SABOTAGE" in args:
        print(FAILURE)
        sys.exit(1)
    print(SUCCESS)
elif mode == "nap":  # waits without using the CPU (a run stopped or starved by a verdict), then proves
    time.sleep(float(os.environ.get("FAKE_NAP", "3")))
    if twin:
        print(FAILURE)
        sys.exit(1)
    print(SUCCESS)
elif mode == "spin":  # burns CPU forever
    while True:
        pass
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
