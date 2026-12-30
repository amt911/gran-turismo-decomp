// Functions that share the helpers of this file.
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Constructor of the object in argument 0: stores the table at 0x08CD9350, builds the member at +4 with LightMutex_create,
// clears +0x2C, +0x30 and +0x34, and returns what that call left in v0.
u32 init_object(Game &game, u32 self) {
    GT_FRAME(0x10u);
    put(game, self, methods_08CD9350);
    const u32 left = LightMutex_create(game, self + 4u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x30u, 0u);
    return left;
}

// Calls the virtual at `slot` of the object with a stack copy of the 5-byte record in the second argument.
// Returns the callee's v0 and, as the high word, the frame word at +4 after the low byte of the callee's v1 was stored there.
u64 finish_record_call(Game &game, u32 object, u32 record, u32 slot, u32 count, u32 extra, bool has_flags, u32 flags) {
    GT_FRAME(0x30u);
    const u32 table = word(game, object);
    const u32 tag = u8_at(game, record + 4u);
    const u32 head = word(game, record);
    const u32 method = word(game, table + slot);
    put8(game, frame.at(0xCu), tag);
    put(game, frame.at(8u), head);
    high_word_before(game, tag);
    GuestResult result;
    if (has_flags) {
        result = call_pointer(game, method, {object, frame.at(8u), count, extra, flags});
    } else {
        result = call_pointer(game, method, {object, frame.at(8u), count, extra});
    }
    put8(game, frame.at(4u), result.v1 & 0xFFu);
    return pair(result.v0, word(game, frame.at(4u)));
}

u64 call_with_record(Game &game, u32 object, u32 record, u32 slot, u32 count, u32 extra, u32 flags) {
    return finish_record_call(game, object, record, slot, count, extra, true, flags);
}

u64 call_with_record(Game &game, u32 object, u32 record, u32 slot, u32 count, u32 extra) {
    return finish_record_call(game, object, record, slot, count, extra, false, 0u);
}

} // namespace

// 0x08AA6664 (self = argument 0, key = argument 1): looks the key up through find_by_key_2; on the header's branch it inserts
// through insert_string_key_2 and releases the string, otherwise it reads the found node's +0x14; then write_variable_length_integer_2 runs. Returns self.
GT_FUNCTION(0x08AA6664u, write_string_index, Word, (Game &game, Ptr<Object_08AA5D2C> self, Ptr<u32> key, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u8, local_8, 8u);
    const Ptr<Object_0896BF44> member = address_of(self->string_table);
    const u32 slot = frame.at(0xCu);
    const Ptr<Object_08AA6664_found> found = find_by_key_2(game, member, key);
    u32 value;
    if (self + 8u == found) {
        value = member->string_tree.entry.f0;
        String_copy(game, slot, key);
        put(game, frame.at(0x10u), value);
        const u64 inserted = insert_string_key_2(game, member, slot);
        const u32 low = static_cast<u32>(inserted);
        const u32 high = static_cast<u32>(inserted >> 32);
        const u32 field = word(game, slot);
        put(game, frame.at(0x24u), high);
        local_4 = low;
        put(game, frame.at(0x20u), low);
        local_8 = high & 0xFFu;
        const u32 rep = field - 0xCu;
        if (rep != &g_empty_string_sentinel) {
            const u32 answer = exchange_and_add(game, field - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(answer) <= 0) String_free_block(game, rep);
        }
    } else {
        value = found->f14;
    }
    write_variable_length_integer_2(game, self, value);
    return self;
}

// Constructor of the object in argument 0: stores the table at 0x08CD9350, builds the member at +4 with LightMutex_create
// and clears +0x2C, +0x30 and +0x34; returns what that call left in v0.
GT_FUNCTION(0x08B1CEF0u, func_08B1CEF0, Word, (Game &game, Ptr<Object_08B1CEF0> self)) {
    return init_object(game, self);
}

// Constructor of the object in argument 0: stores the table at 0x08CD9350, builds the member at +4 with LightMutex_create
// and clears +0x2C, +0x30 and +0x34; returns what that call left in v0.
GT_FUNCTION(0x08B1CF30u, func_08B1CF30, Word, (Game &game, Ptr<Object_08B1CEF0> self)) {
    return init_object(game, self);
}

// Virtual +8 of the object with a copy of the record, the low byte of argument 2 and the flags (argument 4) sign-extended.
GT_FUNCTION(0x08C59328u, call_virtual_with_record_and_flags, DoubleWord, (Game &game, u32 object, u32 record, u32 count, u32 extra, u32 flags)) {
    const u32 signed_flags = static_cast<u32>(static_cast<s32>(static_cast<s8>(flags)));
    return call_with_record(game, object, record, 8u, count & 0xFFu, extra, signed_flags);
}

// Virtual +0xC of the object with a copy of the record, the low byte of argument 2 and the flags (argument 4) sign-extended.
GT_FUNCTION(0x08C59380u, func_08C59380, DoubleWord, (Game &game, u32 object, u32 record, u32 count, u32 extra, u32 flags)) {
    const u32 signed_flags = static_cast<u32>(static_cast<s32>(static_cast<s8>(flags)));
    return call_with_record(game, object, record, 0xCu, count & 0xFFu, extra, signed_flags);
}

// Virtual +8 of the object with a copy of the record, argument 3 sign-extended from a byte and the low byte of argument 4.
GT_FUNCTION(0x08C59B90u, func_08C59B90, DoubleWord, (Game &game, u32 object, u32 record, u32 count, u32 extra, u32 flags)) {
    const u32 signed_extra = static_cast<u32>(static_cast<s32>(static_cast<s8>(extra)));
    return call_with_record(game, object, record, 8u, count, signed_extra, flags & 0xFFu);
}

// Virtual +0x10 of the object with a copy of the record; argument 3 is sign-extended from a byte and the flags stay in t0.
GT_FUNCTION(0x08C59C3Cu, func_08C59C3C, DoubleWord, (Game &game, u32 object, u32 record, u32 count, u32 extra)) {
    const u32 signed_extra = static_cast<u32>(static_cast<s32>(static_cast<s8>(extra)));
    return call_with_record(game, object, record, 0x10u, count, signed_extra);
}

// Virtual +0x14 of the object with a copy of the record; argument 3 is sign-extended from a byte and the flags stay in t0.
GT_FUNCTION(0x08C59C90u, func_08C59C90, DoubleWord, (Game &game, u32 object, u32 record, u32 count, u32 extra)) {
    const u32 signed_extra = static_cast<u32>(static_cast<s32>(static_cast<s8>(extra)));
    return call_with_record(game, object, record, 0x14u, count, signed_extra);
}

// Virtual +0x18 of the object with a copy of the record; argument 3 is sign-extended from a byte and the flags stay in t0.
GT_FUNCTION(0x08C59CE4u, func_08C59CE4, DoubleWord, (Game &game, u32 object, u32 record, u32 count, u32 extra)) {
    const u32 signed_extra = static_cast<u32>(static_cast<s32>(static_cast<s8>(extra)));
    return call_with_record(game, object, record, 0x18u, count, signed_extra);
}

} // namespace gt::game
