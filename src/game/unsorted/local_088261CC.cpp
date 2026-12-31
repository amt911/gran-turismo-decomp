// Functions that share the helpers of this file.
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// 0x08C5406C and three copies: constructor of an object with a base part (0x08C77004), the vtable 0x08CDAF38, and a member at +0x24
// filled by `fill` (a1, a2); when 0x08B61534 accepts it, a2 / a3 are stored at +0x2C / +0x7C, 0x08C76AA4 runs and the cursor fields
// +4 / +8 / +0xC take the value at +0x78 while +0x10 / +0x14 / +0x18 and the bytes +0x81 / +0x82 are cleared.
u32 construct_with_member(Game &game, u32 self, u32 source, u32 size, u32 limit, u32 fill) {
    u32 returned = 0u;
    GT_FRAME(0x20u);
    {
        const u32 result = construct_with_lookup_2(game, self);
    }
    put(game, self, methods_08CDAF38);
    low_word_before(game, methods_08CDAF38); call_address(game, fill, {self + 0x24u, source, size});
    if ((returned = func_08B61534(game, self + 0x24u)) == 0u) return returned;
    put(game, self + 0x2Cu, size);
    put(game, self + 0x7Cu, limit);
    {
        const u32 result = get_or_allocate_buffer(game, self);
    }
    const u32 cursor = word(game, self + 0x78u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0xCu, cursor);
    put8(game, self + 0x81u, 0);
    put8(game, self + 0x82u, 0);
    put(game, self + 4u, cursor);
    put(game, self + 8u, cursor);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x10u, 0u);
    return cursor;
}

bool objects_match(Game &game, u32 left, u32 right) {
    if (gt_libc_memcmp(game, left, right, 0x8Cu) != 0u) return false;
    if (gt_libc_memcmp(game, left + 0x8Cu, right + 0x8Cu, 0x10u) != 0u) return false;
    const u32 left_flag = __builtin_bswap32(word(game, left + 0x9Cu));
    if (left_flag != __builtin_bswap32(word(game, right + 0x9Cu))) return false;
    const bool compare_block = left_flag != 0u || __builtin_bswap32(word(game, left + 0xA4u)) == 0u;
    if (compare_block && gt_libc_memcmp(game, left + 0xA0u, right + 0xA0u, 0x10u) != 0u) return false;
    if (u8_at(game, left + 0xB0u) != u8_at(game, right + 0xB0u)) return false;
    return u8_at(game, left + 0xB1u) == u8_at(game, right + 0xB1u);
}

// 0x088261CC and 0x08826700 (the query is 0x0885BCA8 / 0x0885C138): for a2 > 0, builds an object through 0x088248E4 into the slot at
// sp + 4 and takes its member at +0x14 (the slot is released, 0x08A5B9EC), calls the vtable slot +0x3C of the object at *a3 (a0 = that
// object) for a value, asks `query` (member, value), and hands {result sp, value, query result, v1 of the last call} to 0x08A5DEE8.
// The result is copied to a0 when it is not sp itself (0x08A5BAD8) and sp is released.
void init_member_copy(Game &game, u32 dest, u32 source, u32 count, u32 holder_pointer, u32 query) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 4u);
    GT_LOCAL(u32, result, 0u);
    mRaceOperator_holder_from(game, &slot, source);
    const u32 object = slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, object + 0x14u);
    gt_core_holder_destroy(game, &slot);
    const u32 holder = word(game, holder_pointer);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, holder);
    const u32 value = call_pointer(game, word(game, vtable + 0x3Cu), {holder}).v0;
    const GuestResult both = call_address(game, query, {member, value});
    const u32 query_result = both.v0;
    adhoc_new_long_object(game, &result, value, query_result, both.v1);
    if (dest != address_of(result)) gt_core_holder_reset(game, dest, result);
    gt_core_holder_destroy(game, &result);
}

u32 read_bit_fields(Game &game, u32 self, u32 table, u32 out, u32 callee) {
    GT_FRAME(0x20u);
    const u32 count = static_cast<u32>(u8_at(game, table));
    if (count == 0u) return 0u;
    const u32 data = table + 1u;
    u32 bit = 0u;
    for (u32 i = 0u; i < count; ++i) {
        const s32 signed_bit = static_cast<s32>(bit);
        const u32 base = data + static_cast<u32>((signed_bit < 0 ? signed_bit + 7 : signed_bit) >> 3);
        const u32 window = static_cast<u32>(u8_at(game, base)) | (static_cast<u32>(u8_at(game, base + 1u)) << 8) |
                           (static_cast<u32>(u8_at(game, base + 2u)) << 16) | (static_cast<u32>(u8_at(game, base + 3u)) << 24);
        const u32 sign = signed_bit < 0 ? 7u : 0u;
        const u32 shift = ((bit + sign) & 7u) - sign;
        const u32 value = window >> (shift & 31u);
        bit += call_address(game, callee, {self, value, out + i}).v0;
    }
    return count;
}

// 0x08A29268 and 0x08A29338 (the getter is 0x08B1D900 / 0x08B1D860): for a1 > 0, the object at *a2 (the text 0x08CAB54C when it is null)
// calls its vtable slot +0xC into the slot sp + 8 (a0 = that slot, a1 = the object). When 0x08B1D7BC accepts the value there, the getter
// gives a result for 0x08A85B1C with the slot sp + 4; that result is copied to a0 when it is not the slot (0x08A5BAD8) and the slot is
// released (0x08A5B9EC). Then the word at sp + 8 minus 12 is released through 0x08B8542C with (word - 12, sp), unless it is the static
// sentinel 0x08D74FD0 or 0x08B60804 (word - 4, -1) returns a positive value.
void destroy_bound_result(Game &game, u32 dest, s32 count, u32 holder, u32 getter) {
    if (count <= 0) return;
    GT_FRAME(0x20u);
    const u32 out = frame.at(8u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, object);
    call_pointer(game, word(game, vtable + 0xCu), {out, object});
    if (has_value_at_path(game, word(game, out)) != 0u) {
        const u32 value = call_address(game, getter, {word(game, out), 0u}).v0;
        GT_LOCAL(u32, slot, 4u);
        adhoc_new_integer_object(game, address_of(slot), value);
        if (dest != address_of(slot)) gt_core_holder_reset(game, dest, slot);
        gt_core_holder_destroy(game, &slot);
    }
    const u32 node = word(game, out) - 0xCu;
    if (node == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, word(game, out) - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, node);
}

} // namespace

// Copies the member of an object built into a slot (0x08826700 is the same with another query).
GT_FUNCTION(0x088261CCu, MRaceOperator_getSeriesCourseCode, Void, (Game &game, u32 dest, u32 source, u32 count, u32 holder_pointer)) {
    init_member_copy(game, dest, source, count, holder_pointer, 0x0885BCA8u);
}

// Same as 0x088261CC with query 0x0885C138.
GT_FUNCTION(0x08826700u, MRaceOperator_getAccountPersonalID, Void, (Game &game, u32 dest, u32 source, u32 count, u32 holder_pointer)) {
    init_member_copy(game, dest, source, count, holder_pointer, 0x0885C138u);
}

// Compares two objects (self, object point to pointers to them): 1 when they match (see objects_match), else 0.
GT_FUNCTION(0x088977E4u, is_matching, Word, (Game &game, Ptr<Object_088977E4> self, Ptr<Object_088977E4_1> object, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    return objects_match(game, self->f0, object->f0) ? 1u : 0u;
}

// Same comparison as 0x088977E4 (a copy).
GT_FUNCTION(0x08898110u, compare_and_discard, Void, (Game &game, Ptr<Object_088661B8_5> self, Ptr<Object_08898110_1> object)) {
    GT_FRAME(0x20u);
    (void)(objects_match(game, self->f0, object->f0) ? 1u : 0u);
}

GT_FUNCTION(0x088A7628u, set_setting_data, Word, (Game &game, Ptr<Object_088A7628> converted, Ptr<Object_088A7628_1> record)) {
    const Ptr<Object_088A7628_object> object = converted->setting_object;
    const u32 tag = record->tag;
    const u32 scale = sext(object->scale, 8u);
    const Ptr<Object_088A7628_dst> slot = object + ((scale << 9) - (scale << 7)) + 0x38u;
    if (__builtin_bswap32(object->tag) != tag) return 0u;

    const Ptr<Object_088A7628_address_read> begin = address_of(record->data_begin);
    const u32 end = record + 0x184u;
    const bool aligned = ((begin | slot) & 3u) == 0u;
    const auto read = [&game, aligned](Ptr<Object_088A7628_address_read> address) -> u32 {
        if (aligned) return address->f0;
        return u8_at(game, address) | (u8_at(game, address + 1u) << 8) | (u8_at(game, address + 2u) << 16) | (u8_at(game, address + 3u) << 24);
    };
    Ptr<Object_088A7628_address_read> src = begin;
    Ptr<Object_088A7628_dst> dst = slot;
    do {
        const u32 w0 = read(src);
        const u32 w1 = read(src + 4u);
        const u32 w2 = read(src + 8u);
        const u32 w3 = read(src + 0xCu);
        dst->f0 = w0;
        dst->f4 = w1;
        dst->f8 = w2;
        dst->fC = w3;
        ++src;
        ++dst;
    } while (src != end);
    return 1u;
}

// Reads the bit fields of a table into out with 0x089383E4 (see read_bit_fields); returns the count.
GT_FUNCTION(0x08938428u, read_bit_fields_2, Void, (Game &game, Ptr<Object_089382B0> self, u32 table, u32 out)) {
    (void)(read_bit_fields(game, self, table, out, 0x089383E4u));
}

// Same as 0x08938428 with callee 0x08939370.
GT_FUNCTION(0x089393B4u, read_bit_fields_3, Void, (Game &game, Ptr<Object_089382B0> self, Ptr<u8> table, Ptr<u8> out)) {
    (void)(read_bit_fields(game, self, table, out, 0x08939370u));
}

// Destroys the bound result of a holder (see destroy_bound_result, getter 0x08B1D900).
GT_FUNCTION(0x08A29268u, MProductInformation_GetProductInformationUInt32, Void, (Game &game, u32 dest, s32 count, u32 holder)) {
    destroy_bound_result(game, dest, count, holder, 0x08B1D900u);
}

// Same as 0x08A29268 with getter 0x08B1D860.
GT_FUNCTION(0x08A29338u, MProductInformation_GetProductInformationInt32, Void, (Game &game, u32 dest, s32 count, u32 holder)) {
    destroy_bound_result(game, dest, count, holder, 0x08B1D860u);
}

GT_FUNCTION(0x08C5406Cu, func_08C5406C, Word, (Game &game, Ptr<Object_08C53F94> self, u32 source, u32 size, u32 limit)) {
    return construct_with_member(game, self, source, size, limit, 0x08B61540u);
}

GT_FUNCTION(0x08C541B0u, func_08C541B0, Word, (Game &game, Ptr<Object_08C53F94> self, u32 source, u32 size, u32 limit)) {
    return construct_with_member(game, self, source, size, limit, 0x08B61540u);
}

GT_FUNCTION(0x08C542F4u, func_08C542F4, Word, (Game &game, Ptr<Object_08C53F94> self, u32 source, u32 size, u32 limit)) {
    return construct_with_member(game, self, source, size, limit, 0x08B6197Cu);
}

// 0x08C54438: a copy of construct_with_member (0x08C5406C) whose fill is 0x08B6197C.
GT_FUNCTION(0x08C54438u, construct_standard_stream_buffer, Word, (Game &game, Ptr<Object_08C53F94> self, u32 source, u32 size, u32 limit)) {
    return construct_with_member(game, self, source, size, limit, 0x08B6197Cu);
}

} // namespace gt::game
