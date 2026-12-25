// shape_batch_50: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_50 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Music streaming thread of the player at `self`: per loop it opens the file, finds the MP3 data (RIFF "RMP3" data chunk, or
// a bare stream after an ID3v2 tag whose ReplayGain frames set the volume at +0x25A4), then decodes it with sceMp3 into
// 0x400-sample blocks of the output ring at +0x25C0. Runs again while +0x25B2 (playing) and +0x25B0 (repeat) are set.
void func_08AC524C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 stream = self + 0x460u;
    const u32 buffer = self + 0x2600u;
    const u32 ring_lock = self + 0x30u;
    const u32 ring = self + 0x25C0u;
    GuestFrame frame(ctx, 0xC0u);
    auto &mem = rt.memory();
    const u32 header = frame.at(0x20u);  // frame id, then size at +4 and flags at +8

    const auto byte = [&](u32 address) -> u32 { return mem.load8(address); };
    const auto playing = [&]() { return byte(self + 0x25B2u) != 0u; };
    const auto little32 = [&](u32 address) {
        return byte(address) | (byte(address + 1u) << 8) | (byte(address + 2u) << 16) | (byte(address + 3u) << 24);
    };
    const auto big32 = [&](u32 address) {
        return (byte(address) << 24) | (byte(address + 1u) << 16) | (byte(address + 2u) << 8) | byte(address + 3u);
    };
    // Virtual calls of the stream: +0x10 read, +0x14 seek (whence, 64-bit offset), +0x18 tell, +0x1C info.
    const auto read = [&](u32 size) {
        const u32 target = word(rt, word(rt, stream) + 0x10u);
        return call(rt, ctx, target, {stream, buffer, size});
    };
    const auto seek = [&](u32 whence, u32 low, u32 high) {
        const u32 target = word(rt, word(rt, stream) + 0x14u);
        return call(rt, ctx, target, {stream, whence, low, high});
    };
    // True while the position is at least 10 and still inside a tag of `tag_size` bytes.
    const auto inside_tag = [&](u32 tag_size) {
        const u32 target = word(rt, word(rt, stream) + 0x18u);
        const u32 low = call(rt, ctx, target, {stream});
        const std::int64_t position =
            static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.gpr[3]) << 32) | low);
        return position >= 10 && position < static_cast<std::int64_t>(tag_size);
    };
    const auto id_is_text = [&]() {
        for (u32 i = 0u; i < 3u; ++i) {
            const u32 character = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(byte(header + i))));
            if (call(rt, ctx, 0x08AC447Cu, {character}) == 0u) return false;
        }
        return true;
    };
    // RVA2 data: two signed adjustments, averaged, as a factor around 1.0.
    const auto rva_level = [&]() {
        const u32 flags = byte(buffer);
        s32 first = static_cast<s32>((byte(buffer + 2u) << 8) | byte(buffer + 3u));
        s32 second = static_cast<s32>((byte(buffer + 4u) << 8) | byte(buffer + 5u));
        if ((flags & 1u) == 0u) first = -first;
        if ((flags & 2u) == 0u) second = -second;
        return static_cast<float>(((first + second) >> 1) + 0x10000);
    };
    // A dB value in 1/512 steps as a linear gain.
    const auto linear_gain = [&](u32 entry) {
        const s32 fixed = (static_cast<s32>(static_cast<std::int8_t>(byte(entry + 1u))) << 8) |
                          static_cast<s32>(byte(entry + 2u));
        float x = psp_mul(static_cast<float>(fixed), std::bit_cast<float>(0x3B000000u));
        x = psp_mul(x, std::bit_cast<float>(0x3D4CCCCDu));
        x = psp_mul(x, std::bit_cast<float>(0x40135D8Eu));
        const GuestResult result = call_guest(rt, ctx, 0x08B84954u, {}, {x});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        return result.f0;
    };
    const auto syncsafe = [](u32 value) {
        return ((value & 0x7F000000u) >> 3) | ((value & 0x007F0000u) >> 2) | ((value & 0x7F00u) >> 1) | (value & 0x7Fu);
    };

    u32 handle = 0u;
    bool reserved = false;
    while (true) {
        call(rt, ctx, 0x08B2E314u, {1u, 0u});
        call(rt, ctx, 0x08B2E0A4u, {ctx.gpr[2]});
        if (static_cast<s32>(call(rt, ctx, 0x08AC4440u, {stream, self + 0x5Cu, 0u, 0u})) < 0) break;
        seek(0u, 0u, 0u);

        u32 data_start = 0u;
        u32 data_size = 0u;
        float volume = 1.0f;

        // Locates the MP3 data; false rejects the file.
        const auto locate = [&]() -> bool {
            if (read(0xCu) != 0xCu) return false;
            const u32 first = byte(buffer);
            if (first == 0x52u && byte(buffer + 1u) == 0x49u && byte(buffer + 2u) == 0x46u &&
                byte(buffer + 3u) == 0x46u) {
                const u32 riff_size = little32(buffer + 4u);
                if (byte(buffer + 8u) != 0x52u || byte(buffer + 9u) != 0x4Du || byte(buffer + 10u) != 0x50u ||
                    byte(buffer + 11u) != 0x33u)
                    return false;
                if (riff_size < 0xDu) return false;
                u32 position = 0xCu;
                while (true) {
                    if (read(8u) != 8u) return false;
                    const u32 length = little32(buffer + 4u);
                    if (byte(buffer) == 0x64u && byte(buffer + 1u) == 0x61u && byte(buffer + 2u) == 0x74u &&
                        byte(buffer + 3u) == 0x61u) {
                        data_start = position + 8u;
                        data_size = length;
                        return true;
                    }
                    position = seek(1u, length, 0u);
                    if (position >= riff_size || static_cast<s32>(position) < 12) return false;
                }
            }

            if (first == 0x49u && byte(buffer + 1u) == 0x44u && byte(buffer + 2u) == 0x33u) {
                const u32 version = byte(buffer + 3u);
                if (version == 0xFFu) return false;
                if (byte(buffer + 4u) == 0xFFu) return false;
                const u32 raw_size = big32(buffer + 6u);
                if ((raw_size & 0x80808080u) != 0u) return false;
                const u32 tag_size = syncsafe(raw_size);
                const u32 position = seek(0u, 0xAu, 0u);
                data_start = tag_size + 0xAu;
                if (position != 0xAu || ctx.gpr[3] != 0u) return false;

                if (version == 2u) {
                    const float unit = std::bit_cast<float>(0x37800080u);
                    while (inside_tag(tag_size)) {
                        if (read(6u) != 6u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = big32(buffer + 3u) >> 8;
                        const u32 id0 = byte(buffer);
                        const u32 id1 = byte(buffer + 1u);
                        const u32 id2 = byte(buffer + 2u);
                        mem.store8(header, static_cast<std::uint8_t>(id0));
                        mem.store8(header + 1u, static_cast<std::uint8_t>(id1));
                        mem.store8(header + 2u, static_cast<std::uint8_t>(id2));
                        put(rt, header + 4u, size);
                        mem.store16(header + 8u, 0u);
                        if (static_cast<s32>(size) >= 0x2001) {
                            seek(1u, size, 0u);
                            continue;
                        }
                        if (read(size) != word(rt, header + 4u)) {
                            volume = 1.0f;
                            break;
                        }
                        if (call(rt, ctx, 0x08B36170u, {header, 0x08CB4728u, 3u}) == 0u) {
                            if (byte(buffer + 1u) == 0x10u) volume = psp_mul(rva_level(), unit);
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
                        const u32 size = big32(buffer + 4u);
                        const u32 flags = (byte(buffer + 8u) << 8) | byte(buffer + 9u);
                        const u32 id0 = byte(buffer);
                        const u32 id1 = byte(buffer + 1u);
                        const u32 id2 = byte(buffer + 2u);
                        const u32 id3 = byte(buffer + 3u);
                        mem.store8(header, static_cast<std::uint8_t>(id0));
                        mem.store8(header + 1u, static_cast<std::uint8_t>(id1));
                        mem.store8(header + 2u, static_cast<std::uint8_t>(id2));
                        mem.store8(header + 3u, static_cast<std::uint8_t>(id3));
                        mem.store16(header + 8u, static_cast<std::uint16_t>(flags));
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
                        if (call(rt, ctx, 0x08B36170u, {header, 0x08CB472Cu, 4u}) == 0u) {
                            if (byte(buffer + 1u) == 0x10u) {
                                track = psp_mul(rva_level(), std::bit_cast<float>(0x37800080u));
                                volume = psp_mul(best, track);  // f21 holds the last replay gain once a frame set it (mul.s at 0x08AC5978)
                            }
                        } else if (call(rt, ctx, 0x08B36170u, {header, 0x08CB4734u, 4u}) == 0u) {
                            const u32 entry = call(rt, ctx, 0x08AC44A0u, {buffer, buffer + got});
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
                        const u32 id0 = byte(buffer);
                        const u32 id1 = byte(buffer + 1u);
                        const u32 id2 = byte(buffer + 2u);
                        const u32 id3 = byte(buffer + 3u);
                        mem.store8(header, static_cast<std::uint8_t>(id0));
                        mem.store8(header + 1u, static_cast<std::uint8_t>(id1));
                        mem.store8(header + 2u, static_cast<std::uint8_t>(id2));
                        mem.store8(header + 3u, static_cast<std::uint8_t>(id3));
                        if ((raw & 0x80808080u) != 0u) {
                            volume = 1.0f;
                            break;
                        }
                        const u32 size = syncsafe(raw);
                        const u32 flags = (byte(buffer + 8u) << 8) | byte(buffer + 9u);
                        mem.store16(header + 8u, static_cast<std::uint16_t>(flags));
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
                        if (call(rt, ctx, 0x08B36170u, {header, 0x08CB473Cu, 4u}) == 0u) {
                            const u32 entry = call(rt, ctx, 0x08AC44A0u, {buffer, buffer + got});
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
            if (byte(buffer + 4u) == 0x66u && byte(buffer + 5u) == 0x74u && byte(buffer + 6u) == 0x79u &&
                byte(buffer + 7u) == 0x70u)
                return false;
            if (((byte(buffer) == 0x65u && byte(buffer + 1u) == 0x61u) ||
                 (byte(buffer) == 0x45u && byte(buffer + 1u) == 0x41u)) &&
                byte(buffer + 2u) == 0x33u)
                return false;

            // A trailing ID3v1 tag ("TAG", 128 bytes) is not part of the data.
            seek(2u, static_cast<u32>(-0x8A), 0xFFFFFFFFu);
            if (read(0x8Au) != 0x8Au) return false;
            const u32 trailer = (byte(buffer + 10u) == 0x54u && byte(buffer + 11u) == 0x41u &&
                                 byte(buffer + 12u) == 0x47u)
                                    ? 0x80u
                                    : 0u;
            const u32 target = word(rt, word(rt, stream) + 0x1Cu);
            const u32 info = call(rt, ctx, target, {stream});
            data_size = word(rt, info + 0xB8u) - data_start - trailer;
            return true;
        };

        if (locate())
            put_float(rt, self + 0x25A4u, volume);
        else
            mem.store8(self + 0x25B2u, 0u);

        handle = 0xFFFFFFFFu;
        if (playing()) {
            put(rt, frame.at(0x24u), 0u);
            put(rt, frame.at(0x20u), data_start);
            put(rt, frame.at(0x2Cu), 0u);
            put(rt, frame.at(0x28u), data_size + data_start);
            put(rt, frame.at(0x34u), 0x2000u);
            put(rt, frame.at(0x38u), self + 0x4600u);
            put(rt, frame.at(0x3Cu), 0x2400u);
            put(rt, frame.at(0x30u), buffer);
            const u32 created = call(rt, ctx, 0x08C7ACC0u, {frame.at(0x20u), 0x2000u, 0xFFFFFFFFu, buffer});
            if (static_cast<s32>(created) < 0) {
                mem.store8(self + 0x25B2u, 0u);
            } else {
                handle = created;
                reserved = true;
                // Fill, init, 44100 Hz only, no looping, and a decode size the output buffer can hold.
                const auto start = [&]() -> bool {
                    if (static_cast<s32>(call(rt, ctx, 0x08AC4CB8u, {handle, stream, buffer, 0x2000u, 0u})) <= 0)
                        return false;
                    if (static_cast<s32>(call(rt, ctx, 0x08C7ACE8u, {handle})) < 0) return false;
                    const u32 rate = call(rt, ctx, 0x08C7ACF8u, {handle});
                    if (static_cast<s32>(rate) < 0 || rate != 0xAC44u) return false;
                    if (static_cast<s32>(call(rt, ctx, 0x08C7ACE0u, {handle, 0u})) < 0) return false;
                    const u32 samples = call(rt, ctx, 0x08C7ACF0u, {handle, 1u});
                    return static_cast<s32>(samples) >= 0 && (samples << 2) < 0x2401u;
                };
                if (!start()) mem.store8(self + 0x25B2u, 0u);
            }
        }

        // First playable file: reserve the audio channel and start the output thread.
        if (static_cast<s32>(word(rt, self + 0x25E0u)) < 0 && playing()) {
            call(rt, ctx, 0x08B344E0u, {self + 8u});
            put(rt, self + 0x25E0u, call(rt, ctx, 0x08AF0508u, {0xFFFFFFFFu, 2u, self + 0x8A00u, 0x1000u}));
            mem.store8(self + 0x25B3u, 1u);
            put(rt, frame.at(0x18u), 0x08AC5244u);
            put(rt, frame.at(0x1Cu), self);
            call(rt, ctx, 0x08B2E314u, {6u, 0u});
            call(rt, ctx, 0x08B2E134u, {ctx.gpr[2]});
            put(rt, self + 0x25BCu, call(rt, ctx, 0x08B1B96Cu, {frame.at(0x18u), ctx.gpr[2], 0u}));
            call(rt, ctx, 0x08B3457Cu, {self + 8u});
        }

        call(rt, ctx, 0x08B2E314u, {6u, 0u});
        call(rt, ctx, 0x08B2E0A4u, {ctx.gpr[2]});

        // Decode and copy into the ring until the stream ends or playback is stopped.
        bool drained = false;
        u32 block = 0u;
        u32 filled = 0u;
        s32 samples = 0;
        s32 padding = 0;
        // Takes the next free block of the ring; false when stopped or there is none.
        const auto take_block = [&]() -> bool {
            call(rt, ctx, 0x08B34888u, {ring_lock});
            if (word(rt, ring + 0x18u) == word(rt, ring + 0xCu)) {
                mem.store8(self + 0x25DCu, 1u);
                call(rt, ctx, 0x08B34B2Cu, {ring_lock});
                if (!playing()) {
                    call(rt, ctx, 0x08B34B24u, {ring_lock});
                    return false;
                }
            }
            block = word(rt, ring + 0x10u) + word(rt, ring + 4u) * word(rt, ring + 0x14u);
            call(rt, ctx, 0x08B34B24u, {ring_lock});
            if (block == 0u) {
                padding = 0;
                return false;
            }
            return true;
        };
        const auto submit_block = [&]() {
            call(rt, ctx, 0x08B34888u, {ring_lock});
            block = 0u;
            call(rt, ctx, 0x08B24A8Cu, {ring, 1u});
            call(rt, ctx, 0x08B34B24u, {ring_lock});
            filled = 0u;
        };
        while (playing() && !drained) {
            const s32 needs_data = static_cast<s32>(call(rt, ctx, 0x08C7AD10u, {handle}));
            if (needs_data < 0) {
                mem.store8(self + 0x25B2u, 0u);
                break;
            }
            if (needs_data == 1) {
                mem.store8(frame.at(0u), 0u);
                if (static_cast<s32>(call(rt, ctx, 0x08AC4CB8u, {handle, stream, buffer, 0x2000u, frame.at(0u)})) < 0) {
                    mem.store8(self + 0x25B2u, 0u);
                    break;
                }
                drained = byte(frame.at(0u)) != 0u;
            }
            put(rt, frame.at(0xCu), 0u);
            const s32 decoded = static_cast<s32>(call(rt, ctx, 0x08C7AD08u, {handle, frame.at(0xCu)}));
            if (decoded < 0) {
                mem.store8(self + 0x25B2u, 0u);
                break;
            }
            if (decoded == 0) drained = true;
            samples = decoded >> 2;
            // The last chunk is padded with silence up to a whole block.
            padding = drained ? static_cast<s32>((static_cast<u32>(samples) + 0x3FFu) & ~0x3FFu) - samples : 0;

            while (samples != 0) {
                if (!playing()) break;
                if (block == 0u && !take_block()) break;
                const s32 space = static_cast<s32>(0x400u - filled);
                const s32 count = samples < space ? samples : space;
                const u32 bytes = static_cast<u32>(count) << 2;
                call(rt, ctx, 0x08B79A88u, {block + (filled << 2), word(rt, frame.at(0xCu)), bytes});
                filled += static_cast<u32>(count);
                samples -= count;
                put(rt, frame.at(0xCu), word(rt, frame.at(0xCu)) + bytes);
                if (filled == 0x400u) submit_block();
            }

            while (padding != 0) {
                if (!playing()) break;
                if (block == 0u && !take_block()) break;
                const s32 space = static_cast<s32>(0x400u - filled);
                const s32 count = padding < space ? padding : space;
                call(rt, ctx, 0x08B36018u, {block + (filled << 2), 0u, static_cast<u32>(count) << 2});
                filled += static_cast<u32>(count);
                padding -= count;
                if (filled == 0x400u) submit_block();
            }
        }

        if (reserved) {
            call(rt, ctx, 0x08C7AD18u, {handle});
            reserved = false;
        }
        call(rt, ctx, 0x08AC4464u, {stream});
        call(rt, ctx, 0x08B344E0u, {self + 8u});
        const u32 repeat = playing() ? byte(self + 0x25B0u) : 0u;
        call(rt, ctx, 0x08B3457Cu, {self + 8u});
        if (repeat == 0u) break;
    }

    call(rt, ctx, 0x08AC4850u, {self});
    call(rt, ctx, 0x08B344E0u, {self + 8u});
    mem.store8(self + 0x25B3u, 0u);
    const u32 output_thread = word(rt, self + 0x25BCu);
    put(rt, self + 0x25BCu, 0u);
    call(rt, ctx, 0x08B3457Cu, {self + 8u});
    if (output_thread != 0u) call(rt, ctx, 0x08B1B99Cu, {output_thread});
    call(rt, ctx, 0x08AF07C8u, {word(rt, self + 0x25E0u), 1u});
    mem.store8(self + 0x25B4u, 1u);
    ctx.gpr[3] = 1u;
}

} // namespace shape_batch_50
} // namespace gt::game

#define SHAPE50(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_50::name, gt::ReturnKind::kind)
SHAPE50(0x08AC524Cu, func_08AC524C, Word);

