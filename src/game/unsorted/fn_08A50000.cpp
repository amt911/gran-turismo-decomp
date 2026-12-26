// Functions from 08A50000 on, in address order.
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Stores a2 as the position of the stream in a1 when below its size; else error 0x80460008.
GT_FUNCTION(0x08A500D4u, func_08A500D4, Word, (Game &game, u32, u32 stream, u32 position)) {
    u32 result = 0x80460008u;
    if (stream != 0u && position < word(game, stream + 0x8u)) {
        put(game, stream + 0x4u, position);
        result = 0u;
    }
    return result;
}

// First word of the object at +0x10, or of the one at +8 without it.
GT_FUNCTION(0x08A5069Cu, func_08A5069C, Word, (Game &game, u32 self)) {
    u32 object = word(game, self + 0x10u);
    if (object == 0u) object = word(game, self + 8u);
    return word(game, object);
}

// Replaces the entry named `key` in the map at self+0x14: removes the old one, builds a new one and inserts it if it accepts
// the source at self+0. Returns 1 when the new entry was inserted, else 0.
GT_FUNCTION(0x08A50758u, func_08A50758, Word, (Game &game, u32 self, u32 key, u32 context)) {
    Frame frame(game, 0x40u);
    if (key == 0u || s8_at(game, key) == 0) return 0u;
    const u32 tree = self + 0x14u;
    const u32 count = word(game, tree + 0x14u);
    put(game, frame.at(0u), 0u);
    if (count != 0u) {
        u32 node = word(game, tree + 0xCu);
        const u32 end = self + 0x18u;
        while (end != node) {
            const u32 value = word(game, node + 0x10u);
            if (gt_libc_strcmp(game, word(game, value), key) == 0u) {
                if (value != 0u) {
                    func_08A4FC60(game, value);
                    func_08B64654(game, value);
                }
                put(game, frame.at(4u), node);
                const u32 removed = func_08B5F444(game, node, tree + 4u);
                gt_libc_free(game, removed);
                put(game, tree + 0x14u, word(game, tree + 0x14u) - 1u);
                break;
            }
            node = func_08B5F16C(game, node);
        }
    }
    const u32 entry = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08A4FD08(game, entry, key);
    const u32 source = word(game, self);
    put(game, frame.at(0u), entry);
    bool accepted = false;
    if (func_08A4FB80(game, entry, source, context) != 0u) {
        accepted = func_08A4FA18(game, word(game, frame.at(0u)), word(game, self), context) != 0u;
    }
    if (accepted) {
        const u64 inserted = func_08C1CFD0(game, tree, frame.at(0u));
        const u32 position = static_cast<u32>(inserted);
        put(game, frame.at(0x14u), static_cast<u32>(inserted >> 32));
        const u32 flag = u8_at(game, frame.at(0x14u));
        put(game, frame.at(4u), position);
        put8(game, frame.at(8u), flag);
        put(game, frame.at(0x10u), position);
        return 1u;
    }
    const u32 rejected = word(game, frame.at(0u));
    if (rejected != 0u) {
        func_08A4FC60(game, rejected);
        func_08B64654(game, rejected);
    }
    return 0u;
}

// func_08A50A7C with other constants:
GT_FUNCTION(0x08A50A48u, func_08A50A48, Word, (Game &game, u32 self)) {
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
    const u32 node = self + 0x14u;
    const u32 link = self + 0x18u;
    put(game, node + 0x10u, link);
    put(game, node + 0x14u, 0u);
    put(game, node + 4u, 0u);
    put(game, node + 8u, 0u);
    put(game, node + 0xCu, link);
    return node;
}

// Zeroes five words at a0, then builds a small self-referential node at a0+0x14 whose +0xC and +0x10
// slots point to a0+0x18; v0 = a0+0x14, v1 = a0+0x18.
GT_FUNCTION(0x08A50A7Cu, func_08A50A7C, Void, (Game &game, u32 self)) {
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
    const u32 node = self + 0x14u;
    const u32 link = self + 0x18u;
    put(game, node + 0x10u, link);
    put(game, node + 0x14u, 0u);
    put(game, node + 4u, 0u);
    put(game, node + 8u, 0u);
    put(game, node + 0xCu, link);
}

GT_FUNCTION(0x08A50AB0u, func_08A50AB0, Void, (Game &)) {
}

GT_FUNCTION(0x08A50AB8u, func_08A50AB8, Void, (Game &game, u32, u32 a1)) {
    func_08B57DE8(game, a1);
}

GT_FUNCTION(0x08A50F48u, func_08A50F48, Word, (Game &, u32 self)) {
    return self + 20u;
}

// Hash table lookup or insert: probes the table's 16-bit keys for the key of `source`, starting at the count and wrapping at the
// capacity. Gives the matching record; otherwise takes the slot below the count, clears its record, stores key and flags.
GT_FUNCTION(0x08A510B4u, func_08A510B4, Word, (Game &game, u32 table, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 capacity = u16_at(game, table + 0x1Cu);
    const u32 count = word(game, table + 0x20u);
    const u32 keys = word(game, table + 0x10u);
    const u32 key = u16_at(game, source);
    const u32 stop = count + capacity - 1u;
    const u32 previous = signed_of(stop) < signed_of(capacity) ? stop : count - 1u;
    const u32 last = capacity - 1u;
    u32 index = count;
    for (;;) {
        const u32 candidate = u16_at(game, keys + index * 2u);
        if (candidate == key) return word(game, table + 0xCu) + index * u16_at(game, table + 0x1Eu);
        if (candidate == 0u || previous == index) break;
        index = index == last ? 0u : index + 1u;
    }
    const u32 next_count = count != 0u ? count - 1u : capacity - 1u;
    put(game, table + 0x20u, next_count);
    const u32 size = u16_at(game, table + 0x1Eu);
    const u32 record = word(game, table + 0xCu) + next_count * size;
    gt_libc_memset(game, record, 0u, size);
    put16(game, word(game, table + 0x10u) + word(game, table + 0x20u) * 2u, u16_at(game, source));
    put8(game, word(game, table + 0x28u) + word(game, table + 0x20u), u8_at(game, source + 4u) * 2u);
    put8(game, table + 0x5Du, 1u);
    return record;
}

// 0x08A514DC (a0 = the object): mark +0x5C, 0x08B28C74(a0+0x30), 0x08B2E224 and 0x08B2E28C on the +0x2C owner, release the
// +0x28, +0xC and +0x10 blocks, take the global lock, release and clear the +0 and +4 blocks, and tail-call the unlock.
GT_FUNCTION(0x08A514DCu, func_08A514DC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put8(game, self + 0x5Cu, 1u);
    func_08B28C74(game, self + 0x30u);
    func_08B2E224(game, word(game, self + 0x2Cu));
    func_08B2E28C(game, word(game, self + 0x2Cu));
    if (word(game, self + 0x28u) != 0u) gt_libc_free(game, word(game, self + 0x28u));
    if (word(game, self + 0xCu) != 0u) gt_libc_free(game, word(game, self + 0xCu));
    if (word(game, self + 0x10u) != 0u) gt_libc_free(game, word(game, self + 0x10u));
    gt_libc_page_heap_heap_lock(game, 0x08CF6D34u);
    if (word(game, self) != 0u) {
        call_address(game, 0x08C7AC80u, {word(game, self)});
        put(game, self, 0u);
    }
    if (word(game, self + 4u) != 0u) {
        call_address(game, 0x08C7AC80u, {word(game, self + 4u)});
        put(game, self + 4u, 0u);
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, 0x08CF6D34u);
}

// 0x08A5176C: func_08B2E924(this) runs under a 0x10 frame with s0 = this, then func_08A5159C(this) takes over.
GT_FUNCTION(0x08A5176Cu, func_08A5176C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B2E924(game);
    }
    return func_08A5159C(game, self);
}

GT_FUNCTION(0x08A51794u, func_08A51794, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A5179Cu, func_08A5179C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08A517A4u, func_08A517A4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08A517ACu, func_08A517AC, Void, (Game &)) {
}

GT_FUNCTION(0x08A51C88u, func_08A51C88, Word, (Game &game)) {
    return word(game, 0x08CF6D78u);
}

GT_FUNCTION(0x08A51C94u, func_08A51C94, Word, (Game &game)) {
    return func_08A51C88(game);
}

GT_FUNCTION(0x08A51C9Cu, func_08A51C9C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6D78u, answer);
    return result;
}

GT_FUNCTION(0x08A51CC0u, func_08A51CC0, Word, (Game &game)) {
    put(game, 0x08CF6D78u, 0u);
    return ((0x08CF6D78u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A51CCCu, func_08A51CCC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6D64u, 0x08CAF3C0u, 0x38u, 0x08A51C9Cu, 0x08A520B0u, 0x08A51CC0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A51D28u, func_08A51D28, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A51C94(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A51E40u, func_08A51E40, Word, (Game &game, u32 slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, slot, 0x08CF6ED8u);
    }
    return func_08A51D94(game, slot, object);
}

GT_FUNCTION(0x08A51E80u, func_08A51E80, Word, (Game &game, u32 slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, slot, 0x08CF6ED8u);
    }
    return func_08A51D94(game, slot, object);
}

GT_FUNCTION(0x08A51EC0u, func_08A51EC0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A51EC8u, func_08A51EC8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A51ED0u, func_08A51ED0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A51ED8u, func_08A51ED8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A51EE0u, func_08A51EE0, Word, (Game &game, u32 output, u32 a1, u32 field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    Frame frame(game, 0x20);
    u32 value = word(game, field + 0x1C);
    if (value == 0) {
        const u32 node = word(game, field + 0x18);
        if (node == 0) gt_core_null_object_check(game);
        value = word(game, node + 0xC);
    }
    const u32 second = word(game, value + 0x4);
    const u32 first = word(game, value);
    adhoc_new_long_object(game, frame.at(0), a1, first, second);
    func_08A76ABC(game, output, frame.at(0));
    gt_core_holder_destroy(game, frame.at(0));
    return output;
}

// func_08A51F5C(_, slot, holder): the slot's storage (+0x1C, or +0x18's +0xC) takes the held object's
// 64-bit value (virtual +0x50).
GT_FUNCTION(0x08A51F5Cu, func_08A51F5C, Void, (Game &game, u32, u32 slot, u32 holder)) {
    Frame frame(game, 0x10u);
    u32 storage = word(game, slot + 28u);
    if (storage == 0u) {
        const u32 owner = word(game, slot + 24u);
        if (owner == 0u) (void)gt_core_null_object_check(game);
        storage = word(game, owner + 12u);
    }
    if (const u32 held = word(game, holder); held != 0u) {
        high_word_before(game, word(game, held));  // the vtable: the high word of a method that returns none
        const GuestResult value = call_pointer(game, word(game, word(game, held) + 80u), {held});
        put(game, storage, value.v0);
        put(game, storage + 4u, value.v1);
    }
}

GT_FUNCTION(0x08A520BCu, func_08A520BC, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, frame.at(0u), 0x08CAF428u);
    func_08A52660(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    put(game, object, 0x08CB7E20u);
    put(game, frame.at(4u), object);
    func_08A52AB0(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    return gt_core_holder_destroy(game, frame.at(8u));
}

GT_FUNCTION(0x08A52158u, func_08A52158, Word, (Game &game)) {
    return word(game, 0x08CF6D94u);
}

GT_FUNCTION(0x08A52164u, func_08A52164, Word, (Game &game)) {
    return func_08A52158(game);
}

GT_FUNCTION(0x08A5216Cu, func_08A5216C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6D94u, answer);
    return result;
}

GT_FUNCTION(0x08A52190u, func_08A52190, Word, (Game &game)) {
    put(game, 0x08CF6D94u, 0u);
    return ((0x08CF6D94u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A5219Cu, func_08A5219C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6D80u, 0x08CAF438u, 0x38u, 0x08A5216Cu, 0x08A52574u, 0x08A52190u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A521F8u, func_08A521F8, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A52164(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A52310u, func_08A52310, Word, (Game &game, u32 slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, slot, 0x08CF6ED8u);
    }
    return func_08A52264(game, slot, object);
}

// 0x08A52350: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A52264(a0, a1).
GT_FUNCTION(0x08A52350u, func_08A52350, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, self, 0x08CF6ED8u);
    }
    return func_08A52264(game, self, other);
}

GT_FUNCTION(0x08A52390u, func_08A52390, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A52398u, func_08A52398, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A523A0u, func_08A523A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A523A8u, func_08A523A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

// Constructs the result from the request's string (its own, or the one of its owner).
GT_FUNCTION(0x08A523B0u, func_08A523B0, Word, (Game &game, u32 result, u32, u32 request)) {
    u32 text = word(game, request + 0x1Cu);
    Frame frame(game, 0x20u);
    if (text == 0u) {
        const u32 owner = word(game, request + 0x18u);
        if (owner == 0u) gt_core_null_object_check(game);
        text = word(game, owner + 0xCu);
    }
    func_08A5FA8C(game, frame.at(0x0u), word(game, text));
    func_08A76ABC(game, result, frame.at(0x0u));
    gt_core_holder_destroy(game, frame.at(0x0u));
    return result;
}

// func_08A52424(_, x, holder): the int slot of x's frame (+0x1C, else +0x18's +0xC) = the held object's
// virtual +0x4C when there is one.
GT_FUNCTION(0x08A52424u, func_08A52424, Void, (Game &game, u32, u32 x, u32 holder)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    u32 slot = word(game, x + 28u);
    if (slot == 0u) {
        const u32 scope = word(game, x + 24u);
        if (scope == 0u) (void)gt_core_null_object_check(game);
        slot = word(game, scope + 12u);
    }
    if (const u32 object = word(game, holder); object != 0u) {
        answer = call_pointer(game, word(game, word(game, object) + 0x4Cu), {object}).v0;
        put(game, slot, answer);
    }
}

// func_08A520BC with other constants:
GT_FUNCTION(0x08A52580u, func_08A52580, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, frame.at(0u), 0x08CAF4A0u);
    func_08A52660(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    put(game, object, 0x08CB7B30u);
    put(game, frame.at(4u), object);
    func_08A52AB0(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    return gt_core_holder_destroy(game, frame.at(8u));
}

GT_FUNCTION(0x08A5261Cu, func_08A5261C, Word, (Game &game)) {
    return word(game, 0x08CF6DB0u);
}

GT_FUNCTION(0x08A52628u, func_08A52628, Word, (Game &game)) {
    return func_08A5261C(game);
}

GT_FUNCTION(0x08A52630u, func_08A52630, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6DB0u, answer);
    return result;
}

GT_FUNCTION(0x08A52654u, func_08A52654, Word, (Game &game)) {
    put(game, 0x08CF6DB0u, 0u);
    return ((0x08CF6DB0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A52660u, func_08A52660, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A7E88C(game, self, a1);
    put(game, self, 0x08CB7440u);
}

// 0x08A52690: 0x08A7E88C(a0) then the vtable 0x08CB7440 at +0.
GT_FUNCTION(0x08A52690u, func_08A52690, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A7E88C(game, self, a1);
    put(game, self, 0x08CB7440u);
    return 0x08CB7440u;
}

GT_FUNCTION(0x08A526C0u, func_08A526C0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A526E8u, func_08A526E8, Void, (Game &)) {
}

GT_FUNCTION(0x08A526F0u, func_08A526F0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A52718u, func_08A52718, Void, (Game &)) {
}

GT_FUNCTION(0x08A52720u, func_08A52720, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A52748u, func_08A52748, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A52750u, func_08A52750, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A52778u, func_08A52778, Void, (Game &)) {
}

GT_FUNCTION(0x08A52780u, func_08A52780, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A527A8u, func_08A527A8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0x128u);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

// func_08A52824(this) -> func_08A527E8(this) + the virtual at +0x120.
GT_FUNCTION(0x08A52824u, func_08A52824, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 first = func_08A527E8(game, self, a1);
    return first + call_pointer(game, word(game, word(game, self) + 0x120u), {self}).v0;
}

GT_FUNCTION(0x08A52868u, func_08A52868, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6D9Cu, 0x08CAF4B0u, 0x38u, 0x08A52630u, 0x08A52D30u, 0x08A52654u);
    }
    return 0xFFFFu;
}

// Replaces the string handle with the converted one.
GT_FUNCTION(0x08A528C4u, func_08A528C4, Word, (Game &game, u32 a0, u32 handle)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 source = func_08A7BCC0(game, a0);
    const u32 holder = word(game, source);
    const u32 current = word(game, handle);
    const u32 text = word(game, holder + 0x4u);
    put(game, handle, (result = func_08B29E00(game, current, text, word(game, text - 0xCu))));
    return result;
}

GT_FUNCTION(0x08A52900u, func_08A52900, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, arg);
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A52628(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, word(game, arg));
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A5296Cu, func_08A5296C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A52628(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A52A18u, func_08A52A18, Void, (Game &game, u32 out, u32 source)) {
    func_08A7C0D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A5296C(game, out, source);
}

GT_FUNCTION(0x08A52A58u, func_08A52A58, Word, (Game &game, u32 slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A7C0D8(game, slot, 0x08CF6ED8u);
    }
    return func_08A5296C(game, slot, object);
}

GT_FUNCTION(0x08A52A98u, func_08A52A98, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0E8(game, a0, a1);
}

GT_FUNCTION(0x08A52AA0u, func_08A52AA0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0E8(game, a0, a1);
}

GT_FUNCTION(0x08A52AA8u, func_08A52AA8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A7C0D8(game, a0, a1);
}

GT_FUNCTION(0x08A52AB0u, func_08A52AB0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7C0D8(game, a0, a1);
}

// 0x08A52EC4 (a0 = output, a1, a2 = a count, a3 = pointer to a source): with a positive count the source's virtual +0x3C
// gives a value (else -1), 0x08A52A18 fills sp, 0x08A52D3C builds the result at sp+4 from it, which is assigned to a0
// when a0 is not sp+4; both temporaries are destroyed. v0 = the last destroy's.
GT_FUNCTION(0x08A52EC4u, adhoc_init_24EC1C_tsm_new, Word, (Game &game, u32 out, u32 arg1, u32 count, u32 a3)) {
    Frame frame(game, 0x30u);
    u32 value = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(game, a3);
        if (object == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    }
    func_08A52A18(game, frame.at(0u), arg1);
    const u32 first = word(game, frame.at(0u));
    if (first == 0u) gt_core_null_object_check(game);
    func_08A52D3C(game, frame.at(4u), first, value, 0u, 0u);
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A53074u, func_08A53074, Word, (Game &game)) {
    return word(game, 0x08CF6DCCu);
}

GT_FUNCTION(0x08A53080u, func_08A53080, Word, (Game &game)) {
    return func_08A53074(game);
}

GT_FUNCTION(0x08A53088u, func_08A53088, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6DCCu, answer);
    return result;
}

GT_FUNCTION(0x08A530ACu, func_08A530AC, Word, (Game &game)) {
    put(game, 0x08CF6DCCu, 0u);
    return ((0x08CF6DCCu + 0x8000u) & 0xFFFF0000u);
}

// One of two global words, chosen by the flag at +0x58.
GT_FUNCTION(0x08A530B8u, func_08A530B8, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x58u) != 0u ? word(game, 0x08CDF7C4u) : word(game, 0x08CDF7C8u);
}

GT_FUNCTION(0x08A530D8u, func_08A530D8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6DB8u, 0x08CAF528u, 0x5Cu, 0x08A53088u, 0x08A53EA4u, 0x08A530ACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A53134u, func_08A53134, Word, (Game &game, u32 self, u32 out, u32 key)) {
    // Looks a key up in the set at +0x38; assigns the found string, or falls back when absent.
    Frame frame(game, 0x20u);
    const u32 found = func_08C1D1AC(game, self + 0x38u, key);
    if (self + 0x3Cu == found) {
        return func_08A7D708(game, self, out, key);
    }
    func_08A55E14(game, frame.at(0u), key);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A531C0u, func_08A531C0, Word, (Game &game, u32 self, u32, u32 a2)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a2);
    (void)func_08A577FC(game, frame.at(4u), frame.at(0u));
    (void)func_08A76ABC(game, self, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    return self;
}

GT_FUNCTION(0x08A53214u, func_08A53214, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A5321Cu, func_08A5321C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A53224u, func_08A53224, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A5322Cu, func_08A5322C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A53234u, func_08A53234, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A53080(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A532A0u, func_08A532A0, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A53080(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A5334Cu, func_08A5334C, Void, (Game &game, u32 out, u32 source)) {
    func_08A52AB0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A532A0(game, out, source);
}

GT_FUNCTION(0x08A5338Cu, func_08A5338C, Word, (Game &game, u32 slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, slot, 0x08CF6ED8u);
    }
    return func_08A532A0(game, slot, object);
}

// func_08A533CC(this, x) -> a new 24-byte object (func_08B62344): vtable 0x08CD1F18 (after 0x08CD1F30 and func_08A76AA0(+0x4)),
// func_08A577FC(+0x8, &x), +0x10 = this + 0x3C, +0x14 = +0xC = the word this +0x44.
GT_FUNCTION(0x08A533CCu, func_08A533CC, Word, (Game &game, u32 self, u32 x)) {
    const u32 member = word(game, self + 68u);
    Frame frame(game, 0x30u);
    const u32 object = static_cast<u32>(func_08B62344(game, 24u));
    put(game, object, 0x08CD1F30u);
    (void)func_08A76AA0(game, object + 4u);
    put(game, object, 0x08CD1F18u);
    put(game, frame.at(0u), x);
    (void)func_08A577FC(game, object + 8u, frame.at(0u));
    put(game, object + 16u, self + 60u);
    put(game, object + 20u, member);
    put(game, object + 12u, member);
    return object;
}

// func_08A5345C(this) -> the largest of the items' values (virtual +0x124 of each entry's object,
// func_08A52A98) in the tree +0x3C, cached in +0x54 (computed when negative, starting from 1).
GT_FUNCTION(0x08A5345Cu, func_08A5345C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, self + 84u); result = answer;
    if (static_cast<s32>(answer) >= 0) return result;
    put(game, self + 84u, 1u);
    Frame frame(game, 0x30u);
    const u32 end = self + 60u;
    for (u32 node = word(game, self + 68u); node != end;) {
        const u32 entry = word(game, node + 20u);
        if (entry == 0u) (void)gt_core_null_object_check(game);
        (void)func_08A52A98(game, frame.at(0u), entry + 12u);
        u32 item = word(game, frame.at(0u));
        if (item == 0u) (void)gt_core_null_object_check(game);
        const auto value = static_cast<s32>(call_pointer(game, word(game, word(game, item) + 292u), {item}).v0);
        if (static_cast<s32>(word(game, self + 84u)) < value) {
            item = word(game, frame.at(0u));
            if (item == 0u) (void)gt_core_null_object_check(game);
            put(game, self + 84u, call_pointer(game, word(game, word(game, item) + 292u), {item}).v0);
        }
        node = func_08B5F16C(game, node);
        (void)gt_core_holder_destroy(game, frame.at(0u));
    }
    return word(game, self + 84u);
}

// func_08A539AC(self, a1 = fp): n = self[0x4C] (the size of the red-black tree whose header is self + 0x3C, first node self[0x44]); a vector {sp[0xC] begin, sp[0x10] end, sp[0x14] capacity} of n holders is allocated (func_08A5BC20(4 n, 4), filled by func_08C1D3F0 with n copies of a holder made by func_08A5BAB8(sp + 4, 0x08CF6ED8)); every node's value
// object o = node[0x14] (null: func_08A5BB7C(0x08CAF594)) is stored into the slot vector[o[0x14]] by func_08A5BAD8 (unless the slot is the node's own address), the tree walked with func_08B5F16C. self[0x54] = 1; then for every slot i the holder h = sp[8] made by func_08A52A98(sp + 8, slot_object + 0xC) (null: func_08A5BB7C(0x08CAF548))
// gives slot_object[0x10] = func_08A527E8(h, c), c = the slot 0x15C of h (h, c) and self[0x54] = max(self[0x54], the slot 0x124 of h) in the signed sense; h is destroyed (func_08A5B9EC) each round. Then self[0x50] = func_08A527E8(self, c), r = func_08A52824(self, fp), func_08C1D3AC(begin, end, sp) and the vector's block is freed (func_08A5BC54(begin, capacity bytes, 4)); v0 = r.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08A539ACu, func_08A539AC, Word, (Game &game, u32 self, u32 fp)) {
    Frame frame(game, 0x50u);
    const u32 n = word(game, self + 0x4Cu);
    u32 node = word(game, self + 0x44u);
    const u32 header = self + 0x3Cu;
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    const u32 bytes = n << 2u;
    const u32 block = func_08A5BC20(game, bytes, 4u);
    put(game, frame.at(0x14u), block + bytes);
    put(game, frame.at(0xCu), block);
    put(game, frame.at(0x10u), block);
    gt_core_holder_copy_2(game, frame.at(4u), 0x08CF6ED8u);
    func_08C1D3F0(game, block, n, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
    put(game, frame.at(0x10u), bytes + word(game, frame.at(0xCu)));
    while (node != header) {
        const u32 object = word(game, node + 0x14u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 slot = word(game, frame.at(0xCu)) + (word(game, object + 0x14u) << 2u);
        if (slot != node + 0x14u) (void)gt_core_holder_reset(game, slot, word(game, node + 0x14u));
        node = func_08B5F16C(game, node);
    }
    put(game, self + 0x54u, 1u);
    u32 accumulated = 0u;
    if (signed_of(n) > 0) {
        for (u32 i = 0u; i != n; ++i) {
            const u32 slot_object = word(game, word(game, frame.at(0xCu)) + (i << 2u));
            if (slot_object == 0u) (void)gt_core_null_object_check(game);
            func_08A52A98(game, frame.at(8u), slot_object + 0xCu);
            const u32 target = word(game, word(game, frame.at(0xCu)) + (i << 2u));
            if (target == 0u) (void)gt_core_null_object_check(game);
            u32 holder = word(game, frame.at(8u));
            if (holder == 0u) (void)gt_core_null_object_check(game);
            const u32 value = func_08A527E8(game, holder, accumulated);
            put(game, target + 0x10u, value);
            holder = word(game, frame.at(8u));
            if (holder == 0u) (void)gt_core_null_object_check(game);
            accumulated = call_pointer(game, word(game, word(game, holder) + 0x15Cu), {holder, accumulated}).v0;
            holder = word(game, frame.at(8u));
            if (holder == 0u) (void)gt_core_null_object_check(game);
            const u32 measure = call_pointer(game, word(game, word(game, holder) + 0x124u), {holder}).v0;
            if (signed_of(word(game, self + 0x54u)) < signed_of(measure)) {
                holder = word(game, frame.at(8u));
                if (holder == 0u) (void)gt_core_null_object_check(game);
                put(game, self + 0x54u, call_pointer(game, word(game, word(game, holder) + 0x124u), {holder}).v0);
            }
            gt_core_holder_destroy(game, frame.at(8u));
        }
    }
    put(game, self + 0x50u, func_08A527E8(game, self, accumulated));
    const u32 result = func_08A52824(game, self, fp);
    func_08C1D3AC(game, word(game, frame.at(0xCu)), word(game, frame.at(0x10u)), frame.at(0u));
    const u32 begin = word(game, frame.at(0xCu));
    if (begin != 0u) (void)func_08A5BC54(game, begin);
    return result;
}

// Builds a temporary array from the object's tree, adds each entry's name to the text and notifies each entry.
GT_FUNCTION(0x08A53EB0u, func_08A53EB0, Void, (Game &game, u32 self, u32 output)) {
    Frame frame(game, 0x50u);
    const u32 tree = self + 0x38u;
    const u32 header = self + 0x3Cu;
    const u32 name = frame.at(8);
    const s32 count = static_cast<s32>(word(game, tree + 0x14u));
    put(game, frame.at(0xC), 0u);
    const u32 bytes = static_cast<u32>(count) << 3;
    put(game, frame.at(0x10), 0u);
    put(game, frame.at(0x14), 0u);
    u32 node = word(game, tree + 0xCu);
    const u32 memory = func_08A5BC20(game, bytes, 4u);
    put(game, frame.at(0x14), memory + bytes);
    put(game, frame.at(4), 0x08D74FDCu);
    put(game, frame.at(0xC), memory);
    put(game, frame.at(0x10), memory);
    func_08A7C0D8(game, name, 0x08CF6ED8u);
    func_08C1DA98(game, memory, static_cast<u32>(count), frame.at(4));
    gt_core_holder_destroy(game, name);
    const u32 text = word(game, frame.at(4));
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
    u32 array = word(game, frame.at(0xC));
    put(game, frame.at(0x10), bytes + array);
    if (header != node) {
        do {
            u32 entry = word(game, node + 0x14u);
            if (entry == 0u) gt_core_null_object_check(game);
            u32 offset = word(game, entry + 0x14u);
            const u32 key = word(game, node + 0x10u);
            const u32 base = word(game, frame.at(0xC));
            offset <<= 3;
            func_08B855E0(game, base + offset, key + 4u);
            entry = word(game, node + 0x14u);
            const u32 previous = entry;
            if (entry == 0u) {
                gt_core_null_object_check(game);
                entry = word(game, node + 0x14u);
            }
            const u32 place = word(game, previous + 0x14u);
            const u32 field = word(game, frame.at(0xC)) + (place << 3) + 4u;
            if (entry == 0u) gt_core_null_object_check(game);
            if (field != entry + 0xCu) gt_core_holder_reset(game, field, word(game, entry + 0xCu));
            node = func_08B5F16C(game, node);
        } while (node != header);
        array = word(game, frame.at(0xC));
    }
    if (count > 0) {
        s32 index = 0;
        do {
            const u32 offset = static_cast<u32>(index) << 3;
            const u32 label = word(game, array + offset);
            const u32 sink = word(game, output);
            ++index;
            const u32 joined = func_08B29E00(game, sink, label, word(game, label - 0xCu));
            const u32 current = word(game, frame.at(0xC));
            put(game, output, joined);
            const u32 target = word(game, current + offset + 4u);
            if (target == 0u) gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, target) + 0x158u), {target, output});
            array = word(game, frame.at(0xC));
        } while (count != index);
    }
    func_08C1DA0C(game, array, word(game, frame.at(0x10)), frame.at(0));
    const u32 begin = word(game, frame.at(0xC));
    if (begin != 0u) func_08A5BC54(game, begin);
}

} // namespace gt::game
