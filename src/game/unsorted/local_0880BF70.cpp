// Functions that share the helpers of this file.
#include "gt/globals/08CDF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared by the two forwarders below: calls the virtual method at `slot` of the object on a copy of the record (word and byte),
// passing third, the signed byte of mode, the caller's fifth and sixth arguments, the table and the record's first word.
// Gives the method's v0 and, as high word, the frame word whose low byte is the low byte of the method's v1.
u64 forward_on_record_copy(Game &game, u32 object, u32 record, u32 third, u32 mode, u32 slot) {
    const u32 fifth = later_argument(game, 4u);
    const u32 sixth = later_argument(game, 5u);
    const u32 signed_mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(mode)));
    GT_FRAME(0x30u);
    const u32 table = word(game, object);
    const u32 tag = u8_at(game, record + 4u);
    const u32 value = word(game, record);
    const u32 method = word(game, table + slot);
    put8(game, frame.at(0xCu), tag);
    put(game, frame.at(8u), value);
    high_word_before(game, tag);
    const GuestResult result = call_pointer(game, method, {object, frame.at(8u), third, signed_mode, fifth, sixth, table, value});
    put(game, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(game, frame.at(0x14u));
    put8(game, frame.at(4u), low_byte);
    return pair(result.v0, word(game, frame.at(4u)));
}

} // namespace

// Binds `self` to `source`: sets up the members at +0x28 and +0x30, records the source at +0x204 and resets +0x200.
GT_FUNCTION(0x0880BF70u, construct_with_source, Void, (Game &game, Ptr<Object_0880B5E8> self, u32 source)) {
    {
        GT_FRAME(0x10u);
        // A callee stores the caller's saved registers, so s0 and s1 hold what the original keeps there.
        VisibleRegisters visible(game);
        visible.set(0u, self);
        visible.set(1u, source);
        LightMutex_create(game, address_of(self->mutex));
        const Ptr<Object_0880BEB0_1> value = resolve_cached_live_target(game, source);
        func_0880BEC4(game, self + 0x28u, value);
        func_08869988(game, self + 0x30u);
        self->source = source;
        self->f200 = 0u;
    }
    Holder_make_empty(game, self + 0x208u);
}

// Mode switch: mode 0 calls 0x08B77D5C(0) and then tests the a1 that call leaves; mode 1 takes the object at
// *object_pointer (reporting a null one), calls its virtual +0x3C and passes the answer to 0x08B77D5C. Otherwise gives 1.
GT_FUNCTION(0x08AA0CACu, adhoc_init_29CDAC_exit, Word, (Game &game, u32, u32 mode, Ptr<Object_08AA0CAC_2> object_pointer)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_4, 4u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (mode == 0u) {
        exit_with_handlers(game, 0u);
        mode = later_argument(game, 1u);
        object_pointer = later_argument(game, 2u);
    }
    if (mode != 1u) return 1u;
    const u32 object = object_pointer->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 left = exit_with_handlers(game, answer);
    // The final jal leaves ra at its return address; the original's epilogue returns with it still there.
    local_4 = 0x08AA0D00u;
    return left;
}

// Formats the seven variadic argument registers after `format` with vsprintf into a 0x400-byte stack buffer and hands the
// buffer to the function pointer stored at 0x08CDFB30.
GT_FUNCTION(0x08AD8464u, print_formatted_message, Word, (Game &game, u32 format)) {
    GT_SHARED_FRAME(0x430u);
    const u32 values = frame.at(0x414u);
    for (u32 n = 1u; n < 8u; ++n) put(game, values + 4u * (n - 1u), later_argument(game, n));
    gt_libc_vsprintf(game, frame.at(0u), format, values);
    const u32 sink = methods_08CDFB30[0u];
    return call_pointer(game, sink, {frame.at(0u)}).v0;
}

// Hands the 16-bit value to 0x08B41E58 as signed, then tail-calls 0x08B3F4D0 on the sub-object at +0x8DC with it unsigned.
GT_FUNCTION(0x08B41F70u, remove_group_and_entry, Void, (Game &game, Ptr<Object_08B08450> self, u32 raw_value)) {
    const u32 value = raw_value & 0xFFFFu;
    {
        GT_FRAME(0x10u);
        const Saved saved(game, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        VisibleRegisters visible(game);
        visible.set(1u, value);
        visible.set(0u, self);
        remove_unflagged_group_entries(game, self, static_cast<u32>(static_cast<s16>(value)));
    }
    unlink_and_free_map_entry(game, address_of(self->slot_map), value);
}

// Stores the arguments a2 to t3 where the callee 0x08BC4D2C reads its stack arguments, calls it, and keeps its answer
// at +0 of self, value at +4 and a zero byte at +8.
GT_FUNCTION(0x08BC4DDCu, construct_with_static_record, Void, (Game &game, Ptr<Object_08BC4DDC> self, u32 value)) {
    GT_SHARED_FRAME(0x30u);
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x10u + 4u * n), later_argument(game, n));
    const Ptr<Object_08BC415C_result> answer = func_08BC4D2C(game);
    self->answer = answer;
    self->f4 = value;
    self->f8 = 0u;
}

// Calls virtual +0x1C of the object on a copy of the record; third, the signed byte mode and two more arguments go on.
GT_FUNCTION(0x08C59D38u, func_08C59D38, DoubleWord, (Game &game, u32 object, u32 record, u32 third, u32 mode)) {
    return forward_on_record_copy(game, object, record, third, mode, 0x1Cu);
}

// Calls virtual +0x20 of the object on a copy of the record; third, the signed byte mode and two more arguments go on.
GT_FUNCTION(0x08C59D8Cu, func_08C59D8C, DoubleWord, (Game &game, u32 object, u32 record, u32 third, u32 mode)) {
    return forward_on_record_copy(game, object, record, third, mode, 0x20u);
}

} // namespace gt::game
