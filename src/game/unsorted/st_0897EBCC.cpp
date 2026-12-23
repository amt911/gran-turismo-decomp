// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0897EBCC {

using namespace gt::game::structured;

// a0 = object, a2 = mode, a3 = pointer: mode 0 takes a handle from 0x0897E844, passes its 0x0897E2C8 answer with a frame
// holder to 0x08A6D2D4 and releases both holders; mode 1 takes the slot pointer's virtual +0x0C into a frame string,
// 0x0897E6A4 fills it and it is released. Any other mode leaves v0 = 1.
void func_0897FFA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (mode == 0u) {
        const u32 slot = frame.at(0xCu);
        call(rt, ctx, 0x0897E844u, {slot, argument(ctx, 1)});
        const u32 handle = word(rt, slot);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 handle_result = call(rt, ctx, 0x0897E2C8u, {handle});
        const u32 pending = frame.at(0x10u);
        call(rt, ctx, 0x08A6D2D4u, {pending, handle_result});
        if (object != pending) call(rt, ctx, guest::holder_reset, {object, word(rt, pending)});
        call(rt, ctx, guest::holder_destroy, {pending});
        call(rt, ctx, guest::holder_destroy, {slot});
    } else if (mode == 1u) {
        const u32 slot = frame.at(8u);
        call(rt, ctx, 0x0897E844u, {slot, argument(ctx, 1)});
        const u32 handle = word(rt, slot);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 entry = word(rt, pointer);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
        call_virtual(rt, ctx, entry, 0xCu, {frame.at(4u), entry});
        call(rt, ctx, 0x0897E6A4u, {handle, frame.at(4u)});
        const u32 data = word(rt, frame.at(4u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
        call(rt, ctx, guest::holder_destroy, {slot});
    } else {
        give(ctx, 1u);
    }
}

// a0 = object, a2 = mode, a3 = pointer: mode 0 takes a handle from 0x0897E844, boxes its float at +0x200 with
// 0x08A87EEC into a frame holder and releases both holders; mode 1 takes the slot pointer's virtual +0x54 float into the
// handle's +0x200 and releases the handle. Any other mode leaves v0 = 1.
void func_0898037C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 slot = frame.at(4u);
        call(rt, ctx, 0x0897E844u, {slot, argument(ctx, 1)});
        const u32 handle = word(rt, slot);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 out = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {out}, {float_at(rt, handle + 0x200u)});
        if (object != out) call(rt, ctx, guest::holder_reset, {object, word(rt, out)});
        call(rt, ctx, guest::holder_destroy, {out});
        call(rt, ctx, guest::holder_destroy, {slot});
    } else if (mode == 1u) {
        const u32 slot = frame.at(0u);
        call(rt, ctx, 0x0897E844u, {slot, argument(ctx, 1)});
        const u32 handle = word(rt, slot);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 entry = word(rt, pointer);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
        const float value = call_float(rt, ctx, word(rt, word(rt, entry) + 0x54u), {entry});
        put_float(rt, handle + 0x200u, value);
        call(rt, ctx, guest::holder_destroy, {slot});
    } else {
        give(ctx, 1u);
    }
}

// a0 = object, a2 = mode, a3 = slot: mode 0 takes a handle from 0x0897E844, passes its +0x120 to 0x08A6D2D4 into a frame
// holder and releases both; mode 1 takes the slot pointer's virtual +0x0C into a frame string, 0x08B855E0 copies it to
// self + 0x120, the mode byte goes at self + 0x1B4 and the string and holder are released. Any other mode leaves v0 = 1.
void func_0898071C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (mode == 0u) {
        const u32 value_slot = frame.at(0xCu);
        call(rt, ctx, 0x0897E844u, {value_slot, argument(ctx, 1)});
        const u32 handle = word(rt, value_slot);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 pending = frame.at(0x10u);
        call(rt, ctx, 0x08A6D2D4u, {pending, handle + 0x120u});
        if (object != pending) call(rt, ctx, guest::holder_reset, {object, word(rt, pending)});
        call(rt, ctx, guest::holder_destroy, {pending});
        call(rt, ctx, guest::holder_destroy, {value_slot});
    } else if (mode == 1u) {
        const u32 holder_slot = frame.at(8u);
        call(rt, ctx, 0x0897E844u, {holder_slot, argument(ctx, 1)});
        const u32 self = word(rt, holder_slot);
        if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        const u32 pointer = word(rt, slot);
        if (pointer == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
        call_virtual(rt, ctx, pointer, 0xCu, {frame.at(4u), pointer});
        call(rt, ctx, 0x08B855E0u, {self + 0x120u, frame.at(4u)});
        put8(rt, self + 0x1B4u, mode);
        const u32 data = word(rt, frame.at(4u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
        call(rt, ctx, guest::holder_destroy, {holder_slot});
    } else {
        give(ctx, 1u);
    }
}

} // namespace st_0897EBCC
} // namespace gt::game

GT_DECOMP(0x0897FFA4u, gt::game::st_0897EBCC::func_0897FFA4, gt::ReturnKind::Word);
GT_DECOMP(0x0898037Cu, gt::game::st_0897EBCC::func_0898037C, gt::ReturnKind::Word);
GT_DECOMP(0x0898071Cu, gt::game::st_0897EBCC::func_0898071C, gt::ReturnKind::Word);
