// Big function 0x089164E8 (a0 = a holder whose word +4 is a source object, a1 = four float quads out, f12 = a
// parameter): builds a camera-like basis from two reads of the source (0x088D32E0), normalizes it and fills the
// four 16-byte rows at a1 with fixed corner values transformed by that matrix (0x08B4A774).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089164E8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;


// A `jal`: afterwards v0 / v1 / f0 are the callee's.
float call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// s0..s6 and f20..f22 of the caller, put back on scope exit.
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 7u; ++i) s_[i] = ctx.gpr[16u + i];
        for (unsigned i = 0u; i < 3u; ++i) f_[i] = ctx.fpr[20u + i];
    }
    ~Saved() {
        for (unsigned i = 0u; i < 7u; ++i) ctx_.gpr[16u + i] = s_[i];
        for (unsigned i = 0u; i < 3u; ++i) ctx_.fpr[20u + i] = f_[i];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s_[7];
    float f_[3];
};

} // namespace
} // namespace big_089164E8
} // namespace gt::game

