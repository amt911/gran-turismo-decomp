// Functions from 08B74000 on, in address order.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// Fills the 0x133 output words of the 0x4E8-byte `object` from `table`, an array of (operand, tag) pairs.
// Tags: 1 adds the operand to the built value, 2 copies a word of the object's old contents, 3 decodes the operand's string.
GT_FUNCTION(0x08B7450Cu, update_unwind_context, Void, (Game &game, Ptr<Object_08B63574_1> object, Ptr<Object_08B7450C_1> table)) {
    GT_FRAME(0x520u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, length_out, 4u);
    const u32 copy = frame.at(8u);
    for (u32 offset = 0u; offset < 0x4E8u; offset += 4u) put(game, copy + offset, word(game, object + offset));

    u32 source = object->frame_record.f0;
    bool use_table = true;
    if (word(game, copy + 0x74u) == 0u) {
        source = object->source;
        if (g_unwind_context_state == 4u) {
            local_0 = source;
            put(game, copy + 0x74u, address_of(local_0));
        } else {
            use_table = false;
        }
    }

    Ptr<u8> built = 0u;
    bool have_value = false;
    bool announce = true;
    if (use_table) {
        const u32 kind = table->kind;
        object->outputs[29u].f0 = 0u;
        if (kind == 1u) {
            const u32 index = table->entry_index;
            if (signed_of(index) < 0x133) {
                source = table_bytecode_kinds[index];
                if (source == 4u) {
                    built = word(game, word(game, copy + index * 4u)) + table->base;
                    have_value = true;
                }
            }
        } else if (kind == 2u) {
            source = table->source;
            announce = false;
        }
    }
    if (!have_value) {
        // 0x08B77B04 does not return.
        if (announce) func_08B77B04(game);
        const Ptr<Object_08B73D9C> start = read_unsigned_varint_2(game, source, address_of(length_out));
        built = evaluate_bytecode(game, start, start + length_out, copy, 0u);
    }
    object->source = built;

    for (u32 index = 0u; index < 0x133u; ++index) {
        const Ptr<Object_08B7450C_entry> entry = address_of(table->entries[index]);
        const Ptr<Object_08B7450C_output> output = address_of(object->outputs[index]);
        const u32 tag = entry->tag;
        if (tag == 2u) {
            const Ptr<u8> slot = entry->slot;
            output->f0 = word(game, copy + slot * 4u);
        } else if (tag == 3u) {
            const Ptr<Object_08B73D9C> start = read_unsigned_varint_2(game, entry->slot, address_of(length_out));
            output->f0 = evaluate_bytecode(game, start, start + length_out, copy, built);
        } else if (tag == 1u) {
            output->f0 = built + entry->slot;
        }
    }
}

GT_FUNCTION(0x08B75204u, update_unwind_return_address, Void, (Game &game, Ptr<Object_08B63574_1> table, Ptr<Object_08B7450C_1> state)) {
    constexpr u32 kKindTable = table_bytecode_kinds;
    GT_FRAME(0x10u);
    update_unwind_context(game, table, state);
    const s32 index = static_cast<s32>(state->return_index);
    if (index < 0x133) {
        const u32 kind = u8_at(game, kKindTable + static_cast<u32>(index));
        const Ptr<Object_08B75204_record> record = table->outputs[index].f0;
        if (kind == 4u) {
            const u32 value = record->return_address & ~1u;
            table->index = value;
            record->return_address = value;
            return;
        }
    }
    func_08B77B04(game);
}

// 0x08B75C8C (code_word = a type code): the size of a stored value for the low three bits of the code (0 and 3: 4, 2: 2, 4: 8) and 0 for
// the code 0xFF; any other code goes to 0x08B77B04 (the fatal path).
GT_FUNCTION(0x08B75C8Cu, get_encoded_value_size, Word, (Game &game, u32 code_word)) {
    const u32 code = code_word & 0xFFu;
    if (code == 0xFFu) {
        return 0u;
    }
    switch (code & 7u) {
    case 0u:
    case 3u:
        return 4u;
    case 2u:
        return 2u;
    case 4u:
        return 8u;
    default:
        break;
    }
    GT_FRAME(0x10u);
    return static_cast<u32>(func_08B77B04(game));
}

GT_FUNCTION(0x08B75D48u, read_signed_varint_3, Word, (Game &game, u32 source, Ptr<Object_08B75D48_1> object)) {
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = *Ptr<u8>{source};
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<s8>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    const Ptr<u8> result = source;
    object->f0 = value;
    return result;
}

// Unsigned three-way comparison of the keys at +8.
GT_FUNCTION(0x08B76080u, compare_entry_keys, Word, (Game &game, u32, Ptr<Object_08B76080_1> object, Ptr<Object_08B76080_2> other)) {
    const u32 left = object->key;
    const u32 right = other->key;
    u32 result = 0u;
    if (right < left) {
        result = 1u;
    } else if (left < right) {
        result = 0xFFFFFFFFu;
    }
    return result;
}

// Walks a chain of records and appends the ones that qualify to the list at *a1.
GT_FUNCTION(0x08B76638u, collect_frame_records, Void, (Game &game, Ptr<Object_08B76150> self, Ptr<Object_08B76638_1> list_slot, Ptr<Object_08B7634C_1> record)) {
    GT_FRAME(0x40u);
    u32 encoding = (self->flags >> 3) & 0xFFu;
    u32 base = func_08B75EDC(game, encoding, self);
    if (record->offsets[0u] == 0u) {
        return;
    }
    u32 previous_owner = 0u;
    for (;;) {
        const u32 offset = record->offsets[1u];
        if (offset != 0u) {
            if ((self->flags & 4u) != 0u) {
                const u32 owner = record + 4u - offset;
                if (previous_owner != owner) {
                    encoding = get_augmentation_encoding(game, owner);
                    base = func_08B75EDC(game, encoding & 0xFFu, self);
                    previous_owner = owner;
                }
            }
            bool take;
            if (encoding == 0u) {
                take = record->entries[0u] != 0u;
            } else {
                const u32 kind = encoding & 0xFFu;
                GT_LOCAL(u32, decoded, 0u);
                read_encoded_value_3(game, kind, base, record + 8u, address_of(decoded));
                const u32 size = get_encoded_value_size(game, kind);
                const u32 mask = size < 4u ? (1u << ((size << 3) & 31u)) - 1u : 0xFFFFFFFFu;
                take = (decoded & mask) != 0u;
            }
            if (take) {
                const Ptr<Object_08B76638_list> list = list_slot->list;
                if (list != 0u) {
                    const u32 count = list->count;
                    list->count = count + 1u;
                    list->records[count] = record;
                }
            }
        }
        const Ptr<Object_08B76638_next> next = record->offsets[0u] + record;
        const u32 more = next->f4.offsets[0u];
        record = address_of(next->f4);
        if (more == 0u) {
            return;
        }
    }
}

// 0x08B76858 (a0 = an object; v0 =): with a nonzero word at +0 it allocates 0x18 bytes through 0x08B35DA0 and tail-calls
// 0x08B7684C(object, block); with 0 there it returns 0.
GT_FUNCTION(0x08B76858u, allocate_and_register_record, Void, (Game &game, Ptr<u32> self)) {
    Ptr<Object_08B5F174> block = 0u;
    {
        GT_FRAME(0x10u);
        if (*self == 0u) {
            return;
        }
        block = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    }
    func_08B7684C(game, self, block);
}

GT_FUNCTION(0x08B76904u, func_08B76904, Void, (Game &game, u32 first, Ptr<Object_08B768A4_1> second)) {
    (void)first;
    (void)second;
    push_interrupt_handler_record(game, first, second, 0u, 0u);
}

GT_FUNCTION(0x08B76A84u, func_08B76A84, Word, (Game &game, Ptr<u32> key)) {
    return unlink_record_by_key(game, key);
}

// 0x08B2ECAC (a0, a1, a2): the three arguments go to sp+4..+0xC, run_on_owner_thread(0x08B2E930, &sp) runs and fills sp+0, which is
// the return value.
// 0x08B48BFC (a0 = holder): v0 = one of three words next to 0x08CB5660 by the holder's first word: 1 -> 0x08CB5660,
// 0 -> 0x08CB5668, anything else -> 0x08CB5664.
// 0x08B76A8C (a0 = holder): with the holder's word zero v0 = 0 and the function returns; otherwise func_08B76A84() runs and
// gt_libc_free(its result) is a tail call.
GT_FUNCTION(0x08B76A8Cu, unregister_and_free_record, Void, (Game &game, Ptr<Object_08B76A8C> self)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = self->f0;
        if (value == 0u) return;
        value = func_08B76A84(game, address_of(self->f0));
    }
    gt_libc_free(game, value);
}

// --- 0x08B7721C: find or take a node for a key in a keyed table (a0 key, a1 output block) -------------------------------
// platform::cpu_suspend_intr(key, output) locks and its answer is kept at 0x08D72CEC; platform::cpu_resume_intr unlocks with it. The tree at
// 0x08D72CF4 is walked while the key is below a node's word +0 and 0x08B76AC0(node, key) answers the node's entry. A
// missing entry pops 0x08D72CF8 and re-asks, linking the popped node into the tree (its +0x14 holds the subtree whose keys
// are not below it) before it retries or finishes. The output block gets word(node+4), word(node+8) and, through
// 0x08B75DA0, word(node+0x10) bits 3..10 and the entry at +8. v0 = the entry, 0 when nothing was found.
GT_FUNCTION(0x08B7721Cu, find_frame_record, Word, (Game &game, u32 key, Ptr<Object_08B7721C_1> output)) {
    const u32 lock = platform::cpu_suspend_intr(game);
    g_lock_word->token = lock;
    Ptr<Object_08B76150> node = g_frame_record_root;
    Ptr<Object_08B7634C_1> entry = 0u;
    if (node != 0u) {
        while (key < node->key) {
            node = node->link.next;
            if (node == 0u) break;
        }
        if (node != 0u) entry = find_frame_record_in_object(game, node, key);
    }
    while (entry == 0u) {
        const Ptr<Object_08B76150> candidate = g_record_list_head;
        if (candidate == 0u) break;
        const Ptr<Object_08B76150> next = candidate->link.next;
        g_record_list_head = next;  // before the call, as the original (the store is in its delay slot)
        entry = find_frame_record_in_object(game, candidate, key);
        node = candidate;
        const u32 node_key = candidate->key;
        Ptr<Object_08B76150> root = g_frame_record_root;
        Ptr<Object_08B7721C_link> link = pointer_cast<Object_08B7721C_link>(&g_frame_record_root);
        if (root == 0u) {
            candidate->link.next = 0u;
        } else if (root->key < node_key) {
            candidate->link.next = root;
            link = pointer_cast<Object_08B7721C_link>(&g_frame_record_root);
        } else {
            link = address_of(root->link);
            for (;;) {
                const Ptr<Object_08B76150> child = root->link.next;
                if (child == 0u) {
                    candidate->link.next = 0u;
                    break;
                }
                if (child->key < node_key) {
                    candidate->link.next = child;
                    break;
                }
                root = child;
                link = address_of(child->link);
            }
        }
        link->next = candidate;
        if (entry != 0u) break;
    }
    platform::cpu_resume_intr(game, g_lock_word->token);
    if (entry == 0u) {
        return 0u;
    }
    output->f0 = node->f4;
    output->f4 = node->f8;
    const u32 flags = node->flags;
    u32 index = (flags >> 3) & 0xFFu;
    if ((flags & 4u) != 0u) {
        index = get_augmentation_encoding(game, (entry + 4u) - entry->offsets[1u]) & 0xFFu;
    }
    const u32 value = func_08B75EDC(game, index, node);
    read_encoded_value_3(game, index, value, entry + 8u, output + 8u);
    return entry;
}

// 0x08B77654 (a0 = an object): the weak-symbol guard (0x08B79E68 is always present) then 0x08B79E68 / 0x08B796C4; when they
// differ, platform::print(0x08C96B9C, 0x08C96B94) and platform::exit_thread(a0) run; 0x08B7AE14 / 0x08B7A0A8 on the first result, and when
// platform::get_module_id() answers something else than that, platform::stop_module (with a frame word), platform::unload_module and platform::exit_thread(a0); ends
// with platform::stop_unload_self_module_with_status(1, 0, 0, 0, 0).
GT_FUNCTION(0x08B77654u, exit_thread_and_unload_module, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    // The guard's operands stay live at the call: a0 = %hi of the symbol, v1 = the symbol.
    const Ptr<Object_08B35E30> first = get_current_thread_data(game);
    const u32 second = libc_reent(game);
    if (first != second) {
        platform::print(game, text_08C96B9C);
        platform::exit_thread(game, self);
    }
    destroy_arena(game, first);
    const u32 handle = remove_thread_record(game, first);
    const u32 current = platform::get_module_id(game);
    if (current != handle) {
        platform::stop_module(game, handle, 0u, 0u, frame.at(0), 0u);
        platform::unload_module(game, handle);
        platform::exit_thread(game, self);
    }
    platform::stop_unload_self_module_with_status(game, 1u, 0u, 0u, 0u, 0u);
}

// bump_allocate(size = a0): a bump allocator over a block the first call obtains (the words 0x08D72D00 base, 0x08D72CFC cursor, 0x08D72D04 end, 0x08D72D08 the block id). With no base yet: the id comes from the import func_08C7A968(2, 0x08C96BCC, 3, 0x10000, 0x1000), is stored, and when positive func_08C7A970(id) gives the start, so base = cursor = start and end = start + 0x10000 (the other arm of the original's first test is a null weak symbol and never taken). Then v0 = the old cursor and cursor += size, or -1 when there is no base, the new cursor falls below the base or goes past the end.
GT_FUNCTION(0x08B7771Cu, bump_allocate, Void, (Game &game, u32 size)) {
    GT_FRAME(0x10u);
    if (g_bump_alloc_base == 0u) {
        constexpr u32 kBytes = 0x10000u;
        const s32 id = platform::alloc_partition_memory(game, 2, text_08C96BCC, 3, kBytes, 0x1000u);
        g_heap_block_holder->f0 = id;
        if (id > 0) {
            const u32 start = platform::get_block_head_addr(game, id);
            g_bump_alloc_end = start + kBytes;
            g_bump_alloc_cursor = start;
            g_bump_alloc_base = start;
        }
    }
    const u32 base = g_bump_alloc_base;
    if (base == 0u) return;
    const u32 cursor = g_bump_alloc_cursor;
    const u32 next = cursor + size;
    if (next < base) return;
    if (g_bump_alloc_end < next) return;
    g_bump_alloc_cursor = next;
}

GT_FUNCTION(0x08B779D8u, func_08B779D8, Word, (Game &game, u32, Ptr<Object_08B779D8_1> object)) {
    object->f4 = 0x2000u;
    return 0u;
}

GT_FUNCTION(0x08B779E8u, func_08B779E8, Word, (Game &)) {
    return 1u;
}

// 0x08B779F0: calls platform::rename with the arguments unchanged; returns its v0.
GT_FUNCTION(0x08B779F0u, rename_file, Word, (Game &game, u32 old_path, u32 new_path)) {
    GT_FRAME(0x10u);
    return platform::rename(game, old_path, new_path);
}

GT_FUNCTION(0x08B77A0Cu, func_08B77A0C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A14u, func_08B77A14, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A1Cu, func_08B77A1C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A24u, func_08B77A24, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A2Cu, func_08B77A2C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A34u, func_08B77A34, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A3Cu, func_08B77A3C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A44u, func_08B77A44, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B77A4Cu, func_08B77A4C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// 0x08B77AAC: calls platform::libc_time with the arguments unchanged; returns its v0.
GT_FUNCTION(0x08B77AACu, get_time, Word, (Game &game, u32 time_destination)) {
    GT_FRAME(0x10u);
    return platform::libc_time(game, time_destination);
}

// 0x08B77AC8: calls platform::libc_gettimeofday with the arguments unchanged; returns its v0.
GT_FUNCTION(0x08B77AC8u, get_time_of_day, Word, (Game &game, u32 time_value, u32 time_zone)) {
    GT_FRAME(0x10u);
    return platform::libc_gettimeofday(game, time_value, time_zone);
}

GT_FUNCTION(0x08B77AE4u, func_08B77AE4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Sets the word to -1 and returns 0.
GT_FUNCTION(0x08B77AECu, func_08B77AEC, Word, (Game &game, Ptr<u32> destination)) {
    *destination = 0xFFFFFFFFu;
    return 0u;
}

GT_FUNCTION(0x08B77AFCu, func_08B77AFC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// func_08B77BFC(a): parse_signed_current_thread(a, 0, 10).
GT_FUNCTION(0x08B77BFCu, func_08B77BFC, Word, (Game &game, Ptr<s8> text)) {
    return parse_signed_current_thread(game, text, 0u, 10u);
}

GT_FUNCTION(0x08B77D40u, get_thread_record, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return libc_reent(game);
}

} // namespace gt::game
