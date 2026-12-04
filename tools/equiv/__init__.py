"""Formal equivalence: prove a decompiled function equal to its recompiled original for all inputs.

Spec: docs/superpowers/specs/2026-12-03-formal-equivalence-design.md. Run as `python -m tools.equiv ADDRESS`.
"""
from pathlib import Path

PACKAGE_DIR = Path(__file__).resolve().parent
REPO = PACKAGE_DIR.parents[1]
INCLUDE_DIR = PACKAGE_DIR / "include"
# The recompiler framework's headers (fetched by tools/setup.sh): the real AllegrexContext.
RECOMP_INCLUDE_DIR = REPO / "tools" / "src" / "lcs-recomp" / "include"
ESBMC = REPO / "tools" / "esbmc" / "release" / "bin" / "esbmc"
