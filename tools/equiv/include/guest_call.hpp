// Verification replacement for host/guest_call.hpp: call_guest routed to the equivalence oracle, with the real
// call_guest's argument rules (a copy of the caller; EABI $a0-$a3, $t0-$t3 and $f12-$f19), and GuestFrame as is.
#pragma once
#include "equiv_oracle.hpp"
#include "psprecomp/runtime.hpp"
#include <cstdint>
#include <exception>
#include <initializer_list>

// The argument registers the current decompiled call passes explicitly (bit n: the n-th of $a0-$a3,$t0-$t3, or of
// $f12-$f19), defined by the generated harness: the oracle compares those whatever their value (review I1).
extern unsigned equiv_explicit_args;
extern unsigned equiv_explicit_fargs;

namespace gt {
struct GuestStopped : std::exception {
    const char *what() const noexcept override { return "call_guest on a stopped runtime"; }
};

inline GuestResult call_guest(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                              std::initializer_list<std::uint32_t> arguments,
                              std::initializer_list<float> float_arguments) {
    psprecomp::AllegrexContext ctx = caller;
    constexpr unsigned kArgumentRegisters[8] = {4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u};
    unsigned next = 0u;
    for (const std::uint32_t argument : arguments) {
        if (next < 8u) ctx.gpr[kArgumentRegisters[next++]] = argument;
    }
    unsigned next_float = 12u;
    for (const float argument : float_arguments) {
        if (next_float <= 19u) ctx.fpr[next_float++] = argument;
    }
    equiv_explicit_args = (1u << next) - 1u;
    equiv_explicit_fargs = (1u << (next_float - 12u)) - 1u;
    const GuestResult result = equiv_decomp_call(rt, ctx, address);
    equiv_explicit_args = 0u;
    equiv_explicit_fargs = 0u;
    // As the real call_guest: the callee's VFPU state reaches the caller (host/guest_call.cpp).
    caller.vfpu = ctx.vfpu;
    caller.vfpu_ctrl = ctx.vfpu_ctrl;
    return result;
}

inline std::uint32_t call_guest(psprecomp::Runtime &rt, psprecomp::AllegrexContext &caller, std::uint32_t address,
                                std::initializer_list<std::uint32_t> arguments) {
    return call_guest(rt, caller, address, arguments, {}).v0;
}

class GuestFrame {
public:
    GuestFrame(psprecomp::AllegrexContext &ctx, std::uint32_t bytes) : ctx_(ctx), saved_sp_(ctx.gpr[29]) {
        ctx_.gpr[29] = (saved_sp_ - bytes) & ~15u;
    }
    ~GuestFrame() { ctx_.gpr[29] = saved_sp_; }
    GuestFrame(const GuestFrame &) = delete;
    GuestFrame &operator=(const GuestFrame &) = delete;
    std::uint32_t at(std::uint32_t offset) const { return ctx_.gpr[29] + offset; }

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_sp_;
};
}  // namespace gt
