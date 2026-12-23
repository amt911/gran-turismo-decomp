// Structured rewrites of functions from 08ADD6FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADD6FC {

using namespace gt::game::structured;

namespace {

// Stack bytes for one pointer per entry slot (the count at 0x08D4069C), rounded up to 16.
static u32 entry_list_bytes_110(Runtime &rt) {
    return (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
}

} // namespace

// Binary search by name in a table {+0 string base, +4 fallback index, +8 count, +0xC name offsets, +0x10 result}. A match stores its
// index at a2 and returns +0x10; a miss returns 0 and stores the fallback index (when >= 0) at a3 if *a3 is still negative.
void func_08ADD6FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 index_out = argument(ctx, 2);
    const u32 fallback_out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 base = word(rt, object);
    if (base == 0u) {
        give(ctx, 0u);
        return;
    }
    s32 last = signed_of(word(rt, object + 8u) - 1u);
    s32 first = 0;
    if (last >= 0) {
        do {
            const s32 middle = first + ((last - first) >> 1);
            const u32 offset = word(rt, word(rt, object + 0xCu) + static_cast<u32>(middle) * 4u);
            const u32 entry_name = offset == 0u ? 0x08C90E14u : base + offset;
            const s32 order = signed_of(call(rt, ctx, guest::strcmp, {entry_name, name}));
            if (order == 0) {
                put(rt, index_out, static_cast<u32>(middle));
                give(ctx, word(rt, object + 0x10u));
                return;
            }
            if (order > 0) last = middle - 1;
            else first = middle + 1;
        } while (last >= first);
    }
    const s32 fallback = s32_at(rt, object + 4u);
    if (fallback >= 0 && s32_at(rt, fallback_out) < 0) put(rt, fallback_out, static_cast<u32>(fallback));
    give(ctx, 0u);
}

// Returns entry number a0 (0x100 bytes each, table at 0x08D40674) when it is in use and free to take, else 0. With a1 != 0 a
// failure is reported through 0x08AD83B8.
void func_08ADDCD4(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = signed_of(argument(ctx, 0));
    const u32 report = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    constexpr u32 table = 0x08D40674u;
    if (index >= 0 && s32_at(rt, table + 0x28u) - 1 >= index) {
        const u32 entry = word(rt, table + 0x24u) + static_cast<u32>(index) * 0x100u;
        if ((word(rt, entry + 0xCu) & 1u) != 0u && (u8_at(rt, entry + 0x8Bu) & 2u) == 0u && s8_at(rt, entry + 0xE9u) <= 0) {
            give(ctx, entry);
            return;
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u,
             {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x5Bu, 0x08C90FF0u, report, static_cast<u32>(index)});
    }
    give(ctx, 0u);
}

// Per-frame update of the listed entries by dt (f12): advances their timed fades, latches the pending state bytes, then runs
// the callbacks of each active entry's table (+0x90) according to its state and flag bits.
void func_08ADE5A4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, entry_list_bytes_110(rt));
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if (float_at(rt, entry + 0x34u) <= 0.0f) continue;
        if (s8_at(rt, entry + 0xE9u) <= 0 && (u8_at(rt, entry + 0x8Fu) & 4u) != 0u) continue;
        call(rt, ctx, 0x08AEB808u);
        const float elapsed = float_at(rt, entry + 0x30u) + dt;
        const float duration = float_at(rt, entry + 0x34u);
        put_float(rt, entry + 0x30u, elapsed);
        float ratio = elapsed / duration;
        if (duration <= elapsed) {
            put(rt, entry + 0x30u, 0u);
            put(rt, entry + 0x34u, 0u);
            ratio = float_at(rt, 0x08CB6074u);
        }
        const u32 start = u16_at(rt, entry + 0x2Eu);
        const s32 span = s16_at(rt, entry + 0x2Cu) - static_cast<s16>(start);
        const float progress = psp_mul(ratio, static_cast<float>(span));
        put16(rt, entry + 0x2Au, start + static_cast<u32>(gt::trunc_word(progress)));
        call(rt, ctx, 0x08ADDF88u, {entry, 0u, static_cast<u32>(span)});
        call(rt, ctx, 0x08AEB82Cu);
    }

    call(rt, ctx, 0x08AEB808u);
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        call(rt, ctx, 0x08AD8DB4u, {entry + 0x70u, entry + 0x56u});
        const u32 state = u8_at(rt, entry + 0x8Cu);
        const u32 field_F8 = word(rt, entry + 0xF8u);
        const u32 flags = u8_at(rt, entry + 0x8Du);
        put8(rt, entry + 0x8Eu, state);
        put8(rt, entry + 0x8Fu, flags);
        put(rt, entry + 0xFCu, field_F8);
        put(rt, entry + 0xF8u, 0u);
        put16(rt, entry + 0x56u, 0u);
        put8(rt, entry + 0x8Cu, 0u);
    }
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        const u32 flags = static_cast<u32>(s8_at(rt, entry + 0x8Fu));
        const u32 state = static_cast<u32>(s8_at(rt, entry + 0x8Eu));
        if ((flags & 1u) == 0u) {
            give(ctx, 0u);
            continue;
        }
        if ((state & 1u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u));
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry});
        }
        if ((state & 2u) != 0u) {
            give(ctx, state & 8u);
            call(rt, ctx, 0x08ADE0E4u, {entry, bit_field(flags, 4, 1)});
            continue;
        }
        if ((state & 8u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x18u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, 0u});
        }
        if ((state & 4u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x10u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, bit_field(flags, 2, 1)});
        }
        const s32 field_EA = s16_at(rt, entry + 0xEAu);
        give(ctx, static_cast<u32>(field_EA));
        if (field_EA >= 0 && call(rt, ctx, 0x08ADE52Cu, {entry}, {dt}) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x14u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, static_cast<u32>(s8_at(rt, entry + 0xE8u))});
            else give(ctx, 0u);
            call(rt, ctx, 0x08AEB808u);
            if (s8_at(rt, entry + 0xE8u) != 0) put(rt, entry + 0xCu, word(rt, entry + 0xCu) & ~0x42u);
            call(rt, ctx, 0x08AEB82Cu);
        }
        const u32 update = word(rt, word(rt, entry + 0x90u) + 8u);
        if (update != 0u) call_pointer(rt, ctx, update, {entry}, {dt});
        else give(ctx, 0u);
    }
}

// Steps the listed active entries by dt (f12): runs their table's +0xC callback, counts ticks and time, and advances the
// state byte +0xE9 or releases the entry through 0x08ADE0E4.
void func_08ADE8C4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u);
    constexpr u32 table = 0x08D40674u;
    GuestFrame list(ctx, (word(rt, table + 0x28u) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if ((s8_at(rt, entry + 0x8Fu) & 1) == 0) {
            give(ctx, 0u);
            continue;
        }
        const u32 callback = word(rt, word(rt, entry + 0x90u) + 0xCu);
        if (callback != 0u) call_pointer(rt, ctx, callback, {entry}, {dt});
        const u32 flags = word(rt, entry + 0xCu);
        if ((flags & 0x100u) != 0u) {
            const u32 ticks = word(rt, entry + 0xECu);
            put(rt, entry + 0xF0u, 0u);
            put(rt, entry + 0xECu, ticks + 1u);
        }
        const s32 kind = s16_at(rt, entry + 0xEAu);
        if (kind >= 0) {
            const u32 kinds = word(rt, table + 0x24u);
            const s32 ticks = s32_at(rt, entry + 0xECu);
            const s32 limit = s32_at(rt, kinds + static_cast<u32>(kind) * 0x100u + 0xECu);
            if (ticks < limit) put_float(rt, entry + 0xF0u, float_at(rt, entry + 0xF0u) + dt);
        }
        if ((flags & 0x10u) != 0u && (u8_at(rt, entry + 0x11u) & 1u) == 0u) {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u, flags});
            continue;
        }
        const u32 stage = u8_at(rt, entry + 0xE9u);
        const s32 signed_stage = static_cast<s8>(stage);
        give(ctx, static_cast<u32>(signed_stage));
        if (signed_stage <= 0) {
            put(rt, entry + 0xFCu, 0u);
        } else if (!(float_at(rt, entry + 0x34u) <= float_at(rt, entry + 0x30u))) {
            put(rt, entry + 0xFCu, 0u);
        } else if (signed_stage < 2) {
            give(ctx, stage + 1u);
            put8(rt, entry + 0xE9u, stage + 1u);
            put(rt, entry + 0xFCu, 0u);
        } else {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u, flags});
            continue;
        }
        put16(rt, entry + 0x70u, 0u);
        put8(rt, entry + 0x8Eu, 0u);
    }
}

// Sets the word +0x2B4 of the object at 0x08D40674 to a0; on a change, when bit 2 of 0x08CDFB3C is set, logs it through
// 0x08AD8464 with one of two strings.
void func_08ADEB40(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    constexpr u32 object = 0x08D40674u;
    if (word(rt, object + 0x2B4u) == value) {
        give(ctx, 0x08D40000u);
        return;
    }
    const u32 log_flags = word(rt, 0x08CDFB3Cu);
    put(rt, object + 0x2B4u, value);
    give(ctx, 0x08C90000u);
    if ((log_flags & 4u) == 0u) return;
    const u32 text = value != 0u ? 0x08C91034u : 0x08C91048u;
    call(rt, ctx, 0x08AD8464u, {0x08C91038u, text, value});
}

// 0x08ADBF4C(a0, a1, &count, a3); on success with count > 0 returns 0x08ADEBA0(1, a0, a1, a2, a3, 0). Otherwise reports the
// failure (when bit 0 of 0x08CDFB3C is set) and returns -2.
void func_08ADF39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08ADBF4Cu, {self, first, frame.at(0u), third}) != 0u) {
        const u32 count = word(rt, frame.at(0u));
        if (signed_of(count) > 0) {
            give(ctx, count);
            call(rt, ctx, 0x08ADEBA0u, {1u, self, first, second, third, 0u});
            return;
        }
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        give(ctx, 0x08CE0000u);
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x46Fu, 0x08C910CCu, self, first, second});
    }
    give(ctx, 0xFFFFFFFEu);
}

// Lists entries through 0x08ADE2B4 (mode 1) into a stack array and passes it to 0x08ADF794 with a0 and the float in f12.
void func_08ADFB98(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, entry_list_bytes_110(rt));
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE2B4u, {entries, 1u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADF794u, {entries, count, value}, {amount});
}

// Lists the entries matching a0 through 0x08ADE3A8 into a stack array and passes it to 0x08ADFD8C with a1.
void func_08ADFEA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, entry_list_bytes_110(rt));
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE3A8u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADFD8Cu, {entries, count, value});
}

// For entry a0: drops the slot it holds (+0x22); when a2 > 0 takes a new one with 0x08ADA488(a1, a2, a3), and lets the
// entry's table (+0x90, +0x1C) give two parameters for 0x08ADA644.
void func_08AE0830(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 entry = call(rt, ctx, 0x08ADDCD4u, {index, 0x08C91198u});
    if (entry == 0u) return;
    const s32 held = s16_at(rt, entry + 0x22u);
    give(ctx, static_cast<u32>(held));
    if (held >= 0) {
        call(rt, ctx, 0x08ADA528u, {static_cast<u32>(held)});
        give(ctx, 0xFFFFFFFFu);
        put16(rt, entry + 0x22u, 0xFFFFFFFFu);
    }
    if (count <= 0) return;
    const u32 slot = call(rt, ctx, 0x08ADA488u, {first, static_cast<u32>(count), third});
    put16(rt, entry + 0x22u, slot);
    if (static_cast<s16>(slot) < 0) return;
    const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x1Cu);
    if (callback == 0u) {
        give(ctx, 0u);
        return;
    }
    call_pointer(rt, ctx, callback, {entry, frame.at(0u), frame.at(4u)});
    const u32 param_a = word(rt, frame.at(0u));
    const u32 param_b = word(rt, frame.at(4u));
    call(rt, ctx, 0x08ADA644u, {static_cast<u32>(s16_at(rt, entry + 0x22u)), param_a, param_b});
}

// Moves entry a0's level (+0x2A) to a1, clamped to +-0x1000: over f12 time units when positive, else at once. a2 != 0 sets
// the byte +0xE9 to 1.
void func_08AE0EB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0);
    s32 level = signed_of(argument(ctx, 1));
    const u32 mark = argument(ctx, 2);
    const float duration = float_argument(ctx, 0);
    if (level < -0x1000) level = -0x1000;
    else if (level > 0x1000) level = 0x1000;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u);
    if (0.0f < duration) {
        const u32 current = u16_at(rt, entry + 0x2Au);
        put_float(rt, entry + 0x30u, 0.0f);
        put16(rt, entry + 0x2Cu, static_cast<u32>(level));
        put_float(rt, entry + 0x34u, duration);
        put16(rt, entry + 0x2Eu, current);
    } else {
        put16(rt, entry + 0x2Au, static_cast<u32>(level));
        put_float(rt, entry + 0x34u, 0.0f);
        put_float(rt, entry + 0x30u, 0.0f);
        call(rt, ctx, 0x08ADDF88u, {entry, 0u});
    }
    give(ctx, 1u);
    if (mark != 0u) put8(rt, entry + 0xE9u, 1u);
    call(rt, ctx, 0x08AEB82Cu);
}

// Calls 0x08AE0EB0(entry, a2, 0; f12) for each of the a1 entry pointers at a0.
void func_08AE0F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 entries = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 level = argument(ctx, 2);
    const float duration = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (s32 i = 0; i < count; ++i) {
        call(rt, ctx, 0x08AE0EB0u, {word(rt, entries + static_cast<u32>(i) * 4u), level, 0u}, {duration});
    }
}

// Sets the level of every entry matching a0: a1 is clamped to +-0x80, converted by 0x08ADFC5C and applied over f12.
void func_08AE10E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    s32 level = signed_of(argument(ctx, 1));
    const float duration = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, entry_list_bytes_110(rt));
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE328u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    if (level < -0x80) level = -0x80;
    else if (level > 0x80) level = 0x80;
    give(ctx, 0x80u);
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(level)});
    call(rt, ctx, 0x08AE0F64u, {entries, count, converted}, {duration});
}

} // namespace st_08ADD6FC
} // namespace gt::game

GT_DECOMP(0x08ADD6FCu, gt::game::st_08ADD6FC::func_08ADD6FC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDCD4u, gt::game::st_08ADD6FC::func_08ADDCD4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADE5A4u, gt::game::st_08ADD6FC::func_08ADE5A4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADE8C4u, gt::game::st_08ADD6FC::func_08ADE8C4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADEB40u, gt::game::st_08ADD6FC::func_08ADEB40, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF39Cu, gt::game::st_08ADD6FC::func_08ADF39C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFB98u, gt::game::st_08ADD6FC::func_08ADFB98, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFEA0u, gt::game::st_08ADD6FC::func_08ADFEA0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0830u, gt::game::st_08ADD6FC::func_08AE0830, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0EB0u, gt::game::st_08ADD6FC::func_08AE0EB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0F64u, gt::game::st_08ADD6FC::func_08AE0F64, gt::ReturnKind::Word);
GT_DECOMP(0x08AE10E8u, gt::game::st_08ADD6FC::func_08AE10E8, gt::ReturnKind::Word);
