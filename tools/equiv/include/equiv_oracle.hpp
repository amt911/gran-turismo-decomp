// The calls of both runs go through the oracle the generated harness defines (tools/equiv/harness.py):
// the original's calls (rewritten by tools/equiv/extract.py) and the decompiled side's call_guest.
#pragma once
#include "psprecomp/runtime.hpp"
#include <cstdint>

namespace gt {
struct GuestResult {
    std::uint32_t v0;
    float f0;
    std::uint32_t v1;      // high word of a 64-bit result
    std::uint32_t a1 = 0;  // $a1 as the callee left it (as in host/guest_call.hpp)
};
}  // namespace gt

// The original's k-th call: `ctx` is the caller's context at the call (arguments in place); the oracle records the
// call and leaves in `ctx` what the callee leaves (results, clobbered temporaries).
void equiv_orig_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target);
// The decompiled side's k-th call: `callee` holds the callee's entry registers (call_guest's copy of the caller).
gt::GuestResult equiv_decomp_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &callee, std::uint32_t target);
