// Structured rewrites of functions from 089E5724 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E5724 {

using namespace gt::game::structured;

namespace {

// The object inside the holder at `holder`; an empty holder is reported (with a class name) before the null is used.
static u32 held_object_076(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7A08u});
    return object;
}

} // namespace

// The offset in f0 for `self`, built from the two bounds of 089E56D4 / 089E556C and clamped unless bit 2 of +0x150 is
// set. Returns 0 when 089E4EA0 gives a negative value.
void func_089E5724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(call(rt, ctx, 0x089E4EA0u, {self})) < 0) {
        give_float(ctx, 0.0f);
        return;
    }
    const s32 extra = s16_at(rt, self + 0x128u);
    const float cell = float_at(rt, self + 0x160u) + static_cast<float>(extra);
    const float outer = call_float(rt, ctx, 0x089E56D4u, {self});
    const float inner = call_float(rt, ctx, 0x089E556Cu, {self});
    const float count = static_cast<float>(signed_of(call(rt, ctx, 0x089E4EA0u, {self})));
    const float scale = float_at(rt, self + 0x140u);
    const u32 flags = word(rt, self + 0x150u);
    const float margin = psp_mul(scale, float_at(rt, self + 0x160u));
    const float start = psp_mul(cell, count) + margin;
    float offset = psp_mul(outer, scale) - start;
    if ((flags & 4u) == 0u) {
        if (!(outer <= inner)) {
            offset = psp_mul(outer - inner, float_at(rt, self + 0x148u));
        } else {
            if (0.0f < offset) offset = 0.0f;
            if (offset + inner < outer) offset = outer - inner;
        }
    }
    give_float(ctx, offset);
}

// Under the lock, visits the cells in columns +0x1B8..+0x1BC and rows +0x1C0..+0x1C4 of `self` (a1 goes on to
// 08A01B7C) and hands on the object of every cell but the one in +0x19C, which is done last unless it is that of +0x190.
void func_089E5BF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    constexpr u32 lock = 0x08CF575Cu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08A01C30u, {self, target});
        if (call(rt, ctx, 0x08968C38u, {self}) == 0u) return;
        const s32 current = s32_at(rt, self + 0x19Cu);
        if (current < 0) {
            give(ctx, static_cast<u32>(current));
            return;
        }
        call(rt, ctx, guest::heap_lock, {lock});
        s32 row = s32_at(rt, self + 0x1C0u);
        s32 last_row = s32_at(rt, self + 0x1C4u);
        if (!(last_row < row)) {
            s32 last_column = s32_at(rt, self + 0x1BCu);
            s32 found = -1;
            s32 column = s32_at(rt, self + 0x1B8u);
            for (;;) {
                if (!(last_column < column)) {
                    do {
                        if (column < s32_at(rt, self + 0x154u) && row < s32_at(rt, self + 0x158u)) {
                            const u32 cell = call(rt, ctx, 0x089E4DE0u,
                                                  {self, static_cast<u32>(column), static_cast<u32>(row)});
                            if (cell == word(rt, self + 0x19Cu)) {
                                found = signed_of(cell);
                            } else {
                                const u32 object = call(rt, ctx, 0x089E583Cu, {self, cell});
                                if (object != 0u) call(rt, ctx, 0x08A01B7Cu, {self, target, object});
                                last_column = s32_at(rt, self + 0x1BCu);
                            }
                        }
                        ++column;
                    } while (!(last_column < column));
                    last_row = s32_at(rt, self + 0x1C4u);
                }
                ++row;
                if (last_row < row) break;
                column = s32_at(rt, self + 0x1B8u);
            }
            if (found >= 0) {
                const u32 object = call(rt, ctx, 0x089E583Cu, {self, static_cast<u32>(found)});
                if (object != 0u) {
                    const u32 known = word(rt, self + 0x190u);
                    if (known == 0u || object != known) call(rt, ctx, 0x08A01B7Cu, {self, target, object});
                }
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Under the lock, hands the global holder's object over to `self` (a1 = a value bound to it, a2 = the holder of the new
// object): the old one is detached, the new one set up, and +0x15C takes it. +0x19C is -1 meanwhile.
void func_089E5E90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    constexpr u32 lock = 0x08CF575Cu, global_holder = 0x08CF6ED8u;
    GuestFrame frame(ctx, 0x40u);
    const u32 scratch = frame.at(0x0u), previous = frame.at(0x4u), incoming = frame.at(0x8u);
    const u32 own_holder = self + 0x15Cu;

    call(rt, ctx, 0x08969188u, {previous, global_holder});
    const u32 selected = word(rt, self + 0x19Cu);
    call(rt, ctx, guest::heap_lock, {lock});
    if (previous != own_holder) call(rt, ctx, guest::holder_reset, {previous, word(rt, own_holder)});
    put(rt, self + 0x19Cu, 0xFFFFFFFFu);
    call(rt, ctx, 0x08969188u, {scratch, global_holder});
    if (own_holder != scratch) call(rt, ctx, guest::holder_reset, {own_holder, word(rt, scratch)});
    call(rt, ctx, guest::holder_destroy, {scratch});
    call(rt, ctx, guest::heap_unlock, {lock});

    u32 object = word(rt, previous);
    if (object != 0u) {
        if (value != 0u) {
            call(rt, ctx, 0x089BA4D8u, {object, value});
            object = word(rt, previous);
        }
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7A08u});
        call(rt, ctx, 0x089BA6CCu, {object, 0u});
    }
    if (word(rt, source) != 0u) {
        call(rt, ctx, 0x08969178u, {incoming, source});
        const u32 added = held_object_076(rt, ctx, incoming);
        call(rt, ctx, 0x089BA6CCu, {added, self + 0xE8u});
        if (value != 0u) {
            const u32 bound = held_object_076(rt, ctx, incoming);
            call(rt, ctx, 0x089BAA60u, {bound, value});
        }
        call(rt, ctx, guest::holder_destroy, {incoming});
    }

    call(rt, ctx, guest::heap_lock, {lock});
    if (own_holder != source) call(rt, ctx, guest::holder_reset, {own_holder, word(rt, source)});
    put8(rt, self + 0x1DCu, 1u);
    put(rt, self + 0x19Cu, selected);
    give(ctx, 1u);
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, guest::holder_destroy, {previous});
}

// Calls 089E5E90(self, a1, holder) with a holder made from a2 (and then runs 0896A35C on the object 089E5D98 gives for
// self), or, when a2 is 0, with a copy of the global holder.
void func_089E6050(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (key != 0u) {
        const u32 record = frame.at(0x8u), holder = frame.at(0xCu), current = frame.at(0x4u);
        call(rt, ctx, 0x089BB6C0u, {record, key, 0u, 0u});
        call(rt, ctx, 0x08969244u, {holder, record});
        call(rt, ctx, guest::holder_destroy, {record});
        call(rt, ctx, 0x089E5E90u, {self, value, holder});
        call(rt, ctx, 0x089E5D98u, {current, self});
        const u32 object = held_object_076(rt, ctx, current);
        call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, self + 0x160u, self + 0x164u});
        call(rt, ctx, guest::holder_destroy, {current});
        call(rt, ctx, guest::holder_destroy, {holder});
    } else {
        const u32 holder = frame.at(0x0u);
        call(rt, ctx, 0x08969188u, {holder, 0x08CF6ED8u, 0u, 0u});
        call(rt, ctx, 0x089E5E90u, {self, value, holder});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
}

// Like 089E5E90 for the holder at +0x190 of `owner` (a1 = a value bound to the object, a2 = the holder of the new one):
// it also clears bit 14 of the new object's +0xE0 and gives the value the owner's holder (089AB114).
void func_089E6218(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    constexpr u32 lock = 0x08CF575Cu, global_holder = 0x08CF6ED8u;
    GuestFrame frame(ctx, 0x40u);
    const u32 scratch = frame.at(0x0u), previous = frame.at(0x4u), incoming = frame.at(0x8u);
    const u32 own_holder = owner + 0x190u;

    call(rt, ctx, 0x08969188u, {previous, global_holder});
    call(rt, ctx, guest::heap_lock, {lock});
    if (previous != own_holder) call(rt, ctx, guest::holder_reset, {previous, word(rt, own_holder)});
    call(rt, ctx, 0x08969188u, {scratch, global_holder});
    if (own_holder != scratch) call(rt, ctx, guest::holder_reset, {own_holder, word(rt, scratch)});
    call(rt, ctx, guest::holder_destroy, {scratch});
    call(rt, ctx, guest::heap_unlock, {lock});

    u32 object = word(rt, previous);
    if (object != 0u) {
        if (value != 0u) {
            call(rt, ctx, 0x089BA4D8u, {object, value});
            object = word(rt, previous);
        }
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7A08u});
        call(rt, ctx, 0x089BA6CCu, {object, 0u});
    }
    if (word(rt, source) != 0u) {
        call(rt, ctx, 0x08969178u, {incoming, source});
        const u32 added = held_object_076(rt, ctx, incoming);
        call(rt, ctx, 0x089BA6CCu, {added, owner + 0xE8u});
        const u32 flagged = held_object_076(rt, ctx, incoming);
        put(rt, flagged + 0xE0u, with_bit_field(word(rt, flagged + 0xE0u), 0u, 14u, 1u));
        if (value != 0u) {
            const u32 bound = held_object_076(rt, ctx, incoming);
            call(rt, ctx, 0x089BAA60u, {bound, value});
        }
        call(rt, ctx, guest::holder_destroy, {incoming});
    }

    call(rt, ctx, guest::heap_lock, {lock});
    if (own_holder != source) call(rt, ctx, guest::holder_reset, {own_holder, word(rt, source)});
    if (value != 0u) call(rt, ctx, 0x089AB114u, {value, word(rt, own_holder)});
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, guest::holder_destroy, {previous});
}

// Under the lock, stores the halfword a2 at +0x20 of entry a1 of `self`, when a1 is inside the count of 089E6B00.
void func_089E7020(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    constexpr u32 lock = 0x08CF575Cu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (signed_of(index) >= 0 && signed_of(index) < signed_of(call(rt, ctx, 0x089E6B00u, {self}))) {
            const u32 entry = call(rt, ctx, 0x089E5814u, {self, index});
            put16(rt, entry + 0x20u, value);
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Builds in `self` (returned) the holder of entry a2 of the object a1. When the entry has none and a3 is not 0, one is
// made from 089E5D98(a1) and given to the entry with 089E778C(a1, a2, a3, self).
void func_089E7AF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 maker = argument(ctx, 3);
    constexpr u32 lock = 0x08CF575Cu;
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08969188u, {self, 0x08CF6ED8u});
    call(rt, ctx, guest::heap_lock, {lock});
    const s32 count = signed_of(call(rt, ctx, 0x089E6B00u, {owner}));
    const bool inside = signed_of(index) >= 0 && signed_of(index) < count;
    if (inside) {
        const u32 entry = call(rt, ctx, 0x089E5814u, {owner, index});
        if (self != entry + 0xCu) call(rt, ctx, guest::holder_reset, {self, word(rt, entry + 0xCu)});
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    if (inside && maker != 0u && word(rt, self) == 0u) {
        const u32 base = frame.at(0x0u), name = frame.at(0x4u), made = frame.at(0x8u);
        call(rt, ctx, 0x089E5D98u, {base, owner});
        const u32 object = held_object_076(rt, ctx, base);
        call(rt, ctx, 0x08A77444u, {name, object});
        call(rt, ctx, 0x08969244u, {made, name});
        if (self != made) call(rt, ctx, guest::holder_reset, {self, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        call(rt, ctx, guest::holder_destroy, {name});
        call(rt, ctx, guest::holder_destroy, {base});
        call(rt, ctx, 0x089E778Cu, {owner, index, maker, self});
    }
    give(ctx, self);
}

// Moves forward from the current entry of `self` over a1 accepted entries (089E6C80 rejects, 089E7520 accepts), wrapping
// when bit 1 of +0x150 is set, and selects the last one with 089E7C4C. Returns 1 when it did, else 0.
void func_089E7D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    const u32 group = call(rt, ctx, 0x089E4EA0u, {self});
    u32 index = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0 && signed_of(index) >= 0) {
        ++index;
        if (index == word(rt, self + 0x158u)) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = 0xFFFFFFFFu;
                continue;
            }
            index = 0u;
        } else if (signed_of(index) < 0) {
            continue;
        }
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, group, index});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        --remaining;
        if (call(rt, ctx, 0x089E4EC8u, {self}) == index) index = 0xFFFFFFFFu;  // back at the start
    }
    if (signed_of(index) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, group, index});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

// Moves backward from the current entry of `self` over a1 accepted entries (089E6C80 rejects, 089E7520 accepts), wrapping
// when bit 1 of +0x150 is set, and selects the last one with 089E7C4C. Returns 1 when it did, else 0.
void func_089E7E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    const u32 group = call(rt, ctx, 0x089E4EA0u, {self});
    u32 index = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0 && signed_of(index) >= 0) {
        --index;
        if (signed_of(index) < 0) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = 0xFFFFFFFFu;
                continue;
            }
            index = word(rt, self + 0x158u) - 1u;
            if (signed_of(index) < 0) continue;
        }
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, group, index});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        --remaining;
        if (call(rt, ctx, 0x089E4EC8u, {self}) == index) index = 0xFFFFFFFFu;  // back at the start
    }
    if (signed_of(index) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, group, index});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

} // namespace st_089E5724
} // namespace gt::game

GT_DECOMP(0x089E5724u, gt::game::st_089E5724::func_089E5724, gt::ReturnKind::Float);
GT_DECOMP(0x089E5BF4u, gt::game::st_089E5724::func_089E5BF4, gt::ReturnKind::Word);
GT_DECOMP(0x089E5E90u, gt::game::st_089E5724::func_089E5E90, gt::ReturnKind::Word);
GT_DECOMP(0x089E6050u, gt::game::st_089E5724::func_089E6050, gt::ReturnKind::Word);
GT_DECOMP(0x089E6218u, gt::game::st_089E5724::func_089E6218, gt::ReturnKind::Word);
GT_DECOMP(0x089E7020u, gt::game::st_089E5724::func_089E7020, gt::ReturnKind::Word);
GT_DECOMP(0x089E7AF4u, gt::game::st_089E5724::func_089E7AF4, gt::ReturnKind::Word);
GT_DECOMP(0x089E7D1Cu, gt::game::st_089E5724::func_089E7D1C, gt::ReturnKind::Word);
GT_DECOMP(0x089E7E4Cu, gt::game::st_089E5724::func_089E7E4C, gt::ReturnKind::Word);
