// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built object, config/synth_corpus/088AE77C.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088AE77C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original's `jal` sets them (a0-a3, t0-t3 in order);
// v0 / v1 / f0 afterwards are the callee's, as after the call.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers a function keeps live, given back when it returns (its epilogue reloads them).
class SavedRegs {
public:
    SavedRegs(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            entry_[count_].reg = reg;
            if (reg < 32u) entry_[count_].value = ctx.gpr[reg];  // (the draft's ?: promoted a gpr to float and rounded s0)
            else entry_[count_].value = std::bit_cast<u32>(ctx.fpr[reg - 32u]);
            ++count_;
        }
    }
    ~SavedRegs() {
        for (unsigned i = count_; i > 0u; --i) {
            if (entry_[i - 1u].reg < 32u) ctx_.gpr[entry_[i - 1u].reg] = entry_[i - 1u].value;
            else ctx_.fpr[entry_[i - 1u].reg - 32u] = std::bit_cast<float>(entry_[i - 1u].value);
        }
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    struct Entry {
        unsigned reg;
        u32 value;  // float registers keep their bits
    };
    AllegrexContext &ctx_;
    Entry entry_[24]{};
    unsigned count_;
};

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call with float arguments ($f12, $f13, ...) and/or a float result; $f0 / v0 afterwards are the
// callee's.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
float slot(Runtime &rt, const GuestFrame &frame, u32 offset) { return float_at(rt, frame.at(offset)); }
void put_slot(Runtime &rt, const GuestFrame &frame, u32 offset, float value) { put_float(rt, frame.at(offset), value); }



} // namespace
} // namespace big_088AE77C
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_088AE77C::name, gt::ReturnKind::kind)
