// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0897EBCC {

using namespace gt::game::structured;

// Script-binding setup on the object a0: builds a helper object through the virtual at +0x108, swaps the object's +0x38
// holder for a retained new one (0x08965B18), then registers the script names (0x08B8850C, 0x08B87108, 0x08BEEBB4,
// 0x08B878E8) with their handlers.
void func_0897EBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 helper = frame.at(4u);
    const u32 scratch = frame.at(1u);

    // The helper object: the virtual +0x108 fills frame + 4 and runs on the new helper.
    call(rt, ctx, 0x08B85EB8u, {helper, 0x08CA3400u, scratch});
    call_virtual(rt, ctx, self, 0x108u, {self, helper});

    // Tear down the object at frame + 4 (the helper's previous content), unless it is the sentinel.
    const u32 object = word(rt, helper);
    const u32 node = object - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
    }

    // A retained holder replaces the one at +0x38.
    const u32 replacement = call(rt, ctx, 0x08965B18u);
    if (replacement != 0u) call(rt, ctx, guest::object_retain_weak, {replacement});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, replacement);

    // Name/handler registrations, in the order of the original.
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0898307Cu});
    auto bind = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B87108u, {self, name, handler}); };
    auto bind_ee = [&](u32 name, u32 handler) { call(rt, ctx, 0x08BEEBB4u, {self, name, 0u, handler}); };
    auto bind2 = [&](u32 name, u32 first, u32 second) { call(rt, ctx, 0x08B878E8u, {self, name, first, second}); };
    bind(0x08CA3498u, 0x0897E9E0u);
    bind(0x08CA34A0u, 0x0897E994u);
    bind_ee(0x08CA34A8u, 0x0897F474u);
    bind2(0x08CA34ACu, 0x0897FDE0u, 0x0897F54Cu);
    bind2(0x08CA34B4u, 0x0897E2D0u, 0x0897E2D8u);
    bind2(0x08CA34BCu, 0x0897FEBCu, 0x0897FEBCu);
    bind2(0x08CA33C8u, 0x0897FFA4u, 0x0897FFA4u);
    bind(0x08CA34C8u, 0x0897E948u);
    bind(0x08CA34D4u, 0x0897E8DCu);
    bind2(0x08CA34E0u, 0x089800E8u, 0x089800E8u);
    bind2(0x08CA34F0u, 0x089801B4u, 0x089801B4u);
    bind2(0x08CA3500u, 0x08980280u, 0x08980280u);
    bind2(0x08CA350Cu, 0x0898037Cu, 0x0898037Cu);
    bind(0x08CA3518u, 0x08980470u);
    bind2(0x08CA3524u, 0x089804F8u, 0x089804F8u);
    bind2(0x08CA352Cu, 0x0898060Cu, 0x0898060Cu);
    bind2(0x08CA3534u, 0x0898071Cu, 0x0898071Cu);
    bind2(0x08CA353Cu, 0x08980870u, 0x08980870u);
    bind2(0x08CA354Cu, 0x0898097Cu, 0x0898097Cu);
    bind2(0x08CA3560u, 0x08980A84u, 0x08980A84u);
    bind2(0x08CA3574u, 0x08980B8Cu, 0x08980B8Cu);
    bind2(0x08CA3580u, 0x08980C94u, 0x08980C94u);
    bind2(0x08CA358Cu, 0x08980D9Cu, 0x08980D9Cu);
    bind2(0x08CA3598u, 0x08980E98u, 0x08980E98u);
    bind2(0x08CA35A0u, 0x08980F94u, 0x08980F94u);
    bind2(0x08CA35A8u, 0x08981120u, 0x08981120u);
    bind2(0x08CA35B0u, 0x08981230u, 0x08981230u);
    bind2(0x08CA35C4u, 0x08981334u, 0x08981334u);
    bind2(0x08CA35D8u, 0x08981438u, 0x08981438u);
    bind2(0x08CA35E8u, 0x0898152Cu, 0x0898152Cu);
    bind2(0x08CA35F8u, 0x08981620u, 0x08981620u);
    bind2(0x08CA3600u, 0x08981718u, 0x08981718u);
    bind2(0x08CA3608u, 0x08981810u, 0x08981810u);
    bind2(0x08CA3618u, 0x08981904u, 0x08981904u);
    bind2(0x08CA3628u, 0x08981A28u, 0x08981A28u);
    bind2(0x08CA3638u, 0x08981B28u, 0x08981B28u);
    bind2(0x08CA3648u, 0x08981C1Cu, 0x08981C1Cu);
    bind2(0x08CA3658u, 0x08981D40u, 0x08981D40u);
    bind2(0x08CA3668u, 0x08981E40u, 0x08981E40u);
    bind2(0x08CA3674u, 0x08981F34u, 0x08981F34u);
    bind2(0x08CA3684u, 0x0898203Cu, 0x0898203Cu);
    bind(0x08CA3690u, 0x0897E884u);
}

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

GT_DECOMP(0x0897EBCCu, gt::game::st_0897EBCC::func_0897EBCC, gt::ReturnKind::Word);
GT_DECOMP(0x0897FFA4u, gt::game::st_0897EBCC::func_0897FFA4, gt::ReturnKind::Word);
GT_DECOMP(0x0898037Cu, gt::game::st_0897EBCC::func_0898037C, gt::ReturnKind::Word);
GT_DECOMP(0x0898071Cu, gt::game::st_0897EBCC::func_0898071C, gt::ReturnKind::Word);
