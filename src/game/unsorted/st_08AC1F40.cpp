// Structured rewrites of functions from 08AC1F40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC1F40 {

using namespace gt::game::structured;

// With a3 (the size) under 0x44 clears the two words at a0. Otherwise prepares a2 through 0x08AC1EAC when set, stores a2
// at a0, takes a 0x14-byte block with vtable 0x08CD65C0 and a2 as its data, links it at a0 + 4 and calls 0x08B8E380 on
// a0 + 4. Answers a0.
void func_08AC1F40(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 data = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    if (size < 0x44u) {
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    } else {
        if (data != 0u) call(rt, ctx, 0x08AC1EACu, {data});
        put(rt, self, data);
        call(rt, ctx, 0x08B62344u, {0x14u});
        const u32 block = given(ctx);
        put(rt, block, 0x08CD65C0u);
        put(rt, block + 4u, 1u);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, data);
        put(rt, self + 4u, block);
        call(rt, ctx, 0x08B8E380u, {self + 4u, data, data, 1u});
    }
    give(ctx, self);
}

// When word(a0 + 4) is set, calls virtual +0x34 of the object word(a0) with a1 = word(a0 + 4), then virtual +0x38 of the
// object word(a0) with a1 = word(a0 + 4), and clears word(a0 + 4). Either way clears the byte at a0 + 8.
void func_08AC2EEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 pointer = word(rt, self + 4u);
    give(ctx, pointer);
    if (pointer != 0u) {
        const u32 object = word(rt, self);
        call_virtual(rt, ctx, object, 0x34u, {object, pointer}, {0.0f});
        const u32 again = word(rt, self);
        call_virtual(rt, ctx, again, 0x38u, {again, word(rt, self + 4u)});
        put(rt, self + 4u, 0u);
    }
    put8(rt, self + 8u, 0u);
}

// Pumps up to `count` entries of the stream *self through 0x08C7A858, advancing the cursor at self+8 each time.
// A negative stream or a non-positive answer gives 0; exhausting the count (or a non-positive count) gives 1.
void func_08AC3570(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x170u);
    const u32 stream = word(rt, self);
    if (signed_of(stream) < 0) {
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(0x158u), 0u);
    if (signed_of(count) <= 0) {
        give(ctx, 1u);
        return;
    }
    u32 done = 0u;
    for (;;) {
        call(rt, ctx, 0x08C7A858u, {word(rt, self), frame.at(0u)});
        put(rt, self + 8u, word(rt, self + 8u) + 1u);
        ++done;
        if (signed_of(given(ctx)) <= 0) {
            give(ctx, 0u);
            return;
        }
        if (done == count) {
            give(ctx, 1u);
            return;
        }
    }
}

// Mode `mode` (0 or 1) with priority `priority` == 0xFFFF: registers (mode 1) or unregisters (mode 0) the three
// script objects and tail-calls the frame builder. A wrong priority answers 0xFFFF, any other mode answers 1.
void func_08AC46B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 1u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode == 1u) {
            give(ctx, 0xFFFFu);
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08C3C230u, {0x08CFFD10u, 0x08CB470Cu, 1u});
            call(rt, ctx, 0x08C3C1B4u, {0x08CFFCF4u});
            call(rt, ctx, 0x08B28DCCu, {0x08CFFCCCu});
        } else if (mode == 0u) {
            give(ctx, 0xFFFFu);
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08B28DC4u, {0x08CFFCCCu});
            call(rt, ctx, 0x08C3C274u, {0x08CFFCF4u});
        } else {
            return;
        }
    }
    if (mode == 1u) {
        tail_call(ctx, 0x08B2EE10u, {0x08CFFCB8u, 2u, 0x304u});
    } else {
        tail_call(ctx, 0x08C3C284u, {0x08CFFD10u});
    }
}

// Runs 0x08AC7140 on self (a0, with the other arguments as they came), then tail-calls 0x08B28DC4(self).
void func_08AC718C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AC7140u, {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    }
    tail_call(ctx, 0x08B28DC4u, {self});
}

// (a0 = owner, a1 = name, a2 = a flag byte, f12/f13/f14 = three floats): returns 0 when a1 is null or no object is
// available, otherwise takes an object under the heap lock, sets it up with the name and floats and returns it.
void func_08AC800C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float first_value = float_argument(ctx, 0);
    const float stored_value = float_argument(ctx, 1);
    const float second_value = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (name == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 object = 0u;
    call(rt, ctx, guest::heap_lock, {0x08CFFD30u});
    if (word(rt, 0x08CFFD58u + 0x18u) != 0u) {
        object = call(rt, ctx, 0x08B2B7D8u, {0x08CFFD58u, 0u});
        if (object != 0u) call(rt, ctx, 0x08AC71B4u, {object});
    }
    call(rt, ctx, guest::heap_unlock, {0x08CFFD30u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object, owner);
    call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x3FFu});
    call(rt, ctx, 0x08AC75F8u, {object}, {first_value});
    put_float(rt, object + 0x550u, stored_value);
    put8(rt, object + 0x564u, flag);
    call(rt, ctx, 0x08AC69F4u, {object}, {second_value});
    call(rt, ctx, 0x08AC7F94u, {object});
    give(ctx, object);
}

} // namespace st_08AC1F40
} // namespace gt::game

GT_DECOMP(0x08AC1F40u, gt::game::st_08AC1F40::func_08AC1F40, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2EECu, gt::game::st_08AC1F40::func_08AC2EEC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC3570u, gt::game::st_08AC1F40::func_08AC3570, gt::ReturnKind::Word);
GT_DECOMP(0x08AC46B8u, gt::game::st_08AC1F40::func_08AC46B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC718Cu, gt::game::st_08AC1F40::func_08AC718C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC800Cu, gt::game::st_08AC1F40::func_08AC800C, gt::ReturnKind::Word);
