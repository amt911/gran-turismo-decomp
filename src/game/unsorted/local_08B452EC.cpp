// Functions that share the helpers of this file.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Creates the voice described by the message (`descriptor`, `size` bytes), unless its sound already plays, inserts it in the
// ordered table at +0x454 of the sender and marks the sender's channel.
GT_FUNCTION(0x08B452ECu, func_08B452EC, Void, (Game &game, u32 sender, u32, u32, u32 descriptor, u32 size)) {
    Frame frame(game, 0x50u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                               {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    // The sender stays in the frame and is read back after the calls.
    const u32 sender_slot = frame.at(0x14u);
    put(game, sender_slot, sender);
    if (size < 0x18u) return;
    const u32 entry = func_08B3EBD0(game, word(game, sender_slot) + 0x154u, static_cast<u32>(s16_at(game, descriptor + 0xAu)));
    if (entry == 0u) return;
    const u32 bank = word(game, entry);
    if (bank == 0u) return;
    const u32 table = word(game, sender_slot) + 0x454u;
    const u32 used = word(game, table + 0x480u);
    const u32 sound = static_cast<u32>(s16_at(game, descriptor + 8u));
    for (u32 i = 0u; i != used; ++i) {
        if (u8_at(game, table + 0x400u + i) == 0u || word(game, table + 0x200u + i * 4u) != sound) continue;
        if (word(game, table + i * 4u) != 0u) return;
        break;
    }
    u32 stream = 0u;
    if (u8_at(game, descriptor + 0xEu) != 0u && !(size < bank + 0x18u)) stream = descriptor + 0x18u;
    put(game, frame.at(0x10u), stream);
    const u32 pool = word(game, sender_slot) + 0xCCu;
    const u32 format = word(game, entry + 4u);
    const u32 byte_8 = u8_at(game, entry + 8u);
    const u32 byte_9 = u8_at(game, entry + 9u);
    const u32 voice = func_08B2CB18(game, pool, 0x60u, 0x10u);
    if (voice != 0u) {
        const u32 voice_sound = static_cast<u32>(s16_at(game, descriptor + 8u));
        put(game, frame.at(0u), u16_at(game, descriptor + 0xCu));
        put(game, frame.at(4u), u8_at(game, descriptor + 0xFu));
        put(game, frame.at(8u), static_cast<u32>(s16_at(game, descriptor + 0xAu)));
        put(game, frame.at(0xCu), pool);
        func_08B3E45C(game, voice, voice_sound, 0u, word(game, frame.at(0x10u)), bank, format, byte_8, byte_9);
    }
    const u32 field_10 = word(game, descriptor + 0x10u);
    const u32 field_14 = word(game, descriptor + 0x14u);
    put(game, voice + 0x18u, field_10);
    put(game, voice + 0x1Cu, field_14);
    func_08B3E64C(game, voice, word(game, entry + 0xCu), word(game, entry + 0x10u), word(game, entry + 0x14u));

    const u32 key = static_cast<u32>(s16_at(game, voice));
    const u32 node = func_08B2CB18(game, pool, 0xCu, 0x10u);
    // What a1 holds at the last call: the original never sets it for that call, so it is what the code below last used it for.
    u32 leftover = later_argument(game, 1u);
    if (node != 0u) {
        put(game, node, voice);
        put(game, node + 4u, 0u);
        put(game, node + 8u, 0u);
    }
    // Insert the node in the slot table, unless the key already has a list.
    const u32 count = word(game, table + 0x480u);
    bool listed = false;
    if (count != 0u) {
        u32 index = 0u;
        for (; index != count; ++index) {
            if (u8_at(game, table + 0x400u + index) == 0u || word(game, table + 0x200u + index * 4u) != key) continue;
            listed = word(game, table + index * 4u) != 0u;
            break;
        }
        leftover = index;
    }
    if (!listed) {
        s32 slot = -1;
        if (count != 0u) {
            u32 free = 0u;
            while (free != count && u8_at(game, table + 0x400u + free) != 0u) ++free;
            if (free != count) {
                slot = signed_of(free);
                put8(game, table + free + 0x400u, 1u);
            }
        }
        const u32 cell = table + static_cast<u32>(slot) * 4u;
        const u32 total = word(game, table + 0x484u) + 1u;
        put(game, cell + 0x200u, key);
        put(game, table + 0x484u, total);
        put(game, cell, node);
        put(game, node + 4u, 0u);
        // Link after the nearest list below the slot...
        if (slot > 0) {
            const s32 limit = s32_at(game, table + 0x480u);
            leftover = table - 4u;
            for (s32 i = slot - 1; i >= 0; --i) {
                if (!(i < limit) || u8_at(game, table + 0x400u + static_cast<u32>(i)) == 0u) continue;
                const u32 previous = word(game, table + static_cast<u32>(i) * 4u);
                if (previous == 0u) continue;
                put(game, previous + 8u, node);
                put(game, node + 4u, previous);
                leftover = table + static_cast<u32>(i) * 4u;
                break;
            }
        }
        // ...and before the nearest one above it.
        const u32 above = static_cast<u32>(slot) + 1u;
        put(game, node + 8u, 0u);
        if (above < 0x80u) {
            const s32 limit = s32_at(game, table + 0x480u);
            leftover = table + 0x480u;
            for (u32 i = above; i != 0x80u; ++i) {
                if (!(signed_of(i) < limit) || u8_at(game, table + 0x400u + i) == 0u) continue;
                const u32 following = word(game, table + i * 4u);
                if (following == 0u) continue;
                put(game, following + 4u, node);
                put(game, node + 8u, following);
                leftover = table + 0x400u + i;
                break;
            }
        }
    }
    if (s16_at(game, voice + 0x28u) >= 0 && word(game, entry + 0xCu) != 0u) {
        func_08B3ED00(game, entry, static_cast<u32>(s16_at(game, descriptor + 0xCu)), static_cast<u32>(s16_at(game, voice)));
        leftover = later_argument(game, 1u);
    }
    const s32 channel_key = s16_at(game, voice + 0x16u);
    const u32 channel = func_08B3F098(game, word(game, sender_slot) + 0x8DCu, leftover, static_cast<u32>(channel_key),
                                      static_cast<u32>(channel_key >> 31));
    if (channel != 0u && u8_at(game, channel + 5u) == 0u) put8(game, channel + 5u, 1u);
}

// Allocates `size` bytes through malloc, at least 1; while the allocation fails it calls the new-handler word at
// 0x08D721B4 when set (otherwise returns 0) and retries.
GT_FUNCTION(0x08B644BCu, func_08B644BC, Word, (Game &game, u32 size)) {
    Frame frame(game, 0x10u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 count = size != 0u ? size : 1u;
    u32 block = gt_libc_malloc(game, count);
    while (block == 0u) {
        const u32 handler = word(game, 0x08D721B4u);
        if (handler == 0u) return 0u;
        call_pointer(game, handler, {});
        block = gt_libc_malloc(game, count);
    }
    return block;
}

// Duplicates the string `text` in memory allocated from the reentrancy block. Returns the copy, or null when the allocation fails.
GT_FUNCTION(0x08B7BBF4u, func_08B7BBF4, Word, (Game &game, u32 text)) {
    Frame frame(game, 0x10u);
    u32 reent = 0u;
    {
        const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
        reent = func_08B796C4(game);
    }
    // The second half is entered by a tail jump and opens its own frame of the same size.
    const SavedAndReloaded saved_again(game, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 size = gt_libc_strlen(game, text) + 1u;
    const u32 copy = gt_libc_malloc_r(game, reent, size);
    if (copy != 0u) gt_libc_memcpy(game, copy, text, size);
    return copy;
}

} // namespace gt::game
