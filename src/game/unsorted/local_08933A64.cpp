// Functions that share the helpers of this file.
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 copy_id_string(Game &game, u32 id_low, u32 id_high, u32 target) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0880D054_2, local_0, 0u);
    if (id_low == 0xFFFFFFFFu && id_high == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const u32 holder = SpecDB_instance(game);
    const u32 found = static_cast<u32>(load_record_by_key(game, holder, 0u, id_low, id_high, &local_0));
    if (found == 0u) return 0u;
    const u32 again = SpecDB_instance(game);
    const u32 value = find_string_by_ids(game, again, 0u, id_low, id_high);
    return libc_strcpy(game, target, value);
}

} // namespace

// Looks up the record of the owner's 64-bit id (+0x20/+0x24) and stores what 0x089324EC makes of its bytes 6/3 and 10/7
// at owner+0x127 and +0x128. Answers 0 when the lookup of the id fails, 1 otherwise.
GT_FUNCTION(0x08933A64u, load_two_converted_bytes, Word, (Game &game, Ptr<Object_0892C9F0> owner)) {
    GT_FRAME(0x20u);
    const u32 id_low = owner->primary_record[0u].f8[6u];
    const u32 id_high = owner->primary_record[0u].f8[7u];
    const Ptr<Object_089364AC> holder = SpecDB_instance(game);
    if (has_key_for_ids(game, holder, 0u, id_low, id_high) == 0u) return 0u;
    const Ptr<Object_089364AC> again = SpecDB_instance(game);
    load_record_by_key(game, again, 0u, id_low, id_high, frame.at(0u));
    const u32 first = func_089324EC(game, owner, 1u, u8_at(game, frame.at(6u)), u8_at(game, frame.at(3u)));
    const u32 selector = u8_at(game, frame.at(0xAu));
    const u32 value = u8_at(game, frame.at(7u));
    put8(game, owner + 0x127u, first);
    const u32 second = func_089324EC(game, owner, 1u, selector, value);
    put8(game, owner + 0x128u, second);
    return 1u;
}

// Unless the owner's 64-bit id (+0xF0/+0xF4) is all ones, looks it up and copies byte 5 of its record to owner+0x15D.
// Answers 0 when the lookup of the id fails, 1 otherwise.
GT_FUNCTION(0x089341A0u, load_record_sixth_byte, Word, (Game &game, Ptr<Object_0892C9F0> owner)) {
    GT_FRAME(0x20u);
    const u32 id_low = word(game, owner + 0xF0u);
    const u32 id_high = word(game, owner + 0xF4u);
    if (id_low == 0xFFFFFFFFu && id_high == 0xFFFFFFFFu) return 1u;
    const Ptr<Object_089364AC> holder = SpecDB_instance(game);
    if (has_key_for_ids(game, holder, 0u, id_low, id_high) == 0u) return 0u;
    const Ptr<Object_089364AC> again = SpecDB_instance(game);
    load_record_by_key(game, again, 0u, id_low, id_high, frame.at(0u));
    put8(game, owner + 0x15Du, u8_at(game, frame.at(5u)));
    return 1u;
}

// Unless the 64-bit id is all ones, looks up its record and, when there is one, copies to target what 0x089365F8 gives for
// the id. v0: -1 for no id, 0 for no record, else the result of 0x08B7BB6C.
GT_FUNCTION(0x08934E38u, copy_string_for_id, Word, (Game &game, u32 id_low, u32 id_high, u32 target)) {
    return copy_id_string(game, id_low, id_high, target);
}

// The same code as 0x08934E38 at another address.
GT_FUNCTION(0x08934ED8u, func_08934ED8, Word, (Game &game, u32 id_low, u32 id_high, u32 target)) {
    return copy_id_string(game, id_low, id_high, target);
}

// Builds the record at object from a half, a flag byte, a size and two blocks of that size taken from heap (zeroed, or the first copied
// from source); a name, when given, is copied to +0x34. half, byte, signed half and heap come on the caller's stack.
GT_FUNCTION(0x08B3E45Cu, initialize_record_with_buffers, Void, (Game &game, Ptr<Object_08B3E280> object, u32 kind, Ptr<u8> name, Ptr<u8> src, u32 size, u32 x, u32 f, u32 g)) {
    Frame frame(game, 0x40u);
    const u32 signed_half = static_cast<u32>(s16_at(game, frame.at(0x48u)));
    const u32 heap = word(game, frame.at(0x4Cu));
    const u32 byte = u8_at(game, frame.at(0x44u));
    put(game, frame.at(0u), f & 0xFFu);
    put(game, frame.at(4u), g & 0xFFu);
    put(game, frame.at(8u), signed_half);
    const u32 half = u16_at(game, frame.at(0x40u));
    init_object_with_1000(game, object);
    object->voice_id = kind;
    object->f8 = byte;
    object->size = size;
    const Ptr<Object_0880D054_2> block = allocate_aligned_block_3(game, heap, size, 0x10u);
    object->block = block;
    if (src != 0u) {
        gt_libc_memcpy(game, block, src, object->size);
    } else {
        gt_libc_memset(game, address_of(block->buffer[0u]), 0u, object->size);
    }
    object->x = x;
    const u32 spilled_a = word(game, frame.at(0u));
    const u32 block_size = object->size;
    object->f14 = spilled_a;
    const u32 spilled_b = word(game, frame.at(4u));
    object->channel_key = half;
    object->f15 = spilled_b;
    object->voice_group = word(game, frame.at(8u));
    const Ptr<u8> second = allocate_aligned_block_3(game, heap, block_size, 0x10u);
    object->f58 = second;
    gt_libc_memset(game, second, 0u, object->size);
    if (name != 0u) libc_strncpy(game, address_of(object->name), name, 0x20u);
    object->heap = heap;
}

} // namespace gt::game
