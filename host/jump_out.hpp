// How a function ends the calls that it is inside of, up to one that waits for that. The original does it with setjmp and longjmp; here a C++ exception goes
// up and each function on the way gives back what it holds (docs/superpowers/specs/2026-12-31-last-22-design.md).
//
//     const u32 ended = gt::until_jump(game, place, 0x08B18218u, [&] { read_everything(game, self); });  // 0, or the code of the jump
//     ...
//     gt::jump_out(game, frame, place, 2u, 0x08B17838u); return;                                        // somewhere inside read_everything
//
// `place` is the address of the original's 0x5C bytes of registers: it tells one place from another. The two numbers are the addresses after the original's
// calls. While recompiled code can be on the way (the gate, `--decomp off`), the bytes are filled as setjmp does, so that its longjmp lands here as well.
#pragma once

#include "decomp_registry.hpp"
#include "direct_call.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt {

constexpr std::uint32_t kLongjmp = 0x08B7B34Cu;

// What setjmp (0x08B7B2E4) does: the registers that a function keeps for its caller, in the order of the original's block.
inline void keep_registers(Game &game, std::uint32_t place, std::uint32_t return_address) {
    auto &memory = game.rt.memory();
    const auto &ctx = game.ctx;
    for (unsigned n = 0u; n < 8u; ++n) memory.store32(place + 4u * n, ctx.gpr[16u + n]);
    memory.store32(place + 0x20u, ctx.gpr[29]);
    memory.store32(place + 0x24u, ctx.gpr[30]);
    memory.store32(place + 0x28u, return_address);
    for (unsigned n = 0u; n < 12u; ++n) memory.store32(place + 0x2Cu + 4u * n, std::bit_cast<std::uint32_t>(ctx.fpr[20u + n]));
}

class OpenLanding {
public:
    OpenLanding(std::uint32_t place, std::uint32_t return_address, std::uint32_t stack) : landing_{place, return_address, stack, call_place.landing} {
        call_place.landing = &landing_;
    }
    ~OpenLanding() { call_place.landing = landing_.outer; }
    OpenLanding(const OpenLanding &) = delete;
    OpenLanding &operator=(const OpenLanding &) = delete;

private:
    Landing landing_;
};

// The registers that a function keeps for its caller, as they were: code that a jump leaves half way does not give them back.
class CallersRegisters {
public:
    explicit CallersRegisters(const psprecomp::AllegrexContext &ctx) : fp_(ctx.gpr[30]) {
        for (unsigned n = 0u; n < s_.size(); ++n) s_[n] = ctx.gpr[16u + n];
        for (unsigned n = 0u; n < f_.size(); ++n) f_[n] = ctx.fpr[20u + n];
    }
    void give_back(psprecomp::AllegrexContext &ctx) const {
        for (unsigned n = 0u; n < s_.size(); ++n) ctx.gpr[16u + n] = s_[n];
        for (unsigned n = 0u; n < f_.size(); ++n) ctx.fpr[20u + n] = f_[n];
        ctx.gpr[30] = fp_;
    }

private:
    std::array<std::uint32_t, 8> s_{};
    std::array<float, 12> f_{};
    std::uint32_t fp_;
};

// Runs `body`. 0 when it ends by itself, or the code that a jump_out to `place` inside it gives. `own`: what the original's function had
// in s0, s1... by then, for the block to be the same byte by byte.
template <typename Body>
std::uint32_t until_jump(Game &game, std::uint32_t place, std::uint32_t return_address, Body &&body, std::initializer_list<std::uint32_t> own = {}) {
    const CallersRegisters callers(game.ctx);
    keep_registers(game, place, return_address);
    for (std::uint32_t at = place; const std::uint32_t value : own) game.rt.memory().store32(at, value), at += 4u;
    after_direct_call(game);  // the original's call of setjmp takes its time
    try {
        const OpenLanding open(place, return_address, game.ctx.gpr[29]);
        std::forward<Body>(body)();
    } catch (const JumpedTo &jump) {
        if (jump.place != place) throw;
        callers.give_back(game.ctx);
        return jump.code;
    }
    return 0u;
}

// Ends every call up to the until_jump of `place`. Return right after it: with nobody waiting there in C++ (a case of the gate, or the original's function is
// the one that waits) this goes on in the game's longjmp, as every function that does not come back (throw_call).
inline void jump_out(Game &game, GuestFrame &frame, std::uint32_t place, std::uint32_t code, std::uint32_t return_address) {
    for (const Landing *open = call_place.landing; open != nullptr; open = open->outer) {
        if (open->place != place) continue;
        after_direct_call(game);  // the end of this function and longjmp, as the dispatcher counts them
        after_direct_call(game);
        throw JumpedTo{place, code};
    }
    throw_call(frame, game.ctx, kLongjmp, return_address, {place, code});
}

} // namespace gt
