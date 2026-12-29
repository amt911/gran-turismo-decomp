// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void pool_construct_once(Game &game) {
    constexpr u32 kPoolGuard = &g_08D75F50;
    constexpr u32 kPool = &g_08D75F5C;
    if (u8_at(game, kPoolGuard) != 0u) return;
    if (static_cast<u32>(func_08B6441C(game, kPoolGuard)) == 0u) return;
    put(game, kPool + 0x18u, 0x1001u);
    put(game, kPool + 0xCu, &g_08D75F68);
    put(game, kPool + 0x10u, 0u);
    put(game, kPool + 4u, 0u);
    put(game, kPool + 8u, 0u);
    put(game, kPool + 0x14u, &g_08D75F68);
    put(game, kPool + 0x1Cu, 0u);
    put(game, kPool + 0x20u, 0u);
    put(game, kPool + 0x24u, 0u);
    put(game, kPool, 0u);
    func_08B64494(game, kPoolGuard);
    func_08B77B1C(game, 0x088B276Cu);
}

void pool_free_block(Runtime &rt, u32 block, u32 rover) {
    constexpr u32 kPool = &g_08D75F5C;
    u32 prev = rover;
    for (;;) {
        const u32 next = word(rt, prev);
        if (prev < block && block < next) break;
        if (!(prev < next) && (prev < block || block < next)) break;
        prev = next;
    }
    put(rt, kPool + 0x20u, word(rt, kPool + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 next = word(rt, prev);
    if (block + (size << 3) != next) {
        put(rt, block, next);
    } else {
        const u32 next_size = word(rt, next + 4u);
        const u32 next_next = word(rt, next);
        put(rt, block + 4u, size + next_size);
        put(rt, block, next_next);
    }
    const u32 prev_size = word(rt, prev + 4u);
    if (block != prev + (prev_size << 3)) {
        put(rt, prev, block);
    } else {
        const u32 block_size = word(rt, block + 4u);
        const u32 block_next = word(rt, block);
        put(rt, prev + 4u, prev_size + block_size);
        put(rt, prev, block_next);
    }
    put(rt, kPool + 0x14u, prev);
}

void string_release(Game &game, u32 data, u32 scratch) {
    constexpr u32 kEmptyStringRep = &g_08D74FD0;
    const u32 rep = data - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

float own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, float f12) {
    return call_address(game, target, arguments, {f12}).f0;
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
u32 assign_from_holder(Game &game, u32 destination, u32 source, u32 accessor) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, destination, 0u);
        low_word_before(game, 1u); return 1u;
    }
    const u32 handle = call_address(game, accessor, {destination, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, handle) != 0u) {
        gt_core_holder_reset(game, destination, word(game, source));
        return 1u;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    func_08A76AA0(game, address_of(local_0));
    u32 moved = 0u;
    if (local_0 != 0u) {
        gt_core_holder_reset(game, destination, local_0);
        moved = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return moved;
}

} // namespace

// 0x088B3428 (this = a0, x = a1, y = a2): this[0] = 0x08CC30D0, this[1] = 0; the pool (built once) lends and takes back one 16-byte unit
// (a first-fit search of its free list, growing it with a new chunk when nothing fits), then this[1] = a new 0x338-byte object
// built by func_088B301C(object, x, y). v0 = that call's.
GT_FUNCTION(0x088B3428u, func_088B3428, Word, (Game &game, Ptr<Object_088984E4> self, u32 x, u32 y)) {
    u32 result = 0u;
    constexpr u32 kPool = &g_08D75F5C;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB13D4_2, local_0, 0u);
    self->f0 = pointer_cast<Object_08898570_vtable>(methods_08CC30D0);
    self->f4 = 0u;
    pool_construct_once(game);
    u32 payload = 0u;
    Ptr<Object_088B3428_rover> rover = word(game, kPool + 0x14u);
    for (;;) {
        u32 block = rover->f0;
        const u32 size = word(game, block + 4u);
        if (size >= 2u) {
            if (size == 2u) {
                rover->f0 = word(game, block);
            } else {
                put(game, block + 4u, size - 2u);
                block += (size - 2u) << 3;
                put(game, block + 4u, 2u);
            }
            put(game, kPool + 0x14u, rover);
            const u32 used = word(game, kPool + 0x20u) + 2u;
            const u32 peak = word(game, kPool + 0x24u);
            put(game, kPool + 0x20u, used);
            if (peak < used) put(game, kPool + 0x24u, used);
            payload = block + 8u;
            break;
        }
        if (word(game, kPool + 0x14u) != block) {
            rover = block;
            continue;
        }
        // Nothing fits after a whole turn of the free list: a new chunk, at least 2 units.
        u32 units = word(game, kPool + 0x18u);
        u32 bytes = units << 3;
        if (units < 3u) {
            units = 2u;
            bytes = 0x10u;
        }
        const u32 chunk = func_08B2B4D8(game, 0x10u, bytes);
        local_0.f0 = chunk;
        if (chunk == 0u) {
            payload = 0u;
            break;
        }
        const u32 next_units = word(game, kPool + 0x18u);
        const Ptr<Object_088B3428_begin> begin = word(game, kPool + 4u);
        const u32 end = word(game, kPool + 8u);
        put(game, kPool + 0x18u, next_units + (next_units >> 1));
        if (begin == end) {
            func_08BB13D4(game, kPool, pointer_cast<Object_08BB13D4_1>(begin), &local_0);
        } else {
            if (begin != 0u) begin->f0 = chunk;
            put(game, kPool + 4u, word(game, kPool + 4u) + 4u);
        }
        const Ptr<Object_088B3428_chunk_again> chunk_again = local_0.f0;
        put(game, kPool + 0x1Cu, units + word(game, kPool + 0x1Cu));
        chunk_again->f4 = units;
        put(game, kPool + 0x20u, units + word(game, kPool + 0x20u));
        if (chunk_again + 8u != 0u) pool_free_block(game, chunk_again, word(game, kPool + 0x14u));
        rover = word(game, kPool + 0x14u);
        payload = 0u;
        if (rover == 0u) break;
    }
    pool_construct_once(game);
    if (payload != 0u) pool_free_block(game, payload - 8u, word(game, kPool + 0x14u));
    const Ptr<Object_088B16E0> object = static_cast<u32>(func_08B62344(game, 0x338u));
    result = func_088B301C(game, object, x, y);
    self->f4 = object;
    return result;
}

// 0x08948D04 (this = a0, params = a1): a float score from the state at `this` (offsets 0x20, 0x24, 0x68, 0x3A4, 0x418, 0x1350..0x1408, 0x13CC..0x13E0,
// 0x140F, 0x141C) and params[0] / params[1], using func_08949A08 / func_08947A30 (the time term), two func_0894268C records (kinds 0 and 2), func_08946C58 /
// func_089467AC (per-record curves) and func_08B49D7C (a power-like function). v0 untouched; f0 = the score * 0.8 (ReturnKind::Float).
GT_FUNCTION(0x08948D04u, func_08948D04, Float, (Game &game, Ptr<CarRecord> self, Ptr<Object_08948D04_1> params)) {
    GT_FRAME(0x50u);
    float f20 = params->f0;
    func_08949A08(game, self);
    float f0 = func_08947A30(game, address_of(self->f270));
    float f2 = self->f1400;
    float f5 = float_of(0x3ECCCCCDu);
    float f1 = self->f1404[1u];
    f2 = f2 - f5;
    float f3 = self->f1404[0u];
    s32 v0 = self->f13E0;
    const float f6 = float_of(0x3F000000u);
    f3 = f3 + f1;
    f2 = hot::psp_mul(f2, f5);
    v0 = v0 - 0x41A;
    f3 = hot::psp_mul(f3, f6);
    f2 = f2 + f5;
    const float f7 = static_cast<float>(v0);
    f5 = self->f1350[1u];
    float f4 = self->f1350[0u];
    f1 = 0.0f;
    f3 = f3 - f2;
    f4 = f4 + f5;
    const bool negative = f7 < f1;
    f5 = float_of(0x3F800000u);
    const float f25 = f20 + f0;
    float f28 = hot::psp_mul(f4, f6);
    const float f30 = f3 + f5;
    if (negative) {
        f0 = hot::psp_mul(f7, f7);
        f1 = float_of(0x480D0400u);
        f2 = float_of(0x3F59999Au);
        f0 = f0 / f1;
        f0 = f0 + f2;
        if (f0 < f5) f0 = f5;
        f28 = hot::psp_mul(f28, f0);
    }
    if (self->f140F == 7u) {
        f0 = self->f141C;
        f1 = self->f13CC;
        f2 = float_of(0x3F800000u);
        f0 = f0 / f1;
        f0 = f0 + f2;
        f28 = hot::psp_mul(f28, f0);
    }
    const Ptr<Object_08948D04_record_a> record_a = func_0894268C(game, self, 0u, 0u);
    const Ptr<Object_08948D04_record_b> record_b = func_0894268C(game, self, 2u, 0u);
    f0 = self->f1404[0u];
    f2 = float_of(0x451C4002u);
    float f22 = self->f13D0[0u];
    f0 = hot::psp_mul(f0, f2);
    f1 = self->f1404[1u];
    float f21 = self->f13D0[1u];
    const float f24 = float_of(0x3F000000u);
    f1 = hot::psp_mul(f1, f2);
    f22 = f22 + f0;
    f3 = record_a->f8;
    f4 = record_b->f8;
    f21 = f21 + f1;
    f22 = hot::psp_mul(f22, f24);
    f1 = self->f360[0u].f44;
    f2 = self->f20[1u];
    f0 = self->f20[0u];
    f22 = f22 + f1;
    f2 = hot::psp_mul(f3, f2);
    f0 = hot::psp_mul(f4, f0);
    f21 = hot::psp_mul(f21, f24);
    f1 = self->f360[1u].f44;
    const float curve_a_arg = f22;
    f2 = f2 + f0;
    f21 = f21 + f1;
    f0 = self->f1350[0u];
    f1 = self->f1350[1u];
    const float f26 = hot::psp_mul(f3, f0);
    f0 = float_of(0x3F308D3Du);
    const float f27 = hot::psp_mul(f4, f1);
    const float f29 = hot::psp_mul(f2, f0);
    f0 = own_call_float(game, 0x08946C58u, {self, 0u}, curve_a_arg);
    f20 = f0;
    const float curve_b_arg = f21;
    f0 = own_call_float(game, 0x08946C58u, {self, 2u}, curve_b_arg);
    const float f23_first = f0;
    f0 = own_call_float(game, 0x089467ACu, {record_a + 0x224u}, f20);
    f20 = f0;
    f0 = own_call_float(game, 0x089467ACu, {record_b + 0x224u}, f23_first);
    f0 = hot::psp_mul(f27, f0);
    f20 = hot::psp_mul(f26, f20);
    const u32 mode = self->f270.f0;
    f21 = hot::psp_mul(f21, f0);
    f22 = hot::psp_mul(f22, f20);
    f21 = f21 + f21;
    f22 = f22 + f22;
    const float speed_scale = float_of(0x40FAE148u);
    if (mode == 0u) {
        f1 = hot::psp_mul(f25, speed_scale);
        f3 = 0.0f;
    } else if (mode == 1u) {
        f3 = hot::psp_mul(f25, speed_scale);
        f1 = 0.0f;
    } else {
        f1 = hot::psp_mul(f25, f24);
        f1 = hot::psp_mul(f1, speed_scale);
        f3 = f1;
    }
    f3 = hot::psp_mul(f3, f3);
    f2 = hot::psp_mul(f22, f22);
    f4 = 0.0f;
    f1 = hot::psp_mul(f1, f1);
    f0 = hot::psp_mul(f21, f21);
    float f12 = f2 - f3;
    float f23 = f0 - f1;
    if (f12 < f4) f12 = f4;
    if (f23 < f4) f23 = f4;
    f0 = own_call_float(game, 0x08B49D7Cu, {}, f12);
    f20 = f0;
    f0 = own_call_float(game, 0x08B49D7Cu, {}, f23);
    f2 = f20 / f22;
    f1 = float_of(0x3DCCCCCDu);
    f0 = f0 / f21;
    if (f2 < f1) f2 = f1;
    if (f0 < f1) f0 = f1;
    f1 = hot::psp_mul(f0, f27);
    f20 = hot::psp_mul(f2, f26);
    f12 = float_of(0x3F866666u);
    f0 = float_of(0x3F000000u);
    f20 = f20 + f1;
    f20 = hot::psp_mul(f20, f0);
    f0 = own_call_float(game, 0x08B49D7Cu, {}, f12);
    f12 = float_of(0x3F8D1EB7u);
    f12 = hot::psp_mul(f0, f12);
    f0 = own_call_float(game, 0x08B49D7Cu, {}, f12);
    f12 = f0;
    f0 = own_call_float(game, 0x08B49D7Cu, {}, f12);
    f2 = float_of(0x3F800000u);
    f0 = f0 - f2;
    f3 = self->f68;
    f4 = params->f4;
    f1 = float_of(0x41E80000u);
    f0 = hot::psp_mul(f0, f1);
    const float f5_final = f29 - f2;
    f4 = std::sqrt(f4);
    f1 = std::sqrt(f3);
    f0 = hot::psp_mul(f0, f5_final);
    f0 = f0 + f2;
    f20 = hot::psp_mul(f20, f0);
    f0 = float_of(0x40200000u);
    f20 = hot::psp_mul(f20, f20);
    f20 = hot::psp_mul(f25, f20);
    f20 = hot::psp_mul(f25, f20);
    f20 = hot::psp_mul(f20, f4);
    f3 = hot::psp_mul(f3, f1);
    f20 = f20 / f3;
    f20 = hot::psp_mul(f30, f20);
    f20 = hot::psp_mul(f28, f20);
    f20 = std::sqrt(f20);
    f20 = std::sqrt(f20);
    f20 = std::sqrt(f20);
    f20 = f20 / f0;
    f0 = float_of(0x3F4CCCCDu);
    f0 = hot::psp_mul(f20, f0);
    return f0;
}

// 0x089861BC (this = a0, cursor = a1: a1[0] = the text pointer): parses `#<digits> "<text>"`. Leading white space is skipped, '#' must follow, then
// white space and a digit; the digits are collected in a string (sp + 8), converted with func_08B77BFC into this[3], white space is skipped again and a
// '"' must follow; the quoted text goes into the string again (an unterminated quote answers 0). A text equal (func_08B36170 compare, length
// difference when equal prefixes) to the constant at 0x08CA3958 (built with func_08B85EB8) is not copied into this[1]; the text always goes to this[2]
// (func_08B855E0). v0 = 1 when the whole form parsed, else 0 (the string temporaries released on every path).
GT_FUNCTION(0x089861BCu, func_089861BC, Void, (Game &game, Ptr<Object_08970758_1> self, Ptr<Object_089861BC_1> a1)) {
    constexpr u32 kEmptyStringRep = &g_08D74FD0;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, holder, 8u);
    u32 cursor = a1->f0;
    s32 c;
    do {
        c = *Ptr<s8>{cursor};
        ++cursor;
    } while ((c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B));
    if (c != 0x23) {
        return;
    }
    do {
        c = *Ptr<s8>{cursor};
        ++cursor;
    } while ((c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B));
    if (static_cast<u32>(c - 0x30) >= 10u) {
        return;
    }
    holder = kEmptyStringRep + 0xCu;
    u32 next;  // s2: the address after the character at `cursor`
    for (;;) {
        {
            u32 ch = static_cast<u32>(c);
            const u32 data = holder;
            const Ptr<Object_089861BC_rep> rep = data - 0xCu;
            const u32 new_length = rep->f0 + 1u;
            if (rep->f4 < new_length || static_cast<s32>(rep->f8) > 0) {
                func_08B864EC(game, &holder, new_length);
            }
            const u32 current = holder;
            put8(game, current + word(game, current - 0xCu), static_cast<u8>(ch));
            const Ptr<u8> settled = holder;
            put(game, settled - 4u, 0u);
            put(game, settled - 0xCu, new_length);
            settled[new_length] = 0u;
        }
        next = cursor + 1u;
        c = *Ptr<s8>{cursor};
        if (c == 0) {
            // The number ended the text: nothing to convert.
            string_release(game, holder, frame.at(3));
            return;
        }
        if (static_cast<u32>(c - 0x30) >= 10u) break;
        cursor = next;
    }
    // A non-digit follows: the digits become the number this[3].
    const u32 number = func_08B77BFC(game, holder);
    self->fC = number;
    const Ptr<Object_089861BC_digits_rep> digits_rep = holder - 0xCu;
    if (digits_rep != kEmptyStringRep) {
        if (static_cast<s32>(func_08B60804(game, address_of(digits_rep->f8), 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, digits_rep);
        }
    }
    c = *Ptr<s8>{cursor};
    for (;;) {
        const bool space = (c == 0x20 || c == 0x0C || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B);
        cursor = next;
        if (!space) break;
        ++next;
        c = *Ptr<s8>{cursor};
    }
    if (c != 0x22) {
        return;
    }
    holder = kEmptyStringRep + 0xCu;
    // `next` is the address of the first text byte, the loop reads on from the one after it.
    u32 text_cursor = next + 1u;
    s32 first = *Ptr<s8>{next};
    u32 result = 0u;  // s0
    bool closed = false;
    if (first == 0) {
        // no text at all: the string (empty) is released below, answer 0
    } else {
        s32 ch = first;
        for (;;) {
            if (ch == 0x22) {
                closed = true;
                break;
            }
            {
                u32 ch_given = static_cast<u32>(ch);
                const u32 data = holder;
                const Ptr<Object_089861BC_rep_v2> rep = data - 0xCu;
                const u32 new_length = rep->f0 + 1u;
                if (rep->f4 < new_length || static_cast<s32>(rep->f8) > 0) {
                    func_08B864EC(game, &holder, new_length);
                }
                const u32 current = holder;
                put8(game, current + word(game, current - 0xCu), static_cast<u8>(ch_given));
                const Ptr<u8> settled = holder;
                put(game, settled - 4u, 0u);
                put(game, settled - 0xCu, new_length);
                settled[new_length] = 0u;
            }
            ch = *Ptr<s8>{text_cursor};
            ++text_cursor;
            if (ch == 0) break;
        }
    }
    if (closed) {
        func_08B85EB8(game, frame.at(4), text_08CA3958, frame.at(2));
        const Ptr<Object_08838DA8_1> parsed = holder;
        const Ptr<Object_08838DA8_1> constant = word(game, frame.at(4));
        const u32 parsed_length = word(game, parsed - 0xCu);
        const u32 constant_rep = constant - 0xCu;
        const u32 constant_length = word(game, constant - 0xCu);
        put(game, frame.at(0xC), parsed_length);
        const Ptr<Object_089861BC_limit_at_> limit_at = constant_length < parsed_length ? frame.at(0x10) : frame.at(0xC);
        put(game, frame.at(0x10), constant_length);
        result = parsed_length - constant_length;
        const u32 compared = gt_libc_memcmp(game, parsed, constant, limit_at->f0);
        if (compared != 0u) result = compared;
        if (constant_rep != kEmptyStringRep) {
            if (static_cast<s32>(func_08B60804(game, constant - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B8542C(game, constant_rep);
            }
        }
        if (result == 0u) func_08B855E0(game, &holder, address_of(self->f4));
        func_08B855E0(game, self + 8u, &holder);
        result = 1u;
    }
    const u32 final_data = holder;
    const u32 final_rep = final_data - 0xCu;
    if (final_rep != kEmptyStringRep) {
        if (static_cast<s32>(func_08B60804(game, final_data - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, final_rep);
        }
    }
}

// --- the conditional copy assignments, one per accessor ---
GT_FUNCTION(0x0899AEA0u, func_0899AEA0, Word, (Game &game, u32 destination, Ptr<Object_0899AEA0_1> source)) {
    return assign_from_holder(game, destination, source, 0x0899A8F8u);
}

} // namespace gt::game
