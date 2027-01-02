// Structured rewrites of functions from 08AE3158 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE3158 {

using namespace gt::game::structured;

namespace {

// Takes a node out of its ring and leaves it linked to itself; a node that is alone is left as it is.
static void unlink_node_616(Game &game, u32 node) {
    const u32 previous = word(game, node);
    if (previous == node) return;
    put(game, previous + 4u, word(game, node + 4u));
    const u32 next = word(game, node + 4u);
    put(game, node + 4u, node);
    put(game, next, previous);
    put(game, node, node);
}
// Links a lone node in front of `position`; returns the node's next as read back from memory.
static u32 link_before_616(Game &game, u32 position, u32 node) {
    const u32 previous = word(game, position);
    put(game, node + 4u, position);
    put(game, previous + 4u, node);
    const u32 next = word(game, node + 4u);
    put(game, node, previous);
    put(game, next, node);
    return next;
}

} // namespace

} // namespace st_08AE3158
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE3158;

// Takes the free node at the head of the list at 0x08D4095C, allocates a slot for it (mode 0 or 1), fills it from the owner,
// user, column and frame count and links it into the owner's list at +0x14. Returns the node, or 0.
GT_FUNCTION(0x08AE3158u, allocate_linked_voice_node, Word, (Game &game, Ptr<Object_08AE3158> owner, u32 user, u32 column, u32 mode, u32 count)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08AE3158_free_list> free_list = pointer_cast<Object_08AE3158_free_list>(&g_voice_node_free_list);
    const Ptr<Object_08AE3158_result> head = free_list->head;
    const Ptr<Object_08AE3158_result> node = signed_of(head->f8) >= 0 ? head : nullptr;
    if (node == 0u) {
        if ((g_log_flags->flags & 2u) != 0u) {
            log_formatted_message(game, g_log_target, text_08C9145C, 0x1B2u, text_08C914E8, count);
        }
        return 0u;
    }
    if (mode != 0u && mode != 1u) {
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C9145C, 0x1C3u, text_08C914BC, mode);
        }
        unlink_node_616(game, node);
        link_before_616(game, free_list, node);
        return 0u;
    }
    const float total = mode == 0u ? g_voice_node_total : 500000.0f;
    const float scale = total / static_cast<float>(signed_of(count));
    const u32 slot = acquire_free_slot(game, mode, owner->owner);
    if (signed_of(slot) < 0) {
        if ((g_log_flags->flags & 2u) != 0u) {
            log_formatted_message(game, g_log_target, text_08C9145C, 0x1C9u, text_08C914D8);
        }
        unlink_node_616(game, node);
        link_before_616(game, free_list, node);
        return 0u;
    }
    const Ptr<Object_08AE3158_mode_entry> mode_entry = methods_08CDFC70 + (column * 2u + mode) * 4u;
    node->slot = slot;
    node->f8 = user;
    node->count = count;
    node->owner = owner;
    node->sound = 0u;
    node->handle = 0xFFFFFFFFu;
    node->tag = 0xFFFFFFFFu;
    node->f1E = 0xFFFFFFFFu;
    node->f20 = 0xFFFFFFFFu;
    node->mode = mode;
    node->column = column;
    node->f24 = owner->owner + 0xA8u;
    node->f28 = mode_entry->f0;
    node->f2C = methods_08CDFC80[column];
    node->f30 = methods_08CDFC88[column];
    node->f34 = methods_08CDFC90[column];
    const u32 field_38 = methods_08CDFC98[column];
    node->scale = scale;
    node->f38 = field_38;
    node->f40 = 0u;
    node->length = 0u;
    node->f48 = 0u;
    node->f4C = 0u;
    node->f54 = 0u;
    node->f55 = 0u;
    node->f56 = 0u;
    node->f58 = 0u;
    node->f5A = 0u;
    node->f5C = 0u;
    const Ptr<Object_08AE3158_result> previous = node->previous;
    node->f6C = 0xFFFFFFFFu;
    node->f89 = 0xFFFFFFFFu;
    node->f60 = 0u;
    node->f64 = 0u;
    node->f68 = 0u;
    node->f84 = 0u;
    node->f85 = 0u;
    node->f86 = 0u;
    node->f87 = 0u;
    node->f88 = 0xFFFFFFFFu;
    if (previous != node) {
        previous->next = node->next;
        const Ptr<Object_08AE3158_result> next = node->next;
        node->next = node;
        next->previous = previous;
        node->previous = node;
    }
    const Ptr<Object_08AE3158_result> owner_list = address_of(owner->owner_list);
    const Ptr<Object_08AE3158_result> first = owner_list->previous;
    node->next = owner_list;
    first->next = node;
    const u32 flags = owner->fC;
    const Ptr<Object_08AE3158_result> next = node->next;
    node->previous = first;
    owner->fC = flags | 2u;
    next->previous = node;
    return node;
}

// Starts a node (mode 1) for the message's key, value and frame count and stamps it with the owner's halfword +0x22; if none
// can be made and that tag is not negative, the tag is given to 0x08ADA528.
GT_FUNCTION(0x08AE3914u, start_tagged_node, Void, (Game &game, Ptr<Object_08AE3158> self, Ptr<Object_08AE3914_1> message, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AE3914_owner> owner = self->owner;
    const u32 key = message->f4;
    const u32 frames = message->frames;
    const s32 tag = owner->tag;
    const u32 value = message->f8;
    free_voices_by_key(game, self, key);
    if (add_entry_reference(game, static_cast<u32>(tag)) == 0u) return;
    const Ptr<Object_08AE3158_result> node = allocate_linked_voice_node(game, self, key, 1u, value, frames);
    if (node != 0u) {
        node->tag = static_cast<u32>(tag);
    } else if (tag >= 0) {
        release_entry_reference(game, static_cast<u32>(tag));
    }
}

// Sets bit 2 of the object's flags (+0xC) from whether source +4 is non-zero and, if that changed them, sends message 0x15
// with that value to 0x08AE85E8 for each live node of the list at +0x18.
GT_FUNCTION(0x08AE3B24u, set_flag_and_notify_voices, Word, (Game &game, Ptr<Object_08AE3B24> object, Ptr<Object_08AE3B24_1> source, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    const u32 value = source->f4;
    const u32 old_flags = object->flags;
    const u32 new_flags = value != 0u ? (old_flags | 4u) : (old_flags & ~4u);
    if (old_flags == new_flags) return old_flags;
    Ptr<Object_08AE3B24_next> next = object->next;
    object->flags = new_flags;
    bool at_end = next->flags < 0;
    u32 result = at_end ? 1u : 0u;
    Ptr<Object_08AE3B24_next> node = at_end ? nullptr : next;
    while (node != 0u) {
        put(game, frame.at(0u), 0x15u);
        put(game, frame.at(4u), value);
        dispatch_record_message(game, static_cast<u32>(node->record_id), frame.at(0u));
        next = node->next;
        at_end = next->flags < 0;
        result = at_end ? 1u : 0u;
        node = at_end ? nullptr : next;
    }
    return result;
}

// Sends the node's slot (+0x1A) a six-word message built on the stack: {0, value1, the halfword at *(+0x24), value2, value3, value4}.
GT_FUNCTION(0x08AE4488u, send_type_0_message, Void, (Game &game, Ptr<Object_08AE3678> object, u32 value1, u32 value2, u32 value3, u32 value4)) {
    GT_FRAME(0x50u);
    put(game, frame.at(4u), value1);
    put(game, frame.at(0u), 0u);
    const Ptr<s16> half_pointer = object->id_pointer;
    const s32 slot = object->message_id;
    const s32 half = *half_pointer;
    put(game, frame.at(0xCu), value2);
    put(game, frame.at(8u), static_cast<u32>(half));
    put(game, frame.at(0x10u), value3);
    put(game, frame.at(0x14u), value4);
    dispatch_record_message(game, static_cast<u32>(slot), frame.at(0u));
}

// Sends message 0xF {0xF, value1, value2, value3}: to the object through 0x08AE4568 when `to_object` is non-zero, else to its slot (+0x1A).
GT_FUNCTION(0x08AE47C4u, send_three_value_message, Void, (Game &game, Ptr<Object_08AE3678> object, u32 value1, u32 value2, u32 value3, u32 to_object)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0u), 0xFu);
    put(game, frame.at(4u), value1);
    put(game, frame.at(8u), value2);
    put(game, frame.at(0xCu), value3);
    if (to_object != 0u) {
        send_to_same_id_voices(game, object, frame.at(0u));
    } else {
        dispatch_record_message(game, static_cast<u32>(object->message_id), frame.at(0u));
    }
}

// Passes 0x08AE3828 a five-word message {0, 0x08AE4A7C's answer, the halfword at a1 +0x18, a3, t0} for the object in a0.
GT_FUNCTION(0x08AE4A90u, request_voice_start, Void, (Game &game, Ptr<Object_08AE3158> self, Ptr<Object_08AE3678> source, u32 a2, u32 field_0c, u32 field_10)) {
    GT_FRAME(0x40u);
    const u32 answer = func_08AE4A7C(game, self, source, a2);
    const s32 half = source->f18;
    put(game, frame.at(0xCu), field_0c);
    put(game, frame.at(0x10u), field_10);
    put(game, frame.at(4u), answer);
    put(game, frame.at(8u), static_cast<u32>(half));
    put(game, frame.at(0u), 0u);
    start_requested_voice(game, self, frame.at(0u));
}

// Returns 3 when 0x08AE35BC accepts what 0x08AE4A7C gives for the object, else 0.
GT_FUNCTION(0x08AE4B68u, get_code_if_in_chain, Word, (Game &game, Ptr<Object_08AE3158> self, Ptr<Object_08AE3678> object, u32 a2)) {
    GT_FRAME(0x10u);
    const u32 item = func_08AE4A7C(game, self, object, a2);
    const u32 found = is_in_chain(game, self, item);
    return found != 0u ? 3u : 0u;
}

// If the block at 0x08D40978 is in use, releases its three handles (+0x24, +0x3C, +0x54) and clears its 0xC0 bytes.
GT_FUNCTION(0x08AE687Cu, release_and_clear_table, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE687C_table> table = pointer_cast<Object_08AE687C_table>(&g_pool_table);
    if (table->f0 == 0u) return;
    call_hook_if_non_null(game, table->f24);
    call_hook_if_non_null(game, table->hook_b);
    call_hook_if_non_null(game, table->hook_c);
    gt_libc_memset(game, pointer_cast<u8>(table), 0u, 0xC0u);
}

// Moves a parameter (kind) of object a1 to a target (a3, added to the current value when t1 is set), clamped to the kind's
// range: at once when the frame count t0 is not positive, else by a fade node linked into list a0. Returns the node or 0.
GT_FUNCTION(0x08AE6BCCu, start_parameter_fade, Void, (Game &game, Ptr<Object_08AE6BCC> list, Ptr<u16> object, u32 kind, u32 amount, u32 frames, u32 relative)) {
    GT_FRAME(0x20u);
    release_fade_node_by_key(game, list, kind);
    const u32 current = get_table_value_or_default(game, object, kind);
    const s32 wanted = signed_of(relative != 0u ? current + amount : amount);
    s32 target = wanted;
    switch (kind) {
    case 2u:
    case 3u:
    case 8u:
    case 12u:
        if (target < -0x1000) target = -0x1000;
        else if (target > 0x1000) target = 0x1000;
        break;
    case 4u:
    case 6u:
    case 7u:
        if (wanted < 0) target = 0;
        else if (target > 0x1000) target = 0x1000;
        break;
    case 5u:
        target = signed_of((static_cast<u32>(target) + 0x1000u) & 0x1FFFu) - 0x1000;
        break;
    case 9u:
    case 10u:
        if (wanted <= 0) target = 1;
        else if (target > 0x4000) target = 0x4000;
        break;
    case 11u:
        if (target < -0x1800) target = -0x1800;
        else if (target > 0x1800) target = 0x1800;
        break;
    default:
        break;
    }
    const u32 limit = static_cast<u32>(target);
    if (current == limit) {
        return;
    }
    if (signed_of(frames) <= 0) {
        set_table_value(game, pointer_cast<s16>(object), kind, limit);
        return;
    }
    const Ptr<Object_08AE6BCC_head> head = g_parameter_fade_list_head;
    const Ptr<Object_08AE6BCC_head> node = head->f8 < 0 ? nullptr : head;
    if (node == 0u) {
        if ((g_log_flags->flags & 2u) != 0u) {
            log_formatted_message(game, g_log_target, text_08C91908, 0x2EAu, text_08C91994);
        }
        return;
    }
    const float duration = static_cast<float>(signed_of(frames)) * g_fade_frame_duration;
    node->f10 = object;
    const float rate = g_fade_total_amount / duration;
    node->kind = kind;
    node->limit = limit;
    node->f18 = current;
    node->f1C = 0u;
    node->duration = duration;
    node->rate = rate;
    unlink_node_616(game, node);
    link_before_616(game, list, node);
}

// Releases a fade node: when it has an object (+0x10) first applies its kind (+0x14) and target (+0x16) through
// 0x08AE6920, then moves the node to the free list at 0x08D409BC.
GT_FUNCTION(0x08AE6DCCu, release_fade_node, Void, (Game &game, Ptr<Object_08AE6DCC> node)) {
    GT_FRAME(0x10u);
    const Ptr<s16> object = node->f10;
    if (object != 0u) {
        const s32 kind = node->key;
        const s32 target = node->end;
        set_table_value(game, object, static_cast<u32>(kind), static_cast<u32>(target));
    }
    unlink_node_616(game, node);
    (void)(link_before_616(game, &g_fade_node_list, node));
}

// Picks a record of the {first, last} index range a0 in group a2 and returns its word +0: kind (a3) 0 / 1 the highest
// level (ties: rank) with level >= / > key a1, kind 2 a random one with level >= key. Under t0 records in the group, 0x08AE9798.
GT_FUNCTION(0x08AE991Cu, pick_record_by_level, Word, (Game &game, Ptr<Object_08AE9798> range, s32 key, u32 group, s32 kind, s32 requested, u32, u32, u32)) {
    const s32 wanted = requested < 1 ? 1 : requested;
    GT_FRAME(0x20u);
    const s32 first = signed_of(range->f0);
    const s32 last = signed_of(range->last);
    if (kind == 0 || kind == 1) {
        u32 best = 0xFFFFFFFFu;
        s32 best_level = -1;
        s32 best_rank = -1;
        s32 total = 0;
        if (last >= first) {
            Ptr<Object_08AE991C_record> record = g_level_record_table + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, ++record) {
                if ((record->f4 & 1u) == 0u || record->f8 != group) continue;
                ++total;
                const s32 level = record->f6;
                if (kind == 0 ? level < key : level <= key) continue;
                if (signed_of(best) >= 0 && best_level >= level) {
                    if (best_level != level || record->fC < best_rank) continue;
                }
                const s32 rank = record->fC;
                best = record->f0;
                best_level = level;
                best_rank = rank;
            }
        }
        if (total < wanted) {
            return pick_record_by_priority_2(game, range, static_cast<u32>(key));
        }
        return best;
    }
    if (kind == 2) {
        s32 total = 0;
        s32 eligible = 0;
        if (last >= first) {
            Ptr<Object_08AE991C_record_v2> record = g_level_record_table + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, ++record) {
                if ((record->f4 & 1u) == 0u || record->f8 != group) continue;
                ++total;
                if (record->f6 >= key) ++eligible;
            }
        }
        if (total < wanted) {
            return pick_record_by_priority_2(game, range, static_cast<u32>(key));
        }
        if (eligible <= 0) {
            return 0xFFFFFFFFu;
        }
        const s32 chosen = remainder(signed_of(get_random_number(game)), eligible);
        s32 seen = 0;
        if (last >= first) {
            Ptr<Object_08AE991C_record_v3> record = g_level_record_table + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, ++record) {
                if ((record->f4 & 1u) == 0u || record->f8 != group) continue;
                if (record->f6 < key) continue;
                if (chosen == seen++) {
                    return record->f0;
                }
            }
        }
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91AB4, 0x1BFu, text_08C91B00, static_cast<u32>(total), static_cast<u32>(seen), static_cast<u32>(chosen));
        }
        return 0xFFFFFFFFu;
    }
    if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C91AB4, 0x1CBu, text_08C91AE4, static_cast<u32>(kind), static_cast<u32>(wanted), range);
    }
    return 0xFFFFFFFFu;
}

} // namespace gt::game
