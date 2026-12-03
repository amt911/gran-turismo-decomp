"""The verification headers (tools/equiv/include) let ESBMC compile decompiled sources unchanged."""
import re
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
