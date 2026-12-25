"""The verification headers (tools/equiv/include) let ESBMC compile decompiled sources unchanged."""
import re
import shutil
import subprocess
from pathlib import Path

import pytest

from tools import equiv

FIXTURES = Path(__file__).parent / "fixtures" / "equiv"
REPO = Path(__file__).resolve().parents[2]

needs_esbmc = pytest.mark.skipif(not (equiv.ESBMC.exists() and equiv.RECOMP_INCLUDE_DIR.is_dir()),
                                 reason="ESBMC or lcs-recomp missing (tools/setup.sh --with-equiv)")


def parse_only(source: Path) -> None:
    result = subprocess.run(
        [str(equiv.ESBMC), str(source), "--std", "c++20", "-I", str(equiv.INCLUDE_DIR),
         "-I", str(REPO / "include"), "-I", str(equiv.RECOMP_INCLUDE_DIR), "--parse-tree-only"],
        capture_output=True, text=True, timeout=300)
    assert result.returncode == 0, result.stdout[-2000:] + result.stderr[-2000:]
    output = result.stdout + result.stderr
    assert not re.search(r":\d+:\d+: error:", output) and "PARSING ERROR" not in output, output[-2000:]


@needs_esbmc
def test_decompiled_fixture_parses_with_verification_headers():
    parse_only(FIXTURES / "decomp_min.cpp")


@needs_esbmc
def test_recompiler_helpers_parse_with_verification_headers():
    # FPU condition and conversion (the real AllegrexContext), lwl/swr (the verification GuestMemory)
    parse_only(FIXTURES / "orig_min.cpp")


def test_include_dir_holds_the_runtime_replacements():
    for header in ("psprecomp/runtime.hpp", "guest_call.hpp", "decomp_registry.hpp", "equiv_oracle.hpp"):
        assert (equiv.INCLUDE_DIR / header).is_file(), header


VAR_FRAME_PROGRAM = r"""
#include "guest_call.hpp"
#include <cstdio>
int main() {
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = 0x09F00000u;
    {
        gt::GuestVarFrame frame(ctx, 0x74u);
        const std::uint32_t fixed = ctx.gpr[29], block = frame.alloca_bytes(0x21u, 0x1Eu, 4u);
        std::printf("%08X %08X %08X %08X %08X ", fixed, frame.base(), block, ctx.gpr[29], frame.at(0x10u));
    }
    std::printf("%08X\n", ctx.gpr[29]);
}
"""


def frame_members(header: Path, name: str) -> set[str]:
    body = re.search(rf"^class {name} \{{\n(.*?)^\}};", header.read_text(), re.S | re.M)
    assert body, f"{header}: no class {name}"
    return set(re.findall(r"^    [\w:]+ (\w+)\(", body[1].split("private:")[0], re.M))


def test_verification_frames_offer_the_members_of_the_host_ones():
    # A body that ends in a throw is not provable here (the original runs on past its last call), so the two members
    # that only a throw uses stay out: such a body does not compile and its verdict is UNKNOWN.
    host, copy = REPO / "host" / "guest_call.hpp", equiv.INCLUDE_DIR / "guest_call.hpp"
    for name in ("GuestFrame", "GuestVarFrame"):
        assert frame_members(host, name) - {"release", "leave_by_throw"} == frame_members(copy, name), name


@pytest.mark.skipif(shutil.which("clang++") is None or not equiv.RECOMP_INCLUDE_DIR.is_dir(),
                    reason="clang++ or lcs-recomp missing")
def test_the_run_time_frame_keeps_its_base_while_the_stack_pointer_moves(tmp_path):
    source, program = tmp_path / "frame.cpp", tmp_path / "frame"
    source.write_text(VAR_FRAME_PROGRAM)
    subprocess.run(["clang++", "-std=c++20", "-w", "-I", str(equiv.INCLUDE_DIR), "-I", str(equiv.RECOMP_INCLUDE_DIR),
                    str(source), "-o", str(program)], check=True, timeout=300)
    output = subprocess.run([str(program)], capture_output=True, text=True, check=True, timeout=60).stdout.split()
    # 0x09F00000 - 0x74, down to 16; then - ((0x21 + 0x1E) & ~15); the entry sp comes back at the end
    assert output == ["09EFFF80", "09EFFF80", "09EFFF50", "09EFFF50", "09EFFF90", "09F00000"]
