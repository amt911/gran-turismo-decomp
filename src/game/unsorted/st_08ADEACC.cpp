// Structured rewrites of functions from 08ADEACC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads the word table at 0x08D40674 + 0x234 + 4*`index` (a0) when the index is below 0x20; otherwise asserts through
// 0x08AD83B8 when the flag word at 0x08CDFB3C is odd and answers 0.
GT_FUNCTION(0x08ADEACCu, get_table_word, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    if (index < 0x20u) {
        return word(game, &g_settings_pool + index * 4u + 0x234u);
    }
    if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x2D4u, text_08C9101C, index);
    }
    return 0u;
}

// Allocates a free node from the global list at 0x08D409A4 for the owner a0 (a1/a2 kept on the frame, a3 count,
// t0 value source), fills its halfwords at +0x38 from 0x08AEF0FC(source, i), announces them with 0x08AE9E94,
// initialises the node (0x08AE68D8, 0x08ADC1CC) and splices it into the owner's list at +0x18. Answers the node, or 0 on failure.
GT_FUNCTION(0x08AE70C0u, create_voice_group, Word, (Game &game, Ptr<Object_08AE70C0> owner, u32 first, u32 second, s32 count, Ptr<Object_08AE70C0_4> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Saved saved(game.rt, game.ctx, frame,
                {{30u, 0x30u}, {21u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {31u, 0x34u}, {23u, 0x2Cu}, {22u, 0x28u},
                 {19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    local_0 = first;
    local_4 = second;
    const Ptr<Object_08AE740C> free = g_voice_group_free_head;
    const Ptr<Object_08AE740C> node = static_cast<s32>(free->f8) >= 0 ? free : nullptr;
    if (node == 0u) {
        if ((g_log_flags->flags & 0x2u) != 0u)
            log_formatted_message(game, g_log_target, text_08C91908, 0x37Eu, text_08C919F0);
        return 0u;
    }
    const Ptr<s16> table = node + 0x38u;
    const u32 minus_one = 0xFFFFFFFFu;
    *table = minus_one;
    table[1u] = minus_one;
    const bool listed = count > 0;
    bool aborting = false;
    if (listed) {
        Ptr<s16> at = table;
        s32 index = 0;
        for (;;) {
            const u32 value = claim_entry_for_source(game, source, static_cast<u32>(index));
            const s32 stored = static_cast<s16>(value);
            *at = value;
            ++index;
            ++at;
            if (stored < 0) {
                aborting = true;
                break;
            }
            set_record_callback(game, static_cast<u32>(stored), 0x08AE6EF4u, table);
            if (index >= count) break;
        }
        if (!aborting) {
            s32 scanned = 0;
            Ptr<s16> scan = table;
            s32 value = *scan;
            for (;;) {
                ++scanned;
                ++scan;
                if (value < 0) break;
                if (!(scanned < count)) {
                    value = 0;
                    break;
                }
                value = *scan;
            }
            if (value < 0) {
                if ((g_log_flags->flags & 0x2u) != 0u)
                    log_formatted_message(game, g_log_target, text_08C91908, 0x39Eu, text_08C919DC);
                aborting = true;
            } else {
                for (s32 i = 0; i < count; ++i)
                    set_record_callback(game, static_cast<u32>(table[i]), 0x08AE6F58u, node);
            }
        }
    }
    if (aborting) {
        for (s32 i = 0; i < count; ++i) {
            const s32 entry = table[i];
            if (entry >= 0) {
                dispatch_channel_event(game, static_cast<u32>(entry), 3u, 0u, 0u);
                const s32 reloaded = table[i];
                clear_entry_flag(game, static_cast<u32>(reloaded));
            }
        }
        const Ptr<Object_08AE740C> previous = node->next;
        if (previous != node) {
            previous->f4 = node->f4;
            const Ptr<Object_08AE740C> next = node->f4;
            node->f4 = node;
            next->next = previous;
            node->next = node;
        }
        const Ptr<Object_08AE740C> head = g_voice_group_ring;
        node->f4 = pointer_cast<Object_08AE740C>(&g_voice_group_ring);
        head->f4 = node;
        const Ptr<Object_08AE740C> back = node->f4;
        node->next = head;
        back->next = node;
        return 0u;
    }
    const u32 first_slot = local_0;
    node->owner = owner;
    node->f8 = first_slot;
    const Ptr<Object_08AE6DCC> link = address_of(node->fade_node);
    link->fC = 0u;
    link->next = link;
    link->f8 = minus_one;
    put(game, node + 0x14u, link);
    node->f53 = 0xCu;
    node->f4C = 0x1000u;
    put8(game, node + 0x36u, static_cast<u32>(count));
    node->fade_node.f10 = 0u;
    put(game, node + 0x28u, 0u);
    put(game, node + 0x2Cu, 0u);
    node->fade_node.current_value = 0.0f;
    const u32 second_slot = local_4;
    node->f52 = 0xCu;
    put16(game, node + 0x34u, second_slot);
    node->f40 = 0x1000u;
    node->f48 = 0x1000u;
    node->f4A = 0x1000u;
    node->f44 = 0x1000u;
    node->f46 = 0x1000u;
    node->f3C = 0u;
    node->f42 = 0u;
    node->f50 = 0u;
    node->f51 = 0u;
    reset_header_and_entries(game, address_of(node->header_and_entries));
    node->header_and_entries.f0 = minus_one;
    const u32 reloaded_second = local_4;
    node->fA8 = 0u;
    node->fAC = 0u;
    node->fB0 = 0u;
    node->fB4 = 0u;
    try_add_record_reference(game, reloaded_second);
    const Ptr<Object_08AE740C> current = node->next;
    if (current != node) {
        current->f4 = node->f4;
        const Ptr<Object_08AE740C> next = node->f4;
        node->f4 = node;
        next->next = current;
        node->next = node;
    }
    const Ptr<Object_08AE740C> head = owner->group_list.next;
    node->f4 = address_of(owner->group_list);
    head->f4 = node;
    const u32 flags = owner->flags;
    const Ptr<Object_08AE740C> back = node->f4;
    node->next = head;
    owner->flags = flags | 0x2u;
    back->next = node;
    return node;
}

// Creates a voice group from the record 0x08ADBE98(kind, mode) finds: builds a parameter block on the stack, lets
// 0x08AE70C0 allocate the result, starts each of its voices and fills in the result. Returns it, or 0.
// a0 = object, a1 = context, a2 = kind, a3 = mode, t0 = first, t1 = count, t2 = second, t3 = third.
GT_FUNCTION(0x08AE7618u, create_voice_group_from_record, Word,
            (Game &game, Ptr<Object_08AE753C> object, u32 context, u32 kind, u32 mode, u32 first, u32 count, u32 second, u32 third)) {
    GT_FRAME(0xA0u);
    Saved saved(game.rt, game.ctx, frame,
                {{22u, 0x88u}, {21u, 0x84u}, {20u, 0x80u}, {19u, 0x7Cu}, {18u, 0x78u}, {16u, 0x70u}, {31u, 0x94u},
                 {30u, 0x90u}, {23u, 0x8Cu}, {17u, 0x74u}});
    put(game, frame.at(0x64u), object);
    put(game, frame.at(0x68u), context);
    put(game, frame.at(0x6Cu), mode);
    const Ptr<Object_08ADCF48> record = get_slot_descriptor(game, kind, mode, frame.at(0x60u));
    if (record == 0u) {
        return 0u;
    }
    u32 source_step = 0u;  // added to the record's word index for every voice
    u32 layer_step = 1u;   // added to the block's word +0x1C for every voice
    s32 value;             // the block's word +0x20
    s32 voices;
    if ((record->f0 & 1u) != 0u) {
        voices = record->f9;
        value = 1;
        source_step = 1u;
        layer_step = 0u;
    } else if (record->f8 == 4) {
        value = record->f9;
        voices = 1;
    } else {
        voices = record->f9;
        value = voices;
    }

    const Ptr<Object_08AE7618_node> node = word(game, word(game, frame.at(0x64u)) + 0x10u);
    put(game, frame.at(4u), first);
    put(game, frame.at(0u), node->f8);
    if (signed_of(count) >= 0x80) {
        put(game, frame.at(8u), count | 0x08000000u);
    } else if (signed_of(count) <= 0) {
        put(game, frame.at(8u), 0u);
    } else {
        put(game, frame.at(8u), (kind << 16) | count | 0x04000000u);
    }
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), third);
    put(game, frame.at(0x14u), static_cast<u32>(node->f20));
    const u32 type = static_cast<u32>(record->f8);
    put(game, frame.at(0x20u), static_cast<u32>(value));
    put(game, frame.at(0x18u), type);
    put(game, frame.at(0x24u), record->f10);
    put(game, frame.at(0x28u), record->f14);
    put(game, frame.at(0x30u), record->f1C);
    const u32 loop_value = record->ceiling;
    put(game, frame.at(0x34u), loop_value);
    put(game, frame.at(0x38u), record->base);
    const u32 field_28 = record->limit;
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x3Cu), field_28);
    const u32 looked_up = word(game, frame.at(0x60u));
    const u32 field_2C = record->f2C;
    put(game, frame.at(0x48u), looked_up);
    put(game, frame.at(0x44u), field_2C);
    put(game, frame.at(0x4Cu), static_cast<u32>(node->f22));
    if ((node->f11 & 0x10u) != 0u) {
        put(game, frame.at(0x3Cu), loop_value);
        put(game, frame.at(0x38u), 0u);
    }
    if ((node->f11 & 0x20u) != 0u) {
        put(game, frame.at(0x3Cu), 0xFFFFFFFFu);
        put(game, frame.at(0x38u), 0xFFFFFFFFu);
    }
    put(game, frame.at(0x50u), bit_field(node->f11, 6u, 1u));

    const Ptr<Object_08AE740C> result = create_voice_group(game, word(game, frame.at(0x64u)), word(game, frame.at(0x68u)), kind, static_cast<u32>(voices), frame.at(0u));
    if (result == 0u) {
        return 0u;
    }
    result->f3C = word(game, frame.at(0x30u));
    u32 layer = 0u;
    u32 source = 0u;
    for (s32 remaining = voices; remaining > 0; --remaining) {
        const Ptr<s16> voice = result + 0x38u + static_cast<u32>(voices - remaining) * 2u;
        put(game, frame.at(0x1Cu), layer);
        put(game, frame.at(0x2Cu), record->f30[source]);
        const u32 id = static_cast<u32>(*voice);
        layer += layer_step;
        source += source_step;
        dispatch_channel_event(game, id, 0u, frame.at(0u), 0u);
        dispatch_channel_event(game, static_cast<u32>(*voice), 7u, 0u, 0u);
    }
    result->f48 = record->f18;
    result->f4A = record->f1A;
    const s32 samples = signed_of(record->slot_value << 12);
    result->f4C = static_cast<u32>(samples / 44100);
    if ((record->f0 & 4u) != 0u) {
        const u32 converted = get_row_cells(game, kind, word(game, frame.at(0x6Cu)), result + 0x30u);
        put(game, result + 0x2Cu, converted);
    }
    result->f54 = word(game, frame.at(0x38u));
    const u32 loop_end = word(game, frame.at(0x3Cu));
    put(game, result + 0x28u, record);
    result->f58 = loop_end;
    return result;
}

// For the four 12-byte entries of the source (from +0x1A) whose halfword +6 is set, adds
// scale * (s16)+8 * 0x08CB6140 * 0x08CB6144 / (s16)+0xA to the matching float and stores its fractional part.
GT_FUNCTION(0x08AE87F8u, accumulate_fractional_steps, Void, (Game &game, Ptr<Object_08AE87C4> source, Ptr<float> slot, float scale)) {
    const float first_factor = g_fractional_step_first_factor;
    const float second_factor = g_fractional_step_second_factor;
    Ptr<Object_08AE87F8_record> record = source + 0x1Au;
    for (s32 i = 3; i >= 0; --i) {
        if (record->weight != 0) {
            const float numerator = static_cast<float>(record->numerator);
            const float scaled = psp_mul(psp_mul(psp_mul(scale, numerator), first_factor), second_factor);
            const float step = scaled / static_cast<float>(record->denominator);
            const float total = *slot + step;
            const float whole = static_cast<float>(gt::trunc_word(total));  // trunc.w.s then cvt.s.w
            *slot = total - whole;
        }
        ++record;
        ++slot;
    }
}

} // namespace gt::game
