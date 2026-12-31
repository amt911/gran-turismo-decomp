// Structured rewrites of functions from 0892A924 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892A924 {

using namespace gt::game::structured;

namespace {

// Three rows of 0x08936584 / 0x0892C0C8: each 8-byte item of the two halves is expanded into a buffer and the entry takes both.
static void fill_entries_752(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 first_half, u32 second_half, u32 first_buffer,
                             u32 second_buffer) {
    for (u32 offset = 0u; offset != 0x18u; offset += 8u, entry += 0xC0u) {
        u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, first_half + offset), word(rt, first_half + offset + 4u), first_buffer});
        context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, second_half + offset), word(rt, second_half + offset + 4u), second_buffer});
        call(rt, ctx, 0x0892C0C8u, {entry, first_buffer, second_buffer});
    }
}

} // namespace

} // namespace st_0892A924
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0892A924;

// Tail call to 0x08B20BA0 with the fourth argument as the first.
GT_FUNCTION(0x0892A924u, func_0892A924, Word, (Game &game, Ptr<Object_08929C50>, Ptr<Object_08929C50>, Ptr<Object_08929C50>, Ptr<u16> header)) {
    return initialize_halfword_header(game, header);
}

// (size + 4) / 8 capped at 0x1000; 0 for a negative size.
GT_FUNCTION(0x0892A958u, get_capped_eighth_count, Word, (Game &, s32 size)) {
    s32 count = 0;
    if (size >= 0) {
        count = signed_of(static_cast<u32>(size) + 4u) >> 3;
        if (count > 0x1000) count = 0x1000;
    }
    return static_cast<u32>(count);
}

// Classifies a value: 0 below 8, 1 from 8 to 15, -1 from 16 on.
GT_FUNCTION(0x0892B240u, classify_value_range, Word, (Game &, u32 value)) {
    if (value < 8u) {
        return 0u;
    } else if (value - 8u < 8u) {
        return 1u;
    } else {
        return 0xFFFFFFFFu;
    }
}

// Unless the kind (+0x98) of the object's record (+0x260) is negative: clears the record's halfwords +0x5E / +0x60 when the
// kind's flag is clear, calls 0x08B21A4C(object, record) and points object +0x6C at record + 0x40.
GT_FUNCTION(0x0892BB9Cu, Class_08CC6740_flush_record_pending_item, Void, (Game &game, Ptr<Object_0892B974> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892BB9C_record> record = object->member.f0;
    const s32 kind = signed_of(record->kind);
    if (kind < 0) return;
    if (u8_at(game, data_pending_item_flag_offset + static_cast<u32>(kind)) == 0u) {
        record->f5E = 0u;
        put16(game, object->member.f0 + 0x60u, 0u);
    }
    flush_pending_item(game, pointer_cast<Object_08B21A4C>(object));
    object->queue.f2C = object->member.f0 + 0x40u;
}

// Destructor step of the object: sets its class table, hands the value at +0x260 to the owner at +0x264 (first virtual) and
// clears both, then continues in 0x08B22550.
GT_FUNCTION(0x0892BC60u, Class_08CC6740_destroy, Word, (Game &game, Ptr<Object_0892B974> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CC6740;
        const Ptr<u32> owner = object->member.held;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, object->member.f0});
            object->member.held = 0u;
            object->member.f0 = 0u;
        }
    }
    return func_08B22550(game, pointer_cast<Object_08B21A98>(object));
}

// Tail call to 0x08B20968 on the object at 0x08CF2958 with the argument.
GT_FUNCTION(0x0892C8B8u, func_0892C8B8, Word, (Game &game, u32 key)) {
    return find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_tuner_id_entry_list), key);
}

// Tail call to 0x0892C974(1, 0xFFFF).
GT_FUNCTION(0x0892C9E4u, func_0892C9E4, Word, (Game &game)) {
    return init_static_entry_lists(game, 1u, 0xFFFFu);
}

// Constructs the object: class table 0x08CC6798, +8 and +0xC set to -1, +0x10 and +0x14 cleared.
GT_FUNCTION(0x0892F7F8u, Class_08CC6798_construct, Word, (Game &game, Ptr<Object_0892C4B8_1> object)) {
    object->method_table = pointer_cast<Object_088A5748_table>(methods_08CC6798);
    object->key_first = 0xFFFFFFFFu;
    object->fC = 0xFFFFFFFFu;
    object->f14 = 0u;
    object->target = 0u;
    return methods_08CC6798;
}

// Constructs the object: class table 0x08CC6798, +8 and +0xC set to -1, +0x10 and +0x14 cleared.
GT_FUNCTION(0x0892F820u, Class_08CC6798_construct_2, Void, (Game &game, Ptr<Object_0892C4B8_1> object)) {
    object->method_table = pointer_cast<Object_088A5748_table>(methods_08CC6798);
    object->key_first = 0xFFFFFFFFu;
    object->fC = 0xFFFFFFFFu;
    object->f14 = 0u;
    object->target = 0u;
}

// True when the object's pair at +8 / +0xC equals the 64-bit key in pair / key_high.
GT_FUNCTION(0x0892F848u, is_key_equal, Word, (Game &game, Ptr<Object_0892C4B8_1> object, u32, u32 pair, u32 key_high)) {
    const bool equal = object->key_first == pair && object->fC == key_high;
    return equal ? 1u : 0u;
}

// The first word of what the object's pointer at +0x10 refers to, widened to 64 bits.
GT_FUNCTION(0x0892F868u, func_0892F868, Word, (Game &game, Ptr<Object_0892C4B8_1> self)) {
    const Ptr<Object_0892F868_target> target = self->target;
    return target->entry[0u].f0;
}

} // namespace gt::game
