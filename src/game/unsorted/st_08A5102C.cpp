// Structured rewrites of functions from 08A5102C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5102C {

using namespace gt::game::structured;

// Initialises the header of the object `self`: clears the fields and flag bytes, sets the
// 0x400 limit at +0x1C, then calls the member at +0x30; v0 = that call's result.
void func_08A5102C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = self + 0x14u;
    put(rt, self + 0x00u, 0u);
    put(rt, self + 0x04u, 0u);
    put8(rt, self + 0x08u, 0u);
    put8(rt, self + 0x09u, 0u);
    put8(rt, self + 0x0Au, 0u);
    put8(rt, self + 0x0Bu, 0u);
    put(rt, self + 0x0Cu, 0u);
    put(rt, self + 0x10u, 0u);
    put8(rt, flags + 0x00u, 0u);
    put16(rt, flags + 0x06u, 0u);
    put8(rt, flags + 0x01u, 0u);
    put8(rt, flags + 0x02u, 0u);
    put8(rt, flags + 0x03u, 0u);
    put16(rt, flags + 0x04u, 0u);
    put16(rt, self + 0x1Cu, 0x400u);
    put16(rt, self + 0x1Eu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    give(ctx, 0x400u);  // the delay slot of the call stores it
    call(rt, ctx, 0x08B28D34u, {self + 0x30u});
    put8(rt, self + 0x5Du, 0u);
    put8(rt, self + 0x5Cu, 0u);
}

// Tail call of the virtual slot 0x12C of the object whose table is at *(a0).
void func_08A527D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self);
    give(ctx, table);  // v0 holds the table when the callee starts
    tail_call(ctx, word(rt, table + 0x12Cu), {self});
}

// Builds a counted value from x with the optional count (0x44-byte block when count >= 0),
// checks the pointer is not null, calls its virtual 0x124, creates a 0x18-byte object with
// func_08A56018(object, name, 0, p, q), fills `result` with func_08A57B54 and releases the pointers.
void func_08A52AB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 p = argument(ctx, 4);
    const u32 q = argument(ctx, 5);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), x);
    call(rt, ctx, 0x08A52AA8u, {frame.at(0x14u), frame.at(0x10u)});
    if (signed_of(count) >= 0) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {0x44u, 4u});
        call(rt, ctx, 0x08A5B70Cu, {block, frame.at(0x14u), count});
        put(rt, frame.at(4u), block);
        call(rt, ctx, 0x08A52AB0u, {frame.at(0xCu), frame.at(4u)});
        if (frame.at(0x14u) != frame.at(0xCu))
            call(rt, ctx, 0x08A5BAD8u, {frame.at(0x14u), word(rt, frame.at(0xCu))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }
    const u32 pointer = word(rt, frame.at(0x14u));
    if (pointer == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF4A8u});
    call_virtual(rt, ctx, pointer, 0x124u, {pointer});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A56018u, {object, name, 0u, p, q});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5BAB8u, {frame.at(8u), frame.at(0u)});
    call(rt, ctx, 0x08A57B54u, {result, frame.at(0x14u), frame.at(8u), 0u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    give(ctx, result);
}

// When *holder is null: walks the nodes from *(self+0x44) to the sentinel self+0x3C and for
// each builds an object with func_08A57B54 from the node's height and the object's height and
// merges it into *holder with func_08A56824. Otherwise asks *holder's slot 0x90, opens an
// iterator (slot 0xA8), drains it (slots +8 / +0xC) and hands each element's slots 0x84, 0x5C
// and 0x84(1) to func_08A565C0, then releases the iterator.
void func_08A54104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (word(rt, holder) == 0u) {
        u32 node = word(rt, self + 0x44u);
        const u32 end = self + 0x3Cu;
        if (node == end) {
            give(ctx, 0u);
            return;
        }
        for (;;) {
            const u32 entry = word(rt, node + 0x14u);
            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
            const u32 height = word(rt, entry + 0x10u);
            const u32 direct = word(rt, object + 0x1Cu);
            u32 total;
            if (direct != 0u) {
                total = direct + height;
            } else {
                const u32 owner = word(rt, object + 0x18u);
                if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF540u});
                total = word(rt, owner + 0xCu) + height;
            }
            const u32 member = word(rt, node + 0x14u);
            if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
            call(rt, ctx, 0x08A57B54u, {frame.at(0xCu), member + 0xCu, object + 0x18u, total});
            const u32 built = word(rt, frame.at(0xCu));
            if (built == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF5E0u});
            call(rt, ctx, 0x08A56824u, {built, holder});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
            const u32 next = call(rt, ctx, 0x08B5F16Cu, {node});
            if (next == end) break;
            node = next;
        }
        return;
    }
    const u32 first = word(rt, holder);
    if (call_virtual(rt, ctx, first, 0x90u, {first}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 start = word(rt, holder);
    if (start == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF520u});
    call_virtual(rt, ctx, start, 0xA8u, {frame.at(0x10u), start});
    for (;;) {
        const u32 current = word(rt, frame.at(0x10u));
        if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF5ECu});
        const u32 element = word(rt, current + 0x14u);
        if (call_virtual(rt, ctx, element, 8u, {element}) == 0u) {
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
            return;
        }
        call_virtual(rt, ctx, element, 0xCu, {element});
        const u32 item = word(rt, frame.at(0x10u));
        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF5ECu});
        const u32 member = word(rt, item + 0x14u);
        call(rt, ctx, 0x08A76ABCu, {frame.at(0x14u), member + 4u});
        const u32 first_item = word(rt, frame.at(0x14u));
        if (first_item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF520u});
        call_virtual(rt, ctx, first_item, 0x84u, {frame.at(4u), first_item, 0u});
        const u32 second_item = word(rt, frame.at(4u));
        if (second_item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF520u});
        call_virtual(rt, ctx, second_item, 0x5Cu, {frame.at(8u), second_item});
        const u32 third_item = word(rt, frame.at(0x14u));
        if (third_item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF520u});
        call_virtual(rt, ctx, third_item, 0x84u, {frame.at(0u), third_item, 1u});
        call(rt, ctx, 0x08A565C0u, {object, frame.at(8u), frame.at(0u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(8u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    }
}

// Destructor: sets the vtable 0x08CB75B8, frees the member at +0x38 (func_08C1D728(member,
// *(member+8))), sets the vtable 0x08CB7440 and tail-calls func_08A7D4E4(self).
void func_08A55058(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CB75B8u);
    call(rt, ctx, 0x08C1D728u, {self + 0x38u, word(rt, self + 0x40u)});
    put(rt, self, 0x08CB7440u);
    give(ctx, 0x08CB7440u);
    tail_call(ctx, 0x08A7D4E4u, {self});
}

// func_08A52AB0(a0, 0x08CF6ED8), then tail-calls func_08A5524C with the same two arguments.
void func_08A55338(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument_value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A52AB0u, {self, 0x08CF6ED8u});
    tail_call(ctx, 0x08A5524Cu, {self, argument_value});
}

// func_08A52AB0(a0, 0x08CF6ED8), then tail-calls func_08A55984 with the same two arguments.
void func_08A55A70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument_value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A52AB0u, {self, 0x08CF6ED8u});
    tail_call(ctx, 0x08A55984u, {self, argument_value});
}

// Stores the halfword returned by the virtual slot 0x38 of the object *(a2) (when not null)
// at *(a1+0x1C), or at *(*(a1+0x18)+0xC) when that word is null.
void func_08A55B48(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    const u32 handle = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 dest = word(rt, owner + 0x1Cu);
    give(ctx, dest);
    if (dest == 0u) {
        const u32 block = word(rt, owner + 0x18u);
        if (block == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF6F4u});
        dest = word(rt, block + 0xCu);
    }
    const u32 object = word(rt, handle);
    if (object != 0u) {
        const u32 value = call_virtual(rt, ctx, object, 0x38u, {object});
        put16(rt, dest, value);
    }
}

// Buffer constructor: base func_08A5B828, vtable 0x08CD2100, +0xC data, +0x10 size, +0x14 name;
// without data it allocates `size` bytes with allocate(16, size) or func_08B35840, clears them
// with func_08B36018 and a missing name becomes 0x08B35254.
void func_08A56018(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 name = argument(ctx, 3);
    const u32 allocate = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A5B828u, {self, data, size, name, allocate});
    put(rt, self, 0x08CD2100u);
    put(rt, self + 0x14u, name);
    put(rt, self + 0x0Cu, data);
    put(rt, self + 0x10u, size);
    if (data != 0u || size == 0u) return;
    const u32 allocated = allocate != 0u ? call_pointer(rt, ctx, allocate, {16u, size})
                                         : call(rt, ctx, 0x08B35840u, {16u, size});
    put(rt, self + 0x0Cu, allocated);
    call(rt, ctx, 0x08B36018u, {word(rt, self + 0x0Cu), 0u, size});
    if (word(rt, self + 0x14u) == 0u) put(rt, self + 0x14u, 0x08B35254u);
}

// Same buffer constructor as func_08A56018, returning Word: v0 = 0x08CD2100 on the paths that
// do not allocate, else the result of func_08B36018, or 0x08B35254 when the name was null.
void func_08A560DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 name = argument(ctx, 3);
    const u32 allocate = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A5B828u, {self, data, size, name, allocate});
    put(rt, self, 0x08CD2100u);
    put(rt, self + 0x14u, name);
    put(rt, self + 0x0Cu, data);
    put(rt, self + 0x10u, size);
    give(ctx, 0x08CD2100u);
    if (data != 0u || size == 0u) return;
    const u32 allocated = allocate != 0u ? call_pointer(rt, ctx, allocate, {16u, size})
                                         : call(rt, ctx, 0x08B35840u, {16u, size});
    put(rt, self + 0x0Cu, allocated);
    call(rt, ctx, 0x08B36018u, {allocated, 0u, size});
    if (word(rt, self + 0x14u) == 0u) {
        put(rt, self + 0x14u, 0x08B35254u);
        give(ctx, 0x08B35254u);
    }
}

// Tail-calls the virtual slot 0x12C of the object at *(a0+0x14) with (object, a0, a1); v0 holds
// the vtable when the callee starts.
void func_08A5623C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x12Cu), {object, self, second});
}

} // namespace st_08A5102C
} // namespace gt::game

GT_DECOMP(0x08A5102Cu, gt::game::st_08A5102C::func_08A5102C, gt::ReturnKind::Word);
GT_DECOMP(0x08A527D8u, gt::game::st_08A5102C::func_08A527D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A52AB8u, gt::game::st_08A5102C::func_08A52AB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A54104u, gt::game::st_08A5102C::func_08A54104, gt::ReturnKind::Word);
GT_DECOMP(0x08A55058u, gt::game::st_08A5102C::func_08A55058, gt::ReturnKind::Word);
GT_DECOMP(0x08A55338u, gt::game::st_08A5102C::func_08A55338, gt::ReturnKind::Word);
GT_DECOMP(0x08A55A70u, gt::game::st_08A5102C::func_08A55A70, gt::ReturnKind::Word);
GT_DECOMP(0x08A55B48u, gt::game::st_08A5102C::func_08A55B48, gt::ReturnKind::Word);
GT_DECOMP(0x08A56018u, gt::game::st_08A5102C::func_08A56018, gt::ReturnKind::Void);
GT_DECOMP(0x08A560DCu, gt::game::st_08A5102C::func_08A560DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A5623Cu, gt::game::st_08A5102C::func_08A5623C, gt::ReturnKind::Word);
