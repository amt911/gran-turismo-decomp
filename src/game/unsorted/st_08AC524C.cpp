// Structured rewrites of functions from 08AC524C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC524C {

using namespace gt::game::structured;

// Music streaming thread of the player `self`: opens the file, finds the MP3 data (RIFF "RMP3" data chunk, or a stream after
// an ID3v2 tag whose ReplayGain sets the volume at +0x25A4) and decodes it with sceMp3 into 0x400-sample blocks of the ring
// at +0x25C0. Runs again while +0x25B2 (playing) and +0x25B0 (repeat) are set.
void func_08AC524C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = self + 0x2600u;  // the read buffer
    const u32 ring_lock = self + 0x30u;
    const u32 ring = self + 0x25C0u;
    GuestFrame frame(ctx, 0xC0u);
    const Saved callers(rt, ctx, frame, {{16u, 0x80u}, {17u, 0x84u}, {18u, 0x88u}, {19u, 0x8Cu}, {20u, 0x90u},
                                         {21u, 0x94u}, {22u, 0x98u}, {23u, 0x9Cu}, {30u, 0xA0u}, {31u, 0xA4u}});
    put_float(rt, frame.at(0xB0u), float_argument(ctx, 8u));  // f20-f22 of the caller
    put_float(rt, frame.at(0xB4u), float_argument(ctx, 9u));
    put_float(rt, frame.at(0xB8u), float_argument(ctx, 10u));
    // The spills of the original: whether a decoder handle is reserved, then the addresses it keeps at hand.
    put(rt, frame.at(0x44u), 0u);
    for (const auto &[offset, value] : {std::pair<u32, u32>{0x48u, self + 0x460u}, {0x4Cu, self + 8u}, {0x50u, self + 0x5Cu},
                                        {0x54u, data}, {0x58u, data + 1u}, {0x5Cu, data + 2u}, {0x60u, data + 3u},
                                        {0x64u, data + 4u}, {0x68u, data + 1u}, {0x6Cu, data + 2u}, {0x70u, data + 3u},
                                        {0x74u, ring_lock}, {0x78u, ring}, {0x7Cu, ring}})
        put(rt, frame.at(offset), value);
    // The original reads these back from its frame after every call, and so does this.
    const auto slot = [&](u32 offset) { return word(rt, frame.at(offset)); };
    const auto stream = [&]() { return slot(0x48u); };
    const auto buffer = [&]() { return slot(0x54u); };
    const auto player_lock = [&]() { return slot(0x4Cu); };
    const auto handle = [&]() { return slot(0x40u); };
    const u32 header = frame.at(0x20u);  // frame id, then size at +4 and flags at +8

    const auto byte = [&](u32 address) -> u32 { return u8_at(rt, address); };
    const auto playing = [&]() { return byte(self + 0x25B2u) != 0u; };
    const auto big32 = [&](u32 address) {
        return (byte(address) << 24) | (byte(address + 1u) << 16) | (byte(address + 2u) << 8) | byte(address + 3u);
    };
    // Virtual calls of the stream: +0x10 read, +0x14 seek (whence, 64-bit offset), +0x18 tell, +0x1C info.
    // The first read and two of the seeks take the table from the stream inside the player, the rest from `this`.
    const u32 member = self + 0x460u;
    const auto read_through = [&](u32 table_owner, u32 size) {
        const u32 target = word(rt, word(rt, table_owner) + 0x10u);
        return call(rt, ctx, target, {stream(), buffer(), size});
    };
    const auto read = [&](u32 size) { return read_through(stream(), size); };
    const auto seek_through = [&](u32 table_owner, u32 whence, u32 low, u32 high) {
        const u32 target = word(rt, word(rt, table_owner) + 0x14u);
        return call_wide(rt, ctx, target, {stream(), whence, low, high});
    };
    const auto seek = [&](u32 whence, u32 low, u32 high) { return seek_through(stream(), whence, low, high); };
    // True while the position is at least 10 and still inside a tag of `tag_size` bytes.
    const auto inside_tag = [&](u32 tag_size) {
        const u32 object = stream();
        const s64 position = static_cast<s64>(call_wide(rt, ctx, word(rt, word(rt, object) + 0x18u), {object}));
        return position >= 10 && position < static_cast<s64>(tag_size);
    };
    const auto id_is_text = [&]() {
        for (u32 i = 0u; i < 3u; ++i) {
            const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte(header + i))));
            if (call(rt, ctx, 0x08AC447Cu, {character}) == 0u) return false;
        }
        return true;
    };
    // RVA2 data: two signed adjustments, averaged, as a factor around 1.0.
    const auto rva_level = [&]() {
        const u32 flags = byte(buffer());
        const u32 front = slot(0x6Cu);
        s32 first = static_cast<s32>((byte(front) << 8) | byte(front + 1u));
        s32 second = static_cast<s32>((byte(data + 4u) << 8) | byte(data + 5u));
        if ((flags & 1u) == 0u) first = -first;
        if ((flags & 2u) == 0u) second = -second;
        return static_cast<float>(((first + second) >> 1) + 0x10000);
    };
    // A dB value in 1/512 steps as a linear gain.
    const auto linear_gain = [&](u32 entry) {
        const s32 fixed = (static_cast<s32>(static_cast<s8>(byte(entry + 1u))) << 8) |
                          static_cast<s32>(byte(entry + 2u));
        float x = psp_mul(static_cast<float>(fixed), float_of(0x3B000000u));
        x = psp_mul(x, float_of(0x3D4CCCCDu));
        x = psp_mul(x, float_of(0x40135D8Eu));
        return call_float(rt, ctx, 0x08B84954u, {}, {x});
    };
    const auto syncsafe = [](u32 value) {
        return ((value & 0x7F000000u) >> 3) | ((value & 0x007F0000u) >> 2) | ((value & 0x7F00u) >> 1) | (value & 0x7Fu);
    };

    while (true) {
        const u32 open_priority = call(rt, ctx, 0x08B2E314u, {1u, 0u});
        call(rt, ctx, 0x08B2E0A4u, {open_priority});
        if (static_cast<s32>(call(rt, ctx, 0x08AC4440u, {stream(), slot(0x50u), 0u, 0u})) < 0) break;
        seek_through(member, 0u, 0u, 0u);

        u32 data_start = 0u;
        u32 data_size = 0u;
        float volume = 1.0f;

        // Locates the MP3 data; false rejects the file.
        const auto locate = [&]() -> bool {
            if (read_through(member, 0xCu) != 0xCu) return false;
            const u32 first = byte(data);
            if (first == 0x52u && byte(data + 1u) == 0x49u && byte(data + 2u) == 0x46u &&
                byte(data + 3u) == 0x46u) {
                const u32 riff_size = unaligned_word(rt, slot(0x64u));
                if (byte(buffer() + 8u) != 0x52u || byte(buffer() + 9u) != 0x4Du || byte(buffer() + 10u) != 0x50u ||
                    byte(buffer() + 11u) != 0x33u)
                    return false;
                if (riff_size < 0xDu) return false;
                u32 position = 0xCu;
                while (true) {
                    if (read(8u) != 8u) return false;
                    const u32 length = unaligned_word(rt, slot(0x64u));
                    if (byte(buffer()) == 0x64u && byte(slot(0x58u)) == 0x61u && byte(slot(0x5Cu)) == 0x74u &&
                        byte(slot(0x60u)) == 0x61u) {
                        data_start = position + 8u;
                        data_size = length;
                        return true;
                    }
                    position = static_cast<u32>(seek(1u, length, 0u));
                    if (position >= riff_size || static_cast<s32>(position) < 12) return false;
                }
            }

            if (first == 0x49u && byte(data + 1u) == 0x44u && byte(data + 2u) == 0x33u) {
                const u32 version = byte(data + 3u);
                if (version == 0xFFu) return false;
                if (byte(data + 4u) == 0xFFu) return false;
                const u32 raw_size = big32(buffer() + 6u);
                if ((raw_size & 0x80808080u) != 0u) return false;
                const u32 tag_size = syncsafe(raw_size);
                const u64 position = seek_through(member, 0u, 0xAu, 0u);
                data_start = tag_size + 0xAu;
                if (position != 0xAu) return false;

                if (version == 2u) {
                    const float unit = float_of(0x37800080u);
                    while (inside_tag(tag_size)) {
                        if (read(6u) != 6u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = big32(slot(0x70u)) >> 8;
                        const u32 id0 = byte(buffer());
                        const u32 id1 = byte(slot(0x68u));
                        const u32 id2 = byte(slot(0x6Cu));
                        put8(rt, header, id0);
                        put8(rt, header + 1u, id1);
                        put8(rt, header + 2u, id2);
                        put(rt, header + 4u, size);
                        put16(rt, header + 8u, 0u);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        if (read(size) != word(rt, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (call(rt, ctx, guest::memcmp, {header, 0x08CB4728u, 3u}) == 0u) {
                            if (byte(slot(0x68u)) == 0x10u) volume = psp_mul(rva_level(), unit);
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
                        const u32 size = big32(data + 4u);
                        const u32 flags = (byte(buffer() + 8u) << 8) | byte(buffer() + 9u);
                        const u32 id0 = byte(buffer());
                        const u32 id1 = byte(slot(0x68u));
                        const u32 id2 = byte(slot(0x6Cu));
                        const u32 id3 = byte(slot(0x70u));
                        put8(rt, header, id0);
                        put8(rt, header + 1u, id1);
                        put8(rt, header + 2u, id2);
                        put8(rt, header + 3u, id3);
                        put16(rt, header + 8u, flags);
                        put(rt, header + 4u, size);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        const u32 got = read(size);
                        if (got != word(rt, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (call(rt, ctx, guest::memcmp, {header, 0x08CB472Cu, 4u}) == 0u) {
                            if (byte(slot(0x68u)) == 0x10u) {
                                track = psp_mul(rva_level(), float_of(0x37800080u));
                                volume = psp_mul(best, track);  // the last replay gain (1 before one) times this level
                            }
                        } else if (call(rt, ctx, guest::memcmp, {header, 0x08CB4734u, 4u}) == 0u) {
                            const u32 entry = call(rt, ctx, 0x08AC44A0u, {buffer(), buffer() + got});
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
                        const u32 raw = big32(data + 4u);
                        const u32 id0 = byte(buffer());
                        const u32 id1 = byte(slot(0x68u));
                        const u32 id2 = byte(slot(0x6Cu));
                        const u32 id3 = byte(slot(0x70u));
                        put8(rt, header, id0);
                        put8(rt, header + 1u, id1);
                        put8(rt, header + 2u, id2);
                        put8(rt, header + 3u, id3);
                        if ((raw & 0x80808080u) != 0u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = syncsafe(raw);
                        const u32 flags = (byte(buffer() + 8u) << 8) | byte(buffer() + 9u);
                        put16(rt, header + 8u, flags);
                        put(rt, header + 4u, size);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        const u32 got = read(size);
                        if (got != word(rt, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (call(rt, ctx, guest::memcmp, {header, 0x08CB473Cu, 4u}) == 0u) {
                            const u32 entry = call(rt, ctx, 0x08AC44A0u, {buffer(), buffer() + got});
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
            if (byte(data + 4u) == 0x66u && byte(buffer() + 5u) == 0x74u && byte(buffer() + 6u) == 0x79u &&
                byte(buffer() + 7u) == 0x70u)
                return false;
            if (((byte(buffer()) == 0x65u && byte(buffer() + 1u) == 0x61u) ||
                 (byte(buffer()) == 0x45u && byte(buffer() + 1u) == 0x41u)) &&
                byte(buffer() + 2u) == 0x33u)
                return false;

            // A trailing ID3v1 tag ("TAG", 128 bytes) is not part of the data.
            seek(2u, static_cast<u32>(-0x8A), 0xFFFFFFFFu);
            if (read(0x8Au) != 0x8Au) return false;
            const u32 trailer = (byte(buffer() + 10u) == 0x54u && byte(buffer() + 11u) == 0x41u &&
                                 byte(buffer() + 12u) == 0x47u)
                                    ? 0x80u
                                    : 0u;
            const u32 object = stream();
            const u32 target = word(rt, word(rt, object) + 0x1Cu);
            const u32 info = call(rt, ctx, target, {object});
            data_size = word(rt, info + 0xB8u) - data_start - trailer;
            return true;
        };

        if (locate())
            put_float(rt, self + 0x25A4u, volume);
        else
            put8(rt, self + 0x25B2u, 0u);

        put(rt, frame.at(0x40u), 0xFFFFFFFFu);
        if (playing()) {
            put(rt, frame.at(0x24u), 0u);
            put(rt, frame.at(0x20u), data_start);
            put(rt, frame.at(0x2Cu), 0u);
            put(rt, frame.at(0x28u), data_size + data_start);
            put(rt, frame.at(0x34u), 0x2000u);
            put(rt, frame.at(0x38u), self + 0x4600u);
            put(rt, frame.at(0x3Cu), 0x2400u);
            put(rt, frame.at(0x30u), buffer());
            const u32 created = call(rt, ctx, 0x08C7ACC0u, {frame.at(0x20u), 0x2000u, 0xFFFFFFFFu, buffer()});
            if (static_cast<s32>(created) < 0) {
                put(rt, frame.at(0x40u), 0xFFFFFFFFu);
                put8(rt, self + 0x25B2u, 0u);
            } else {
                // Fill, init, 44100 Hz only, no looping, and a decode size the output buffer can hold.
                const auto start = [&]() -> bool {
                    if (static_cast<s32>(call(rt, ctx, 0x08AC4CB8u, {created, stream(), buffer(), 0x2000u, 0u})) <= 0)
                        return false;
                    if (static_cast<s32>(call(rt, ctx, 0x08C7ACE8u, {created})) < 0) return false;
                    const u32 rate = call(rt, ctx, 0x08C7ACF8u, {created});
                    if (static_cast<s32>(rate) < 0 || rate != 0xAC44u) return false;
                    if (static_cast<s32>(call(rt, ctx, 0x08C7ACE0u, {created, 0u})) < 0) return false;
                    const u32 samples = call(rt, ctx, 0x08C7ACF0u, {created, 1u});
                    return static_cast<s32>(samples) >= 0 && (samples * 4u) < 0x2401u;
                };
                const bool started = start();
                put(rt, frame.at(0x40u), created);
                put(rt, frame.at(0x44u), 1u);  // a handle to release
                if (!started) put8(rt, self + 0x25B2u, 0u);
            }
        }

        // First playable file: reserve the audio channel and start the output thread.
        if (static_cast<s32>(word(rt, self + 0x25E0u)) < 0 && playing()) {
            call(rt, ctx, guest::heap_lock, {player_lock()});
            put(rt, self + 0x25E0u, call(rt, ctx, 0x08AF0508u, {0xFFFFFFFFu, 2u, self + 0x8A00u, 0x1000u}));
            put8(rt, self + 0x25B3u, 1u);
            put(rt, frame.at(0x18u), 0x08AC5244u);
            put(rt, frame.at(0x1Cu), self);
            const u32 thread_priority = call(rt, ctx, 0x08B2E314u, {6u, 0u});
            const u32 priority = call(rt, ctx, 0x08B2E134u, {thread_priority});
            put(rt, self + 0x25BCu, call(rt, ctx, 0x08B1B96Cu, {frame.at(0x18u), priority, 0u}));
            call(rt, ctx, guest::heap_unlock, {player_lock()});
        }

        const u32 decode_priority = call(rt, ctx, 0x08B2E314u, {6u, 0u});
        call(rt, ctx, 0x08B2E0A4u, {decode_priority});

        // Decode and copy into the ring until the stream ends or playback is stopped.
        bool drained = false;
        u32 block = 0u;
        u32 filled = 0u;
        // The samples and the silence still to copy are in the frame.
        const auto samples = [&]() { return s32_at(rt, frame.at(0x10u)); };
        const auto padding = [&]() { return s32_at(rt, frame.at(0x14u)); };
        // Takes the next free block of the ring; false when stopped or there is none.
        const auto take_block = [&](u32 ring_slot) -> bool {
            call(rt, ctx, 0x08B34888u, {ring_lock});
            const u32 queue = slot(ring_slot);
            if (word(rt, queue + 0x18u) == word(rt, queue + 0xCu)) {
                put8(rt, self + 0x25DCu, 1u);
                call(rt, ctx, 0x08B34B2Cu, {ring_lock});
                if (!playing()) {
                    call(rt, ctx, 0x08B34B24u, {ring_lock});
                    return false;
                }
            }
            const u32 current = slot(ring_slot);
            block = word(rt, current + 0x10u) + word(rt, current + 4u) * word(rt, current + 0x14u);
            call(rt, ctx, 0x08B34B24u, {ring_lock});
            if (block == 0u) {
                put(rt, frame.at(0x14u), 0u);
                put(rt, frame.at(0x10u), 0u);
                return false;
            }
            return true;
        };
        const auto submit_block = [&](u32 lock, bool reload) {
            call(rt, ctx, 0x08B34888u, {lock});
            block = 0u;
            call(rt, ctx, 0x08B24A8Cu, {ring, 1u});
            call(rt, ctx, 0x08B34B24u, {reload ? slot(0x74u) : lock});
            filled = 0u;
        };
        while (playing() && !drained) {
            const s32 needs_data = static_cast<s32>(call(rt, ctx, 0x08C7AD10u, {handle()}));
            if (needs_data < 0) {
                put8(rt, self + 0x25B2u, 0u);
                break;
            }
            if (needs_data == 1) {
                put8(rt, frame.at(0u), 0u);
                if (static_cast<s32>(call(rt, ctx, 0x08AC4CB8u, {handle(), stream(), buffer(), 0x2000u, frame.at(0u)})) < 0) {
                    put8(rt, self + 0x25B2u, 0u);
                    break;
                }
                drained = byte(frame.at(0u)) != 0u;
            }
            put(rt, frame.at(0xCu), 0u);
            const s32 decoded = static_cast<s32>(call(rt, ctx, 0x08C7AD08u, {handle(), frame.at(0xCu)}));
            if (decoded < 0) {
                put8(rt, self + 0x25B2u, 0u);
                break;
            }
            if (decoded == 0) drained = true;
            const s32 count = decoded >> 2;
            put(rt, frame.at(0x10u), static_cast<u32>(count));
            // The last chunk is padded with silence up to a whole block.
            put(rt, frame.at(0x14u),
                drained ? ((static_cast<u32>(count) + 0x3FFu) & ~0x3FFu) - static_cast<u32>(count) : 0u);

            while (samples() != 0) {
                if (!playing()) break;
                if (block == 0u && !take_block(0x7Cu)) break;
                const s32 space = static_cast<s32>(0x400u - filled);
                put(rt, frame.at(0x8u), static_cast<u32>(space));
                const s32 count = samples() < space ? samples() : space;
                const u32 bytes = static_cast<u32>(count) * 4u;
                call(rt, ctx, guest::memcpy, {block + filled * 4u, slot(0xCu), bytes});
                filled += static_cast<u32>(count);
                put(rt, frame.at(0x10u), static_cast<u32>(samples() - count));
                put(rt, frame.at(0xCu), slot(0xCu) + bytes);
                if (filled == 0x400u) submit_block(slot(0x74u), true);
            }

            while (padding() != 0) {
                if (!playing()) break;
                if (block == 0u && !take_block(0x78u)) break;
                const s32 space = static_cast<s32>(0x400u - filled);
                put(rt, frame.at(0x4u), static_cast<u32>(space));
                const s32 count = padding() < space ? padding() : space;
                call(rt, ctx, guest::memset, {block + filled * 4u, 0u, static_cast<u32>(count) * 4u});
                filled += static_cast<u32>(count);
                put(rt, frame.at(0x14u), static_cast<u32>(padding() - count));
                if (filled == 0x400u) submit_block(ring_lock, false);
            }
        }

        if (slot(0x44u) != 0u) {
            call(rt, ctx, 0x08C7AD18u, {handle()});
            put(rt, frame.at(0x44u), 0u);
        }
        call(rt, ctx, 0x08AC4464u, {stream()});
        call(rt, ctx, guest::heap_lock, {player_lock()});
        const u32 repeat = playing() ? byte(self + 0x25B0u) : 0u;
        call(rt, ctx, guest::heap_unlock, {player_lock()});
        if (repeat == 0u) break;
    }

    call(rt, ctx, 0x08AC4850u, {self});
    call(rt, ctx, guest::heap_lock, {player_lock()});
    put8(rt, self + 0x25B3u, 0u);
    const u32 output_thread = word(rt, self + 0x25BCu);
    put(rt, self + 0x25BCu, 0u);
    call(rt, ctx, guest::heap_unlock, {player_lock()});
    if (output_thread != 0u) call(rt, ctx, 0x08B1B99Cu, {output_thread});
    call(rt, ctx, 0x08AF07C8u, {word(rt, self + 0x25E0u), 1u});
    put8(rt, self + 0x25B4u, 1u);
}

} // namespace st_08AC524C
} // namespace gt::game

GT_DECOMP(0x08AC524Cu, gt::game::st_08AC524C::func_08AC524C, gt::ReturnKind::Word);
