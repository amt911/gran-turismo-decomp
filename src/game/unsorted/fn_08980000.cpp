// Functions from 08980000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Event handler: forwards to the child if there is one; otherwise swallows it in a small window around zero.
GT_FUNCTION(0x08982BE8u, mToolTipFace_handle_event, Word, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08982BE8_1> event)) {
    u32 next = 0x08982BA4u;
    Ptr<mToolTipFace> receiver = self;
    {
        GT_FRAME(0x20u);
        const Ptr<mToolTipFace> child = word(game, self + 0x1F0u);
        if (child != 0u) {
            const Ptr<Object_08982BE8_vtable> vtable = child->method_table;
            low_word_before(game, vtable);
            next = vtable->next;
            receiver = child;
        } else {
            const s32 state = s8_at(game, self + 0x206u);
            const float difference = float_at(game, self + 0x218u) - self->second_pair.z_position;
            if (state >= 4 && std::bit_cast<float>(0xBDCCCCCDu) < difference && difference < std::bit_cast<float>(0x3DCCCCCDu)) {
                const u32 flags = event->flags;
                const Ptr<Object_089771F4> pad = event->pad;
                const bool held = (flags & 1u) != 0u && (func_08977270(game, pad, 0u) & 0x400u) != 0u;
                if ((flags & 2u) != 0u && (func_08977270(game, pad, 1u) & 0x400u) != 0u) return 0x400u;
                if (held) return 0u;
            }
        }
    }
    return call_address(game, next, {receiver, event}).v0;
}

// 0x08982D24: constructor of the 0x240-byte object (the three tables at +0x21C/+0x228 and the F0 block included).
GT_FUNCTION(0x08982D24u, mToolTipFace_construct_2, Word, (Game &game, Ptr<mToolTipFace> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = pointer_cast<Object_08982BE8_vtable>(methods_of_mToolTipFace);
    self->members.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCCF4);
    const Ptr<Object_0897D5D0> block = self + 0xF0u;
    Class_08CCE158_construct_2(game, block);
    const u32 sentinel = &g_empty_string_sentinel;
    const Ptr<Object_089613A8> node = self + 0x1E4u;
    self->text = sentinel + 0xCu;
    self->text_node = node;
    node->prev = node;
    local_4 = sentinel + 0xCu;
    const u32 allocated = allocate_memory(game, 0xCu, 4u);
    const u32 spare = allocated + 8u;
    if (spare != 0u) String_copy(game, spare, &local_4);
    ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08982D24_allocated>(allocated)), node);
    const u32 block_start = local_4;
    const u32 header = block_start - 0xCu;
    if (header != sentinel) {
        const u32 counted = exchange_and_add(game, block_start - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(counted) <= 0) String_free_block(game, header);
    }
    put(game, self + 0x1ECu, 1u);
    put(game, self + 0x1F0u, 0u);
    Holder_make_empty(game, self + 0x1F4u);
    Holder_make_empty(game, self + 0x1F8u);
    put_float(game, self + 0x200u, 1.0f);
    const Ptr<Object_08B29034> first = address_of(self->first_pair);
    const Ptr<Object_08B29034> second = address_of(self->second_pair);
    put8(game, self + 0x1FCu, 0u);
    put8(game, self + 0x204u, 0u);
    put8(game, self + 0x205u, 0u);
    put8(game, self + 0x206u, 0u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x210u, 0u);
    put(game, self + 0x214u, 0u);
    put(game, self + 0x218u, 0u);
    self->first_pair.f0 = 0u;
    first->z_position = 0.0f;
    first->f4 = 0u;
    second->z_position = 0.0f;
    second->f4 = 0u;
    self->second_pair.f0 = 0u;
    self->duration = 10.0f;
    self->f23C = 0.0f;
    self->scroll_rate = 0.0f;
    block->is_multiline = 1u;
    put8(game, block + 0x38u, 0u);
    put8(game, block + 0x36u, 0u);
    put8(game, block + 0x37u, 0u);
    return self + 0x21Cu;
}

GT_FUNCTION(0x0898302Cu, mToolTipFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mToolTipFace> object = allocate_memory(game, 0x240u, 0x4u);
    mToolTipFace_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x0898307Cu, mToolTipFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mToolTipFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089830BCu, mToolTipFace_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mToolTipFace> object = allocate_memory(game, 0x240u, 4u);
    mToolTipFace_construct(game, object);
    put(game, block, object);
    return Holder_copy_7(game, out, block);
}

GT_FUNCTION(0x089833C8u, func_089833C8, Void, (Game &game, Ptr<Object_089833C8> self, u32 value)) {
    self->fC8 = value;
}

GT_FUNCTION(0x089833FCu, func_089833FC, Void, (Game &game, Ptr<Object_089833FC> self, u32 value)) {
    self->fE0 = value;
}

// Whether the flag at +0x37 applies in the current mode (not in modes 0, 11, 12, 13).
GT_FUNCTION(0x08983404u, is_flag_active_in_mode, Word, (Game &game, Ptr<Object_08983404> self)) {
    u32 result = 0u;
    if (self->f37 != 0u) {
        const u32 mode = g_language_setting->language_index;
        const bool excluded = mode < 0xEu && ((1u << (mode & 31u)) & 0x3801u) != 0u;
        if (!excluded) result = 1u;
    }
    return result;
}

// fetch_renderer_floats(this): copies the renderer's floats at +0x34/+0x38 to +0xAC/+0xB0 and clears
// the renderer's flag 0x2000 (+0x58).
GT_FUNCTION(0x08983440u, fetch_renderer_floats, Void, (Game &game, Ptr<Object_0897D5D0> self)) {
    constexpr u32 kRenderer = &g_game_global;
    const Ptr<Object_08983440_renderer> renderer = word(game, kRenderer);
    self->fAC = renderer->f34;
    self->fB0 = renderer->f38;
    const u32 flags = renderer->flags & ~0x2000u;
    renderer->flags = flags;
}

GT_FUNCTION(0x08983468u, Class_08CCE158_invoke_member_pointer, Word, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08983468_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08983468_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_08983468_slot> slot = object->slots + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Static initialiser: registers the object at 0x08CF4128 once and its named members.
// The two arguments gate it: the first must be 1 and the second 0xFFFF.
GT_FUNCTION(0x089834A4u, register_static_members, Word, (Game &game, u32 mode, u32 marker)) {
    if (mode != 1u) return 1u;
    if (marker != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0xE0u);
    func_0897D534(game, &g_static_member_registry_entry, text_08CA36D0, 0x0898447Cu, 0x08984314u);
    // Copies the 8-byte descriptor onto the stack and registers the member.
    u32 result = 0u;
    const auto add = [&](Ptr<Object_08BE8DE8> member, u32 name, u32 offset, Ptr<Object_089834A4_descriptor_add> descriptor) {
        const u32 second = descriptor->f4;
        const u32 first = descriptor->f0;
        put(game, frame.at(offset), first);
        put(game, frame.at(offset + 0x4u), second);
        result = init_static_member_node(game, member, name, frame.at(offset));
    };
    add(&g_static_member_descriptor_25, text_08CA36E0, 0xC0u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C050));
    add(&g_static_member_descriptor_24, text_08CA36EC, 0xB8u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C048));
    add(&g_static_member_descriptor_23, text_08CA36F4, 0xB0u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C040));
    add(&g_static_member_descriptor_22, text_08CA3700, 0xA8u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C038));
    add(&g_static_member_descriptor_21, text_08CA370C, 0xA0u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C030));
    add(&g_static_member_descriptor_20, text_08CA3718, 0x98u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C028));
    add(&g_static_member_descriptor_19, text_08CA3720, 0x90u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C020));
    add(&g_static_member_descriptor_18, text_08CA3730, 0x88u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C018));
    add(&g_static_member_descriptor_17, text_08CA3738, 0x80u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C010));
    add(&g_static_member_descriptor_16, text_08CA3740, 0x78u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C008));
    add(&g_static_member_descriptor_15, text_08CA3748, 0x70u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8C000));
    add(&g_static_member_descriptor_14, text_08CA3750, 0x68u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFF8));
    add(&g_static_member_descriptor_13, text_08CA3758, 0x60u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFF0));
    add(&g_static_member_descriptor_12, text_08CA3768, 0x58u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFE8));
    add(&g_static_member_descriptor_11, text_08CA3778, 0x50u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFE0));
    add(&g_static_member_descriptor_10, text_08CA3788, 0x48u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFD8));
    add(&g_static_member_descriptor_9, text_08CA3798, 0x40u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFD0));
    add(&g_static_member_descriptor_8, text_08CA37A8, 0x38u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFC8));
    add(&g_static_member_descriptor_7, text_08CA37B8, 0x30u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFC0));
    add(&g_static_member_descriptor_6, text_08CA37C8, 0x28u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFB8));
    add(&g_static_member_descriptor_5, text_08CA37DC, 0x20u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFB0));
    add(&g_static_member_descriptor_4, text_08CA37F0, 0x18u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFA8));
    add(&g_static_member_descriptor_3, text_08CA37F8, 0x10u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BFA0));
    add(&g_static_member_descriptor_2, text_08CA3804, 0x8u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BF98));
    add(&g_static_member_descriptor_1, text_08CA380C, 0x0u, pointer_cast<Object_089834A4_descriptor_add>(method_08C8BF90));
    return result;
}

// fill_text_draw_record(this, draw *out, const layout *layout): fills a text draw record — select_entry_with_scale with the font
// +0x30, the sizes +0xBC / +0xC0, the three colours (pack_color_scaled_alpha of +0x50 / +0x80 / +0x10, alpha 1), the
// spacing floats, the flag bits from +0x34.. / +0xA8 / +0xA9, the clip box (get_screen_box of the layout, or
// the screen size at 0x08CDE764 / 0x08CDE760), and the wrap width +0x3C when +0x38 (get_table_entry_or_default, else
// set_position_2 with 0).
GT_FUNCTION(0x08983B2Cu, fill_text_draw_record, Void, (Game &game, Ptr<Object_08983B2C> self, Ptr<Object_08983B2C_1> out, Ptr<Object_08983B2C_2> layout)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    const auto colour = [&](u32 at) { return pack_color_scaled_alpha(game, self + at, 1.0f); };
    const auto bit = [&](u32 flags, u32 at, unsigned shift) {
        flags = (flags & ~(1u << shift)) | ((self->f0[at] & 1u) << shift);
        out->flags = flags;
        return flags;
    };
    (void)select_entry_with_scale(game, pointer_cast<Object_08A4CDD8>(out), self->scale);
    out->f20 = self->fBC;
    out->f24 = self->fC0;
    out->f5C = self->f48;
    out->colour_80 = colour(80u);
    out->f60 = self->f70;
    out->colour_128 = colour(128u);
    out->f68 = self->fA0;
    out->f64 = self->fA4;
    u32 flags = out->flags;
    flags = bit(flags, 52u, 10u);
    flags = bit(flags, 53u, 11u);
    flags = bit(flags, 57u, 14u);
    (void)bit(flags, 54u, 9u);
    out->colour_16 = colour(16u);
    (void)bit(out->flags, 168u, 12u);
    if (layout != 0u) {
        (void)get_screen_box(game, pointer_cast<Object_08965BE0>(layout), &local_0, &local_4, &local_8, &local_C);
        const float x = local_0, y = local_4;
        out->x = x;
        out->y = y;
        out->f50 = x + local_8;
        out->f54 = y + local_C;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->f50 = g_default_width + 0.0f;
        out->f54 = g_default_height + 0.0f;
    }
    if (self->f38 != 0u) {
        put8(game, out + 88u, static_cast<u8>(static_cast<u8>((get_table_entry_or_default(game, out, self->table_index)))));
        out->flags |= 256u;
    } else {
        (void)set_position_2(game, pointer_cast<Object_08A4CDD8>(out), 0.0f, 0.0f);
    }
    (void)bit(out->flags, 169u, 16u);
}

} // namespace gt::game
