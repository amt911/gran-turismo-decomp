// 0x08B296C8: xors a byte range with a 0x40-byte keystream block (a stream cipher update), written from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B296C8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// func_08B296C8(object = a0, start = a1, length = a2, a3 unused, key_offset = t0, word = t1): 0x08B2933C(object,
// word << 26, (key_offset >> 6) | (word << 26), word >> 6) and 0x08B2936C(object, sp) set up a 0x40-byte keystream
// on the stack; every byte of [start, start + length) is xored with keystream[key_offset & 0x3F], wrapping through
// 0x08B29348(object) / 0x08B2936C(object, sp) each 0x40. v0 is sp + the keystream index, or 0 when the range is empty.
// v1 is the last byte stored, or what 0x08B2936C left when it ran after that store (or the range is empty).
void func_08B296C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 start = ctx.gpr[5];
    const u32 length = ctx.gpr[6];
    const u32 key_offset = ctx.gpr[8];
    const u32 word_ = ctx.gpr[9];
    GuestFrame frame(ctx, 0x60u);
    const u32 end = start + length;
    (void)call(rt, ctx, 0x08B2933Cu, {self, word_ << 26, (key_offset >> 6) | (word_ << 26), word_ >> 6});
    const auto refill = [&] {
        const GuestResult result = call_guest(rt, ctx, 0x08B2936Cu, {self, frame.at(0u)}, {});
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    };
    refill();
    u32 index = key_offset & 0x3Fu;
    if (!(start < end)) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 cursor = start;
    do {
        const u32 key = rt.memory().load8(frame.at(0u) + index);
        const u32 mixed = rt.memory().load8(cursor) ^ key;
        ++index;
        rt.memory().store8(cursor, static_cast<u8>(mixed));
        ctx.gpr[3] = mixed;
        ++cursor;
        if (!(index < 0x40u)) {
            (void)call(rt, ctx, 0x08B29348u, {self, key, index});
            refill();
            index = 0u;
        }
    } while (cursor != end);
    ctx.gpr[2] = frame.at(0u) + index;
}

} // namespace
} // namespace big_08B296C8
} // namespace gt::game

GT_DECOMP(0x08B296C8u, gt::game::big_08B296C8::func_08B296C8, gt::ReturnKind::Word);
