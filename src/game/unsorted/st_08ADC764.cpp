// Structured rewrites of functions from 08ADC764 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADC764 {

using namespace gt::game::structured;

namespace {

// Loads the callee-saved registers back from their frame slots, as the epilogue does (the vocabulary has no word for it).
static void restore_saved_r2164(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                                const std::pair<unsigned, u32> (&slots)[10]) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, frame.at(offset));
}

// Unlinks the node from its intrusive list (node+0 prev, +4 next); a node that is its own neighbour (not linked) is left alone.
static void unlink_node_r2115(Runtime &rt, u32 node) {
    const u32 prev = word(rt, node);
    if (prev == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, prev + 4u, next);
    put(rt, next, prev);
    put(rt, node + 4u, node);
    put(rt, node, node);
}

// The list node itself when its +8 word (the block size) is not negative, or 0 (the sentinel that ends a list).
static u32 live_node_r2115(Runtime &rt, u32 node) { return s32_at(rt, node + 8u) >= 0 ? node : 0u; }

} // namespace

} // namespace st_08ADC764
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADC764;

// Creates a pool object from (kind, id, key, owner, flags, node): resolves its node record (find_attribute_data when none is
// given), the size index and selector, checks the duplicate limit, takes a free node from the pool family, fills it
// in, links it into 0x08D40678 and returns the node's block size; -1 when the pool has none, -2 for an invalid kind
// (try_add_record_reference says so) and -3 over the duplicate limit.
GT_FUNCTION(0x08ADEBA0u, create_pool_object, Word, (Game &game, u32 kind, u32 id, u32 key, u32 owner, u32 flags, Ptr<u8> node_arg)) {
    constexpr u32 kPool = &g_settings_pool;
    GT_FRAME(0x60u);
    // The owner lives in its stack slot and is read from there each time: a callee may overwrite it.
    const u32 owner_slot = frame.at(0x20u);
    put(game, owner_slot, owner);
    if ((kind - 3u) >= 2u) {
        if (try_add_record_reference(game, id) == 0u) {
            if ((g_log_flags->flags & 1u) != 0u) {
                log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x316u, text_08C9106C, id);
            }
            return 0xFFFFFFFEu;
        }
    }
    if (node_arg == 0u) node_arg = find_attribute_data(game, id, kind, key, word(game, owner_slot));
    decode_named_entry_strings(game, id, node_arg, frame.at(0u));
    s32 index = signed_of((flags >> 16) & 0xFFu) - 1;
    if (index < 0) {
        bool resolved = false;
        if (signed_of(id) >= 0) {
            index = signed_of(get_record_halfword_2(game, id));
            resolved = index >= 0;
        }
        if (!resolved && (word(game, frame.at(0u)) & 2u) != 0u) index = signed_of(word(game, frame.at(8u)));
    }
    const u32 info = word(game, frame.at(0u));
    const u32 index_value = index >= 0 ? static_cast<u32>(index < 31 ? index : 31) : 0u;
    if ((info & 0x20u) != 0u) {
        flags = word(game, frame.at(0x18u)) == 0u ? (flags & ~0x40u) : (flags | 0x40u);
    }
    const u32 selector = (info & 8u) != 0u ? word(game, frame.at(0x10u)) : 0u;
    if ((info & 4u) != 0u) {
        call_enter_hook(game);
        u32 count = 0u;
        if (signed_of(selector) >= 0x80) {
            for (Ptr<Object_08ADEBA0_walk> walk = live_node_r2115(game, g_record_chain_head); walk != 0u;
                 walk = live_node_r2115(game, walk->f4))
                if (walk->f1C == selector) ++count;
        } else if (signed_of(selector) > 0) {
            for (Ptr<Object_08ADEBA0_walk_v2> walk = live_node_r2115(game, g_record_chain_head); walk != 0u;
                 walk = live_node_r2115(game, walk->f4)) {
                if (static_cast<u32>(walk->f12) == id && u32(walk->f1C) == selector) ++count;
            }
        } else {
            for (Ptr<Object_08ADEBA0_walk_v3> walk = live_node_r2115(game, g_record_chain_head); walk != 0u;
                 walk = live_node_r2115(game, walk->f4)) {
                if (static_cast<u32>(walk->f12) == id && walk->f14 == key &&
                    walk->f18 == word(game, owner_slot))
                    ++count;
            }
        }
        call_leave_hook(game);
        put(game, frame.at(0x24u), 0xFFFFFFFDu);
        if (signed_of(count) >= s32_at(game, frame.at(0xCu))) {
            if (signed_of(id) >= 0) release_record_reference(game, id);
            return word(game, frame.at(0x24u));
        }
    }
    call_enter_hook(game);
    const Ptr<Object_08ADEBA0_limits> limits = kPool + 0x134u + index_value * 8u;
    const u32 low = limits->low;
    const u32 high = limits->high;
    Ptr<Object_08ADDF88> found = 0u;
    if (low == 0u && high == word(game, kPool + 0x28u) - 1u) {
        found = live_node_r2115(game, word(game, kPool + 0x18u));
        if (found != 0u) unlink_node_r2115(game, found);
    } else {
        for (Ptr<Object_08ADDF88> walk = live_node_r2115(game, word(game, kPool + 0x18u)); walk != 0u;
             walk = live_node_r2115(game, walk->f4)) {
            const s32 size = signed_of(walk->f8);
            if (size >= signed_of(low) && signed_of(high) >= size) {
                found = walk;
                break;
            }
        }
    }
    call_leave_hook(game);
    if (found == 0u) {
        if ((g_log_flags->flags & 2u) != 0u) {
            log_formatted_message(game, g_log_target, text_08C90FE4, 0x39Du, text_08C9104C, id, key, word(game, owner_slot));
        }
        put(game, frame.at(0x24u), 0xFFFFFFFFu);
        if (signed_of(id) >= 0) release_record_reference(game, id);
        return word(game, frame.at(0x24u));
    }
    found->flags = 1u;
    found->entry_flags = flags;
    found->key = key;
    found->selector = selector;
    found->f18 = word(game, owner_slot);
    found->f1D = 0xFFu;
    found->mode = index_value;
    found->target_level = 0x1000u;
    found->kind = kind;
    found->id = id;
    found->x = 0x1000u;
    found->y = 0x1000u;
    found->phase = 0.0f;
    found->current_level = 0x1000u;
    found->start_level = 0x1000u;
    found->elapsed = 0.0f;
    found->duration = 0.0f;
    found->stage = 0u;
    found->name = node_arg;
    found->callback_table = table_pool_object_callbacks[kind];
    for (u32 i = 0u; i != 3u; ++i) {
        found->sound_parameters[i].f0 = 0u;
        found->sound_parameters[i].f2 = 0u;
        found->node_flags[i].f0 = 0u;
        found->node_flags[i].f1 = 0u;
    }
    const Ptr<u16> ids = signed_of(id) >= 0 ? Ptr<u16>(get_record_slot_values(game, id)) : nullptr;
    for (u32 i = 0u; i != 4u; ++i) {
        found->slot_ids[i] = ids != 0u ? u32(ids[i]) : 0xFFFFu;
    }
    found->named_entry_id = 0xFFFFu;
    found->f98 = 0u;
    found->f9C = 0u;
    found->fA0 = 0u;
    found->fA4 = 0u;
    for (u32 at = 0xB0u; at <= 0xD0u; at += 4u) put(game, found + at, 0u);
    gt_libc_memset(game, address_of(found->slot_levels[0u]), 0x80u, 0x10u);
    found->entry_kind = 0xFFFFu;
    found->low_byte = 0u;
    found->high_byte = 0u;
    found->first_signed_byte = 0xFFu;
    found->fE7 = 0xFFu;
    found->armed = 0u;
    found->tick_count = 0u;
    found->fF0 = 0.0f;
    if ((found->node_flags[0u].f1 & 1u) != 1u) {
        call_enter_hook(game);
        found->node_flags[0u].f0 = u8(found->node_flags[0u].f0) | 1u;
        found->node_flags[0u].f1 |= 1u;
        call_leave_hook(game);
    }
    if (word(game, kPool + 0x2B4u) != 0u && signed_of(id) >= 0) {
        const Ptr<u8> sub = found->name;
        if (sub == 0u || s8(*sub) == 0) {
            found->name_value = 0x80u;
        } else {
            found->name_value = find_byte_value_by_name(game, id, sub);
        }
    } else {
        found->name_value = 0x80u;
    }
    store_scaled_sine_values(game, found, 1u);
    call_enter_hook(game);
    unlink_node_r2115(game, found);
    // link at the front of the list at 0x08D40678
    {
        const Ptr<Object_08ADDF88> head = g_pool_object_list_head;
        found->f4 = pointer_cast<Object_08ADDF88>(&g_pool_object_list_head);
        head->f4 = found;
        found->next = head;
        found->f4->next = found;
    }
    call_leave_hook(game);
    return found->f8;
}

} // namespace gt::game

