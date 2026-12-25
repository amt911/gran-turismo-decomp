// Structured rewrites of functions from 08B5240C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Writes into the display list at *self the address `value` (when not zero; also kept at self+0x44), then one command pair
// per buffer of self (1 to 8) pointing at consecutive parts of `cursor`, each sized from the format kind at self+0x24.
void func_08B5240C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 cursor = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 list = word(rt, self);
    if (list == 0u) return;
    put(rt, self + 0x44u, value);
    if (value != 0u) {
        const u32 first = word(rt, list), second = word(rt, list + 4u);
        put(rt, list, (first & 0xFF000000u) | (value & 0x00FFFFFFu));
        put(rt, list + 4u, (second & 0xFF000000u) | ((value & 0xFF000000u) >> 8));
        list += 8u;
    }
    const u32 kind = word(rt, self + 0x24u) & 0xFu;
    const u32 factor = call(rt, ctx, 0x08B52320u, {kind});
    const u32 entries = (u16_at(rt, self + 0x22u) & 7u) + 1u;
    const s32 minimum_scale = kind - 8u < 3u ? 4 : 1;
    u32 group = self + 0x40u;
    s32 advance = 0;
    for (u32 index = 0u; index < entries; ++index) {
        put(rt, group + 8u, cursor);
        const u32 first = word(rt, list), second = word(rt, list + 4u);
        put(rt, list, (first & 0xFF000000u) | (cursor & 0x00FFFFFFu));
        put(rt, list + 4u, (second & ~0x00FF0000u) | ((cursor & 0xFF000000u) >> 8));
        list += 0xCu;
        const u32 width = u16_at(rt, group + 0xCu);
        const u32 shift = u8_at(rt, group + 0xFu);
        group += 8u;
        s32 scale = signed_of(1u << (shift & 31u));
        if (scale < minimum_scale) scale = minimum_scale;
        advance = signed_of(factor * width * static_cast<u32>(scale)) / 8;
        cursor += static_cast<u32>(advance);
    }
    give(ctx, static_cast<u32>(advance));
}

// Replaces the top byte of the seven words at self+0..0x18 with fixed GE command numbers. Returns the new word at +0x18.
void func_08B52730(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 field_18 = word(rt, self + 0x18u);
    const u32 field_00 = word(rt, self);
    const u32 field_04 = word(rt, self + 4u);
    const u32 field_08 = word(rt, self + 8u);
    const u32 field_0c = word(rt, self + 0xCu);
    const u32 field_10 = word(rt, self + 0x10u);
    const u32 field_14 = word(rt, self + 0x14u);
    const u32 last_command = 0x0B000000u | (field_18 & 0x00FFFFFFu);
    put(rt, self + 0x18u, last_command);
    put(rt, self, 0x54000000u | (field_00 & 0x00FFFFFFu));
    put(rt, self + 4u, 0x55000000u | (field_04 & 0x00FFFFFFu));
    put(rt, self + 8u, 0x58000000u | (field_08 & 0x00FFFFFFu));
    put(rt, self + 0xCu, 0x56000000u | (field_0c & 0x00FFFFFFu));
    put(rt, self + 0x10u, 0x57000000u | (field_10 & 0x00FFFFFFu));
    put(rt, self + 0x14u, 0x5B000000u | (field_14 & 0x00FFFFFFu));
    give(ctx, last_command);
}

// Sets up the texture described by `texture` into the display list object `list`: the image with its row size rounded up
// to 64 (times 4 for format 3, 2 otherwise), then two filter/wrap style settings (5 and 6).
void func_08B52A64(Runtime &rt, AllegrexContext &ctx) {
    const u32 texture = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B54808u, {list});
        const u32 format = word(rt, texture + 4u);
        const u32 width = (word(rt, texture + 8u) + 0x3Fu) & ~0x3Fu;
        const u32 units = format == 3u ? 4u : 2u;
        const u32 field_1c = word(rt, texture + 0x1Cu);
        const u32 field_00 = word(rt, texture);
        const u32 field_18 = word(rt, texture + 0x18u);
        call(rt, ctx, 0x08B5236Cu, {list, field_00, format, 0u, field_18, field_1c, 0u, units * width});
        call(rt, ctx, 0x08B52560u, {list, 5u, 1u});
    }
    tail_call(ctx, 0x08B52560u, {list, 6u, 1u});
}

// Patches the u16 count (self+0xC) of 8-byte entries of the table at self+4: each entry's first byte is a kind, its upper
// 24 bits an offset into the block at *self, where a command pair is written from the entry's value (list, scale, factor,
// index_base and stride are the sources the kinds use).
void func_08B53258(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 scale = argument(ctx, 2);
    const u32 factor = argument(ctx, 3);
    const u32 index_base = argument(ctx, 4);
    const u32 stride = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    if (u16_at(rt, self + 0xCu) == 0u) return;
    bool referenced = false;
    for (u32 index = 0u; index < u16_at(rt, self + 0xCu); ++index) {
        const u32 entry = word(rt, self + 4u) + index * 8u;
        const u32 base = word(rt, self);
        const u32 target = base + (word(rt, entry) >> 8);
        const u32 kind = u8_at(rt, entry);
        if (kind == 0u) {
            put_command_pair_130(rt, target, 0x10000000u, 0x01000000u, base + word(rt, entry + 4u));
        } else if (kind == 1u) {
            if (scale != 0u) {
                put_command_pair_130(rt, target, 0x10000000u, 0x0A000000u, scale + factor * word(rt, entry + 4u));
            }
        } else if (kind == 2u) {
            if (list == 0u) continue;
            if (index_base != 0u) {
                const u32 address = word(rt, index_base + word(rt, entry + 4u) * stride);
                put_command_pair_130(rt, target, 0x10000000u, 0x0A000000u, address);
            } else {
                const u32 name = word(rt, list);
                if (name == 0u) continue;
                const u32 address = call(rt, ctx, 0x08B531FCu, {name, word(rt, entry + 4u)});
                put_command_pair_130(rt, target, 0x10000000u, 0x0A000000u, address);
            }
        } else if (kind == 3u) {
            put_command_pair_130(rt, target, 0x10000000u, 0x09000000u, base + word(rt, entry + 4u));
        } else if (kind == 0x80u) {
            if (scale != 0u) {
                const u32 record = scale + word(rt, entry + 4u) * factor;
                if ((word(rt, record + 0x18u) & 2u) != 0u) {
                    put_reference_130(rt, target, 0x08CE0DB8u, true, referenced);
                } else {
                    put_reference_130(rt, target, 0x08CE0DA8u, false, referenced);
                }
            }
        } else if (kind == 0x81u) {
            if (scale != 0u) put_reference_130(rt, target, 0x08CE0DA8u, false, referenced);
        }
    }
    give(ctx, 0u);  // the failed `index < count` test
}

// Initialises `self` from `source`: replaces *self by what 0x08B53210 makes of it, copies the source into self+4, patches
// the entries with no sources (0x08B53258) and clears self+0x10.
void func_08B53528(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B53210u, {word(rt, self), source});
    put(rt, self, block);
    call(rt, ctx, 0x08C53CDCu, {source, self + 4u});
    call(rt, ctx, 0x08B53258u, {self, 0u, 0u, 0u, 0u, 0u});
    put(rt, self + 0x10u, 0u);
}

// Cleans a pool's block table (count at pool+0x10, 0x1C-byte entries): releases the blocks whose age reaches `limit`, then
// merges used blocks that touch each other, keeping them sorted by address in a table on the stack. Returns the number
// released.
void func_08B54A64(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    GuestFrame frame(ctx, 0x820u);
    u32 released = 0u;
    for (s32 index = 0; index < s32_at(rt, pool + 0x10u); ++index) {
        const u32 entry = pool + 0x10u + static_cast<u32>(index) * 0x1Cu;
        const u32 block = entry + 0xCu;
        const u32 user = word(rt, block);
        if (user != 0u) {
            const u32 stamp = word(rt, entry + 0x18u);
            if (word(rt, pool + 8u) - stamp >= limit) {
                put(rt, user + 0x10u, 0u);
                call(rt, ctx, 0x08B54940u, {pool, block, user});
                ++released;
            }
        }
    }

    // block+4 is its address, +8 its size, +0x18 the in-use flag.
    s32 kept = 0;
    for (s32 index = 0; index < s32_at(rt, pool + 0x10u); ++index) {
        u32 block = pool + 0x1Cu + static_cast<u32>(index) * 0x1Cu;
        if (word(rt, block + 0x18u) == 0u) continue;
        if (kept != 0) {
            const u32 address = word(rt, block + 4u);
            s32 upper = kept - 1;
            s32 lower = 0;
            if (upper > 0) {
                do {
                    const s32 middle = (upper + lower) / 2;
                    const u32 probe = word(rt, frame.at(static_cast<u32>(middle) * 4u));
                    if (word(rt, probe + 4u) < address) lower = middle + 1;
                    else upper = middle;
                } while (lower < upper);
            }
            const u32 nearest = word(rt, frame.at(static_cast<u32>(lower) * 4u));
            const s32 position = lower + (word(rt, nearest + 4u) < address ? 1 : 0);
            if (position > 0) {
                const u32 before = word(rt, frame.at(static_cast<u32>(position - 1) * 4u));
                const u32 before_size = word(rt, before + 8u);
                if (address == word(rt, before + 4u) + before_size) {
                    put(rt, before + 8u, before_size + word(rt, block + 8u));
                    call(rt, ctx, 0x08B548E4u, {pool, block});
                    call(rt, ctx, 0x08B54858u, {pool, block});
                    continue;
                }
            }
            if (position < kept) {
                u32 slot = frame.at(static_cast<u32>(position) * 4u);
                const u32 after = word(rt, slot);
                const u32 size = word(rt, block + 8u);
                if (address + size == word(rt, after + 4u)) {
                    const u32 after_size = word(rt, after + 8u);
                    put(rt, after + 4u, address);
                    put(rt, after + 8u, after_size + size);
                    call(rt, ctx, 0x08B548E4u, {pool, block});
                    call(rt, ctx, 0x08B54858u, {pool, block});
                    continue;
                }
                // Move the pointers from `position` up by one place; the last one is appended below.
                for (s32 moved = 0; moved != kept - position; ++moved, slot += 4u) {
                    const u32 displaced = word(rt, slot);
                    put(rt, slot, block);
                    block = displaced;
                }
            }
        }
        put(rt, frame.at(static_cast<u32>(kept) * 4u), block);
        ++kept;
    }
    give(ctx, released);
}

// Packs four pairs of 16-bit arguments (low, high) into words, asks 0x08B59118 for command 0xBFD on the graphics state and
// passes the four words to 0x08B552EC.
void func_08B55378(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = (argument(ctx, 0) & 0xFFFFu) | (argument(ctx, 1) << 16);
    const u32 second = (argument(ctx, 2) & 0xFFFFu) | (argument(ctx, 3) << 16);
    const u32 third = (argument(ctx, 4) & 0xFFFFu) | (argument(ctx, 5) << 16);
    const u32 fourth = (argument(ctx, 6) & 0xFFFFu) | (argument(ctx, 7) << 16);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B59118u, {0x08D6CE00u, 0xBFDu});
    }
    tail_call(ctx, 0x08B552ECu, {0x08D6CE00u, first, second, third, fourth});
}

// Appends the two GE commands for a color (argument 0) to the display list and updates the graphics state for drawing with
// `mode` (argument 1) and `count` items (argument 2). Returns the number of groups (8 per group for mode 3, else 16).
void func_08B55860(Runtime &rt, AllegrexContext &ctx) {
    const u32 color = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 state = 0x08D6CE00u;
    const u32 group_size = mode == 3u ? 8u : 0x10u;
    const u32 group_shift = mode == 3u ? 3u : 4u;
    const u32 flags_27c = word(rt, state + 0x27Cu);
    const u32 flags_278 = word(rt, state + 0x278u);
    const u32 list = word(rt, state + 0x5Cu);
    const u32 field_25c = word(rt, state + 0x25Cu);
    const u32 flags_6c = word(rt, state + 0x6Cu);
    const u32 groups = static_cast<u32>(signed_of(count + group_size - 1u) >> group_shift) & 0x3Fu;
    put8(rt, state + 0x258u, groups);
    put(rt, state + 0x25Cu, with_bit_field(field_25c, mode, 0u, 2u));
    put(rt, state + 0x27Cu, flags_27c | 0x30u);
    put(rt, state + 0x278u, flags_278 | 0x30u);
    put(rt, state + 0x6Cu, flags_6c | 0x80u);
    put(rt, list, 0xB0000000u | (color & 0x00FFFFFFu));
    put(rt, list + 4u, 0xB1000000u | ((color >> 24) << 16));
    put(rt, state + 0x5Cu, list + 8u);
    give(ctx, groups);
}

// Unless `mode` is 2 or `kind` is past 4, appends the GE commands of that kind carrying `value` (low 24 bits, and for some
// kinds its top byte) to the display list.
void func_08B5730C(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    if (mode == 2u) {
        give(ctx, 2u);
        return;
    }
    if (kind >= 5u) {
        give(ctx, 0u);
        return;
    }
    const u32 list_pointer = 0x08D6CE00u + 0x5Cu;
    const u32 list = word(rt, list_pointer);
    const u32 low = value & 0x00FFFFFFu;
    const u32 high = value >> 24;
    u32 command = 0u;
    switch (kind) {
    case 0u:
    case 3u:
    case 4u:
        command = (kind == 0u ? 0x55000000u : kind == 3u ? 0x54000000u : 0x57000000u) | low;
        put(rt, list, command);
        put(rt, list_pointer, list + 4u);
        break;
    case 1u:
        command = 0x56000000u | low;
        put(rt, list, command);
        put(rt, list + 4u, 0x58000000u | high);
        put(rt, list_pointer, list + 8u);
        break;
    default:
        command = 0x55000000u | low;
        put(rt, list, command);
        put(rt, list + 4u, 0x56000000u | low);
        put(rt, list + 8u, 0x58000000u | high);
        put(rt, list_pointer, list + 12u);
        break;
    }
    give(ctx, command);
}

// Writes to the display list at self+0x5C the commands of the four 0x28-byte light slots at self+0x190 that are enabled
// (+0x32) and changed (+0x33, cleared): position words, color words when +0x30 is set, and a type word.
void func_08B5985C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 list = word(rt, self + 0x5Cu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 slot = self + 0x190u + index * 0x28u;
        if (u8_at(rt, slot + 0x32u) == 0u || u8_at(rt, slot + 0x33u) == 0u) continue;
        const u32 command_step = index * 0x03000000u;
        const u32 value_18 = word(rt, slot + 0x18u);
        const u32 value_1c = word(rt, slot + 0x1Cu);
        const u32 value_20 = word(rt, slot + 0x20u);
        put8(rt, slot + 0x33u, 0u);
        put(rt, list, (0x63000000u + command_step) | (value_18 >> 8));
        put(rt, list + 4u, (0x64000000u + command_step) | (value_1c >> 8));
        put(rt, list + 8u, (0x65000000u + command_step) | (value_20 >> 8));
        u32 mode = 0u;
        u32 next = list + 0xCu;
        if (u8_at(rt, slot + 0x30u) != 0u) {
            const u32 value_24 = word(rt, slot + 0x24u);
            const u32 value_28 = word(rt, slot + 0x28u);
            const u32 value_2c = word(rt, slot + 0x2Cu);
            put(rt, list + 0xCu, (0x6F000000u + command_step) | (value_24 >> 8));
            put(rt, list + 0x10u, (0x70000000u + command_step) | (value_28 >> 8));
            put(rt, list + 0x14u, (0x71000000u + command_step) | (value_2c >> 8));
            next = list + 0x18u;
            mode = u8_at(rt, slot + 0x31u) == 0u ? 1u : 2u;
        }
        put(rt, next, with_bit_field(with_bit_field(0x5F000000u + index * 0x01000000u, mode, 8u, 2u), 1u, 0u, 2u));
        list = next + 4u;
    }
    put(rt, self + 0x5Cu, list);
    give(ctx, 4u);  // the loop's end value
}

// Pushes entry `index` to the front of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
void func_08B59B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 entries = argument(ctx, 0);
    const u32 ends = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 head = u8_at(rt, ends);
    if (head == 0xFFu) put8(rt, ends + 1u, index);
    else put8(rt, entries + head * 16u + 2u, index);
    const u32 entry = entries + index * 16u;
    put8(rt, entry + 3u, head);
    put8(rt, entry, value);
    put8(rt, entry + 2u, 0xFFu);
    put8(rt, ends, index);
    give(ctx, entry);
}

// Appends entry `index` to the back of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
void func_08B59B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 entries = argument(ctx, 0);
    const u32 ends = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 tail = u8_at(rt, ends + 1u);
    if (tail == 0xFFu) put8(rt, ends, index);
    else put8(rt, entries + tail * 16u + 3u, index);
    const u32 entry = entries + index * 16u;
    put8(rt, entry + 3u, 0xFFu);
    put8(rt, entry, value);
    put8(rt, entry + 2u, tail);
    put8(rt, ends + 1u, index);
    give(ctx, entry);
}

} // namespace st_08B5240C
} // namespace gt::game

GT_DECOMP(0x08B5240Cu, gt::game::st_08B5240C::func_08B5240C, gt::ReturnKind::Word);
GT_DECOMP(0x08B52730u, gt::game::st_08B5240C::func_08B52730, gt::ReturnKind::Word);
GT_DECOMP(0x08B52A64u, gt::game::st_08B5240C::func_08B52A64, gt::ReturnKind::Word);
GT_DECOMP(0x08B53258u, gt::game::st_08B5240C::func_08B53258, gt::ReturnKind::Void);
GT_DECOMP(0x08B53528u, gt::game::st_08B5240C::func_08B53528, gt::ReturnKind::Word);
GT_DECOMP(0x08B54A64u, gt::game::st_08B5240C::func_08B54A64, gt::ReturnKind::Word);
GT_DECOMP(0x08B55378u, gt::game::st_08B5240C::func_08B55378, gt::ReturnKind::Word);
GT_DECOMP(0x08B55860u, gt::game::st_08B5240C::func_08B55860, gt::ReturnKind::Word);
GT_DECOMP(0x08B5730Cu, gt::game::st_08B5240C::func_08B5730C, gt::ReturnKind::Word);
GT_DECOMP(0x08B5985Cu, gt::game::st_08B5240C::func_08B5985C, gt::ReturnKind::Word);
GT_DECOMP(0x08B59B38u, gt::game::st_08B5240C::func_08B59B38, gt::ReturnKind::Word);
GT_DECOMP(0x08B59B7Cu, gt::game::st_08B5240C::func_08B59B7C, gt::ReturnKind::Word);
