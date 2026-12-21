// Big function 0x08C77F9C (a0 = a buffered output stream, a1 = the characters, a2 = their count): the stream's
// `xsputn`-style write. The stream's holder at +0x90 (a null one throws through 0x08B5A9FC) answers a question through
// its vtable slot 0x18. Unless the holder answers yes AND the stream is in the "converting" mode (flag 0x10 of +0x2C)
// AND the byte at +0x81 is clear, the characters go through the buffered writer 0x08C73160(stream, text, count) and
// its result is returned.
// In the converting mode the writable room is min(0x400, free) where free is the span +0x14..+0x18 (or, with the byte at
// +0x82 clear and the word at +0x7C >= 2, that word - 1). A count below that room is buffered as above. Otherwise the
// characters, together with the pending ones between +0x10 and +0x14, go through the codec writer 0x08B617E4 (a0 =
// stream + 0x24 locale slot, a1 = pending start, a2 = pending size, a3 = text, t0 = count). When it did not accept
// everything, the answer is how many of the new characters it took (0 when it took fewer than the pending ones); when it
// did, the buffer pointers +4 / +8 / +0xC are reset to the word at +0x78 and the pending span is reset (+0x10 /
// +0x14 = +0x78, +0x18 = +0x78 + (+0x7C) - 1 and the byte at +0x82 = 1 when +0x7C >= 2 in the converting mode, otherwise
// all three zero and the byte at +0x82 = 1), and the answer is again the count of new characters accepted.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C77F9C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kBufferedWrite = 0x08C73160u;
constexpr u32 kCodecWrite = 0x08B617E4u;
constexpr u32 kThrow = 0x08B5A9FCu;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_08C77F9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);

    const u32 converting = word(rt, self + 0x2Cu) & 0x10u;
    const u32 holder = word(rt, self + 0x90u);
    if (holder == 0u) {
        (void)call_set(rt, ctx, kThrow, {holder});
        return;
    }
    const u32 yes = call_indirect(rt, ctx, word(rt, word(rt, holder) + 0x18u), {holder});
    bool buffered = (yes == 0u) || (converting == 0u);
    if (!buffered) buffered = rt.memory().load8(self + 0x81u) != 0u;
    if (!buffered) {
        const u32 pending_end = word(rt, self + 0x14u);
        const u32 room_span = word(rt, self + 0x18u) - pending_end;
        const u32 limit_slot = frame.at(0u);
        const u32 room_slot = frame.at(4u);
        put(rt, limit_slot, 0x400u);
        put(rt, room_slot, room_span);
        if (rt.memory().load8(self + 0x82u) == 0u) {
            const u32 reserve = word(rt, self + 0x7Cu);
            if (reserve >= 2u) put(rt, room_slot, reserve - 1u);
        }
        const s32 room = static_cast<s32>(word(rt, room_slot));
        const s32 limit = (room < 0x400) ? room : 0x400;
        if (static_cast<s32>(count) < limit) {
            buffered = true;
        } else {
            const u32 pending_start = word(rt, self + 0x10u);
            const u32 pending = pending_end - pending_start;
            const u32 written = call_set(rt, ctx, kCodecWrite, {self + 0x24u, pending_start, pending, text, count});
            const auto accepted = [&]() -> u32 {
                return (static_cast<s32>(pending) < static_cast<s32>(written)) ? written - pending : 0u;
            };
            if (written != count + pending) {
                ctx.gpr[2] = accepted();
                return;
            }
            const u32 base = word(rt, self + 0x78u);
            put(rt, self + 4u, base);
            put(rt, self + 8u, base);
            put(rt, self + 0xCu, base);
            if ((word(rt, self + 0x2Cu) & 0x10u) != 0u && word(rt, self + 0x7Cu) >= 2u) {
                const u32 reserve = word(rt, self + 0x7Cu);
                put(rt, self + 0x18u, base + reserve - 1u);
                put(rt, self + 0x14u, base);
                put(rt, self + 0x10u, base);
            } else {
                put(rt, self + 0x14u, 0u);
                put(rt, self + 0x10u, 0u);
                put(rt, self + 0x18u, 0u);
            }
            rt.memory().store8(self + 0x82u, 1u);
            ctx.gpr[2] = accepted();
            return;
        }
    }
    (void)call_set(rt, ctx, kBufferedWrite, {self, text, count});
}

}  // namespace
}  // namespace big_08C77F9C
}  // namespace gt::game

GT_DECOMP(0x08C77F9Cu, gt::game::big_08C77F9C::func_08C77F9C, gt::ReturnKind::Word);
