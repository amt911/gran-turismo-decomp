// Structured rewrites of functions from 08B5240C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/commands.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5240C {

using namespace gt::game::structured;

namespace {

// A GE command pair whose address is split over two words: bits 24-31 go into bits 16-23 of the first, the low 24 bits into
// the second. The second word is stored first.
static void put_command_pair_130(Runtime &rt, u32 target, render::Command which, u32 address) {
    put(rt, target + 4u, render::command(which, address));
    put(rt, target, render::base_of(address));
}

// Emits the pair that refers to `address` unless the last one emitted was already of this state; then two zero words.
static void put_reference_130(Runtime &rt, u32 target, u32 address, bool state, bool &current) {
    if (current == state) {
        put(rt, target + 4u, 0u);
        put(rt, target, 0u);
    } else {
        put_command_pair_130(rt, target, render::Command::Call, address);
        current = state;
    }
}

} // namespace

} // namespace st_08B5240C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using render::Command;
using namespace st_08B5240C;

// Writes into the display list at *self the address `value` (when not zero; also kept at self+0x44), then one command pair
// per buffer of self (1 to 8) pointing at consecutive parts of `cursor`, each sized from the format kind at self+0x24.
GT_FUNCTION(0x08B5240Cu, func_08B5240C, Void, (Game &game, Ptr<Object_08AF6D2C_1> self, u32 cursor, u32 value)) {
    GT_FRAME(0x20u);
    u32 list = self->f0;
    if (list == 0u) return;
    put(game, self + 0x44u, value);
    if (value != 0u) {
        const u32 first = word(game, list);
        const u32 second = word(game, list + 4u);
        put(game, list, (first & 0xFF000000u) | (value & 0x00FFFFFFu));
        put(game, list + 4u, (second & 0xFF000000u) | ((value & 0xFF000000u) >> 8));
        list += 8u;
    }
    const u32 kind = self->f18.fC & 0xFu;
    const u32 factor = func_08B52320(game, kind);
    const u32 entries = (self->f18.fA & 7u) + 1u;
    const s32 minimum_scale = kind - 8u < 3u ? 4 : 1;
    u32 group = self + 0x40u;
    s32 advance = 0;
    for (u32 index = 0u; index < entries; ++index) {
        put(game, group + 8u, cursor);
        const u32 first = word(game, list);
        const u32 second = word(game, list + 4u);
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
GT_FUNCTION(0x08B52730u, func_08B52730, Void, (Game &game, Ptr<Object_08B52730> self)) {
    const u32 field_18 = self->f18;
    const u32 field_00 = self->f0;
    const u32 field_04 = self->f4;
    const u32 field_08 = self->f8;
    const u32 field_0c = self->fC;
    const u32 field_10 = self->f10;
    const u32 field_14 = self->f14;
    const u32 last_command = render::command(Command::Return, field_18);
    self->f18 = last_command;
    self->f0 = render::command(Command::MaterialEmitted, field_00);
    self->f4 = render::command(Command::MaterialAmbient, field_04);
    self->f8 = render::command(Command::MaterialAlpha, field_08);
    self->fC = render::command(Command::MaterialDiffuse, field_0c);
    self->f10 = render::command(Command::MaterialSpecular, field_10);
    self->f14 = render::command(Command::MaterialShine, field_14);
}

// Sets up the texture described by `texture` into the display list object `list`: the image with its row size rounded up
// to 64 (times 4 for format 3, 2 otherwise), then two filter/wrap style settings (5 and 6).
GT_FUNCTION(0x08B52A64u, func_08B52A64, Void, (Game &game, Ptr<Object_08B52A64> texture, Ptr<Object_08AFA3F0> list)) {
    {
        GT_FRAME(0x10u);
        func_08B54808(game, pointer_cast<Object_08AF6D2C_1>(list));
        const u32 format = texture->f4;
        const u32 width = (texture->f8 + 0x3Fu) & ~0x3Fu;
        const u32 units = format == 3u ? 4u : 2u;
        const u32 field_1c = texture->f1C;
        const u32 field_00 = texture->f0;
        const u32 field_18 = texture->f18;
        func_08B5236C(game, pointer_cast<Object_08B52308>(list), field_00, format, 0u, field_18, field_1c, 0u, units * width);
        func_08B52560(game, pointer_cast<Object_08AF6D2C_1>(list), 5u, 1u);
    }
    func_08B52560(game, pointer_cast<Object_08AF6D2C_1>(list), 6u, 1u);
}

// Patches the u16 count (self+0xC) of 8-byte entries of the table at self+4: each entry's first byte is a kind, its upper
// 24 bits an offset into the block at *self, where a command pair is written from the entry's value (list, scale, factor,
// index_base and stride are the sources the kinds use).
GT_FUNCTION(0x08B53258u, func_08B53258, Void, (Game &game, Ptr<Object_08B53258> self, Ptr<Object_08B531B4> list, Ptr<Object_08B52730> scale, u32 factor, Ptr<Object_08AF6D2C_1> index_base, u32 stride)) {
    GT_FRAME(0x40u);
    if (self->fC == 0u) return;
    bool referenced = false;
    for (u32 index = 0u; index < u32(self->fC); ++index) {
        const Ptr<Object_08B53258_entry> entry = self->f4.f0 + index * 8u;
        const u32 base = self->f0;
        const u32 target = base + (entry->f0 >> 8);
        const u32 kind = u8_at(game, entry);
        if (kind == 0u) {
            put_command_pair_130(game, target, Command::Vertices, base + entry->f4);
        } else if (kind == 1u) {
            if (scale != 0u) {
                put_command_pair_130(game, target, Command::Call, scale + factor * entry->f4);
            }
        } else if (kind == 2u) {
            if (list == 0u) continue;
            if (index_base != 0u) {
                const u32 address = word(game, index_base + entry->f4 * stride);
                put_command_pair_130(game, target, Command::Call, address);
            } else {
                const Ptr<Object_08B5314C> name = list->f0;
                if (name == 0u) continue;
                const u32 address = func_08B531FC(game, name, entry->f4);
                put_command_pair_130(game, target, Command::Call, address);
            }
        } else if (kind == 3u) {
            put_command_pair_130(game, target, Command::JumpIfHidden, base + entry->f4);
        } else if (kind == 0x80u) {
            if (scale != 0u) {
                const Ptr<Object_08B53258_record> record = scale + entry->f4 * factor;
                if ((record->f18 & 2u) != 0u) {
                    put_reference_130(game, target, &g_08CE0DB8, true, referenced);
                } else {
                    put_reference_130(game, target, &g_08CE0DA8, false, referenced);
                }
            }
        } else if (kind == 0x81u) {
            if (scale != 0u) put_reference_130(game, target, &g_08CE0DA8, false, referenced);
        }
    }
      // the failed `index < count` test
}

// Initialises `self` from `source`: replaces *self by what 0x08B53210 makes of it, copies the source into self+4, patches
// the entries with no sources (0x08B53258) and clears self+0x10.
GT_FUNCTION(0x08B53528u, func_08B53528, Void, (Game &game, Ptr<Object_08B53258> self, u32 source, u32 a2, u32 a3, u32 a4)) {
    GT_FRAME(0x10u);
    const u32 block = func_08B53210(game, self->f0, source, a2, a3, a4);
    self->f0 = block;
    func_08C53CDC(game, source, address_of(self->f4));
    func_08B53258(game, self, 0u, 0u, 0u, 0u, 0u);
    self->f10 = 0u;
}

// Cleans a pool's block table (count at pool+0x10, 0x1C-byte entries): releases the blocks whose age reaches `limit`, then
// merges used blocks that touch each other, keeping them sorted by address in a table on the stack. Returns the number
// released.
GT_FUNCTION(0x08B54A64u, func_08B54A64, Void, (Game &game, Ptr<Object_08B54810> pool, u32 limit)) {
    GT_FRAME(0x820u);
    u32 released = 0u;
    for (s32 index = 0; index < signed_of(pool->f10.f0); ++index) {
        const Ptr<Object_08B54A64_entry> entry = pool + 0x10u + static_cast<u32>(index) * 0x1Cu;
        const Ptr<Object_08B54858_1> block = address_of(entry->fC);
        const Ptr<Object_08B53258> user = block->f0;
        if (user != 0u) {
            const u32 stamp = entry->fC.fC;
            if (pool->f8 - stamp >= limit) {
                user->f10 = 0u;
                func_08B54940(game, pool, block);
                ++released;
            }
        }
    }

    // block+4 is its address, +8 its size, +0x18 the in-use flag.
    s32 kept = 0;
    for (s32 index = 0; index < signed_of(pool->f10.f0); ++index) {
        Ptr<Object_08B54858_1> block = pool + 0x1Cu + static_cast<u32>(index) * 0x1Cu;
        if (block->f18 == 0u) continue;
        if (kept != 0) {
            const u32 address = block->f4;
            s32 upper = kept - 1;
            s32 lower = 0;
            if (upper > 0) {
                do {
                    const s32 middle = (upper + lower) / 2;
                    const Ptr<Object_08B54A64_probe> probe = word(game, frame.at(static_cast<u32>(middle) * 4u));
                    if (probe->f4 < address) lower = middle + 1;
                    else upper = middle;
                } while (lower < upper);
            }
            const Ptr<Object_08B54A64_nearest> nearest = word(game, frame.at(static_cast<u32>(lower) * 4u));
            const s32 position = lower + (nearest->f4 < address ? 1 : 0);
            if (position > 0) {
                const Ptr<Object_08B54A64_before> before = word(game, frame.at(static_cast<u32>(position - 1) * 4u));
                const u32 before_size = before->f8;
                if (address == before->f4 + before_size) {
                    before->f8 = before_size + block->f8;
                    func_08B548E4(game, pool, block);
                    func_08B54858(game, pool, block);
                    continue;
                }
            }
            if (position < kept) {
                u32 slot = frame.at(static_cast<u32>(position) * 4u);
                const Ptr<Object_08B54A64_after> after = word(game, slot);
                const u32 size = block->f8;
                if (address + size == after->f4) {
                    const u32 after_size = after->f8;
                    after->f4 = address;
                    after->f8 = after_size + size;
                    func_08B548E4(game, pool, block);
                    func_08B54858(game, pool, block);
                    continue;
                }
                // Move the pointers from `position` up by one place; the last one is appended below.
                for (s32 moved = 0; moved != kept - position; ++moved, slot += 4u) {
                    const Ptr<Object_08B54858_1> displaced = word(game, slot);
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
        GT_FRAME(0x20u);
        func_08B59118(game, pointer_cast<Object_08B552EC>(&g_08D6CE00), 0xBFDu);
    }
    func_08B552EC(game, pointer_cast<Object_08B552EC>(&g_08D6CE00), first, second, third, fourth);
}

// Appends the two GE commands for a color (argument 0) to the display list and updates the graphics state for drawing with
// `mode` (argument 1) and `count` items (argument 2). Returns the number of groups (8 per group for mode 3, else 16).
GT_FUNCTION(0x08B55860u, func_08B55860, Void, (Game &game, u32 color, u32 mode, u32 count)) {
    const Ptr<Object_08B55860_state> state = pointer_cast<Object_08B55860_state>(&g_08D6CE00);
    const u32 group_size = mode == 3u ? 8u : 0x10u;
    const u32 group_shift = mode == 3u ? 3u : 4u;
    const u32 flags_27c = state->f27C;
    const u32 flags_278 = state->f278;
    const Ptr<Object_08B55860_list> list = state->f5C;
    const u32 field_25c = state->f25C;
    const u32 flags_6c = state->f6C;
    const u32 groups = static_cast<u32>(signed_of(count + group_size - 1u) >> group_shift) & 0x3Fu;
    state->f258 = groups;
    state->f25C = with_bit_field(field_25c, mode, 0u, 2u);
    state->f27C = flags_27c | 0x30u;
    state->f278 = flags_278 | 0x30u;
    state->f6C = flags_6c | 0x80u;
    list->f0 = render::command(Command::Palette, color);
    list->f4 = render::command(Command::PaletteTop, (color >> 24) << 16);
    state->f5C = list + 8u;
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
    const Ptr<Object_08B5730C_list_pointer> list_pointer = pointer_cast<Object_08B5730C_list_pointer>(&g_08D6CE5C);
    const Ptr<Object_08B5730C_list> list = list_pointer->f0;
    u32 command = 0u;
    switch (kind) {
    case 0u:
    case 3u:
    case 4u:
        command = render::command(kind == 0u ? Command::MaterialAmbient : kind == 3u ? Command::MaterialEmitted : Command::MaterialSpecular, value);
        list->f0 = command;
        list_pointer->f0 = list + 4u;
        break;
    case 1u:
        command = render::command(Command::MaterialDiffuse, value);
        list->f0 = command;
        list->f4 = render::command(Command::MaterialAlpha, value >> 24);
        list_pointer->f0 = list + 8u;
        break;
    default:
        command = render::command(Command::MaterialAmbient, value);
        list->f0 = command;
        list->f4 = render::command(Command::MaterialDiffuse, value);
        list->f8 = render::command(Command::MaterialAlpha, value >> 24);
        list_pointer->f0 = list + 12u;
        break;
    }
}

// Writes to the display list at self+0x5C the commands of the four 0x28-byte light slots at self+0x190 that are enabled
// (+0x32) and changed (+0x33, cleared): position words, color words when +0x30 is set, and a type word.
GT_FUNCTION(0x08B5985Cu, func_08B5985C, Word, (Game &game, Ptr<Object_08B5985C> self)) {
    Ptr<Object_08B5985C_list> list = self->f5C;
    for (u32 index = 0u; index < 4u; ++index) {
        if (self->f1A8[index].f1A == 0u || self->f1A8[index].f1B == 0u) continue;
        const u32 number = index * 3u;  // three commands for each light
        const u32 value_18 = self->f1A8[index].f0;
        const u32 value_1c = self->f1A8[index].f4;
        const u32 value_20 = self->f1A8[index].f8;
        self->f1A8[index].f1B = 0u;
        list->f0 = render::command(Command::LightPosition0X + number, value_18 >> 8);
        list->f4 = render::command(Command::LightPosition0Y + number, value_1c >> 8);
        list->f8 = render::command(Command::LightPosition0Z + number, value_20 >> 8);
        u32 mode = 0u;
        Ptr<Object_08B5985C_next> next = address_of(list->fC);
        if (self->f1A8[index].f18 != 0u) {
            const u32 value_24 = self->f1A8[index].fC;
            const u32 value_28 = self->f1A8[index].f10;
            const u32 value_2c = self->f1A8[index].f14;
            list->fC.f0 = render::command(Command::LightDirection0X + number, value_24 >> 8);
            put(game, list + 0x10u, render::command(Command::LightDirection0Y + number, value_28 >> 8));
            put(game, list + 0x14u, render::command(Command::LightDirection0Z + number, value_2c >> 8));
            next = address_of(list->f18);
            mode = self->f1A8[index].f19 == 0u ? 1u : 2u;
        }
        next->f0 = render::command(Command::LightType0 + index, mode << 8u | 1u);
        list = next + 4u;
    }
    self->f5C = list;
    return 4u;  // the loop's end value
}

// Pushes entry `index` to the front of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
GT_FUNCTION(0x08B59B38u, func_08B59B38, Void, (Game &game, Ptr<Object_08B59B38> entries, Ptr<Object_08B59B38_1> ends, u32 value, u32 index)) {
    const u32 head = ends->f0;
    if (head == 0xFFu) ends->f1 = index;
    else entries->f0[head].f2 = index;
    const Ptr<Object_08B59B38_1> entry = address_of(entries->f0[index]);
    entry->f3[0u] = head;
    entry->f0 = value;
    entry->f2 = 0xFFu;
    ends->f0 = index;
}

// Appends entry `index` to the back of the doubly linked list `ends` (byte 0 head, byte 1 tail, 0xFF none) of 16-byte
// entries (+0 value, +2 previous, +3 next). Returns the entry.
GT_FUNCTION(0x08B59B7Cu, func_08B59B7C, Void, (Game &game, Ptr<Object_08B59B38> entries, Ptr<Object_08B59B38_1> ends, u32 value, u32 index)) {
    const u32 tail = ends->f1;
    if (tail == 0xFFu) ends->f0 = index;
    else entries->f0[tail].f3[0u] = index;
    const Ptr<Object_08B59B38_1> entry = address_of(entries->f0[index]);
    entry->f3[0u] = 0xFFu;
    entry->f0 = value;
    entry->f2 = tail;
    ends->f1 = index;
}

} // namespace gt::game
