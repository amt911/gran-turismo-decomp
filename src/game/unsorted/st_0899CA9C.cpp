// Structured rewrites of functions from 0899CA9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899CA9C {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string whose characters start at `text` (the header is 0xC bytes before them; the empty
// string is left alone). `sink` is the stack byte that the deallocation takes.
static void release_string_567(Runtime &rt, AllegrexContext &ctx, u32 text, u32 sink) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, sink});
}

} // namespace

// Destructor of `self`: resets its vtable, destroys the holders at +0x28 and +0x24, releases the object at +0x20 and
// ends in 0x089BA380.
void func_0899CA9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBCAB0u);
        give(ctx, 0x08CBCAB0u);
        call(rt, ctx, guest::holder_destroy, {self + 0x28u});
        call(rt, ctx, guest::holder_destroy, {self + 0x24u});
        const u32 held = word(rt, self + 0x20u);
        give(ctx, held);
        if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    }
    tail_call(ctx, 0x089BA380u, {self});
}

// Tells whether `code` (a1) belongs to a small set of character codes; which set depends on the answer of 0x0899D3CC.
void func_0899D48C(Runtime &rt, AllegrexContext &ctx) {
    const u32 code = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 mode = call(rt, ctx, 0x0899D3CCu, {argument(ctx, 0), code});
    bool listed;
    if (mode != 0u) {
        if (code == 0xFEE7u) listed = true;
        else if (signed_of(code) > 0xFEE7) listed = code == 0xFF53u || code == 0xFF98u;
        else listed = code == 0xFEE5u;
    } else {
        if (code == 0xFF54u) listed = true;
        else if (signed_of(code) > 0xFF54) listed = code == 0xFF99u;
        else listed = code - 0xFEE6u < 2u;
    }
    give(ctx, listed ? 1u : 0u);
}

// Initialises the object `self` on top of its base (0x089A2528): vtables, flags, default floats, four members at +0x160
// and the call of 0x0896A9C4 with the values 256 and 24.
void func_0899D908(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089A2528u, {self});

    const u32 flags = with_bit_field(word(rt, self + 0x13Cu) | 3u, 0u, 2u, 5u);
    put(rt, self, 0x08CCB5F8u);
    put(rt, self + 0x38u, 0x08CCB850u);
    put(rt, self + 0x13Cu, flags);
    put_float(rt, self + 0x130u, 100.0f);
    put_float(rt, self + 0x134u, 1.0f);
    put_float(rt, self + 0x120u, 0.0f);
    put_float(rt, self + 0x124u, 0.0f);
    put_float(rt, self + 0x128u, 100.0f);
    put_float(rt, self + 0x12Cu, 0.0f);
    put_float(rt, self + 0x138u, 0.0f);
    put_float(rt, self + 0x140u, 0.0f);
    put_float(rt, self + 0x148u, 0.0f);
    put_float(rt, self + 0x144u, 0.0f);
    put_float(rt, self + 0x150u, 0.0f);
    put_float(rt, self + 0x14Cu, 0.0f);
    put(rt, self + 0x154u, 0u);
    put(rt, self + 0x158u, 0u);
    put(rt, self + 0x15Cu, 0u);

    call(rt, ctx, 0x08A76AA0u, {self + 0x160u, self + 0x140u});
    call(rt, ctx, 0x08A76AA0u, {self + 0x164u});
    call(rt, ctx, 0x08A76AA0u, {self + 0x168u});
    call(rt, ctx, 0x08A76AA0u, {self + 0x16Cu});

    put_float(rt, frame.at(4u), 256.0f);
    put_float(rt, frame.at(0u), 24.0f);
    call(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(4u), frame.at(0u)});

    const u32 state = word(rt, self + 0xE0u) | 0x20000u;
    const u32 options = word(rt, self + 0x110u) & ~1u;
    put(rt, self + 0x110u, options);
    put(rt, self + 0xE0u, state);
    give(ctx, options);
}

// Returns the float at +0x24 of a 40-byte entry of the table at self+0xA8. The entry is the one numbered self+0xA4,
// counted from the end (the count comes from the virtual at +0x1C8) when the byte at self+0x8C is set.
void func_089A0B28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, self + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, self, 0x1C8u, {self});
        index = count - word(rt, self + 0xA4u) - 1u;
    } else {
        index = word(rt, self + 0xA4u);
    }
    const u32 table = word(rt, self + 0xA8u);
    give_float(ctx, float_at(rt, table + index * 40u + 0x24u));
}

// Returns the float at +0x20 of a 40-byte entry of the table at self+0xA8. The entry is the one numbered self+0xA4,
// counted from the end (the count comes from the virtual at +0x1C8) when the byte at self+0x8C is set.
void func_089A0DB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, self + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, self, 0x1C8u, {self});
        index = count - word(rt, self + 0xA4u) - 1u;
    } else {
        index = word(rt, self + 0xA4u);
    }
    const u32 table = word(rt, self + 0xA8u);
    give_float(ctx, float_at(rt, table + index * 40u + 0x20u));
}

// For an `index` below the count of `self` (virtual +0x1C8), passes that 40-byte entry of the list at self+0xA8 to
// 0x08BF5450. Otherwise builds a new entry on the stack and appends it to the list (0x08BF5120 when it is full).
void func_089A2074(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = self + 0xA8u;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(call_virtual(rt, ctx, self, 0x1C8u, {self}))) {
        const u32 entry = word(rt, list) + index * 40u;
        call(rt, ctx, 0x08BF5450u, {list, entry + 0x28u, entry});
        return;
    }
    call(rt, ctx, 0x089D76A8u, {frame.at(0u)});
    const u32 cursor = word(rt, list + 4u);
    const u32 end = word(rt, list + 8u);
    put(rt, frame.at(0u), 0x08CCE6E0u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    if (cursor == end) {
        call(rt, ctx, 0x08BF5120u, {list, cursor, frame.at(0u)});
    } else {
        u32 last = cursor;
        if (cursor != 0u) {
            for (u32 offset = 0u; offset < 0x28u; offset += 4u) put(rt, cursor + offset, word(rt, frame.at(offset)));
            last = word(rt, list + 4u);
        }
        put(rt, list + 4u, last + 0x28u);
    }
    put(rt, frame.at(0u), 0x08CCE6E0u);
    give(ctx, 0x08CCE6E0u);
    call(rt, ctx, 0x089D6684u, {frame.at(0u)});
}

// Empties the list at self+0x13C, hands a two-word object {0x08CCE7C0, self} to the virtual at +0x134 and, when
// 0x089A3130 answers zero, calls 0x089A3868(self, 1, 0, 0).
void func_089A4070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = self + 0x13Cu;
    call(rt, ctx, 0x08BF5ADCu, {list});
    put(rt, list + 4u, list);
    put(rt, frame.at(0u), 0x08CCE7C0u);
    put(rt, self + 0x13Cu, list);
    put(rt, frame.at(4u), self);
    call_virtual(rt, ctx, self, 0x134u, {self, frame.at(0u)});
    if (call(rt, ctx, 0x089A3130u, {self}) == 0u) call(rt, ctx, 0x089A3868u, {self, 1u}, {0.0f, 0.0f});
}

// Looks `key` (a2) up in the container at self+0x16C. Returns 0 when it is not there; else 1, after storing the found
// node's value in the holder `out` (a1) unless that holder is the node's own.
void func_089A4284(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08BF63A8u, {self + 0x16Cu, key});
    const bool found = self + 0x170u != node;
    if (found && out != node + 0x14u) call(rt, ctx, guest::holder_reset, {out, word(rt, node + 0x14u)});
    give(ctx, found ? 1u : 0u);
}

// Fills the holder `out` with the value object for `text` of `owner` and returns `out`: a1 owner, a2 text, a3 and t0 two
// byte flags stored at +0x10 / +0x11 of the object, t1 whether to look it up first and register it afterwards.
void func_089A50A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    const u32 flag_a = argument(ctx, 3) & 0xFFu;
    const u32 flag_b = argument(ctx, 4) & 0xFFu;
    u32 cached = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x089E4C14u, {out, 0x08CF6ED8u});
    if (cached != 0u) {
        if (call(rt, ctx, 0x089A41A8u, {owner, out, text}) != 0u || call(rt, ctx, 0x089A4284u, {owner, out, text}) != 0u) {
            give(ctx, out);
            return;
        }
    }
    u32 saved_state = 0u;
    if ((word(rt, owner + 0x138u) & 2u) != 0u) saved_state = call(rt, ctx, 0x08B3544Cu, {0xFFFFFFF0u});

    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA4EF8u, frame.at(1u)});
    const u32 chars = word(rt, text);
    const u32 other = word(rt, frame.at(4u));
    const u32 length = word(rt, chars - 0xCu);
    const u32 other_length = word(rt, other - 0xCu);
    u32 difference = length - other_length;
    const u32 order = call(rt, ctx, guest::memcmp, {chars, other, other_length < length ? other_length : length});
    if (order != 0u) difference = order;
    release_string_567(rt, ctx, other, frame.at(0u));

    u32 temporary;
    if (difference == 0u) {
        temporary = frame.at(0x10u);
        call(rt, ctx, 0x089F52BCu, {temporary, owner});
    } else {
        temporary = frame.at(0xCu);
        call(rt, ctx, 0x089E4C2Cu, {temporary, owner});
    }
    if (out != temporary) call(rt, ctx, guest::holder_reset, {out, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});

    u32 object = word(rt, out);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4F08u});
    put8(rt, object + 0x10u, flag_a);
    object = word(rt, out);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4F08u});
    put8(rt, object + 0x11u, flag_b);
    object = word(rt, out);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4F08u});
    if (call_virtual(rt, ctx, object, 0x18u, {object, text}) == 0u) {
        const u32 fallback = frame.at(8u);
        call(rt, ctx, 0x089E4C14u, {fallback, 0x08CF6ED8u});
        if (out != fallback) call(rt, ctx, guest::holder_reset, {out, word(rt, fallback)});
        call(rt, ctx, guest::holder_destroy, {fallback});
        cached = 0u;
    }
    if ((word(rt, owner + 0x138u) & 2u) != 0u) call(rt, ctx, 0x08B3544Cu, {saved_state});
    if (cached != 0u) call(rt, ctx, 0x089A4EFCu, {owner, text, out});
    give(ctx, out);
}

// When the flags at self+0x138 allow it (bytes a2 zero, a3 and t0 non-zero, 0x089A4250 zero), makes a holder for `self`,
// offers `target` (a1) to its virtual +0x18 and, if accepted, runs 0x089A54A0. Early exits return 1.
void func_089A5614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 skip = argument(ctx, 2) & 0xFFu;
    const u32 first_option = argument(ctx, 3) & 0xFFu;
    const u32 second_option = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if ((word(rt, self + 0x138u) & 5u) != 1u) return;
    if (skip != 0u || first_option == 0u || second_option == 0u) return;
    if (call(rt, ctx, 0x089A4250u, {self, target, skip, first_option, second_option}) != 0u) return;

    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089E4C2Cu, {holder, self});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4F08u});
    if (call_virtual(rt, ctx, object, 0x18u, {object, target}) != 0u) call(rt, ctx, 0x089A54A0u, {self, target, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Destructor of `self`: resets both vtables, frees the containers and members from +0x16C down to +0x13C, releases the
// three strings at +0x130, +0x12C and +0x128 and ends with the base destructor 0x089A29E4.
void func_089A5AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBAD20u);
    put(rt, self + 0x38u, 0x08CBAF78u);
    call(rt, ctx, 0x08BF7980u, {self + 0x16Cu, word(rt, self + 0x174u)});
    call(rt, ctx, 0x08BF738Cu, {self + 0x154u, word(rt, self + 0x15Cu)});
    call(rt, ctx, guest::holder_destroy, {self + 0x150u});
    const u32 held = word(rt, self + 0x144u);
    if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    call(rt, ctx, 0x08BF5ADCu, {self + 0x13Cu});
    give(ctx, 0x000A0000u);  // upper half of the empty string's address
    release_string_567(rt, ctx, word(rt, self + 0x130u), frame.at(2u));
    release_string_567(rt, ctx, word(rt, self + 0x12Cu), frame.at(1u));
    release_string_567(rt, ctx, word(rt, self + 0x128u), frame.at(0u));
    call(rt, ctx, 0x089A29E4u, {self});
}

// Constructor of `self` on top of 0x089A2528: vtables, name string, flags, two empty strings, the member at +0x150 and
// the two empty containers at +0x154 and +0x16C. Returns the flags word at +0x60 with bit 3 set.
void func_089A5DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089A2528u, {self});
    put(rt, self, 0x08CBAD20u);
    put(rt, self + 0x38u, 0x08CBAF78u);
    put(rt, self + 0x120u, 0u);
    put(rt, self + 0x124u, 0u);
    call(rt, ctx, 0x08B85EB8u, {self + 0x128u, 0x08CA4F10u, frame.at(0u)});

    u32 mode = with_bit_field(word(rt, self + 0x138u), 0u, 0u, 4u) | 0x10u;
    mode = with_bit_field(mode, 0u, 5u, 2u);
    put(rt, self + 0x138u, mode);
    put(rt, self + 0x130u, 0x08D74FDCu);
    put(rt, self + 0x12Cu, 0x08D74FDCu);
    put(rt, self + 0x134u, 0u);
    const u32 flag = u8_at(rt, 0x08CF38F0u);
    const u32 ring = self + 0x13Cu;
    put(rt, self + 0x13Cu, ring);
    mode = with_bit_field(with_bit_field(mode, flag, 7u, 1u) | 0x100u, 0u, 9u, 1u);
    put(rt, self + 0x138u, mode);
    put(rt, ring + 4u, ring);
    put(rt, self + 0x144u, 0u);
    put(rt, self + 0x148u, 0u);
    put(rt, self + 0x14Cu, 0u);
    call(rt, ctx, 0x089F09DCu, {self + 0x150u, 0x08CF6ED8u, flag, ring});

    const u32 tree = self + 0x154u;
    const u32 other_tree = self + 0x16Cu;
    const u32 tree_header = self + 0x158u;
    const u32 other_header = self + 0x170u;
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0x10u, tree_header);
    put(rt, tree + 4u, 0u);
    put(rt, tree + 8u, 0u);
    put(rt, tree + 0xCu, tree_header);
    put(rt, other_tree + 0x10u, other_header);
    put(rt, other_tree + 4u, 0u);
    put(rt, other_tree + 0x14u, 0u);
    put(rt, other_tree + 8u, 0u);
    put(rt, other_tree + 0xCu, other_header);
    put(rt, self + 0x110u, word(rt, self + 0x110u) | 1u);
    call(rt, ctx, 0x0896A824u, {self, 0u, tree_header, other_header});

    const u32 result = word(rt, self + 0x60u) | 8u;
    put(rt, self + 0x60u, result);
    give(ctx, result);
}

} // namespace st_0899CA9C
} // namespace gt::game

GT_DECOMP(0x0899CA9Cu, gt::game::st_0899CA9C::func_0899CA9C, gt::ReturnKind::Word);
GT_DECOMP(0x0899D48Cu, gt::game::st_0899CA9C::func_0899D48C, gt::ReturnKind::Word);
GT_DECOMP(0x0899D908u, gt::game::st_0899CA9C::func_0899D908, gt::ReturnKind::Word);
GT_DECOMP(0x089A0B28u, gt::game::st_0899CA9C::func_089A0B28, gt::ReturnKind::Float);
GT_DECOMP(0x089A0DB4u, gt::game::st_0899CA9C::func_089A0DB4, gt::ReturnKind::Float);
GT_DECOMP(0x089A2074u, gt::game::st_0899CA9C::func_089A2074, gt::ReturnKind::Word);
GT_DECOMP(0x089A4070u, gt::game::st_0899CA9C::func_089A4070, gt::ReturnKind::Word);
GT_DECOMP(0x089A4284u, gt::game::st_0899CA9C::func_089A4284, gt::ReturnKind::Word);
GT_DECOMP(0x089A50A0u, gt::game::st_0899CA9C::func_089A50A0, gt::ReturnKind::Word);
GT_DECOMP(0x089A5614u, gt::game::st_0899CA9C::func_089A5614, gt::ReturnKind::Word);
GT_DECOMP(0x089A5AB0u, gt::game::st_0899CA9C::func_089A5AB0, gt::ReturnKind::Word);
GT_DECOMP(0x089A5DD0u, gt::game::st_0899CA9C::func_089A5DD0, gt::ReturnKind::Word);
