"""The host's answers to the PSP's system functions, by name: `gt::host::close(file)`.

An answer used to be a piece of code that read its arguments from the processor's registers (`ctx.gpr[4]`) and left the result in another. Now it is a
C++ function with names and types, and what touches the registers is written here from config/platform.tsv: a name in
the table and a function with other types do not compile. Two files, both of this tool:
  host/platform/answers.hpp     the functions, for a person to read and for the game's own code to call
  host/platform/by_number.cpp   takes the arguments from their registers, for who still calls by library and number

Usage (from the repository root):
    .venv/bin/python -m tools.host_names --write
    .venv/bin/python -m tools.host_names --check     exit 1 when a file is not what the table gives
"""

from __future__ import annotations

import argparse
from collections.abc import Collection, Mapping, Sequence
from pathlib import Path
from types import MappingProxyType

from tools.host_answers import answered
from tools.platform_table import AREAS, TABLE, WIDE, Import, read_table

HEADER = Path("host/platform/answers.hpp")
ADAPTERS = Path("host/platform/by_number.cpp")
ABSENT = Path("host/absent_answers.cpp")
# What does more than its answer. The answer is a function like the others; what goes around it is written by hand.
BY_HAND = {"read": "after a read of the disc it gives the turn to another thread (gt_kernel.cpp)"}
# What gives the turn to another thread before it answers: it is not a function that returns.
WAITS = {
    "ctrl_read_buffer_positive": "waits for the next picture (gt_kernel.cpp)",
    "power_set_clock_frequency": "takes 150 ms (gt_kernel.cpp)",
    "utility_load_module": "takes 25 ms (gt_kernel.cpp)",
    "display_wait_vblank": "waits for the next picture (gt_kernel.cpp)",
    "display_wait_vblank_start_cb": "waits for the next picture (gt_kernel.cpp)",
    "mpeg_ringbuffer_put": "a function of the game brings the packets (gt_kernel.cpp)",
    "audio_output_blocking": "waits until the buffer begins to sound (gt_kernel.cpp)",
    "audio_output_panned_blocking": "waits until the buffer begins to sound (gt_kernel.cpp)",
    "audio_output2_output_blocking": "waits as long as the buffer sounds (gt_kernel.cpp)",
    **dict.fromkeys(
        ("unlock_lw_mutex", "lock_lw_mutex", "lock_lw_mutex_cb", "lock_mutex", "unlock_mutex", "wait_semaphore", "signal_semaphore", "delete_semaphore",
         "wait_event_flag", "set_event_flag", "delete_event_flag", "start_thread", "exit_thread", "exit_delete_thread", "terminate_delete_thread",
         "wait_thread_end", "suspend_thread", "resume_thread", "change_thread_priority", "sleep_thread", "sleep_thread_cb", "wakeup_thread", "delay_thread",
         "check_callback"),
        "another thread may go on, with the registers that it had (gt_kernel.cpp)"),
}
_FROM = {"s32": "number", "u32": "word", "s64": "wide", "u64": "wide_bits"}
_WIDTH = 160


def _folded(line: str, indent: str) -> str:
    if len(line) <= _WIDTH:
        return line
    at = line.rindex(", ", 0, _WIDTH - 1) + 1
    return line[:at] + "\n" + _folded(indent + line[at + 1:], indent)


def _called(i: Import) -> str:
    return i.name or f"{i.library} {i.number:08X}"


def declaration(i: Import) -> str:
    text = f"{i.result} {i.cxx}({', '.join(f'{kind} {name}' for kind, name in i.arguments or ())});"
    line = f"{text}  // {_called(i)}"
    return line if len(line) <= _WIDTH else f"// {_called(i)}\n" + _folded(text, " " * 8)


def adapter(i: Import) -> str:
    """The registration of an answer. The arguments are in a0-a3 and t0-t3, registers 4 to 11; one of 64 bits starts in an even register."""
    if i.arguments is None:
        raise ValueError(f"{_called(i)}: nobody published its arguments")
    taken, place = [], 4
    for kind, _ in i.arguments:
        place += place % 2 if kind in WIDE else 0
        taken.append(f"{_FROM[kind]}(registers, {place})")
        place += 2 if kind in WIDE else 1
    if place > 12:
        raise ValueError(f"{_called(i)}: the ninth argument is on the stack")
    call = f"host::{i.cxx}({', '.join(taken)})"
    body = f"{call};" if i.result == "void" else f"give(registers, {call});"
    head = f'    runtime.register_hle("{i.library}", 0x{i.number:08X}u,  // {_called(i)}\n'
    start = f"        [](Runtime &, Registers &{'registers' if 'registers' in body else ''}) {{"
    line = f"{start} {body} }});"
    if len(line) <= _WIDTH:
        return head + line + "\n"
    return head + start + "\n" + _folded(f"            {body}", " " * 16) + "\n        });\n"


def answers_header(table: Mapping[int, Import], chosen: Collection[str] = tuple(AREAS), elsewhere: Collection[str] = ()) -> str:
    areas = [f"// {AREAS[area]}\n" + "".join(declaration(i) + "\n" for _, i in sorted(table.items()) if i.area == area and i.cxx not in elsewhere)
             for area in AREAS if area in chosen]
    return ("// The host's answers to the PSP's system functions. Generated from config/platform.tsv (tools/host_names.py).\n"
            "// An address of the game is a u32; a negative s32 is an error of the PSP.\n#pragma once\n\n#include \"gt/memory.hpp\"\n\n"
            "namespace gt::host {\n\nusing s64 = std::int64_t;\nusing u64 = std::uint64_t;\n\n" + "\n".join(areas) + "\n}  // namespace gt::host\n")


def by_number(table: Mapping[int, Import], chosen: Collection[str], by_hand: Mapping[str, str], elsewhere: Mapping[str, str] = MappingProxyType({})) -> str:
    """`by_hand`: the answer is a function and what takes its arguments is written by hand. `elsewhere`: it is not even a function."""
    mine = [i for _, i in sorted(table.items()) if i.area in chosen]
    where = {**by_hand, **elsewhere}
    if unknown := where.keys() - {i.cxx for i in mine}:
        raise ValueError(f"no function called {', '.join(sorted(unknown))} in these areas")
    lines = "".join(f"    // {_called(i)}: {where[i.cxx]}\n" if i.cxx in where else adapter(i) for i in mine)
    return ("// The host's answers for who calls by library and number: the arguments come from the registers and the result goes back to them.\n"
            "// Generated from config/platform.tsv (tools/host_names.py).\n"
            '#include "platform/by_number.hpp"\n\n#include "platform/answers.hpp"\n\n'
            "namespace gt::host {\nnamespace {\n\nusing psprecomp::Runtime;\nusing Registers = psprecomp::AllegrexContext;\n\n"
            "u32 word(const Registers &registers, unsigned first) { return registers.gpr[first]; }\n"
            "s32 number(const Registers &registers, unsigned first) { return static_cast<s32>(registers.gpr[first]); }\n"
            "[[maybe_unused]] u64 wide_bits(const Registers &registers, unsigned first) { return registers.gpr[first] | static_cast<u64>(registers.gpr[first + 1]) << 32; }\n"
            "s64 wide(const Registers &registers, unsigned first) { return static_cast<s64>(wide_bits(registers, first)); }\n\n"
            "template <class T>\nvoid give(Registers &registers, T result) {\n    registers.set_gpr(2, static_cast<u32>(result));\n"
            "    if constexpr (sizeof(T) == 8) registers.set_gpr(3, static_cast<u32>(static_cast<u64>(result) >> 32));\n}\n\n}  // namespace\n\n"
            "void register_by_number(Runtime &runtime) {\n" + lines + "}\n\n}  // namespace gt::host\n")


def not_functions(table: Mapping[int, Import]) -> dict[str, str]:
    """What the host does not answer with a function that returns, and why."""
    absent = answered(ABSENT.read_text())
    return {**WAITS, **{i.cxx: f"this host does not have it ({ABSENT.name})" for i in table.values() if (i.library, i.number) in absent}}


def by_name(table: Mapping[int, Import]) -> set[str]:
    """The names of the answers that the game's code can call without the registers (tools/platform_names.py)."""
    return {i.cxx for i in table.values() if i.arguments is not None} - not_functions(table).keys() - BY_HAND.keys()


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = parser.add_mutually_exclusive_group(required=True)
    what.add_argument("--write", action="store_true")
    what.add_argument("--check", action="store_true")
    args = parser.parse_args(argv)
    table = read_table(TABLE.read_text())
    elsewhere = not_functions(table)
    wrong = 0
    for path, text in ((HEADER, answers_header(table, elsewhere=elsewhere)), (ADAPTERS, by_number(table, AREAS, BY_HAND, elsewhere))):
        if args.write:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)
        elif not path.exists() or path.read_text() != text:
            print(f"{path}: is not what config/platform.tsv gives; run --write")
            wrong = 1
    return wrong


if __name__ == "__main__":  # pragma: no cover
    raise SystemExit(main())
