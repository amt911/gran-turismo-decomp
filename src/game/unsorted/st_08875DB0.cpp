// Structured rewrites of functions from 08875DB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08875DB0 {

using namespace gt::game::structured;

// Object method (a0 = holder): calls the virtual +0x14 and +0x18 (with f12 = 0x3C888889) of holder->field_0, then for
// each index below holder->+0xC whose bit in the mask at +0x28 is set calls holder->field_0's virtual +0x50 and the
// picked object's virtual +0xD8. Leaves v0 = 0.
void func_0887AB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) return;
    call_virtual(rt, ctx, object, 0x14u, {object, argument(ctx, 1), 0u, 0u});
    const u32 again = word(rt, holder);
    call_virtual(rt, ctx, again, 0x18u, {again, 0u, 0u, 0u}, {float_of(0x3C888889u)});
    if (signed_of(word(rt, holder + 0xCu)) <= 0) return;
    for (s32 index = 0; index < signed_of(word(rt, holder + 0xCu)); ++index) {
        bool set = false;
        if (index >= 0 && index < 0x18) {
            const u32 slot = holder + 0x28u + (static_cast<u32>(index) >> 5u) * 4u;
            set = ((word(rt, slot) >> (static_cast<u32>(index) & 31u)) & 1u) != 0u;
        }
        if (set) {
            const u32 owner = word(rt, holder);
            const u32 pick = call_virtual(rt, ctx, owner, 0x50u, {owner, static_cast<u32>(index)});
            if (pick != 0u) call_virtual(rt, ctx, pick, 0xD8u, {pick});
        }
    }
    give(ctx, 0u);
}

// Constructor of a shared pointer: a new 0x60-byte block at +0 and its control block at +4, then stores in the block
// (+0x50) the 64-bit value 0x088854A8 gives for `value` on the owner's list. Returns the object.
void func_0887FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 created = call(rt, ctx, 0x08B62344u, {0x60u});
    put(rt, created, 0x08CC1218u);
    put(rt, object, created);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 0x4u, 1u);
    put(rt, control + 0x8u, 1u);
    put(rt, control + 0xCu, created);
    put(rt, control, 0x08CC1258u);
    put(rt, object + 0x4u, control);
    call(rt, ctx, 0x08B8E380u, {object + 0x4u, created, created, 1u});
    const u32 block = word(rt, object);
    const u64 entry = call_wide(rt, ctx, 0x088854A8u, {word(rt, owner + 0x74u) + 0x4u, value});
    const u32 low = static_cast<u32>(entry);
    const u32 high = static_cast<u32>(entry >> 32);
    put(rt, frame.at(0x0u), low);
    put(rt, frame.at(0x4u), high);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x14u), high);
    put(rt, block + 0x50u, low);
    put(rt, block + 0x54u, high);
    call(rt, ctx, 0x08B4E648u, {block + 0x10u});
    give(ctx, object);
}

} // namespace st_08875DB0
} // namespace gt::game

GT_DECOMP(0x0887AB44u, gt::game::st_08875DB0::func_0887AB44, gt::ReturnKind::Word);
GT_DECOMP(0x0887FA54u, gt::game::st_08875DB0::func_0887FA54, gt::ReturnKind::Word);
