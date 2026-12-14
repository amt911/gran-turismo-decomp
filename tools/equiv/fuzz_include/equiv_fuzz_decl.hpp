// tools.equiv.fuzz: what the transformed harness calls in the native fuzz runtime (equiv_fuzz_main.cpp). Force-included
// before the harness; spec docs/superpowers/specs/2026-12-14-equiv-fuzz-design.md.
#pragma once
#include <cstdint>
namespace equiv {
struct Ram;
}
void equiv_fuzz_snapshot(unsigned k, const equiv::Ram &m, std::uint32_t sp);
void equiv_fuzz_compare(unsigned k, const equiv::Ram &m, std::uint32_t sp);
void equiv_fuzz_compare_exit(const equiv::Ram &mo, const equiv::Ram &md);
std::uint32_t equiv_fuzz_sp();
void equiv_fuzz_phase(int phase);
void equiv_fuzz_reset_harness();
