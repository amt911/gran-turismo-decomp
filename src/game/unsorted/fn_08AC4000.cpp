// Functions from 08AC4000 on, in address order.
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

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AC4050u, func_08AC4050, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_08AC3FD4(game, object, a1);
}

GT_FUNCTION(0x08AC406Cu, func_08AC406C, Word, (Game &game, u32 object, u32 source, u32 length)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (!(static_cast<s32>(length) < 0x118) && word(game, source) == 0x53423031u) {
        const u32 destination = object + 0xC94u;
        const bool unaligned = ((source | destination) & 0x3u) != 0u;
        // a misaligned 32-bit read is the original's `lwl`/`lwr` pair: four bytes, little-endian
        auto load_word = [&](u32 address) {
            return u8_at(game, address) | (u8_at(game, address + 0x1u) << 8) | (u8_at(game, address + 0x2u) << 16) | (u8_at(game, address + 0x3u) << 24);
        };
        auto copy_word = [&](u32 to, u32 from) {
            if (unaligned) put(game, to, load_word(from));
            else put(game, to, word(game, from));
        };
        u32 from = source, to = destination;
        do {
            copy_word(to, from);
            copy_word(to + 0x4u, from + 0x4u);
            copy_word(to + 0x8u, from + 0x8u);
            copy_word(to + 0xCu, from + 0xCu);
            from += 0x10u;
            to += 0x10u;
        } while (from != source + 0x110u);
        copy_word(to, from);
        copy_word(to + 0x4u, from + 0x4u);
        put8(game, object + 0xD2Bu, 0u);
        result = func_08AC3DDC(game, object + 0x9DCu, object + 0xCACu) != 0u ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x08AC416Cu, func_08AC416C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_08AC406C(game, object, a1, a2);
}

// 0x08AC4188 (a0 = self): resets the object's fields, calls two setup functions, then tail-calls 0x08AC30AC on self+0xC94.
GT_FUNCTION(0x08AC4188u, func_08AC4188, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x10u, 0x40400000u); // 3.0f
        put8(game, self + 5u, 0);
        put(game, self, 0u);
        put(game, self + 8u, 0xFFFFFFFFu);
        put8(game, self + 4u, 0);
        put(game, self + 0xCu, 0x3F800000u); // 1.0f
        const u32 p = func_08B1ECC8(game);
        func_08B1EDE0(game, self + 0x14u, p);
        func_08AC2E7C(game, self + 0x9DCu);
    }
    return func_08AC30AC(game, self + 0xC94u);
}

// 0x08AC41F4 (a0 = the object): the fields start as 3.0f (+0x10) and 1.0f (+0xC), +0 is cleared, +8 is -1 and the bytes +4 / +5
// are 0; 0x08B1ECC8's answer goes to 0x08B1EDE0(object + 0x14, answer), 0x08AC2E7C runs on +0x9DC, and the tail call is
// 0x08AC30AC(object + 0xC94).
GT_FUNCTION(0x08AC41F4u, func_08AC41F4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put_float(game, self + 0x10u, 3.0f);
        put(game, self, 0u);
        put(game, self + 8u, 0xFFFFFFFFu);
        put8(game, self + 4u, 0u);
        put8(game, self + 5u, 0u);
        put_float(game, self + 0xCu, 1.0f);
        const u32 answer = func_08B1ECC8(game);
        func_08B1EDE0(game, self + 0x14u, answer);
        func_08AC2E7C(game, self + 0x9DCu);
    }
    func_08AC30AC(game, self + 0xC94u);
}

GT_FUNCTION(0x08AC4260u, func_08AC4260, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        u32 self = a0;
        const u32 obj = static_cast<u32>(func_08B62344(game, 0x0DACu));
        func_08AC41F4(game, obj);
        put(game, self, obj);
        result = 0x08D70000u;
        if (s8_at(game, 0x08D77198u) == 0) {
            answer = static_cast<u32>(func_08B6441C(game, 0x08D77198u)); result = answer;
            if (answer != 0u) {
                put(game, 0x08D771A0u, 0x08CD6660u);
                result = static_cast<u32>(func_08B64494(game, 0x08D77198u));
            }
        }
        put(game, self + 4u, 0x08D771A0u);
    }
    return result;
}

// Destructor: vtable at 0, destroys the member at +8, swaps in the second vtable, then tail-calls the base destructor.
GT_FUNCTION(0x08AC43FCu, func_08AC43FC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD6690u);
        func_08B0C808(game, self + 8u);
        put(game, self, 0x08CD6718u);
    }
    func_08B64654(game, self);
}

// 0x08AC4440: five zero words at +0x120..+0x130 of the object, then func_08B0C99C on the object + 8 (tail call).
GT_FUNCTION(0x08AC4440u, func_08AC4440, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self + 0x120u, 0u);
    put(game, self + 0x124u, 0u);
    put(game, self + 0x128u, 0u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x130u, 0u);
    return func_08B0C99C(game, self + 8u, a1, a2, a3);
}

GT_FUNCTION(0x08AC4464u, func_08AC4464, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x120u, 0u);
    put(game, a0 + 0x124u, 0u);
    const u32 next_a0 = a0 + (8u);
    return func_08B0C778(game, next_a0);
}

// 0x08AC44E0: base 0x08ABA00C, vtable 0x08CD66B8.
GT_FUNCTION(0x08AC44E0u, func_08AC44E0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08ABA00C(game, self);
    put(game, self, 0x08CD66B8u);
    return 0x08CD66B8u;
}

GT_FUNCTION(0x08AC4510u, func_08AC4510, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08ABA00C(game, self);
    put(game, self, 0x08CD66B8u);
}

// 0x08AC4540: base 0x08ABA0BC, vtable 0x08CD66B8.
GT_FUNCTION(0x08AC4540u, func_08AC4540, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08ABA0BC(game, self, a1);
    put(game, self, 0x08CD66B8u);
    return 0x08CD66B8u;
}

GT_FUNCTION(0x08AC4570u, func_08AC4570, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08ABA0BC(game, self, a1);
    put(game, self, 0x08CD66B8u);
    return 0x08CD66B8u;
}

GT_FUNCTION(0x08AC45A0u, func_08AC45A0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD66B8u);
    return func_08AB9E30(game, self);
}

GT_FUNCTION(0x08AC45B0u, func_08AC45B0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD66B8u);
    return func_08AB9E30(game, self);
}

GT_FUNCTION(0x08AC45C0u, func_08AC45C0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD66B8u);
    {
        Frame frame(game, 0x10u);
        func_08AB9E30(game, self);
    }
    func_08B64654(game, self);
}

// Whether func_08B7B8C4 finds a1 equal to the constant string.
GT_FUNCTION(0x08AC4690u, func_08AC4690, Word, (Game &game, u32, u32 text)) {
    const Frame frame(game, 0x10u);
    const u32 difference = static_cast<u32>(func_08B7B8C4(game, text, 0x08CB4708u));
    return difference == 0u ? 1u : 0u;
}

// Stores the float argument at +0x2598 of a1, if a1 is not null.
GT_FUNCTION(0x08AC4784u, func_08AC4784, Void, (Game &game, u32, u32 target, float f0)) {
    if (target != 0u) put_float(game, target + 0x2598u, f0);
}

// 0x08AC4850 (a0 = object): locks the object's +0x30 area with 0x08B34888; while the word at +0x25CC is set, sets the byte
// at +0x25DC, runs 0x08B34B2C(lock) and stops once the byte at +0x25B2 is clear (v0 = 1) or the word clears (v0 = 0);
// unlocks with 0x08B34B24.
GT_FUNCTION(0x08AC4850u, func_08AC4850, Void, (Game &game, u32 self)) {
    const u32 lock = self + 0x30u;
    Frame frame(game, 0x10u);
    func_08B34888(game, lock);
    if (word(game, self + 0x25CCu) != 0u) {
        for (;;) {
            put8(game, self + 0x25DCu, 1u);
            func_08B34B2C(game, lock);
            if (u8_at(game, self + 0x25B2u) == 0u) {
                break;
            }
            if (word(game, self + 0x25CCu) == 0u) break;
        }
    }
    func_08B34B24(game, lock);
}

GT_FUNCTION(0x08AC4C24u, func_08AC4C24, DoubleWord, (Game &game, u32 self, u32 operation, u32 low, u32 high)) {
    // Applies operation a1 to the 64-bit position at +0x120: set (0), advance from here (1) or from the end (2).
    u32 result_low = 0u;
    u32 result_high = 0u;
    if (operation == 1u) {
        const u32 current_low = word(game, self + 0x120u);
        const u32 current_high = word(game, self + 0x124u);
        result_low = low + current_low;
        result_high = high + current_high + (result_low < low ? 1u : 0u);
        put(game, self + 0x120u, result_low);
        put(game, self + 0x124u, result_high);
    } else if (operation == 2u) {
        const u32 size = word(game, self + 0x10u);
        const u32 size_low = word(game, size + 0xB8u);
        const u32 size_high = word(game, size + 0xBCu);
        result_low = size_low + low;
        result_high = size_high + high + (result_low < size_low ? 1u : 0u);
        put(game, self + 0x120u, result_low);
        put(game, self + 0x124u, result_high);
    } else if (operation == 0u) {
        result_low = low;
        result_high = high;
        put(game, self + 0x120u, result_low);
        put(game, self + 0x124u, result_high);
    } else {
        result_low = word(game, self + 0x120u);
        result_high = word(game, self + 0x124u);
    }
    return pair(result_low, result_high);
}

// 0x08AC508C: adds a1 to the word at +0x25E4 of a0 between 0x08B344E0 and a tail call to 0x08B3457C, both on the
// sub-object at +8.
GT_FUNCTION(0x08AC508Cu, func_08AC508C, Void, (Game &game, u32 self, u32 amount)) {
    Frame frame(game, 0x10u);
    const u32 object = self + 0x8u;
    gt_libc_page_heap_heap_lock(game, object);
    put(game, self + 0x25E4u, word(game, self + 0x25E4u) + amount);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, object);
}

GT_FUNCTION(0x08AC5244u, func_08AC5244, Word, (Game &game, u32 a0)) {
    return func_08AC50DC(game, a0);
}

// Music streaming thread of the player at `self`: per loop it opens the file, finds the MP3 data (RIFF "RMP3" data chunk, or
// a bare stream after an ID3v2 tag whose ReplayGain frames set the volume at +0x25A4), then decodes it with sceMp3 into
// 0x400-sample blocks of the output ring at +0x25C0. Runs again while +0x25B2 (playing) and +0x25B0 (repeat) are set.
GT_FUNCTION(0x08AC524Cu, func_08AC524C, Word, (Game &game, u32 self)) {
    const u32 stream = self + 0x460u;
    const u32 buffer = self + 0x2600u;
    const u32 ring_lock = self + 0x30u;
    const u32 ring = self + 0x25C0u;
    Frame frame(game, 0xC0u);
    const u32 header = frame.at(0x20u);  // frame id, then size at +4 and flags at +8

    const auto byte = [&](u32 address) -> u32 { return u8_at(game, address); };
    const auto playing = [&]() { return byte(self + 0x25B2u) != 0u; };
    const auto stop_playing = [&]() { put8(game, self + 0x25B2u, 0u); };
    const auto little32 = [&](u32 address) {
        return byte(address) | (byte(address + 1u) << 8) | (byte(address + 2u) << 16) | (byte(address + 3u) << 24);
    };
    const auto big32 = [&](u32 address) {
        return (byte(address) << 24) | (byte(address + 1u) << 16) | (byte(address + 2u) << 8) | byte(address + 3u);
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
            if (func_08AC447C(game, character) == 0u) return false;
        }
        return true;
    };
    // RVA2 data: two signed adjustments, averaged, as a factor around 1.0.
    const auto rva_level = [&]() {
        const u32 middle = word(game, frame.at(0x6Cu));
        const u32 flags = byte(data());
        s32 left_change = static_cast<s32>((byte(middle) << 8) | byte(middle + 1u));
        s32 right_change = static_cast<s32>((byte(buffer + 4u) << 8) | byte(buffer + 5u));
        if ((flags & 1u) == 0u) left_change = -left_change;
        if ((flags & 2u) == 0u) right_change = -right_change;
        return static_cast<float>(((left_change + right_change) >> 1) + 0x10000);
    };
    // A dB value in 1/512 steps as a linear gain.
    const auto linear_gain = [&](u32 entry) {
        const s32 fixed = (s8_at(game, entry + 1u) << 8) | static_cast<s32>(byte(entry + 2u));
        float x = psp_mul(static_cast<float>(fixed), float_of(0x3B000000u));
        x = psp_mul(x, float_of(0x3D4CCCCDu));
        x = psp_mul(x, float_of(0x40135D8Eu));
        return func_08B84954(game, x);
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
        func_08B2E0A4(game, func_08B2E314(game, 1u, 0u));
        if (static_cast<s32>(func_08AC4440(game, frame_stream(), word(game, frame.at(0x50u)), 0u, 0u)) < 0) break;
        const auto first_call = [&](u32 slot, u32 a, u32 b, u32 c) {
            const u32 table = word(game, stream);
            high_word_before(game, table);
            return call_pointer(game, word(game, table + slot), {frame_stream(), a, b, c}).v0;
        };
        first_call(0x14u, 0u, 0u, 0u);

        u32 data_start = 0u;
        u32 data_size = 0u;
        float volume = 1.0f;

        // Locates the MP3 data; false rejects the file.
        const auto locate = [&]() -> bool {
            const u32 table = word(game, stream);
            high_word_before(game, table);
            if (call_pointer(game, word(game, table + 0x10u), {frame_stream(), data(), 0xCu}).v0 != 0xCu) return false;
            const u32 lead = byte(buffer);
            if (lead == 0x52u && byte(buffer + 1u) == 0x49u && byte(buffer + 2u) == 0x46u && byte(buffer + 3u) == 0x46u) {
                const u32 riff_size = little32(word(game, frame.at(0x64u)));
                const u32 form = data() + 8u;
                if (byte(form) != 0x52u || byte(form + 1u) != 0x4Du || byte(form + 2u) != 0x50u || byte(form + 3u) != 0x33u)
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

            if (lead == 0x49u && byte(buffer + 1u) == 0x44u && byte(buffer + 2u) == 0x33u) {
                const u32 version = byte(buffer + 3u);
                if (version == 0xFFu) return false;
                if (byte(buffer + 4u) == 0xFFu) return false;
                const u32 raw_size = big32(data() + 6u);
                if ((raw_size & 0x80808080u) != 0u) return false;
                const u32 tag_size = syncsafe(raw_size);
                const u32 seek_table = word(game, stream);
                high_word_before(game, seek_table);
                const GuestResult skipped = call_pointer(game, word(game, seek_table + 0x14u), {frame_stream(), 0u, 0xAu, 0u});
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
                        if (gt_libc_memcmp(game, header, 0x08CB4728u, 3u) == 0u) {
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
                        const u32 extra = data() + 8u;
                        const u32 size = big32(buffer + 4u);
                        const u32 flags = (byte(extra) << 8) | byte(extra + 1u);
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
                        if (gt_libc_memcmp(game, header, 0x08CB472Cu, 4u) == 0u) {
                            if (held(0x68u) == 0x10u) {
                                track = psp_mul(rva_level(), float_of(0x37800080u));
                                volume = psp_mul(best, track);  // f21 holds the last replay gain once a frame set it (mul.s at 0x08AC5978)
                            }
                        } else if (gt_libc_memcmp(game, header, 0x08CB4734u, 4u) == 0u) {
                            const u32 entry = func_08AC44A0(game, data(), data() + got);
                            if (entry == 0u) break;
                            if (byte(entry) == 1u) {
                                float gain = linear_gain(entry);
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
                        const u32 raw = big32(buffer + 4u);
                        store_id(4u);
                        if ((raw & 0x80808080u) != 0u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = syncsafe(raw);
                        const u32 extra = data() + 8u;
                        const u32 flags = (byte(extra) << 8) | byte(extra + 1u);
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
                        if (gt_libc_memcmp(game, header, 0x08CB473Cu, 4u) == 0u) {
                            const u32 entry = func_08AC44A0(game, data(), data() + got);
                            if (entry == 0u) break;
                            if (byte(entry) == 1u) {
                                float gain = linear_gain(entry);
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
            if (byte(buffer + 4u) == 0x66u) {
                const u32 kind = data();
                if (byte(kind + 5u) == 0x74u && byte(kind + 6u) == 0x79u && byte(kind + 7u) == 0x70u) return false;
            }
            const u32 start_of_data = data();
            const u32 lead_byte = byte(start_of_data);
            if (((lead_byte == 0x65u && byte(start_of_data + 1u) == 0x61u) || (lead_byte == 0x45u && byte(start_of_data + 1u) == 0x41u)) &&
                byte(start_of_data + 2u) == 0x33u)
                return false;

            // A trailing ID3v1 tag ("TAG", 128 bytes) is not part of the data.
            seek(2u, static_cast<u32>(-0x8A), 0xFFFFFFFFu);
            if (read(0x8Au) != 0x8Au) return false;
            const u32 tail = data() + 10u;
            const bool tagged = byte(tail) == 0x54u && byte(tail + 1u) == 0x41u && byte(tail + 2u) == 0x47u;
            const u32 trailer = tagged ? 0x80u : 0u;
            const u32 object = frame_stream();
            const u32 info = call_virtual(game, object, 0x1Cu, {object}).v0;
            data_size = word(game, info + 0xB8u) - data_start - trailer;
            return true;
        };

        if (locate())
            put_float(game, self + 0x25A4u, volume);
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
            const u32 handle = call_address(game, 0x08C7ACC0u, {frame.at(0x20u), 0x2000u, 0xFFFFFFFFu, input}).v0;
            if (static_cast<s32>(handle) < 0) {
                put(game, frame.at(0x40u), 0xFFFFFFFFu);
                stop_playing();
            } else {
                // Fill, init, 44100 Hz only, no looping, and a decode size the output buffer can hold.
                const auto start = [&]() -> bool {
                    if (static_cast<s32>(func_08AC4CB8(game, handle, frame_stream(), data(), 0x2000u, 0u)) <= 0) return false;
                    if (static_cast<s32>(call_address(game, 0x08C7ACE8u, {handle}).v0) < 0) return false;
                    const u32 rate = call_address(game, 0x08C7ACF8u, {handle}).v0;
                    if (static_cast<s32>(rate) < 0 || rate != 0xAC44u) return false;
                    if (static_cast<s32>(call_address(game, 0x08C7ACE0u, {handle, 0u}).v0) < 0) return false;
                    const u32 samples = call_address(game, 0x08C7ACF0u, {handle, 1u}).v0;
                    return static_cast<s32>(samples) >= 0 && (samples << 2) < 0x2401u;
                };
                const bool ready = start();
                if (!ready) stop_playing();
                put(game, frame.at(0x40u), handle);
                put(game, frame.at(0x44u), 1u);
            }
        }

        // First playable file: reserve the audio channel and start the output thread.
        if (s32_at(game, self + 0x25E0u) < 0 && playing()) {
            gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x4Cu)));
            put(game, self + 0x25E0u, func_08AF0508(game, 0xFFFFFFFFu, 2u, self + 0x8A00u, 0x1000u));
            put8(game, self + 0x25B3u, 1u);
            put(game, frame.at(0x18u), 0x08AC5244u);
            put(game, frame.at(0x1Cu), self);
            const u32 priority = func_08B2E134(game, func_08B2E314(game, 6u, 0u));
            put(game, self + 0x25BCu, func_08B1B96C(game, frame.at(0x18u), priority, 0u));
            gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x4Cu)));
        }

        func_08B2E0A4(game, func_08B2E314(game, 6u, 0u));

        // Decode and copy into the ring until the stream ends or playback is stopped.
        bool drained = false;
        u32 block = 0u;
        u32 filled = 0u;
        const auto handle = [&]() { return word(game, frame.at(0x40u)); };
        // Takes the next free block of the ring (its pointer at `slot`); false when stopped or there is none.
        const auto take_block = [&](u32 slot) -> bool {
            func_08B34888(game, ring_lock);
            u32 queue = word(game, frame.at(slot));
            if (word(game, queue + 0x18u) == word(game, queue + 0xCu)) {
                put8(game, self + 0x25DCu, 1u);
                func_08B34B2C(game, ring_lock);
                if (!playing()) {
                    func_08B34B24(game, ring_lock);
                    return false;
                }
            }
            queue = word(game, frame.at(slot));
            block = word(game, queue + 0x10u) + word(game, queue + 4u) * word(game, queue + 0x14u);
            func_08B34B24(game, ring_lock);
            if (block == 0u) {
                put(game, frame.at(0x14u), 0u);
                put(game, frame.at(0x10u), 0u);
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
            const s32 needs_data = static_cast<s32>(call_address(game, 0x08C7AD10u, {handle()}).v0);
            if (needs_data < 0) {
                stop_playing();
                break;
            }
            if (needs_data == 1) {
                put8(game, frame.at(0u), 0u);
                if (static_cast<s32>(func_08AC4CB8(game, handle(), frame_stream(), data(), 0x2000u, frame.at(0u))) < 0) {
                    stop_playing();
                    break;
                }
                drained = byte(frame.at(0u)) != 0u;
            }
            put(game, frame.at(0xCu), 0u);
            const s32 decoded = static_cast<s32>(call_address(game, 0x08C7AD08u, {handle(), frame.at(0xCu)}).v0);
            if (decoded < 0) {
                stop_playing();
                break;
            }
            if (decoded == 0) drained = true;
            const u32 samples = static_cast<u32>(decoded >> 2);
            put(game, frame.at(0x10u), samples);
            // The last chunk is padded with silence up to a whole block.
            put(game, frame.at(0x14u), drained ? ((samples + 0x3FFu) & ~0x3FFu) - samples : 0u);

            while (word(game, frame.at(0x10u)) != 0u) {
                if (!playing()) break;
                if (block == 0u && !take_block(0x7Cu)) break;
                const u32 count = chunk(0x10u, 8u);
                const u32 bytes = count << 2;
                gt_libc_memcpy(game, block + (filled << 2), word(game, frame.at(0xCu)), bytes);
                const u32 left = word(game, frame.at(0x10u)) - count;
                const u32 source = word(game, frame.at(0xCu)) + bytes;
                filled += count;
                put(game, frame.at(0xCu), source);
                put(game, frame.at(0x10u), left);
                if (filled == 0x400u) {
                    func_08B34888(game, word(game, frame.at(0x74u)));
                    block = 0u;
                    func_08B24A8C(game, ring, 1u);
                    func_08B34B24(game, word(game, frame.at(0x74u)));
                    filled = 0u;
                }
            }

            while (word(game, frame.at(0x14u)) != 0u) {
                if (!playing()) break;
                if (block == 0u && !take_block(0x78u)) break;
                const u32 count = chunk(0x14u, 4u);
                gt_libc_memset(game, block + (filled << 2), 0u, count << 2);
                filled += count;
                put(game, frame.at(0x14u), word(game, frame.at(0x14u)) - count);
                if (filled == 0x400u) {
                    func_08B34888(game, ring_lock);
                    block = 0u;
                    func_08B24A8C(game, ring, 1u);
                    func_08B34B24(game, ring_lock);
                    filled = 0u;
                }
            }
        }

        if (word(game, frame.at(0x44u)) != 0u) {
            call_address(game, 0x08C7AD18u, {handle()});
            put(game, frame.at(0x44u), 0u);
        }
        func_08AC4464(game, frame_stream());
        gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x4Cu)));
        const u32 repeat = playing() ? byte(self + 0x25B0u) : 0u;
        gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x4Cu)));
        if (repeat == 0u) break;
    }

    func_08AC4850(game, self);
    gt_libc_page_heap_heap_lock(game, word(game, frame.at(0x4Cu)));
    put8(game, self + 0x25B3u, 0u);
    const u32 output_thread = word(game, self + 0x25BCu);
    put(game, self + 0x25BCu, 0u);
    gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x4Cu)));
    if (output_thread != 0u) func_08B1B99C(game, output_thread);
    const u32 released = func_08AF07C8(game, word(game, self + 0x25E0u), 1u);
    put8(game, self + 0x25B4u, 1u);
    return released;
}

GT_FUNCTION(0x08AC6414u, func_08AC6414, Word, (Game &game, u32 a0)) {
    return func_08AC524C(game, a0);
}

// func_08AC646C with other constants:
GT_FUNCTION(0x08AC641Cu, func_08AC641C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD6690u);
    func_08B0CC04(game, self + 0x8u);
    for (const u32 offset : {0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u}) put(game, self + offset, 0u);
    return 0u;
}

// 0x08AC646C: sets the vtable at +0 of a0, builds the part at +8 with 0x08B0CC04, zeroes +0x120..+0x12C and +0x130;
// v0 is 0.
GT_FUNCTION(0x08AC646Cu, func_08AC646C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD6690u);
    func_08B0CC04(game, self + 0x8u);
    for (const u32 offset : {0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08AC64FCu, func_08AC64FC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD6690u);
    {
        Frame frame(game, 0x10u);
        func_08B0C808(game, self + 8u);
    }
    put(game, self, 0x08CD6718u);
    return 0x08CD6718u;
}

// func_08AC7820 with other constants:
GT_FUNCTION(0x08AC6604u, func_08AC6604, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AC4ED4(game, self, 0.0f);
    func_08AC5014(game, self);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    func_08C3CC54(game, self + 0x25C0u);
    func_08AC64FC(game, self + 0x460u);
    func_08B28BE0(game);
    frame.close();
    return func_08B28DC4(game, self + 8u);
}

// 0x08AC6928: base constructor, then the flags byte at +0x28, -1 at +0x2C and the words +0x30..+0x44 cleared; v0 = -1.
GT_FUNCTION(0x08AC6928u, func_08AC6928, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28DCC(game, self);
    put8(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0xFFFFFFFFu);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x30u, 0u);
    put8(game, self + 0x29u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    return 0xFFFFFFFFu;
}

// Resets the object at a0: calls 0x08B28DCC, then clears the byte and word fields and sets the word at +0x2C to -1 (v0).
GT_FUNCTION(0x08AC6974u, func_08AC6974, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08B28DCC(game, self);
    }
    put8(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0xFFFFFFFFu);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x30u, 0u);
    put8(game, self + 0x29u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
}

// 0x08AC69C0 (a0 = wanted): the six 0x1C-byte entries at 0x08CFFD90 are searched in order for a first word equal to
// a0; on a match func_08B28C44(entry[8]) is tail-called, otherwise func_08B1B99C(a0).
GT_FUNCTION(0x08AC69C0u, func_08AC69C0, Void, (Game &game, u32 wanted)) {
    u32 entry = 0x08CFFD90u;
    for (u32 index = 0u; index < 6u; ++index) {
        if (wanted == word(game, entry)) {
            func_08B28C44(game, word(game, entry + 0x8u));
            return;
        }
        entry += 0x1Cu;
    }
    func_08B1B99C(game, wanted);
}

// 0x08AC6A10: base 0x08ABA00C, vtable 0x08CD6740.
GT_FUNCTION(0x08AC6A10u, func_08AC6A10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08ABA00C(game, self);
    put(game, self, 0x08CD6740u);
    return 0x08CD6740u;
}

GT_FUNCTION(0x08AC6A40u, func_08AC6A40, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08ABA00C(game, self);
    put(game, self, 0x08CD6740u);
}

// 0x08AC6A70: base 0x08ABA0BC, vtable 0x08CD6740.
GT_FUNCTION(0x08AC6A70u, func_08AC6A70, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08ABA0BC(game, self, a1);
    put(game, self, 0x08CD6740u);
    return 0x08CD6740u;
}

GT_FUNCTION(0x08AC6AA0u, func_08AC6AA0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08ABA0BC(game, self, a1);
    put(game, self, 0x08CD6740u);
    return 0x08CD6740u;
}

GT_FUNCTION(0x08AC6AD0u, func_08AC6AD0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD6740u);
    return func_08AB9E30(game, self);
}

GT_FUNCTION(0x08AC6AE0u, func_08AC6AE0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD6740u);
    return func_08AB9E30(game, self);
}

GT_FUNCTION(0x08AC6AF0u, func_08AC6AF0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6740u);
    {
        Frame frame(game, 0x10u);
        func_08AB9E30(game, self);
    }
    func_08B64654(game, self);
}

// 0x08AC6B24: six records of 0x1C bytes from 0x08CFFD90 are torn down: the word at +4 goes to func_08B28C74, the
// byte at +0xC is cleared before that call (the asm loads $a0 at +4, stores the zero, then `jal`), the word at +0 goes
// to func_08B1B99C, and the words at +4 and +8 (re-read after those calls) go to func_08B28BE0 + func_08B64654 when
// non-null; the function ends with a tail call of func_08B35254(func_08B2B6F4(0x08CFFD58)).
GT_FUNCTION(0x08AC6B24u, func_08AC6B24, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    u32 record = 0x08CFFD90u;
    for (u32 i = 0u; i < 6u; ++i, record += 0x1Cu) {
        const u32 first = word(game, record);
        const u32 second = word(game, record + 4u);
        put8(game, record + 0xCu, 0u);
        func_08B28C74(game, second);
        func_08B1B99C(game, first);
        u32 member = word(game, record + 4u);
        if (member != 0u) {
            func_08B28BE0(game);
            func_08B64654(game, member);
        }
        member = word(game, record + 8u);
        if (member != 0u) {
            func_08B28BE0(game);
            func_08B64654(game, member);
        }
    }
    frame.close();
    gt_libc_free(game, func_08B2B6F4(game, 0x08CFFD58u));
}

// func_08AC6BD8(_, const char *name) -> whether name is one of the three stream kinds 0x08CB4744 /
// 0x08CB474C / 0x08CB4758 (func_08B7B8C4).
GT_FUNCTION(0x08AC6BD8u, func_08AC6BD8, Word, (Game &game, u32, u32 name)) {
    Frame frame(game, 0x10u);
    for (const u32 kind : {0x08CB4744u, 0x08CB474Cu, 0x08CB4758u})
        if (static_cast<u32>(func_08B7B8C4(game, name, kind)) == 0u) return 1u;
    return 0u;
}

// Static constructor/destructor pair: a0 = 1 builds the globals, a0 = 0 destroys them (a1 = 0xFFFF).
GT_FUNCTION(0x08AC6C60u, func_08AC6C60, Word, (Game &game, u32 construct, u32 priority)) {
    Frame frame(game, 0x10u);
    if (construct == 1u && priority == 0xFFFFu) {
        u32 entry = 0x08CFFD90u;
        do {
            put(game, entry + 0x10u, 0u);
            put(game, entry + 0x14u, 0u);
            entry += 0x1Cu;
        } while (entry != 0x08CFFE38u);
        func_08C3C230(game, 0x08CFFD74u, 0x08CB4760u, 2u);
        func_08C3C1B4(game, 0x08CFFD58u);
        frame.close();
        return func_08B28DCC(game, 0x08CFFD30u);
    }
    if (construct == 0u && priority == 0xFFFFu) {
        func_08B28DC4(game, 0x08CFFD30u);
        func_08C3C274(game, 0x08CFFD58u);
        frame.close();
        return func_08C3C284(game, 0x08CFFD74u);
    }
    return 0xFFFFu;
}

// Allocates one shared buffer and creates the six slots, each with two objects and a thread.
GT_FUNCTION(0x08AC6D38u, func_08AC6D38, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x40u);
    const u32 count = func_08C1A1B8(game, 0x08CFFD74u);
    const u32 total = count * 0x27680u;
    const u32 memory = func_08B2B4D8(game, 0x80u, total);
    result = func_08B2B760(game, 0x08CFFD58u, memory, total, 0x27680u);
    u32 slot = 0x08CFFD90u;
    for (u32 index = 0u; index != 6u; ++index, slot += 0x1Cu) {
        put8(game, slot + 0xCu, 1u);
        put8(game, slot + 0xDu, 0u);
        put(game, slot + 0x14u, 0u);
        put(game, slot + 0x10u, 0u);
        put(game, slot + 0x18u, 0u);
        const u32 first = static_cast<u32>(func_08B62344(game, 0x2Cu));
        func_08B28D34(game, first);
        put(game, slot + 4u, first);
        const u32 second = static_cast<u32>(func_08B62344(game, 0x2Cu));
        func_08B28D34(game, second);
        put(game, slot + 8u, second);
        put(game, frame.at(0xCu), slot);
        put(game, frame.at(8u), 0x08AC7EDCu);
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0x3000u);
        const u32 thread = func_08B1B92C(game, frame.at(8u), frame.at(0u), 0u, 0u); result = thread;
        put(game, slot, thread);
    }
    return result;
}

// func_08AC4784 with other constants:
GT_FUNCTION(0x08AC6E68u, func_08AC6E68, Void, (Game &game, u32, u32 target, float f0)) {
    if (target != 0u) put_float(game, target + 0x550u, f0);
}

// 0x08AC6F3C (a0 = object, f12 = rate): moves the level at +0x558 by +0x55C (up) or +0x560 (down), clamping it
// to [0, 1] (clearing +0x566 at the bottom), and returns +0x550 * +0x554 * the level.
GT_FUNCTION(0x08AC6F3Cu, func_08AC6F3C, Void, (Game &game, u32 self, float f0)) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float rise = float_at(game, self + 0x55Cu);
    const bool rising = zero < rise;
    const float up_step = hot::psp_mul(rise, f0);
    float level;
    if (rising) {
        level = float_at(game, self + 0x558u) + up_step;
        const bool full = one <= level;
        put_float(game, self + 0x558u, level);
        if (full) {
            level = one;
            put_float(game, self + 0x55Cu, zero);
            put_float(game, self + 0x558u, one);
        }
    } else {
        const float fall = float_at(game, self + 0x560u);
        const bool falling = zero < fall;
        const float next_f0 = hot::psp_mul(fall, f0);
        if (falling) {
            level = float_at(game, self + 0x558u) - next_f0;
            const bool empty = level <= zero;
            put_float(game, self + 0x558u, level);
            if (empty) {
                level = zero;
                put_float(game, self + 0x560u, zero);
                put_float(game, self + 0x558u, zero);
                put8(game, self + 0x566u, 0u);
            }
        } else {
            level = float_at(game, self + 0x558u);
        }
    }
}

// 0x08AC7288 (constructor): a0+8 and a0+0x438 are constructed, the 0x550..0x5BC block is cleared and set up (1.0f at
// +0x554, -1 at +0x598 / +0x59C), a0+0x578 is initialised with (a0+0x22680, 2), a0+0x5BC is set up and the 0x400-byte
// block at a0+0x34 is zeroed; v0 = the last callee's, and the two words at +0 and +4 are cleared last.
GT_FUNCTION(0x08AC7288u, func_08AC7288, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08B28D34(game, self + 8u);
    func_08B0CC04(game, self + 0x438u);
    put8(game, self + 0x565u, 0u);
    put_float(game, self + 0x554u, 1.0f);
    put8(game, self + 0x566u, 0u);
    put(game, self + 0x550u, 0u);
    put8(game, self + 0x567u, 0u);
    put(game, self + 0x558u, 0u);
    put(game, self + 0x55Cu, 0u);
    put(game, self + 0x560u, 0u);
    put8(game, self + 0x564u, 0u);
    put8(game, self + 0x568u, 0u);
    put8(game, self + 0x569u, 0u);
    put(game, self + 0x56Cu, 0u);
    put(game, self + 0x570u, 0u);
    put(game, self + 0x574u, 0u);  // the delay slot of the jal
    func_08C3CCE0(game, self + 0x578u, self + 0x22680u, 2u);
    put(game, self + 0x59Cu, 0xFFFFFFFFu);
    put(game, self + 0x598u, 0xFFFFFFFFu);
    put8(game, self + 0x594u, 0u);
    put(game, self + 0x5A0u, 0u);
    put(game, self + 0x5A4u, 0u);
    put(game, self + 0x5A8u, 0u);
    put(game, self + 0x5ACu, 0u);
    put(game, self + 0x5B0u, 0u);
    put(game, self + 0x5B4u, 0u);
    put(game, self + 0x5B8u, 0u);  // the delay slot of the jal
    func_08AC6974(game, self + 0x5BCu);
    result = gt_libc_memset(game, self + 0x34u, 0u, 0x400u);
    put(game, self + 4u, 0u);
    put(game, self, 0u);
    return result;
}

// 0x08AC735C: 0x08AC7140(a0); then 0x08B28DC4(a0) as a tail call.
GT_FUNCTION(0x08AC735Cu, func_08AC735C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08AC7140(game, self);
    }
    return func_08B28DC4(game, self);
}

// 0x08AC7488 (a0 = object): 0x08B344E0 on the object, then 0x08C7AB68(word(a0+0x2C), &count): a non-zero answer sets the
// byte at +0x28 and leaves v0 = 0; a signed count above zero and below the signed word at +0x38 answers 1; then 0x08B3457C.
GT_FUNCTION(0x08AC7488u, func_08AC7488, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 handle = word(game, self + 0x2Cu);
    put(game, frame.at(0), 0u);
    const u32 answered = call_address(game, 0x08C7AB68u, {handle, frame.at(0)}).v0;
    const u32 count = word(game, frame.at(0));
    u32 result = 0u;
    if (answered != 0u) {
        put8(game, self + 0x28u, 1u);
    } else if (static_cast<s32>(count) > 0 && static_cast<s32>(count) < static_cast<s32>(word(game, self + 0x38u))) {
        result = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, self);
    return result;
}

GT_FUNCTION(0x08AC7508u, func_08AC7508, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 flag = u8_at(game, self + 0x29u);
    gt_libc_page_heap_heap_unlock(game, self);
    return flag;
}

// 0x08AC7820 (a0 = this): the vtable-free init 0x08AC76E8(this, 0.0f), 0x08AC77B0(this), the words at +0 and +4
// zeroed, then 0x08AC718C(this + 0x5BC), 0x08C3CCD0(this + 0x578), 0x08B0C808(this + 0x438) and the tail call
// 0x08B28BE0(this + 8).
GT_FUNCTION(0x08AC7820u, func_08AC7820, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AC76E8(game, self, 0.0f);
    func_08AC77B0(game, self);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    func_08AC718C(game, self + 0x5BCu);
    func_08C3CCD0(game, self + 0x578u);
    func_08B0C808(game, self + 0x438u);
    frame.close();
    func_08B28BE0(game);
}

// func_08AC7874(_, x): for x, func_08AC77B0(x); then under the lock 0x08CFFD30, func_08AC7820(x) and
// func_08B2B800(0x08CFFD58, x).
GT_FUNCTION(0x08AC7874u, func_08AC7874, Void, (Game &game, u32, u32 x)) {
    if (x == 0u) return;
    {
        Frame frame(game, 0x10u);
        (void)func_08AC77B0(game, x);
        (void)gt_libc_page_heap_heap_lock(game, 0x08CFFD30u);
        (void)func_08AC7820(game, x);
        (void)func_08B2B800(game, 0x08CFFD58u, x);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CFFD30u);
}

GT_FUNCTION(0x08AC78E8u, func_08AC78E8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AC76E8(game, self, 0.0f);
    func_08AC77B0(game, self);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    func_08AC718C(game, self + 0x5BCu);
    func_08C3CCD0(game, self + 0x578u);
    func_08B0C808(game, self + 0x438u);
    frame.close();
    func_08B28BE0(game);
}

// Takes the first free one of the six 0x1C-byte slots at 0x08CFFD90 and returns its first word; when all are busy,
// hands the request to func_08B1B92C.
GT_FUNCTION(0x08AC79B0u, func_08AC79B0, Word, (Game &game, u32 request, u32 extra)) {
    Frame frame(game, 0x30u);

    u32 slot = 0x08CFFD90u;
    for (u32 index = 0u; index != 6u; ++index, slot += 0x1Cu) {
        const u32 lock = word(game, slot + 8u);
        func_08B34888(game, lock);
        const u32 busy = u8_at(game, slot + 0x0Du);
        if (busy == 0u) {
            put8(game, slot + 0x0Du, 1u);
            const u32 second = word(game, request + 4u);
            const u32 first = word(game, request);
            const u32 target = word(game, slot + 4u);
            put(game, slot + 0x14u, second);
            put(game, slot + 0x10u, first);
            put(game, slot + 0x18u, extra);
            func_08B28C74(game, target);
            const u32 answer = word(game, slot);
            func_08B34B24(game, lock);
            return answer;
        }
        func_08B34B24(game, lock);
    }
    const u32 arguments = frame.at(0u);
    put(game, arguments + 4u, 0x3000u);
    put(game, arguments, 0u);
    return func_08B1B92C(game, request, arguments, extra, 0u);
}

GT_FUNCTION(0x08AC7D2Cu, func_08AC7D2C, Word, (Game &game, u32 a0)) {
    return func_08AC7A98(game, a0);
}

// Thread loop: while the run flag is set, feeds the stream when it is ready, otherwise sleeps.
GT_FUNCTION(0x08AC7D34u, func_08AC7D34, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 queue = self + 8u;
    const u32 stream = self + 0x578u;
    while (u8_at(game, self + 0x568u) != 0u) {
        if (u8_at(game, self + 0x565u) != 0u || word(game, stream + 0xCu) == 0u) {
            func_08B2E2B8(game, 0x10000u | 0x86A0u);
            continue;
        }
        const float base = float_at(game, self + 0x554u);
        const float volume = float_at(game, self + 0x550u);
        const float scale = float_at(game, self + 0x558u);
        const u32 channel = word(game, self + 0x598u);
        const float level = hot::psp_mul(hot::psp_mul(volume, base), scale);
        func_08AF0A74(game, channel, level, level);
        const u32 offset = word(game, stream + 0x10u);
        const u32 size = word(game, stream + 8u);
        const u32 index = word(game, stream + 0x14u);
        const u32 extra = word(game, self + 0x5A0u);
        func_08AF0B78(game, word(game, self + 0x598u), offset + size * index, extra, 1u);
        func_08B24A60(game, stream, 1u);
        if (u8_at(game, self + 0x594u) != 0u) {
            func_08B34888(game, queue);
            put8(game, self + 0x594u, 0u);
            func_08B34C1C(game, queue);
            func_08B34B24(game, queue);
        }
        func_08AC6F3C(game, self, std::bit_cast<float>(0x3CBE37C6u));
        func_08AC793C(game, self, 0x400u);
    }
    return 0u;
}

GT_FUNCTION(0x08AC7E54u, func_08AC7E54, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    return func_08AC7D34(game, a0, a1, a2, a3, a4, a5, a6, a7);
}

// 0x08AC7E5C (a0 = object): the same shape as 0x08AC4850 on this object's own slots — lock at +8, flag word at +0x584,
// byte at +0x594 and the word at +0x566 — v0 = 1 when the byte went clear.
GT_FUNCTION(0x08AC7E5Cu, func_08AC7E5C, Void, (Game &game, u32 self)) {
    const u32 lock = self + 8u;
    Frame frame(game, 0x10u);
    func_08B34888(game, lock);
    if (word(game, self + 0x584u) != 0u) {
        for (;;) {
            put8(game, self + 0x594u, 1u);
            func_08B34B2C(game, lock);
            if (u8_at(game, self + 0x566u) == 0u) {
                break;
            }
            if (word(game, self + 0x584u) == 0u) break;
        }
    }
    func_08B34B24(game, lock);
}

// 0x08AC7EDC (a0 = an object with a member at +4, a worker at +8, a callback at +0x10 with its argument at +0x14,
// a reporter at +0x18 and the loop flags at +0xC / +0xD): until the byte at +0xC is clear: func_08B2E0B0,
// func_08B28C44([a0 + 4]), func_08B34888(worker), func_08B34B24(worker), func_08B2E0EC(reporter), the callback
// (a0 = its argument) when non-null, the byte at +0xD cleared, then func_08B34888(worker), func_08B28BE8(worker)
// (the clear sits in that call's delay slot) and func_08B34B24(worker) again. v0 = 0 on the way out (the byte).
GT_FUNCTION(0x08AC7EDCu, func_08AC7EDC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    for (;;) {
        func_08B2E0B0(game);
        func_08B28C44(game, word(game, self + 4u));
        const u32 flag = u8_at(game, self + 0xCu);
        if (flag == 0u) {
            return 0u;
        }
        const u32 worker = word(game, self + 8u);
        func_08B34888(game, worker);
        const u32 callback = word(game, self + 0x10u);
        const u32 argument_value = word(game, self + 0x14u);
        const u32 reporter = word(game, self + 0x18u);
        func_08B34B24(game, worker);
        func_08B2E0EC(game, reporter);
        if (callback != 0u) call_pointer(game, callback, {argument_value});
        const u32 next_worker = word(game, self + 8u);  // the original re-reads it after the callback
        func_08B34888(game, next_worker);
        put8(game, self + 0xDu, 0u);
        func_08B28BE8(game, next_worker);
        func_08B34B24(game, next_worker);
    }
}

} // namespace gt::game
