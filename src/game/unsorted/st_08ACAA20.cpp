// Structured rewrites of functions from 08ACAA20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACAA20 {

using namespace gt::game::structured;

// Scans the directory `path` (a1) and copies up to `limit` (a3) matching file entries (name, then the size word) into 0x44-byte
// records (a2); the number copied goes to *count_out (t0) at the end of the listing. Stops after 0x80 matches.
void func_08ACAA20(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 1);
    const u32 records = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    const u32 count_out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x190u);
    if (path == 0u || (records != 0u && limit == 0u) || count_out == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    put(rt, count_out, 0u);
    const u32 handle = call(rt, ctx, 0x08C7A850u, {path});
    if (signed_of(handle) < 0) {
        call(rt, ctx, 0x08ACA144u, {handle});
        return;
    }
    const u32 entry = frame.at(0u);
    const u32 name = frame.at(0x58u);
    u32 stored = 0u;
    u32 matched = 0u;
    for (;;) {
        put(rt, frame.at(0x158u), 0u);
        const u32 status = call(rt, ctx, 0x08C7A858u, {handle, entry});
        if (signed_of(status) < 0) break;
        if (status == 0u) {
            put(rt, count_out, stored);
            break;
        }
        if (call(rt, ctx, guest::strcmp, {name, 0x08CB49C0u}) == 0u) continue;
        if (call(rt, ctx, guest::strcmp, {name, 0x08CB49C4u}) == 0u) continue;
        if ((word(rt, entry) & 0xF000u) != 0x2000u) continue;
        const u32 length = call(rt, ctx, guest::strlen, {name});
        if (length < 8u) continue;
        if (call(rt, ctx, 0x08B7C598u, {name, 0x08CB49C8u, 3u}) != 0u) continue;
        if (call(rt, ctx, 0x08B7C598u, {name + length - 5u, 0x08CB49CCu, 5u}) != 0u) continue;
        if (records != 0u && stored < limit) {
            const u32 record = records + stored * 0x44u;
            call(rt, ctx, 0x08B7C830u, {record, name, 0x40u});
            ++stored;
            put(rt, record + 0x40u, word(rt, frame.at(8u)));
        }
        if (++matched >= 0x80u) break;
    }
    call(rt, ctx, 0x08C7A860u, {handle});
    give(ctx, 0u);
}

// Checks the handle (a1): 0x80001000 when it is null or fails 0x08ACA4BC, 0x80001005 when what 0x08B3412C returns differs from
// the word at handle+4, else 0.
void func_08ACAD3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (handle == 0u || call(rt, ctx, 0x08ACA4BCu, {handle}) == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    const u32 current = call(rt, ctx, 0x08B3412Cu);
    give(ctx, current != word(rt, handle + 4u) ? 0x80001005u : 0u);
}

// Seeks file `file` (a1) to its end, stores the size at `size_out` (a2) and rewinds. Returns 0, 0x80001000 for bad arguments or
// 0x80001063 when a seek fails.
void func_08ACAE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 file = argument(ctx, 1);
    const u32 size_out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(file) < 0 || size_out == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    const u64 size = call_wide(rt, ctx, 0x08C7A880u, {file, file, 0u, 0u, 2u});
    if (signed_of(static_cast<u32>(size >> 32)) < 0) {
        give(ctx, 0x80001063u);
        return;
    }
    put(rt, size_out, static_cast<u32>(size));
    const u64 position = call_wide(rt, ctx, 0x08C7A880u, {file, 0u, 0u, 0u, 0u});
    give(ctx, signed_of(static_cast<u32>(position >> 32)) < 0 ? 0x80001063u : 0u);
}

// Restarts the object (a0) with `value` (a1): resets it, stores the value, runs virtual +0x1C and sets the flag at +0x8C, all
// between 0x08B34888 and 0x08B34B24 on its member at +0x60.
void func_08ACB548(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = object + 0x60u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {member});
        call(rt, ctx, 0x08ACB484u, {object});
        put(rt, object + 0x94u, value);
        put(rt, object + 0x90u, 0u);
        call_virtual(rt, ctx, object, 0x1Cu, {object});
        put8(rt, object + 0x8Cu, 1u);
    }
    tail_call(ctx, 0x08B34B24u, {member});
}

// Makes sure the object at 0x08D69170 is open, lets 0x08ACB910 fill a block for this object (a0) and, if it does, hands the
// block to 0x08ACBC78 with its word +0x30 cleared.
void func_08ACC070(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) == 0u) {
        const u32 opened = call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u});
        give(ctx, 0u);
        if (opened == 0u) return;
    }
    const u32 block = frame.at(0u);
    if (call(rt, ctx, 0x08ACB910u, {object, block}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(0x30u), 0u);
    call(rt, ctx, 0x08ACBC78u, {object, block});
}

// Runs 0x08C7AF90 on the member at +0x2C8 of the object (a0) and, if that succeeds, 0x08C7AFB0 with `value` (a2) and a scratch
// buffer. Returns 1 only when both returned 0.
void func_08ACCE9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x2C8u;
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    bool done = false;
    if (call(rt, ctx, 0x08C7AF90u, {member}) == 0u) done = call(rt, ctx, 0x08C7AFB0u, {member, value, frame.at(0u)}) == 0u;
    give(ctx, done ? 1u : 0u);
}

// Sets (flag a1 nonzero) or clears the byte at +0x50C of every 0xF0-byte entry of the object (a0, count at +0x32C) under the
// entry's mutex at +0x4A0; when clearing, 0x08B28C74 then runs on every entry at +0x448.
void func_08ACD2EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const s32 count = s32_at(rt, object + 0x32Cu);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    const u32 value = flag != 0u ? 1u : 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < s32_at(rt, object + 0x32Cu); ++index, offset += 0xF0u) {
        call(rt, ctx, guest::heap_lock, {object + 0x4A0u + offset});
        put8(rt, object + offset + 0x50Cu, value);
        call(rt, ctx, guest::heap_unlock, {object + 0x4A0u + offset});
    }
    if (flag == 0u) {
        u32 entry = object + 0x448u;
        for (s32 index = 0; index < s32_at(rt, object + 0x32Cu); ++index, entry += 0xF0u) {
            call(rt, ctx, 0x08B28C74u, {entry});
        }
    }
    give(ctx, 0u);
}

// Starts a thread-like job for the object (a1): marks it at +0xE8, builds its parameters on the stack (entry 0x08ACD7E8,
// 0x800, the object) and stores what 0x08B1B92C creates at +0xE4.
void func_08ACE96C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put8(rt, object + 0xE8u, 1u);
    put(rt, frame.at(4u), 0x800u);
    put(rt, frame.at(0xCu), object);
    put(rt, frame.at(8u), 0x08ACD7E8u);
    put(rt, frame.at(0u), 0u);
    const u32 first = call(rt, ctx, 0x08B2E314u, {3u, 0xFFFFFFFEu, third});
    const u32 second = call(rt, ctx, 0x08B2E134u, {first});
    const u32 created = call(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), second, 0u});
    put(rt, object + 0xE4u, created);
}

// Forwards to the virtual function at +0x4C of the object (a0), arguments unchanged.
void func_08AD0028(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x4Cu), {object});
}

// Calls 0x08B32228 on the object at 0x08D69170, then passes what 0x08ABDC6C returns to 0x08B319B8 on the same object.
void func_08AD083C(Runtime &rt, AllegrexContext &ctx) {
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B32228u, {0x08D69170u, 0u});
        found = call(rt, ctx, 0x08ABDC6Cu);
    }
    tail_call(ctx, 0x08B319B8u, {0x08D69170u, found});
}

// Runs 0x08B2F0D4 with the caller's arguments, then the virtual function at +0x24 of the singleton at 0x08CFFAAC.
void func_08AD0878(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2F0D4u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    }
    const u32 object = word(rt, 0x08CFFAACu);
    give(ctx, 0x08D00000u);  // the high half of the singleton's address
    tail_call(ctx, word(rt, word(rt, object) + 0x24u), {object});
}

// Level follower in decibels for the state (a0) over time step f12: moves the level (+4) toward the target made from +0 and the
// rate (+0xC), at the attack (+0x14) or release (+0x10) speed, capped at +0x1C / +0. A zero rate sets the level to 1.
void func_08AD1374(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const float step = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const float rate = float_at(rt, state + 0xCu);
    if (rate == 0.0f) {
        put_float(rt, state + 4u, 1.0f);
        return;
    }
    const float input = float_at(rt, state);
    float target = 1.0f;
    if (0.0f <= input) {
        const float power = call_float(rt, ctx, 0x08B84A2Cu, {state}, {input, -rate});
        target = psp_mul(power, float_at(rt, state + 8u));
        if (!(target < 1000.0f)) target = 1000.0f;
    }
    const float speed = float_at(rt, state + 4u) < target ? float_at(rt, state + 0x14u) : float_at(rt, state + 0x10u);
    const float log10_2 = float_of(0x3E9A209Bu);
    float target_db = call_float(rt, ctx, 0x08B847A8u, {}, {target}) * log10_2 * 20.0f;
    if (target_db < -120.0f) target_db = -120.0f;
    float level_db = call_float(rt, ctx, 0x08B847A8u, {}, {float_at(rt, state + 4u)}) * log10_2 * 20.0f;
    if (level_db < -120.0f) level_db = -120.0f;
    float mix = psp_mul(speed, step);
    if (!(mix < 1.0f)) mix = 1.0f;
    const float mixed_db = level_db + psp_mul(mix, target_db - level_db);
    const float ln_10 = float_of(0x40135D8Eu);
    float level = call_float(rt, ctx, 0x08B84954u, {}, {mixed_db * float_of(0x3D4CCCCDu) * ln_10});
    const float cap = float_at(rt, state + 0x1Cu) / float_at(rt, state);
    if (!(level < cap)) level = cap;
    put_float(rt, state + 4u, level);
}

} // namespace st_08ACAA20
} // namespace gt::game

GT_DECOMP(0x08ACAA20u, gt::game::st_08ACAA20::func_08ACAA20, gt::ReturnKind::Word);
GT_DECOMP(0x08ACAD3Cu, gt::game::st_08ACAA20::func_08ACAD3C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACAE20u, gt::game::st_08ACAA20::func_08ACAE20, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB548u, gt::game::st_08ACAA20::func_08ACB548, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC070u, gt::game::st_08ACAA20::func_08ACC070, gt::ReturnKind::Word);
GT_DECOMP(0x08ACCE9Cu, gt::game::st_08ACAA20::func_08ACCE9C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACD2ECu, gt::game::st_08ACAA20::func_08ACD2EC, gt::ReturnKind::Word);
GT_DECOMP(0x08ACE96Cu, gt::game::st_08ACAA20::func_08ACE96C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0028u, gt::game::st_08ACAA20::func_08AD0028, gt::ReturnKind::Word);
GT_DECOMP(0x08AD083Cu, gt::game::st_08ACAA20::func_08AD083C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0878u, gt::game::st_08ACAA20::func_08AD0878, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1374u, gt::game::st_08ACAA20::func_08AD1374, gt::ReturnKind::Word);
