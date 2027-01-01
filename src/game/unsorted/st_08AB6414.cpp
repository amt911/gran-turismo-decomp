// Structured rewrites of functions from 08AB6414 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB6414 {

using namespace gt::game::structured;

} // namespace st_08AB6414
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB6414;

// (destination, source, mode, object): mode 0 copies the text at +0x24 of the source holder's value into `destination`;
// mode 1 stores the result of the object's virtual +0x3C into that +0x24. Any other mode returns 1.
GT_FUNCTION(0x08AB6414u, hBinaryReader_endian, Word, (Game &game, u32 destination, u32 source, u32 mode, Ptr<Object_08AB6414_3> object)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 4u);
        GT_LOCAL(u32, text, 8u);
        hBinaryReader_holder_from(game, address_of(holder), source);
        const Ptr<Object_08AB6414_held> held = holder;
        if (held == 0u) gt_core_null_object_check(game);
        const u32 value = held->f24;
        adhoc_new_integer_object(game, address_of(text), value);
        if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
        gt_core_holder_destroy(game, &text);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, holder, 0u);
    hBinaryReader_holder_from(game, address_of(holder), source);
    const Ptr<Object_08AB6414_held_v2> held = holder;
    if (held == 0u) gt_core_null_object_check(game);
    const u32 inner = object->inner;
    if (inner == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, inner, 0x3Cu, {inner}).v0;
    held->f24 = result;
    return gt_core_holder_destroy(game, &holder);
}

// (voice, value, mode, index, time, field_14, to_group): builds the message {0xC, value, table[mode], index or table[index],
// scaled time, field_14} and sends it to the group or to the voice's channel. A negative table[mode] does nothing.
GT_FUNCTION(0x08AE4688u, send_timed_table_message, Void,
            (Game &game, Ptr<Object_08AE3678> voice, u32 value, u32 mode, u32 index, u32 time, u32 field_14, u32 to_group)) {
    GT_FRAME(0x50u);
    const Ptr<u32> table = table_timed_messages;
    const s32 selected = signed_of(table[mode]);
    if (selected < 0) {
        return;
    }
    const float weight = g_timed_table_message_weight;
    u32 other = index;
    if (mode == 0x10u || mode == 0x18u || mode == 0x20u || mode == 0x28u) other = table[index];
    const u32 message = frame.at(0u);
    put(game, message, 0xCu);
    put(game, message + 4u, value);
    put(game, message + 8u, static_cast<u32>(selected));
    put(game, message + 0xCu, other);
    const u32 scaled = scale_time_by_factor(game, voice, time, weight);
    put(game, message + 0x10u, scaled);
    put(game, message + 0x14u, field_14);
    if (to_group != 0u) {
        send_to_same_id_voices(game, voice, message);
    } else {
        dispatch_record_message(game, static_cast<u32>(voice->message_id), message);
    }
}

// Chains two pointers to member function of a0: the one at +0x14/+0x18 is called on a1, and its result is the object of the
// one at +0x1C/+0x20, which is tail called. Each pair is (function or vtable offset, adjustment * 2 + is_virtual).
GT_FUNCTION(0x08B8CE80u, Class_08CBE938_call_chained_member_functions, Word, (Game &game, Ptr<Object_08B8CE80> self, u32 base)) {
    u32 object;
    u32 result;
    u32 target;
    {
        GT_FRAME(0x10u);
        const s32 packed = self->packed;
        const u32 function = self->function;
        const Ptr<Object_08B8CE80_first_object> first_object = base + static_cast<u32>(packed >> 1);
        u32 first = function;
        if ((packed & 1) != 0) {
            const Ptr<Object_08B8CE80_entry> entry = first_object->method_table + function;
            first = entry->f0;
        }
        result = call_address(game, first, {first_object, base, function, first}).v0;
        const s32 next_packed = self->next_packed;
        object = result + static_cast<u32>(next_packed >> 1);
        if ((next_packed & 1) != 0) {
            const u32 offset = self->offset;
            target = word(game, Ptr<Object_08B8CE80_object>(object)->f0 + offset);
        } else {
            target = self->offset;
        }
        low_word_before(game, target);
    }
    return call_pointer(game, target, {object, result}).v0;
}

// (self, node, wanted, offset): searches the tree under `node` (children at +4, their offsets at +8) for `wanted`. Returns the
// offset summed along the path plus self's virtual +0xC, or 0 when it is not there.
GT_FUNCTION(0x08B93430u, find_offset_in_tree, Word, (Game &game, u32 self, Ptr<Object_08B93430_1> node, u32 wanted, u32 offset)) {
    u32 returned = 0u;
    GT_FRAME(0x20u);
    if (node == wanted) {
        const u32 result = call_virtual(game, self, 0xCu, {self, node, wanted, offset}).v0;
        return result + offset;
    }
    Ptr<u32> child = node->child;
    if (child != 0u) {
        for (Ptr<u32> child_offset = node->child_offset; *child != 0u; ++child, ++child_offset) {
            if ((returned = find_offset_in_tree(game, self, *child, wanted, *child_offset + offset)) != 0u) return returned;
        }
    }
    return 0u;
}

} // namespace gt::game

