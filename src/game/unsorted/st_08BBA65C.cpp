// Structured rewrites of functions from 08BBA65C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls the virtual function at +8 of the object in a1 (argument 1), if there is one, with the object as a0 and a1.
GT_FUNCTION(0x08BBA65Cu, func_08BBA65C, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 8u), {object, object});
}

// Tail-calls the virtual function at +8 of the object in a1 (argument 1), if there is one, with the object as a0 and a1.
GT_FUNCTION(0x08BBA67Cu, func_08BBA67C, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 8u), {object, object});
}

// Calls 0x08BBD2DC with a1, the signed byte in a2 and a3, and stores its answer at the address in a0.
GT_FUNCTION(0x08BBD380u, func_08BBD380, Void, (Game &game, u32 out, u32 a1, u32 a2, u32)) {
    Frame frame(game, 0x10u);
    const u32 byte = static_cast<u32>(static_cast<s8>(a2));
    put(game, out, func_08BBD2DC(game, a1, byte));
}

// Runs the member-function pointer at +0x30/+0x34 of the object (a0) while holding the shared block at +0x2C. Unless a flag
// (+0xD / +0xE, chosen by word +0xA8 of the state in a1) is set afterwards, it then lets go of the thing at +8.
GT_FUNCTION(0x08BC0190u, func_08BC0190, Void, (Game &game, u32 self, u32 state)) {
    u32 block;
    u32 vtable;
    {
        Frame frame(game, 0x10u);
        block = word(game, self + 0x2Cu);
        retain_block(game, block);
        const u32 selector = word(game, self + 0x34u);
        put8(game, self + 0xCu, 1u);
        put8(game, self + 0xEu, 0u);
        const u32 base = word(game, self + 0x28u);
        const u32 adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 method;
        if ((selector & 1u) != 0u) {
            method = word(game, word(game, adjusted) + word(game, self + 0x30u));
        } else {
            method = word(game, self + 0x30u);
        }
        call_address(game, method, {adjusted, selector, base});
        u32 flag;
        if (word(game, state + 0xA8u) != 0u) {
            flag = u8_at(game, self + 0xEu);
        } else {
            flag = u8_at(game, self + 0xDu);
            if (flag == 0u) flag = u8_at(game, self + 0xEu);
        }
        if (flag == 0u) {
            const u32 held = word(game, self + 8u);
            call_virtual(game, held, 0xCu, {held, 0u});
            func_08AC05F4(game, self);
            put(game, self + 8u, 0u);
        }
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        vtable = word(game, block);
    }
    call_address(game, word(game, vtable + 0xCu), {block});
}

// Drops one reference of the holder in a1 (count at +4). When the count reaches -1, calls the virtual function at +4 of the
// object it holds (first word) and hands the holder to 0x08B64654.
GT_FUNCTION(0x08BC11DCu, func_08BC11DC, Void, (Game &game, u32, u32 holder)) {
    {
        Frame frame(game, 0x10u);
        const u32 count = word(game, holder + 4u) - 1u;
        put(game, holder + 4u, count);
        if (count != 0xFFFFFFFFu) return;
        const u32 object = word(game, holder);
        if (object != 0u) {
            const u32 vtable = word(game, object);
            low_word_before(game, vtable);
            call_address(game, word(game, vtable + 4u), {object, holder});
        }
    }
    func_08B64654(game, holder);
}

// Destructor of the object in a0: releases the shared blocks at +0xA0, +0x98, +0x8C, +0x84 and +0x2C, then one weak count of
// the block at +0x24, moving the vtable down to the base classes on the way.
GT_FUNCTION(0x08BC12ACu, func_08BC12AC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first_block = word(game, self + 0xA0u);
    put(game, self, 0x08CC5200u);
    release_block(game, first_block);
    release_block(game, word(game, self + 0x98u));
    release_block(game, word(game, self + 0x8Cu));
    release_block(game, word(game, self + 0x84u));
    const u32 base_block = word(game, self + 0x2Cu);
    put(game, self, 0x08CC5220u);
    release_block(game, base_block);
    const u32 weak_block = word(game, self + 0x24u);
    if (weak_block != 0u && count_down(game, weak_block + 8u)) {
        call_virtual(game, weak_block, 0xCu, {weak_block, 1u});
    }
    put(game, self, 0x08CC3000u);
    return 0x08CC3000u;
}

// Clones the 0x18-byte object in a0: allocates a new one with vtable 0x08CC4970 and copies the words +4 to +0x14.
GT_FUNCTION(0x08BC31A0u, func_08BC31A0, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, copy, 0x08CC4970u);
    const u32 field_14 = word(game, source + 0x14u);
    const u32 field_4 = word(game, source + 4u);
    const u32 field_8 = word(game, source + 8u);
    const u32 field_C = word(game, source + 0xCu);
    const u32 field_10 = word(game, source + 0x10u);
    put(game, copy + 0x14u, field_14);
    put(game, copy + 4u, field_4);
    put(game, copy + 8u, field_8);
    put(game, copy + 0xCu, field_C);
    put(game, copy + 0x10u, field_10);
    return copy;
}

// Clones the 0x14-byte object in a0: allocates a new one with vtable 0x08CC4458 and copies the words +4 to +0x10.
GT_FUNCTION(0x08BC31FCu, func_08BC31FC, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, copy, 0x08CC4458u);
    const u32 field_10 = word(game, source + 0x10u);
    const u32 field_4 = word(game, source + 4u);
    const u32 field_8 = word(game, source + 8u);
    const u32 field_C = word(game, source + 0xCu);
    put(game, copy + 0x10u, field_10);
    put(game, copy + 4u, field_4);
    put(game, copy + 8u, field_8);
    put(game, copy + 0xCu, field_C);
    return copy;
}

// Clones the object in a0: allocates 0x14 bytes with vtable 0x08CC4D00 and copies the words +4, +8, +0xC and the byte +0x10.
GT_FUNCTION(0x08BC32D4u, func_08BC32D4, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, copy, 0x08CC4D00u);
    const u32 field_8 = word(game, source + 8u);
    const u32 field_4 = word(game, source + 4u);
    const u32 field_C = word(game, source + 0xCu);
    put(game, copy + 8u, field_8);
    put(game, copy + 4u, field_4);
    put(game, copy + 0xCu, field_C);
    put8(game, copy + 0x10u, u8_at(game, source + 0x10u));
    return copy;
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC5070 and copies the halfword at +4.
GT_FUNCTION(0x08BC3428u, func_08BC3428, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 8u));
    put(game, copy, 0x08CC5070u);
    put16(game, copy + 4u, u16_at(game, source + 4u));
    return copy;
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC5028 and copies the byte at +4.
GT_FUNCTION(0x08BC3464u, func_08BC3464, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 8u));
    put(game, copy, 0x08CC5028u);
    put8(game, copy + 4u, u8_at(game, source + 4u));
    return copy;
}

// Clones the object in a0: allocates 8 bytes with vtable 0x08CC50B8 and copies the halfword at +4.
GT_FUNCTION(0x08BC34A0u, func_08BC34A0, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 copy = static_cast<u32>(func_08B62344(game, 8u));
    put(game, copy, 0x08CC50B8u);
    put16(game, copy + 4u, u16_at(game, source + 4u));
    return copy;
}

} // namespace gt::game
