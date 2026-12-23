// Structured rewrites of functions from 08AB6414 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB6414 {

using namespace gt::game::structured;

// (destination, source, mode, object): mode 0 copies the text at +0x24 of the source holder's value into `destination`;
// mode 1 stores the result of the object's virtual +0x3C into that +0x24. Any other mode returns 1.
void func_08AB6414(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 holder = frame.at(4u);
        const u32 text = frame.at(8u);
        call(rt, ctx, 0x08AB61DCu, {holder, source});
        const u32 held = word(rt, holder);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB4034u});
        const u32 value = word(rt, held + 0x24u);
        call(rt, ctx, guest::new_integer_object, {text, value});
        if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
        call(rt, ctx, guest::holder_destroy, {text});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08AB61DCu, {holder, source});
    const u32 held = word(rt, holder);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB4034u});
    const u32 inner = word(rt, object);
    if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3FF8u});
    const u32 result = call_virtual(rt, ctx, inner, 0x3Cu, {inner});
    put(rt, held + 0x24u, result);
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Decoder loop of an audio stream (a0 = the player) while its running byte +0x567 is set: it takes samples from the ring at
// +0x5BC (or clears a requested count) and copies them into 0x400-frame output blocks, ending each full or cut-short block.
void func_08AC7A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ring = self + 0x5BCu;
    const u32 samples = self + 0x20680u;
    const u32 lock = self + 0x8u;
    const u32 queue = self + 0x578u;
    GuestFrame frame(ctx, 0x40u);
    const u32 remaining_slot = frame.at(4u);
    const u32 channels = word(rt, ring + 0x30u);
    u32 out = 0u;
    u32 filled = 0u;
    while (u8_at(rt, self + 0x567u) != 0u) {
        const s32 request = s32_at(rt, self + 0x5A4u);
        put(rt, remaining_slot, 0u);
        u32 status = 0u;
        if (request > 0) {
            const u32 chunk = request < 0x801 ? static_cast<u32>(request) : 0x800u;
            put(rt, self + 0x5A4u, static_cast<u32>(request) - chunk);
            put(rt, remaining_slot, chunk);
            call(rt, ctx, guest::memset, {samples, 0u, chunk * 4u});
        } else {
            status = call(rt, ctx, 0x08AC7548u, {ring, samples, remaining_slot});
        }
        if (status == 2u) return;
        if (status != 0u) {
            call(rt, ctx, 0x08B2E2B8u, {0x2710u});
        } else {
            u32 total = 0u;
            while (word(rt, remaining_slot) != 0u) {
                if (out == 0u) {
                    do {
                        call(rt, ctx, 0x08B34888u, {lock});
                        if (word(rt, queue + 0x18u) == word(rt, queue + 0xCu)) {
                            put8(rt, self + 0x594u, 1u);
                            call(rt, ctx, 0x08B34B2Cu, {lock});
                        }
                        out = word(rt, queue + 0x10u) + word(rt, queue + 0x4u) * word(rt, queue + 0x14u);
                        call(rt, ctx, 0x08B34B24u, {lock});
                    } while (u8_at(rt, self + 0x567u) != 0u && out == 0u);
                    if (u8_at(rt, self + 0x567u) == 0u) break;
                }
                const u32 remaining = word(rt, remaining_slot);
                const u32 room = 0x400u - filled;
                const u32 count = room < remaining ? room : remaining;
                call(rt, ctx, guest::memcpy, {out + filled * channels * 2u, samples + channels * total * 2u, channels * count * 2u});
                const u32 left = word(rt, remaining_slot) - count;
                filled += count;
                total += count;
                put(rt, remaining_slot, left);
                if (filled < 0x400u) {
                    if (call(rt, ctx, 0x08AC7508u, {ring}) == 0u) continue;
                    if (filled != 0x400u) {
                        call(rt, ctx, guest::memset, {out + channels * filled * 2u, 0u, channels * (0x400u - filled) * 2u});
                    }
                }
                call(rt, ctx, 0x08B34888u, {lock});
                call(rt, ctx, 0x08B24A8Cu, {queue, 1u});
                call(rt, ctx, 0x08B34B24u, {lock});
                out = 0u;
                filled = 0u;
            }
        }
        if (call(rt, ctx, 0x08AC7508u, {ring}) != 0u) return;
    }
    give(ctx, 0u);  // the running byte
}

// (voice, value, mode, index, time, field_14, to_group): builds the message {0xC, value, table[mode], index or table[index],
// scaled time, field_14} and sends it to the group or to the voice's channel. A negative table[mode] does nothing.
void func_08AE4688(Runtime &rt, AllegrexContext &ctx) {
    const u32 voice = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 time = argument(ctx, 4);
    const u32 field_14 = argument(ctx, 5);
    const u32 to_group = argument(ctx, 6);
    GuestFrame frame(ctx, 0x50u);
    const u32 table = 0x08CDFCC4u;
    const s32 selected = s32_at(rt, table + mode * 4u);
    if (selected < 0) {
        give(ctx, mode == 0x18u ? 1u : 0u);
        return;
    }
    const float weight = float_at(rt, 0x08CB612Cu);
    u32 other = index;
    if (mode == 0x10u || mode == 0x18u || mode == 0x20u || mode == 0x28u) other = word(rt, table + index * 4u);
    const u32 message = frame.at(0u);
    put(rt, message, 0xCu);
    put(rt, message + 4u, value);
    put(rt, message + 8u, static_cast<u32>(selected));
    put(rt, message + 0xCu, other);
    const u32 scaled = call(rt, ctx, 0x08AE4120u, {voice, time}, {weight});
    put(rt, message + 0x10u, scaled);
    put(rt, message + 0x14u, field_14);
    if (to_group != 0u) {
        call(rt, ctx, 0x08AE4568u, {voice, message});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, voice + 0x1Au)), message});
    }
}

// Chains two pointers to member function of a0: the one at +0x14/+0x18 is called on a1, and its result is the object of the
// one at +0x1C/+0x20, which is tail called. Each pair is (function or vtable offset, adjustment * 2 + is_virtual).
void func_08B8CE80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    u32 object;
    u32 result;
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        const s32 packed = s32_at(rt, self + 0x18u);
        const u32 function = word(rt, self + 0x14u);
        const u32 first_object = base + static_cast<u32>(packed >> 1);
        u32 first = function;
        give(ctx, 0u);
        if ((packed & 1) != 0) {
            const u32 entry = word(rt, first_object) + function;
            give(ctx, entry);
            first = word(rt, entry);
        }
        result = call(rt, ctx, first, {first_object, base, function, first});
        const s32 next_packed = s32_at(rt, self + 0x20u);
        object = result + static_cast<u32>(next_packed >> 1);
        if ((next_packed & 1) != 0) {
            const u32 offset = word(rt, self + 0x1Cu);
            target = word(rt, word(rt, object) + offset);
        } else {
            target = word(rt, self + 0x1Cu);
        }
        give(ctx, target);
    }
    tail_call(ctx, target, {object, result});
}

// (self, node, wanted, offset): searches the tree under `node` (children at +4, their offsets at +8) for `wanted`. Returns the
// offset summed along the path plus self's virtual +0xC, or 0 when it is not there.
void func_08B93430(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 wanted = argument(ctx, 2);
    const u32 offset = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (node == wanted) {
        const u32 result = call_virtual(rt, ctx, self, 0xCu, {self, node, wanted, offset});
        give(ctx, result + offset);
        return;
    }
    u32 child = word(rt, node + 4u);
    if (child != 0u) {
        for (u32 child_offset = word(rt, node + 8u); word(rt, child) != 0u; child += 4u, child_offset += 4u) {
            if (call(rt, ctx, 0x08B93430u, {self, word(rt, child), wanted, word(rt, child_offset) + offset}) != 0u) return;
        }
    }
    give(ctx, 0u);
}

// Destructor (a0 = object): stores the vtable and releases the shared-pointer blocks at +0x28, +0x20, +0x14 and +0xC.
// The last block's destroy call (virtual +0xC) is the function's tail call.
void func_08B99ED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 block;
    u32 destroy;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CC2F78u);
        put(rt, object, 0x08CC2F78u);
        release_block(rt, ctx, word(rt, object + 0x28u));
        release_block(rt, ctx, word(rt, object + 0x20u));
        release_block(rt, ctx, word(rt, object + 0x14u));
        block = word(rt, object + 0xCu);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 vtable = word(rt, block);
        destroy = word(rt, vtable + 0xCu);
        give(ctx, vtable);
    }
    tail_call(ctx, destroy, {block});
}

} // namespace st_08AB6414
} // namespace gt::game

GT_DECOMP(0x08AB6414u, gt::game::st_08AB6414::func_08AB6414, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7A98u, gt::game::st_08AB6414::func_08AC7A98, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4688u, gt::game::st_08AB6414::func_08AE4688, gt::ReturnKind::Word);
GT_DECOMP(0x08B8CE80u, gt::game::st_08AB6414::func_08B8CE80, gt::ReturnKind::Word);
GT_DECOMP(0x08B93430u, gt::game::st_08AB6414::func_08B93430, gt::ReturnKind::Word);
GT_DECOMP(0x08B99ED0u, gt::game::st_08AB6414::func_08B99ED0, gt::ReturnKind::Word);
