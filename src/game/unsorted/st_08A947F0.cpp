// Structured rewrites of functions from 08A947F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A947F0 {

using namespace gt::game::structured;

// Sets +0x18 to a1. With a1 non-zero, +0x14 is re-made by 0x08B35840 and its old value is copied into the new buffer
// and freed; with a1 zero +0x14 is freed and both fields are cleared. Finally +0x1C takes the new +0x18 when smaller.
void func_08A947F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 end;
    if (value == 0u) {
        const u32 old = word(rt, self + 0x14u);
        if (old != 0u) call(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, 0u);
        end = 0u;
    } else {
        end = word(rt, self + 0x18u);
        if (value != end) {
            const u32 limit = word(rt, self + 0x20u);
            const u32 old = word(rt, self + 0x14u);
            put(rt, self + 0x18u, value);
            const u32 buffer = call(rt, ctx, 0x08B35840u, {limit, value});
            put(rt, self + 0x14u, buffer);
            if (old != 0u) {
                const u32 cap = word(rt, self + 0x1Cu);
                const u32 count = word(rt, self + 0x18u);
                call(rt, ctx, 0x08B79A88u, {buffer, old, count < cap ? count : cap});
                call(rt, ctx, 0x08B35254u, {old});
            }
            end = word(rt, self + 0x18u);
        }
    }
    const u32 smaller = end < word(rt, self + 0x1Cu) ? 1u : 0u;
    if (smaller != 0u) put(rt, self + 0x1Cu, end);
    give(ctx, smaller);
}

// Converts the signed byte at self+0x14 to a double (0x08B71CE0); a negative byte has 256.0 (a3 = 0x40700000) applied
// to it by 0x08B71328. Returns the resulting double in v0/v1.
void func_08A97534(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const s32 byte = s8_at(rt, argument(ctx, 0) + 0x14u);
    const u64 value = call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(byte)});
    if (byte < 0) {
        call(rt, ctx, 0x08B71328u, {static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, 0x40700000u});
    }
}

// When mode (a2) is 1: builds a handle with 0x08A97894(&frame), checks the handle and the object at *a3, calls the object's
// virtual +0x30, stores (result != 0) at handle+0x14 and destroys the handle. v0 is that flag, or 1 for any other mode.
void func_08A978D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A97894u, {frame.at(0u)});
        const u32 handle = word(rt, frame.at(0u));
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2308u});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2298u});
        const u32 result = call_virtual(rt, ctx, object, 0x30u, {object});
        const u32 flag = result != 0u ? 1u : 0u;
        put8(rt, handle + 0x14u, flag);
        give(ctx, flag);
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Tails into 0x08C2E514(begin = *(a0+0x14), begin + a1*4, end = *(a0+0x18)).
void func_08A99680(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 begin = word(rt, base + 0x14u);
    const u32 end = word(rt, base + 0x18u);
    give(ctx, begin);
    tail_call(ctx, 0x08C2E514u, {begin, begin + index * 4u, end});
}

// a0 = an object: 0x08AA97D4(a0) initialises it; registers eleven (global string, vtable) entries in the map at
// a0+8 through 0x08C338D4, each with a freshly allocated 8-byte node, and releases each temporary string.
void func_08AA9D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 map_object = argument(ctx, 0) + 8u;
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x08AA97D4u, {argument(ctx, 0)});
    struct Registration {
        u32 string_global;
        u32 vtable;
        u32 slot;
        u32 byte;
    };
    const Registration registrations[] = {
        {0x08CDF804u, 0x08CD53A8u, 0x40u, 0x15u},
        {0x08CDF7FCu, 0x08CD53E8u, 0x3Cu, 0x14u},
        {0x08CDF7F8u, 0x08CD5408u, 0x38u, 0x13u},
        {0x08CDF7F4u, 0x08CD5428u, 0x34u, 0x12u},
        {0x08CDF7F0u, 0x08CD5448u, 0x30u, 0x11u},
        {0x08CDF7DCu, 0x08CD54E8u, 0x2Cu, 0x10u},
        {0x08CDF7D4u, 0x08CD5528u, 0x28u, 0x0Fu},
        {0x08CDF7D0u, 0x08CD5548u, 0x24u, 0x0Eu},
        {0x08CDF7CCu, 0x08CD5568u, 0x20u, 0x0Du},
        {0x08CDF7C8u, 0x08CD55C8u, 0x1Cu, 0x0Cu},
        {0x08CDF7C4u, 0x08CD55A8u, 0x18u, 0x0Bu},
    };
    for (const Registration &entry : registrations) {
        const u32 slot = frame.at(entry.slot);
        give(ctx, 0x08CE0000u);
        call(rt, ctx, 0x08B85EB8u, {slot, word(rt, entry.string_global), frame.at(entry.byte)});
        const u32 value_slot = call(rt, ctx, 0x08C338D4u, {map_object, slot});
        const u32 node = call(rt, ctx, 0x08B62344u, {8u});
        put(rt, node, entry.vtable);
        put(rt, node + 4u, 0u);
        put(rt, value_slot, node);
        const u32 text = word(rt, slot);
        const u32 representation = text - 0xCu;
        if (representation != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
            // the release gets its own stack byte, 0xB below the constructor's
            if (remaining <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(entry.byte - 0xBu)});
        }
    }
}

// a1 = a bag object, a2 = a holder whose word +0 is an object: writes the low byte of object->vtable[0xC]()
// into the bag's target (bag+0x1C, else the word at *(bag+0x18)+0xC).
void func_08AAC738(Runtime &rt, AllegrexContext &ctx) {
    const u32 bag = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 target = word(rt, bag + 0x1Cu);
    give(ctx, target);
    if (target == 0u) {
        target = word(rt, bag + 0x18u);
        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB32D4u});
        target = word(rt, target + 0xCu);
    }
    const u32 object = word(rt, holder);
    if (object != 0u) {
        const u32 value = call_virtual(rt, ctx, object, 0x30u, {object});
        put8(rt, target, value);
    }
}

} // namespace st_08A947F0
} // namespace gt::game

GT_DECOMP(0x08A947F0u, gt::game::st_08A947F0::func_08A947F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A97534u, gt::game::st_08A947F0::func_08A97534, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A978D4u, gt::game::st_08A947F0::func_08A978D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A99680u, gt::game::st_08A947F0::func_08A99680, gt::ReturnKind::Word);
GT_DECOMP(0x08AA9D84u, gt::game::st_08A947F0::func_08AA9D84, gt::ReturnKind::Word);
GT_DECOMP(0x08AAC738u, gt::game::st_08A947F0::func_08AAC738, gt::ReturnKind::Word);
