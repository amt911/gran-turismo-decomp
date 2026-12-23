// Structured rewrites of functions from 08880BAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08880BAC {

using namespace gt::game::structured;

// self = a0, value = a1: when word(word(self+0xC)+0x16F0) is negative returns it; otherwise the object from 0x0886B080(word(self+8)) gets the
// virtual 0x30(object, word(word(self+0xC)+0x16F0), value) as tail call.
void func_08881C38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 status = word(rt, word(rt, self + 0xCu) + 0x16F0u);
    if (static_cast<s32>(status) < 0) {
        give(ctx, status);
        return;
    }
    const u32 object = call(rt, ctx, 0x0886B080u, {word(rt, self + 8u)});
    const u32 slot = word(rt, word(rt, self + 0xCu) + 0x16F0u);
    tail_call(ctx, word(rt, word(rt, object) + 0x30u), {object, slot, value});
}

// self = a0, source = a1: while the count at self+0x16F4 is positive, asks the virtual 0x20 of the object at self+0x4C; when it answers nonzero,
// zeroes the count, runs 0x0886BAF8(source) and returns 1, else 0.
void func_0888244C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (static_cast<s32>(word(rt, self + 0x16F4u)) <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 holder = word(rt, self + 0x4Cu);
    if (holder == 0u) {
        give(ctx, 0u);
        return;
    }
    if (call_virtual(rt, ctx, holder, 0x20u, {holder}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, self + 0x16F4u, 0u);
    call(rt, ctx, 0x0886BAF8u, {source});
    give(ctx, 1u);
}

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the helper at self+0x10 through its slot 0 (the table
// and word(self+0xC)), clears both fields, stores vtable 0x08CBF428 and tail-calls 0x08B64654(self).
void func_08882928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x08CC1460u);
    call(rt, ctx, 0x08882854u, {word(rt, self + 0xCu), word(rt, self + 8u)});
    put(rt, self, 0x08CC1460u);
    give(ctx, 0x08CC1460u);
    const u32 helper = word(rt, self + 0x10u);
    if (helper != 0u) {
        const u32 table = word(rt, helper);
        call_pointer(rt, ctx, word(rt, table), {helper, word(rt, self + 0xCu)});
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0xCu, 0u);
    }
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the object at self+0x10 through its slot 0, clears
// self+0xC and self+0x10 and stores vtable 0x08CBF428; v0 is that vtable.
void func_08882DC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x08CC1460u);
    call(rt, ctx, 0x08882854u, {word(rt, self + 0xCu), word(rt, self + 8u)});
    put(rt, self, 0x08CC1460u);
    give(ctx, 0x08CC1460u);
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        const u32 table = word(rt, object);
        call_pointer(rt, ctx, word(rt, table), {object, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// self = a0: calls 0x0886B2C4(word(self+8)) and, when the result is nonnegative, stores its low half at self+0x12.
void func_08884758(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 result = call(rt, ctx, 0x0886B2C4u, {word(rt, self + 8u)});
    if (static_cast<s32>(result) >= 0) put16(rt, self + 0x12u, result);
    give(ctx, result);
}

// object = a0: when 0x08AF2924(object) is zero, the code is 0x08AF2954(object) if it is 1, 2 or 3, else 0; returns the code in v0 and a0.
void func_08884B1C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    if (call(rt, ctx, 0x08AF2924u, {object}) == 0u) {
        const u32 state = call(rt, ctx, 0x08AF2954u, {object});
        if (state == 1u || state == 2u || state == 3u) {
            give(ctx, state);
            return;
        }
    }
    give(ctx, 0u);
}

// object = a0, index = a1: for a negative index tail-calls 0x08884DA0(object, 1); otherwise calls 0x08884DA0(object, 0) and tail-calls
// 0x08884DF4(object, index, 1).
void func_08884E54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = static_cast<s32>(argument(ctx, 1));
    {
        GuestFrame frame(ctx, 0x10u);
        if (index < 0) {
            tail_call(ctx, 0x08884DA0u, {object, 1u});
            return;
        }
        call(rt, ctx, 0x08884DA0u, {object, 0u});
    }
    tail_call(ctx, 0x08884DF4u, {object, static_cast<u32>(index), 1u});
}

// self = a0, value = a1: when the object at self+0x40 exists, calls 0x08AFBDB0(word(held+0x4C), value != 0) and stores value at self+0x70
// (the store is the call's delay slot); v0 is the result, or the held word when there is no object.
void func_08884FA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 held = word(rt, self + 0x40u);
    give(ctx, held);
    if (held != 0u) {
        call(rt, ctx, 0x08AFBDB0u, {word(rt, held + 0x4Cu), value != 0u ? 1u : 0u});
        put(rt, self + 0x70u, value);
    }
}

// owner = a0, mode = a1, candidate = a2: slot 0x190 (mode 0) or 0x194 (mode 1) of the container at owner+0xC is released through virtual 0x2C
// and cleared; when candidate exists, its virtual 0x18 builds the new object stored in the slot, which then gets virtual 8(id), 0xC(name, mask),
// 0x14(owner) and 0x18(label), and its virtual 0x28 is the tail call. Returns 1 for another mode, else the container or 0 when candidate is null.
void func_0888504C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 candidate = argument(ctx, 2);
    if (mode > 1u) {
        give(ctx, 1u);
        return;
    }
    const bool second = mode == 1u;
    const u32 offset = second ? 0x194u : 0x190u;
    const u32 slot_id = second ? 0x10u : 0xBu;
    const u32 name = second ? 0x08CA0680u : 0x08CA0670u;
    const u32 mask = second ? 0xFF8080FFu : 0x80FF00FFu;
    const u32 label = second ? 0x08BA60B4u : 0x08BA60ACu;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 container = word(rt, owner + 0xCu);
        const u32 existing = word(rt, container + offset);
        if (existing != 0u) {
            call_virtual(rt, ctx, existing, 0x2Cu, {existing});
            container = word(rt, owner + 0xCu);
            put(rt, container + offset, 0u);
        }
        if (candidate == 0u) {
            give(ctx, word(rt, owner + 0xCu));
            return;
        }
        container = word(rt, owner + 0xCu);
        const u32 built = call_virtual(rt, ctx, candidate, 0x18u, {candidate});
        put(rt, container + offset, built);
        container = word(rt, owner + 0xCu);
        const u32 stored = word(rt, container + offset);
        if (stored == 0u) {
            give(ctx, container);
            return;
        }
        const u32 destructor = word(rt, word(rt, stored) + 8u);
        const u32 helper = call(rt, ctx, 0x0887BD94u, {slot_id});
        call_pointer(rt, ctx, destructor, {stored, helper});
        container = word(rt, owner + 0xCu);
        const u32 named = word(rt, container + offset);
        call_virtual(rt, ctx, named, 0xCu, {named, name, mask});
        container = word(rt, owner + 0xCu);
        const u32 owned = word(rt, container + offset);
        call_virtual(rt, ctx, owned, 0x14u, {owned, owner});
        container = word(rt, owner + 0xCu);
        const u32 labelled = word(rt, container + offset);
        call_virtual(rt, ctx, labelled, 0x18u, {labelled, label});
        container = word(rt, owner + 0xCu);
        const u32 tail = word(rt, container + offset);
        const u32 tail_vtable = word(rt, tail);
        give(ctx, tail_vtable);
        tail_call(ctx, word(rt, tail_vtable + 0x28u), {tail});
    }
}

// self = a0, record = a1, index = a2: when 0 <= index < s16(self+0x7A), calls virtual 0x34 of the object at self+0x48 with the signed half-word at
// self+0x7C+2*index and copies the four words at result+0x30..+0x3C to record; returns 1 when copied, else 0.
void func_088854DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const s32 index = static_cast<s32>(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    u32 copied = 0u;
    if (index >= 0 && index < s16_at(rt, self + 0x7Au)) {
        const u32 object = word(rt, self + 0x48u);
        const u32 key = static_cast<u32>(s16_at(rt, self + 0x7Cu + static_cast<u32>(index) * 2u));
        const u32 source = call_virtual(rt, ctx, object, 0x34u, {object, key});
        put(rt, record, word(rt, source + 0x30u));
        put(rt, record + 4u, word(rt, source + 0x34u));
        put(rt, record + 8u, word(rt, source + 0x38u));
        put(rt, record + 0xCu, word(rt, source + 0x3Cu));
        copied = 1u;
    }
    give(ctx, copied);
}

} // namespace st_08880BAC
} // namespace gt::game

GT_DECOMP(0x08881C38u, gt::game::st_08880BAC::func_08881C38, gt::ReturnKind::Word);
GT_DECOMP(0x0888244Cu, gt::game::st_08880BAC::func_0888244C, gt::ReturnKind::Word);
GT_DECOMP(0x08882928u, gt::game::st_08880BAC::func_08882928, gt::ReturnKind::Word);
GT_DECOMP(0x08882DC0u, gt::game::st_08880BAC::func_08882DC0, gt::ReturnKind::Word);
GT_DECOMP(0x08884758u, gt::game::st_08880BAC::func_08884758, gt::ReturnKind::Word);
GT_DECOMP(0x08884B1Cu, gt::game::st_08880BAC::func_08884B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08884E54u, gt::game::st_08880BAC::func_08884E54, gt::ReturnKind::Word);
GT_DECOMP(0x08884FA0u, gt::game::st_08880BAC::func_08884FA0, gt::ReturnKind::Word);
GT_DECOMP(0x0888504Cu, gt::game::st_08880BAC::func_0888504C, gt::ReturnKind::Word);
GT_DECOMP(0x088854DCu, gt::game::st_08880BAC::func_088854DC, gt::ReturnKind::Word);
