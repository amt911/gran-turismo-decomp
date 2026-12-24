// Structured rewrites of functions from 088EB234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EB234 {

using namespace gt::game::structured;

// Advances the connection self (a0) with flag (a1 & 0xFF): its virtual +0x34 marks it (sets +0x530 = 3 when clear)
// and returns 1; else the sink at +0x538 takes the pending object at +0xA8 through its virtual +0x3C and, on success,
// virtual +0x5C gets the data from 0x08B08AC0(pending) with its size from 0x088D4808 and the counters are cleared.
void func_088EB234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, self, 0x34u, {self, flag}) != 0u) {
        if (word(rt, self + 0x530u) == 0u) put(rt, self + 0x530u, 3u);
        give(ctx, 1u);
        return;
    }
    const u32 sink = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, sink, 0x3Cu, {sink, word(rt, self + 0xA8u)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 target = word(rt, self + 0x538u);
    const u32 pending = word(rt, self + 0xA8u);
    const u32 table = word(rt, target);
    const u32 send = word(rt, table + 0x5Cu);
    const u32 data = call(rt, ctx, 0x08B08AC0u, {pending});
    const u32 size = call(rt, ctx, 0x088D4808u, {data});
    call_pointer(rt, ctx, send, {target, size, size});
    put(rt, self + 0x574u, 0u);
    put(rt, self + 0x560u, 0u);
    put(rt, self + 0x564u, 0u);
    put(rt, self + 0x568u, 0u);
    put(rt, self + 0x570u, 0u);
    give(ctx, 1u);
}

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
void func_088F3140(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const u32 colour = call(rt, ctx, 0x088F3084u, {system, particle});
    const float angle = float_at(rt, record + 0x14u);
    const u32 frame_index = u8_at(rt, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    call(rt, ctx, 0x08B580F0u, {low_slot, high_slot}, {angle});
    const float low = float_at(rt, low_slot);
    const float high = float_at(rt, high_slot);
    const float size = float_at(rt, record + 8u);
    const float x = float_at(rt, particle);
    const float y = float_at(rt, particle + 4u);
    const float z = float_at(rt, particle + 8u);
    const float sum = size * (high + low);
    const float difference = (high - low) * size;
    const u32 corners = frame.at(8u);
    put_float(rt, corners + 0x0u, difference + x);
    put_float(rt, corners + 0x4u, sum + y);
    put_float(rt, corners + 0x8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, sum + x);
    put_float(rt, corners + 0x1Cu, y - difference);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, x - difference);
    put_float(rt, corners + 0x28u, y - sum);
    put_float(rt, corners + 0x2Cu, z);
    put_float(rt, corners + 0x30u, z);
    put_float(rt, corners + 0x34u, z);
    call(rt, ctx, 0x088F2F90u, {system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u});
}

// Copies the 16 bytes src -> dst, writes dst+0x10..+0x18 from pair and dst+0x1C..+0x2C from ext, clears word dst+0x30
// and bytes dst+0xFC/+0xFD, sets bit 8 / clears bit 9 of word dst+0x100, and returns that word.
void func_088F7364(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 ext = argument(ctx, 3);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, dst + offset, float_at(rt, src + offset));
    put_float(rt, dst + 0x1Cu, float_at(rt, ext));
    put_float(rt, dst + 0x20u, float_at(rt, ext + 4u));
    put_float(rt, dst + 0x24u, float_at(rt, ext + 8u));
    put_float(rt, dst + 0x28u, float_at(rt, ext + 0xCu));
    put_float(rt, dst + 0x2Cu, float_at(rt, ext + 0x10u));
    put_float(rt, dst + 0x10u, float_at(rt, pair));
    put_float(rt, dst + 0x14u, float_at(rt, pair + 4u));
    put_float(rt, dst + 0x18u, float_at(rt, pair + 8u));
    const u32 old_flags = word(rt, dst + 0x100u);
    put(rt, dst + 0x30u, 0u);
    const u32 flags = (old_flags | 0x100u) & ~(1u << 9);
    put(rt, dst + 0x100u, flags);
    put8(rt, dst + 0xFCu, 0u);
    put8(rt, dst + 0xFDu, 0u);
    give(ctx, flags);
}

} // namespace st_088EB234
} // namespace gt::game

GT_DECOMP(0x088EB234u, gt::game::st_088EB234::func_088EB234, gt::ReturnKind::Word);
GT_DECOMP(0x088F3140u, gt::game::st_088EB234::func_088F3140, gt::ReturnKind::Word);
GT_DECOMP(0x088F7364u, gt::game::st_088EB234::func_088F7364, gt::ReturnKind::Word);
