// Meshes: lists that come made from the disc, with the addresses that have to be put into them before they are drawn.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/output.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

void emit_color_words(u32 low24_source, u32 high8_source) {
    render::write(render::command(render::Command::AmbientColour, low24_source), render::command(render::Command::AmbientAlpha, high8_source & 0xFFu));
}

void write_record_state(Game &game, u32 self) {
    GT_FRAME(0x10u);
    PspLists_send_pending(game);
    const u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x16u))))) & 0xFFFFu;
    const bool colored = (flags & 0x14u) != 0u;
    if (colored) {
        const u32 color = word(game, (flags & 0x10u) != 0u ? (&g_mesh_ambient).address : (&g_mesh_ambient_low_color).address);
        emit_color_words(color, color >> 24);
    }
    if (static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x16u)))))) >= 0) {
        const u32 found = get_cached_list_address(game, &g_mesh_copy_pool, self);
        append_call_command(game, found);
    } else {
        append_call_command(game, word(game, self));
    }
    if (colored) {
        const u32 colour = render_state->ambient_colour;
        render::write(render::command(render::Command::AmbientColour, colour), render::command(render::Command::AmbientAlpha, u32(render_state->ambient_alpha)));
    }
    u32 bits = word(game, self + 0x1Cu);
    if ((bits & 0xFu) != 0u) {
        for (const u32 bit : {1u, 2u, 4u, 8u}) {
            if ((bits & bit) == 0u) continue;
            mark_light_changed(game, 0x64u + (bit == 1u ? 1u : bit == 2u ? 2u : bit == 4u ? 3u : 4u));
            bits = word(game, self + 0x1Cu);
        }
    }
    const u32 enabled = word(game, self + 0x18u) & 0x1Eu;
    if (enabled != 0u) add_forced_switches(game, enabled);
    PspLists_leave_switches(game, 0x1DC0u);
}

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

// PspLists_start_mesh_copies(a0, a1, a2): a tail call of func_08B54F24(0x08D695C8, a0, a1, a2); v0 / v1 stay a0 / a1.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x08B52D70u, PspLists_start_mesh_copies, Void, (Game &game, u32 start, u32 bytes, u32 unused)) {
    func_08B54F24(game, &g_mesh_copy_pool, start, bytes);
}

// PspLists_age_mesh_copies(x): release_stale_and_advance_age(0x08D695C8, x).
GT_FUNCTION(0x08B52D90u, PspLists_age_mesh_copies, Word, (Game &game, u32 unused)) {
    return release_stale_and_advance_age(game, &g_mesh_copy_pool);
}

// PspLists_unlock with other constants:
GT_FUNCTION(0x08B52DA0u, func_08B52DA0, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return initialize_block_pool(game, &g_mesh_copy_pool, 0x200u);
}

GT_FUNCTION(0x08B52DB0u, func_08B52DB0, Word, (Game &game)) {
    return g_08D695BC;
}

GT_FUNCTION(0x08B52DBCu, func_08B52DBC, Word, (Game &game)) {
    return g_08D695C0;
}

// Clears two globals.
GT_FUNCTION(0x08B52DC8u, func_08B52DC8, Void, (Game &game)) {
    g_08D695BC = 0u;
    g_08D695C0 = 0u;
}

// static_init rows
GT_FUNCTION(0x08B52DDCu, PspLists_set_mesh_ambient, Word, (Game &game, float red, float green, float blue, float alpha)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = pack_colour_from_floats(game, red, green, blue, alpha); result = answer;
    g_mesh_ambient = answer;
    return result;
}

// PspLists_set_mesh_ambient_low(f15): f15 * the float at 0x08CB6184 goes to pack_colour_from_floats; its result is stored at 0x08CE0DC8. v0 = that result.
GT_FUNCTION(0x08B52E00u, PspLists_set_mesh_ambient_low, Void, (Game &game, float red, float green, float blue, float alpha)) {
    float alpha_scale = 0.0f;
    GT_FRAME(0x10u);
    alpha_scale = g_mesh_ambient_low_alpha_scale;
    const float scaled_alpha = hot::psp_mul(alpha, alpha_scale);
    const u32 result = pack_colour_from_floats(game, red, green, blue, scaled_alpha);
    g_mesh_ambient_low_color = result;
}

// The four bytes of a packed word, each as a fraction of a constant, into the non-null outputs.
GT_FUNCTION(0x08B52E2Cu, get_color_components, Void, (Game &game, Ptr<float> first, Ptr<float> second, Ptr<float> third, Ptr<float> fourth)) {
    if (first != 0u) {
        const u32 byte = g_mesh_ambient_low_color & 0xFFu;
        *first = static_cast<float>(byte) / g_color_component_divisor;
    }
    if (second != 0u) {
        const u32 byte = (g_mesh_ambient_low_color >> 8) & 0xFFu;
        *second = static_cast<float>(byte) / g_color_component_divisor;
    }
    if (third != 0u) {
        const u32 byte = g_color_components & 0xFFu;
        *third = static_cast<float>(byte) / g_color_component_divisor;
    }
    if (fourth != 0u) {
        const u32 byte = g_color_component_byte & 0xFFu;
        *fourth = static_cast<float>(byte) / g_color_component_divisor;
    }
}

// 0x08B52F58 (a0 = the object, a1 = a delta; v0 as described): the table of eight words at 0x08C955E4 is copied to the frame, then the command words at
// object[+0x10] + delta (opcode = the top byte, ended by opcode 0xB) are scanned: opcodes 0xA0-0xA7 or in the frame word (opcode - 0xA0) their low 24 bits, 0xA8-0xAF
// or the bits 16-23 shifted up by 8 into the word (opcode - 0xA8), 0xB0 / 0xB1 collect the low 24 bits / the bits 16-23 shifted up in an accumulator. Every frame
// word then gets the delta added. With a stream that starts with the end opcode v0 = 0xB and nothing more happens. Otherwise the command words are
// rewritten in a second pass: opcodes 0xA0-0xA7 keep their top byte and take the low 24 bits of the frame word, 0xA8-0xAF keep all but the bits 16-23 and
// take the frame word's bits 8-15 moved to 16-23 (as the original masks them), 0xB0 takes the low 24 bits of (accumulator + delta), 0xB1 the same sum
// shifted into the bits 16-23; other opcodes are left alone. v0 is the last word computed (stored, or for opcodes the pass ignores the 0xB1 candidate).
GT_FUNCTION(0x08B52F58u, relocate_command_addresses, Void, (Game &game, Ptr<Object_08B52F58> object, u32 delta)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0; i < 8u; ++i) put(game, frame.at(4u * i), word(game, data_command_addresses + 4u * i));
    const Ptr<u32> stream = object->f10 + delta;
    const u32 first_opcode = *stream >> 24;
    u32 accumulator = 0u;
    if (first_opcode != 0xBu) {
        for (Ptr<u32> cursor = stream;; ++cursor) {
            const u32 command = *cursor;
            const u32 opcode = command >> 24;
            if (opcode == 0xBu) break;
            if (opcode - 0xA0u < 8u) {
                const u32 slot = frame.at(4u * (opcode - 0xA0u));
                put(game, slot, word(game, slot) | with_bit_field(command, 0u, 24u, 8u));
            } else if (opcode - 0xA8u < 8u) {
                const u32 slot = frame.at(4u * (opcode - 0xA8u));
                put(game, slot, word(game, slot) | ((command & 0x00FF0000u) << 8));
            } else if (opcode == 0xB0u) {
                accumulator |= with_bit_field(command, 0u, 24u, 8u);
            } else if (opcode == 0xB1u) {
                accumulator |= (command & 0x00FF0000u) << 8;
            }
        }
    }
    for (u32 i = 0; i < 8u; ++i) put(game, frame.at(4u * i), word(game, frame.at(4u * i)) + delta);
    if (first_opcode == 0xBu) return;
    const u32 sum = accumulator + delta;
    const u32 sum_low = with_bit_field(sum, 0u, 24u, 8u);
    const u32 sum_high = (sum >> 8) & 0x00FF0000u;
    for (Ptr<u32> cursor = stream;; ++cursor) {
        const u32 command = *cursor;
        const u32 opcode = command >> 24;
        if (opcode == 0xBu) break;
        u32 result;
        bool store = true;
        if (opcode - 0xA0u < 8u) {
            result = with_bit_field(command, 0u, 0u, 24u) | with_bit_field(word(game, frame.at(4u * (opcode - 0xA0u))), 0u, 24u, 8u);
        } else if (opcode - 0xA8u < 8u) {
            result = with_bit_field(command, 0u, 16u, 8u) | ((word(game, frame.at(4u * (opcode - 0xA8u))) >> 8) & 0x00FF0000u);
        } else if (opcode == 0xB0u) {
            result = with_bit_field(command, 0u, 0u, 24u) | sum_low;
        } else {
            result = with_bit_field(command, 0u, 16u, 8u) | sum_high;
            store = opcode == 0xB1u;
        }
        if (store) *cursor = result;
    }
}

// 0x08B5314C (a0 = an object with a 16-bit count at +4): walks the count entries from a0 + 0x20, 0x20 bytes apart, calling 0x08B52F58 on each
// with a1 = a0 - *(a0 + 0x1C), and finally stores a0 at a0 + 0x1C; v0 = the count when the walk is skipped and 0 after it.
GT_FUNCTION(0x08B5314Cu, relocate_entries, Void, (Game &game, Ptr<Object_08B5314C> object)) {
    const u32 count = object->count;
    Frame frame(game, 0x10u);
    if (static_cast<s32>(count) > 0) {
        Ptr<Object_08B52F58> entry = address_of(object->entry);
        s32 done = 0;
        u32 more = 1u;
        while (more != 0u) {
            relocate_command_addresses(game, entry, object - object->base);
            ++done;
            ++entry;
            more = done < static_cast<s32>(object->count) ? 1u : 0u;
        }
    }
    object->base = object;
}

// self (a0), distance: runs 0x08C53CC4(distance, self); if the word at self is non-null tail-calls 0x08B5314C with it, else returns 0.
GT_FUNCTION(0x08B531B4u, relocate_textures_by_distance, Void, (Game &game, Ptr<Object_08B531B4> self, u32 distance)) {
    Ptr<Object_08B5314C> head = 0u;
    {
        GT_FRAME(0x10u);
        func_08C53CC4(game, distance, self);
        head = self->head;
    }
    if (head != 0u) relocate_entries(game, head);
}

// Address of the data of entry `index` (32-byte entries): the offset at entry+0x30 added to the base (a0 = base, a1 = index).
GT_FUNCTION(0x08B531FCu, func_08B531FC, Word, (Game &game, Ptr<Object_08B5314C> base, u32 index)) {
    return word(game, base + index * 32u + 0x30u) + base;
}

// Returns x plus one of the two offsets, chosen by comparing x with limit and cap; 0 when x is 0.
GT_FUNCTION(0x08B53210u, add_selected_offset, Word, (Game &game, u32 x, u32 first, u32 second, u32 limit, u32 cap)) {
    if (x == 0u) return 0u;
    if (cap != 0u) {
        if (limit < cap) return (x < cap ? first : second) + x;
        return (x < limit ? second : first) + x;
    }
    if (second == 0u) return x + first;
    return (x < limit ? second : first) + x;
}

// Patches the u16 count (self+0xC) of 8-byte entries of the table at self+4: each entry's first byte is a kind, its upper
// 24 bits an offset into the block at *self, where a command pair is written from the entry's value (list, scale, factor,
// index_base and stride are the sources the kinds use).
GT_FUNCTION(0x08B53258u, patch_command_list, Void, (Game &game, Ptr<Object_08B53258> self, Ptr<Object_08B531B4> list, Ptr<Object_08B52730> scale, u32 factor,
            Ptr<Object_08AF6D2C_1> index_base, u32 stride)) {
    GT_FRAME(0x40u);
    if (self->entry_count == 0u) return;
    bool referenced = false;
    for (u32 index = 0u; index < u32(self->entry_count); ++index) {
        const Ptr<Object_08B53258_entry> entry = self->f4.f0 + index * 8u;
        const u32 base = self->command_block;
        const u32 target = base + (entry->command_address >> 8);
        const u32 kind = u8_at(game, entry);
        if (kind == 0u) {
            put_command_pair_130(game, target, Command::Vertices, base + entry->target_address);
        } else if (kind == 1u) {
            if (scale != 0u) {
                put_command_pair_130(game, target, Command::Call, scale + factor * entry->target_address);
            }
        } else if (kind == 2u) {
            if (list == 0u) continue;
            if (index_base != 0u) {
                const u32 address = word(game, index_base + entry->target_address * stride);
                put_command_pair_130(game, target, Command::Call, address);
            } else {
                const Ptr<Object_08B5314C> name = list->head;
                if (name == 0u) continue;
                const u32 address = func_08B531FC(game, name, entry->target_address);
                put_command_pair_130(game, target, Command::Call, address);
            }
        } else if (kind == 3u) {
            put_command_pair_130(game, target, Command::JumpIfHidden, base + entry->target_address);
        } else if (kind == 0x80u) {
            if (scale != 0u) {
                const Ptr<Object_08B53258_record> record = scale + entry->target_address * factor;
                if ((record->f18 & 2u) != 0u) {
                    put_reference_130(game, target, &g_mesh_light_high, true, referenced);
                } else {
                    put_reference_130(game, target, &g_mesh_light_low, false, referenced);
                }
            }
        } else if (kind == 0x81u) {
            if (scale != 0u) put_reference_130(game, target, &g_mesh_light_low, false, referenced);
        }
    }
      // the failed `index < count` test
}

// Initialises `self` from `source`: replaces *self by what 0x08B53210 makes of it, copies the source into self+4, patches
// the entries with no sources (0x08B53258) and clears self+0x10.
GT_FUNCTION(0x08B53528u, relocate_command_list, Void, (Game &game, Ptr<Object_08B53258> self, u32 source, u32 other_distance, u32 limit, u32 cap)) {
    GT_FRAME(0x10u);
    const u32 block = add_selected_offset(game, self->command_block, source, other_distance, limit, cap);
    self->command_block = block;
    func_08C53CDC(game, source, address_of(self->f4));
    patch_command_list(game, self, 0u, 0u, 0u, 0u, 0u);
    self->f10 = 0u;
}

GT_FUNCTION(0x08B5358Cu, write_state_and_clear_texture, Word, (Game &game, Ptr<Object_08B53258> self, u32, u32, u32, float)) {
    write_record_state(game, self);
    return clear_texture_given_bits(game, 0xFFFFu);
}

// PspLists_set_mesh_lights(enable, r, g, b): two 3-word records at 0x08CE0DA8 and 0x08CE0DB8: with `enable` (low byte) nonzero they take the shifted
// components (c + 24) << 24 = r', g', b' as {r', g', b'} and {r' + 1, g' + 1, b' + 1}; without it both start with 0x0B000000 (the other words
// stay). v0 = b' + 1, or 0x08CE0000 when `enable` is 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): enable == 0 (the 0x0B000000 stores, v0 = 0x08CE0000).
GT_FUNCTION(0x08B5371Cu, PspLists_set_mesh_lights, Void, (Game &game, u32 on, u32 first, u32 second, u32 third)) {
    constexpr Ptr<Object_08B5371C_kLow> kLow = &g_mesh_light_low;
    constexpr u32 kHigh = &g_mesh_light_high;
    const u32 r = render::command(Command::Light0 + first);
    const u32 g = render::command(Command::Light0 + second);
    const u32 b = render::command(Command::Light0 + third);
    if ((on & 255u) == 0u) {
        kLow->f0 = render::command(Command::Return);
        put(game, kHigh, render::command(Command::Return));
        return;
    }
    put(game, kHigh + 8u, b + 1u);
    kLow->blue = b;
    put(game, kHigh + 4u, g + 1u);
    kLow->f0 = r + 1u;
    kLow->green = g;
    put(game, kHigh, r);
}

// swapped rows
GT_FUNCTION(0x08B5378Cu, PspLists_relocate_textures, Void, (Game &game, u32 distance, Ptr<Object_08B531B4> textures)) {
    relocate_textures_by_distance(game, textures, distance);
}

GT_FUNCTION(0x08B5379Cu, PspLists_relocate_mesh, Void, (Game &game, u32 distance, Ptr<Object_08B53258> mesh, u32 other_distance, u32 from, u32 to)) {
    relocate_command_list(game, mesh, distance, other_distance, from, to);
}

GT_FUNCTION(0x08B537ACu, PspLists_link_mesh, Void, (Game &game, Ptr<Object_08B53258> mesh, Ptr<Object_08B531B4> textures, Ptr<Object_08B52730> materials,
            u32 material_bytes, Ptr<Object_08AF6D2C_1> animated, u32 texture_bytes)) {
    patch_command_list(game, mesh, textures, materials, material_bytes, animated, texture_bytes);
}

GT_FUNCTION(0x08B537B4u, func_08B537B4, Void, (Game &)) {
}

GT_FUNCTION(0x08B537BCu, func_08B537BC, Void, (Game &)) {
}

GT_FUNCTION(0x08B537C4u, func_08B537C4, Void, (Game &)) {
}

// PspLists_draw_mesh(a, b): write_state_and_clear_texture(b, a).
GT_FUNCTION(0x08B537CCu, PspLists_draw_mesh, Word, (Game &game, u32 unused_1, Ptr<Object_08B53258> mesh, u32 unused_2, u32 unused_3, float unused_4)) {
    return write_state_and_clear_texture(game, mesh, unused_1, unused_2, unused_3, unused_4);
}

GT_FUNCTION(0x08B537DCu, func_08B537DC, Void, (Game &)) {
}

GT_FUNCTION(0x08B537E4u, func_08B537E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B537ECu, func_08B537EC, Void, (Game &)) {
}

GT_FUNCTION(0x08B537F4u, func_08B537F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B537FCu, func_08B537FC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B53804u, func_08B53804, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B5380Cu, func_08B5380C, Void, (Game &)) {
}

GT_FUNCTION(0x08B53814u, construct_global_object, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_08B54F34(game, &g_mesh_copy_pool);
    return 0xFFFFu;
}

// Forwards to 0x08B53814 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08B53838u, func_08B53838, Word, (Game &game)) {
    return construct_global_object(game, 1u, 0xFFFFu);
}

// PspLists_set_morph(x): records x at 0x08D695C4 and appends 0x2C000000 | bits(K - x) >> 8 and 0x2D000000 | bits(x) >> 8, K the float at 0x08CB618C.
GT_FUNCTION(0x08B53844u, PspLists_set_morph, Void, (Game &game, float amount)) {
    const float complement = g_morph_total_amount - amount;
    const u32 second = render::command(Command::Morph0, complement);
    const u32 first = render::command(Command::Morph1, amount);
    g_morph_amount = amount;
    render::write(second, first);
}

} // namespace gt::game
