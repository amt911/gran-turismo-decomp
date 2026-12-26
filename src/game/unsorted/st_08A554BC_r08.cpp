// Structured rewrites of functions from 08A554BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends the item in holder a2 to the byte buffer at a1+0x1C (or the +0xC of a1+0x18): copies the item's data (virtual +0xDC) up to
// its position (virtual +0xD8, limited by the length at a0+0x38), then zero-fills the rest. v0 is the length on an early exit.
GT_FUNCTION(0x08A554BCu, func_08A554BC, Word, (Game &game, u32 buffer, u32 holder, u32 item_holder)) {
    u32 data = 0u, position = 0u, rest = 0u;
    {
        Frame frame(game, 0x20u);
        data = word(game, holder + 0x1Cu);
        if (data == 0u) {
            const u32 node = word(game, holder + 0x18u);
            if (node == 0u) gt_core_null_object_check(game);
            data = word(game, node + 0xCu);
        }
        const u32 length = word(game, buffer + 0x38u);
        if (length == 0u) return length;
        const u32 item = word(game, item_holder);
        if (item == 0u) return length;
        position = length - 1u;
        const u32 at = call_virtual(game, item, 0xD8u, {item}).v0;
        if (at < word(game, buffer + 0x38u)) {
            const u32 again = word(game, item_holder);
            if (again == 0u) gt_core_null_object_check(game);
            position = call_virtual(game, again, 0xD8u, {again}).v0;
        }
        const u32 source = word(game, item_holder);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 bytes = call_virtual(game, source, 0xDCu, {source, 0u}).v0;
        gt_libc_memcpy(game, data, bytes, position);
        rest = word(game, buffer + 0x38u) - position;
    }
    return gt_libc_memset(game, data + position, 0u, rest);
}

// Picks the destination at a1+0x1C (or the +0xC of a1+0x18 when null) and, when *a2 is an object, calls its virtual +0x40 with
// (object, a1, a2) and stores the returned pair at the destination; otherwise v0 stays as the lookup left it.
GT_FUNCTION(0x08A59434u, func_08A59434, Void, (Game &game, u32, u32 record, u32 source)) {
    u32 destination = word(game, record + 0x1Cu);
    Frame frame(game, 0x10u);
    if (destination == 0u) {
        const u32 node = word(game, record + 0x18u);
        if (node == 0u) gt_core_null_object_check(game);
        destination = word(game, node + 0xCu);
    }
    const u32 object = word(game, source);
    if (object == 0u) return;
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x40u);
    high_word_before(game, table);
    const GuestResult both = call_pointer(game, method, {object, record, source});
    const u32 low = both.v0;
    put(game, destination, low);
    put(game, destination + 4u, both.v1);
}

// a0 = self, a1 = output holder, a3 = holder. Takes the word at self+0x14 modulo the virtual +0x4C value of the object *a3,
// wraps it with 0x08A5FA8C into a frame holder, moves it to a1 and releases it.
GT_FUNCTION(0x08A5FF2Cu, func_08A5FF2C, Word, (Game &game, u32 self, u32 output, u32, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, holder);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_table = word(game, first);
    const u32 first_method = word(game, first_table + 0x4Cu);
    call_pointer(game, first_method, {first});
    const u32 second = word(game, holder);
    const u32 dividend = word(game, self + 0x14u);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_table = word(game, second);
    const u32 second_method = word(game, second_table + 0x4Cu);
    const u32 divisor = call_pointer(game, second_method, {second}).v0;
    // `divu` with no zero check: the Allegrex leaves the dividend as the remainder.
    const u32 index = divisor == 0u ? dividend : dividend % divisor;
    func_08A5FA8C(game, frame.at(0u), index);
    if (output != frame.at(0u)) gt_core_holder_reset(game, output, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Takes the 64-bit value of virtual +0x58 of the object in holder a1, makes an object from it (0x08A8B098) and stores it
// in the holder a0.
GT_FUNCTION(0x08A79214u, Object_toDouble, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x58u);
    // The table is in v0, the target in a1, and v1 is left as it was: a callee may hand any of them back.
    low_word_before(game, table);
    const GuestResult both = call_address(game, method, {object, method});
    const u32 low = both.v0;
    const u32 high = both.v1;
    func_08A8B098(game, frame.at(0u), 0u, low, high);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Flips the index of the table 0x08D00440, runs the 0x08B5908C / 0x08B58F84 pair, hands 0x08AFA9F8 the 0xD4-byte entry of
// self+0xFC picked by the word at +0xF8, calls the +0x18 method of the object from 0x08AFAA04, registers a name and ends in 0x08B58874.
GT_FUNCTION(0x08ACF010u, func_08ACF010, Void, (Game &game, u32 self)) {
    const u32 base = self + 0xFCu;
    {
        Frame frame(game, 0x10u);
        const u32 table = 0x08D00440u;
        const u32 previous = word(game, table + 0xCu);
        const u32 second = word(game, table + 8u);
        const u32 step = 1u - previous;
        const u32 first = word(game, table + step * 4u);
        put(game, table + 0xCu, step);
        func_08B5908C(game, first, second);
        func_08B58F84(game);
        u32 entry = base + word(game, self + 0xF8u) * 0xD4u;
        if (u8_at(game, base + 0x426u) != 0u) entry += 0x1A8u;
        func_08AFA9F8(game, entry);
        func_08AFAA10(game, base + 0x350u);
        const u32 object = func_08AFAA04(game);
        call_virtual(game, object, 0x18u, {object});
        u32 index = 0u;
        if (s32_at(game, self + 0x18u) < 2) {
            const float scale = float_of(0x358637BDu);
            const float limit = float_of(0x3C8CA11Cu);
            const float scaled = psp_mul(static_cast<float>(s32_at(game, self + 0xF0u)), scale);
            if (!(limit <= scaled)) index = word(game, self + 0xF8u);
        }
        func_08B571F4(game, 0x08CDFA88u + (index << 6));
    }
    func_08B58874(game, 0x6Du);
}

// Module initialiser for (initialize (a0) 1, priority (a1) 0xFFFF): registers the 2-byte table 0x08C90808 at
// 0x08D40580 and clears 0x08D4056C and the two 0x44-byte entries from 0x08D404E4.
GT_FUNCTION(0x08AD4FE8u, func_08AD4FE8, Word, (Game &game, u32 a0, u32 a1)) {
    if (a0 != 1u) {
        return 1u;
    }
    if (a1 != 0xFFFFu) {
        return 0xFFFFu;
    }
    Frame frame(game, 0x10u);
    func_08B2095C(game, 0x08D40580u, 0x08C90808u, 2u);
    const u32 block = 0x08D4056Cu;
    put(game, block + 0x10u, 0u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, block + offset, 0u);
    for (u32 entry = 0x08D404E4u; entry != block; entry += 0x44u) {
        for (u32 offset = 0u; offset < 0x44u; offset += 4u) put(game, entry + offset, 0u);
    }
    return block;
}

} // namespace gt::game
