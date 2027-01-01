// Functions from 08AC4000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AC4050u, set_member_directory_by_id, Word, (Game &game, Ptr<Object_08AC4050> found, u32 id)) {
    const Ptr<Object_08AC3FD4> object = found->f0;
    GT_FRAME(0x10u);
    return set_directory_from_id(game, object, id);
}

GT_FUNCTION(0x08AC406Cu, load_record_from_buffer_2, Word, (Game &game, Ptr<Object_08AC406C> object, Ptr<Object_08AC406C_1> source, u32 length)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (!(static_cast<s32>(length) < 0x118) && source->magic == 0x53423031u) {
        const Ptr<Object_08AC406C_destination> destination = address_of(object->fC94);
        const bool unaligned = ((source | destination) & 0x3u) != 0u;
        // a misaligned 32-bit read is the original's `lwl`/`lwr` pair: four bytes, little-endian
        auto load_word = [&](Ptr<Object_08AC406C_1> address) {
            return u8_at(game, address) | (u8_at(game, address + 0x1u) << 8) | (u8_at(game, address + 0x2u) << 16) | (u8_at(game, address + 0x3u) << 24);
        };
        auto copy_word = [&](Ptr<Object_08AC406C_destination> to, Ptr<Object_08AC406C_1> from) {
            if (unaligned) to->f0 = load_word(from);
            else to->f0 = from->magic;
        };
        Ptr<Object_08AC406C_1> from = source;
        Ptr<Object_08AC406C_destination> to = destination;
        do {
            copy_word(to, from);
            copy_word(to + 0x4u, from + 0x4u);
            copy_word(to + 0x8u, from + 0x8u);
            copy_word(to + 0xCu, from + 0xCu);
            ++from;
            ++to;
        } while (from != source + 0x110u);
        copy_word(to, from);
        copy_word(to + 0x4u, from + 0x4u);
        object->fD2B = 0u;
        result = set_path_and_check_directory(game, address_of(object->directory), object + 0xCACu) != 0u ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x08AC416Cu, load_member_record_from_buffer, Word, (Game &game, Ptr<Object_08AC416C> formatter, Ptr<Object_08AC406C_1> source, u32 length)) {
    const Ptr<Object_08AC406C> object = formatter->f0;
    GT_FRAME(0x10u);
    return load_record_from_buffer_2(game, object, source, length);
}

// 0x08AC4188 (a0 = self): resets the object's fields, calls two setup functions, then tail-calls 0x08AC30AC on self+0xC94.
GT_FUNCTION(0x08AC4188u, reset_state_4, Word, (Game &game, Ptr<Object_08AC4188> self)) {
    {
        GT_FRAME(0x10u);
        self->f10 = 0x40400000u; // 3.0f
        self->f5 = 0;
        self->f0 = 0u;
        self->f8 = 0xFFFFFFFFu;
        self->f4 = 0;
        self->fC = 0x3F800000u; // 1.0f
        const u32 p = get_time_mixed_random(game);
        func_08B1EDE0(game, self + 0x14u, p);
        initialize_embedded_mutex_buffers(game, address_of(self->f9DC));
    }
    return func_08AC30AC(game, self + 0xC94u);
}

// 0x08AC41F4 (a0 = the object): the fields start as 3.0f (+0x10) and 1.0f (+0xC), +0 is cleared, +8 is -1 and the bytes +4 / +5
// are 0; 0x08B1ECC8's answer goes to 0x08B1EDE0(object + 0x14, answer), 0x08AC2E7C runs on +0x9DC, and the tail call is
// 0x08AC30AC(object + 0xC94).
GT_FUNCTION(0x08AC41F4u, reset_cd6660_object_state, Void, (Game &game, Ptr<Object_08AC41F4> self)) {
    {
        GT_FRAME(0x10u);
        self->f10 = 3.0f;
        self->f0 = 0u;
        self->f8 = 0xFFFFFFFFu;
        self->f4 = 0u;
        self->f5 = 0u;
        self->fC = 1.0f;
        const u32 answer = get_time_mixed_random(game);
        func_08B1EDE0(game, self + 0x14u, answer);
        initialize_embedded_mutex_buffers(game, address_of(self->mutex_buffers));
    }
    func_08AC30AC(game, self + 0xC94u);
}

GT_FUNCTION(0x08AC4260u, Class_08CD6660_construct, Word, (Game &game, Ptr<Object_08AC4260> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        Ptr<Object_08AC4260> self = value;
        const Ptr<Object_08AC41F4> obj = static_cast<u32>(operator_new(game, 0x0DACu));
        reset_cd6660_object_state(game, obj);
        self->f0 = obj;
        result = 0x08D70000u;
        if (g_static_instance_is_ready == 0) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, &g_static_instance_is_ready));
            result = answer;
            if (answer != 0u) {
                g_08D771A0 = methods_08CD6660;
                result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_instance_is_ready)));
            }
        }
        self->f4 = &g_08D771A0;
    }
    return result;
}

// Destructor: vtable at 0, destroys the member at +8, swaps in the second vtable, then tail-calls the base destructor.
GT_FUNCTION(0x08AC43FCu, Class_08CD6690_destroy_and_free, Void, (Game &game, Ptr<Object_08AC43FC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD6690;
        Class_08CD7B80_destroy(game, address_of(self->stream));
        self->method_table = methods_08CD6718;
    }
    operator_delete(game, self);
}

// Five zero words at +0x120..+0x130 of the object, then func_08B0C99C on the object + 8 (tail call).
GT_FUNCTION(0x08AC4440u, Class_08CD6690_clear_words_and_forward, Word, (Game &game, Ptr<Object_08AC43FC> self, u32 first, u32 second, u32 third)) {
    self->stream.archive_data.file_request.method_table = 0u;
    self->stream.archive_data.file_request.f4 = 0u;
    put(game, self + 0x128u, 0u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x130u, 0u);
    return func_08B0C99C(game, address_of(self->stream), first, second, third);
}

GT_FUNCTION(0x08AC4464u, func_08AC4464, Word, (Game &game, Ptr<Object_08AC43FC> self)) {
    self->stream.archive_data.file_request.method_table = 0u;
    self->stream.archive_data.file_request.f4 = 0u;
    const Ptr<Object_08AC0290_1> member = address_of(self->stream);
    return close_and_release_file(game, member);
}

// 0x08AC44E0: base 0x08ABA00C, vtable 0x08CD66B8.
GT_FUNCTION(0x08AC44E0u, Class_08CD66B8_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD5FB8_construct(game, pointer_cast<Object_08AB9E30>(self));
    *self = methods_08CD66B8;
    return methods_08CD66B8;
}

GT_FUNCTION(0x08AC4510u, Class_08CD66B8_construct_2, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD5FB8_construct(game, pointer_cast<Object_08AB9E30>(self));
    *self = methods_08CD66B8;
}

// 0x08AC4540: base 0x08ABA0BC, vtable 0x08CD66B8.
GT_FUNCTION(0x08AC4540u, Class_08CD66B8_construct_3, Word, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    construct_with_value_2(game, pointer_cast<Object_08AB9E30>(self), value);
    *self = methods_08CD66B8;
    return methods_08CD66B8;
}

GT_FUNCTION(0x08AC4570u, Class_08CD66B8_construct_4, Word, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    construct_with_value_2(game, pointer_cast<Object_08AB9E30>(self), value);
    *self = methods_08CD66B8;
    return methods_08CD66B8;
}

GT_FUNCTION(0x08AC45A0u, func_08AC45A0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD66B8;
    return func_08AB9E30(game, pointer_cast<Object_08AB9E30>(self));
}

GT_FUNCTION(0x08AC45B0u, Class_08CD66B8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD66B8;
    return func_08AB9E30(game, pointer_cast<Object_08AB9E30>(self));
}

GT_FUNCTION(0x08AC45C0u, Class_08CD66B8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD66B8;
    {
        GT_FRAME(0x10u);
        func_08AB9E30(game, pointer_cast<Object_08AB9E30>(self));
    }
    operator_delete(game, self);
}

// Whether libc_strcasecmp finds a1 equal to the constant string.
GT_FUNCTION(0x08AC4690u, Class_08CD66B8_is_matching_constant_string, Word, (Game &game, Ptr<u32>, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    const u32 difference = libc_strcasecmp(game, text, text_08CB4708);
    return difference == 0u ? 1u : 0u;
}

// Stores the float argument at +0x2598 of a1, if a1 is not null.
GT_FUNCTION(0x08AC4784u, func_08AC4784, Void, (Game &game, Ptr<u32>, Ptr<Object_08AC4784_1> target, float value)) {
    if (target != 0u) target->f2598 = value;
}

// 0x08AC4850 (a0 = object): locks the object's +0x30 area with 0x08B34888; while the word at +0x25CC is set, sets the byte
// at +0x25DC, runs 0x08B34B2C(lock) and stops once the byte at +0x25B2 is clear (v0 = 1) or the word clears (v0 = 0);
// unlocks with 0x08B34B24.
GT_FUNCTION(0x08AC4850u, wait_while_busy_2, Void, (Game &game, Ptr<Object_08AC4850> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, lock);
    if (self->ring.count != 0u) {
        for (;;) {
            put8(game, self + 0x25DCu, 1u);
            wait_releasing_lock(game, lock);
            if (self->is_playing == 0u) {
                break;
            }
            if (self->ring.count == 0u) break;
        }
    }
    RecursiveLock_release(game, lock);
}

GT_FUNCTION(0x08AC4C24u, Class_08CD6690_seek_position, DoubleWord, (Game &game, Ptr<Object_08AC43FC> self, u32 operation, u32 low, u32 high)) {
    // Applies operation a1 to the 64-bit position at +0x120: set (0), advance from here (1) or from the end (2).
    u32 result_low = 0u;
    u32 result_high = 0u;
    if (operation == 1u) {
        const u32 current_low = self->stream.archive_data.file_request.method_table;
        const u32 current_high = self->stream.archive_data.file_request.f4;
        result_low = low + current_low;
        result_high = high + current_high + (result_low < low ? 1u : 0u);
        self->stream.archive_data.file_request.method_table = result_low;
        self->stream.archive_data.file_request.f4 = result_high;
    } else if (operation == 2u) {
        const Ptr<Object_08C3CC4C_result> size = pointer_cast<Object_08C3CC4C_result>(self->stream.stream);
        const u32 size_low = size->size_low;
        const u32 size_high = size->size_high;
        result_low = size_low + low;
        result_high = size_high + high + (result_low < size_low ? 1u : 0u);
        self->stream.archive_data.file_request.method_table = result_low;
        self->stream.archive_data.file_request.f4 = result_high;
    } else if (operation == 0u) {
        result_low = low;
        result_high = high;
        self->stream.archive_data.file_request.method_table = result_low;
        self->stream.archive_data.file_request.f4 = result_high;
    } else {
        result_low = self->stream.archive_data.file_request.method_table;
        result_high = self->stream.archive_data.file_request.f4;
    }
    return pair(result_low, result_high);
}

// 0x08AC508C: adds a1 to the word at +0x25E4 of a0 between 0x08B344E0 and a tail call to 0x08B3457C, both on the
// sub-object at +8.
GT_FUNCTION(0x08AC508Cu, add_to_counter_locked, Void, (Game &game, Ptr<Object_08AC4B78> self, u32 amount)) {
    GT_FRAME(0x10u);
    const u32 object = self + 0x8u;
    gt_libc_page_heap_heap_lock(game, object);
    self->counter.f24 += amount;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, object);
}

GT_FUNCTION(0x08AC5244u, func_08AC5244, Word, (Game &game, Ptr<Object_08AC4B78> self)) {
    return run_stream_playback_loop(game, self);
}

// Music streaming thread of the player at `self`: per loop it opens the file, finds the MP3 data (RIFF "RMP3" data chunk, or
// a bare stream after an ID3v2 tag whose ReplayGain frames set the volume at +0x25A4), then decodes it with sceMp3 into
// 0x400-sample blocks of the output ring at +0x25C0. Runs again while +0x25B2 (playing) and +0x25B0 (repeat) are set.
GT_FUNCTION(0x08AC524Cu, run_music_stream_thread, Word, (Game &game, Ptr<Object_08AC4850> self)) {
    const Ptr<Object_08AC524C_stream> stream = address_of(self->stream);
    const Ptr<Object_08AC524C_buffer> buffer = self + 0x2600u;
    const Ptr<Object_08ACD404_1> ring_lock = address_of(self->lock);
    const Ptr<Object_08B242AC> ring = address_of(self->ring);
    GT_FRAME(0xC0u);
    GT_LOCAL(u32[3], local_C, 0xCu);
    GT_LOCAL(u32[2], local_18, 0x18u);
    const u32 header = frame.at(0x20u);  // frame id, then size at +4 and flags at +8

    const auto byte = [&](Ptr<u8> address) -> u32 { return *address; };
    const auto playing = [&]() { return byte(address_of(self->is_playing)) != 0u; };
    const auto stop_playing = [&]() { self->is_playing = 0u; };
    const auto little32 = [&](Ptr<Object_08AC524C_address_little32> address) {
        return byte(address_of(address->f0)) | (byte(address_of(address->f1)) << 8) | (byte(address_of(address->f2)) << 16) | (byte(address_of(address->f3)) << 24);
    };
    const auto big32 = [&](Ptr<Object_08AC524C_address_big32> address) {
        return (byte(address_of(address->f0)) << 24) | (byte(address_of(address->f1)) << 16) | (byte(address_of(address->f2)) << 8) | byte(address_of(address->f3));
    };
    // The original reloads these pointers from its frame: the stream, the buffer and the buffer plus 1 to 4.
    const auto frame_stream = [&]() { return word(game, frame.at(0x48u)); };
    const auto data = [&]() { return word(game, frame.at(0x54u)); };
    const auto held = [&](u32 slot) { return byte(word(game, frame.at(slot))); };
    // Virtual calls of the stream: +0x10 read, +0x14 seek (whence, 64-bit offset), +0x18 tell, +0x1C info.
    const auto read = [&](u32 size) {
        const u32 object = frame_stream();
        return call_virtual(game, object, 0x10u, {object, data(), size}).v0;
    };
    const auto seek = [&](u32 whence, u32 low, u32 high) {
        const u32 object = frame_stream();
        return call_virtual(game, object, 0x14u, {object, whence, low, high});
    };
    // True while the position is at least 10 and still inside a tag of `tag_size` bytes.
    const auto inside_tag = [&](u32 tag_size) {
        const u32 object = frame_stream();
        const GuestResult told = call_virtual(game, object, 0x18u, {object});
        const s64 position = static_cast<s64>(pair(told.v0, told.v1));
        return position >= 10 && position < static_cast<s64>(tag_size);
    };
    const auto id_is_text = [&]() {
        for (u32 i = 0u; i < 3u; ++i) {
            const u32 character = static_cast<u32>(s8_at(game, header + i));
            if (is_ascii_alphanumeric(game, character) == 0u) return false;
        }
        return true;
    };
    // RVA2 data: two signed adjustments, averaged, as a factor around 1.0.
    const auto rva_level = [&]() {
        const Ptr<Object_08AC524C_middle> middle = word(game, frame.at(0x6Cu));
        const u32 flags = byte(data());
        s32 left_change = static_cast<s32>((byte(address_of(middle->left_change_high)) << 8) | byte(address_of(middle->left_change_low)));
        s32 right_change = static_cast<s32>((byte(address_of(buffer->right_change.f0)) << 8) | byte(address_of(buffer->right_change.f1)));
        if ((flags & 1u) == 0u) left_change = -left_change;
        if ((flags & 2u) == 0u) right_change = -right_change;
        return static_cast<float>(((left_change + right_change) >> 1) + 0x10000);
    };
    // A dB value in 1/512 steps as a linear gain.
    const auto linear_gain = [&](Ptr<Object_08AC524C_entry_linear_gain> entry) {
        const s32 fixed = (entry->f1 << 8) | static_cast<s32>(byte(address_of(entry->f2)));
        float x = psp_mul(static_cast<float>(fixed), float_of(0x3B000000u));
        x = psp_mul(x, float_of(0x3D4CCCCDu));
        x = psp_mul(x, float_of(0x40135D8Eu));
        return compute_exponential(game, x);
    };
    const auto syncsafe = [](u32 value) {
        return ((value & 0x7F000000u) >> 3) | ((value & 0x007F0000u) >> 2) | ((value & 0x7F00u) >> 1) | (value & 0x7Fu);
    };
    // The frame id read into the header, from the slots that hold the buffer plus 0 to 3.
    const auto store_id = [&](u32 length) {
        const u32 slots[4] = {0x54u, 0x68u, 0x6Cu, 0x70u};
        u32 id[4] = {};
        for (u32 i = 0u; i < length; ++i) id[i] = held(slots[i]);
        for (u32 i = 0u; i < length; ++i) put8(game, header + i, id[i]);
    };

    // The addresses and state the original keeps in its frame.
    put(game, frame.at(0x44u), 0u);  // whether an MP3 handle is reserved
    put(game, frame.at(0x50u), self + 0x5Cu);
    put(game, frame.at(0x4Cu), self + 8u);
    put(game, frame.at(0x54u), buffer);
    put(game, frame.at(0x64u), self + 0x2604u);
    put(game, frame.at(0x68u), self + 0x2601u);
    put(game, frame.at(0x6Cu), self + 0x2602u);
    put(game, frame.at(0x70u), self + 0x2603u);
    put(game, frame.at(0x74u), ring_lock);
    put(game, frame.at(0x7Cu), ring);
    put(game, frame.at(0x48u), stream);
    put(game, frame.at(0x58u), self + 0x2601u);
    put(game, frame.at(0x5Cu), self + 0x2602u);
    put(game, frame.at(0x60u), self + 0x2603u);
    put(game, frame.at(0x78u), ring);

    while (true) {
        func_08B2E0A4(game, get_ranged_priority(game, 1u, 0u));
        if (static_cast<s32>(Class_08CD6690_clear_words_and_forward(game, frame_stream(), word(game, frame.at(0x50u)), 0u, 0u)) < 0) break;
        const auto first_call = [&](u32 slot, u32 a, u32 b, u32 c) {
            const Ptr<Object_08AC524C_seek_table> table = stream->seek_table;
            high_word_before(game, table);
            return call_pointer(game, word(game, table + slot), {frame_stream(), a, b, c}).v0;
        };
        first_call(0x14u, 0u, 0u, 0u);

        u32 data_start = 0u;
        u32 data_size = 0u;
        float volume = 1.0f;

        // Locates the MP3 data; false rejects the file.
        const auto locate = [&]() -> bool {
            const Ptr<Object_08AC524C_seek_table> table = stream->seek_table;
            high_word_before(game, table);
            if (call_pointer(game, table->read_callback, {frame_stream(), data(), 0xCu}).v0 != 0xCu) return false;
            const u32 lead = byte(address_of(buffer->riff_magic_0));
            if (lead == 0x52u && byte(address_of(buffer->riff_magic_1)) == 0x49u && byte(address_of(buffer->riff_magic_2)) == 0x46u && byte(address_of(buffer->riff_magic_3)) == 0x46u) {
                const u32 riff_size = little32(word(game, frame.at(0x64u)));
                const Ptr<Object_08AC524C_form> form = data() + 8u;
                if (byte(address_of(form->rmp3_magic_0)) != 0x52u || byte(address_of(form->f1)) != 0x4Du || byte(address_of(form->rmp3_magic_2)) != 0x50u || byte(address_of(form->rmp3_magic_3)) != 0x33u)
                    return false;
                if (riff_size < 0xDu) return false;
                u32 position = 0xCu;
                while (true) {
                    if (read(8u) != 8u) return false;
                    const u32 length = little32(word(game, frame.at(0x64u)));
                    if (held(0x54u) == 0x64u && held(0x58u) == 0x61u && held(0x5Cu) == 0x74u && held(0x60u) == 0x61u) {
                        data_start = position + 8u;
                        data_size = length;
                        return true;
                    }
                    position = seek(1u, length, 0u).v0;
                    if (position >= riff_size || static_cast<s32>(position) < 12) return false;
                }
            }

            if (lead == 0x49u && byte(address_of(buffer->riff_magic_1)) == 0x44u && byte(address_of(buffer->riff_magic_2)) == 0x33u) {
                const u32 version = byte(address_of(buffer->riff_magic_3));
                if (version == 0xFFu) return false;
                if (byte(address_of(buffer->right_change.f0)) == 0xFFu) return false;
                const u32 raw_size = big32(data() + 6u);
                if ((raw_size & 0x80808080u) != 0u) return false;
                const u32 tag_size = syncsafe(raw_size);
                const Ptr<Object_08AC524C_seek_table> seek_table = stream->seek_table;
                high_word_before(game, seek_table);
                const GuestResult skipped = call_pointer(game, seek_table->seek_callback, {frame_stream(), 0u, 0xAu, 0u});
                data_start = tag_size + 0xAu;
                if (skipped.v0 != 0xAu || skipped.v1 != 0u) return false;

                if (version == 2u) {
                    const float unit = float_of(0x37800080u);
                    while (inside_tag(tag_size)) {
                        if (read(6u) != 6u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = big32(word(game, frame.at(0x70u))) >> 8;
                        store_id(3u);
                        put(game, header + 4u, size);
                        put16(game, header + 8u, 0u);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        if (read(size) != word(game, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (gt_libc_memcmp(game, header, text_08CB4728, 3u) == 0u) {
                            if (held(0x68u) == 0x10u) volume = psp_mul(rva_level(), unit);
                        } else if (!id_is_text()) {
                            break;
                        }
                    }
                } else if (version == 3u) {
                    float track = 1.0f;
                    float best = 1.0f;
                    bool found = false;
                    while (inside_tag(tag_size)) {
                        if (read(0xAu) != 0xAu) {
                            volume = 1.0f;
                            break;
                        }
                        const Ptr<Object_08AC524C_extra> extra = data() + 8u;
                        const u32 size = big32(address_of(buffer->right_change));
                        const u32 flags = (byte(address_of(extra->f0)) << 8) | byte(address_of(extra->f1));
                        store_id(4u);
                        put16(game, header + 8u, flags);
                        put(game, header + 4u, size);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        const u32 got = read(size);
                        if (got != word(game, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (gt_libc_memcmp(game, header, text_08CB472C, 4u) == 0u) {
                            if (held(0x68u) == 0x10u) {
                                track = psp_mul(rva_level(), float_of(0x37800080u));
                                volume = psp_mul(best, track);  // f21 holds the last replay gain once a frame set it (mul.s at 0x08AC5978)
                            }
                        } else if (gt_libc_memcmp(game, header, text_08CB4734, 4u) == 0u) {
                            const Ptr<u8> entry = find_terminator_bounded_2(game, data(), data() + got);
                            if (entry == 0u) break;
                            if (byte(entry) == 1u) {
                                float gain = linear_gain(pointer_cast<Object_08AC524C_entry_linear_gain>(entry));
                                if (found && !(best < gain)) gain = best;
                                best = gain;
                                volume = psp_mul(track, gain);
                                found = true;
                            }
                        } else if (!id_is_text()) {
                            break;
                        }
                    }
                } else if (version == 4u) {
                    float best = 1.0f;
                    bool found = false;
                    while (inside_tag(tag_size)) {
                        if (read(0xAu) != 0xAu) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 raw = big32(address_of(buffer->right_change));
                        store_id(4u);
                        if ((raw & 0x80808080u) != 0u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = syncsafe(raw);
                        const Ptr<Object_08AC524C_extra_v2> extra = data() + 8u;
                        const u32 flags = (byte(address_of(extra->f0)) << 8) | byte(address_of(extra->f1));
                        put16(game, header + 8u, flags);
                        put(game, header + 4u, size);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        const u32 got = read(size);
                        if (got != word(game, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (gt_libc_memcmp(game, header, text_08CB473C, 4u) == 0u) {
                            const Ptr<u8> entry = find_terminator_bounded_2(game, data(), data() + got);
                            if (entry == 0u) break;
                            if (byte(entry) == 1u) {
                                float gain = linear_gain(pointer_cast<Object_08AC524C_entry_linear_gain>(entry));
                                if (found && !(best < gain)) gain = best;
                                best = gain;
                                volume = gain;
                                found = true;
                            }
                        } else if (!id_is_text()) {
                            break;
                        }
                    }
                } else {
                    volume = 1.0f;
                }
            }

            // Refuse MP4 ("ftyp") and ATRAC ("ea3"/"EA3") containers, judged on what the buffer holds now.
            if (byte(address_of(buffer->right_change.f0)) == 0x66u) {
                const Ptr<Object_08AC524C_kind> kind = data();
                if (byte(address_of(kind->type_magic_0)) == 0x74u && byte(address_of(kind->type_magic_1)) == 0x79u && byte(address_of(kind->type_magic_2)) == 0x70u) return false;
            }
            const Ptr<Object_08AC524C_start_of_data> start_of_data = data();
            const u32 lead_byte = byte(address_of(start_of_data->data_magic_0));
            if (((lead_byte == 0x65u && byte(address_of(start_of_data->data_magic_1)) == 0x61u) || (lead_byte == 0x45u && byte(address_of(start_of_data->data_magic_1)) == 0x41u)) &&
                byte(address_of(start_of_data->f2)) == 0x33u)
                return false;

            // A trailing ID3v1 tag ("TAG", 128 bytes) is not part of the data.
            seek(2u, static_cast<u32>(-0x8A), 0xFFFFFFFFu);
            if (read(0x8Au) != 0x8Au) return false;
            const Ptr<Object_08AC524C_tail> tail = data() + 10u;
            const bool tagged = byte(address_of(tail->tag_magic_0)) == 0x54u && byte(address_of(tail->f1)) == 0x41u && byte(address_of(tail->tag_magic_2)) == 0x47u;
            const u32 trailer = tagged ? 0x80u : 0u;
            const u32 object = frame_stream();
            const Ptr<Object_08AC524C_info> info = call_virtual(game, object, 0x1Cu, {object}).v0;
            data_size = info->data_end - data_start - trailer;
            return true;
        };

        if (locate())
            self->volume = volume;
        else
            stop_playing();

        put(game, frame.at(0x40u), 0xFFFFFFFFu);
        if (playing()) {
            put(game, frame.at(0x24u), 0u);
            const u32 input = data();
            put(game, frame.at(0x28u), data_size + data_start);
            put(game, frame.at(0x20u), data_start);
            put(game, frame.at(0x2Cu), 0u);
            put(game, frame.at(0x34u), 0x2000u);
            put(game, frame.at(0x38u), self + 0x4600u);
            put(game, frame.at(0x3Cu), 0x2400u);
            put(game, frame.at(0x30u), input);
            const s32 handle = platform::mp3_reserve_handle(game, frame.at(0x20u));
            if (handle < 0) {
                put(game, frame.at(0x40u), 0xFFFFFFFFu);
                stop_playing();
            } else {
                // Fill, init, 44100 Hz only, no looping, and a decode size the output buffer can hold.
                const auto start = [&]() -> bool {
                    if (static_cast<s32>(feed_mp3_stream_data(game, handle, frame_stream(), data(), 0x2000u, 0u)) <= 0) return false;
                    if (platform::mp3_init(game, handle) < 0) return false;
                    const s32 rate = platform::mp3_get_sampling_rate(game, handle);
                    if (rate < 0 || rate != 0xAC44) return false;
                    if (platform::mp3_set_loop_num(game, handle, 0) < 0) return false;
                    const u32 samples = platform::mp3_get_max_output_sample(game, handle);
                    return static_cast<s32>(samples) >= 0 && (samples << 2) < 0x2401u;
                };
                const bool ready = start();
                if (!ready) stop_playing();
                put(game, frame.at(0x40u), handle);
                put(game, frame.at(0x44u), 1u);
            }
        }

        // First playable file: reserve the audio channel and start the output thread.
        if (signed_of(self->ring.f20) < 0 && playing()) {
            gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x4Cu)));
            self->ring.f20 = allocate_channel_slot(game, 0xFFFFFFFFu, 2u, self + 0x8A00u, 0x1000u);
            self->f25B3 = 1u;
            local_18[0] = 0x08AC5244u;
            local_18[1] = self;
            const u32 priority = func_08B2E134(game, get_ranged_priority(game, 6u, 0u));
            self->thread_record = create_thread_record_with_empty_callback(game, address_of(local_18[0]), priority, 0u);
            gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x4Cu)));
        }

        func_08B2E0A4(game, get_ranged_priority(game, 6u, 0u));

        // Decode and copy into the ring until the stream ends or playback is stopped.
        bool drained = false;
        Ptr<Object_0880D054_2> block = 0u;
        u32 filled = 0u;
        const auto handle = [&]() { return word(game, frame.at(0x40u)); };
        // Takes the next free block of the ring (its pointer at `slot`); false when stopped or there is none.
        const auto take_block = [&](u32 slot) -> bool {
            RecursiveLock_acquire(game, ring_lock);
            Ptr<Object_08AC524C_queue> queue = word(game, frame.at(slot));
            if (queue->f18 == queue->fC) {
                put8(game, self + 0x25DCu, 1u);
                wait_releasing_lock(game, ring_lock);
                if (!playing()) {
                    RecursiveLock_release(game, ring_lock);
                    return false;
                }
            }
            queue = word(game, frame.at(slot));
            block = queue->base + queue->index * queue->stride;
            RecursiveLock_release(game, ring_lock);
            if (block == 0u) {
                local_C[2] = 0u;
                local_C[1] = 0u;
                return false;
            }
            return true;
        };
        // The smaller of the free space (stored at `space_slot`) and what is left at `left_slot`.
        const auto chunk = [&](u32 left_slot, u32 space_slot) {
            const s32 space = static_cast<s32>(0x400u - filled);
            const bool fits = s32_at(game, frame.at(left_slot)) < space;
            put(game, frame.at(space_slot), static_cast<u32>(space));
            return word(game, frame.at(fits ? left_slot : space_slot));
        };
        while (playing() && !drained) {
            const s32 needs_data = platform::mp3_check_stream_data_needed(game, handle());
            if (needs_data < 0) {
                stop_playing();
                break;
            }
            if (needs_data == 1) {
                put8(game, frame.at(0u), 0u);
                if (static_cast<s32>(feed_mp3_stream_data(game, handle(), frame_stream(), data(), 0x2000u, frame.at(0u))) < 0) {
                    stop_playing();
                    break;
                }
                drained = byte(frame.at(0u)) != 0u;
            }
            local_C[0] = 0u;
            const s32 decoded = platform::mp3_decode(game, handle(), address_of(local_C[0]));
            if (decoded < 0) {
                stop_playing();
                break;
            }
            if (decoded == 0) drained = true;
            const u32 samples = static_cast<u32>(decoded >> 2);
            local_C[1] = samples;
            // The last chunk is padded with silence up to a whole block.
            local_C[2] = drained ? ((samples + 0x3FFu) & ~0x3FFu) - samples : 0u;

            while (local_C[1] != 0u) {
                if (!playing()) break;
                if (block == 0u && !take_block(0x7Cu)) break;
                const u32 count = chunk(0x10u, 8u);
                const u32 bytes = count << 2;
                gt_libc_memcpy(game, block + (filled << 2), local_C[0], bytes);
                const u32 left = local_C[1] - count;
                const u32 source = local_C[0] + bytes;
                filled += count;
                local_C[0] = source;
                local_C[1] = left;
                if (filled == 0x400u) {
                    RecursiveLock_acquire(game, word(game, frame.at(0x74u)));
                    block = 0u;
                    advance_write_position(game, ring, 1u);
                    RecursiveLock_release(game, word(game, frame.at(0x74u)));
                    filled = 0u;
                }
            }

            while (local_C[2] != 0u) {
                if (!playing()) break;
                if (block == 0u && !take_block(0x78u)) break;
                const u32 count = chunk(0x14u, 4u);
                gt_libc_memset(game, address_of(block->buffer[filled * 4u]), 0u, count << 2);
                filled += count;
                local_C[2] = local_C[2] - count;
                if (filled == 0x400u) {
                    RecursiveLock_acquire(game, ring_lock);
                    block = 0u;
                    advance_write_position(game, ring, 1u);
                    RecursiveLock_release(game, ring_lock);
                    filled = 0u;
                }
            }
        }

        if (word(game, frame.at(0x44u)) != 0u) {
            platform::mp3_release_handle(game, handle());
            put(game, frame.at(0x44u), 0u);
        }
        func_08AC4464(game, frame_stream());
        gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x4Cu)));
        const u32 repeat = playing() ? byte(address_of(self->repeat)) : 0u;
        gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x4Cu)));
        if (repeat == 0u) break;
    }

    wait_while_busy_2(game, self);
    gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x4Cu)));
    self->f25B3 = 0u;
    const u32 output_thread = self->thread_record;
    self->thread_record = 0u;
    gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x4Cu)));
    if (output_thread != 0u) destroy_and_delete_global_thread(game, output_thread);
    const Ptr<Object_08AEFCF0> released = stop_and_free_channel(game, self->ring.f20, 1u);
    self->f25B4 = 1u;
    return released;
}

GT_FUNCTION(0x08AC6414u, func_08AC6414, Word, (Game &game, Ptr<Object_08AC4850> self)) {
    return run_music_stream_thread(game, self);
}

// Class_08CD6690_construct_2 with other constants:
GT_FUNCTION(0x08AC641Cu, Class_08CD6690_construct, Word, (Game &game, Ptr<Object_08AC43FC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD6690;
    Class_08CD7B80_construct(game, address_of(self->stream));
    for (const u32 offset : {0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u}) put(game, self + offset, 0u);
    return 0u;
}

// 0x08AC646C: sets the vtable at +0 of a0, builds the part at +8 with 0x08B0CC04, zeroes +0x120..+0x12C and +0x130;
// v0 is 0.
GT_FUNCTION(0x08AC646Cu, Class_08CD6690_construct_2, Void, (Game &game, Ptr<Object_08AC43FC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD6690;
    Class_08CD7B80_construct(game, address_of(self->stream));
    for (const u32 offset : {0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08AC64FCu, Class_08CD6690_destroy, Word, (Game &game, Ptr<Object_08AC43FC> self)) {
    self->method_table = methods_08CD6690;
    {
        GT_FRAME(0x10u);
        Class_08CD7B80_destroy(game, address_of(self->stream));
    }
    self->method_table = methods_08CD6718;
    return methods_08CD6718;
}

// shut_down_3 with other constants:
GT_FUNCTION(0x08AC6604u, func_08AC6604, Word, (Game &game, Ptr<Object_08AC4ED4> self)) {
    GT_FRAME(0x10u);
    start_fade_out(game, self, 0.0f);
    release_pending_thread(game, self);
    self->f0 = 0u;
    self->f4 = 0u;
    Class_08CD6708_destroy(game, address_of(self->f25C0));
    Class_08CD6690_destroy(game, address_of(self->f460));
    func_08B28BE0(game);
    frame.close();
    return LightMutex_delete_mutex(game, self + 8u);
}

// 0x08AC6928: base constructor, then the flags byte at +0x28, -1 at +0x2C and the words +0x30..+0x44 cleared; v0 = -1.
GT_FUNCTION(0x08AC6928u, construct_mutex_holder_defaults, Word, (Game &game, Ptr<Object_08AC6928> self)) {
    GT_FRAME(0x10u);
    LightMutex_create(game, address_of(self->mutex));
    put8(game, self + 0x28u, 0u);
    self->mutex.channel.f4 = 0xFFFFFFFFu;
    self->mutex.channel.id = 0u;
    self->mutex.channel.head = 0u;
    put8(game, self + 0x29u, 0u);
    self->mutex.channel.tail = 0u;
    self->mutex.channel.first_node = 0u;
    self->mutex.channel.last_node = 0u;
    self->mutex.channel.owner_thread = 0u;
    return 0xFFFFFFFFu;
}

// Resets the object at a0: calls 0x08B28DCC, then clears the byte and word fields and sets the word at +0x2C to -1 (v0).
GT_FUNCTION(0x08AC6974u, reset_mutex_holder_fields, Void, (Game &game, Ptr<Object_08AC6974> self)) {
    GT_FRAME(0x10u);
    {
        LightMutex_create(game, address_of(self->f0));
    }
    put8(game, self + 0x28u, 0u);
    self->f0.channel.f4 = 0xFFFFFFFFu;
    self->f0.channel.id = 0u;
    self->f0.channel.head = 0u;
    put8(game, self + 0x29u, 0u);
    self->f0.channel.tail = 0u;
    self->f0.channel.first_node = 0u;
    self->f0.channel.last_node = 0u;
    self->f0.channel.owner_thread = 0u;
}

// 0x08AC69C0 (a0 = wanted): the six 0x1C-byte entries at 0x08CFFD90 are searched in order for a first word equal to
// a0; on a match wait_for_signal_locked(entry[8]) is tail-called, otherwise destroy_and_delete_global_thread(a0).
GT_FUNCTION(0x08AC69C0u, wait_for_matching_entry_signal, Void, (Game &game, u32 wanted)) {
    Ptr<Object_08AC69C0_entry> entry = &g_entry_object;
    for (u32 index = 0u; index < 6u; ++index) {
        if (wanted == entry->id) {
            wait_for_signal_locked(game, entry->f8);
            return;
        }
        ++entry;
    }
    destroy_and_delete_global_thread(game, wanted);
}

// 0x08AC6A10: base 0x08ABA00C, vtable 0x08CD6740.
GT_FUNCTION(0x08AC6A10u, Class_08CD6740_construct, Word, (Game &game, Ptr<Object_08AC6A10> self)) {
    GT_FRAME(0x10u);
    Class_08CD5FB8_construct(game, pointer_cast<Object_08AB9E30>(self));
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
    return methods_08CD6740;
}

GT_FUNCTION(0x08AC6A40u, Class_08CD6740_construct_2, Void, (Game &game, Ptr<Object_08AC6A10> self)) {
    GT_FRAME(0x10u);
    Class_08CD5FB8_construct(game, pointer_cast<Object_08AB9E30>(self));
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
}

// 0x08AC6A70: base 0x08ABA0BC, vtable 0x08CD6740.
GT_FUNCTION(0x08AC6A70u, Class_08CD6740_construct_3, Word, (Game &game, Ptr<Object_08AC6A10> self, u32 value)) {
    GT_FRAME(0x10u);
    construct_with_value_2(game, pointer_cast<Object_08AB9E30>(self), value);
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
    return methods_08CD6740;
}

GT_FUNCTION(0x08AC6AA0u, Class_08CD6740_construct_4, Word, (Game &game, Ptr<Object_08AC6A10> self, u32 value)) {
    GT_FRAME(0x10u);
    construct_with_value_2(game, pointer_cast<Object_08AB9E30>(self), value);
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
    return methods_08CD6740;
}

GT_FUNCTION(0x08AC6AD0u, func_08AC6AD0, Word, (Game &game, Ptr<Object_08AC6A10> self)) {
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
    return func_08AB9E30(game, pointer_cast<Object_08AB9E30>(self));
}

GT_FUNCTION(0x08AC6AE0u, Class_08CD6740_destroy, Word, (Game &game, Ptr<Object_08AC6A10> self)) {
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
    return func_08AB9E30(game, pointer_cast<Object_08AB9E30>(self));
}

GT_FUNCTION(0x08AC6AF0u, Class_08CD6740_destroy_and_free, Void, (Game &game, Ptr<Object_08AC6A10> self)) {
    self->method_table = pointer_cast<Object_08AC6C48_table>(methods_08CD6740);
    {
        GT_FRAME(0x10u);
        func_08AB9E30(game, pointer_cast<Object_08AB9E30>(self));
    }
    operator_delete(game, self);
}

// 0x08AC6B24: six records of 0x1C bytes from 0x08CFFD90 are torn down: the word at +4 goes to signal_waiter_locked, the
// byte at +0xC is cleared before that call (the asm loads $a0 at +4, stores the zero, then `jal`), the word at +0 goes
// to destroy_and_delete_global_thread, and the words at +4 and +8 (re-read after those calls) go to func_08B28BE0 + operator_delete when
// non-null; the function ends with a tail call of gt_libc_free(func_08B2B6F4(0x08CFFD58)).
GT_FUNCTION(0x08AC6B24u, Class_08CD6740_destroy_worker_slots, Void, (Game &game)) {
    GT_FRAME(0x20u);
    Ptr<Object_08AC6B24_record> record = pointer_cast<Object_08AC6B24_record>(&g_entry_object);
    for (u32 i = 0u; i < 6u; ++i, ++record) {
        const u32 first = record->f0;
        const Ptr<Object_08ACD404_1> second = record->f4;
        record->fC = 0u;
        signal_waiter_locked(game, second);
        destroy_and_delete_global_thread(game, first);
        u32 member = record->f4;
        if (member != 0u) {
            func_08B28BE0(game);
            operator_delete(game, member);
        }
        member = record->f8;
        if (member != 0u) {
            func_08B28BE0(game);
            operator_delete(game, member);
        }
    }
    frame.close();
    gt_libc_free(game, func_08B2B6F4(game, pointer_cast<Object_08AD68C8>(&g_stream_pool)));
}

// Class_08CD6740_is_supported_stream_kind(_, const char *name) -> whether name is one of the three stream kinds 0x08CB4744 /
// 0x08CB474C / 0x08CB4758 (libc_strcasecmp).
GT_FUNCTION(0x08AC6BD8u, Class_08CD6740_is_supported_stream_kind, Word, (Game &game, Ptr<Object_08AC6A10>, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    for (const u32 kind : {text_08CB4744.address, text_08CB474C.address, text_08CB4758.address})
        if (libc_strcasecmp(game, name, kind) == 0u) return 1u;
    return 0u;
}

// Static constructor/destructor pair: a0 = 1 builds the globals, a0 = 0 destroys them (a1 = 0xFFFF).
GT_FUNCTION(0x08AC6C60u, manage_global_entry_table, Word, (Game &game, u32 construct, u32 priority)) {
    GT_FRAME(0x10u);
    if (construct == 1u && priority == 0xFFFFu) {
        Ptr<Object_08AC6C60_entry> entry = pointer_cast<Object_08AC6C60_entry>(&g_entry_object);
        do {
            entry->f10 = 0u;
            entry->f14 = 0u;
            ++entry;
        } while (entry != data_global_entry_table_end);
        Class_08CD6090_construct(game, &g_stream_pool_config, text_08CB4760, 2u);
        Class_08CD60A8_construct(game, pointer_cast<Object_08C3C1B4>(&g_stream_pool));
        frame.close();
        return LightMutex_create(game, &g_stream_pool_lock);
    }
    if (construct == 0u && priority == 0xFFFFu) {
        LightMutex_delete_mutex(game, &g_stream_pool_lock);
        Class_08CD60A8_destroy(game, pointer_cast<Object_08C3C1B4>(&g_stream_pool));
        frame.close();
        return Class_08CD6090_destroy(game, &g_stream_pool_config);
    }
    return 0xFFFFu;
}

// Allocates one shared buffer and creates the six slots, each with two objects and a thread.
GT_FUNCTION(0x08AC6D38u, Class_08CD6740_create_slot_threads, Word, (Game &game)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 count = get_dynres_blob_second_value(game, pointer_cast<Object_08C1A1B8>(&g_stream_pool_config));
    const u32 total = count * 0x27680u;
    const u32 memory = allocate_aligned_with_retry(game, 0x80u, total);
    u32 result = initialize_pool_2(game, pointer_cast<Object_08AD68C8>(&g_stream_pool), memory, total, 0x27680u);
    Ptr<Object_08AC6D38_slot> slot = pointer_cast<Object_08AC6D38_slot>(&g_entry_object);
    for (u32 index = 0u; index != 6u; ++index, ++slot) {
        slot->fC = 1u;
        slot->fD = 0u;
        slot->f14 = 0u;
        slot->f10 = 0u;
        slot->f18 = 0u;
        const Ptr<Object_08ACD404_1> first = static_cast<u32>(operator_new(game, 0x2Cu));
        RecursiveLock_reset(game, first);
        slot->f4 = first;
        const Ptr<Object_08ACD404_1> second = static_cast<u32>(operator_new(game, 0x2Cu));
        RecursiveLock_reset(game, second);
        slot->f8 = second;
        put(game, frame.at(0xCu), slot);
        put(game, frame.at(8u), 0x08AC7EDCu);
        local_0[0] = 0u;
        local_0[1] = 0x3000u;
        const u32 thread = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), 0u, 0u); result = thread;
        slot->f0 = thread;
    }
    return result;
}

// func_08AC4784 with other constants:
GT_FUNCTION(0x08AC6E68u, func_08AC6E68, Void, (Game &game, Ptr<Object_08AC6A10>, Ptr<Object_08AC6E68_1> target, float value)) {
    if (target != 0u) target->f550 = value;
}

// 0x08AC6F3C (a0 = object, f12 = rate): moves the level at +0x558 by +0x55C (up) or +0x560 (down), clamping it
// to [0, 1] (clearing +0x566 at the bottom), and returns +0x550 * +0x554 * the level.
GT_FUNCTION(0x08AC6F3Cu, update_fade_level_2, Void, (Game &game, Ptr<Object_08AC6F3C> self, float rate)) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float rise = self->rise_rate;
    const bool rising = zero < rise;
    const float up_step = hot::psp_mul(rise, rate);
    float level;
    if (rising) {
        level = self->fade_level + up_step;
        const bool full = one <= level;
        self->fade_level = level;
        if (full) {
            level = one;
            self->rise_rate = zero;
            self->fade_level = one;
        }
    } else {
        const float fall = self->fall_rate;
        const bool falling = zero < fall;
        const float down_step = hot::psp_mul(fall, rate);
        if (falling) {
            level = self->fade_level - down_step;
            const bool empty = level <= zero;
            self->fade_level = level;
            if (empty) {
                level = zero;
                self->fall_rate = zero;
                self->fade_level = zero;
                self->f566 = 0u;
            }
        } else {
            level = self->fade_level;
        }
    }
}

// 0x08AC7288 (constructor): a0+8 and a0+0x438 are constructed, the 0x550..0x5BC block is cleared and set up (1.0f at
// +0x554, -1 at +0x598 / +0x59C), a0+0x578 is initialised with (a0+0x22680, 2), a0+0x5BC is set up and the 0x400-byte
// block at a0+0x34 is zeroed; v0 = the last callee's, and the two words at +0 and +4 are cleared last.
GT_FUNCTION(0x08AC7288u, construct_buffer_object, Word, (Game &game, Ptr<Object_08AC7288> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    Class_08CD7B80_construct(game, address_of(self->f438));
    put8(game, self + 0x565u, 0u);
    self->f438.archive_data.file_request.f4 = std::bit_cast<u32>(1.0f);
    put8(game, self + 0x566u, 0u);
    self->f438.archive_data.file_request.method_table = 0u;
    put8(game, self + 0x567u, 0u);
    put(game, self + 0x558u, 0u);
    put(game, self + 0x55Cu, 0u);
    put(game, self + 0x560u, 0u);
    self->f438.archive_data.file_request.f14 = 0u;
    put8(game, self + 0x568u, 0u);
    put8(game, self + 0x569u, 0u);
    self->f438.archive_data.file_request.f1C = 0u;
    self->f438.archive_data.file_request.f20 = 0u;
    self->f438.archive_data.file_request.f24 = 0u;  // the delay slot of the jal
    Class_08CD6790_construct(game, address_of(self->f438.archive_data.file_request.f28), self + 0x22680u, 2u);
    self->f59C = 0xFFFFFFFFu;
    self->f598 = 0xFFFFFFFFu;
    self->f594 = 0u;
    self->f5A0 = 0u;
    self->f5A4 = 0u;
    self->f5A8 = 0u;
    self->f5AC = 0u;
    self->f5B0 = 0u;
    self->f5B4 = 0u;
    self->f5B8 = 0u;  // the delay slot of the jal
    reset_mutex_holder_fields(game, address_of(self->mutex_holder));
    const u32 result = gt_libc_memset(game, self + 0x34u, 0u, 0x400u);
    self->f4 = 0u;
    self->f0 = 0u;
    return result;
}

// 0x08AC735C: 0x08AC7140(a0); then 0x08B28DC4(a0) as a tail call.
GT_FUNCTION(0x08AC735Cu, release_atrac_id_and_mutex, Word, (Game &game, Ptr<Object_08AC6FE0> self)) {
    {
        GT_FRAME(0x10u);
        release_atrac_id(game, self);
    }
    return LightMutex_delete_mutex(game, self);
}

// 0x08AC7488 (a0 = object): 0x08B344E0 on the object, then platform::atrac_get_remain_frame(word(a0+0x2C), &count): a non-zero answer sets the
// byte at +0x28 and leaves v0 = 0; a signed count above zero and below the signed word at +0x38 answers 1; then 0x08B3457C.
GT_FUNCTION(0x08AC7488u, is_remaining_frame_count_low, Word, (Game &game, Ptr<Object_08AC6FE0> self)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 handle = self->stream_handle;
    put(game, frame.at(0), 0u);
    const u32 answered = platform::atrac_get_remain_frame(game, handle, frame.at(0));
    const u32 count = word(game, frame.at(0));
    u32 result = 0u;
    if (answered != 0u) {
        self->f28 = 1u;
    } else if (static_cast<s32>(count) > 0 && static_cast<s32>(count) < static_cast<s32>(self->frame_limit)) {
        result = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, self);
    return result;
}

GT_FUNCTION(0x08AC7508u, is_decode_finished, Word, (Game &game, Ptr<Object_08AC6FE0> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 flag = self->is_decode_finished;
    gt_libc_page_heap_heap_unlock(game, self);
    return flag;
}

// 0x08AC7820 (a0 = this): the vtable-free init 0x08AC76E8(this, 0.0f), 0x08AC77B0(this), the words at +0 and +4
// zeroed, then 0x08AC718C(this + 0x5BC), 0x08C3CCD0(this + 0x578), 0x08B0C808(this + 0x438) and the tail call
// 0x08B28BE0(this + 8).
GT_FUNCTION(0x08AC7820u, shut_down_3, Void, (Game &game, Ptr<Object_08AC766C> self)) {
    GT_FRAME(0x10u);
    start_fade_out_2(game, self, 0.0f);
    wait_for_pending_worker(game, self);
    self->f0 = 0u;
    self->f4 = 0u;
    release_atrac_member_of_08ac766c(game, address_of(self->f5BC));
    Class_08CD6790_destroy(game, address_of(self->worker.archive_data.file_request.f28));
    Class_08CD7B80_destroy(game, address_of(self->worker));
    frame.close();
    func_08B28BE0(game);
}

// Class_08CD6740_shut_down_and_recycle(_, x): for x, wait_for_pending_worker(x); then under the lock 0x08CFFD30, shut_down_3(x) and
// push_node_onto_pool_free_list(0x08CFFD58, x).
GT_FUNCTION(0x08AC7874u, Class_08CD6740_shut_down_and_recycle, Void, (Game &game, Ptr<Object_08AC6A10>, Ptr<Object_08AC766C> x)) {
    if (x == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)wait_for_pending_worker(game, x);
        (void)gt_libc_page_heap_heap_lock(game, &g_stream_pool_lock);
        (void)shut_down_3(game, x);
        (void)push_node_onto_pool_free_list(game, &g_stream_pool, pointer_cast<Object_08B2B800_1>(x));
    }
    gt_libc_page_heap_heap_unlock(game, &g_stream_pool_lock);
}

GT_FUNCTION(0x08AC78E8u, shut_down_4, Void, (Game &game, Ptr<Object_08AC766C> self)) {
    GT_FRAME(0x10u);
    start_fade_out_2(game, self, 0.0f);
    wait_for_pending_worker(game, self);
    self->f0 = 0u;
    self->f4 = 0u;
    release_atrac_member_of_08ac766c(game, address_of(self->f5BC));
    Class_08CD6790_destroy(game, address_of(self->worker.archive_data.file_request.f28));
    Class_08CD7B80_destroy(game, address_of(self->worker));
    frame.close();
    func_08B28BE0(game);
}

// Takes the first free one of the six 0x1C-byte slots at 0x08CFFD90 and returns its first word; when all are busy,
// hands the request to create_tagged_thread_record.
GT_FUNCTION(0x08AC79B0u, dispatch_to_free_worker, Word, (Game &game, Ptr<Object_08AC79B0> request, u32 extra)) {
    GT_FRAME(0x30u);

    Ptr<Object_08AC79B0_slot> slot = pointer_cast<Object_08AC79B0_slot>(&g_entry_object);
    for (u32 index = 0u; index != 6u; ++index, ++slot) {
        const Ptr<Object_08ACD404_1> lock = slot->f8;
        RecursiveLock_acquire(game, lock);
        const u32 busy = slot->fD;
        if (busy == 0u) {
            slot->fD = 1u;
            const Ptr<Object_08AC7E5C> second = request->f4;
            const u32 first = request->f0;
            const Ptr<Object_08ACD404_1> target = slot->target;
            slot->f14 = second;
            slot->f10 = first;
            slot->extra = extra;
            signal_waiter_locked(game, target);
            const u32 answer = slot->answer;
            RecursiveLock_release(game, lock);
            return answer;
        }
        RecursiveLock_release(game, lock);
    }
    const u32 arguments = frame.at(0u);
    put(game, arguments + 4u, 0x3000u);
    put(game, arguments, 0u);
    return create_tagged_thread_record(game, request, arguments, extra, 0u);
}

GT_FUNCTION(0x08AC7D2Cu, func_08AC7D2C, Word, (Game &game, Ptr<Object_08AC7A98> self)) {
    return run_audio_decode_loop(game, self);
}

// Thread loop: while the run flag is set, feeds the stream when it is ready, otherwise sleeps.
GT_FUNCTION(0x08AC7D34u, run_stream_feed_loop, Word, (Game &game, Ptr<Object_08AC6F3C> self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD404_1> queue = address_of(self->queue_lock);
    const Ptr<Object_08B242AC> stream = address_of(self->stream);
    while (self->f568 != 0u) {
        if (self->f565 != 0u || stream->count == 0u) {
            sleep_microseconds(game, 0x10000u | 0x86A0u);
            continue;
        }
        const float base = self->base;
        const float volume = self->volume;
        const float scale = self->fade_level;
        const u32 channel = self->stream.f20;
        const float level = hot::psp_mul(hot::psp_mul(volume, base), scale);
        set_channel_volumes_from_floats(game, channel, level, level);
        const u32 offset = stream->f10;
        const u32 size = stream->read_index;
        const u32 index = stream->stride;
        const u32 extra = self->stream.f28;
        write_to_channel_ring(game, self->stream.f20, offset + size * index, extra, 1u);
        advance_read_position(game, stream, 1u);
        if (u8_at(game, self + 0x594u) != 0u) {
            RecursiveLock_acquire(game, queue);
            put8(game, self + 0x594u, 0u);
            pulse_first_waiter(game, queue);
            RecursiveLock_release(game, queue);
        }
        update_fade_level_2(game, self, std::bit_cast<float>(0x3CBE37C6u));
        advance_looping_position(game, self, 0x400u);
    }
    return 0u;
}

GT_FUNCTION(0x08AC7E54u, func_08AC7E54, Word, (Game &game, Ptr<Object_08AC6F3C> self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    return run_stream_feed_loop(game, self, a1, a2, a3, a4, a5, a6, a7);
}

// 0x08AC7E5C (a0 = object): the same shape as 0x08AC4850 on this object's own slots — lock at +8, flag word at +0x584,
// byte at +0x594 and the word at +0x566 — v0 = 1 when the byte went clear.
GT_FUNCTION(0x08AC7E5Cu, wait_while_busy_3, Void, (Game &game, Ptr<Object_08AC7E5C> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, lock);
    if (self->f584 != 0u) {
        for (;;) {
            self->f594 = 1u;
            wait_releasing_lock(game, lock);
            if (self->is_running == 0u) {
                break;
            }
            if (self->f584 == 0u) break;
        }
    }
    RecursiveLock_release(game, lock);
}

// 0x08AC7EDC (a0 = an object with a member at +4, a worker at +8, a callback at +0x10 with its argument at +0x14,
// a reporter at +0x18 and the loop flags at +0xC / +0xD): until the byte at +0xC is clear: raise_thread_priority,
// wait_for_signal_locked([a0 + 4]), RecursiveLock_acquire(worker), RecursiveLock_release(worker), func_08B2E0EC(reporter), the callback
// (a0 = its argument) when non-null, the byte at +0xD cleared, then RecursiveLock_acquire(worker), pulse_waiter_or_set_pending(worker)
// (the clear sits in that call's delay slot) and RecursiveLock_release(worker) again. v0 = 0 on the way out (the byte).
GT_FUNCTION(0x08AC7EDCu, run_callback_worker_loop, Word, (Game &game, Ptr<Object_08AC7EDC> self)) {
    GT_FRAME(0x20u);
    for (;;) {
        raise_thread_priority(game);
        wait_for_signal_locked(game, self->lock);
        const u32 flag = self->fC;
        if (flag == 0u) {
            return 0u;
        }
        const Ptr<Object_08ACD404_1> worker = self->worker;
        RecursiveLock_acquire(game, worker);
        const u32 callback = self->callback;
        const u32 argument_value = self->f14;
        const u32 reporter = self->reporter;
        RecursiveLock_release(game, worker);
        func_08B2E0EC(game, reporter);
        if (callback != 0u) call_pointer(game, callback, {argument_value});
        const Ptr<Object_08ACD404_1> next_worker = self->worker;  // the original re-reads it after the callback
        RecursiveLock_acquire(game, next_worker);
        self->fD = 0u;
        pulse_waiter_or_set_pending(game, next_worker);
        RecursiveLock_release(game, next_worker);
    }
}

} // namespace gt::game
