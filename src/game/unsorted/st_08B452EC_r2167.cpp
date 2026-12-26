// Structured rewrites of functions from 08B452EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B452EC_r2167 {

using namespace gt::game::structured;

namespace {

// The epilogue: the callee-saved registers and ra come back from their frame slots, whatever the callees left in them.
static void restore_saved_r2167(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                                std::initializer_list<std::pair<unsigned, u32>> slots) {
    for (const auto &[index, offset] : slots) ctx.gpr[index] = word(rt, frame.at(offset));
}

} // namespace

// Creates the voice described by the message (argument 3, size in argument 4), unless its sound already plays, inserts it in the
// ordered table at +0x454 and marks the sender's channel.
void func_08B452EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 descriptor = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                       {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    // The sender stays in the frame and is read back after the calls.
    const u32 sender_slot = frame.at(0x14u);
    put(rt, sender_slot, argument(ctx, 0));
    const auto restore = [&] {
        restore_saved_r2167(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                             {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    };
    if (size < 0x18u) {
        give(ctx, 1u);
        restore();
        return;
    }
    const u32 entry = call(rt, ctx, 0x08B3EBD0u,
                           {word(rt, sender_slot) + 0x154u, static_cast<u32>(s16_at(rt, descriptor + 0xAu))});
    if (entry == 0u) {
        restore();
        return;
    }
    const u32 bank = word(rt, entry);
    if (bank == 0u) {
        give(ctx, word(rt, sender_slot));
        restore();
        return;
    }
    const u32 table = word(rt, sender_slot) + 0x454u;
    const u32 used = word(rt, table + 0x480u);
    const u32 sound = static_cast<u32>(s16_at(rt, descriptor + 8u));
    for (u32 i = 0u; i != used; ++i) {
        if (u8_at(rt, table + 0x400u + i) == 0u || word(rt, table + 0x200u + i * 4u) != sound) continue;
        const u32 head = word(rt, table + i * 4u);
        if (head != 0u) {
            give(ctx, table + i * 4u);
            restore();
            return;
        }
        break;
    }
    u32 stream = 0u;
    if (u8_at(rt, descriptor + 0xEu) != 0u && !(size < bank + 0x18u)) stream = descriptor + 0x18u;
    put(rt, frame.at(0x10u), stream);
    const u32 pool = word(rt, sender_slot) + 0xCCu;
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
                             {word(rt, sender_slot) + 0x8DCu, 0u, static_cast<u32>(channel_key), static_cast<u32>(channel_key >> 31)});
    if (channel != 0u) {
        if (u8_at(rt, channel + 5u) == 0u) put8(rt, channel + 5u, 1u);
        give(ctx, 1u);
    }
    restore();
}

// Allocates size (a0) bytes through guest::malloc, at least 1; while the allocation fails it calls the new-handler word at
// 0x08D721B4 when set (otherwise returns 0) and retries.
void func_08B644BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 count = size != 0u ? size : 1u;
    u32 block = call(rt, ctx, guest::malloc, {count});
    while (block == 0u) {
        const u32 handler = word(rt, 0x08D721B4u);
        if (handler == 0u) {
            give(ctx, 0u);
            break;
        }
        call_pointer(rt, ctx, handler);
        block = call(rt, ctx, guest::malloc, {count});
    }
    restore_saved_r2167(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
}

// Duplicates the string `text`: 0x08B796C4 gives the reentrancy block, 0x08B35F60 measures it, 0x08B35DAC allocates
// length + 1 bytes from it and 0x08B79A88 copies the text. Returns the copy (or null when the allocation fails);
// v0 is the copy in both cases, also after the copy call.
void func_08B7BBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    restore_saved_r2167(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    // The second half is entered by a tail jump and opens its own frame of the same size.
    const Saved saved_again(rt, ctx, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    const u32 size = call(rt, ctx, 0x08B35F60u, {text, text}) + 1u;
    const u32 copy = call(rt, ctx, 0x08B35DACu, {reent, size});
    if (copy != 0u) call(rt, ctx, 0x08B79A88u, {copy, text, size});
    give(ctx, copy);
    restore_saved_r2167(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
}

} // namespace st_08B452EC_r2167
} // namespace gt::game

GT_DECOMP(0x08B452ECu, gt::game::st_08B452EC_r2167::func_08B452EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B644BCu, gt::game::st_08B452EC_r2167::func_08B644BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B7BBF4u, gt::game::st_08B452EC_r2167::func_08B7BBF4, gt::ReturnKind::Word);
