// Functions from 08BB0000 on, in address order.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BB0AC0u, Class_08CC3030_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0AD0u, Class_08CC3030_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0AE0u, func_08BB0AE0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0AF0u, func_08BB0AF0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0B00u, func_08BB0B00, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0B10u, func_08BB0B10, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0B20u, func_08BB0B20, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0B30u, func_08BB0B30, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0B40u, func_08BB0B40, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0B50u, func_08BB0B50, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0B60u, func_08BB0B60, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0B70u, func_08BB0B70, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0B80u, func_08BB0B80, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0B90u, func_08BB0B90, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0BA0u, func_08BB0BA0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    return methods_08CC3030;
}

GT_FUNCTION(0x08BB0BB0u, func_08BB0BB0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0BC0u, Class_08CC3138_destroy, Word, (Game &game, Ptr<Object_088B26BC> self)) {
    self->method_table = methods_08CC3138;
    return methods_08CC3138;
}

GT_FUNCTION(0x08BB0BD0u, Class_08CC3138_destroy_and_free, Void, (Game &game, Ptr<Object_088B26BC> self)) {
    self->method_table = methods_08CC3138;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0BE0u, func_08BB0BE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB0BE8u, func_08BB0BE8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB0BF0u, func_08BB0BF0, Void, (Game &)) {
}

GT_FUNCTION(0x08BB0BF8u, func_08BB0BF8, Void, (Game &)) {
}

GT_FUNCTION(0x08BB0C00u, func_08BB0C00, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB0C08u, Class_08CC31A0_destroy, Word, (Game &game, Ptr<Object_088B31D0> self)) {
    self->method_table = methods_08CC31A0;
    return methods_08CC31A0;
}

GT_FUNCTION(0x08BB0C18u, Class_08CC31A0_destroy_and_free, Void, (Game &game, Ptr<Object_088B31D0> self)) {
    self->method_table = methods_08CC31A0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB0C28u, Class_08CC30D0_run_two_step_call, Word, (Game &game, Ptr<Object_088984E4> self)) {
    u32 made = 0u;
    {
        GT_FRAME(0x10u);
        made = func_088B16D4(game, self);
    }
    return func_088B18A8(game, made);
}

GT_FUNCTION(0x08BB0C48u, func_08BB0C48, Word, (Game &game)) {
    return func_088B18B8(game);
}

GT_FUNCTION(0x08BB0C50u, func_08BB0C50, Void, (Game &game, u32)) {
    func_088B1930(game);
}

// fill_pool_inline_words / clear_pool_pointer_array(first, last, value): every word of [first, last) = *value.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty range (returns at once; the load of *value in the delay slot has no effect).
GT_FUNCTION(0x08BB0C58u, fill_pool_inline_words, Void, (Game &game, Ptr<u32> p, Ptr<Object_08BB0C58_1> last, Ptr<Object_08BB0C58_2> object)) {
    if (p == last) return;
    const u32 value = object->f0;
    do {
        *p = value;
        ++p;
    } while (p != last);
}

GT_FUNCTION(0x08BB0C78u, clear_pool_pointer_array, Void, (Game &game, Ptr<u32> p, u32 last, Ptr<Object_08BB0C78_2> object)) {
    if (p == last) return;
    const u32 value = object->f0;
    do {
        *p = value;
        ++p;
    } while (p != last);
}

// 0x08BB0D40 (a0 = first, a1 = end, a2 = descriptor: function at +0, stride at +4): for each 0x400-byte block from
// a0 to a1 the descriptor's function is called with (block + stride/2), or with the target
// [word(argument) + function] when the stride's low bit is set. v0 = the function, v1 = the stride.
GT_FUNCTION(0x08BB0D40u, call_method_on_each_block, DoubleWord, (Game &game, Ptr<Object_088B4740> begin, Ptr<Object_088B4740> end, Ptr<Object_08BB0D40_2> descriptor)) {
    GT_FRAME(0x40u);
    const u32 function = descriptor->function;
    const u32 stride = descriptor->stride;
    if (begin == end) {
        return pair(function, stride);
    }
    const u32 half = static_cast<u32>(static_cast<s32>(stride) >> 1);
    const bool indirect = (stride & 1u) != 0u;
    Ptr<Object_088B4740> source = begin;
    Ptr<Object_08BB0D40_object> object = begin + half;
    do {
        u32 target = function;
        if (indirect) target = word(game, object->f0 + function);
        ++source;
        call_pointer(game, target, {object});
        ++object;
    } while (end != source);
    return pair(function, stride);
}

GT_FUNCTION(0x08BB0E20u, write_settings_and_stream_byte_void, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 1u);
}

// func_XXXXXXXX (call with a constant): see call_with_constant.
GT_FUNCTION(0x08BB0E4Cu, write_eight_bytes, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, source, 8u);
}

GT_FUNCTION(0x08BB0E78u, write_settings_byte_returning_writer, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 1u);
    return self;
}

GT_FUNCTION(0x08BB0EA4u, read_settings_and_stream_byte_void, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 1u);
}

GT_FUNCTION(0x08BB0ED0u, read_eight_bytes_2, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 8u);
}

GT_FUNCTION(0x08BB0EFCu, read_settings_byte_returning_reader, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 1u);
    return self;
}

GT_FUNCTION(0x08BB1304u, func_08BB1304, Void, (Game &, u32 cursor, Ptr<u8> last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB1314u, func_08BB1314, Void, (Game &, u32 cursor, Ptr<Object_08BB1314_1> last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB153Cu, Class_08CC30A0_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC30A0_destroy_and_free(game, self + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BB15DCu, Class_08CC30A0_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC30A0_destroy(game, self + 0xFFFFFFFCu);
}

GT_FUNCTION(0x08BB15E4u, write_four_bytes, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, source, 4u);
}

// func_XXXXXXXX (call with a constant): write_bytes_and_advance(this, source, CONSTANT); v0 = this.
GT_FUNCTION(0x08BB1610u, write_record_byte_returning_writer, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 1u);
    return self;
}

GT_FUNCTION(0x08BB163Cu, write_record_byte_void, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 1u);
}

GT_FUNCTION(0x08BB1668u, read_four_bytes, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 4u);
}

GT_FUNCTION(0x08BB1694u, read_record_byte_returning_reader, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 1u);
    return self;
}

GT_FUNCTION(0x08BB16C0u, read_record_byte_void, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 1u);
}

GT_FUNCTION(0x08BB1710u, Class_08CC3240_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3240;
    return methods_08CC3240;
}

GT_FUNCTION(0x08BB1720u, Class_08CC3240_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3240;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB1730u, func_08BB1730, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB1738u, func_08BB1738, Void, (Game &)) {
}

GT_FUNCTION(0x08BB1740u, func_08BB1740, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1748u, func_08BB1748, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1750u, func_08BB1750, Float, (Game &)) {
    return 0.0f;
}

// func_08A06EAC with other constants:
GT_FUNCTION(0x08BB1758u, func_08BB1758, Word, (Game &game, Ptr<Object_08BB1758> self)) {
    const Ptr<Object_08BB1758_vtable> vtable = self->method_table;
    const u32 method = vtable->f20;
    low_word_before(game, method);
    return call_pointer(game, method, {self, 0u}).v0;
}

GT_FUNCTION(0x08BB176Cu, func_08BB176C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1774u, func_08BB1774, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB177Cu, func_08BB177C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB1784u, func_08BB1784, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB178Cu, func_08BB178C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB1794u, func_08BB1794, Void, (Game &)) {
}

GT_FUNCTION(0x08BB179Cu, func_08BB179C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17A4u, func_08BB17A4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17ACu, Class_08CC3200_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3200;
    return methods_08CC3200;
}

GT_FUNCTION(0x08BB17BCu, Class_08CC3200_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3200;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB17CCu, func_08BB17CC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BB17D4u, func_08BB17D4, Void, (Game &)) {
}

GT_FUNCTION(0x08BB17DCu, func_08BB17DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB17E4u, func_08BB17E4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17ECu, func_08BB17EC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17F4u, func_08BB17F4, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB17FCu, func_08BB17FC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1804u, func_08BB1804, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB180Cu, func_08BB180C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB1814u, write_180_bytes, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 180u);
    return self;
}

GT_FUNCTION(0x08BB1840u, write_200_bytes, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 200u);
    return self;
}

// func_XXXXXXXX (call with a constant): worker(this, source, CONSTANT); v0 = this.
GT_FUNCTION(0x08BB186Cu, write_168_bytes, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance(game, self, pointer_cast<Object_088BA424_1>(source), 168u);
    return self;
}

GT_FUNCTION(0x08BB1898u, read_180_bytes, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 0xB4u);
    return self;
}

GT_FUNCTION(0x08BB18C4u, read_200_bytes, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 0xC8u);
    return self;
}

GT_FUNCTION(0x08BB18F0u, read_168_bytes, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> destination)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance(game, self, destination, 0xA8u);
    return self;
}

GT_FUNCTION(0x08BB1B08u, func_08BB1B08, Void, (Game &)) {
}

GT_FUNCTION(0x08BB1B10u, func_08BB1B10, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB1B20u, func_08BB1B20, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BB1B30u, func_08BB1B30, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// Whether the count at +0x10 is below the argument.
GT_FUNCTION(0x08BB1B40u, func_08BB1B40, Word, (Game &game, Ptr<Object_08BB1B40> self, u32 limit)) {
    return self->f10 < limit ? 1u : 0u;
}

GT_FUNCTION(0x08BB1B4Cu, func_08BB1B4C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// copy_words_skip_null_dest(first, last, dest) -> dest after: *dest++ = *first++ for each word of [first, last), a null dest only advancing.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (the copy loop, null dest included).
GT_FUNCTION(0x08BB1B5Cu, copy_words_skip_null_dest, Word, (Game &game, Ptr<u32> source, u32 last, Ptr<u32> destination)) {
    if (source != last) {
        do {
            if (destination != 0u) *destination = *source;
            ++source;
            ++destination;
        } while (last != source);
    }
    return destination;
}

GT_FUNCTION(0x08BB1B8Cu, func_08BB1B8C, Void, (Game &, Ptr<Object_08BB1B8C> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

// 0x08BB1B9C: copies the (source - dest) & ~3 bytes of the buffer tail: calls 0x08B79BAC(dest, source, n), then 0x08BB1B8C(n + dest, *(a0+4), sp)
// and *(a0+4) -= the byte count; v0 = dest.
GT_FUNCTION(0x08BB1B9Cu, erase_word_range, Word, (Game &game, Ptr<Object_08BB1B9C> self, Ptr<u8> dest, Ptr<u8> source)) {
    GT_FRAME(0x30u);
    const u32 count = (source - dest) & ~3u;
    const u32 n = self->end - source;
    gt_libc_memmove(game, dest, source, n);
    const u32 remaining = self->end;
    func_08BB1B8C(game, n + dest, remaining);
    self->end -= count;
    return dest;
}

GT_FUNCTION(0x08BB1C1Cu, func_08BB1C1C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// 0x08BB1C2C: the same as 0x08BB1B9C with 0x08BB1C1C as its second callee.
GT_FUNCTION(0x08BB1C2Cu, erase_word_range_2, Word, (Game &game, Ptr<Object_08BB1C2C> self, Ptr<u8> dest, Ptr<u8> source)) {
    GT_FRAME(0x30u);
    const u32 count = (source - dest) & ~3u;
    const u32 n = self->f4 - source;
    gt_libc_memmove(game, dest, source, n);
    const u32 remaining = self->f4;
    func_08BB1C1C(game, n + dest, remaining);
    self->f4 -= count;
    return dest;
}

// find_upper_bound(begin, end, key, compare): the upper bound of *key in the sorted words [begin, end): while the length is positive, half = length / 2 and
// compare(begin[half], *key) decides (non-zero: begin = &begin[half] + 4 and the length drops by half + 1, else the length is half). v0 = begin.
// Branches: both outcomes of every test occur in the compared cases.
GT_FUNCTION(0x08BB1D0Cu, find_upper_bound, Word, (Game &game, Ptr<u32> begin, u32 end, Ptr<Object_08BB1D0C_2> key, u32 compare)) {
    s32 length = static_cast<s32>(end - begin) >> 2;
    GT_FRAME(0x20u);
    while (length > 0) {
        const s32 half = length >> 1;
        const u32 middle = begin + (static_cast<u32>(half) << 2);
        const u32 key_value = key->key;
        const u32 answer = call_address(game, compare, {word(game, middle), key_value}).v0;
        if (answer != 0u) {
            begin = middle + 4u;
            length = length - half - 1;
        } else {
            length = half;
        }
    }
    return begin;
}

// copy_counted_pointers(first, last, dest) -> dest after: *dest++ = *first++ for each pointer of [first, last) (a null dest only advancing); each non-null
// pointer's count (word +16) is incremented.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (the copy loop, null dest and null elements included).
GT_FUNCTION(0x08BB2620u, copy_counted_pointers, Word, (Game &game, Ptr<Object_08BB2620> source, Ptr<Object_08BB24B0_1> last, Ptr<u32> destination)) {
    if (source != last) {
        do {
            const Ptr<Object_08BB2620> at = source;
            ++source;
            if (destination != 0u) {
                const Ptr<Object_08BB2620_object> object = at->f0;
                *destination = object;
                if (object != 0u) object->reference_count += 1u;
            }
            ++destination;
        } while (source != last);
    }
    return destination;
}

// 0x08BB2B00 (a0 = holder with the slot array end at +4, a1 = the slot array to store, a2 = the source array): the
// assign-and-release pair for `count = (word(a0+4) - a2) / 4` entries. For each entry: the new node's use count (+0x10)
// goes up, the slot takes it, and when the old node's count reaches 0 it is destroyed - its word at +0xC unlinked from
// the list at +0xC (count +0x1C going down), the word at +0xC cleared, 0x08BB1FF0(node), then the two holder objects of
// the block 0x08BB1F48() (+0x34 rebuilt through 0x08BB1D0C(object, +0x28, sp+4, 0x08BB1B40) with the wanted type 4 and
// then 0x14) are unlinked and the node released. Then 0x08BB24B0(a1, word(a0+4), sp) and word(a0+4) -= (a2 - a1) & ~3;
// v0 = a1.
GT_FUNCTION(0x08BB2B00u, erase_handle_range, Void, (Game &game, Ptr<Object_08BB2B00> self, Ptr<u32> current, Ptr<u32> source)) {
    GT_FRAME(0x50u);
    const s32 count = signed_of(self->end - source) >> 2;
    put(game, frame.at(0x10u), source);
    put(game, frame.at(0x14u), self + 4u);
    Ptr<u32> slot = current;
    if (count > 0) {
        Ptr<u32> from = source;
        s32 index = 0;
        do {
            const Ptr<Object_08BB2B00_node> node = *from;
            if (node != 0u) node->f10 += 1u;
            const Ptr<Object_08BB2660_head> previous = *slot;
            *slot = node;
            if (previous != 0u) {
                const u32 uses = previous->use_count - 1u;
                previous->use_count = uses;
                if (uses == 0u) {
                    const Ptr<Object_08BB2660_head> list = previous->previous;
                    Ptr<Object_08BB3B64> holder = get_size_class_pools(game);
                    put(game, frame.at(4u), 4u);
                    Ptr<Object_08BB2660_entry> object = holder->entry;
                    if (object == 0u || object->type != 4u) {
                        const Ptr<Object_08BB2B00_owner> owner = pointer_cast<Object_08BB2B00_owner>(holder->map.begin);
                        object = Ptr<Object_08BB2B00_given>(find_upper_bound(game, pointer_cast<u32>(owner), holder->map.end, frame.at(4u), 0x08BB1B40u))->f0;
                        holder->entry = object;  // the new object is what the list update below works on
                    }
                    if (list != 0u) {
                        const Ptr<Object_08BB2660_head> next = object->next;
                        object->count -= 1u;
                        list->next = next;
                        object->next = list;
                    }
                    previous->previous = 0u;
                    release_node_chain(game, pointer_cast<Object_08BB1FF0>(previous));
                    holder = get_size_class_pools(game);
                    put(game, frame.at(4u), 0x14u);
                    object = holder->entry;
                    if (object == 0u || object->type != 0x14u) {
                        const Ptr<Object_08BB2B00_owner> owner = pointer_cast<Object_08BB2B00_owner>(holder->map.begin);
                        object = Ptr<Object_08BB2B00_given_v2>(find_upper_bound(game, pointer_cast<u32>(owner), holder->map.end, frame.at(4u), 0x08BB1B40u))->f0;
                        holder->entry = object;  // the new object is what the list update below works on
                    }
                    if (previous != 0u) {
                        const Ptr<Object_08BB2660_head> next = object->next;
                        object->count -= 1u;
                        previous->next = next;
                        object->next = previous;
                    }
                }
            }
            ++index;
            ++from;
            ++slot;
        } while (count != index);
    }
    release_range_2(game, slot, word(game, word(game, frame.at(0x14u))));  // a0 = s2, advanced once per entry
    self->end -= ((word(game, frame.at(0x10u)) - current) & ~3u);
}

// Returns a block to the free list of a heap, merging it with its neighbours.
GT_FUNCTION(0x08BB3490u, free_heap_block, Void, (Game &game, Ptr<Object_08BB3490> handle)) {
    GT_FRAME(0x20u);
    func_08BB1B30(game, handle->f0, handle->f4);
    u32 block = handle->f0;
    if (block == 0u) {
        return;
    }
    if (g_pool_state_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_pool_state_is_ready))) != 0u) {
        g_08D75F74 = 0x1001u;
        g_pool_list_sentinel = &g_pool_list_sentinel;
        g_08D75F6C = 0u;
        g_08D75F60 = 0u;
        g_08D75F64 = 0u;
        g_pool_list_head = &g_pool_list_sentinel;
        g_08D75F78 = 0u;
        g_08D75F7C = 0u;
        g_08D75F80 = 0u;
        g_pool_state->begin = 0u;
        cxa_guard_release(game, &g_pool_state_is_ready);
        libc_atexit(game, 0x088B8234u);
    }
    Ptr<Object_08BB3490_after> previous = g_pool_list_head;
    block -= 8u;
    for (;;) {
        const Ptr<Object_08BB3490_after> next = previous->next;
        if (previous < block && block < next) break;
        if (previous >= next && (previous < block || block < next)) break;
        previous = next;
    }
    const u32 total = g_08D75F7C;
    g_08D75F7C = total - Ptr<Object_08BB3490_after>(block)->size;
    const u32 size = Ptr<Object_08BB3490_after>(block)->size;
    const Ptr<Object_08BB3490_after> next = previous->next;
    if (block + (size << 3) == next) {
        const u32 next_size = next->size;
        const Ptr<Object_08BB3490_after> after = next->next;
        Ptr<Object_08BB3490_after>(block)->size = size + next_size;
        Ptr<Object_08BB3490_after>(block)->next = after;
    } else {
        Ptr<Object_08BB3490_after>(block)->next = next;
    }
    const u32 previous_size = previous->size;
    if (block == previous + (previous_size << 3)) {
        const u32 block_size = Ptr<Object_08BB3490_after>(block)->size;
        const Ptr<Object_08BB3490_after> after = Ptr<Object_08BB3490_after>(block)->next;
        previous->size = previous_size + block_size;
        previous->next = after;
    } else {
        previous->next = block;
    }
    g_pool_list_head = previous;
}

} // namespace gt::game
