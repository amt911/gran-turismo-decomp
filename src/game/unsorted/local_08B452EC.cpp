// Functions that share the helpers of this file.
#include "gt/globals/08D72.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

// Creates the voice described by the message (`descriptor`, `size` bytes), unless its sound already plays, inserts it in the
// ordered table at +0x454 of the sender and marks the sender's channel.
GT_FUNCTION(0x08B452ECu, create_voice_from_message, Void, (Game &game, u32 sender, u32, u32, Ptr<Object_08B452EC_3> descriptor, u32 size)) {
    Frame frame(game, 0x50u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                               {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    // The sender stays in the frame and is read back after the calls.
    const u32 sender_slot = frame.at(0x14u);
    put(game, sender_slot, sender);
    if (size < 0x18u) return;
    const Ptr<Object_08B3ED00> entry = get_element_at(game, word(game, sender_slot) + 0x154u, static_cast<u32>(descriptor->index));
    if (entry == 0u) return;
    const u32 bank = entry->bank;
    if (bank == 0u) return;
    const Ptr<Object_08B452EC_table> table = word(game, sender_slot) + 0x454u;
    const u32 used = table->used_count;
    const u32 sound = static_cast<u32>(descriptor->sound);
    for (u32 i = 0u; i != used; ++i) {
        if (table->f400[i] == 0u || table->sound_ids[i] != sound) continue;
        if (table->f0[i] != 0u) return;
        break;
    }
    u32 stream = 0u;
    if (descriptor->fE != 0u && !(size < bank + 0x18u)) stream = descriptor + 0x18u;
    put(game, frame.at(0x10u), stream);
    const u32 pool = word(game, sender_slot) + 0xCCu;
    const u32 format = entry->format;
    const u32 byte_8 = entry->f8;
    const u32 byte_9 = entry->f9;
    const Ptr<Object_08B3E280> voice = allocate_aligned_block_3(game, pool, 0x60u, 0x10u);
    if (voice != 0u) {
        const u32 voice_sound = static_cast<u32>(descriptor->sound);
        put(game, frame.at(0u), descriptor->fC);
        put(game, frame.at(4u), descriptor->fF);
        put(game, frame.at(8u), static_cast<u32>(descriptor->index));
        put(game, frame.at(0xCu), pool);
        initialize_record_with_buffers(game, voice, voice_sound, 0u, word(game, frame.at(0x10u)), bank, format, byte_8, byte_9);
    }
    const u32 field_10 = descriptor->f10;
    const u32 field_14 = descriptor->f14;
    voice->f18 = field_10;
    voice->f1C = field_14;
    func_08B3E64C(game, voice, entry->handler, entry->f10, entry->f14);

    const u32 key = static_cast<u32>(voice->voice_id);
    const Ptr<Object_08B452EC_node> node = allocate_aligned_block_3(game, pool, 0xCu, 0x10u);
    // What a1 holds at the last call: the original never sets it for that call, so it is what the code below last used it for.
    u32 leftover = later_argument(game, 1u);
    if (node != 0u) {
        node->voice = voice;
        node->previous = 0u;
        node->following = 0u;
    }
    // Insert the node in the slot table, unless the key already has a list.
    const u32 count = table->used_count;
    bool listed = false;
    if (count != 0u) {
        u32 index = 0u;
        for (; index != count; ++index) {
            if (table->f400[index] == 0u || table->sound_ids[index] != key) continue;
            listed = table->f0[index] != 0u;
            break;
        }
        leftover = index;
    }
    if (!listed) {
        s32 slot = -1;
        if (count != 0u) {
            u32 free = 0u;
            while (free != count && table->f400[free] != 0u) ++free;
            if (free != count) {
                slot = signed_of(free);
                table->f400[free] = 1u;
            }
        }
        const u32 total = table->total_count + 1u;
        table->sound_ids[slot] = key;
        table->total_count = total;
        table->f0[slot] = node;
        node->previous = 0u;
        // Link after the nearest list below the slot...
        if (slot > 0) {
            const s32 limit = signed_of(table->used_count);
            leftover = table - 4u;
            for (s32 i = slot - 1; i >= 0; --i) {
                if (!(i < limit) || table->f400[i] == 0u) continue;
                const Ptr<Object_08B452EC_previous> previous = table->f0[i];
                if (previous == 0u) continue;
                previous->following = node;
                node->previous = previous;
                leftover = table + static_cast<u32>(i) * 4u;
                break;
            }
        }
        // ...and before the nearest one above it.
        const u32 above = static_cast<u32>(slot) + 1u;
        node->following = 0u;
        if (above < 0x80u) {
            const s32 limit = signed_of(table->used_count);
            leftover = table + 0x480u;
            for (u32 i = above; i != 0x80u; ++i) {
                if (!(signed_of(i) < limit) || table->f400[i] == 0u) continue;
                const Ptr<Object_08B452EC_following> following = table->f0[i];
                if (following == 0u) continue;
                following->previous = node;
                node->following = following;
                leftover = table + 0x400u + i;
                break;
            }
        }
    }
    if (voice->voice_group >= 0 && entry->handler != 0u) {
        call_primary_handler(game, entry, static_cast<u32>(s16(descriptor->fC)), static_cast<u32>(voice->voice_id));
        leftover = later_argument(game, 1u);
    }
    const s32 channel_key = voice->channel_key;
    const Ptr<Object_08B42618_1> channel = find_element_by_word_pair(game, word(game, sender_slot) + 0x8DCu, leftover, static_cast<u32>(channel_key), static_cast<u32>(channel_key >> 31));
    if (channel != 0u && channel->f5 == 0u) channel->f5 = 1u;
}

namespace {

// Puts the voice of that number in the table of the sender, linked with the nearest ones below and above; one that is there stays.
void insert_voice(Ptr<Object_08B452EC_table> table, u32 number, Ptr<Object_08B452EC_node> node) {
    const u32 count = table->used_count;
    for (u32 index = 0u; index != count; ++index) {
        if (table->f400[index] == 0u || table->sound_ids[index] != number) continue;
        if (table->f0[index] != 0u) return;
        break;
    }
    s32 slot = -1;  // a full table: the original writes before its start
    for (u32 free = 0u; free != count; ++free) {
        if (table->f400[free] != 0u) continue;
        slot = signed_of(free);
        table->f400[free] = 1u;
        break;
    }
    const u32 total = table->total_count + 1u;
    table->sound_ids[slot] = number;
    table->total_count = total;
    table->f0[slot] = node;
    node->previous = 0u;
    const s32 limit = signed_of(table->used_count);
    for (s32 i = slot - 1; i >= 0; --i) {
        if (!(i < limit) || table->f400[i] == 0u) continue;
        const Ptr<Object_08B452EC_previous> previous = table->f0[i];
        if (previous == 0u) continue;
        previous->following = node;
        node->previous = previous;
        break;
    }
    node->following = 0u;
    for (s32 i = slot + 1; i < 0x80; ++i) {
        if (!(i < limit) || table->f400[i] == 0u) continue;
        const Ptr<Object_08B452EC_following> following = table->f0[i];
        if (following == 0u) continue;
        following->previous = node;
        node->following = following;
        break;
    }
}

} // namespace

// Creates a voice of this console for the sound of that index, tells the others and answers its number; -1 when it cannot.
GT_FUNCTION(0x08B45EC8u, create_own_voice, Word, (Game &game, Ptr<Object_08B08450> self, u32 index, u32, u32, Ptr<u8> data, u32 flag)) {
    GT_FRAME(0x60u);
    constexpr u32 kNone = 0xFFFFFFFFu;
    const u32 group = static_cast<u32>(s16(index));
    const auto channel = [&] { return call_virtual(game, self, 0x90u, {self}).v0; };
    if (signed_of(call_virtual(game, self, 0x90u, {self, index}).v0) < 0) return kNone;
    const Ptr<Object_08B3ED00> entry = get_element_at(game, self + 0x154u, group);
    if (entry == 0u || entry->bank == 0u) return kNone;
    const u32 marked = (flag & 0xFFu) != 0u && self->slot_kind != 0u ? 1u : 0u;
    const u32 own_channel = channel() & 0xFFFFu;
    const u32 mutex = address_of(self->mutex);
    gt_libc_page_heap_heap_lock(game, mutex);
    const u32 number = get_next_item_number(game, self);
    if (signed_of(number) < 0) {
        gt_libc_page_heap_heap_unlock(game, mutex);
        return kNone;
    }
    const u32 pool = address_of(self->allocator);
    const u32 bank = entry->bank, format = entry->format, byte_8 = entry->f8, byte_9 = entry->f9;
    const Ptr<Object_08B3E280> voice = allocate_aligned_block_3(game, pool, 0x60u, 0x10u);
    if (voice != 0u) {
        put(game, frame.at(0u), own_channel);
        put(game, frame.at(4u), marked);
        put(game, frame.at(8u), group);
        put(game, frame.at(0xCu), pool);
        initialize_record_with_buffers(game, voice, static_cast<u32>(s16(number)), 0u, data, bank, format, byte_8, byte_9);
    }
    func_08B3E64C(game, voice, entry->handler, entry->f10, entry->f14);
    const u32 voice_id = static_cast<u32>(voice->voice_id), voice_group = static_cast<u32>(voice->voice_group);
    const u32 sender = static_cast<u32>(s16(channel()));
    put(game, frame.at(0u), kNone);
    send_create_voice_request(game, self, voice_id, voice_group, sender, 0u, 0u, data, marked);
    const Ptr<Object_08B452EC_node> node = allocate_aligned_block_3(game, pool, 0xCu, 0x10u);
    if (node != 0u) {
        node->voice = voice;
        node->previous = 0u;
        node->following = 0u;
    }
    insert_voice(pointer_cast<Object_08B452EC_table>(address_of(self->table)), number, node);
    gt_libc_page_heap_heap_unlock(game, mutex);
    return number;
}

// Allocates `size` bytes through malloc, at least 1; while the allocation fails it calls the new-handler word at
// 0x08D721B4 when set (otherwise returns 0) and retries.
GT_FUNCTION(0x08B644BCu, allocate_with_new_handler, Word, (Game &game, u32 size)) {
    GT_FRAME(0x10u);
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 count = size != 0u ? size : 1u;
    u32 block = gt_libc_malloc(game, count);
    return catching(game, [&]() -> u32 {
        while (block == 0u) {
            const u32 handler = g_new_handler;
            if (handler == 0u) return 0u;
            call_pointer(game, handler, {});
            block = gt_libc_malloc(game, count);
        }
        return block;
    }, [&](u32 exception) -> u32 {
        begin_catch(game, exception);
        end_catch(game);
        return 0u;
    });
}

// Duplicates the string `text` in memory allocated from the reentrancy block. Returns the copy, or null when the allocation fails.
GT_FUNCTION(0x08B7BBF4u, duplicate_string_2, Word, (Game &game, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    u32 reent = 0u;
    {
        const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
        reent = libc_reent(game);
    }
    // The second half is entered by a tail jump and opens its own frame of the same size.
    const SavedAndReloaded saved_again(game, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 size = gt_libc_strlen(game, text) + 1u;
    const Ptr<Object_0880D054_2> copy = gt_libc_malloc_r(game, reent, size);
    if (copy != 0u) gt_libc_memcpy(game, copy, text, size);
    return copy;
}

} // namespace gt::game
