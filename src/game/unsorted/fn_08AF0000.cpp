// Functions from 08AF0000 on, in address order.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D42.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// (index, kind, buffer, flags): takes a free 64-byte slot from the pool at 0x08D41AD0 under its semaphore, allocates a
// buffer with 0x08AD84B4 when none is given, initialises the slot and links it at the front of the list at 0x08D42018;
// returns the slot's id (+8) or -1 on failure (logging when the flag at 0x08CDFB3C has bit 0).
GT_FUNCTION(0x08AF0508u, func_08AF0508, Word, (Game &game, u32 index, u32 kind, Ptr<u8> buffer, u32 flags)) {
    constexpr u32 kPool = &g_08D41AD0;
    constexpr u32 kHead = &g_08D42018;
    constexpr u32 kLogFlag = &g_08CDFB3C;
    GT_FRAME(0x20u);
    auto log = [&](u32 line, u32 text, u32 detail) {
        if ((word(game, kLogFlag) & 1u) != 0u) {
            func_08AD83B8(game, g_08CDFB40->f0, text_08C91F50, line, text, detail);
        }
    };
    auto fail = [&]() -> u32 {
        func_08AD85C8(game, 0u);
        platform::signal_semaphore(game, word(game, kPool + 0x538u), 1);
        return 0xFFFFFFFFu;
    };
    if (kind - 1u >= 2u) {
        log(0x1094u, text_08C92688, kind);
        return 0xFFFFFFFFu;
    }
    platform::wait_semaphore(game, word(game, kPool + 0x538u), 1, 0u);
    u32 entry;
    if (static_cast<s32>(index) < 0) {
        const Ptr<Object_08AF0508_anchor> fallback = word(game, kPool + 0x55Cu);
        entry = signed_of(fallback->f8) < 0 ? 0u : fallback.address;
        if (entry == 0u) {
            log(0x10A2u, text_08C92678, 0u);
            return fail();
        }
    } else {
        if (!(static_cast<s32>(index) < s32_at(game, kPool + 0x544u))) {
            log(0x10B8u, text_08C92658, index);
            return fail();
        }
        entry = word(game, kPool + 0x540u) + (index << 6);
        if ((Ptr<Object_08AF0508_anchor>(entry)->fC & 1u) != 0u) {
            log(0x10AFu, text_08C92638, index);
            return fail();
        }
    }
    if (buffer == 0u) {
        buffer = func_08AD84B4(game, flags, 1u);
        if (buffer == 0u) {
            log(0x10C2u, text_08C92618, flags);
            return fail();
        }
    }
    const Ptr<Object_08AF0508_anchor> first = Ptr<Object_08AF0508_anchor>(entry)->f0;
    flags &= ~3u;
    Ptr<Object_08AF0508_anchor>(entry)->f24 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f30 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f34 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f38 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->fC = 1u;
    Ptr<Object_08AF0508_anchor>(entry)->f10 = kind;
    Ptr<Object_08AF0508_anchor>(entry)->f16 = 0x1000u;
    Ptr<Object_08AF0508_anchor>(entry)->f1C = buffer;
    Ptr<Object_08AF0508_anchor>(entry)->f20 = flags;
    Ptr<Object_08AF0508_anchor>(entry)->f14 = 0x1000u;
    Ptr<Object_08AF0508_anchor>(entry)->f28 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f2C = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f11 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f3C = 0u;
    if (first != entry) {
        first->f4 = Ptr<Object_08AF0508_anchor>(entry)->f4;
        const Ptr<Object_08AF0508_anchor> previous = Ptr<Object_08AF0508_anchor>(entry)->f4;
        Ptr<Object_08AF0508_anchor>(entry)->f4 = entry;
        previous->f0 = first;
        Ptr<Object_08AF0508_anchor>(entry)->f0 = entry;
    }
    const Ptr<Object_08AF0508_anchor> head = word(game, kHead);
    Ptr<Object_08AF0508_anchor>(entry)->f4 = kHead;
    head->f4 = entry;
    const Ptr<Object_08AF0508_anchor> anchor = Ptr<Object_08AF0508_anchor>(entry)->f4;
    Ptr<Object_08AF0508_anchor>(entry)->f0 = head;
    anchor->f0 = entry;
    platform::signal_semaphore(game, word(game, kHead - 0x10u), 1);
    return Ptr<Object_08AF0508_anchor>(entry)->f8;
}

// func_08AF07C8(id, wait): stops the channel func_08AEFD90(id, 0) finds: its +0x38 = 1 inside func_08AEB808 /
// func_08AEB82C; waits (func_08C7A988(10000)) while +0x3C is positive; with wait, while +0x24 is positive the Sony stub
// func_08C7AA10(the handle at 0x08D4200C, 1 << +8, 0x20, 0, 0) waits on it. Then under the semaphore 0x08D42008
// (func_08C7AA20 / func_08C7AA08) its buffer +0x18 is freed (func_08AD85C8), the fields +0xC..+0x2C are cleared and the
// node moves from its list to the free list at 0x08D42028.
GT_FUNCTION(0x08AF07C8u, func_08AF07C8, Word, (Game &game, u32 a0, u32 wait)) {
    constexpr u32 kFree = &g_08D42028;
    GT_FRAME(0x20u);
    const Ptr<Object_08AEFCF0> channel = func_08AEFD90(game, a0, 0u);
    if (channel == 0u) return channel;
    func_08AEB808(game);
    channel->f38 = 1u;
    func_08AEB82C(game);
    while (signed_of(channel->f3C) > 0) platform::delay_thread(game, 10000u);
    if (wait != 0u && signed_of(channel->f24) > 0) {
        do {
            platform::wait_event_flag(game, g_08D4200C, 1u << (channel->f8 & 31u), 0x20u, 0u, 0u);
        } while (signed_of(channel->f24) > 0);
    }
    platform::wait_semaphore(game, g_08D42008, 1, 0u);
    func_08AD85C8(game, channel->f18);
    const Ptr<Object_08AEFCF0> next = channel->f0;
    channel->f10 = 0u;
    channel->f14 = 0u;
    channel->f16 = 0u;
    for (u32 offset = 0x18u; offset <= 0x2Cu; offset += 4u) put(game, channel + offset, 0u);
    channel->fC = 0u;
    if (next != channel) {
        next->f4 = channel->f4;
        const Ptr<Object_08AEFCF0> prev = channel->f4;
        channel->f4 = channel;
        prev->f0 = next;
        channel->f0 = channel;
    }
    const Ptr<Object_08AEFCF0> head = word(game, kFree);
    channel->f4 = kFree;
    head->f4 = channel;
    const Ptr<Object_08AEFCF0> back = channel->f4;
    channel->f0 = head;
    back->f0 = channel;
    return platform::signal_semaphore(game, g_08D42008, 1);
}

GT_FUNCTION(0x08AF09E0u, func_08AF09E0, Word, (Game &game, u32 self, s32 width, s32 height, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08AEFCF0> obj = func_08AEFD90(game, self, text_08C92358);
    if (obj == 0u) {
        return obj;
    }
    if ((result = func_08AEFCF0(game, obj)) == 0u) {
        return result;
    }
    // min(arg, 0x80), or 0 when the argument is negative; each is shifted left by 5 and stored as a half.
    s32 hi = (width < 0x80 ? width : 0x80);
    if (width < 0) {
        hi = 0;
    }
    s32 lo = (height < 0x80 ? height : 0x80);
    if (height < 0) {
        lo = 0;
    }
    obj->f14 = static_cast<u32>(hi) << 5;
    obj->f16 = static_cast<u32>(lo) << 5;
    return func_08AEFD48(game, obj);
}

// Writes up to `wanted` units from `buffer` (may be null) into the ring of channel `channel`, waiting for free room when `check` is set.
// Errors (logged when bit 0 of [0x08CDFB3C] is set): the record's byte 0x11 is set, or `wanted` exceeds the ring's size.
GT_FUNCTION(0x08AF0B78u, func_08AF0B78, Void, (Game &game, u32 channel, u32 buffer, u32 wanted, u32 check)) {
    GT_FRAME(0x20u);
    constexpr Ptr<Object_08AF0B78_globals> globals = pointer_cast<Object_08AF0B78_globals>(&g_08D41AD0);
    const Ptr<Object_08AEFCF0> record = func_08AEFD90(game, static_cast<s32>(channel), text_08C926C4);
    if (record == 0u) return;
    if (func_08AEFCF0(game, record) == 0u) return;
    if (record->f11 != 0) {
        func_08AEFD48(game, record);
        if ((g_08CDFB3C->f0 & 1u) != 0u) {
            func_08AD83B8(game, g_08CDFB40->f0, text_08C91F50, 0x1178u, text_08C926EC, channel);
        }
        return;
    }
    if (check != 0u) {
        const u32 size = record->f20;
        if (signed_of(size) < signed_of(wanted)) {
            func_08AEFD48(game, record);
            if ((g_08CDFB3C->f0 & 1u) != 0u) {
                const u32 log = g_08CDFB40->f0;
                func_08AD83B8(game, log, text_08C91F50, 0x1183u, text_08C926CC, u32(record->f20), wanted);
            }
            return;
        }
        if (signed_of(size - record->f24) < signed_of(wanted)) {
            do {
                const u32 flag = 1u << (record->f8 & 31u);
                platform::wait_event_flag(game, globals->f53C, flag, 0x20u, 0u, 0u);
            } while (signed_of(record->f20 - record->f24) < signed_of(wanted));
        }
    }
    u32 count = wanted;
    if (signed_of(wanted) >= signed_of(func_08AF0978(game, channel))) count = func_08AF0978(game, channel);
    u32 done = 0u;
    if (signed_of(count) > 0) {
        do {
            const u32 head = record->f28;
            const u32 room = record->f20 - head;
            const u32 left = count - done;
            const u32 chunk = signed_of(room) < signed_of(left) ? room : left;
            const Ptr<u8> source = buffer + done;
            done += chunk;
            if (buffer != 0u) gt_libc_memcpy(game, record->f1C + head, source, chunk);
            platform::wait_semaphore(game, globals->f538, 1, 0u);
            const u32 sum = record->f28 + chunk;
            const u32 size = record->f20;
            record->f24 += chunk;
            record->f28 = static_cast<u32>(remainder(signed_of(sum), signed_of(size)));
            platform::signal_semaphore(game, globals->f538, 1);
        } while (signed_of(done) < signed_of(count));
    }
    func_08AEFD48(game, record);
}

// Finds the named object and, if it accepts it, flags and starts it.
GT_FUNCTION(0x08AF0DC8u, func_08AF0DC8, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08AEFCF0> object = func_08AEFD90(game, a0, text_08C92710);
    if (object == 0u) return object;
    if ((result = func_08AEFCF0(game, object)) == 0u) return result;
    object->f11 = 1u;
    return func_08AEFD48(game, object);
}

// Reads a 64-bit value of an entry under the semaphore.
GT_FUNCTION(0x08AF0E20u, func_08AF0E20, DoubleWord, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AF0E20_found> found = func_08AEFD90(game, self, text_08C9271C);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (found != 0u) {
        platform::wait_semaphore(game, g_08D42008, 1, 0u);
        high = found->f34;
        low = found->f30;
        platform::signal_semaphore(game, g_08D42008, 1);
    }
    return pair(low, high);
}

// Table interpolation: the low 12 bits of a0 are a phase; phase >> 3 indexes a table of signed halfwords at 0x08CE019C
// and phase & 7 blends the two neighbours, low + ((high - low) * fraction >> 3). The table is read as is below 0x800
// (from 0x400 on, from the next entries), negated from 0x800 and read from the far end from 0xC00 on, as the original's
// four ranges do.
GT_FUNCTION(0x08AF0E9Cu, func_08AF0E9C, Word, (Game &game, u32 a0)) {
    constexpr Ptr<u16> table = table_08CE019C;
    const u32 phase = a0 & 0xFFFu;
    const u32 index = phase >> 3;
    const u32 fraction = phase & 7u;
    u32 low = 0u;
    u32 high = 0u;
    if (phase < 0x400u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index])));
        high = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index + 1u])));
    } else if (phase < 0x800u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0x100u - index])));
        high = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0xFFu - index])));
    } else if (phase < 0xC00u) {
        low = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index - 0x100u])));
        high = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index - 0xFFu])));
    } else {
        low = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0x200u - index])));
        high = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0x1FFu - index])));
    }
    return low + static_cast<u32>(static_cast<s32>(((high - low) * fraction)) >> 3);
}

GT_FUNCTION(0x08AF0F80u, func_08AF0F80, Word, (Game &game, float f0, float f1, float f2)) {
    return render::translate(game, f0, f1, f2);
}

GT_FUNCTION(0x08AF0F88u, func_08AF0F88, Word, (Game &game, float f0)) {
    return render::rotate_x(game, f0);
}

GT_FUNCTION(0x08AF0F90u, func_08AF0F90, Word, (Game &game, float f0)) {
    return render::rotate_y(game, f0);
}

GT_FUNCTION(0x08AF0F98u, func_08AF0F98, Word, (Game &game, float f0)) {
    return render::rotate_z(game, f0);
}

GT_FUNCTION(0x08AF0FA0u, func_08AF0FA0, Word, (Game &game, u32 a0)) {
    return render::multiply_matrix(game, a0);
}

GT_FUNCTION(0x08AF0FA8u, func_08AF0FA8, Word, (Game &game)) {
    return render::push_matrix(game);
}

GT_FUNCTION(0x08AF0FB0u, func_08AF0FB0, Word, (Game &game)) {
    return render::pop_matrix(game);
}

// Position of a value inside a symmetric range, mapped to 0..1.
GT_FUNCTION(0x08AF0FB8u, func_08AF0FB8, Float, (Game &game, u32 handle)) {
    GT_FRAME(0x30u);
    render::transform_point_with(game, 4u, frame.at(0xCu), handle, 0u, 0u);
    const float half_range = float_at(game, frame.at(0x18u));
    const float position = float_at(game, frame.at(0x14u));
    float result = 0.0f;
    if (!(position < -half_range)) {
        float ratio = hot::psp_mul(position / half_range, 0.5f) + 0.5f;
        if (!(0.0f < ratio)) ratio = 0.0f;
        result = ratio < 1.0f ? ratio : 1.0f;
    }
    return result;
}

GT_FUNCTION(0x08AF1060u, func_08AF1060, Word, (Game &game, u32 a0)) {
    return render::take_vertices(game, a0);
}

// 0x08AF1068 (a0 = a pair of words, a1 = an argument, a2 = a mode byte): a non-zero mode converts the pair with
// 0x08C3EACC(frame + 4, frame, a1, a1), mode 0 with 0x08C3EB78(word, second word, a1).
GT_FUNCTION(0x08AF1068u, func_08AF1068, Word, (Game &game, Ptr<Object_08AF1068> self, Ptr<Object_08AF1068_1> argument_value, u32 a2)) {
    const bool mode = (a2 & 0xFFu) != 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08C3EACC, local_4, 4u);
    if (mode) {
        local_0 = self->f0;
        local_4.f0 = self->f4;
        return func_08C3EACC(game, &local_4, &local_0, argument_value);
    } else {
        return func_08C3EB78(game, self->f0, self->f4, argument_value);
    }
}

// 0x08AF10C4: writes the record (a1 as a word, f12 as a float) at the cursor word(a0 + 4) and advances the cursor by 8. When the cursor
// equals word(a0 + 8) it calls 0x08C3EBD8 instead; a null cursor is advanced without a write.
GT_FUNCTION(0x08AF10C4u, func_08AF10C4, Word, (Game &game, Ptr<Object_08AF10C4> self, u32 value, float f0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C3EBD8_2, local_0, 0u);
    Ptr<Object_08C3EB40_1> cursor = pointer_cast<Object_08C3EB40_1>(self->f4);
    const u32 end = self->f8;
    local_0.f4 = bits_of(f0);
    local_0.f0 = value;
    if (cursor == end) {
        return func_08C3EBD8(game, self, cursor, &local_0);
    }
    const u32 amount = local_0.f4;
    if (cursor != 0u) {
        cursor->f0 = value;
        cursor->f4 = amount;
        cursor = pointer_cast<Object_08C3EB40_1>(self->f4);
    }
    ++cursor;
    self->f4 = pointer_cast<Object_08C3E840_1>(cursor);
    return amount;
}

GT_FUNCTION(0x08AF11A0u, func_08AF11A0, Void, (Game &game, Ptr<Object_08AF11A0> self, u32 value)) {
    const Ptr<Object_08AF12D0_result> inner = self->f4;
    inner->f320 = value;
}

// Clears five words of the object at +4.
GT_FUNCTION(0x08AF11ACu, func_08AF11AC, Word, (Game &game, Ptr<Object_08AF11AC> a0)) {
    const Ptr<Object_08AF11AC_result> object = a0->f4;
    object->f2A8 = 0u;
    object->f298 = 0u;
    object->f29C = 0u;
    object->f2A0 = 0u;
    object->f2A4 = 0u;
    return object;
}

// Looks a key up in a table of 20-byte entries and returns the entry's value, or 0.
GT_FUNCTION(0x08AF11C8u, func_08AF11C8, Word, (Game &game, Ptr<Object_08AF11C8> self, u32 key)) {
    const Ptr<Object_08AF11C8_first> first = self->f4;
    const s32 count = static_cast<s32>(first->f298);
    u32 result = 0u;
    if (count > 0) {
        if (key == first->f18[0u].f8) {
            result = first->f18[0u].f0;
        } else {
            for (s32 index = 1; index < count; ++index) {
                const u32 entry = self->f4 + static_cast<u32>(index) * 20u;
                if (word(game, entry + 0x20u) == key) {
                    result = word(game, entry + 0x18u);
                    break;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08AF1248u, func_08AF1248, Word, (Game &game, Ptr<Object_08AF11A0> a0)) {
    Ptr<Object_08AF12D0_result> kept_v1 = 0u;
    kept_v1 = a0->f4;
    return word(game, kept_v1 + 688u);
}

// func_08AF1254(this, value): this->ptr4's +0x2B0 = value and its byte +0x310 cleared.
GT_FUNCTION(0x08AF1254u, func_08AF1254, Void, (Game &game, Ptr<Object_08AF11A0> a0, u32 a1)) {
    a0->f4->f2B0 = a1;
    a0->f4->f310 = 0u;
}

// Field 0x2B4u of the object at +0x4.
GT_FUNCTION(0x08AF1268u, func_08AF1268, Word, (Game &game, Ptr<Object_08AF1268> a0)) {
    const Ptr<Object_08AF1268_object> object = a0->f4;
    return object->f2B4;
}

GT_FUNCTION(0x08AF1274u, func_08AF1274, Void, (Game &game, Ptr<Object_08AF11A0> a0, Ptr<Object_08AF1274_1> a1)) {
    const Ptr<Object_08AF12D0_result> object = a0->f4;
    object->f2B4 = a1;
}

// 0x08AF1280 (a0 = object): v0 = the word at +0x2B8 of the object the word at +4 points to.
GT_FUNCTION(0x08AF1280u, func_08AF1280, Word, (Game &game, Ptr<Object_08AF1280> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = a0->f4;
    return word(game, kept_v1 + 0x2B8u);
}

GT_FUNCTION(0x08AF128Cu, func_08AF128C, Void, (Game &game, Ptr<Object_08AF128C> self, u32 value)) {
    const Ptr<Object_08AF128C_inner> inner = self->f4;
    inner->f2B8 = value;
}

GT_FUNCTION(0x08AF1298u, func_08AF1298, Word, (Game &game, Ptr<Object_08AF1298> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = a0->f4;
    return word(game, kept_v1 + 700u);
}

// Setters through a member pointer: func_08AF12A4 / func_08AF1274 (object at +0x4, +0x2BC / +0x2B4);
// func_08AF2930 / func_08AF2858 / func_08AF284C (object at +0x0, +0x34 / +0x4 / +0x0).
GT_FUNCTION(0x08AF12A4u, func_08AF12A4, Void, (Game &game, Ptr<Object_08885F78_1> a0, u32 a1)) {
    const Ptr<Object_08AF1C40> object = a0->f4;
    object->f2BC = a1;
}

// func_08AF12B0(this, v) -> the bytes +0x311, +0x312, +0x313 of the object +0x4 = the byte v.
GT_FUNCTION(0x08AF12B0u, func_08AF12B0, Void, (Game &game, Ptr<Object_08AF11A0> a0, u32 a1)) {
    const u32 value = a1 & 255u;
    for (const u32 offset : {785u, 786u, 787u}) a0->f4->f0[offset] = value;
}

// func_08AF12EC(this, x, y, z): the floats +0x314..+0x31C of the object at +4 (read again for each store).
GT_FUNCTION(0x08AF12ECu, func_08AF12EC, Void, (Game &game, Ptr<Object_08AF11A0> a0, float f0, float f1, float f2)) {
    Ptr<Object_08AF12D0_result> object = a0->f4;
    object->f314[0u] = f0;
    object = a0->f4;
    object->f314[1u] = f1;
    object = a0->f4;
    object->f314[2u] = f2;
}

// func_08AF1308(this, float out[3]): the three floats at +0x314 of the object at +0x4.
GT_FUNCTION(0x08AF1308u, func_08AF1308, Void, (Game &game, Ptr<Object_08AF11A0> a0, Ptr<u32> a1)) {
    float kept_f0 = 0.0f;
    for (u32 i = 0; i < 3u; ++i) {
        const Ptr<Object_08AF12D0_result> object = a0->f4;
        kept_f0 = object->f314[i];
        a1[i] = std::bit_cast<u32>(kept_f0);
    }
}

GT_FUNCTION(0x08AF1330u, func_08AF1330, Word, (Game &game, Ptr<Object_08AF1330> self)) {
    const Ptr<Object_08AF1330_inner> inner = self->f4;
    return inner->f311;
}

GT_FUNCTION(0x08AF133Cu, func_08AF133C, Word, (Game &game, Ptr<Object_08AF133C> self)) {
    const Ptr<Object_08AF133C_inner> inner = self->f4;
    return inner->f312;
}

GT_FUNCTION(0x08AF1348u, func_08AF1348, Word, (Game &game, Ptr<Object_08AF1348> self)) {
    const Ptr<Object_08AF1348_inner> inner = self->f4;
    return inner->f313;
}

// Field 0x2A8u of the object at +0x4.
GT_FUNCTION(0x08AF1354u, func_08AF1354, Word, (Game &game, Ptr<Object_08AF1354> a0)) {
    const Ptr<Object_08AF1354_object> object = a0->f4;
    return object->f2A8;
}

GT_FUNCTION(0x08AF1360u, func_08AF1360, Word, (Game &game, Ptr<Object_08AF1360> self, u32 value)) {
    const Ptr<Object_08AF1360_result> inner = self->f4;
    inner->f2AC = value;
    return self->f4;
}

// Field 0x2ACu of the object at +0x4.
GT_FUNCTION(0x08AF136Cu, func_08AF136C, Word, (Game &game, Ptr<Object_08AF136C> a0)) {
    const Ptr<Object_08AF136C_object> object = a0->f4;
    return object->f2AC;
}

GT_FUNCTION(0x08AF1430u, func_08AF1430, Word, (Game &game, Ptr<Object_08AF1430> a0)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AF1430> self = a0;
        func_08AF1378(game, self->f4);
        return self->f4 + 0x2F0u;
    }
}

GT_FUNCTION(0x08AF1460u, func_08AF1460, Word, (Game &game, Ptr<Object_08AF1460> a0)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AF1460> self = a0;
        func_08AF1378(game, self->f4);
        return self->f4 + 0x300u;
    }
}

// func_08AF1490(this): clears the three words of every channel (count +0x298, 20-byte entries from
// +0x10, each through its +0x8 pointer) of the object at +0x4, then resets its cursor (+0xC/+0x10 =
// +0x4/+0x8, +0x14 = 0).
GT_FUNCTION(0x08AF1490u, func_08AF1490, Void, (Game &game, Ptr<Object_08AF1490> a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    const Ptr<Object_08AF1490_holder> holder = address_of(a0->f4);
    Ptr<Object_08AF1490_object> object = holder->f0;
    for (s32 i = 0; i < static_cast<s32>(object->f298); ++i) {
        const Ptr<Object_08AF1490_channel> channel = object->f18[i].f0;
        channel->f4 = 0u;
        channel->fC = 0u;
        channel->f8 = 0u;
        object = holder->f0;
    }
    object = holder->f0;
    answer = object->f4;
    kept_v1 = object->f8;
    object->f14 = 0u;
    object->fC = answer;
    object->f10 = kept_v1;
}

// Empty loop counting to the owner word at +0x298 (signed).
GT_FUNCTION(0x08AF1500u, func_08AF1500, DoubleWord, (Game &game, Ptr<Object_08AF1500> a0)) {
    const Ptr<Object_08AF1500_owner> owner = a0->f4;
    const u32 count = owner->f298;
    return pair(static_cast<s32>(count) > 0 ? count + 1u : 0u, count);
}

// func_08AF1524(self, view): draws the layers of a scene object with its state restored afterwards. fp = func_08AF26E4(view), saved1 = func_08AF293C(view), saved2 = func_08AF2954(view). Three tests of the view and the flags of d = self[4]: s3 = (func_08AF2834(view) != 0 && d[0x311] != 0), s2 = (func_08AF2840(view) != 0 && d[0x312] != 0), s5 = (func_08AF2840(view) != 0 && d[0x313] != 0). When one of the three bytes d[0x311 .. 0x313] is set: s3 gives render::set_colour_written(1, 1, 1, 1) and render::set_clear_colour(d[0x314], d[0x318], d[0x31C], 0.0f), s2 gives render::set_depth_written(1) and render::set_clear_depth(1.0f); func_08AF2864(view) and render::clear((s3 ? 2 : 0) | (s2 ? 4 : 0) | (s5 ? 0x10 : 0)). render::select_matrices(1), render::push_matrix(), render::select_matrices(0), render::push_matrix(); the camera c = func_08AF1248(self) (render::get_matrix(6, sp + 0x80, 0, 0) when it is not null); d[0x310] = 0 after func_08AF2828(view, self). Then for every layer i < d[0x298] (records of 20 bytes at d + 0x18) whose mask word r[8] shares a bit with d[0x2AC]: func_08AF2948(view, r[8]), func_08AF2960(view, r[0xC]); with a camera and r[0x11] set: render::select_matrices(1), the matrix of the virtual slot 8 of c into func_08B4E734(sp + 0xC0, sp + 0x40) and render::load_matrix(sp + 0xC0), render::select_matrices(0), slot 0xC of c into sp and func_08B4E734(sp + 0xC0, sp), render::load_matrix(sp + 0xC0); func_08AF2864(view); the overlay d[0x2B4] (when non-null and r[0x10] is set) gets slot 8(overlay, view); the layer object r[0] gets its slot 8 (r[0], view); func_08B5380C(). At the end render::select_matrices(1), render::pop_matrix(), render::select_matrices(0), render::load_matrix(sp + 0x80) with a camera, render::pop_matrix() and the view is restored: func_08AF2828(view, fp), func_08AF2948(view, saved1), func_08AF2960(view, saved2).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (call_set(rt, ctx, 0x08AF2834u, {view}) != 0u) s3 = byte_u(rt, word(rt, self + 4u) + 0x311u) != 0u ? 1u : 0u;`; `if (call_set(rt, ctx, 0x08AF2840u, {view}) != 0u) s2 = byte_u(rt, word(rt, self + 4u) + 0x312u) != 0u ? 1u : 0u;`; `if (call_set(rt, ctx, 0x08AF2840u, {view}) != 0u) s5 = byte_u(rt, word(rt, self + 4u) + 0x313u) != 0u ? 1u : 0u;`; `if (byte_u(rt, d0 + 0x311u) != 0u || byte_u(rt, d0 + 0x312u) != 0u || byte_u(rt, d0 + 0x313u) != 0u) {`; `if (s3 != 0u) {`; `if (s2 != 0u) {`; `const u32 mask = (s3 != 0u ? 2u : 0u) | (s2 != 0u ? 4u : 0u) | (s5 != 0u ? 0x10u : 0u);`; `if (camera != 0u) (void)call_set(rt, ctx, 0x08B56790u, {6u, frame.at(0x80u), 0u, 0u});`; `if (signed_of(layers) > 0) {`; `if (shared != 0u) {`; `if (camera != 0u && byte_u(rt, r + 0x11u) != 0u) {`; `if (overlay != 0u && byte_u(rt, r + 0x10u) != 0u) (void)call_set(rt, ctx, slot_of(rt, overlay, 8u), {overlay, view});`; `if (camera != 0u) (void)call_set(rt, ctx, 0x08B568DCu, {frame.at(0x80u)});`.
GT_FUNCTION(0x08AF1524u, func_08AF1524, Word, (Game &game, Ptr<Object_08AF11A0> self, Ptr<Object_08AF1524_1> view)) {
    GT_SHARED_FRAME(0x140u);
    GT_LOCAL(u32, local_100, 0x100u);
    GT_LOCAL(u32, local_104, 0x104u);
    const u32 fp = func_08AF26E4(game, pointer_cast<Object_08AF26E4>(view));
    const u32 saved1 = func_08AF293C(game, pointer_cast<Object_08AF293C>(view));
    local_100 = saved1;
    const u32 saved2 = func_08AF2954(game, pointer_cast<Object_08AF2954>(view));
    local_104 = saved2;
    u32 s3 = 0u;
    u32 s2 = 0u;
    u32 s5 = 0u;
    if (func_08AF2834(game, pointer_cast<Object_08AF2834>(view)) != 0u) s3 = self->f4->f311 != 0u ? 1u : 0u;
    if (func_08AF2840(game, pointer_cast<Object_08AF2840>(view)) != 0u) s2 = self->f4->f312 != 0u ? 1u : 0u;
    if (func_08AF2840(game, pointer_cast<Object_08AF2840>(view)) != 0u) s5 = self->f4->f313 != 0u ? 1u : 0u;
    const Ptr<Object_08AF12D0_result> d0 = self->f4;
    if (d0->f311 != 0u || d0->f312 != 0u || d0->f313 != 0u) {
        if (s3 != 0u) {
            render::set_colour_written(game, 1u, 1u, 1u, 1u);
            const Ptr<Object_08AF12D0_result> d = self->f4;
            render::set_clear_colour(game, d->f314[0u], d->f314[1u], d->f314[2u], 0.0f);
        }
        if (s2 != 0u) {
            render::set_depth_written(game, 1u);
            render::set_clear_depth(game, 1.0f);
        }
        func_08AF2864(game, pointer_cast<Object_08AF2864>(view));
        const u32 mask = (s3 != 0u ? 2u : 0u) | (s2 != 0u ? 4u : 0u) | (s5 != 0u ? 0x10u : 0u);
        render::clear(game, mask);
    }
    render::select_matrices(game, 1u);
    render::push_matrix(game);
    render::select_matrices(game, 0u);
    render::push_matrix(game);
    const Ptr<Object_08AF1248_result> camera = func_08AF1248(game, self);
    if (camera != 0u) (void)render::get_matrix(game, 6u, frame.at(0x80u), 0u, 0u);
    const Ptr<Object_08AF12D0_result> d1 = self->f4;
    d1->f310 = 0u;
    func_08AF2828(game, view, self);
    const Ptr<Object_08AF12D0_result> d2 = self->f4;
    const u32 layers = d2->f298;
    if (signed_of(layers) > 0) {
        Ptr<Object_08AF12D0_result> a0 = d2;
        for (u32 i = 0u; i != layers;) {
            const Ptr<Object_08AF1524_r> r = address_of(a0->f18[i]);
            const u32 shared = a0->f2AC & r->f8;
            const u32 mask_word = r->f8;
            ++i;
            if (shared != 0u) {
                func_08AF2948(game, view, mask_word);
                func_08AF2960(game, view, r->fC);
                if (camera != 0u && r->f11 != 0u) {
                    const u32 small = frame.at(0x40u);
                    const u32 big = frame.at(0xC0u);
                    render::select_matrices(game, 1u);
                    call_pointer(game, camera->f0->f8, {small, camera});
                    func_08B4E734(game, big, small);
                    render::load_matrix(game, big);
                    render::select_matrices(game, 0u);
                    call_pointer(game, camera->f0->fC, {frame.at(0u), camera});
                    func_08B4E734(game, big, frame.at(0u));
                    render::load_matrix(game, big);
                }
                func_08AF2864(game, pointer_cast<Object_08AF2864>(view));
                const Ptr<Object_08AF1274_1> overlay = self->f4->f2B4;
                if (overlay != 0u && r->f10 != 0u) (void)call_address(game, overlay->f0->f8, {overlay, view});
                const Ptr<Object_08AF1524_object> object = r->f0;
                call_pointer(game, object->f0->f8, {object, view});
                func_08B5380C(game);
            }
            a0 = self->f4;
        }
    }
    render::select_matrices(game, 1u);
    render::pop_matrix(game);
    render::select_matrices(game, 0u);
    if (camera != 0u) (void)render::load_matrix(game, frame.at(0x80u));
    render::pop_matrix(game);
    func_08AF2828(game, view, fp);
    func_08AF2948(game, view, local_100);
    return func_08AF2960(game, view, local_104);
}

GT_FUNCTION(0x08AF1DC8u, func_08AF1DC8, Void, (Game &game, Ptr<Object_08885F78_1> self, u32 a1, u32 a2)) {
    func_08AF1C40(game, self->f4, a1, a2);
}

// func_08AF1DE0 with other constants:
GT_FUNCTION(0x08AF1DD0u, func_08AF1DD0, Void, (Game &game, Ptr<Object_08AF1DD0> a0, u32 a1, u32 a2)) {
    const Ptr<Object_08AF1C40> state = a0->f4;
    func_08AF1C40(game, state, a1, state->f2A4 & a2);
}

// func_08AF1DE0(this, a, mask): func_08AF1C40(this->ptr4, a, ptr4's mask at +0x2A0 & mask).
GT_FUNCTION(0x08AF1DE0u, func_08AF1DE0, Void, (Game &game, Ptr<Object_08AF1DE0> a0, u32 a1, u32 a2)) {
    const Ptr<Object_08AF1C40> state = a0->f4;
    func_08AF1C40(game, state, a1, state->f2A0 & a2);
}

// func_08AF1DF0(this): after func_08AF1490, the +0x4 block's list is emptied (+0x4..+0x14 cleared) and its
// nodes freed (func_08B35254, next +0x84) along with the first node's chain (next +0x80); then the
// block's +0x2B0..+0x2BC are cleared.
GT_FUNCTION(0x08AF1DF0u, func_08AF1DF0, Void, (Game &game, Ptr<Object_08AF1DF0> self)) {
    GT_FRAME(0x10u);
    (void)func_08AF1490(game, pointer_cast<Object_08AF1490>(self));
    const Ptr<Object_08AF1DF0_block> block = self->f4;
    Ptr<Object_08AF1DF0_next> node = block->f4;
    for (const u32 at : {20u, 8u, 4u, 16u, 12u}) put(game, block + at, 0u);
    if (node != 0u) {
        for (Ptr<Object_08AF1DF0_link> link = node->f80; link != 0u;) {
            const Ptr<Object_08AF1DF0_link> next = link->f80;
            (void)gt_libc_free(game, link);
            link = next;
        }
        while (node != 0u) {
            const Ptr<Object_08AF1DF0_next> next = node->f84;
            (void)gt_libc_free(game, node);
            node = next;
        }
    }
    for (const u32 at : {688u, 692u, 696u, 700u}) put(game, self->f4 + at, 0u);
}

// 0x08AF1E98 (a0 = self): vtable 0x08CD7000; a 0x330-byte block from 0x08B62344 with +4..+0x14 zero, 0x20 records of
// three zero words at +0x18 (step 0x14), -1 at +0x2AC, 1 at +0x313, 0x08CB4AA8 at +0x320, the zero words down to
// +0x2BC and the bytes / words at +0x310..+0x31C; stored at self+4, self+8 = 0x08D77278. The guarded 0x08D77270 global
// (vtable 0x08CD7018 at 0x08D77278) initialized once. v0: the `lui` half 0x08D70000, or 0x08B64494's answer when it
// initialized (the `lui 0x4D` value is overwritten by that call).
GT_FUNCTION(0x08AF1E98u, func_08AF1E98, Word, (Game &game, Ptr<Object_08AF11A0> self)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CD7000;
    const Ptr<Object_08AF12D0_result> block = static_cast<u32>(func_08B62344(game, 0x330u));
    block->f4 = 0u;
    block->f8 = 0u;
    block->fC = 0u;
    block->f10 = 0u;
    block->f14 = 0u;
    Ptr<Object_08AF1524_r> record = address_of(block->f18[0u]);
    for (u32 i = 0x20u; i != 0u; i -= 1u) {
        record->f0 = 0u;
        record->f4.f0 = 0u;
        record->f8 = 0u;
        ++record;
    }
    block->f2AC = 0xFFFFFFFFu;
    block->f313 = 1u;
    block->f320 = text_08CB4AA8;
    block->f298 = 0u;
    block->f29C = 0u;
    block->f2A0 = 0u;
    block->f2A4 = 0u;
    block->f2A8 = 0u;
    block->f2B0 = 0u;
    block->f2B4 = 0u;
    block->f2B8 = 0u;
    block->f2BC = 0u;
    block->f310 = 0u;
    block->f311 = 1u;
    block->f312 = 1u;
    block->f314[2u] = 0.0f;
    block->f314[1u] = 0.0f;
    block->f314[0u] = 0.0f;
    self->f4 = block;
    u32 answer = ((0x08D77278u + 0x8000u) & 0xFFFF0000u);
    if (g_08D77270 == 0) {
        if (static_cast<u32>(func_08B6441C(game, &g_08D77270)) != 0u) {
            g_08D77278 = methods_08CD7018;
            answer = static_cast<u32>(func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D77270)));
        }
    }
    self->f8 = &g_08D77278;
    return answer;
}

GT_FUNCTION(0x08AF20E8u, func_08AF20E8, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = methods_08CBFE70;
    return methods_08CBFE70;
}

GT_FUNCTION(0x08AF20F8u, func_08AF20F8, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = methods_08CBFE70;
    return methods_08CBFE70;
}

GT_FUNCTION(0x08AF2108u, func_08AF2108, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE70;
    func_08B64654(game, self);
}

// Jumps to the float formatter with swapped arguments and a zero value.
GT_FUNCTION(0x08AF2118u, func_08AF2118, Word, (Game &game, u32 first, Ptr<Object_08909B30_1> a1)) {
    const float next_f0 = 0.0f;
    return func_08AF2978(game, a1, first, next_f0);
}

// func_089293E4 with other constants:
GT_FUNCTION(0x08AF212Cu, func_08AF212C, Void, (Game &game, u32, Ptr<Object_08AF212C_1> out)) {
    out->f8 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
}

// func_08AF213C(a, b): the virtual +0x10 of a fills a local, func_08AF2758(b, &local) gives x, then
// func_08AF2978(b, a, x).
GT_FUNCTION(0x08AF213Cu, func_08AF213C, Word, (Game &game, Ptr<Object_08AF213C> a, Ptr<Object_08909B30_1> b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector3, local_0, 0u);
    call_pointer(game, a->f0->f10, {a, address_of(local_0)});
    const float x = func_08AF2758(game, b, &local_0);
    return func_08AF2978(game, b, a, x);
}

GT_FUNCTION(0x08AF2194u, func_08AF2194, Void, (Game &)) {
}

// func_08AF22A4(this, x): func_08AF24B0(this, x) at the offset +0x18/+0x1C — directly when it is (0, 1),
// else with the offset applied around it: to the camera func_08AF2840(x) gives (func_08AFA404, restored
// after), or to the GU offset (render::set_depth_range, the previous one from render::get_depth_range restored after).
GT_FUNCTION(0x08AF22A4u, func_08AF22A4, Void, (Game &game, Ptr<Object_08AF22A4> self, Ptr<Object_08AF1068_1> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (self->f18 == 0.0f && self->f1C == 1.0f) {
        func_08AF24B0(game, pointer_cast<Object_08AF23FC>(self), x);
        return;
    }
    const Ptr<Object_08AFA404> camera = func_08AF2840(game, pointer_cast<Object_08AF2840>(x));
    if (camera == 0u) {
        (void)render::get_depth_range(game, &local_0, &local_4);
        (void)render::set_depth_range(game, self->f18, self->f1C);
        (void)func_08AF24B0(game, pointer_cast<Object_08AF23FC>(self), x);
        render::set_depth_range(game, float_of(local_0), float_of(local_4));
        return;
    }
    const float saved_x = camera->f20, saved_y = camera->f24;
    (void)func_08AFA404(game, camera, self->f18, self->f1C);
    (void)render::set_depth_range(game, self->f18, self->f1C);
    (void)func_08AF24B0(game, pointer_cast<Object_08AF23FC>(self), x);
    func_08AFA404(game, camera, saved_x, saved_y);
}

// Stores two bytes at +0x14 and +0x15.
GT_FUNCTION(0x08AF23B4u, func_08AF23B4, Void, (Game &game, Ptr<Object_08AF23B4> self, u32 a1, u32 a2)) {
    self->f15 = static_cast<u8>(a2);
    self->f14 = static_cast<u8>(a1);
}

// func_08AF23C0(this, arg) -> func_08C3F490(&{+0x4, 0}, &{0, +0x8}, arg): two local pairs built from
// this.
GT_FUNCTION(0x08AF23C0u, func_08AF23C0, Word, (Game &game, Ptr<Object_08AF23C0> self, Ptr<Object_08AF1068_1> arg)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), self->f8);
    put(game, frame.at(0x8u), self->f4);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x0u), 0u);
    return func_08C3F490(game, frame.at(0x8u), frame.at(0x0u), arg);
}

// func_08AF24B0(this, x): func_08AFBEF4(this) when func_08AF2A98(x) is non-zero, func_08AF23FC(this, x), then func_08AF8490 (tail call).
GT_FUNCTION(0x08AF24B0u, func_08AF24B0, Void, (Game &game, Ptr<Object_08AF23FC> self, Ptr<Object_08AF1068_1> x)) {
    {
        GT_FRAME(0x10u);
        if (func_08AF2A98(game, x) != 0u) (void)func_08AFBEF4(game);
        (void)func_08AF23FC(game, self, x);
    }
    func_08AF8490(game);
}

// func_08AF2640(this) -> func_08C3F598(this + 4, the words at +0x4 and +0x8).
GT_FUNCTION(0x08AF2640u, func_08AF2640, Void, (Game &game, Ptr<Object_08AF2640> self)) {
    func_08C3F598(game, address_of(self->f4), self->f4.f0, self->f4.f4);
}

GT_FUNCTION(0x08AF26A8u, func_08AF26A8, Void, (Game &)) {
}

GT_FUNCTION(0x08AF26C0u, func_08AF26C0, Void, (Game &game, Ptr<Object_08AF1068_1> a0, float f0)) {
    const Ptr<Object_08AF26C0_object> object = pointer_cast<Object_08AF26C0_object>(a0->f0);
    object->f50 = f0;
}

GT_FUNCTION(0x08AF26CCu, func_08AF26CC, Word, (Game &game, Ptr<Object_08AF26CC> self)) {
    const Ptr<Object_08AF26CC_inner> inner = self->f0;
    return inner->f54;
}

GT_FUNCTION(0x08AF26D8u, func_08AF26D8, Word, (Game &game, Ptr<Object_08AF26D8> a0, u32 a1)) {
    Ptr<Object_08AF26D8_result> result = 0u;
    Ptr<Object_08AF26D8_result> answer = 0u;
    answer = a0->f0; result = answer;
    answer->f54 = static_cast<u8>(a1);
    return result;
}

GT_FUNCTION(0x08AF26E4u, func_08AF26E4, Word, (Game &game, Ptr<Object_08AF26E4> self)) {
    return self->f0->f10;
}

// func_08AF26F0() -> func_08AF1430(the active object), or 0 when there is none.
GT_FUNCTION(0x08AF26F0u, func_08AF26F0, Word, (Game &game, u32 a0)) {
    u32 active;
    {
        GT_FRAME(0x10u);
        active = func_08AF26E4(game, a0);
    }
    if (active != 0u) {
        return func_08AF1430(game, active);
    }
    return 0u;
}

GT_FUNCTION(0x08AF27B4u, func_08AF27B4, Word, (Game &game, Ptr<Object_08AF27B4> self)) {
    return self->f0->f10;
}

// func_08AF27C0() -> func_08AF1298(func_08AF27B4()), or 0 when there is no object.
GT_FUNCTION(0x08AF27C0u, func_08AF27C0, Word, (Game &game, Ptr<Object_0889BAB0_1> a0)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08AF27B4(game, pointer_cast<Object_08AF27B4>(a0));
    }
    if (object != 0u) {
        return func_08AF1298(game, object);
    }
    return 0u;
}

// 0x08AF27F4 (a0 = object): 0x08AF27B4(a0) gives an object whose word +4 has the answer at +0x2B8 via 0x08AF1280;
// a null answer gives v0 = 0.
GT_FUNCTION(0x08AF27F4u, func_08AF27F4, Word, (Game &game, u32 a0)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = func_08AF27B4(game, a0);
    }
    if (found == 0u) {
        return 0u;
    }
    return func_08AF1280(game, found);
}

GT_FUNCTION(0x08AF2828u, func_08AF2828, Void, (Game &game, Ptr<Object_08AF1524_1> self, u32 value)) {
    const Ptr<Object_08AF1524_result> inner = self->f0;
    inner->f10 = value;
}

GT_FUNCTION(0x08AF2834u, func_08AF2834, Word, (Game &game, Ptr<Object_08AF2834> self)) {
    return self->f0->f0;
}

GT_FUNCTION(0x08AF2840u, func_08AF2840, Word, (Game &game, Ptr<Object_08AF2840> self)) {
    return self->f0->f4;
}

GT_FUNCTION(0x08AF284Cu, func_08AF284C, Void, (Game &game, Ptr<Object_0889973C_1> a0, u32 a1)) {
    const Ptr<Object_08AF284C_object> object = a0->f0;
    object->f0 = a1;
}

GT_FUNCTION(0x08AF2858u, func_08AF2858, Void, (Game &game, Ptr<Object_0889973C_1> a0, u32 a1)) {
    const Ptr<Object_08AF284C_object> object = a0->f0;
    object->f4 = a1;
}

GT_FUNCTION(0x08AF28F4u, func_08AF28F4, Word, (Game &game, Ptr<Object_08AF28F4> self)) {
    return self->f0->f8;
}

GT_FUNCTION(0x08AF2900u, func_08AF2900, Word, (Game &game, Ptr<Object_08AF2900> self, u32 value)) {
    const Ptr<Object_08AF2900_result> inner = self->f0;
    inner->f8 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF290Cu, func_08AF290C, Word, (Game &game, Ptr<Object_08AF290C> self)) {
    return self->f0->fC;
}

GT_FUNCTION(0x08AF2918u, func_08AF2918, Word, (Game &game, Ptr<Object_08AF2918> self, u32 value)) {
    const Ptr<Object_08AF2918_result> inner = self->f0;
    inner->fC = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2924u, func_08AF2924, Word, (Game &game, Ptr<Object_08AF2924> self)) {
    return self->f0->f34;
}

GT_FUNCTION(0x08AF2930u, func_08AF2930, Void, (Game &game, Ptr<Object_0889973C_1> a0, u32 a1)) {
    const Ptr<Object_08AF284C_object> object = a0->f0;
    object->f34 = a1;
}

GT_FUNCTION(0x08AF293Cu, func_08AF293C, Word, (Game &game, Ptr<Object_08AF293C> self)) {
    return self->f0->f38;
}

GT_FUNCTION(0x08AF2948u, func_08AF2948, Void, (Game &game, Ptr<Object_08AF1524_1> self, u32 value)) {
    const Ptr<Object_08AF1524_result> inner = self->f0;
    inner->f38 = value;
}

GT_FUNCTION(0x08AF2954u, func_08AF2954, Word, (Game &game, Ptr<Object_08AF2954> self)) {
    return self->f0->f3C;
}

GT_FUNCTION(0x08AF2960u, func_08AF2960, Word, (Game &game, Ptr<Object_08AF1524_1> self, u32 value)) {
    const Ptr<Object_08AF1524_result> inner = self->f0;
    inner->f3C = value;
    return self->f0;
}

GT_FUNCTION(0x08AF296Cu, func_08AF296C, Word, (Game &game, Ptr<Object_08AF1068_1> self)) {
    return self->f0 + 64u;
}

// ---- 0x08AF2978: 0x08AF296C(*(a0)), then tail-call 0x08AF10C4(that, a1) with the original $f12. ----
GT_FUNCTION(0x08AF2978u, func_08AF2978, Word, (Game &game, Ptr<Object_08909B30_1> a0, u32 second, float f)) {
    const Ptr<Object_08AF1068_1> object = a0->f0;
    u32 value;
    {
        GT_FRAME(0x20u);
        value = func_08AF296C(game, object);
    }
    return func_08AF10C4(game, value, second, f);
}

GT_FUNCTION(0x08AF29B8u, func_08AF29B8, Void, (Game &game, Ptr<Object_08AF1068_1> a0, u32 a1)) {
    Ptr<Object_08AF29B8_answer> answer = 0u;
    answer = a0->f0;
    answer->f4C = static_cast<u8>(a1);
}

GT_FUNCTION(0x08AF29C4u, func_08AF29C4, Word, (Game &game, Ptr<Object_08AF1068_1> a0)) {
    Ptr<Object_08AF29B8_answer> kept_v1 = 0u;
    kept_v1 = a0->f0;
    return u8_at(game, kept_v1 + 76u);
}

GT_FUNCTION(0x08AF29D0u, func_08AF29D0, Word, (Game &game, Ptr<Object_08AF29D0> self)) {
    return self->f0->f14;
}

GT_FUNCTION(0x08AF29DCu, func_08AF29DC, Word, (Game &game, Ptr<Object_08AF29DC> self, u32 value)) {
    const Ptr<Object_08AF29DC_result> inner = self->f0;
    inner->f14 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF29E8u, func_08AF29E8, Float, (Game &game, Ptr<Object_08AF29E8> self)) {
    return self->f0->f18;
}

GT_FUNCTION(0x08AF29F4u, func_08AF29F4, Word, (Game &game, Ptr<Object_08AF29F4> self, float value)) {
    const Ptr<Object_08AF29F4_result> inner = self->f0;
    inner->f18 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2A00u, func_08AF2A00, Float, (Game &game, Ptr<Object_08AF2A00> self)) {
    return self->f0->f1C;
}

GT_FUNCTION(0x08AF2A0Cu, func_08AF2A0C, Word, (Game &game, Ptr<Object_08AF2A0C> self, float value)) {
    const Ptr<Object_08AF2A0C_result> inner = self->f0;
    inner->f1C = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2A18u, func_08AF2A18, Float, (Game &game, Ptr<Object_08AF2A18> self)) {
    return self->f0->f20;
}

GT_FUNCTION(0x08AF2A24u, func_08AF2A24, Word, (Game &game, Ptr<Object_08AF2A24> self, float value)) {
    const Ptr<Object_08AF2A24_result> inner = self->f0;
    inner->f20 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2A30u, func_08AF2A30, Word, (Game &game, Ptr<Object_08AF2A30> self)) {
    return self->f0->f24;
}

GT_FUNCTION(0x08AF2A3Cu, func_08AF2A3C, Word, (Game &game, Ptr<Object_08AF2A3C> self, u32 value)) {
    const Ptr<Object_08AF2A3C_result> inner = self->f0;
    inner->f24 = value;
    return self->f0;
}

// Copies three floats of the object behind a0 into three outputs.
GT_FUNCTION(0x08AF2A48u, func_08AF2A48, Void, (Game &game, Ptr<Object_08AF2A48> self, Ptr<Object_08AF2A48_1> out_x, Ptr<Object_08AF2A48_2> out_y, Ptr<float> out_z)) {
    out_x->f0 = self->f0->f28;
    out_y->f0 = self->f0->f2C;
    const Ptr<Object_08AF2A48_object> object = self->f0;
    const float z = object->f30;
    *out_z = z;
}

// func_08870448 with other constants:
GT_FUNCTION(0x08AF2A70u, func_08AF2A70, Word, (Game &game, Ptr<Object_08AF2A70> a0, float f0, float f1, float f2)) {
    const Ptr<Object_08AF2A70_result> holder = a0->f0;
    holder->f28 = f0;
    holder->f2C = f1;
    holder->f30 = f2;
    return holder;
}

GT_FUNCTION(0x08AF2A8Cu, func_08AF2A8C, Word, (Game &game, Ptr<Object_08AF2A8C> a0, u32 a1)) {
    Ptr<Object_08AF2A8C_result> result = 0u;
    Ptr<Object_08AF2A8C_result> answer = 0u;
    answer = a0->f0; result = answer;
    answer->f55 = static_cast<u8>(a1);
    return result;
}

GT_FUNCTION(0x08AF2A98u, func_08AF2A98, Word, (Game &game, Ptr<Object_08AF1068_1> a0)) {
    Ptr<Object_08AF29B8_answer> kept_v1 = 0u;
    kept_v1 = a0->f0;
    return u8_at(game, kept_v1 + 85u);
}

GT_FUNCTION(0x08AF2AA4u, func_08AF2AA4, Float, (Game &game, Ptr<Object_08AF2AA4> self)) {
    return self->f0->f58;
}

GT_FUNCTION(0x08AF2AB0u, func_08AF2AB0, Word, (Game &game, Ptr<Object_08AF2AB0> self, float value)) {
    const Ptr<Object_08AF2AB0_result> inner = self->f0;
    inner->f58 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2ABCu, func_08AF2ABC, Float, (Game &game, Ptr<Object_08AF2ABC> self)) {
    return self->f0->f5C;
}

GT_FUNCTION(0x08AF2AC8u, func_08AF2AC8, Word, (Game &game, Ptr<Object_08AF2AC8> self, float value)) {
    const Ptr<Object_08AF2AC8_result> inner = self->f0;
    inner->f5C = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2AD4u, func_08AF2AD4, Float, (Game &game, Ptr<Object_08AF2AD4> self)) {
    return self->f0->f60;
}

GT_FUNCTION(0x08AF2AE0u, func_08AF2AE0, Word, (Game &game, Ptr<Object_08AF2AE0> self, float value)) {
    const Ptr<Object_08AF2AE0_result> inner = self->f0;
    inner->f60 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2B64u, func_08AF2B64, Float, (Game &game, Ptr<Object_0889BAB0_1> a0)) {
    const Ptr<Object_08AF2B64_object> object = a0->f0;
    return object->f50;
}

// Resets the state block behind the object.
GT_FUNCTION(0x08AF2B9Cu, func_08AF2B9C, Word, (Game &game, Ptr<Object_08AF2B9C> self, u32 first, u32 second)) {
    const Ptr<Object_08AF2B9C_result> state = self->f0;
    state->f18 = 0.5f;
    state->f0 = first;
    state->f4 = second;
    state->f5C = 1.0f;
    state->f60 = 2000.0f;
    state->f4C = 1u;
    state->fA4 = 0u;
    state->f8 = 0u;
    state->fC = 0u;
    state->f10 = 0u;
    state->f14 = 0u;
    state->f1C = 0u;
    state->f20 = 0u;
    state->f24 = 0u;
    state->f34 = 0u;
    state->f55 = 1u;
    state->f58 = 1.0f;
    state->f38 = 0u;
    state->f3C = 0u;
    return state;
}

// func_08AF2C0C(this, source, b): resets the +0x0 track state — gain 0.5, scale 1, length 2000, flags +0x4C /
// +0x55 set, the rest cleared — taking +0x0 / +0x4 from source's +0x8 / +0xC; then +0x8 = source, +0xC = b.
GT_FUNCTION(0x08AF2C0Cu, func_08AF2C0C, Void, (Game &game, Ptr<Object_08AF1068_1> a0, Ptr<Object_0890B92C_1> source, u32 a2)) {
    const Ptr<Object_08AF29B8_answer> state = a0->f0;
    const u32 one = std::bit_cast<u32>(1.0f);
    const u32 first = source != 0u ? u32(source->f8) : 0u;
    const u32 second = source != 0u ? u32(source->fC) : 0u;
    state->f18 = std::bit_cast<u32>(0.5f);
    state->f0 = first;
    state->f4 = second;
    state->f5C = one;
    state->f60 = std::bit_cast<u32>(2000.0f);
    state->f4C = 1u;
    for (const u32 at : {8u, 12u, 16u, 20u, 28u, 32u, 36u, 52u}) put(game, state + at, 0u);
    state->f55 = 1u;
    state->f58 = one;
    for (const u32 at : {56u, 60u, 164u}) put(game, state + at, 0u);
    state->fC = a2;
    state->f8 = source;
}

// 0x08AF2CF4: *this = a1; r = 0x08AF296C(a1); tail call 0x08BD3210(r, r[0], r[1]).
GT_FUNCTION(0x08AF2CF4u, func_08AF2CF4, Word, (Game &game, Ptr<Object_08AF2CF4> self, Ptr<Object_08AF1068_1> value)) {
    GT_FRAME(0x10u);
    self->f0 = value;
    const Ptr<Object_08AF2CF4_result> result = func_08AF296C(game, value);
    const u32 first = result->f0;
    const u32 second = result->f4;
    frame.close();
    return func_08BD3210(game, pointer_cast<Object_08BD3210>(result), first, second);
}

// func_08AF2D98(out = a0, first = a1, second = a2): a 0xA8-byte block (0x08B62344) taking (first, second) at +0/+4,
// 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50/+0x58/+0x5C, bytes 1 at +0x4C/+0x54/+0x55 and its words zeroed,
// stored at *out; the static 0x08D77288 (vtable 0x08CD7138) behind the guard 0x08D77280 goes at out + 4.
GT_FUNCTION(0x08AF2D98u, func_08AF2D98, Word, (Game &game, Ptr<Object_08AF2D98> out, u32 first, u32 second)) {
    u32 result = 0u;
    constexpr u32 kGuard = &g_08D77280;
    constexpr u32 kStatic = &g_08D77288;
    GT_FRAME(0x20u);
    const Ptr<Object_08AF2D98_block> block = static_cast<u32>(func_08B62344(game, 0xA8u));
    block->f0 = first;
    block->f4 = second;
    block->f8 = 0u;
    block->fC = 0u;
    block->f10 = 0u;
    block->f14 = 0u;
    block->f18 = 0.5f;
    block->f1C = 0u;
    block->f20 = 0u;
    block->f24 = 0u;
    block->f28 = 0u;
    block->f2C = 0u;
    block->f30 = 0u;
    block->f34 = 0u;
    block->f38 = 0u;
    block->f3C = 0u;
    block->f40 = 0u;
    block->f44 = 0u;
    block->f48 = 0u;
    block->f4C = 1u;
    block->f50 = 1.0f;
    block->f54 = 1u;
    block->f55 = 1u;
    block->f58 = 1.0f;
    block->f5C = 1.0f;
    block->f60 = 2000.0f;
    block->fA4 = 0u;
    out->f0 = block;
    const s32 guard_byte = s8_at(game, kGuard);
    result = static_cast<u32>(guard_byte);
    if (guard_byte == 0) {
        const u32 granted = static_cast<u32>(func_08B6441C(game, kGuard)); result = granted;
        if (granted != 0u) {
            put(game, kStatic, methods_08CD7138);
            result = static_cast<u32>(func_08B64494(game, kGuard));
        }
    }
    out->f4 = kStatic;
    return result;
}

GT_FUNCTION(0x08AF3084u, func_08AF3084, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AF3084_1> record)) {
    constexpr float kHalfDegreesToRadians = std::bit_cast<float>(0x3C0EFA35u);
    GT_FRAME(0x60u);
    Ptr<Object_08AF3084_object> object = record->f4;
    if (object == 0u) object = record->f8;
    if (object == 0u) {
        (void)func_08AF4294(game, out, record);
        return out;
    }
    call_pointer(game, object->f0->f8, {frame.at(0u), object});
    const float angle = record->f14;
    float scale = record->f10;
    if (!(angle == 0.0f)) {
        const float root = func_08B66604(game, hot::psp_mul(angle, kHalfDegreesToRadians));
        scale = hot::psp_mul(scale, hot::psp_mul(root, float_at(game, frame.at(0x14u))));
    }
    const float negated = std::bit_cast<float>(bits(record->fC) ^ 0x80000000u);
    const float shift = hot::psp_mul(negated / scale, float_at(game, frame.at(0u)));
    const float second = record->f18;
    put_float(game, frame.at(0x24u), float_at(game, frame.at(0x24u)) + (second + second));
    put_float(game, frame.at(0x20u), float_at(game, frame.at(0x20u)) + shift);
    (void)func_08B4E734(game, out, frame.at(0u));
    return out;
}

// func_08AF3170(out, source) -> out: the matrix the source's object (+0x4, else +0x8) builds (virtual +0x8)
// with its translation moved by twice (+0xC + +0x14 m00, +0x10 + +0x18 m11), copied by func_08B4E734;
// func_08AF4294(out, source) without an object.
GT_FUNCTION(0x08AF3170u, func_08AF3170, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AF3084_1> source)) {
    GT_FRAME(0x50u);
    Ptr<Object_08AF3084_object> object = source->f4;
    if (object == 0u) object = source->f8;
    if (object == 0u) {
        (void)func_08AF4294(game, out, source);
        return out;
    }
    call_pointer(game, object->f0->f8, {frame.at(0u), object});
    const float x = source->fC + hot::psp_mul(source->f14, float_at(game, frame.at(0u)));
    const float y = source->f10 + hot::psp_mul(source->f18, float_at(game, frame.at(20u)));
    put(game, frame.at(32u), std::bit_cast<u32>(float_at(game, frame.at(32u)) + (x + x)));
    put(game, frame.at(36u), std::bit_cast<u32>(float_at(game, frame.at(36u)) + (y + y)));
    (void)func_08B4E734(game, out, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08AF32A8u, func_08AF32A8, Word, (Game &game, Ptr<u32> self, u32 a1)) {
    GT_FRAME(0x10u);
    func_08B4E734(game, self, a1 + 0x60u);
    return self;
}

GT_FUNCTION(0x08AF32D4u, func_08AF32D4, Word, (Game &game, Ptr<u32> self, u32 a1)) {
    GT_FRAME(0x10u);
    func_08B4E734(game, self, a1 + 0x20u);
    return self;
}

// Fills the output matrix from a source (copy through its virtual, or scale a measured one) and returns it.
GT_FUNCTION(0x08AF3E48u, func_08AF3E48, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AF3084_1> source)) {
    GT_FRAME(0x90u);
    Ptr<Object_08AF3084_object> object = source->f4;
    if (object == 0u && source->f8 == 0u) {
        func_08AF4294(game, out, source);
        return out;
    }
    if (source->fC == 0.0f && source->f10 == 1.0f) {
        if (object == 0u) object = source->f8;
        call_pointer(game, object->f0->f8, {out, object, object});
        return out;
    }
    if (object == 0u) object = source->f8;
    call_pointer(game, object->f0->f8, {frame.at(0x0u), object, object});
    const float wanted = source->fC;
    const float height = float_at(game, frame.at(0x14u));
    const float width = float_at(game, frame.at(0x0u));
    const float aspect = height / width;
    const float scale_y = source->f10;
    float scale_x = 1.0f;
    if (!(wanted == 0.0f)) scale_x = aspect / wanted;
    scale_x = hot::psp_mul(scale_x, scale_y);
    put_float(game, frame.at(0x40u), scale_x);
    put_float(game, frame.at(0x54u), scale_y);
    put_float(game, frame.at(0x7Cu), 1.0f);
    put(game, frame.at(0x50u), 0u);
    put(game, frame.at(0x60u), 0u);
    put(game, frame.at(0x70u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x74u), 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x58u), 0u);
    put_float(game, frame.at(0x68u), 1.0f);
    put(game, frame.at(0x78u), 0u);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x6Cu), 0u);
    func_08B4E9D4(game, frame.at(0x0u), frame.at(0x40u));
    func_08B4E734(game, out, frame.at(0x0u));
    return out;
}

// func_08AF3FA0(value) -> value, after render::get_matrix(0, value, 0, 0).
GT_FUNCTION(0x08AF3FA0u, func_08AF3FA0, Word, (Game &game, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    (void)render::get_matrix(game, 0u, value, 0u, 0u);
    return value;
}

// func_08AF3FD8(value) -> value, after render::get_matrix(1, value, 0, 0).
GT_FUNCTION(0x08AF3FD8u, func_08AF3FD8, Word, (Game &game, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    (void)render::get_matrix(game, 1u, value, 0u, 0u);
    return value;
}

} // namespace gt::game
