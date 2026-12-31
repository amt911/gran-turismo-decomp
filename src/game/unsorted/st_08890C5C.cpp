// Structured rewrites of functions from 08890C5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08890C5C {

using namespace gt::game::structured;

namespace {

// Reverses the four bytes of a word (the Allegrex `wsbw` instruction; records in this engine are big-endian).
static u32 byte_swapped_521(u32 value) {
    return __builtin_bswap32(value);
}

} // namespace

} // namespace st_08890C5C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08890C5C;

// Resolves the entry of `self` (a0) through 0x08890AC0 and its record through 0x0888F548; when the record's flags (+4,
// big-endian) are zero, adds the word at self+0 to the big-endian word at first+8; answers that value big-endian.
GT_FUNCTION(0x08890C5Cu, get_secondary_entry_data, Word, (Game &game, Ptr<u32> self, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const Ptr<Object_08890C5C_first> first = get_secondary_entry_address(game, self, index);
    const Ptr<Object_08890C5C_answer> answer = func_0888F548(game, pointer_cast<Object_0888F53C>(self));
    u32 value = first->f8;
    if (byte_swapped_521(answer->f4) == 0u) {
        value = byte_swapped_521(byte_swapped_521(value) + *self);
    }
    local_0 = value;
    return byte_swapped_521(local_0);
}

// Stores five words into the object: the five arguments at +0x8C..+0x9C.
GT_FUNCTION(0x08891080u, func_08891080, Void, (Game &game, Ptr<Object_08891080> object, Ptr<Object_08865F04_2> field_8C, Ptr<Object_08891080_2> field_90, Ptr<Object_08865F04_2> field_94, u32 field_98, Ptr<Object_0888E77C_4> field_9C)) {
    object->f8C = field_8C;
    object->f90 = field_90;
    object->f94 = field_94;
    object->f98 = field_98;
    object->f9C = field_9C;
}

// Resets the object (a0) through 0x088DAD00(object->0x8C, 0), then tail-calls the virtual slot +0x20 of object->0x94.
GT_FUNCTION(0x088910E4u, reset_object_and_call_virtual, Void, (Game &game, Ptr<Object_088910E4> object)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        func_088DAD00(game, object->f8C, 0u);
    }
    const Ptr<Object_08865F04_2> target = object->f94;
    const Ptr<Object_088910E4> vtable = target->replay;
    call_address(game, vtable->replay_stream.fC, {target});
}

// Stores five words into the object: the five arguments at +4..+0x14.
GT_FUNCTION(0x08891278u, func_08891278, Void, (Game &game, Ptr<Object_08891278> object, Ptr<Object_08865F04_2> field_4, Ptr<Object_08891080_2> field_8, Ptr<Object_08865F04_2> field_C, u32 field_10, Ptr<Object_0888E77C_4> field_14)) {
    object->f4 = field_4;
    object->f8 = field_8;
    object->fC = field_C;
    object->f10 = field_10;
    object->f14 = field_14;
}

// Stores five words (a1..a3, t0, t1) into the object at self+0 via 0x08891080, then into self+0x14 via 0x08891278.
GT_FUNCTION(0x088914B4u, set_values_on_both_members, Void, (Game &game, Ptr<Object_088914B4> self, Ptr<Object_08865F04_2> value1, Ptr<Object_08891080_2> value2, Ptr<Object_08865F04_2> value3, u32 value4, Ptr<Object_0888E77C_4> value5)) {
    {
        GT_FRAME(0x20u);
        const Saved saved(game.rt, game.ctx, frame,
                          {{31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08891080(game, self->member, value1, value2, value3, value4, value5);
    }
    func_08891278(game, address_of(self->member->f14), value1, value2, value3, value4, value5);
}

// Loads the entry `key` of `count` bytes into the buffer at self+0x34: when the capacity (+0x40) is at least `count`,
// 0x08891124(key, count) accepts it, the bytes are copied, the stream at self+0x4C is reset and 0x0889095C opens the
// record, whose flags (+0x7C, big-endian) go to self+0x58 with the byte at self+0x6A set. Returns 1 on success, 0 else.
GT_FUNCTION(0x08891854u, load_replay_entry_into_buffer, Void, (Game &game, Ptr<Object_08891014> self, Ptr<u8> key, u32 count)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    if (self->sizes[2u] >= count && is_replay_data_valid(game, key) != 0u) {
        gt_libc_memcpy(game, self->buffers[2u], key, count);
        relocate_file_pointers(game, self->entries[2u]);
        const Ptr<Object_08891854_stream> stream = get_entry_address_for_stream_record(game, self->entries[2u], 0u);
        const Ptr<Object_08891854_record> record = byte_swapped_521(stream->record);
        const u32 flags = record->flags;
        self->f6A = 1u;
        self->limit = flags;
    }
}

// Builds two values from self+0xC with self+0x18 and self+0x1C into self+0x24 / +0x28, submits the indexed entry
// (self+0x44 + 4*self+0x70) with the object's words +4..+0x18 to 0x0888FBD8, feeds both 0x08890C5C and 0x08890B20
// results of that entry to 0x0889605C, runs 0x088963C4 on self+0x24, writes 0x481907FF into the indexed self+0x50
// and sets the byte at self+0x6B. Leaves the command in v0 and the indexed slot in v1.
GT_FUNCTION(0x08891984u, prepare_current_replay_entry, Word, (Game &game, Ptr<Object_08891014> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const Ptr<Object_0889605C> first = func_088984D4(game, self->fC, self->f18);
    self->stream = first;
    const Ptr<Object_0889605C> second = func_088984D4(game, self->fC, self->f1C);
    const u32 entry = self->entries[self->pending_index];
    const Ptr<Object_08865F04_2> arg_c = self->fC;
    const u32 arg_10 = self->f10;
    const u32 arg_14 = self->f14;
    const u32 arg_18 = self->f18;
    const u32 arg_8 = self->f8;
    const Ptr<Object_08865F04_2> arg_4 = self->f4;
    self->second_stream = second;
    write_replay_data_with_flag(game, entry, arg_4, arg_8, arg_c, arg_10, arg_14, 1u, arg_18);
    const Ptr<Object_0889605C> key = self->stream;
    const Ptr<u32> entry2 = self->entries[self->pending_index];
    const Ptr<Object_08894B60> first_value = get_secondary_entry_data(game, entry2, 0u);
    const Ptr<u32> entry3 = self->entries[self->pending_index];
    const u32 second_value = get_secondary_entry_word(game, entry3, 0u);
    func_0889605C(game, key, first_value, second_value);
    flag_and_dispatch_by_state(game, self->stream);
    const u32 slot = self + self->pending_index * 4u;
    put(game, slot + 0x50u, 0x481907FFu);
    self->f6B = 1u;
    return 0x481907FFu;
}

// Calls 0x088921E0 with the object that `holder` points to and a zero seventh argument (the mode).
GT_FUNCTION(0x0889245Cu, func_0889245C, Word, (Game &game, Ptr<Object_0889245C> holder, Ptr<Object_088921E0_1> data, u32 entry_index, u32 context, u32 car_table, Ptr<Object_08865F04_2> owner)) {
    return load_entry_car_from_data(game, holder->entry_object, data, entry_index, context, car_table, owner, 0u);
}

// Calls 0x088921E0 with the object that `holder` points to and a mode of 1, the other arguments unchanged.
GT_FUNCTION(0x08892468u, func_08892468, Void, (Game &game, Ptr<Object_08892468> holder, Ptr<Object_088921E0_1> data, u32 entry_index, u32 context, Ptr<Object_08865F04_2> car_table, Ptr<Object_08865F04_2> owner)) {
    load_entry_car_from_data(game, holder->entry_object, data, entry_index, context, car_table, owner, 1u);
}

// Clears 0x26D0 bytes of the object (a0) with memset (0x08B36018) and sets the two sentinels at +0x22A8 / +0x22AC to -1;
// returns the memset result.
GT_FUNCTION(0x08892B68u, clear_and_reset, Word, (Game &game, Ptr<Object_08892B68> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 result = gt_libc_memset(game, address_of(self->f0), 0u, 0x26D0u);
    self->f22A8 = 0xFFFFFFFFu;
    self->f22AC = 0xFFFFFFFFu;
    return result;
}

} // namespace gt::game
