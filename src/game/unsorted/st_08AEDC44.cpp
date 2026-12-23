// Structured rewrites of functions from 08AEDC44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEDC44 {

using namespace gt::game::structured;

// Calls 0x08AEDA20(0x08C92370) and, when it returns an object, stores the low byte of a1 into its byte at +0x3B.
void func_08AEDC44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08AEDA20u, {self, 0x08C92370u});
    if (object != 0u) put8(rt, object + 0x3Bu, value);
}

// Takes the 0x08D41AD0 lock, scans the word table at +0x500 for `target` (count at +0x510), releases the lock; with a
// non-zero `wait` it signals 0x08C7AA10(+0x4FC, 1 << target) and starts over while the target is found or held at +0x514.
// Returns 1 when found (or held at +0x514), else 0.
void func_08AEEFD4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D41AD0u;
    const u32 target = argument(ctx, 0);
    const bool wait = argument(ctx, 1) != 0u;
    GuestFrame frame(ctx, 0x30u);
    u32 found = 0u;
    for (;;) {
        call(rt, ctx, 0x08C7AA20u, {word(rt, kState + 0x4F8u), 1u, 0u});
        found = 0u;
        const s32 limit = signed_of(word(rt, kState + 0x510u));
        if (limit > 0) {
            const u32 base = word(rt, kState + 0x50Cu);
            const u32 table = word(rt, kState + 0x500u);
            const s32 divisor = signed_of(word(rt, kState + 0x504u));
            u32 index = 0u;
            for (;;) {
                const s32 position = signed_of(base + index);
                const u32 slot = table + static_cast<u32>(remainder(position, divisor)) * 32u;
                index += 1u;
                if (word(rt, slot) == target) {
                    found = 1u;
                    break;
                }
                if (signed_of(index) >= limit) break;
            }
        }
        const u32 answer = word(rt, kState + 0x514u) == target ? 1u : found;
        call(rt, ctx, 0x08C7AA08u, {word(rt, kState + 0x4F8u), 1u});
        if (answer == 0u || !wait) {
            give(ctx, answer);
            return;
        }
        call(rt, ctx, 0x08C7AA10u, {word(rt, kState + 0x4FCu), 1u << (target & 31u), 0x20u, 0u, 0u});
    }
}

// Calls 0x08AF07C8(index, value) for every entry of the 0x08D41AD0 table (count at +0x544); v0 = 0x08D41AD0 when empty,
// else the result of the last count test.
void func_08AF0910(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kTable = 0x08D41AD0u;
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, kTable);
    const s32 count = signed_of(word(rt, kTable + 0x544u));
    if (count <= 0) return;
    u32 index = 0u;
    u32 more;
    do {
        call(rt, ctx, 0x08AF07C8u, {index, value});
        const u32 limit = word(rt, kTable + 0x544u);
        index += 1u;
        more = signed_of(index) < signed_of(limit) ? 1u : 0u;
    } while (more != 0u);
    give(ctx, more);
}

// Once per object (byte flag at +0x310 set on entry; a set flag returns it in v0): runs the vtable +0xC of the handler at
// +0x2B0 (or 0x08B56790 with 6) and 0x08B4E734 / 0x08B507B8 on the block at +0x2C0, then stores the negated floats
// +0x20..+0x28 of the block into +0x300..+0x308 and clears +0x30C.
void func_08AF1378(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 flag = u8_at(rt, self + 0x310u);
    give(ctx, flag);
    if (flag != 0u) return;
    put8(rt, self + 0x310u, 1u);
    const u32 block = self + 0x2C0u;
    const u32 object = word(rt, self + 0x2B0u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0u), object, 0u, 1u});
        call(rt, ctx, 0x08B4E734u, {block, frame.at(0u)});
        call(rt, ctx, 0x08B507B8u, {block, frame.at(0u), 0u, 1u});
    } else {
        call(rt, ctx, 0x08B56790u, {6u, block, 0u, 1u});
    }
    put_float(rt, self + 0x300u, -float_at(rt, block + 0x20u));
    put_float(rt, self + 0x304u, -float_at(rt, block + 0x24u));
    put(rt, self + 0x30Cu, 0u);
    put_float(rt, self + 0x308u, -float_at(rt, block + 0x28u));
}

// Appends a 20-byte record to the pool this[1] (+0x18, index at +0x298): holder[0], the counted pointer holder[4] (old one
// released), mask, value, bytes flag_a and flag_b; then asks holder[0]->vtable[0xC]() three times and ORs mask into the
// pool's +0x29C/+0x2A0/+0x2A4/+0x2A8 depending on the answers (always, <=0, <2, <3). v0 = updated +0x2A8 or the last test.
void func_08AF188C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), holder = argument(ctx, 1), mask = argument(ctx, 2), value = argument(ctx, 3);
    const u32 flag_a = argument(ctx, 4) & 0xFFu, flag_b = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 pool = word(rt, self + 4u);
    const u32 index = word(rt, pool + 0x298u);
    put(rt, pool + 0x298u, index + 1u);
    const u32 record = pool + 0x18u + index * 20u;
    const u32 object = word(rt, holder);
    const u32 shared = word(rt, holder + 4u);
    retain_block(rt, ctx, shared);
    retain_block(rt, ctx, shared);
    put(rt, record, object);
    const u32 slot = record + 4u;
    if (shared != word(rt, slot)) {
        if (shared != 0u) count_up(rt, ctx, shared + 4u);
        release_block(rt, ctx, word(rt, slot));
        put(rt, slot, shared);
    }
    put8(rt, record + 0x11u, flag_b);
    put8(rt, record + 0x10u, flag_a);
    put(rt, record + 0xCu, value);
    put(rt, record + 8u, mask);
    if (shared != 0u) {
        release_block(rt, ctx, shared);
        release_block(rt, ctx, shared);
    }
    const u32 pool_now = word(rt, self + 4u);
    put(rt, pool_now + 0x29Cu, mask | word(rt, pool_now + 0x29Cu));
    const u32 first_target = word(rt, holder);
    const s32 first_answer = signed_of(call_virtual(rt, ctx, first_target, 0xCu, {first_target}));
    if (first_answer <= 0) {
        const u32 table = word(rt, self + 4u);
        put(rt, table + 0x2A0u, mask | word(rt, table + 0x2A0u));
    }
    const u32 second_target = word(rt, holder);
    const s32 second_answer = signed_of(call_virtual(rt, ctx, second_target, 0xCu, {second_target}));
    give(ctx, second_answer < 2 ? 1u : 0u);
    if (second_answer < 2) {
        const u32 table = word(rt, self + 4u);
        put(rt, table + 0x2A4u, mask | word(rt, table + 0x2A4u));
    }
    const u32 third_target = word(rt, holder);
    const s32 third_answer = signed_of(call_virtual(rt, ctx, third_target, 0xCu, {third_target}));
    give(ctx, third_answer < 3 ? 1u : 0u);
    if (third_answer < 3) {
        const u32 table = word(rt, self + 4u);
        const u32 updated = mask | word(rt, table + 0x2A8u);
        put(rt, table + 0x2A8u, updated);
        give(ctx, updated);
    }
}

// Switches the graphics state around a draw: fills a 0x40-byte frame block, scales its +0x38 float by this[0x20], hands it
// back, draws through 0x08AF22A4(this, a1) between state toggles and calls 0x08B58218(4) when byte this[0x24] is set.
void func_08AF219C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), a1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B567F4u, {frame.at(0u)});
    const float scale = float_at(rt, self + 0x20u);
    put_float(rt, frame.at(0x38u), psp_mul(float_at(rt, frame.at(0x38u)), scale));
    call(rt, ctx, 0x08B568DCu, {frame.at(0u)});
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08AF22A4u, {self, a1});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B56940u);
    call(rt, ctx, 0x08B56A00u, {0u});
    give(ctx, u8_at(rt, self + 0x24u));
    if (given(ctx) != 0u) call(rt, ctx, 0x08B58218u, {4u});
}

// Calls vtable[0x10](object, a1, a2) on every object pointer in the list [self+4, self+8).
void func_08AF2500(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 end = word(rt, self + 8u);
    for (u32 cursor = word(rt, self + 4u); cursor != end; cursor += 4u) {
        const u32 object = word(rt, cursor);
        call_virtual(rt, ctx, object, 0x10u, {object, arg1, arg2});
    }
}

// Calls vtable[0xC](object, a1, a2) on every object pointer in the list [self+4, self+8).
void func_08AF25D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 end = word(rt, self + 8u);
    for (u32 cursor = word(rt, self + 4u); cursor != end; cursor += 4u) {
        const u32 object = word(rt, cursor);
        call_virtual(rt, ctx, object, 0xCu, {object, arg1, arg2});
    }
}

// Stores a1 into a0, gets a 16-byte record from 0x08AF296C(a1) and tail-calls 0x08BD3210(record, record[0], record[4]).
void func_08AF2B70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, value);
        const u32 record = call(rt, ctx, 0x08AF296Cu, {value});
        const u32 first = word(rt, record), second = word(rt, record + 4u);
        tail_call(ctx, 0x08BD3210u, {record, first, second});
    }
}

// Allocates a 0xA8-byte record with 0x08B62344 and fills it with a, b, 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50,
// +0x58, +0x5C, bytes 1 at +0x4C, +0x54, +0x55 and zero elsewhere; out[0] = record. The guarded static at 0x08D77280 is
// acquired once (0x08B6441C / 0x08B64494, setting 0x08D77288 = 0x08CD7138); out[4] = 0x08D77288.
void func_08AF2ECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    constexpr u32 kGuard = 0x08D77280u, kInstance = 0x08D77288u;
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08B62344u, {0xA8u});
    put(rt, record + 0x40u + 8u, 0u);
    put(rt, record + 0x40u + 4u, 0u);
    put(rt, record, first);
    put(rt, record + 4u, second);
    put_float(rt, record + 0x18u, 0.5f);
    put_float(rt, record + 0x60u, 2000.0f);
    put8(rt, record + 0x54u, 1u);
    put_float(rt, record + 0x50u, 1.0f);
    put(rt, record + 0x40u, 0u);
    for (const u32 offset : {8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u, 0x34u}) put(rt, record + offset, 0u);
    put8(rt, record + 0x55u, 1u);
    put_float(rt, record + 0x58u, 1.0f);
    put_float(rt, record + 0x5Cu, 1.0f);
    put(rt, record + 0x38u, 0u);
    put(rt, record + 0x3Cu, 0u);
    put8(rt, record + 0x4Cu, 1u);
    put(rt, record + 0xA4u, 0u);
    put(rt, record + 0x28u, 0u);
    put(rt, record + 0x2Cu, 0u);
    put(rt, record + 0x30u, 0u);
    put(rt, out, record);
    give(ctx, static_cast<u32>(s8_at(rt, kGuard)));
    if (given(ctx) == 0u) {
        const u32 acquired = call(rt, ctx, 0x08B6441Cu, {kGuard});
        if (acquired != 0u) {
            put(rt, kInstance, 0x08CD7138u);
            call(rt, ctx, 0x08B64494u, {kGuard});
        }
    }
    put(rt, out + 4u, kInstance);
}

// Lets the handler at object[4] (or object[8]) fill a frame block through its vtable +0xC, lowers the frame's +0x30
// float by object[0xC] and passes the block to 0x08B4E734(self, block); with no handler 0x08AF4088(self, object) runs.
// v0 = self.
void func_08AF3000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    u32 handler = word(rt, object + 4u);
    if (handler == 0u) handler = word(rt, object + 8u);
    if (handler == 0u) {
        call(rt, ctx, 0x08AF4088u, {self, object});
    } else {
        call_virtual(rt, ctx, handler, 0xCu, {frame.at(0u), handler});
        const float lowered = float_at(rt, frame.at(0x30u)) - float_at(rt, object + 0xCu);
        put_float(rt, frame.at(0x30u), lowered);
        call(rt, ctx, 0x08B4E734u, {self, frame.at(0u)});
    }
    give(ctx, self);
}

// Calls 0x08AF43B4(this) and 0x08AF43D0(this, a2), then tail-calls 0x08AF43EC(this, a3).
void func_08AF4408(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), a2 = argument(ctx, 2), a3 = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AF43B4u, {self});
        call(rt, ctx, 0x08AF43D0u, {self, a2});
        tail_call(ctx, 0x08AF43ECu, {self, a3});
    }
}

} // namespace st_08AEDC44
} // namespace gt::game

GT_DECOMP(0x08AEDC44u, gt::game::st_08AEDC44::func_08AEDC44, gt::ReturnKind::Word);
GT_DECOMP(0x08AEEFD4u, gt::game::st_08AEDC44::func_08AEEFD4, gt::ReturnKind::Word);
GT_DECOMP(0x08AF0910u, gt::game::st_08AEDC44::func_08AF0910, gt::ReturnKind::Word);
GT_DECOMP(0x08AF1378u, gt::game::st_08AEDC44::func_08AF1378, gt::ReturnKind::Word);
GT_DECOMP(0x08AF188Cu, gt::game::st_08AEDC44::func_08AF188C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF219Cu, gt::game::st_08AEDC44::func_08AF219C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2500u, gt::game::st_08AEDC44::func_08AF2500, gt::ReturnKind::Word);
GT_DECOMP(0x08AF25D0u, gt::game::st_08AEDC44::func_08AF25D0, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2B70u, gt::game::st_08AEDC44::func_08AF2B70, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2ECCu, gt::game::st_08AEDC44::func_08AF2ECC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF3000u, gt::game::st_08AEDC44::func_08AF3000, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4408u, gt::game::st_08AEDC44::func_08AF4408, gt::ReturnKind::Word);
