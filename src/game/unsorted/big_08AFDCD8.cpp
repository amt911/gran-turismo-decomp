// 0x08AFDCD8 (a0 = object, a1..a3 / t1 / t3 = passed on, t0 = the vector table, t2 = the other object; stack +0 =
// the slot index of the other object, +4 = an in/out word the record creator writes, +8 = a mask of vector indices to
// skip), rewritten from the asm. Walks the vector-index pairs of the other object's slot (other[0xD8] + index * 0x200 +
// 0x80, the 5-bit count at +0x1FC, the pairs from +0x1C0): a pair with either index masked is skipped; otherwise a
// segment is built from the two table vectors (0x08C45F44, 0x08C46658), 0x08B032A8 and 0x08B036F8 place it, the
// parameter at frame + 0x2C is clamped into [frame + 0x20, frame + 0x24], a placement is built from the object's and
// the other's frames (the 0x08C45EA8 ... 0x08BAC428 chain) and 0x08B01F0C creates the record: a 0 answer ends the
// walk, otherwise the record's +0x30 / +0x24 / +0x28 / +0x2C are filled from the two objects' bodies (+0xD8). v0 is
// the word at stack +4 on every exit. Several of the helper calls take or return an 8-byte pair in a1/a2 and v0/v1.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AFDCD8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void copy_word(Runtime &rt, u32 to, u32 from) { put(rt, to, word(rt, from)); }

} // namespace
} // namespace big_08AFDCD8
} // namespace gt::game

