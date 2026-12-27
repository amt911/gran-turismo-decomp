// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Passes `amount` on to func_08866CD0, or 0 when the owner's byte +0x5B6 is set or func_08866960 holds.
GT_FUNCTION(0x08866DA4u, func_08866DA4, Word, (Game &game, u32 self, float amount)) {
    float value = amount;
    if (u8_at(game, word(game, self + 0x5ACu) + 0x5B6u) != 0u) {
        value = 0.0f;
    } else {
        Frame frame(game, 0x20u);
        if (func_08866960(game) != 0u) value = 0.0f;
    }
    return func_08866CD0(game, self, value);
}

// Sets the byte +0x30 of the object at +4.
GT_FUNCTION(0x0886AF54u, func_0886AF54, Word, (Game &game, u32 self)) {
    put8(game, word(game, self + 4u) + 48u, 1u);
    return 1u;
}

// Sets the object's (+0) field +0x10 to `value`.
GT_FUNCTION(0x08889BB4u, func_08889BB4, Word, (Game &game, u32 self, u32 value)) {
    const u32 object = word(game, self);
    put(game, object + 16u, value);
    return object;
}

// Address of the record (0x26D0 bytes) selected by the object's signed byte 1, plus 0xFD8.
GT_FUNCTION(0x08893788u, func_08893788, Word, (Game &game, u32 holder)) {
    const u32 object = word(game, holder);
    const u32 index = static_cast<u32>(s8_at(game, object + 1u));
    return object + index * 0x26D0u + 0xFD8u;
}

// Address of record `index` (1000 bytes) in the row (0x14C) selected by the object's signed byte 1, plus 0x38.
GT_FUNCTION(0x088937A8u, func_088937A8, Word, (Game &game, u32 holder, u32 index)) {
    const u32 object = word(game, holder);
    const u32 row = static_cast<u32>(s8_at(game, object + 1u));
    return index * 1000u + row * 0x14Cu + object + 0x38u;
}

// Reallocates the object's (+0) buffer to `count` cleared entries of 32 bytes.
GT_FUNCTION(0x08893BACu, func_08893BAC, Word, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 old = word(game, word(game, self) + 8u);
    if (old != 0u) {
        gt_libc_free(game, old);
        put(game, word(game, self) + 8u, 0u);
    }
    put(game, word(game, self), count);
    if (count != 0u) {
        const u32 object = word(game, self);
        put(game, object + 8u, func_08B2B4D8(game, 16u, count << 5));
        gt_libc_memset(game, word(game, word(game, self) + 8u), 0u, count << 5);
    }
    const u32 object = word(game, self);
    put(game, object + 4u, 0u);
    return object;
}

// Clears the 36 bytes of the object at +0.
GT_FUNCTION(0x0889406Cu, func_0889406C, Word, (Game &game, u32 self)) {
    const u32 object = word(game, self);
    put(game, object + 32u, 0u);
    for (u32 offset = 0u; offset < 32u; offset += 4u) put(game, object + offset, 0u);
    return object;
}

// Stores `value` in the first word of the object at +0.
GT_FUNCTION(0x088940F4u, func_088940F4, Word, (Game &game, u32 self, u32 value)) {
    const u32 object = word(game, self);
    put(game, object, value);
    return object;
}

// Re-bases a moved block: its self pointer +4 and the inner pointers +0x10 / +0x14 move by the same delta.
GT_FUNCTION(0x0889D610u, func_0889D610, Word, (Game &game, u32 block)) {
    const u32 delta = block - word(game, block + 4u);
    const u32 first = word(game, block + 16u);
    put(game, block + 4u, block);
    Frame frame(game, 0x10u);
    if (first != 0u) {
        put(game, block + 16u, first + delta);
        func_0889D338(game, first + delta, delta, 0u);
    }
    const u32 second = word(game, block + 20u);
    if (second != 0u) put(game, block + 20u, second + delta);
    return second;
}

// Ends the owner's info when its byte +0x4CC is set, then destroys the object at +4 and clears both words.
GT_FUNCTION(0x088A7548u, func_088A7548, Word, (Game &game, u32 self)) {
    const u32 owner = word(game, self);
    Frame frame(game, 0x10u);
    u32 left = u8_at(game, owner + 0x4CCu);
    if (left != 0u) {
        put8(game, owner + 0x4CCu, 0u);
        left = CarParameter_end_info(game, self);
    }
    const u32 object = word(game, self + 4u);
    if (object == 0u) return left;
    const u32 result = call_pointer(game, word(game, word(game, object)), {object, word(game, self)}).v0;
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    return result;
}

// `index`, or the wrapped index before it, skipping records whose signed byte +2 is -127 or below.
GT_FUNCTION(0x088C52A0u, func_088C52A0, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    if (!(s8_at(game, func_088C50C4(game, self, index) + 2u) < -126)) return index;
    u32 found = index - 1u;
    if (signed_of(found) < 0) found += word(game, self);
    if (s8_at(game, func_088C50C4(game, self, found) + 2u) != -127) return found;
    --found;
    if (signed_of(found) < 0) found += word(game, self);
    return found;
}

// func_088E43A8 on the object at +0x640 with the byte +0x5B5, or without it func_08B702B4 of the word +0x98 * 50.
GT_FUNCTION(0x088D9C70u, func_088D9C70, DoubleWord, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x640u);
    if (object != 0u) return func_088E43A8(game, object, u8_at(game, self + 0x5B5u));
    const u64 product = static_cast<u64>(word(game, self + 0x98u)) * 50u;
    Frame frame(game, 0x10u);
    return func_08B702B4(game, static_cast<u32>(product), static_cast<u32>(product >> 32), 3u, 0u);
}

// Clears +4 and +8, then adds each 268-byte record of the array +0xC (count +0x10) to the list at +8.
GT_FUNCTION(0x088F5BD8u, func_088F5BD8, Word, (Game &game, u32 self)) {
    const s32 count = s32_at(game, self + 16u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    if (count <= 0) return static_cast<u32>(count);
    Frame frame(game, 0x20u);
    s32 i = 0;
    do {
        func_088F5BB8(game, self, self + 8u, word(game, self + 12u) + 268u * static_cast<u32>(i));
        ++i;
    } while (i < s32_at(game, self + 16u));
    return 0u;
}

// Virtual +0x44(i, k, first, second) of both objects k of each of the four entries whose mask bit (+0x2C) is clear.
GT_FUNCTION(0x088F9190u, func_088F9190, Word, (Game &game, u32 self, u32, u32, u32, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    u32 left = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        left = self + 44u + ((i >> 5) << 2);
        if (((word(game, left) >> (i & 31u)) & 1u) != 0u) continue;
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 object = word(game, self + 8u * i + 4u + 4u * k);
            left = object;
            if (object != 0u) left = call_slot(game, object, 0x44u, {object, i, k, first, second}).v0;
        }
    }
    return left;
}

// Virtual +0x48(value) of both objects of each of the four entries whose mask bit (+0x2C) is clear.
GT_FUNCTION(0x088F927Cu, func_088F927C, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x30u);
    u32 left = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        left = self + 44u + ((i >> 5) << 2);
        if (((word(game, left) >> (i & 31u)) & 1u) != 0u) continue;
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 object = word(game, self + 8u * i + 4u + 4u * k);
            left = object;
            if (object != 0u) left = call_slot(game, object, 0x48u, {object, value}).v0;
        }
    }
    return left;
}

// Sets the byte +0x158 of the object at +0.
GT_FUNCTION(0x08906378u, func_08906378, Word, (Game &game, u32 self)) {
    put8(game, word(game, self) + 344u, 1u);
    return 1u;
}

// func_08958C18 when +0x20 is set, then updates every item (count +8) whose record has +8 set.
GT_FUNCTION(0x0894DAD0u, func_0894DAD0, Word, (Game &game, Ptr<World> self, u32 sample)) {
    Frame frame(game, 0x10u);
    u32 left = self->f20;
    if (left != 0u) left = func_08958C18(game, self, sample);
    s32 count = s32_at(game, self + 8u);
    if (count <= 0) return left;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_0894CF40_result> record = static_cast<u32>(func_0894CF40(game, self, static_cast<u32>(i)));
        if (record->f8 == 0u) continue;
        const Ptr<Car> item = func_0894CFF8(game, self, static_cast<u32>(i));
        func_089567C0(game, item);
        func_08946D80(game, item);
        count = s32_at(game, self + 8u);
    }
    return 0u;
}

// Copy from `source`: base copy, then the flag bits 0..3 (+0x110), the name (+0x104) and the children (+0xE8).
GT_FUNCTION(0x08A013D8u, func_08A013D8, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    func_0896E9F4(game, self, source);
    if (source == 0u) return;
    put(game, self + 272u, (word(game, self + 272u) & ~1u) | (word(game, source + 272u) & 1u));
    func_08B855E0(game, self + 260u, source + 260u);
    u32 flags = word(game, self + 272u);
    for (u32 bit = 1u; bit < 4u; ++bit) {
        flags = (flags & ~(1u << bit)) | (((word(game, source + 272u) >> bit) & 1u) << bit);
        put(game, self + 272u, flags);
    }
    func_089B8BA0(game, self + 232u);
    const u32 count = word(game, self + 244u);
    for (u32 child = word(game, source + 244u); child != 0u; child = func_08968E68(game, child)) {
        func_08A77444(game, frame.at(0u), child);
        func_08969244(game, frame.at(4u), frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
        func_089B8C6C(game, self + 232u, word(game, frame.at(4u)), count);
        gt_core_holder_destroy(game, frame.at(4u));
    }
}

// func_08966CF0(target, x, y), with x and y swapped when **holder is set.
GT_FUNCTION(0x08A17B68u, func_08A17B68, Void, (Game &game, u32 holder, u32 target, float x, float y)) {
    const bool swapped = word(game, word(game, holder)) != 0u;
    func_08966CF0(game, target, swapped ? y : x, swapped ? x : y);
}

// Resets the 2048 entries (16 bytes) of `table`: two words cleared, a shared key and a fresh value.
GT_FUNCTION(0x08AAD7A0u, func_08AAD7A0, Word, (Game &game, u32 table)) {
    Frame frame(game, 0x40u);
    u32 left = 0u;
    for (u32 i = 0u; i < 2048u; ++i) {
        const u32 entry = table + 16u * i;
        put(game, entry, 0u);
        put(game, entry + 4u, 0u);
        func_08A6A23C(game, entry + 8u, 0x08CF6FDCu);
        func_08A5D414(game, frame.at(0u), 0x08CF6ED8u);
        if (entry + 12u != frame.at(0u)) gt_core_holder_reset(game, entry + 12u, word(game, frame.at(0u)));
        left = gt_core_holder_destroy(game, frame.at(0u));
    }
    return left;
}

// Stores `value` at +0x288 of the object at +0.
GT_FUNCTION(0x08AB87E0u, func_08AB87E0, Word, (Game &game, u32 self, float value)) {
    const u32 object = word(game, self);
    put_float(game, object + 648u, value);
    return object;
}

// Stores `value` at +0x284 of the object at +0.
GT_FUNCTION(0x08AB87F8u, func_08AB87F8, Word, (Game &game, u32 self, float value)) {
    const u32 object = word(game, self);
    put_float(game, object + 644u, value);
    return object;
}

// Stores `value` in the object held at +0x29C.
GT_FUNCTION(0x08AD1D20u, func_08AD1D20, Word, (Game &game, u32 self, float value)) {
    const u32 object = word(game, self + 668u);
    put_float(game, object, value);
    return object;
}

// Relocates a loaded sound bank: the base +4, its two tables and their entries' non-null pointers move by the same delta.
GT_FUNCTION(0x08AD35C8u, func_08AD35C8, Word, (Game &game, u32 bank)) {
    const u32 delta = bank - word(game, bank + 4u);
    put(game, bank + 4u, bank);
    if (delta == 0u) return bank;
    u32 left = 0u;
    for (u32 table = bank; table != bank + 16u; table += 8u) {
        put(game, table + 16u, delta + word(game, table + 16u));
        const u32 count = word(game, table + 12u);
        const u32 entries = word(game, table + 16u);
        left = entries;
        for (u32 i = 0u; i != count; ++i) {
            const u32 pointer = word(game, entries + i * 16u + 12u);
            left = pointer;
            if (pointer != 0u) put(game, entries + i * 16u + 12u, delta + pointer);
        }
    }
    return left;
}

// Frees a voice: deferred (+0x55) while the sound system is busy, else releases its handles and moves it to the free list.
GT_FUNCTION(0x08AE34A8u, func_08AE34A8, DoubleWord, (Game &game, u32 voice)) {
    constexpr u32 system = 0x08D40930u;
    const u32 busy = word(game, system + 68u);
    if (busy != 0u) {
        put8(game, voice + 85u, 1u);
        return pair(1u, busy);
    }
    {
        Frame frame(game, 0x10u);
        if (s16_at(game, voice + 28u) >= 0) func_08ADA528(game, static_cast<u32>(s16_at(game, voice + 28u)));
        if (s16_at(game, voice + 26u) >= 0) func_08AE6B34(game, static_cast<u32>(s16_at(game, voice + 26u)));
        if (s16_at(game, voice + 24u) >= 0) func_08ADC230(game, static_cast<u32>(s16_at(game, voice + 24u)));
    }
    const u32 next = word(game, voice);
    put(game, voice + 12u, 0u);
    if (next != voice) {
        put(game, next + 4u, word(game, voice + 4u));
        const u32 previous = word(game, voice + 4u);
        put(game, voice + 4u, voice);
        put(game, previous, next);
        put(game, voice, voice);
    }
    const u32 head = system + 44u;
    const u32 first = word(game, head);
    put(game, voice + 4u, head);
    put(game, first + 4u, voice);
    const u32 back = word(game, voice + 4u);
    put(game, voice, first);
    put(game, back, voice);
    return pair(back, first);
}

// Sets the bytes +0x311..+0x313 of the object at +4.
GT_FUNCTION(0x08AF12D0u, func_08AF12D0, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    put8(game, word(game, self + 4u) + 785u, first & 255u);
    put8(game, word(game, self + 4u) + 786u, second & 255u);
    const u32 object = word(game, self + 4u);
    put8(game, object + 787u, third & 255u);
    return object;
}

// Calls virtual +8 with `argument` on every element of the vector of pointers +4..+8.
GT_FUNCTION(0x08AF2570u, func_08AF2570, Void, (Game &game, u32 list, u32 argument)) {
    const u32 end = word(game, list + 8u);
    Frame frame(game, 0x10u);
    for (u32 at = word(game, list + 4u); at != end; at += 4u) {
        const u32 element = word(game, at);
        call_virtual(game, element, 8u, {element, argument});
    }
}

// The first object's virtual +0x18 (or func_08B55098 without one, when +4 is set), then the second's virtual +0x1C.
GT_FUNCTION(0x08AF2864u, func_08AF2864, Word, (Game &game, u32 self)) {
    const u32 sources = word(game, self);
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, sources);
        if (first != 0u) {
            call_virtual(game, first, 0x18u, {first});
        } else {
            if (word(game, sources + 4u) == 0u) return 0u;
            func_08B55098(game);
        }
    }
    const u32 second = word(game, word(game, self) + 4u);
    if (second == 0u) return 0u;
    return call_virtual(game, second, 0x1Cu, {second}).v0;
}

// Unless func_08AF6D14 takes over: sweeps both item pools, finishes each 152-byte part and tags the object 'tXS3'.
GT_FUNCTION(0x08AF7B0Cu, func_08AF7B0C, Word, (Game &game, u32 self, u32 flag)) {
    Frame frame(game, 0x50u);
    const u32 taken = func_08AF6D14(game, self);
    if (taken != 0u) return taken;
    const u32 entries = word(game, self + 28u);
    put(game, frame.at(16u), 0x08AF72A4u);
    put(game, frame.at(20u), 0u);
    u64 swept = func_08C3FF20(game, entries, entries + (u16_at(game, self + 22u) << 5), frame.at(16u));
    put(game, frame.at(24u), static_cast<u32>(swept));
    put(game, frame.at(28u), static_cast<u32>(swept >> 32));
    put(game, frame.at(32u), static_cast<u32>(swept));
    put(game, frame.at(36u), static_cast<u32>(swept >> 32));
    const u32 small = word(game, self + 44u);
    if (small != 0u) {
        put(game, frame.at(4u), 0u);
        put(game, frame.at(0u), 0x08AF7398u);
        swept = func_08C3FFD4(game, small, small + u16_at(game, self + 38u) * 12u, frame.at(0u));
        put(game, frame.at(8u), static_cast<u32>(swept));
        put(game, frame.at(12u), static_cast<u32>(swept >> 32));
        put(game, frame.at(32u), static_cast<u32>(swept));
        put(game, frame.at(36u), static_cast<u32>(swept >> 32));
    }
    for (u32 i = 0u; i < u16_at(game, self + 20u); ++i) func_08AF6D2C(game, self, word(game, self + 24u) + i * 152u, flag);
    func_08AF7030(game, self, 0xFFFFFFFFu);
    put(game, self, 0x74585333u);
    return 0x74585333u;
}

// Initialises the range state (+0x28..+0x4C) from the pair func_08B3A410 makes of `value`.
GT_FUNCTION(0x08B2B918u, func_08B2B918, Word, (Game &game, u32 self, u32 value)) {
    put(game, self + 40u, 1u);
    Frame frame(game, 0x20u);
    func_08B3A410(game, frame.at(0u), value, 4u);
    const u32 start = word(game, frame.at(0u));
    const u32 length = word(game, frame.at(4u));
    put(game, self + 56u, 0u);
    put(game, self + 52u, length);
    put(game, self + 68u, start + length);
    put(game, self + 44u, start);
    put(game, self + 48u, length);
    put(game, self + 60u, start);
    put(game, self + 64u, 0u);
    put(game, self + 72u, 0u);
    put(game, self + 76u, 0u);
    return length;
}

} // namespace gt::game
