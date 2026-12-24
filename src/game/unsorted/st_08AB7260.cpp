// Structured rewrites of functions from 08AB7260 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB7260 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text`; frees it on the last one (the empty string is kept).
static void release_string_r169(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

// Compares the string at self + 0x14 with the one 0x08AB7004 gives for self, and formats a message into `output`:
// 0x08CB428C with both strings when they differ, 0x08CB42A0 with one when they are equal.
void func_08AB7260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AB7004u, {frame.at(0xCu), self});
    const u32 current = word(rt, self + 0x14u);
    const u32 other = word(rt, frame.at(0xCu));
    const u32 current_length = word(rt, current - 0xCu);
    put(rt, frame.at(0x10u), current_length);
    const u32 other_length = word(rt, other - 0xCu);
    put(rt, frame.at(0x14u), other_length);
    const u32 shorter = other_length < current_length ? other_length : current_length;
    u32 difference = current_length - other_length;
    const u32 compared = call(rt, ctx, guest::memcmp, {current, other, shorter});
    if (compared != 0u) difference = compared;
    release_string_r169(rt, ctx, other, frame.at(2u));
    if (difference != 0u) {
        call(rt, ctx, 0x08AB6F7Cu, {frame.at(8u), self});
        const u32 value = word(rt, self + 0x14u);
        call(rt, ctx, 0x08A767ECu, {output, 0x08CB428Cu, word(rt, frame.at(8u)), value});
        release_string_r169(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    } else {
        call(rt, ctx, 0x08AB6F7Cu, {frame.at(4u), self});
        call(rt, ctx, 0x08A767ECu, {output, 0x08CB42A0u, word(rt, frame.at(4u))});
        release_string_r169(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    }
}

// (record, object): when object is non-null and its +0xA8 is zero, resets the record's byte +0xC, copies object's +0xC8
// and +0xB8 into record+4/+8, calls 0x08ABB984(record, 0) and sets byte +0xD (v0 = 1); then tail-calls the handler at
// record+0x1C with the word at record+0x20 and object.
void func_08AB91D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            const u32 busy = word(rt, object + 0xA8u);
            give(ctx, busy);
            if (busy == 0u) {
                const u32 first = word(rt, object + 0xC8u);
                const u32 second = word(rt, object + 0xB8u);
                put8(rt, record + 0xCu, 0u);
                put(rt, record + 4u, first);
                put(rt, record + 8u, second);
                call(rt, ctx, 0x08ABB984u, {record, 0u});
                put8(rt, record + 0xDu, 1u);
                give(ctx, 1u);
            }
        }
    }
    const u32 handler = word(rt, record + 0x1Cu);
    if (handler != 0u) tail_call(ctx, handler, {word(rt, record + 0x20u), object});
}

// (container): drains the container's work list (node at +0x44, lock at +0x14) while byte +0x4C is set: takes a node off
// (clearing +0x48 when empty), runs its virtual +0x38 hook, 0x08ABA914(node) and the node's +0x14 callback with its
// +0x18 link; returns 0 once the flag is clear.
void func_08ABAC94(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = container + 0x14u;
    while (u8_at(rt, container + 0x4Cu) != 0u) {
        call(rt, ctx, 0x08B28C44u, {base});
        for (;;) {
            call(rt, ctx, 0x08B34888u, {base});
            const u32 node = word(rt, container + 0x44u);
            if (node != 0u) {
                const u32 next = word(rt, node + 4u);
                put(rt, container + 0x44u, next);
                if (next == 0u) put(rt, container + 0x48u, 0u);
            }
            call(rt, ctx, 0x08B34B24u, {base});
            if (node == 0u) break;
            const u32 map = word(rt, node + 8u);
            const u32 holder = word(rt, map);
            call_virtual(rt, ctx, holder, 0x38u, {holder, map});
            call(rt, ctx, 0x08B34888u, {base});
            const u32 callback = word(rt, node + 0x14u);
            const u32 link = word(rt, node + 0x18u);
            call(rt, ctx, 0x08ABA914u, {node});
            call(rt, ctx, 0x08B34B24u, {base});
            if (callback != 0u) call_pointer(rt, ctx, callback, {link});
        }
    }
    give(ctx, 0u);  // the cleared running byte
}

// Runs the deferred work of the list at self (a0) + 0x20: clears a 0x20-byte scratch matrix, sets up a scratch object
// at sp+8 (0x08C3C4E0), then while the list has a pending entry copies it through the lock into the matrix, drops it
// from the list and processes the scratch object; then drains the deferred callbacks stored at sp+0 and returns
// 0x08C3C518(scratch).
void func_08ABD44C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 matrix = frame.at(0x24u);
    for (u32 i = 0u; i < 0x20u; i += 4u) put(rt, matrix + i, 0u);
    const u32 scratch = frame.at(8u);
    call(rt, ctx, 0x08C3C4E0u, {scratch, matrix, 4u});
    const u32 list = self + 0x20u;
    if (word(rt, list + 0xCu) != 0u) {
        const u32 lock = self + 0x3Cu;
        do {
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            call(rt, ctx, 0x08B344E0u, {lock});
            const u32 first = word(rt, list + 0x10u);
            const u32 left = word(rt, list + 8u);
            const u32 right = word(rt, list + 0x14u);
            call(rt, ctx, 0x08B79A88u, {frame.at(0u), left * right + first, right});
            call(rt, ctx, 0x08B24A60u, {list, 1u});
            call(rt, ctx, 0x08B3457Cu, {lock});
            const u32 low = word(rt, frame.at(0x18u));
            const u32 high = word(rt, frame.at(0x1Cu));
            const u32 value = word(rt, frame.at(0xCu));
            call(rt, ctx, 0x08B79A88u, {value * high + low, frame.at(0u), high});
            call(rt, ctx, 0x08B24A8Cu, {scratch, 1u});
        } while (word(rt, list + 0xCu) != 0u);
    }
    while (word(rt, frame.at(0x14u)) != 0u) {
        const u32 low = word(rt, frame.at(0x18u));
        const u32 high = word(rt, frame.at(0x1Cu));
        const u32 value = word(rt, frame.at(0x10u));
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        call(rt, ctx, 0x08B79A88u, {frame.at(0u), value * high + low, high});
        call(rt, ctx, 0x08B24A60u, {scratch, 1u});
        const u32 callback = word(rt, frame.at(0u));
        if (callback != 0u) call_pointer(rt, ctx, callback, {word(rt, frame.at(4u))});
    }
    call(rt, ctx, 0x08C3C518u, {scratch});
}

// Advances the cursor at self+0xC98 from the count 0x08AC38AC(self+0x9DC) gives. Count <= 0: cursor = -1, returns 0.
// Otherwise the cursor becomes (old + 1) mod count (0 while the old one is negative) when +0xCA8 is clear, or the
// result of 0x08AC30B4(self, 0) (refreshing +0xC9C on change) when it is set. Returns 1.
void func_08AC391C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x08AC38ACu, {self + 0x9DCu}));
    if (count <= 0) {
        put(rt, self + 0xC98u, 0xFFFFFFFFu);
        give(ctx, 0u);
        return;
    }
    u32 cursor = 0u;
    if (u8_at(rt, self + 0xCA8u) == 0u) {
        const s32 previous = s32_at(rt, self + 0xC98u);
        if (previous >= 0) cursor = static_cast<u32>(signed_of(static_cast<u32>(previous) + 1u) % count);
    } else {
        const u32 known = word(rt, self + 0xC9Cu);
        if (known != static_cast<u32>(count)) {
            put(rt, self + 0xC9Cu, static_cast<u32>(count));
            put(rt, self + 0xCA0u, 0u);
            put(rt, self + 0xCA4u, 0u);
        }
        give(ctx, known);  // 0x08AC30B4 may hand v0 back untouched
        cursor = call(rt, ctx, 0x08AC30B4u, {self, 0u});
    }
    put(rt, self + 0xC98u, cursor);
    give(ctx, 1u);
}

// Decoder loop of an audio stream (a0 = the player) while its running byte +0x567 is set: it takes samples from the ring at
// +0x5BC (or clears a requested count) and copies them into 0x400-frame output blocks, ending each full or cut-short block.
void func_08AC7A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ring = self + 0x5BCu;
    const u32 samples = self + 0x20680u;
    const u32 lock = self + 0x8u;
    const u32 state = self + 0x578u;
    GuestFrame frame(ctx, 0x40u);
    const u32 remaining_slot = frame.at(0x4u);
    const u32 channels = word(rt, ring + 0x30u);
    u32 out = 0u;
    u32 filled = 0u;
    while (u8_at(rt, self + 0x567u) != 0u) {
        const s32 request = s32_at(rt, self + 0x5A4u);
        put(rt, remaining_slot, 0u);
        if (request > 0) {
            const u32 chunk = request < 0x801 ? static_cast<u32>(request) : 0x800u;
            put(rt, frame.at(0u), 0x800u);
            put(rt, self + 0x5A4u, static_cast<u32>(request) - chunk);
            put(rt, remaining_slot, chunk);
            call(rt, ctx, guest::memset, {samples, 0u, chunk * 4u});
        } else {
            const u32 status = call(rt, ctx, 0x08AC7548u, {ring, samples, remaining_slot});
            if (status != 0u) {
                if (status == 2u) return;
                call(rt, ctx, 0x08B2E2B8u, {0x2710u});
                if (call(rt, ctx, 0x08AC7508u, {ring}) != 0u) return;
                continue;
            }
        }
        u32 total = 0u;
        while (word(rt, remaining_slot) != 0u) {
            if (out == 0u) {
                for (;;) {
                    call(rt, ctx, 0x08B34888u, {lock});
                    if (word(rt, state + 0x18u) == word(rt, state + 0xCu)) {
                        put8(rt, self + 0x594u, 1u);
                        call(rt, ctx, 0x08B34B2Cu, {lock});
                    }
                    out = word(rt, state + 0x10u) + word(rt, state + 0x4u) * word(rt, state + 0x14u);
                    call(rt, ctx, 0x08B34B24u, {lock});
                    if (u8_at(rt, self + 0x567u) == 0u || out != 0u) break;
                }
                if (u8_at(rt, self + 0x567u) == 0u) break;
            }
            const u32 remaining = word(rt, remaining_slot);
            const u32 room = 0x400u - filled;
            put(rt, frame.at(0x8u), room);
            const u32 count = room < remaining ? room : remaining;
            call(rt, ctx, guest::memcpy, {out + filled * channels * 2u, samples + channels * total * 2u, channels * count * 2u});
            const u32 left = word(rt, remaining_slot) - count;
            filled += count;
            total += count;
            put(rt, remaining_slot, left);
            if (filled < 0x400u) {
                if (call(rt, ctx, 0x08AC7508u, {ring}) == 0u) continue;
                call(rt, ctx, guest::memset, {out + channels * filled * 2u, 0u, channels * (0x400u - filled) * 2u});
            }
            call(rt, ctx, 0x08B34888u, {lock});
            call(rt, ctx, 0x08B24A8Cu, {state, 1u});
            call(rt, ctx, 0x08B34B24u, {lock});
            out = 0u;
            filled = 0u;
        }
        if (call(rt, ctx, 0x08AC7508u, {ring}) != 0u) return;
    }
    give(ctx, 0u);  // the running byte
}

} // namespace st_08AB7260
} // namespace gt::game

GT_DECOMP(0x08AB7260u, gt::game::st_08AB7260::func_08AB7260, gt::ReturnKind::Word);
GT_DECOMP(0x08AB91D8u, gt::game::st_08AB7260::func_08AB91D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABAC94u, gt::game::st_08AB7260::func_08ABAC94, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD44Cu, gt::game::st_08AB7260::func_08ABD44C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC391Cu, gt::game::st_08AB7260::func_08AC391C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7A98u, gt::game::st_08AB7260::func_08AC7A98, gt::ReturnKind::Word);
