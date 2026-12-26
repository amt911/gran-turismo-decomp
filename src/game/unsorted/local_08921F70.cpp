// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 keep_temporary(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

void copy_words16(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 16u) {
        const u32 a = word(rt, source + offset);
        const u32 b = word(rt, source + offset + 4u);
        const u32 c = word(rt, source + offset + 8u);
        const u32 d = word(rt, source + offset + 12u);
        put(rt, destination + offset, a);
        put(rt, destination + offset + 4u, b);
        put(rt, destination + offset + 8u, c);
        put(rt, destination + offset + 12u, d);
    }
}

u32 word_unaligned(Runtime &rt, u32 address) {
    return u8_at(rt, address) | (u8_at(rt, address + 1u) << 8) | (u8_at(rt, address + 2u) << 16) | (u8_at(rt, address + 3u) << 24);
}

void own_put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 index = 0u; index < 4u; ++index) put8(rt, address + index, value >> (index * 8u));
}

u32 pool_release(Game &game, u32 bp) {
    constexpr u32 state = 0x08D75F5Cu;
    u32 at = word(game, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const u32 next = word(game, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(game, state + 0x20u, word(game, state + 0x20u) - word(game, bp + 4u));
    const u32 size = word(game, bp + 4u);
    const u32 after = word(game, at);
    u32 v0 = bp + (size << 3);
    if (v0 != after) {
        put(game, bp, after);
    } else {
        v0 = size + word(game, after + 4u);
        put(game, bp + 4u, v0);
        put(game, bp, word(game, after));
    }
    const u32 at_size = word(game, at + 4u);
    v0 = (at_size << 3) + at;
    if (bp != v0) {
        put(game, at, bp);
    } else {
        v0 = at_size + word(game, bp + 4u);
        put(game, at + 4u, v0);
        put(game, at, word(game, bp));
    }
    put(game, state + 0x14u, at);
    return v0;
}

void pool_setup(Game &game) {
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return;
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
    put(game, state + 0x18u, 0x1001u);
    put(game, state, 0u);
    put(game, state + 4u, 0u);
    put(game, state + 8u, 0u);
    put(game, state + 0x14u, 0x08D75F68u);
    put(game, state + 0x1Cu, 0u);
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    put(game, state + 0xCu, 0x08D75F68u);
    put(game, state + 0x10u, 0u);
    func_08B64494(game, guard);
    func_08B77B1C(game, 0x088B8234u);
}

u32 checked(Game &game, u32 object, u32 message) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

u32 call_virtual_v1(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    low_word_before(game, word(game, object)); answer = word(game, object);
    kept_v1 = word(game, answer + slot);
    return call_address(game, kept_v1, arguments).v0;
}

} // namespace

// func_08921F70(self, key, unused, mode): self->+0x240 = key, bytes +0x24C / +0x24D = 0, self->+0x244 = func_08920064(self,
// key, mode). Without that object, +0x248 = -1. With it: the 16 bytes of its virtual slot 0x38 result go to +0x50 and those of
// slot 0x3C to +0x60, +0x80 = +0x1F8; func_088D7F54(key, mode) non-zero runs func_08921DAC(self, +0x1FC); a changed mode
// (+0x248) runs func_089262EC over the words +0x250 / +0x25C / +0x260 / +0x254 and is stored. The word +0x1FC selects
// (0x23-entry table, 7 by default) the value stored at +0x284. Then func_08B4E648(self + 0x10); the 0x1D0-byte block at
// self + 0x10 is copied to 13 frame slots, each followed by func_0892632C (when the slot index equals +0x284) or the virtual
// slot 8 of the word at +0x250 + 4 * index; the slot of index +0x284 is copied back. For +0x284 == 1 and byte +0x24C clear,
// +0x80 = 0x4251B9A7; for 4, 35.0. For +0x284 in 3..5 the object func_089260EC(self) answering virtual slot 8 with 8 or 0x10
// non-zero restores another frame block over self + 0x10 and sets byte +0x24E; byte +0xC0 = 1 when that flag changed.
// Last func_08B4A774(self + 0x1E4, self + 0x10, frame {0, 0, 0, 1.0}) and func_0891FF58(self).
GT_FUNCTION(0x08921F70u, func_08921F70, Word, (Game &game, u32 self, u32 key, u32, u32 mode)) {
    Frame frame(game, 0x17D0u);
    put(game, self + 0x240u, key);
    put8(game, self + 0x24Cu, 0u);
    put8(game, self + 0x24Du, 0u);
    const u32 object = func_08920064(game, self, key, mode);
    put(game, self + 0x244u, object);
    const u32 area = self + 0x10u;
    if (object == 0u) {
        put(game, self + 0x248u, 0xFFFFFFFFu);
    } else {
        const u32 first = call_virtual(game, object, 0x38u, {object}).v0;
        for (u32 index = 0u; index < 4u; ++index) put(game, self + 0x50u + index * 4u, word(game, first + index * 4u));
        const u32 holder = word(game, self + 0x244u);
        const u32 second = call_virtual(game, holder, 0x3Cu, {holder}).v0;
        for (u32 index = 0u; index < 4u; ++index) put(game, self + 0x60u + index * 4u, word(game, second + index * 4u));
        put(game, self + 0x80u, word(game, self + 0x1F8u));
        if (func_088D7F54(game, key, mode) != 0u) func_08921DAC(game, self, word(game, self + 0x1FCu));
        if (mode != word(game, self + 0x248u)) {
            func_089262EC(game, word(game, self + 0x250u));
            func_089262EC(game, word(game, self + 0x25Cu));
            func_089262EC(game, word(game, self + 0x260u));
            func_089262EC(game, word(game, self + 0x254u));
            put(game, self + 0x248u, mode);
        }
        // The value stored at +0x284 for each selector word (7 for anything out of the table).
        static const u8 kSelected[35] = {0, 3, 7, 7, 7, 5, 4, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
                                                   7, 7, 7, 7, 7, 7, 7, 7, 1, 7, 2, 2, 9, 9, 0xC, 8, 0xB};
        const u32 selector = word(game, self + 0x1FCu);
        put(game, self + 0x284u, selector < 0x23u ? kSelected[selector] : 7u);
        func_08B4E648(game, area);
        u32 current = word(game, self + 0x284u);
        for (u32 index = 0u; index < 13u; ++index) {
            const u32 slot = frame.at(0x10u) + index * 0x1D0u;
            copy_words16(game, slot, area, 0x1D0u);
            if (current == index) {
                func_0892632C(game, word(game, self + 0x250u + index * 4u), slot);
                current = word(game, self + 0x284u);
            } else if (index != 0xCu) {
                const u32 entry = word(game, self + 0x250u + index * 4u);
                call_virtual(game, entry, 8u, {entry, slot});
                current = word(game, self + 0x284u);
            }
        }
        copy_words16(game, area, frame.at(0x10u) + current * 0x1D0u, 0x1D0u);
        current = word(game, self + 0x284u);
        if (current == 1u && u8_at(game, self + 0x24Cu) == 0u) put_float(game, self + 0x80u, float_of(0x4251B9A7u));
        if (current == 4u) put_float(game, self + 0x80u, float_of(0x420C0000u));
        const u32 previous = u8_at(game, self + 0x24Eu);
        put8(game, self + 0x24Eu, 0u);
        u32 flag = 0u;
        if (current - 3u < 3u) {
            u32 holder_object = func_089260EC(game, self);
            bool accepted = call_virtual(game, holder_object, 8u, {holder_object, 8u}).v0 != 0u;
            if (!accepted) {
                holder_object = func_089260EC(game, self);
                accepted = call_virtual(game, holder_object, 8u, {holder_object, 0x10u}).v0 != 0u;
                if (!accepted) flag = u8_at(game, self + 0x24Eu);
            }
            if (accepted) {
                copy_words16(game, area, frame.at(0x1230u), 0x1D0u);
                flag = 1u;
                put8(game, self + 0x24Eu, 1u);
            }
        }
        if ((flag & 0xFFu) != previous) put8(game, self + 0xC0u, 1u);
    }
    put_float(game, frame.at(0xCu), float_of(0x3F800000u));
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    func_08B4A774(game, self + 0x1E4u, area, frame.at(0u));
    return func_0891FF58(game, self);
}

// func_08957478(self, unused, mode): initialises defaults in a settings record. mode 0xFFFFFFFF counts as 0. Byte +0 = 2;
// +0x11C / +0x112 take the constants at 0x08CDE69C / 0x08CDE69D when zero; +0x29 (when zero and byte +1 is not 4) = 0x1E / 0x32 /
// 0x64 by byte +0x128 (1 / 2 / other). func_089499F8(self) non-zero runs func_08949A18(self). By byte +1: 8 sets byte +0xA8 = 5;
// 7 sets +0x129 = 8 and +0x12B = 0x19; 3 clears +0x11C / +0x112; 2 sets +0x15A = 1, clears them and, for mode 2 / 3, +0xA8 = 3 and
// adds the constants at 0x08CDE710 / 0x08CDE711 / 0x08CF3651 / 0x08CF3652 to the fields +0x66 / +0x7E / +0x9A / +0x9C / +0x92..+0x95
// and sets +0x68 / +0x80 from 0x08CDE70F / 0x08CDE70E. Halfwords +0x12 / +0x14 default to half of +0x10. Two 6-byte tables
// (0x08C8B494, 0x08C8B48C) are copied to +0x19C / +0x1A2 (byte +0x182 = 6) and +0x190 / +0x196 (byte +0x181 = 6) when
// those are unset. Many byte defaults follow (+0x1AA = 0x64, +0x1AB = 0x3C, +0x1FF.. = 1, +0x1F6.. = 2) and for the six 0xC0-byte
// blocks at +0x210: bytes +0x6E..+0x72 default 0x64, +0x73 0x46, +2 0x2D, +0xC 6 (with the 6-byte tables at 0x08CDE1AC / 0x08CDE1A4
// copied to +0x50 / +0x56), and +0x64..+0x83 default to the bytes at self +0x274...
GT_FUNCTION(0x08957478u, func_08957478, Void, (Game &game, u32 self, u32, u32 mode)) {
    if (~mode == 0u) mode = 0u;
    Frame frame(game, 0x20u);
    put8(game, self, 2u);
    if (u8_at(game, self + 0x11Cu) == 0u) put8(game, self + 0x11Cu, u8_at(game, 0x08CDE69Cu));
    if (u8_at(game, self + 0x112u) == 0u) put8(game, self + 0x112u, u8_at(game, 0x08CDE69Du));
    if (u8_at(game, self + 0x29u) == 0u && u8_at(game, self + 1u) != 4u) {
        const u32 style = u8_at(game, self + 0x128u);
        put8(game, self + 0x29u, style == 1u ? 0x1Eu : style == 2u ? 0x32u : 0x64u);
    }
    if (func_089499F8(game, self) != 0u) func_08949A18(game, self);
    const u32 kind = u8_at(game, self + 1u);
    if (kind == 8u) put8(game, self + 0xA8u, 5u);
    if (kind == 7u) {
        put8(game, self + 0x129u, 8u);
        put8(game, self + 0x12Bu, 0x19u);
    }
    if (kind == 3u) {
        put8(game, self + 0x11Cu, 0u);
        put8(game, self + 0x112u, 0u);
    }
    if (kind == 2u) {
        put8(game, self + 0x15Au, 1u);
        put8(game, self + 0x11Cu, 0u);
        put8(game, self + 0x112u, 0u);
        if (mode - 2u < 2u) {
            put8(game, self + 0xA8u, 3u);
            put16(game, self + 0x66u, u16_at(game, self + 0x66u) + u8_at(game, 0x08CDE710u));
            put16(game, self + 0x7Eu, u16_at(game, self + 0x7Eu) + u8_at(game, 0x08CDE710u));
            put8(game, self + 0x92u, u8_at(game, self + 0x92u) + u8_at(game, 0x08CF3652u));
            put8(game, self + 0x93u, u8_at(game, self + 0x93u) + u8_at(game, 0x08CF3652u));
            put16(game, self + 0x9Au, u16_at(game, self + 0x9Au) + u8_at(game, 0x08CDE711u));
            put16(game, self + 0x9Cu, u16_at(game, self + 0x9Cu) + u8_at(game, 0x08CDE711u));
            put8(game, self + 0x94u, u8_at(game, self + 0x94u) + u8_at(game, 0x08CF3651u));
            put8(game, self + 0x95u, u8_at(game, self + 0x95u) + u8_at(game, 0x08CF3651u));
            put16(game, self + 0x68u, u8_at(game, 0x08CDE70Fu));
            put16(game, self + 0x80u, u8_at(game, 0x08CDE70Eu));
        }
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x12u)))) == 0u) {
        const u32 width = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x10u))));
        put16(game, self + 0x12u, static_cast<u32>(signed_of((width >> 31) + width) >> 1));
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x14u)))) == 0u) {
        const u32 width = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x10u))));
        put16(game, self + 0x14u, static_cast<u32>(signed_of((width >> 31) + width) >> 1));
    }
    const u32 head_word = word(game, 0x08C8B494u);
    const u32 head_half = u16_at(game, 0x08C8B498u);
    const u32 tail_half = u16_at(game, 0x08C8B490u);
    const u32 tail_word = word(game, 0x08C8B48Cu);
    const u32 second = frame.at(6u);
    own_put_unaligned(game, second, tail_word);
    put(game, frame.at(0u), head_word);
    put16(game, frame.at(4u), head_half);
    put16(game, frame.at(0xAu), tail_half);
    // Copies the two 6-byte tables from the frame to the two consecutive slots at `first` and `first + 6`.
    const auto copy_tables = [&](u32 first, u32 marker, u32 marker_value) {
        const u32 head = word_unaligned(game, frame.at(0u));
        const u32 tail = (u8_at(game, second) | (u8_at(game, second + 1u) << 8) | (u8_at(game, second + 2u) << 16) | (u8_at(game, second + 3u) << 24));
        const u32 head_a = u8_at(game, frame.at(4u));
        const u32 head_b = u8_at(game, frame.at(5u));
        const u32 tail_a = u8_at(game, frame.at(0xAu));
        const u32 tail_b = u8_at(game, frame.at(0xBu));
        own_put_unaligned(game, first, head);
        own_put_unaligned(game, first + 6u, tail);
        put8(game, first + 5u, head_b);
        put8(game, first + 6u + 5u, tail_b);
        put8(game, marker, marker_value);
        put8(game, first + 4u, head_a);
        put8(game, first + 6u + 4u, tail_a);
    };
    if (u8_at(game, self + 0x182u) == 0u) copy_tables(self + 0x19Cu, self + 0x182u, 6u);
    if (u8_at(game, self + 0x195u) == 0u) copy_tables(self + 0x190u, self + 0x181u, 6u);
    if (u8_at(game, self + 0x1AAu) == 0u) put8(game, self + 0x1AAu, 0x64u);
    if (u8_at(game, self + 0x1ABu) == 0u) put8(game, self + 0x1ABu, 0x3Cu);
    put8(game, self + 0x1FFu, 1u);
    put8(game, self + 0x207u, 2u);
    put8(game, self + 0x1E0u, 1u);
    put8(game, self + 0x1F2u, 1u);
    put8(game, self + 0x1F3u, 1u);
    put8(game, self + 0x1F4u, 1u);
    put8(game, self + 0x1F5u, 1u);
    put8(game, self + 0x1FDu, 1u);
    put8(game, self + 0x1FEu, 1u);
    put8(game, self + 0x1F6u, 2u);
    put8(game, self + 0x204u, 2u);
    put8(game, self + 0x205u, 2u);
    put8(game, self + 0x206u, 2u);
    u32 block = self + 0x210u;
    for (u32 index = 0u; index < 6u; ++index, block += 0xC0u) {
        for (u32 offset = 0u; offset < 5u; ++offset) {
            if (u8_at(game, block + 0x6Eu + offset) == 0u) put8(game, block + 0x6Eu + offset, 0x64u);
        }
        if (u8_at(game, block + 0x73u) == 0u) put8(game, block + 0x73u, 0x46u);
    }
    const u32 first_block = self + 0x210u;
    if (u8_at(game, first_block + 0x78u) == 0u) put8(game, first_block + 0x78u, u8_at(game, first_block + 0x64u));
    if (u8_at(game, first_block + 0x79u) == 0u) put8(game, first_block + 0x79u, u8_at(game, first_block + 0x65u));
    if (u8_at(game, first_block + 0x7Au) == 0u) put8(game, first_block + 0x7Au, u8_at(game, first_block + 0x6Du));
    block = first_block;
    for (u32 index = 0u; index < 6u; ++index, block += 0xC0u) {
        if (u8_at(game, block + 2u) == 0u) put8(game, block + 2u, 0x2Du);
        if (u8_at(game, block + 0xCu) == 0u) {
            put8(game, block + 0xCu, 6u);
            for (u32 offset = 0u; offset < 6u; ++offset) {
                put8(game, block + 0x50u + offset, u8_at(game, 0x08CDE1ACu + offset));
                put8(game, block + 0x56u + offset, u8_at(game, 0x08CDE1A4u + offset));
            }
        }
        for (u32 offset = 0u; offset < 0x20u; ++offset) {
            if (u8_at(game, block + 0x64u + offset) == 0u) put8(game, block + 0x64u + offset, u8_at(game, self + 0x274u + offset));
        }
    }
}

// func_089AE690(out, unused, count, args): out is assigned a value object built from the arguments. count == 2:
// func_089A354C(frame +0x40, args) fills a string; with args->+4 == 0 the value is the literal 0x08C8C74C (func_08B85EB8 +
// func_08A6D2D4), else func_08A6C410(frame +0x3C, args + 4) fills a second string, func_089BD608(frame +0x40's object) and
// func_089B4754(that, +0x3C's object, func_08A6BF80(...)) look something up and, when found, its text becomes the value;
// otherwise out takes the +0x3C value. count >= 3 (else v0 = 1): func_089BB3A8 / func_089BD608 give a key, the object at
// args->+4 fills frame +0x3C (virtual slot 0xC) and the one at args->+8 (when set) frame +0x40; func_089B3688(key, +0x3C,
// +0x40 strings) finds the entry whose text becomes the value (func_08B85EB8 + func_08A6D2D4) or, without one, out takes
// *(args + 8). The frame strings are released at the end (empty rep 0x08D74FD0, release func_08B8542C).
GT_FUNCTION(0x089AE690u, MRenderContext_translate, Void, (Game &game, u32 out, u32, u32 count, u32 args)) {
    Frame frame(game, 0x70u);
    constexpr u32 kEmpty = 0x08D74FD0u;
    constexpr u32 kRelease = 0x08B8542Cu;
    // A value object from the C string `text` through the frame string at `string` and the value at `value`, assigned to out.
    const auto text_value = [&](u32 text, u32 string, u32 value, u32 tag, u32 release_tag) {
        func_08B85EB8(game, frame.at(string), text, frame.at(tag));
        func_08A6D2D4(game, frame.at(value), frame.at(string));
        keep_temporary(game, out, frame.at(value));
        release_string(game, frame.at(string), kEmpty, kRelease, frame.at(release_tag));
    };
    if (count == 2u) {
        func_089A354C(game, frame.at(0x40u), args);
        if (word(game, args + 4u) == 0u) {
            text_value(0x08C8C74Cu, 0x34u, 0x38u, 0xDu, 7u);
        } else {
            func_08A6C410(game, frame.at(0x3Cu), args + 4u);
            const u32 first = checked(game, word(game, frame.at(0x40u)), 0x08CA5170u);
            const u32 key = func_089BD608(game, first);
            const u32 second_raw = word(game, frame.at(0x3Cu));
            const u32 first_object = word(game, frame.at(0x40u));
            const u32 second = checked(game, second_raw, 0x08CA517Cu);
            const u32 second_value = func_08A6BF80(game, second);
            const u32 found = func_089B4754(game, key, first_object, second_value);
            if (found != 0u) {
                text_value(found, 0x2Cu, 0x30u, 0xCu, 6u);
            } else {
                {
                    u32 temporary = frame.at(0x3Cu);
                    if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                    gt_core_holder_destroy(game, temporary);
                }
                gt_core_holder_destroy(game, frame.at(0x40u));
                return;
            }
            gt_core_holder_destroy(game, frame.at(0x3Cu));
        }
        gt_core_holder_destroy(game, frame.at(0x40u));
        return;
    }
    if (signed_of(count) < 3) {
        return;
    }
    func_089BB3A8(game, frame.at(0x28u), args);
    const u32 holder = checked(game, word(game, frame.at(0x28u)), 0x08CA5184u);
    const u32 key = func_089BD608(game, holder);
    gt_core_holder_destroy(game, frame.at(0x28u));
    const u32 first = checked(game, word(game, args + 4u), 0x08CA50BCu);
    call_virtual(game, first, 0xCu, {frame.at(0x3Cu), first});
    const u32 second = word(game, args + 8u);
    if (second == 0u) {
        text_value(0x08C8C74Cu, 0x20u, 0x24u, 0xBu, 5u);
    } else {
        call_virtual_v1(game, second, 0xCu, {frame.at(0x40u), second});
        func_08B85EB8(game, frame.at(0x1Cu), word(game, frame.at(0x3Cu)), frame.at(0xAu));
        func_08B85EB8(game, frame.at(0x18u), word(game, frame.at(0x40u)), frame.at(9u));
        const u32 entry = func_089B3688(game, key, frame.at(0x1Cu), frame.at(0x18u));
        release_string(game, frame.at(0x18u), kEmpty, kRelease, frame.at(4u));
        release_string(game, frame.at(0x1Cu), kEmpty, kRelease, frame.at(3u));
        if (entry != 0u) {
            text_value(entry, 0x10u, 0x14u, 8u, 2u);
        } else if (args + 8u != out) {
            gt_core_holder_reset(game, out, word(game, args + 8u));
        }
        release_string(game, frame.at(0x40u), kEmpty, kRelease, frame.at(1u));
    }
    release_string(game, frame.at(0x3Cu), kEmpty, kRelease, frame.at(0u));
}

// func_08BB3B64(vector, position, value): the libstdc++ vector<word>::_M_insert_aux with the pool allocator inlined (the
// allocator of func_08BB6964: state 0x08D75F5C, first-use set-up behind the guard byte 0x08D75F50). With room: the last word
// is copied one past the end, the end moves and [position, end - 1) is moved up one word (func_08B79BAC) before
// *position = *value. Full: size words double (a word at the maximum 0x3FFFFFFF, func_08B5ADDC(0x08CA0A48); -4 bytes on
// overflow); (bytes + 7) / 8 + 1 units are taken from the pool's ring (split or unlinked; a pass without fit asks
// func_08B2B4D8(0x10, units * 8) for more, records it with func_08BB13D4 and merges it into the ring), the prefix is copied
// (func_08BB1CDC), the new word stored, the suffix copied, the old range destroyed (func_08BB1B8C) and its block returned to
// the ring; begin / end / capacity are replaced.
GT_FUNCTION(0x08BB3B64u, func_08BB3B64, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x40u);
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
        const u32 bytes = (end - 4u - position) & ~3u;
        const u32 copy = word(game, value);
        gt_libc_memmove(game, end - bytes, position, bytes);
        put(game, position, copy);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (size == 0x3FFFFFFFu) func_08B5ADDC(game, 0x08CA0A48u);
    u32 bytes;
    if (size == 0u) {
        bytes = 4u;
    } else {
        bytes = (size << 1) < size ? 0xFFFFFFFCu : (size << 1) << 2;
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, word(game, 0x08CB605Cu))) != 0u) {
            put(game, state + 0x18u, 0x1001u);
            put(game, state + 0xCu, 0x08D75F68u);
            put(game, state + 0x10u, 0u);
            put(game, state + 4u, 0u);
            put(game, state + 8u, 0u);
            put(game, state + 0x14u, 0x08D75F68u);
            put(game, state + 0x1Cu, 0u);
            put(game, state + 0x20u, 0u);
            put(game, state + 0x24u, 0u);
            put(game, state, 0u);
            func_08B64494(game, word(game, 0x08CB605Cu));
            func_08B77B1C(game, 0x088B8234u);
        }
    }
    const u32 need = ((bytes + 7u) >> 3) + 1u;
    u32 previous = word(game, state + 0x14u);
    u32 block = word(game, previous);
    u32 found_size = word(game, block + 4u);
    u32 pointer = 0u;
    for (;;) {
        if (!(found_size < need)) {
            u32 chosen = block;
            if (need == found_size) {
                put(game, previous, word(game, block));
            } else {
                const u32 rest = found_size - need;
                put(game, block + 4u, rest);
                chosen = block + (rest << 3);
                put(game, chosen + 4u, need);
            }
            const u32 used = need + word(game, state + 0x20u);
            const u32 peak = word(game, state + 0x24u);
            put(game, state + 0x14u, previous);
            put(game, state + 0x20u, used);
            if (peak < used) put(game, state + 0x24u, used);
            pointer = chosen + 8u;
            break;
        }
        if (word(game, state + 0x14u) != block) {
            previous = block;
            block = word(game, previous);
            found_size = word(game, block + 4u);
            continue;
        }
        u32 units = word(game, state + 0x18u);
        if (!(need < units)) units = need;
        const u32 memory = func_08B2B4D8(game, 0x10u, units << 3);
        put(game, frame.at(4u), memory);
        if (memory == 0u) break;
        const u32 growth = word(game, state + 0x18u);
        u32 vector_end = word(game, state + 4u);
        const u32 vector_capacity = word(game, state + 8u);
        put(game, state + 0x18u, growth + (growth >> 1));
        if (vector_end == vector_capacity) {
            func_08BB13D4(game, state, vector_end, frame.at(4u));
        } else {
            if (vector_end != 0u) {
                put(game, vector_end, memory);
                vector_end = word(game, state + 4u);
            }
            put(game, state + 4u, vector_end + 4u);
        }
        const u32 fresh = word(game, frame.at(4u));
        put(game, state + 0x1Cu, units + word(game, state + 0x1Cu));
        put(game, fresh + 4u, units);
        const u32 total = units + word(game, state + 0x20u);
        put(game, state + 0x20u, total);
        if (fresh + 8u != 0u) {
            u32 at = word(game, state + 0x14u);
            for (;;) {
                const bool below = at < fresh;
                const u32 next = word(game, at);
                if (below && fresh < next) break;
                if (at < next) {
                    at = next;
                    continue;
                }
                if (below || fresh < next) break;
                at = next;
            }
            put(game, state + 0x20u, total - word(game, fresh + 4u));
            const u32 fresh_size = word(game, fresh + 4u);
            const u32 after = word(game, at);
            if (fresh + (fresh_size << 3) != after) {
                put(game, fresh, after);
            } else {
                const u32 after_size = word(game, after + 4u);
                const u32 after_next = word(game, after);
                put(game, fresh + 4u, fresh_size + after_size);
                put(game, fresh, after_next);
            }
            const u32 at_size = word(game, at + 4u);
            if (fresh != at + (at_size << 3)) {
                put(game, at, fresh);
            } else {
                const u32 merged = word(game, fresh + 4u);
                const u32 merged_next = word(game, fresh);
                put(game, at + 4u, at_size + merged);
                put(game, at, merged_next);
            }
            put(game, state + 0x14u, at);
        }
        previous = word(game, state + 0x14u);
        if (previous == 0u) break;
        block = word(game, previous);
        found_size = word(game, block + 4u);
    }
    const u32 begin_now = word(game, vector);
    const u32 slot = func_08BB1CDC(game, begin_now, position, pointer);
    u32 after_slot = slot;
    if (slot != 0u) put(game, slot, word(game, value));
    after_slot += 4u;
    const u32 new_end = func_08BB1CDC(game, position, word(game, vector + 4u), after_slot);
    func_08BB1B8C(game, word(game, vector), word(game, vector + 4u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) {
        pool_setup(game);
        pool_release(game, old_begin - 8u);
    }
    put(game, vector + 8u, bytes + pointer);
    put(game, vector + 4u, new_end);
    put(game, vector, pointer);
}

} // namespace gt::game
