// Structured rewrites of functions from 08916D48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08916D48_r483 {

using namespace gt::game::structured;

namespace {

static float virtual_float_r483(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                                std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

// Updates the object's helper (+4) from a source and a provider (virtual +0x6C fills a frame point): re-keys the helper when
// the source's handle (+0xC, virtual +8) changed, averages the provider's point into the helper, and forwards the results to
// an optional receiver (t0). a2 is the flag that gates the whole update.
void func_08916D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 provider = argument(ctx, 3);
    const u32 receiver = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (flag == 0u) return;
    if (provider == 0u) return;
    const u32 helper = self + 4u;
    const u32 handle = word(rt, source + 0xCu);
    if (handle != 0u) {
        const u32 key = call_virtual(rt, ctx, handle, 8u, {handle});
        const bool stale = u8_at(rt, self + 0x14u) == 0u || key != word(rt, self + 0x10u);
        if (stale) {
            call(rt, ctx, 0x0890AF70u, {helper, word(rt, source + 0xCu)});
            put8(rt, self + 0x14u, 1u);
            put(rt, self + 0x10u, key);
            give(ctx, 1u);
            call(rt, ctx, 0x0890AEC4u, {helper});
        }
    }
    const u32 count = call_virtual(rt, ctx, provider, 0x6Cu, {provider, frame.at(0u)});
    const u32 point = call(rt, ctx, 0x0890AF40u, {helper});
    if (count != 0u && point != 0u) {
        const float inverse = 1.0f / static_cast<float>(static_cast<s32>(count + 1u));
        for (u32 i = 0u; i < 3u; ++i) {
            const float sum = float_at(rt, frame.at(4u * i)) + float_at(rt, point + 4u * i);
            put_float(rt, frame.at(4u * i), psp_mul(inverse, sum));
        }
        call(rt, ctx, 0x0890AF48u, {helper, frame.at(0u)});
    } else {
        call(rt, ctx, 0x0890AF48u, {helper, 0u});
    }
    call(rt, ctx, 0x0890AEBCu, {helper}, {float_at(rt, source + 0x1Cu)});
    call(rt, ctx, 0x0890AEB4u, {helper, word(rt, source + 0xCu)});
    if (receiver == 0u) return;
    call(rt, ctx, 0x0890AF20u, {helper, frame.at(0u)});
    call_virtual(rt, ctx, receiver, 8u, {receiver, frame.at(0u)});
    const u32 forward = word(rt, word(rt, receiver) + 0xCu);  // read before the call that yields the point
    const u32 helper_point = call(rt, ctx, 0x0890AF40u, {helper});
    call(rt, ctx, forward, {receiver, helper_point});  // v0 stays the point
}

} // namespace st_08916D48_r483
} // namespace gt::game

GT_DECOMP(0x08916D48u, gt::game::st_08916D48_r483::func_08916D48, gt::ReturnKind::Word);
