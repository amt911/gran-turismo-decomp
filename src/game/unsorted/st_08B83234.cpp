// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234 {

using namespace gt::game::structured;

namespace {

// A channel is 0x40 bytes: +0 source, +4 length, +8 left volume, +0xC right volume, +0x10 loop start, +0x14 saved cursor,
// +0x18 flags, +0x1C playing, +0x20 cursor, +0x30 decoder history, +0x34 gain (0..127), +0x38 fade length, +0x3C fade position.
static constexpr u32 kSoundChannels_136 = table_sound_channel_state;
static constexpr u32 kPendingChannels_136 = table_sound_channel_requests;  // the parameters a channel takes when its fade ends
static constexpr u32 kEncodedBlock_136 = &g_channel_data_1;     // pointer to the 16-byte block given to the decoder
static constexpr u32 kSampleBuffer_136 = &g_channel_data_2;     // pointer to the 0x70 bytes of samples to mix

static s32 clamp_sample_136(s32 sample) {
    if (sample > 0x7FFF) return 0x7FFF;
    if (sample < -0x8000) return -0x8000;
    return sample;
}

// Takes the pending parameters of a channel; `volumes` also takes the two volumes.
static void take_pending_136(Runtime &rt, u32 channel, u32 pending, u32 flags, bool volumes) {
    const u32 history_low = u16_at(rt, pending + 0x30u);
    const u32 history_high = u16_at(rt, pending + 0x32u);
    const u32 field_1c = word(rt, pending + 0x1Cu);
    const u32 field_20 = word(rt, pending + 0x20u);
    const u32 left = volumes ? word(rt, pending + 8u) : 0u;
    const u32 right = volumes ? word(rt, pending + 0xCu) : 0u;
    const u32 field_28 = word(rt, pending + 0x28u);
    const u32 field_2c = word(rt, pending + 0x2Cu);
    put(rt, channel + 0x18u, flags);
    put(rt, channel + 0x1Cu, field_1c);
    put(rt, channel + 0x20u, field_20);
    if (volumes) {
        put(rt, channel + 8u, left);
        put(rt, channel + 0xCu, right);
    }
    put16(rt, channel + 0x30u, history_low);
    put16(rt, channel + 0x32u, history_high);
    put(rt, channel + 0x28u, field_28);
    put(rt, channel + 0x2Cu, field_2c);
}

// Advances the fade-out of a channel by one sample and, when it ends, applies what was waiting for it.
static void step_fade_136(Runtime &rt, u32 channel, u32 pending) {
    u32 flags = word(rt, channel + 0x18u);
    if ((flags & 0x100000u) == 0u) {
        put(rt, channel + 0x34u, 127u);
        return;
    }
    const u32 length = word(rt, channel + 0x38u);
    const u32 position = word(rt, channel + 0x3Cu);
    const s32 gain = quotient(signed_of((length - position) * 127u), signed_of(length));
    put(rt, channel + 0x34u, static_cast<u32>(gain));
    if (gain < 0) put(rt, channel + 0x34u, 0u);
    const u32 next = position + 1u;
    put(rt, channel + 0x3Cu, next);
    if (signed_of(next) < signed_of(length)) return;
    flags = with_bit_field(flags, 0u, 20u, 1u);
    put(rt, channel + 0x18u, flags);
    put(rt, channel + 0x3Cu, 0u);
    if ((flags & 0x10000u) != 0u) {
        take_pending_136(rt, channel, pending, with_bit_field(flags, 0u, 16u, 1u), true);
    } else if ((flags & 0x20000u) != 0u) {
        take_pending_136(rt, channel, pending, with_bit_field(flags, 0u, 17u, 1u), false);
    } else if ((flags & 0x40000u) != 0u) {
        const u32 field_1c = word(rt, pending + 0x1Cu);
        put(rt, channel + 0x18u, with_bit_field(flags, 0u, 18u, 1u));
        put(rt, channel + 0x1Cu, field_1c);
    }
}

// Adds the 28 samples of the sample buffer to the 28 stereo frames of `row` with the volumes of the channel.
static void mix_channel_136(Runtime &rt, u32 slot, u32 row) {
    const u32 channel = kSoundChannels_136 + slot * 0x40u;
    const u32 pending = kPendingChannels_136 + slot * 0x40u;
    const u32 samples = word(rt, kSampleBuffer_136);
    for (u32 i = 0u; i < 28u; ++i) {
        step_fade_136(rt, channel, pending);
        const u32 flags = word(rt, channel + 0x18u);
        const u32 gain = word(rt, channel + 0x34u);
        const bool stereo = (flags & 0x100u) != 0u && (flags & 0x200u) != 0u;
        const u32 right_volume = word(rt, channel + 0xCu);
        const u32 left_volume = word(rt, channel + 8u);
        const u32 frame_address = row + i * 4u;
        const s32 left_sample = s16_at(rt, stereo ? samples + i * 4u : samples + i * 2u);
        const s32 right_sample = stereo ? s16_at(rt, samples + i * 4u + 2u) : left_sample;
        const s32 left_level = signed_of(left_volume * gain) / 127;
        const s32 right_level = signed_of(right_volume * gain) / 127;
        const s32 left_part = signed_of(static_cast<u32>(left_level) * static_cast<u32>(left_sample)) / 4096;
        const s32 right_part = signed_of(static_cast<u32>(right_level) * static_cast<u32>(right_sample)) / 4096;
        const s32 left = clamp_sample_136(s16_at(rt, frame_address) + left_part);
        const s32 right = clamp_sample_136(s16_at(rt, frame_address + 2u) + right_part);
        put16(rt, frame_address, static_cast<u32>(left));
        put16(rt, frame_address + 2u, static_cast<u32>(right));
    }
}

// Fills the sample buffer with the next `size` bytes of a PCM channel.
static void stream_pcm_136(Runtime &rt, AllegrexContext &ctx, u32 channel, u32 source, u32 flags, u32 size) {
    const u32 buffer = word(rt, kSampleBuffer_136);
    const s32 chunk = signed_of(size);
    if ((flags & 1u) == 0u) {
        const u32 cursor = word(rt, channel + 0x20u);
        if (signed_of(word(rt, channel + 4u)) < signed_of(cursor + size)) {
            // The last piece of a sound that does not loop: silence, then what is left.
            call(rt, ctx, 0x08B83B00u, {buffer, 0u, 0x70u});
            const u32 position = word(rt, channel + 0x20u);
            const u32 length = word(rt, channel + 4u);
            call(rt, ctx, 0x08B83B24u, {buffer, source + position, length - position, position});
            put(rt, channel + 0x20u, 0u);
            put(rt, channel + 0x1Cu, 0u);
        } else {
            call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, size});
            put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
        }
        return;
    }
    const u32 length = word(rt, channel + 4u);
    const u32 cursor = word(rt, channel + 0x20u);
    if (signed_of(length) >= chunk) {
        if (signed_of(cursor + size) < signed_of(length)) {
            call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, size});
            put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
            return;
        }
        // Wrap once: the tail of the sound, then its start.
        const u32 tail = length - cursor;
        call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, tail});
        put(rt, channel + 0x20u, 0u);
        const u32 head = size - tail;
        call(rt, ctx, 0x08B83B24u, {buffer + tail, source, head});
        put(rt, channel + 0x20u, head);
        return;
    }
    // A sound shorter than the buffer: repeat it until the buffer is full.
    u32 filled = length - cursor;
    call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, filled});
    put(rt, channel + 0x20u, 0u);
    u32 remaining = size - filled;
    u32 whole = word(rt, channel + 4u);
    while (signed_of(whole) < signed_of(remaining)) {
        call(rt, ctx, 0x08B83B24u, {buffer + filled, source, whole, whole});
        const u32 copied = word(rt, channel + 4u);
        filled += copied;
        remaining -= copied;
        whole = word(rt, channel + 4u);
    }
    call(rt, ctx, 0x08B83B24u, {buffer + filled, source, remaining, whole});
    put(rt, channel + 0x20u, word(rt, channel + 0x20u) + remaining);
}

// Decodes the next 16-byte block of a compressed channel into the sample buffer (cleared first).
static void stream_blocks_136(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    const u32 channel = kSoundChannels_136 + slot * 0x40u;
    const u32 history = channel + 0x30u;
    const u32 samples = word(rt, kSampleBuffer_136);
    for (u32 i = 0u; i < 0x70u; ++i) put8(rt, samples + i, 0u);
    const u32 mode = u8_at(rt, channel + 0x18u);
    if (mode > 2u) return;
    u32 cursor;
    if (mode == 1u) {
        const s32 length = s32_at(rt, channel + 4u);
        if (length < 16) return;
        cursor = word(rt, channel + 0x20u);
        const bool wraps = length < signed_of(cursor + 16u);
        if (wraps) cursor = word(rt, channel + 0x10u);
        const u32 block = word(rt, kEncodedBlock_136);
        if (wraps) put(rt, channel + 0x20u, cursor);
        for (u32 i = 0u; i < 16u; ++i) put8(rt, block + i, u8_at(rt, source + cursor + i));
    } else {
        const s32 length = s32_at(rt, channel + 4u);
        if (mode == 2u && length < 16) return;
        cursor = word(rt, channel + 0x20u);
        if (length < signed_of(cursor + 16u)) {
            put(rt, channel + 0x20u, 0u);
            put(rt, channel + 0x1Cu, 0u);
            return;
        }
        const u32 block = word(rt, kEncodedBlock_136);
        for (u32 i = 0u; i < 16u; ++i) put8(rt, block + i, u8_at(rt, source + cursor + i));
    }
    if (mode == 0u) {
        const u32 next = word(rt, channel + 0x20u) + 16u;
        put(rt, channel + 0x20u, next);
        call(rt, ctx, 0x08B83B50u, {samples, word(rt, kEncodedBlock_136), history, next});
        return;
    }
    const u32 status = call(rt, ctx, 0x08B83B50u, {samples, word(rt, kEncodedBlock_136), history, 16u});
    if (status == 3u) {
        // End of the loop: remember where it ended and go back to its start.
        const u32 end = word(rt, channel + 0x20u);
        const u32 start = word(rt, channel + 0x10u);
        put(rt, channel + 0x14u, end);
        put(rt, channel + 0x20u, start);
    } else if (status == 6u) {
        // Start of the loop.
        const u32 start = word(rt, channel + 0x20u);
        put(rt, channel + 0x20u, start + 16u);
        put(rt, channel + 0x10u, start);
    } else {
        put(rt, channel + 0x20u, word(rt, channel + 0x20u) + 16u);
    }
}

} // namespace

} // namespace st_08B83234
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B83234;

// Asks the object held at *a2 (virtual +0x4C) for a value and passes it to the virtual +0x84 of a1, with a0 and a1.
// Returns a0.
GT_FUNCTION(0x08B858C8u, hString_get_item, Word, (Game &game, Ptr<hString> result, Ptr<Object_08B858C8_1> target, Ptr<Object_08B858C8_2> holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B858C8_table> table = target->table;
    const u32 source = holder->source;
    const u32 handler = table->handler;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, source, 0x4Cu, {source}).v0;
    call_pointer(game, handler, {result, target, value});
    return result;
}

// Assigns the pointer at a2 to every holder in [a0, a1) except a2 itself. Returns a1 when the range is not empty.
GT_FUNCTION(0x08B85B5Cu, fill_holder_range, Void, (Game &game, u32 first, u32 end, Ptr<Object_08B85B5C_2> source)) {
    GT_FRAME(0x10u);
    if (first == end) return;
    u32 cursor = first;
    do {
        if (source != cursor) gt_core_holder_reset(game, cursor, source->f0);
        cursor += 4u;
    } while (cursor != end);
}

// Destructor of the object at a0: sets its vtable, releases the counted string at +0x14 unless it is the shared empty one,
// runs the base destructor and frees the 0x18 bytes.
GT_FUNCTION(0x08B86254u, hException_destroy_and_free, Void, (Game &game, Ptr<hException> object)) {
    GT_FRAME(0x20u);
    const u32 text = object->f14;
    const u32 header = text - 0xCu;
    object->method_table = methods_of_hException;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
    free_memory(game, object);
}

// Copies the 16-byte records of [a0, a1) to a2 (a null destination is not written). Returns the end of the destination.
GT_FUNCTION(0x08B891ECu, copy_sixteen_byte_records, Void, (Game &game, Ptr<Object_08B891EC> source, u32 end, Ptr<Object_08B891EC_2> destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                const u32 first = source->f0;
                const u32 second = source->f4;
                const u32 third = source->f8;
                const u32 fourth = source->fC;
                destination->f0 = first;
                destination->f4 = second;
                destination->f8 = third;
                destination->fC = fourth;
            }
            ++source;
            ++destination;
        } while (end != source);
    }
}

// Creates a 0x18-byte record (base built from a1, vtable 0x08CD45C8, a3 at +0x14), wraps it in a holder and hands the holder
// to 0x08A7C5C8 for the object a0.
GT_FUNCTION(0x08B89F70u, register_value_member, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A9718C> record = allocate_memory(game, 0x18u, 4u);
    Class_08CD4120_construct(game, address_of(record->method_table), name);
    record->method_table = methods_08CD45C8;
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    record->callback = value;
    local_0 = record;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &holder);
    return gt_core_holder_destroy(game, &holder.value_holder);
}

// Fills the holders of the array at (*a0)+0x14 with one new long object per 24-byte element of the vector a1, in order when
// the low byte of flag is set and reversed when it is not. Returns 0, or 0xAAAAAAAB for an empty vector.
GT_FUNCTION(0x08B8A8A8u, fill_array_with_long_objects, Void, (Game &game, Ptr<u32> self, Ptr<Object_08B8A8A8_1> list, u32 flag)) {
    const u32 forward = flag & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const s32 bytes = signed_of(list->end - list->begin);
    const u32 count = static_cast<u32>(bytes >> 3) * 0xAAAAAAABu;  // exact division of the size by 24
    if (count == 0u) {
        return;
    }
    u32 index = 0u;
    do {
        const Ptr<Object_08B8A8A8_element> elements = list->begin;
        const u32 chosen = forward != 0u ? index : count - 1u - index;
        const Ptr<Object_0881B068> object = *self;
        const Ptr<Object_08B8A8A8_element> element = elements + chosen * 24u;
        const Ptr<Object_0899CB44_from> slot = object->interface_objects[1u].begin + index * 4u;
        adhoc_new_long_object(game, &local_0, elements, element->f0, element->f4);
        ++index;
        if (slot != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), local_0);
        gt_core_holder_destroy(game, &local_0);
    } while (index < count);
}

} // namespace gt::game
