// Structured rewrites of functions from 08ACBFF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACBFF0 {

using namespace gt::game::structured;

// Initialises the object self (a0): takes the global lock at 0x08D69170, reads the record through 0x08ACB910(self, frame),
// and on success sets frame+0x30 = 1 and calls 0x08ACBC78(self, frame). Returns 1, or 0 when the record is not ready.
void func_08ACBFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) != 0u) {
        call(rt, ctx, 0x08ACB910u, {self, frame.at(0u)});
        if (given(ctx) != 0u) {
            put(rt, frame.at(0x30u), 1u);
            call(rt, ctx, 0x08ACBC78u, {self, frame.at(0u)});
            give(ctx, 1u);
            return;
        }
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}) == 0u) give(ctx, 0u);
}

// Initialises the object self (a0): sets byte +0x305, clears +0x306 and +0x304, builds a record {0, 0x08ACE964, self, 0x800},
// gets an id from 0x08B2E314(3, 0) -> 0x08B2E134 and stores 0x08B1B92C(&record, &flags, id, 0) at self + 0x300.
void func_08ACCCB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put8(rt, self + 0x305u, 1u);
    put8(rt, self + 0x306u, 0u);
    put8(rt, self + 0x304u, 0u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0x800u);
    put(rt, frame.at(8u), 0x08ACE964u);
    put(rt, frame.at(0xCu), self);
    call(rt, ctx, 0x08B2E314u, {3u, 0u});
    const u32 id = call(rt, ctx, 0x08B2E134u, {given(ctx)});
    const u32 handle = call(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), id, 0u});
    put(rt, self + 0x300u, handle);
    give(ctx, handle);
}

// Per-slot update: the slot at base + 236 * index has a flag byte at +0x41D. When set, calls 0x08ACD4F0(base, slot + 0x334)
// and 0x08ACD404(base, slot + 0x334) and clears the flag. v0 = 236 * index when nothing is done, else the last call's v0.
void func_08ACD55C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = index * 236u;
    const u32 slot = base + offset;
    const u32 entry = slot + 0x334u;
    const u32 flag = u8_at(rt, slot + 0x41Du);
    give(ctx, offset);
    if (flag != 0u) {
        call(rt, ctx, 0x08ACD4F0u, {base, entry});
        call(rt, ctx, 0x08ACD404u, {base, entry});
        put8(rt, slot + 0x41Du, 0u);
    }
}

// Releases the pending pointer at self(a1) + 0xD0 (cleared first). When it was set: 0x08B344E0(self + 0x80), clears byte +0xD4,
// 0x08B3457C(self + 0x80) and tail-calls 0x08B1B99C(pointer).
void func_08ACD7F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    const u32 pending = word(rt, self + 0xD0u);
    put(rt, self + 0xD0u, 0u);
    if (pending == 0u) return;
    u32 released;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {self + 0x80u});
        put8(rt, self + 0xD4u, 0u);
        call(rt, ctx, 0x08B3457Cu, {self + 0x80u});
        released = pending;
    }
    tail_call(ctx, 0x08B1B99Cu, {released});
}

// a0 = base, a1 = index: the record at base + 240 * index has a byte at +0x4F5; when zero, returns 0. Otherwise runs
// 0x08ACD8B4(base, entry), 0x08B24278(word at record+0x4C8), 0x08ACDC00(base, entry), 0x08ACD7F4(base, entry) (entry =
// record + 0x420), clears the byte and returns the last call's v0.
void func_08ACDC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 record = base + index * 240u;
    const u32 entry = record + 0x420u;
    if (u8_at(rt, record + 0x4F5u) == 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ACD8B4u, {base, entry});
    call(rt, ctx, 0x08B24278u, {word(rt, record + 0x4C8u)});
    call(rt, ctx, 0x08ACDC00u, {base, entry});
    call(rt, ctx, 0x08ACD7F4u, {base, entry});
    put8(rt, record + 0x4F5u, 0u);
}

// Loops on the record at self(a0) + 0x164: locks it (0x08B344E0), reads flags +0x305 (enabled), +0x306 (stop), +0x304
// (zero flag), probes 0x08C7ADA8(self + 0x1C0) while enabled and not stopping, unlocks (0x08B3457C). When stop is set,
// tail-calls 0x08ACE768(self). Otherwise calls 0x08ACE7A8(self) if the probe answered >= 1 and the zero flag is clear,
// else 0x08B2E2B8(0x1388), and loops.
void func_08ACE898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = self + 0x164u;
    for (;;) {
        call(rt, ctx, 0x08B344E0u, {record});
        const u32 enabled = u8_at(rt, self + 0x305u);
        u32 stop = u8_at(rt, self + 0x306u);
        const u32 zero_flag = u8_at(rt, self + 0x304u);
        u32 idle = 1u;
        if (enabled == 0u) {
            stop = 1u;
        } else if (stop == 0u) {
            call(rt, ctx, 0x08C7ADA8u, {self + 0x1C0u});
            idle = given(ctx) < 1u ? 1u : 0u;
        }
        call(rt, ctx, 0x08B3457Cu, {record});
        if (stop != 0u) {
            tail_call(ctx, 0x08ACE768u, {self});
            return;
        }
        if (idle == 0u && zero_flag == 0u) {
            call(rt, ctx, 0x08ACE7A8u, {self});
        } else {
            call(rt, ctx, 0x08B2E2B8u, {0x1388u});
        }
    }
}

// Object self (a1): sets byte +0xD4, builds a record {0, 0x08ACDBF4, self, 0x2800}, gets an id via 0x08B2E314(3, 0) ->
// 0x08B2E134 and stores 0x08B1B92C(&record, &flags, id, 0) at self + 0xD0.
void func_08ACEA1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put8(rt, self + 0xD4u, 1u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0x2800u);
    put(rt, frame.at(8u), 0x08ACDBF4u);
    put(rt, frame.at(0xCu), self);
    call(rt, ctx, 0x08B2E314u, {3u, 0u});
    const u32 id = call(rt, ctx, 0x08B2E134u, {given(ctx)});
    const u32 handle = call(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), id, 0u});
    put(rt, self + 0xD0u, handle);
    give(ctx, handle);
}

// Constructor of the large record self (a0): stores vtable 0x08CD6B28 at word(self), sets up the sub-objects at +4, +0x18,
// +0x2C and +0x40, clears bytes +0x160 and +0x162, initialises the blocks from +0x164 on, links +0x244 = self + 0x240,
// zeroes +0x300..+0x330, sets +0x510 = 4, +0x514 = -1, +0x518 = 0, releases +4/+0x18/+0x2C (0x08B2EEB8), calls
// 0x08C7AD70() and clears word(self + 0x240). v0 = 0x08C7AD70's answer.
void func_08ACECFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD6B28u);
    call(rt, ctx, 0x08B2EE10u, {self + 4u, 2u, 0x300u});
    call(rt, ctx, 0x08B2EE10u, {self + 0x18u, 2u, 0x303u});
    call(rt, ctx, 0x08B2EDD4u, {self + 0x2Cu, 0x08CB49D4u});
    call(rt, ctx, 0x08B0CC04u, {self + 0x40u});
    put8(rt, self + 0x160u, 0u);
    put8(rt, self + 0x162u, 0u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x164u});
    put(rt, self + 0x244u, self + 0x240u);
    put(rt, self + 0x300u, 0u);
    put(rt, self + 0x30Cu, 0u);
    put(rt, self + 0x314u, 0u);
    put(rt, self + 0x31Cu, 0u);
    put(rt, self + 0x328u, 0u);
    put(rt, self + 0x32Cu, 0u);
    put(rt, self + 0x330u, 0u);
    call(rt, ctx, 0x08B28D34u, {self + 0x334u});
    call(rt, ctx, 0x08B28D34u, {self + 0x360u});
    call(rt, ctx, 0x08B28D34u, {self + 0x38Cu});
    call(rt, ctx, 0x08B28DCCu, {self + 0x3B8u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x420u});
    call(rt, ctx, 0x08B28D34u, {self + 0x448u});
    call(rt, ctx, 0x08B28D34u, {self + 0x474u});
    call(rt, ctx, 0x08B28DCCu, {self + 0x4A0u});
    put(rt, self + 0x510u, 4u);
    put(rt, self + 0x514u, 0xFFFFFFFFu);
    put(rt, self + 0x518u, 0u);
    call(rt, ctx, 0x08B2EEB8u, {self + 4u});
    call(rt, ctx, 0x08B2EEB8u, {self + 0x18u});
    call(rt, ctx, 0x08B2EEB8u, {self + 0x2Cu});
    const u32 result = call(rt, ctx, 0x08C7AD70u, {});
    put(rt, self + 0x240u, 0u);
    give(ctx, result);
}

// Object self (a0): 0x08AF4F24(self + 0xFC, word(self + 0xF8)), token = 0x08C7AA88(), 0x08C7AA50(0, 0x10), swaps the global
// word 0x08D00414 with 0x08B59A24(word(self + 0x18), old, 1), 0x08B1B1E4(self + 0xB8) then 0x08B1B198(self + 0xB8) whose
// 64-bit answer goes to +0xF0/+0xF4, flips +0xF8 and calls 0x08AF4F90(self + 0xFC, new flag). When virtual slot +8(self)
// answers nonzero calls 0x08B58E84(0). Then 0x08B2E314(6, 0) -> 0x08B2E0A4, 0x08AB978C(float(word +0xF0) * 1e-6f) and
// tail-calls 0x08C7AA50(0, token).
void func_08ACF390(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 token;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AF4F24u, {self + 0xFCu, word(rt, self + 0xF8u)});
        token = call(rt, ctx, 0x08C7AA88u, {});
        call(rt, ctx, 0x08C7AA50u, {0u, 0x10u});
        const u32 old = word(rt, 0x08D00414u);
        call(rt, ctx, 0x08B59A24u, {word(rt, self + 0x18u), old, 1u});
        put(rt, 0x08D00414u, given(ctx));
        call(rt, ctx, 0x08B1B1E4u, {self + 0xB8u});
        const u64 ticks = call_wide(rt, ctx, 0x08B1B198u, {self + 0xB8u});
        const u32 flag = word(rt, self + 0xF8u) ^ 1u;
        put(rt, self + 0xF0u, static_cast<u32>(ticks));
        put(rt, self + 0xF4u, static_cast<u32>(ticks >> 32));
        put(rt, self + 0xF8u, flag);
        call(rt, ctx, 0x08AF4F90u, {self + 0xFCu, flag});
        if (call_virtual(rt, ctx, self, 8u, {self}) != 0u) call(rt, ctx, 0x08B58E84u, {0u});
        call(rt, ctx, 0x08B2E314u, {6u, 0u});
        call(rt, ctx, 0x08B2E0A4u, {given(ctx)});
        const float scale = static_cast<float>(s32_at(rt, self + 0xF0u));
        call(rt, ctx, 0x08AB978Cu, {}, {psp_mul(scale, float_of(0x358637BDu))});
    }
    tail_call(ctx, 0x08C7AA50u, {0u, token});
}

// Fills the settings record self (a0): this[0] = -2, words +0x420/+0x424/+0x428 = 1, float +0x42C = 4.0f, bytes +0x10
// and +0xC = 1, word +8 = 0x20, bytes +4, +6, +0xD, +0xE, +0xF and words +0x414, +0x418, +0x41C, +0x430 = 0; formats the
// name at +0x11 via 0x08B2DE38(buf, 0x20) and 0x08B37640(self + 0x11, 0x08CB49E0, buf); copies the 5 bytes at 0x08CB4A00
// to self + 0x211. v0 = first four source bytes, v1 = the fifth.
void func_08AD04AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0xFFFFFFFEu);
    put(rt, self + 0x428u, 1u);
    put(rt, self + 0x420u, 1u);
    put(rt, self + 0x424u, 1u);
    put8(rt, self + 0x10u, 1u);
    put_float(rt, self + 0x42Cu, 4.0f);
    put8(rt, self + 0xCu, 1u);
    put(rt, self + 8u, 0x20u);
    put8(rt, self + 4u, 0u);
    put8(rt, self + 6u, 0u);
    put8(rt, self + 0xDu, 0u);
    put8(rt, self + 0xEu, 0u);
    put8(rt, self + 0xFu, 0u);
    put(rt, self + 0x414u, 0u);
    put(rt, self + 0x418u, 0u);
    put(rt, self + 0x41Cu, 0u);
    put(rt, self + 0x430u, 0u);
    call(rt, ctx, 0x08B2DE38u, {frame.at(0u), 0x20u});
    call(rt, ctx, 0x08B37640u, {self + 0x11u, 0x08CB49E0u, frame.at(0u)});
    const u32 first = unaligned_word(rt, 0x08CB4A00u);
    put_unaligned(rt, self + 0x211u, first);
    const u32 fifth = u8_at(rt, 0x08CB4A04u);
    put8(rt, self + 0x215u, fifth);
    give_pair(ctx, first, fifth);
}

// Resets the record self (a0), leaf: zeroes the 12-byte blocks at +0x40, +0x4C, +0x58, +0x64 except floats 1.0 at +0x54
// and +0x5C; word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
void func_08AD1098(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x70u, 0u);
    put_float(rt, self + 0x74u, 1.0f);
    put8(rt, self + 0x78u, 0u);
    put8(rt, self + 0x79u, 0u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put_float(rt, self + 0x54u, 1.0f);
    put(rt, self + 0x58u, 0u);
    put_float(rt, self + 0x5Cu, 1.0f);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, 0u);
    put(rt, self + 0x68u, 0u);
    put(rt, self + 0x6Cu, 0u);
    give(ctx, self + 0x40u);
    give_float(ctx, 1.0f);
}

// Same reset as 0x08AD1098 (self in a0): zeroes the blocks at +0x40, +0x4C, +0x58, +0x64 with floats 1.0 at +0x54 and
// +0x5C, word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
void func_08AD1168(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x70u, 0u);
    put_float(rt, self + 0x74u, 1.0f);
    put8(rt, self + 0x78u, 0u);
    put8(rt, self + 0x79u, 0u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put_float(rt, self + 0x54u, 1.0f);
    put(rt, self + 0x58u, 0u);
    put_float(rt, self + 0x5Cu, 1.0f);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, 0u);
    put(rt, self + 0x68u, 0u);
    put(rt, self + 0x6Cu, 0u);
    give(ctx, self + 0x40u);
    give_float(ctx, 1.0f);
}

} // namespace st_08ACBFF0
} // namespace gt::game

GT_DECOMP(0x08ACBFF0u, gt::game::st_08ACBFF0::func_08ACBFF0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACCCB4u, gt::game::st_08ACBFF0::func_08ACCCB4, gt::ReturnKind::Word);
GT_DECOMP(0x08ACD55Cu, gt::game::st_08ACBFF0::func_08ACD55C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACD7F4u, gt::game::st_08ACBFF0::func_08ACD7F4, gt::ReturnKind::Word);
GT_DECOMP(0x08ACDC90u, gt::game::st_08ACBFF0::func_08ACDC90, gt::ReturnKind::Word);
GT_DECOMP(0x08ACE898u, gt::game::st_08ACBFF0::func_08ACE898, gt::ReturnKind::Word);
GT_DECOMP(0x08ACEA1Cu, gt::game::st_08ACBFF0::func_08ACEA1C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACECFCu, gt::game::st_08ACBFF0::func_08ACECFC, gt::ReturnKind::Word);
GT_DECOMP(0x08ACF390u, gt::game::st_08ACBFF0::func_08ACF390, gt::ReturnKind::Word);
GT_DECOMP(0x08AD04ACu, gt::game::st_08ACBFF0::func_08AD04AC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1098u, gt::game::st_08ACBFF0::func_08AD1098, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1168u, gt::game::st_08ACBFF0::func_08AD1168, gt::ReturnKind::Word);
