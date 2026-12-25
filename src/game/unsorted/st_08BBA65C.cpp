// Structured rewrites of functions from 08BBA65C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBA65C {

using namespace gt::game::structured;

// Tail-calls the virtual function at +8 of the object in a1 (argument 1), if there is one, with the object as a0 and a1.
void func_08BBA65C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 8u), {object, object});
}

// Tail-calls the virtual function at +8 of the object in a1 (argument 1), if there is one, with the object as a0 and a1.
void func_08BBA67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 8u), {object, object});
}

// Calls 0x08BBD2DC with a1, the signed byte in a2 and a3, and stores its answer at the address in a0.
void func_08BBD380(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 byte = static_cast<u32>(static_cast<s8>(argument(ctx, 2)));
    put(rt, out, call(rt, ctx, 0x08BBD2DCu, {argument(ctx, 1), byte, argument(ctx, 3)}));
}

// Runs the member-function pointer at +0x30/+0x34 of the object (a0) while holding the shared block at +0x2C. Unless a flag
// (+0xD / +0xE, chosen by word +0xA8 of the state in a1) is set afterwards, it then lets go of the thing at +8.
void func_08BC0190(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    u32 block;
    u32 vtable;
    {
        GuestFrame frame(ctx, 0x10u);
        block = word(rt, self + 0x2Cu);
        retain_block(rt, ctx, block);
        const u32 selector = word(rt, self + 0x34u);
        put8(rt, self + 0xCu, 1u);
        put8(rt, self + 0xEu, 0u);
        const u32 base = word(rt, self + 0x28u);
        const u32 adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 method;
        if ((selector & 1u) != 0u) {
            method = word(rt, word(rt, adjusted) + word(rt, self + 0x30u));
            give(ctx, adjusted);
        } else {
            method = word(rt, self + 0x30u);
            give(ctx, 1u);
        }
        call(rt, ctx, method, {adjusted, selector, base});
        u32 flag;
        if (word(rt, state + 0xA8u) != 0u) {
            flag = u8_at(rt, self + 0xEu);
        } else {
            flag = u8_at(rt, self + 0xDu);
            if (flag == 0u) flag = u8_at(rt, self + 0xEu);
        }
        give(ctx, flag);
        if (flag == 0u) {
            const u32 held = word(rt, self + 8u);
            call_virtual(rt, ctx, held, 0xCu, {held, 0u});
            call(rt, ctx, 0x08AC05F4u, {self});
            put(rt, self + 8u, 0u);
        }
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        vtable = word(rt, block);
        give(ctx, vtable);
    }
    tail_call(ctx, word(rt, vtable + 0xCu), {block});
}

// Drops one reference of the holder in a1 (count at +4). When the count reaches -1, calls the virtual function at +4 of the
// object it holds (first word) and hands the holder to 0x08B64654.
void func_08BC11DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 count = word(rt, holder + 4u) - 1u;
        put(rt, holder + 4u, count);
        give(ctx, count);
        if (count != 0xFFFFFFFFu) return;
        const u32 object = word(rt, holder);
        give(ctx, object);
        if (object != 0u) {
            const u32 vtable = word(rt, object);
            give(ctx, vtable);
            call(rt, ctx, word(rt, vtable + 4u), {object, holder});
        }
    }
    tail_call(ctx, 0x08B64654u, {holder});
}

// Destructor of the object in a0: releases the shared blocks at +0xA0, +0x98, +0x8C, +0x84 and +0x2C, then one weak count of
// the block at +0x24, moving the vtable down to the base classes on the way.
void func_08BC12AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_block = word(rt, self + 0xA0u);
    put(rt, self, 0x08CC5200u);
    release_block(rt, ctx, first_block);
    release_block(rt, ctx, word(rt, self + 0x98u));
    release_block(rt, ctx, word(rt, self + 0x8Cu));
    release_block(rt, ctx, word(rt, self + 0x84u));
    const u32 base_block = word(rt, self + 0x2Cu);
    put(rt, self, 0x08CC5220u);
    release_block(rt, ctx, base_block);
    const u32 weak_block = word(rt, self + 0x24u);
    if (weak_block != 0u && count_down(rt, ctx, weak_block + 8u)) {
        call_virtual(rt, ctx, weak_block, 0xCu, {weak_block, 1u});
    }
    put(rt, self, 0x08CC3000u);
    give(ctx, 0x08CC3000u);
}

// Clones the 0x18-byte object in a0: allocates a new one with vtable 0x08CC4970 and copies the words +4 to +0x14.
void func_08BC31A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, copy, 0x08CC4970u);
    const u32 field_14 = word(rt, source + 0x14u);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_C = word(rt, source + 0xCu);
    const u32 field_10 = word(rt, source + 0x10u);
    put(rt, copy + 0x14u, field_14);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 0xCu, field_C);
    put(rt, copy + 0x10u, field_10);
}

// Clones the 0x14-byte object in a0: allocates a new one with vtable 0x08CC4458 and copies the words +4 to +0x10.
void func_08BC31FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, copy, 0x08CC4458u);
    const u32 field_10 = word(rt, source + 0x10u);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_C = word(rt, source + 0xCu);
    put(rt, copy + 0x10u, field_10);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 0xCu, field_C);
}

// Clones the object in a0: allocates 0x14 bytes with vtable 0x08CC4D00 and copies the words +4, +8, +0xC and the byte +0x10.
void func_08BC32D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, copy, 0x08CC4D00u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_C = word(rt, source + 0xCu);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 0xCu, field_C);
    put8(rt, copy + 0x10u, u8_at(rt, source + 0x10u));
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC5070 and copies the halfword at +4.
void func_08BC3428(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, copy, 0x08CC5070u);
    put16(rt, copy + 4u, u16_at(rt, source + 4u));
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC5028 and copies the byte at +4.
void func_08BC3464(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, copy, 0x08CC5028u);
    put8(rt, copy + 4u, u8_at(rt, source + 4u));
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC50B8 and copies the halfword at +4.
void func_08BC34A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, copy, 0x08CC50B8u);
    put16(rt, copy + 4u, u16_at(rt, source + 4u));
}

} // namespace st_08BBA65C
} // namespace gt::game

GT_DECOMP(0x08BBA65Cu, gt::game::st_08BBA65C::func_08BBA65C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA67Cu, gt::game::st_08BBA65C::func_08BBA67C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBD380u, gt::game::st_08BBA65C::func_08BBD380, gt::ReturnKind::Word);
GT_DECOMP(0x08BC0190u, gt::game::st_08BBA65C::func_08BC0190, gt::ReturnKind::Void);
GT_DECOMP(0x08BC11DCu, gt::game::st_08BBA65C::func_08BC11DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC12ACu, gt::game::st_08BBA65C::func_08BC12AC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC31A0u, gt::game::st_08BBA65C::func_08BC31A0, gt::ReturnKind::Word);
GT_DECOMP(0x08BC31FCu, gt::game::st_08BBA65C::func_08BC31FC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC32D4u, gt::game::st_08BBA65C::func_08BC32D4, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3428u, gt::game::st_08BBA65C::func_08BC3428, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3464u, gt::game::st_08BBA65C::func_08BC3464, gt::ReturnKind::Word);
GT_DECOMP(0x08BC34A0u, gt::game::st_08BBA65C::func_08BC34A0, gt::ReturnKind::Word);
