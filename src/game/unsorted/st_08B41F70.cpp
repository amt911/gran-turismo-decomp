// Structured rewrites of functions from 08B41F70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B41F70 {

using namespace gt::game::structured;

// Hands the 16-bit value (argument 1) to 0x08B41E58 as signed, then tail-calls 0x08B3F4D0 on the sub-object at +0x8DC with it unsigned.
void func_08B41F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B41E58u, {self, static_cast<u32>(static_cast<s16>(value))});
    }
    tail_call(ctx, 0x08B3F4D0u, {self + 0x8DCu, value});
}

// For event kind 0x58 (argument 4): the child at +0xB0 gets the record (argument 3) through its virtual +0x50, then 0x08B41F70 and 0x08B402AC run.
void func_08B42060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 3);
    const u32 kind = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x58u);
        if (kind != 0x58u) return;
        const u32 child = word(rt, self + 0xB0u);
        const u32 method = word(rt, word(rt, child) + 0x50u);
        call_virtual(rt, ctx, child, 0x50u, {child, record + 0x1Au, method, record});
        call(rt, ctx, 0x08B41F70u, {self, u16_at(rt, record + 8u)});
    }
    tail_call(ctx, 0x08B402ACu, {self});
}

// For event kind 0xC (argument 4): tail-calls 0x08B41AF4 with the signed half-word at +8 of the record (argument 3).
void func_08B42100(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0xCu);
    if (argument(ctx, 4) != 0xCu) return;
    tail_call(ctx, 0x08B41AF4u, {argument(ctx, 0), static_cast<u32>(s16_at(rt, argument(ctx, 3) + 8u))});
}

// One past the highest item number: starts from (virtual +0x90) * (half-word +0x934), and in the first used list of the table at +0x454
// takes the largest number (+0) of the items whose group (+0x16) equals the virtual +0x90 result.
void func_08B42204(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 groups = call_virtual(rt, ctx, self, 0x90u, {self});
    const u32 per_group = u16_at(rt, self + 0x934u);
    const u32 table = self + 0x454u;
    const u32 count = word(rt, table + 0x480u);
    s32 highest = signed_of(groups * per_group - 1u);
    u32 index = 0u;
    while (index != count && u8_at(rt, table + 0x400u + index) == 0u) ++index;
    if (index != count) {
        for (u32 node = word(rt, table + index * 4u); node != 0u; node = word(rt, node + 8u)) {
            const u32 item = word(rt, node);
            if (item == 0u) continue;
            const s32 group = s16_at(rt, item + 0x16u);
            const u32 wanted = call_virtual(rt, ctx, self, 0x90u, {self});
            if (static_cast<u32>(group) != wanted) continue;
            const s32 number = s16_at(rt, item);
            if (number > highest) highest = number;
        }
    }
    give(ctx, static_cast<u32>(highest) + 1u);
}

// Builds a local block from argument 2 (0x08B3FF90, then 0x08B3FA3C with 0x4E9C) and passes it to the virtual +0x60 of the helper at +0xB0.
void func_08B4257C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = frame.at(0u);
    call(rt, ctx, 0x08B3FF90u, {block, source});
    call(rt, ctx, 0x08B3FA3Cu, {block, 0x4E9Cu});
    const u32 helper = word(rt, self + 0xB0u);
    call_virtual(rt, ctx, helper, 0x60u, {helper, 0x2714u, self + 0x990u, 0x348u, block, 1u});
}

// If the virtual +0xA4 allows it, looks up a record with 0x08B4043C and returns its first half-word; -1 otherwise.
void func_08B42974(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    u32 result = 0xFFFFFFFFu;
    if (call_virtual(rt, ctx, self, 0xA4u, {self}) != 0u) {
        const u32 record = frame.at(0u);
        call(rt, ctx, 0x08B3F478u, {record, 0xFFFFFFFFu});
        const u32 found = call(rt, ctx, 0x08B4043Cu, {self, record});
        const u32 number = u16_at(rt, record);
        if (found != 0u) result = number;
    }
    give(ctx, result);
}

// When virtual +0xA4 is true and +0xA0 false, looks up a record and passes it with arguments 1-3 and the low byte of argument 4 to 0x08B40950.
void func_08B429D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 event = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x70u);
    if (call_virtual(rt, ctx, self, 0xA4u, {self}) != 0u && call_virtual(rt, ctx, self, 0xA0u, {self}) == 0u) {
        const u32 record = frame.at(0u);
        call(rt, ctx, 0x08B3F478u, {record});
        if (call(rt, ctx, 0x08B4043Cu, {self, record}) != 0u) {
            call(rt, ctx, 0x08B40950u, {self, record, event, data, size, flag});
            return;
        }
    }
    give(ctx, 0u);
}

// For a 0x10-byte message (argument 4) with a timestamp at +8 (argument 3): finds the sender's slot by the key in arguments 6-7, answers it
// with both clocks, sends it every matching item of the first used list, and finishes with event 0x4E26.
void func_08B43FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 message = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    give(ctx, 0x10u);
    if (argument(ctx, 4) != 0x10u) return;
    const u32 slot = call(rt, ctx, 0x08B3F098u,
                          {self + 0x8DCu, argument(ctx, 1), argument(ctx, 6), argument(ctx, 7)});
    if (slot == 0u) return;
    put8(rt, slot + 5u, 1u);
    const u32 now_low = call_virtual(rt, ctx, self, 0x8Cu, {self, 0u});
    const u32 now_high = given_high(ctx);

    const u32 sent_low = word(rt, message + 8u);
    const u32 sent_high = word(rt, message + 0xCu);
    const u64 elapsed = (static_cast<u64>(now_high) << 32 | now_low) - (static_cast<u64>(sent_high) << 32 | sent_low);

    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x30u), sent_low);
    put(rt, frame.at(0x34u), sent_high);
    put(rt, frame.at(0x38u), now_low);
    put(rt, frame.at(0x3Cu), now_high);
    put(rt, frame.at(0x40u), static_cast<u32>(elapsed));
    put(rt, frame.at(0x44u), static_cast<u32>(elapsed >> 32));
    put(rt, frame.at(0x48u), 1u);
    put(rt, frame.at(0x4Cu), 0u);
    call(rt, ctx, 0x08B40950u, {self, slot, 0x2713u, frame.at(0x28u), 0x28u, 1u});

    const u32 table = self + 0x454u;
    const u32 count = word(rt, table + 0x480u);
    u32 index = 0u;
    while (index != count && u8_at(rt, table + 0x400u + index) == 0u) ++index;
    if (index != count) {
        for (u32 node = word(rt, table + index * 4u); node != 0u; node = word(rt, node + 8u)) {
            const u32 item = word(rt, node);
            if (item == 0u || call(rt, ctx, 0x08B3E6E8u, {item}) == 0u) continue;
            const u32 field_8 = u8_at(rt, item + 8u);
            const u32 number = static_cast<u32>(s16_at(rt, item));
            const u32 field_28 = static_cast<u32>(s16_at(rt, item + 0x28u));
            const u32 group = static_cast<u32>(s16_at(rt, item + 0x16u));
            const u32 field_18 = word(rt, item + 0x18u);
            const u32 field_1C = word(rt, item + 0x1Cu);
            const u32 field_4 = word(rt, item + 4u);
            const u32 slot_id = u16_at(rt, slot);
            put(rt, frame.at(0u), slot_id);
            give(ctx, slot_id);
            call(rt, ctx, 0x08B42E74u, {self, number, field_28, group, field_18, field_1C, field_4, field_8});
        }
    }

    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x24u), 0u);
    put(rt, frame.at(0x20u), u16_at(rt, slot));
    put(rt, frame.at(0x18u), word(rt, slot + 0x38u));
    put(rt, frame.at(0x1Cu), word(rt, slot + 0x3Cu));
    const u32 key_low = word(rt, slot + 0x38u);
    const u32 key_high = word(rt, slot + 0x3Cu);
    give(ctx, key_low);
    call(rt, ctx, 0x08B42A90u, {self, 0x4E26u, frame.at(0x10u), 0x18u, 0u, 1u, key_low, key_high});
}

// Compares the clock of the member at +0xB0 with the stamp at +0x910; unless it is too recent (and argument 1's low byte is 0), stores the
// new stamp and calls 0x08B429D0 with a cleared 12-byte block.
void func_08B4485C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flags = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 member = word(rt, self + 0xB0u);
    const u32 now_low = call_virtual(rt, ctx, member, 0x1Cu, {member, flags});
    const u32 now_high = given_high(ctx);
    const u32 stamp_low = word(rt, self + 0x910u);
    const u32 stamp_high = word(rt, self + 0x914u);
    const u64 difference =
        (static_cast<u64>(now_high) << 32 | now_low) - (static_cast<u64>(stamp_high) << 32 | stamp_low);
    const u64 distance = static_cast<s64>(difference) < 0 ? 0u - difference : difference;
    const u32 distance_low = static_cast<u32>(distance);
    const s32 distance_high = signed_of(static_cast<u32>(distance >> 32));
    const bool forced = (flags & 0xFFu) != 0u;
    if (!forced && (distance_high < 0 || (distance_high == 0 && distance_low < 0xBB9u))) {
        const u32 state = word(rt, self + 0x930u);
        if (word(rt, state + 0x644u) == 0x64u) {
            give(ctx, state);
            return;
        }
        if (distance_high < 0 || distance_low < 0xC9u) {
            give(ctx, distance_low < 0xC9u ? 1u : 0u);
            return;
        }
    }
    put(rt, self + 0x910u, now_low);
    put(rt, self + 0x914u, now_high);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    call(rt, ctx, 0x08B429D0u, {self, 1u, frame.at(0u), 0xCu, 1u});
}

// With the flag at +0xAD set and a member at +0xB0: under the lock at +0x12C, records the clock (virtual +0x8C), runs the update
// calls and the member's virtual +0x10, and counts the pass at +0xC4.
void func_08B44B24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x12Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        if (u8_at(rt, self + 0xADu) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (word(rt, self + 0xB0u) == 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, guest::heap_lock, {lock});
        if (word(rt, self + 0xB0u) != 0u) {
            const u32 now_low = call_virtual(rt, ctx, self, 0x8Cu, {self, 0u});
            const u32 now_high = given_high(ctx);
            put(rt, self + 0x928u, now_low);
            put(rt, self + 0x92Cu, now_high);
            call(rt, ctx, 0x08B44948u, {self, 0u, now_low, now_high});
            call(rt, ctx, 0x08B43A38u, {self});
            if (call_virtual(rt, ctx, self, 0xBCu, {self}) != 0u) {
                call(rt, ctx, 0x08B43B3Cu, {self, 0u, word(rt, self + 0x928u), word(rt, self + 0x92Cu)});
            }
            const u32 member = word(rt, self + 0xB0u);
            call_virtual(rt, ctx, member, 0x10u, {member});
        }
        call(rt, ctx, 0x08B084F0u, {self});
        const u32 passes = word(rt, self + 0xC4u) + 1u;
        put(rt, self + 0xC4u, passes);
        give(ctx, passes);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Creates the voice described by the message (argument 3, size in argument 4), unless its sound already plays, inserts it in the
// ordered table at +0x454 and marks the sender's channel.
void func_08B452EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 descriptor = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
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
        if (word(rt, table + i * 4u) != 0u) {
            give(ctx, table + i * 4u);
            return;
        }
        break;
    }
    u32 stream = 0u;
    if (u8_at(rt, descriptor + 0xEu) != 0u && !(size < bank + 0x18u)) stream = descriptor + 0x18u;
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
        call(rt, ctx, 0x08B3E45Cu, {voice, voice_sound, 0u, stream, bank, format, byte_8, byte_9});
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

// Runs the object's virtual +0x14, clears the byte at +0x8C, runs virtual +0x4C (with the table as argument 1) and tail-calls virtual +0x18.
void func_08B46328(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 last_method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0x14u, {self});
        const u32 table = word(rt, self);
        put8(rt, self + 0x8Cu, 0u);
        call_pointer(rt, ctx, word(rt, table + 0x4Cu), {self, table});
        last_method = word(rt, word(rt, self) + 0x18u);
    }
    tail_call(ctx, last_method, {self});
}

} // namespace st_08B41F70
} // namespace gt::game

GT_DECOMP(0x08B41F70u, gt::game::st_08B41F70::func_08B41F70, gt::ReturnKind::Word);
GT_DECOMP(0x08B42060u, gt::game::st_08B41F70::func_08B42060, gt::ReturnKind::Word);
GT_DECOMP(0x08B42100u, gt::game::st_08B41F70::func_08B42100, gt::ReturnKind::Word);
GT_DECOMP(0x08B42204u, gt::game::st_08B41F70::func_08B42204, gt::ReturnKind::Word);
GT_DECOMP(0x08B4257Cu, gt::game::st_08B41F70::func_08B4257C, gt::ReturnKind::Word);
GT_DECOMP(0x08B42974u, gt::game::st_08B41F70::func_08B42974, gt::ReturnKind::Word);
GT_DECOMP(0x08B429D0u, gt::game::st_08B41F70::func_08B429D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B43FC8u, gt::game::st_08B41F70::func_08B43FC8, gt::ReturnKind::Word);
GT_DECOMP(0x08B4485Cu, gt::game::st_08B41F70::func_08B4485C, gt::ReturnKind::Word);
GT_DECOMP(0x08B44B24u, gt::game::st_08B41F70::func_08B44B24, gt::ReturnKind::Word);
GT_DECOMP(0x08B452ECu, gt::game::st_08B41F70::func_08B452EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B46328u, gt::game::st_08B41F70::func_08B46328, gt::ReturnKind::Word);
