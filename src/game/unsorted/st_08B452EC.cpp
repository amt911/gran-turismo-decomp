// Structured rewrites of functions from 08B452EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B452EC {

using namespace gt::game::structured;

// Creates the voice described by the message (argument 3, size in argument 4), unless its sound already plays, inserts it in the
// ordered table at +0x454 and marks the sender's channel.
void func_08B452EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 descriptor = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x14u), self);
    if (size < 0x18u) {
        give(ctx, 1u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x08B3EBD0u,
                           {self + 0x154u, static_cast<u32>(s16_at(rt, descriptor + 0xAu))});
    if (entry == 0u) return;
    const u32 bank = word(rt, entry);
    if (bank == 0u) {
        give(ctx, self);
        return;
    }
    const u32 table = self + 0x454u;
    const u32 used = word(rt, table + 0x480u);
    const u32 sound = static_cast<u32>(s16_at(rt, descriptor + 8u));
    for (u32 i = 0u; i != used; ++i) {
        if (u8_at(rt, table + 0x400u + i) == 0u || word(rt, table + 0x200u + i * 4u) != sound) continue;
        const u32 head = word(rt, table + i * 4u);
        if (head != 0u) {
            give(ctx, table + i * 4u);
            return;
        }
        break;
    }
    u32 stream = 0u;
    if (u8_at(rt, descriptor + 0xEu) != 0u && !(size < bank + 0x18u)) stream = descriptor + 0x18u;
    put(rt, frame.at(0x10u), stream);
    const u32 pool = self + 0xCCu;
    const u32 format = word(rt, entry + 4u);
    const u32 byte_8 = u8_at(rt, entry + 8u);
    const u32 byte_9 = u8_at(rt, entry + 9u);
    const u32 voice = call(rt, ctx, 0x08B2CB18u, {pool, 0x60u, 0x10u});
    if (voice != 0u) {
        const u32 voice_sound = static_cast<u32>(s16_at(rt, descriptor + 8u));
        put(rt, frame.at(0u), u16_at(rt, descriptor + 0xCu));
        put(rt, frame.at(4u), u8_at(rt, descriptor + 0xFu));
        put(rt, frame.at(8u), static_cast<u32>(s16_at(rt, descriptor + 0xAu)));
        put(rt, frame.at(0xCu), pool);
        call(rt, ctx, 0x08B3E45Cu, {voice, voice_sound, 0u, word(rt, frame.at(0x10u)), bank, format, byte_8, byte_9});
    }
    const u32 field_10 = word(rt, descriptor + 0x10u);
    const u32 field_14 = word(rt, descriptor + 0x14u);
    put(rt, voice + 0x18u, field_10);
    put(rt, voice + 0x1Cu, field_14);
    call(rt, ctx, 0x08B3E64Cu,
         {voice, word(rt, entry + 0xCu), word(rt, entry + 0x10u), word(rt, entry + 0x14u)});

    const u32 key = static_cast<u32>(s16_at(rt, voice));
    const u32 node = call(rt, ctx, 0x08B2CB18u, {pool, 0xCu, 0x10u});
    if (node != 0u) {
        put(rt, node, voice);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, 0u);
    }
    // Insert the node in the slot table, unless the key already has a list.
    const u32 count = word(rt, table + 0x480u);
    bool listed = false;
    for (u32 i = 0u; i != count; ++i) {
        if (u8_at(rt, table + 0x400u + i) == 0u || word(rt, table + 0x200u + i * 4u) != key) continue;
        listed = word(rt, table + i * 4u) != 0u;
        break;
    }
    if (!listed) {
        s32 slot = -1;
        if (count != 0u) {
            u32 free = 0u;
            while (free != count && u8_at(rt, table + 0x400u + free) != 0u) ++free;
            if (free != count) {
                slot = signed_of(free);
                put8(rt, table + free + 0x400u, 1u);
            }
        }
        const u32 cell = table + static_cast<u32>(slot) * 4u;
        const u32 total = word(rt, table + 0x484u) + 1u;
        put(rt, cell + 0x200u, key);
        put(rt, table + 0x484u, total);
        put(rt, cell, node);
        put(rt, node + 4u, 0u);
        // Link after the nearest list below the slot...
        if (slot > 0) {
            const s32 limit = s32_at(rt, table + 0x480u);
            for (s32 i = slot - 1; i >= 0; --i) {
                if (!(i < limit) || u8_at(rt, table + 0x400u + static_cast<u32>(i)) == 0u) continue;
                const u32 previous = word(rt, table + static_cast<u32>(i) * 4u);
                if (previous == 0u) continue;
                put(rt, previous + 8u, node);
                put(rt, node + 4u, previous);
                break;
            }
        }
        // ...and before the nearest one above it.
        const u32 above = static_cast<u32>(slot) + 1u;
        put(rt, node + 8u, 0u);
        if (above < 0x80u) {
            const s32 limit = s32_at(rt, table + 0x480u);
            for (u32 i = above; i != 0x80u; ++i) {
                if (!(signed_of(i) < limit) || u8_at(rt, table + 0x400u + i) == 0u) continue;
                const u32 following = word(rt, table + i * 4u);
                if (following == 0u) continue;
                put(rt, following + 4u, node);
                put(rt, node + 8u, following);
                break;
            }
        }
    }
    if (s16_at(rt, voice + 0x28u) >= 0 && word(rt, entry + 0xCu) != 0u) {
        call(rt, ctx, 0x08B3ED00u,
             {entry, static_cast<u32>(s16_at(rt, descriptor + 0xCu)), static_cast<u32>(s16_at(rt, voice))});
    }
    const s32 channel_key = s16_at(rt, voice + 0x16u);
    const u32 channel = call(rt, ctx, 0x08B3F098u,
                             {self + 0x8DCu, 0u, static_cast<u32>(channel_key), static_cast<u32>(channel_key >> 31)});
    if (channel == 0u) return;
    if (u8_at(rt, channel + 5u) == 0u) put8(rt, channel + 5u, 1u);
    give(ctx, 1u);
}

// Duplicates the string `text`: 0x08B796C4 gives the reentrancy block, 0x08B35F60 measures it, 0x08B35DAC allocates
// length + 1 bytes from it and 0x08B79A88 copies the text. Returns the copy (or null when the allocation fails);
// v0 is the copy in both cases, also after the copy call.
void func_08B7BBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    // The second half is entered by a tail jump and opens its own frame of the same size.
    const Saved saved_again(rt, ctx, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 size = call(rt, ctx, 0x08B35F60u, {text, text}) + 1u;
    const u32 copy = call(rt, ctx, 0x08B35DACu, {reent, size});
    if (copy != 0u) call(rt, ctx, 0x08B79A88u, {copy, text, size});
    give(ctx, copy);
}

// Final insertion sort of the 24-byte elements {word, word, vector of halfwords} in [first, last): insertion sort of up to 16,
// then a linear insert of each later one through a copy on the stack. Leaves the last allocation result in v0.
void func_08B8B33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 count = static_cast<u32>(signed_of(last - first) >> 3) * 0xAAAAAAABu;
    if (signed_of(count) < 17) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B8B0BCu, {first, last});
        return;
    }
    const u32 threshold = first + 0x180u;
    give(ctx, 0u);
    call(rt, ctx, 0x08B8B0BCu, {first, threshold});
    if (threshold == last) return;

    const u32 copy = frame.at(8u);
    const u32 vector = frame.at(0x10u);
    for (u32 element = threshold; element != last; element += 0x18u) {
        put(rt, copy + 4u, word(rt, element + 4u));
        const u32 first_word = word(rt, element);
        put(rt, copy, first_word);
        const u32 source_begin = word(rt, element + 8u);
        const u32 bytes = (word(rt, element + 0xCu) - source_begin) & ~1u;
        put(rt, vector, 0u);
        put(rt, vector + 4u, 0u);
        put(rt, vector + 8u, 0u);
        give(ctx, first_word);
        const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = storage + bytes;
        put(rt, vector, storage);
        put(rt, vector + 4u, storage);
        const u32 begin_again = word(rt, element + 8u);
        const u32 end_again = word(rt, element + 0xCu);
        put(rt, vector + 8u, capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {begin_again, end_again, storage, frame.at(1u)});
        put(rt, vector + 4u, end);
        call(rt, ctx, 0x08B8AFE8u, {element, copy, capacity});
        call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});

        const u32 copied = word(rt, vector);
        const u32 copied_bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - copied) >> 1) << 1;
        give(ctx, copied);
        if (copied != 0u) call(rt, ctx, 0x08A5BC54u, {copied, copied_bytes, 4u});
    }
}

} // namespace st_08B452EC
} // namespace gt::game

GT_DECOMP(0x08B452ECu, gt::game::st_08B452EC::func_08B452EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B7BBF4u, gt::game::st_08B452EC::func_08B7BBF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8B33Cu, gt::game::st_08B452EC::func_08B8B33C, gt::ReturnKind::Word);
