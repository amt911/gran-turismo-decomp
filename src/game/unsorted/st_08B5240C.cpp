// Structured rewrites of functions from 08B5240C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5240C {

using namespace gt::game::structured;

namespace {

// A GE command pair whose address is split over two words: bits 24-31 go into bits 16-23 of the first, the low 24 bits into
// the second. The second word is stored first.
static void put_command_pair_130(Runtime &rt, u32 target, u32 high_command, u32 low_command, u32 address) {
    put(rt, target + 4u, low_command | (address & 0x00FFFFFFu));
    put(rt, target, high_command | ((address >> 24) << 16));
}

// Emits the pair that refers to `address` unless the last one emitted was already of this state; then two zero words.
static void put_reference_130(Runtime &rt, u32 target, u32 address, bool state, bool &current) {
    if (current == state) {
        put(rt, target + 4u, 0u);
        put(rt, target, 0u);
    } else {
        put_command_pair_130(rt, target, 0x10000000u, 0x0A000000u, address);
        current = state;
    }
}

} // namespace

} // namespace st_08B5240C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B5240C;

// Writes into the display list at *self the address `value` (when not zero; also kept at self+0x44), then one command pair
// per buffer of self (1 to 8) pointing at consecutive parts of `cursor`, each sized from the format kind at self+0x24.
GT_FUNCTION(0x08B5240Cu, func_08B5240C, Void, (Game &game, u32 self, u32 cursor, u32 value)) {
    Frame frame(game, 0x20u);
    u32 list = word(game, self);
    if (list == 0u) return;
    put(game, self + 0x44u, value);
    if (value != 0u) {
        const u32 first = word(game, list), second = word(game, list + 4u);
        put(game, list, (first & 0xFF000000u) | (value & 0x00FFFFFFu));
        put(game, list + 4u, (second & 0xFF000000u) | ((value & 0xFF000000u) >> 8));
        list += 8u;
    }
    const u32 kind = word(game, self + 0x24u) & 0xFu;
    const u32 factor = func_08B52320(game, kind);
    const u32 entries = (u16_at(game, self + 0x22u) & 7u) + 1u;
    const s32 minimum_scale = kind - 8u < 3u ? 4 : 1;
    u32 group = self + 0x40u;
    s32 advance = 0;
    for (u32 index = 0u; index < entries; ++index) {
        put(game, group + 8u, cursor);
        const u32 first = word(game, list), second = word(game, list + 4u);
        put(game, list, (first & 0xFF000000u) | (cursor & 0x00FFFFFFu));
        put(game, list + 4u, (second & ~0x00FF0000u) | ((cursor & 0xFF000000u) >> 8));
        list += 0xCu;
        const u32 width = u16_at(game, group + 0xCu);
        const u32 shift = u8_at(game, group + 0xFu);
        group += 8u;
        s32 scale = signed_of(1u << (shift & 31u));
        if (scale < minimum_scale) scale = minimum_scale;
        advance = signed_of(factor * width * static_cast<u32>(scale)) / 8;
        cursor += static_cast<u32>(advance);
    }
}

// Replaces the top byte of the seven words at self+0..0x18 with fixed GE command numbers. Returns the new word at +0x18.
GT_FUNCTION(0x08B52730u, func_08B52730, Void, (Game &game, u32 self)) {
    const u32 field_18 = word(game, self + 0x18u);
    const u32 field_00 = word(game, self);
    const u32 field_04 = word(game, self + 4u);
    const u32 field_08 = word(game, self + 8u);
    const u32 field_0c = word(game, self + 0xCu);
    const u32 field_10 = word(game, self + 0x10u);
    const u32 field_14 = word(game, self + 0x14u);
    const u32 last_command = 0x0B000000u | (field_18 & 0x00FFFFFFu);
    put(game, self + 0x18u, last_command);
    put(game, self, 0x54000000u | (field_00 & 0x00FFFFFFu));
    put(game, self + 4u, 0x55000000u | (field_04 & 0x00FFFFFFu));
    put(game, self + 8u, 0x58000000u | (field_08 & 0x00FFFFFFu));
    put(game, self + 0xCu, 0x56000000u | (field_0c & 0x00FFFFFFu));
    put(game, self + 0x10u, 0x57000000u | (field_10 & 0x00FFFFFFu));
    put(game, self + 0x14u, 0x5B000000u | (field_14 & 0x00FFFFFFu));
}

// Sets up the texture described by `texture` into the display list object `list`: the image with its row size rounded up
// to 64 (times 4 for format 3, 2 otherwise), then two filter/wrap style settings (5 and 6).
GT_FUNCTION(0x08B52A64u, func_08B52A64, Void, (Game &game, u32 texture, u32 list)) {
    {
        Frame frame(game, 0x10u);
        func_08B54808(game, list);
        const u32 format = word(game, texture + 4u);
        const u32 width = (word(game, texture + 8u) + 0x3Fu) & ~0x3Fu;
        const u32 units = format == 3u ? 4u : 2u;
        const u32 field_1c = word(game, texture + 0x1Cu);
        const u32 field_00 = word(game, texture);
        const u32 field_18 = word(game, texture + 0x18u);
        func_08B5236C(game, list, field_00, format, 0u, field_18, field_1c, 0u, units * width);
        func_08B52560(game, list, 5u, 1u);
    }
    func_08B52560(game, list, 6u, 1u);
}

// Patches the u16 count (self+0xC) of 8-byte entries of the table at self+4: each entry's first byte is a kind, its upper
// 24 bits an offset into the block at *self, where a command pair is written from the entry's value (list, scale, factor,
// index_base and stride are the sources the kinds use).
GT_FUNCTION(0x08B53258u, func_08B53258, Void, (Game &game, u32 self, u32 list, u32 scale, u32 factor, u32 index_base, u32 stride)) {
    Frame frame(game, 0x40u);
    if (u16_at(game, self + 0xCu) == 0u) return;
    bool referenced = false;
    for (u32 index = 0u; index < u16_at(game, self + 0xCu); ++index) {
        const u32 entry = word(game, self + 4u) + index * 8u;
        const u32 base = word(game, self);
        const u32 target = base + (word(game, entry) >> 8);
        const u32 kind = u8_at(game, entry);
        if (kind == 0u) {
            put_command_pair_130(game, target, 0x10000000u, 0x01000000u, base + word(game, entry + 4u));
        } else if (kind == 1u) {
            if (scale != 0u) {
                put_command_pair_130(game, target, 0x10000000u, 0x0A000000u, scale + factor * word(game, entry + 4u));
            }
        } else if (kind == 2u) {
            if (list == 0u) continue;
            if (index_base != 0u) {
                const u32 address = word(game, index_base + word(game, entry + 4u) * stride);
                put_command_pair_130(game, target, 0x10000000u, 0x0A000000u, address);
            } else {
                const u32 name = word(game, list);
                if (name == 0u) continue;
                const u32 address = func_08B531FC(game, name, word(game, entry + 4u));
                put_command_pair_130(game, target, 0x10000000u, 0x0A000000u, address);
            }
        } else if (kind == 3u) {
            put_command_pair_130(game, target, 0x10000000u, 0x09000000u, base + word(game, entry + 4u));
        } else if (kind == 0x80u) {
            if (scale != 0u) {
                const u32 record = scale + word(game, entry + 4u) * factor;
                if ((word(game, record + 0x18u) & 2u) != 0u) {
                    put_reference_130(game, target, 0x08CE0DB8u, true, referenced);
                } else {
                    put_reference_130(game, target, 0x08CE0DA8u, false, referenced);
                }
            }
        } else if (kind == 0x81u) {
            if (scale != 0u) put_reference_130(game, target, 0x08CE0DA8u, false, referenced);
        }
    }
      // the failed `index < count` test
}

// Initialises `self` from `source`: replaces *self by what 0x08B53210 makes of it, copies the source into self+4, patches
// the entries with no sources (0x08B53258) and clears self+0x10.
GT_FUNCTION(0x08B53528u, func_08B53528, Void, (Game &game, u32 self, u32 source, u32 a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08B53210(game, word(game, self), source, a2, a3, a4);
    put(game, self, block);
    func_08C53CDC(game, source, self + 4u);
    func_08B53258(game, self, 0u, 0u, 0u, 0u, 0u);
    put(game, self + 0x10u, 0u);
}

// Cleans a pool's block table (count at pool+0x10, 0x1C-byte entries): releases the blocks whose age reaches `limit`, then
// merges used blocks that touch each other, keeping them sorted by address in a table on the stack. Returns the number
// released.
GT_FUNCTION(0x08B54A64u, func_08B54A64, Void, (Game &game, u32 pool, u32 limit)) {
    Frame frame(game, 0x820u);
    u32 released = 0u;
    for (s32 index = 0; index < s32_at(game, pool + 0x10u); ++index) {
        const u32 entry = pool + 0x10u + static_cast<u32>(index) * 0x1Cu;
        const u32 block = entry + 0xCu;
        const u32 user = word(game, block);
        if (user != 0u) {
            const u32 stamp = word(game, entry + 0x18u);
            if (word(game, pool + 8u) - stamp >= limit) {
                put(game, user + 0x10u, 0u);
                func_08B54940(game, pool, block);
                ++released;
            }
        }
    }

    // block+4 is its address, +8 its size, +0x18 the in-use flag.
    s32 kept = 0;
    for (s32 index = 0; index < s32_at(game, pool + 0x10u); ++index) {
        u32 block = pool + 0x1Cu + static_cast<u32>(index) * 0x1Cu;
        if (word(game, block + 0x18u) == 0u) continue;
        if (kept != 0) {
            const u32 address = word(game, block + 4u);
            s32 upper = kept - 1;
            s32 lower = 0;
            if (upper > 0) {
                do {
                    const s32 middle = (upper + lower) / 2;
                    const u32 probe = word(game, frame.at(static_cast<u32>(middle) * 4u));
                    if (word(game, probe + 4u) < address) lower = middle + 1;
                    else upper = middle;
                } while (lower < upper);
            }
            const u32 nearest = word(game, frame.at(static_cast<u32>(lower) * 4u));
            const s32 position = lower + (word(game, nearest + 4u) < address ? 1 : 0);
            if (position > 0) {
                const u32 before = word(game, frame.at(static_cast<u32>(position - 1) * 4u));
                const u32 before_size = word(game, before + 8u);
                if (address == word(game, before + 4u) + before_size) {
                    put(game, before + 8u, before_size + word(game, block + 8u));
                    func_08B548E4(game, pool, block);
                    func_08B54858(game, pool, block);
                    continue;
                }
            }
            if (position < kept) {
                u32 slot = frame.at(static_cast<u32>(position) * 4u);
                const u32 after = word(game, slot);
                const u32 size = word(game, block + 8u);
                if (address + size == word(game, after + 4u)) {
                    const u32 after_size = word(game, after + 8u);
                    put(game, after + 4u, address);
                    put(game, after + 8u, after_size + size);
                    func_08B548E4(game, pool, block);
                    func_08B54858(game, pool, block);
                    continue;
                }
                // Move the pointers from `position` up by one place; the last one is appended below.
                for (s32 moved = 0; moved != kept - position; ++moved, slot += 4u) {
                    const u32 displaced = word(game, slot);
                    put(game, slot, block);
                    block = displaced;
                }
            }
        }
        put(game, frame.at(static_cast<u32>(kept) * 4u), block);
        ++kept;
    }
}

// Packs four pairs of 16-bit arguments (low, high) into words, asks 0x08B59118 for command 0xBFD on the graphics state and
// passes the four words to 0x08B552EC.
GT_FUNCTION(0x08B55378u, func_08B55378, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 first = (a0 & 0xFFFFu) | (a1 << 16);
    const u32 second = (a2 & 0xFFFFu) | (a3 << 16);
    const u32 third = (a4 & 0xFFFFu) | (a5 << 16);
    const u32 fourth = (a6 & 0xFFFFu) | (a7 << 16);
    {
        Frame frame(game, 0x20u);
        func_08B59118(game, 0x08D6CE00u, 0xBFDu);
    }
    func_08B552EC(game, 0x08D6CE00u, first, second, third, fourth);
}

// Appends the two GE commands for a color (argument 0) to the display list and updates the graphics state for drawing with
// `mode` (argument 1) and `count` items (argument 2). Returns the number of groups (8 per group for mode 3, else 16).
GT_FUNCTION(0x08B55860u, func_08B55860, Void, (Game &game, u32 color, u32 mode, u32 count)) {
    const u32 state = 0x08D6CE00u;
    const u32 group_size = mode == 3u ? 8u : 0x10u;
    const u32 group_shift = mode == 3u ? 3u : 4u;
    const u32 flags_27c = word(game, state + 0x27Cu);
    const u32 flags_278 = word(game, state + 0x278u);
    const u32 list = word(game, state + 0x5Cu);
    const u32 field_25c = word(game, state + 0x25Cu);
    const u32 flags_6c = word(game, state + 0x6Cu);
    const u32 groups = static_cast<u32>(signed_of(count + group_size - 1u) >> group_shift) & 0x3Fu;
    put8(game, state + 0x258u, groups);
    put(game, state + 0x25Cu, with_bit_field(field_25c, mode, 0u, 2u));
    put(game, state + 0x27Cu, flags_27c | 0x30u);
    put(game, state + 0x278u, flags_278 | 0x30u);
    put(game, state + 0x6Cu, flags_6c | 0x80u);
    put(game, list, 0xB0000000u | (color & 0x00FFFFFFu));
    put(game, list + 4u, 0xB1000000u | ((color >> 24) << 16));
    put(game, state + 0x5Cu, list + 8u);
}

// Unless `mode` is 2 or `kind` is past 4, appends the GE commands of that kind carrying `value` (low 24 bits, and for some
// kinds its top byte) to the display list.
GT_FUNCTION(0x08B5730Cu, func_08B5730C, Void, (Game &game, u32 mode, u32 kind, u32 value)) {
    if (mode == 2u) {
        return;
    }
    if (kind >= 5u) {
        return;
    }
    const u32 list_pointer = 0x08D6CE00u + 0x5Cu;
    const u32 list = word(game, list_pointer);
    const u32 low = value & 0x00FFFFFFu;
    const u32 high = value >> 24;
    u32 command = 0u;
    switch (kind) {
    case 0u:
    case 3u:
    case 4u:
        command = (kind == 0u ? 0x55000000u : kind == 3u ? 0x54000000u : 0x57000000u) | low;
        put(game, list, command);
        put(game, list_pointer, list + 4u);
        break;
    case 1u:
        command = 0x56000000u | low;
        put(game, list, command);
        put(game, list + 4u, 0x58000000u | high);
        put(game, list_pointer, list + 8u);
        break;
    default:
        command = 0x55000000u | low;
        put(game, list, command);
        put(game, list + 4u, 0x56000000u | low);
        put(game, list + 8u, 0x58000000u | high);
        put(game, list_pointer, list + 12u);
        break;
    }
}

// Writes to the display list at self+0x5C the commands of the four 0x28-byte light slots at self+0x190 that are enabled
// (+0x32) and changed (+0x33, cleared): position words, color words when +0x30 is set, and a type word.
GT_FUNCTION(0x08B5985Cu, func_08B5985C, Word, (Game &game, u32 self)) {
    u32 list = word(game, self + 0x5Cu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 slot = self + 0x190u + index * 0x28u;
        if (u8_at(game, slot + 0x32u) == 0u || u8_at(game, slot + 0x33u) == 0u) continue;
        const u32 command_step = index * 0x03000000u;
        const u32 value_18 = word(game, slot + 0x18u);
        const u32 value_1c = word(game, slot + 0x1Cu);
        const u32 value_20 = word(game, slot + 0x20u);
        put8(game, slot + 0x33u, 0u);
        put(game, list, (0x63000000u + command_step) | (value_18 >> 8));
        put(game, list + 4u, (0x64000000u + command_step) | (value_1c >> 8));
        put(game, list + 8u, (0x65000000u + command_step) | (value_20 >> 8));
        u32 mode = 0u;
        u32 next = list + 0xCu;
        if (u8_at(game, slot + 0x30u) != 0u) {
            const u32 value_24 = word(game, slot + 0x24u);
            const u32 value_28 = word(game, slot + 0x28u);
            const u32 value_2c = word(game, slot + 0x2Cu);
            put(game, list + 0xCu, (0x6F000000u + command_step) | (value_24 >> 8));
            put(game, list + 0x10u, (0x70000000u + command_step) | (value_28 >> 8));
            put(game, list + 0x14u, (0x71000000u + command_step) | (value_2c >> 8));
            next = list + 0x18u;
            mode = u8_at(game, slot + 0x31u) == 0u ? 1u : 2u;
        }
        put(game, next, with_bit_field(with_bit_field(0x5F000000u + index * 0x01000000u, mode, 8u, 2u), 1u, 0u, 2u));
        list = next + 4u;
    }
    put(game, self + 0x5Cu, list);
    return 4u;  // the loop's end value
}

// Pushes entry `index` to the front of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
GT_FUNCTION(0x08B59B38u, func_08B59B38, Void, (Game &game, u32 entries, u32 ends, u32 value, u32 index)) {
    const u32 head = u8_at(game, ends);
    if (head == 0xFFu) put8(game, ends + 1u, index);
    else put8(game, entries + head * 16u + 2u, index);
    const u32 entry = entries + index * 16u;
    put8(game, entry + 3u, head);
    put8(game, entry, value);
    put8(game, entry + 2u, 0xFFu);
    put8(game, ends, index);
}

// Appends entry `index` to the back of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
GT_FUNCTION(0x08B59B7Cu, func_08B59B7C, Void, (Game &game, u32 entries, u32 ends, u32 value, u32 index)) {
    const u32 tail = u8_at(game, ends + 1u);
    if (tail == 0xFFu) put8(game, ends, index);
    else put8(game, entries + tail * 16u + 3u, index);
    const u32 entry = entries + index * 16u;
    put8(game, entry + 3u, 0xFFu);
    put8(game, entry, value);
    put8(game, entry + 2u, tail);
    put8(game, ends + 1u, index);
}

} // namespace gt::game
