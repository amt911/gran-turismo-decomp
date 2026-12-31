// Functions that share the helpers of this file.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// A string named by `chars` is built at stack + name, `parent`'s child of that name is put in the smart pointer at stack + 0x18C.
void make_name(Game &game, u32 stack, u32 name, u32 chars) { Symbol_from_text(game, stack + name, chars); }
void drop_name(Game &game, u32 stack, u32 name) { Symbol_release(game, stack + name); }
void look_up(Game &game, u32 stack, u32 parent, u32 name) { lookup_named_value_by_key(game, parent, stack + 0x18Cu, stack + name); }
u32 take_found(Game &game, u32 stack) {
    const u32 found = word(game, stack + 0x18Cu);
    gt_core_holder_destroy(game, stack + 0x18Cu);
    return found;
}
u32 look_for(Game &game, u32 stack, u32 parent, u32 chars, u32 name) {
    make_name(game, stack, name, chars);
    func_08969160(game, stack + 0x18Cu);
    look_up(game, stack, parent, name);
    return take_found(game, stack);
}
u32 find(Game &game, u32 stack, u32 parent, u32 chars, u32 name) {
    const u32 found = look_for(game, stack, parent, chars, name);
    drop_name(game, stack, name);
    return found;
}
u32 find_into(Game &game, u32 stack, u32 parent, u32 chars, u32 name, u32 destination) {
    const u32 found = look_for(game, stack, parent, chars, name);
    put(game, destination, found);
    drop_name(game, stack, name);
    return found;
}
void set_bit14(Game &game, u32 widget, bool on) {
    put(game, widget + 0xE0u, (word(game, widget + 0xE0u) & ~0x4000u) | (on ? 0x4000u : 0u));
}
void show(Game &game, u32 widget) { put(game, widget + 0xE0u, word(game, widget + 0xE0u) | 0x4000u); }
void find_flag(Game &game, u32 stack, u32 parent, u32 chars, u32 name, u32 record, bool when_set) {
    const u32 widget = look_for(game, stack, parent, chars, name);
    set_bit14(game, widget, (u8_at(game, record + 0x13Au) != 0u) == when_set);
    drop_name(game, stack, name);
}
// A child of a child: the inner name is only looked up when the outer one was found.
void find_nested(Game &game, u32 stack, u32 parent, u32 outer_chars, u32 outer_name, u32 inner_chars, u32 inner_name, u32 destination) {
    make_name(game, stack, outer_name, outer_chars);
    make_name(game, stack, inner_name, inner_chars);
    func_08969160(game, stack + 0x18Cu);
    look_up(game, stack, parent, outer_name);
    u32 found = word(game, stack + 0x18Cu);
    if (found != 0u) {
        look_up(game, stack, found, inner_name);
        found = word(game, stack + 0x18Cu);
    }
    gt_core_holder_destroy(game, stack + 0x18Cu);
    put(game, destination, found);
    drop_name(game, stack, inner_name);
    drop_name(game, stack, outer_name);
}
// A null pointer is reported and then used as it is.
u32 checked(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}
void element_at(Game &game, u32 out, u32 list, u32 index) { call_virtual(game, list, 0x84u, {out, list, index}); }
// Ten rows: the row at +0xDC + 4n, three of its parts from +0x194 + 12n. Stops at the first missing row.
void build_rows(Game &game, u32 stack, u32 self, u32 list) {
    u32 names[10];
    for (u32 n = 0u; n < 10u; ++n) names[n] = word(game, data_08C87D68 + 4u * n);
    for (u32 n = 0u; n < 10u; ++n) put(game, stack + 0x194u + 4u * n, names[n]);
    for (u32 n = 0u; n < 10u; ++n) {
        make_name(game, stack, 0x40u, word(game, stack + 0x194u + 4u * n));
        func_08969160(game, stack + 0x18Cu);
        look_up(game, stack, list, 0x40u);
        const u32 row = take_found(game, stack);
        put(game, self + 0xDCu + 4u * n, row);
        drop_name(game, stack, 0x40u);
        if (row == 0u) break;
        const u32 label = find(game, stack, row, text_08C98BE8, 0x3Cu);
        const u32 value = find(game, stack, row, text_08C98BF4, 0x38u);
        const u32 label_part = word(game, label + 0x90u);
        put(game, self + 0x194u + 12u * n, label_part);
        put(game, self + 0x198u + 12u * n, word(game, label_part + 0x54u));
        put(game, self + 0x19Cu + 12u * n, word(game, value + 0x90u));
    }
}
void build_widgets(Game &game, u32 stack, u32 self, u32 root, u32 record) {
    const u32 main = find_into(game, stack, root, text_08C988D0, 0x184u, self + 0x164u);
    if (main != 0u) {
        find_into(game, stack, main, text_08C988D8, 0x180u, self + 0x104u);
        find_into(game, stack, word(game, self + 0x104u), text_08C988E0, 0x17Cu, self + 0x24u);
        const u32 bar = find(game, stack, main, text_08C988EC, 0x178u);
        find_flag(game, stack, bar, text_08C988F8, 0x174u, record, true);
        find_flag(game, stack, bar, text_08C98900, 0x170u, record, false);
        find_into(game, stack, bar, text_08C9890C, 0x16Cu, self + 0x28u);
        find_into(game, stack, main, text_08C98910, 0x168u, self + 0x108u);
        find_into(game, stack, word(game, self + 0x108u), text_08C9891C, 0x164u, self + 0x2Cu);
        find_into(game, stack, word(game, self + 0x108u), text_08C9892C, 0x160u, self + 0x30u);
        find_into(game, stack, word(game, self + 0x108u), text_08C98934, 0x15Cu, self + 0x34u);
        find_nested(game, stack, main, text_08C98948, 0x158u, text_08C98954, 0x154u, self + 0x38u);
        find_nested(game, stack, main, text_08C98960, 0x150u, text_08C98968, 0x14Cu, self + 0x3Cu);
        find_nested(game, stack, main, text_08C98974, 0x148u, text_08C9897C, 0x144u, self + 0x40u);
        find_nested(game, stack, main, text_08C98988, 0x140u, text_08C98990, 0x13Cu, self + 0x11Cu);
        find_nested(game, stack, main, text_08C98988, 0x138u, text_08C989A0, 0x134u, self + 0x120u);
        find_nested(game, stack, main, text_08C98988, 0x130u, text_08C989B0, 0x12Cu, self + 0x124u);
        find_into(game, stack, main, text_08C989C0, 0x128u, self + 0xA4u);
        find_into(game, stack, word(game, self + 0xA4u), text_08C989C8, 0x124u, self + 0xA8u);
    }

    const u32 panel = find_into(game, stack, root, text_08C989D4, 0x120u, self + 0x10Cu);
    if (word(game, self + 0x10Cu) != 0u) {
        find_into(game, stack, panel, text_08C989DC, 0x11Cu, self + 0x44u);
        find_into(game, stack, panel, text_08C989EC, 0x118u, self + 0x48u);
        find_into(game, stack, panel, text_08C989F8, 0x114u, self + 0x110u);
        find_into(game, stack, panel, text_08C98A0C, 0x110u, self + 0x114u);
        find_into(game, stack, panel, text_08C989DC, 0x10Cu, self + 0x118u);
    }

    find_into(game, stack, root, text_08C98A1C, 0x108u, self + 0x4Cu);
    const u32 help = find_into(game, stack, root, text_08C98A28, 0x104u, self + 0x128u);
    if (help != 0u) {
        show(game, help);
        find_into(game, stack, help, text_08C98A38, 0x100u, self + 0x50u);
        find_into(game, stack, help, text_08C98A40, 0xFCu, self + 0x54u);
        find_into(game, stack, help, text_08C98A48, 0xF8u, self + 0x58u);
    }

    const u32 lower = find_into(game, stack, root, text_08C98A54, 0xF4u, self + 0x12Cu);
    if (lower != 0u) {
        show(game, lower);
        find_into(game, stack, lower, text_08C98A60, 0xF0u, self + 0x130u);
        find_into(game, stack, lower, text_08C98A68, 0xECu, self + 0x140u);
        find_into(game, stack, word(game, self + 0x130u), text_08C98A60, 0xE8u, self + 0x5Cu);
        find_into(game, stack, word(game, self + 0x140u), text_08C98A68, 0xE4u, self + 0x60u);
        find_into(game, stack, word(game, self + 0x140u), text_08C98A70, 0xE0u, self + 0x64u);
        find_into(game, stack, word(game, self + 0x140u), text_08C98A78, 0xDCu, self + 0x68u);
        find_into(game, stack, word(game, self + 0x140u), text_08C98A80, 0xD8u, self + 0x6Cu);
        find_into(game, stack, word(game, self + 0x130u), text_08C98A88, 0xD4u, self + 0x134u);
        find_into(game, stack, word(game, self + 0x130u), text_08C98A98, 0xD0u, self + 0x138u);
        find_into(game, stack, word(game, self + 0x130u), text_08C98AA4, 0xCCu, self + 0x13Cu);
        find_into(game, stack, word(game, self + 0x140u), text_08C98AB4, 0xC8u, self + 0x144u);
        find_into(game, stack, word(game, self + 0x140u), text_08C98AC4, 0xC4u, self + 0x148u);
        find_into(game, stack, lower, text_08C98AD4, 0xC0u, self + 0x178u);
        find_into(game, stack, lower, text_08C98ADC, 0xBCu, self + 0x88u);
    }

    const u32 tabs = find_into(game, stack, root, text_08C98AE8, 0xB8u, self + 0x168u);
    if (tabs != 0u) {
        find_into(game, stack, tabs, text_08C98AF4, 0xB4u, self + 0x16Cu);
        find_into(game, stack, tabs, text_08C98AFC, 0xB0u, self + 0x170u);
        find_into(game, stack, tabs, text_08C98B04, 0xACu, self + 0x174u);
        find_into(game, stack, word(game, self + 0x16Cu), text_08C98B0C, 0xA8u, self + 0x70u);
        find_into(game, stack, word(game, self + 0x170u), text_08C98B0C, 0xA4u, self + 0x74u);
        find_into(game, stack, word(game, self + 0x174u), text_08C98B0C, 0xA0u, self + 0x78u);
        find_into(game, stack, word(game, self + 0x16Cu), text_08C98B14, 0x9Cu, self + 0x7Cu);
        find_into(game, stack, word(game, self + 0x170u), text_08C98B14, 0x98u, self + 0x80u);
        find_into(game, stack, word(game, self + 0x174u), text_08C98B14, 0x94u, self + 0x84u);
    }

    find_into(game, stack, root, text_08C98B20, 0x90u, self + 0x150u);
    find_into(game, stack, word(game, self + 0x150u), text_08C98B24, 0x8Cu, self + 0x8Cu);
    find_into(game, stack, root, text_08C98B30, 0x88u, self + 0x154u);
    find_into(game, stack, word(game, self + 0x154u), text_08C98B38, 0x84u, self + 0x90u);
    find_into(game, stack, root, text_08C98B48, 0x80u, self + 0x14Cu);
    find_into(game, stack, word(game, self + 0x14Cu), text_08C98B54, 0x7Cu, self + 0x94u);

    const u32 footer = find_into(game, stack, root, text_08C98B60, 0x78u, self + 0x158u);
    if (footer != 0u) {
        find_into(game, stack, footer, text_08C98B60, 0x74u, self + 0x98u);
        find_into(game, stack, footer, text_08C98B6C, 0x70u, self + 0x9Cu);
        find_into(game, stack, footer, text_08C98B78, 0x6Cu, self + 0xA0u);
    }

    const u32 options = find_into(game, stack, root, text_08C98B80, 0x68u, self + 0xACu);
    if (options != 0u) {
        find_into(game, stack, options, text_08C98B80, 0x64u, self + 0xB0u);
        find_into(game, stack, options, text_08C98B8C, 0x60u, self + 0xB4u);
        find_into(game, stack, options, text_08C98B98, 0x5Cu, self + 0xB8u);
        find_into(game, stack, options, text_08C98BA4, 0x58u, self + 0xBCu);
        find_into(game, stack, options, text_08C98BB0, 0x54u, self + 0xC0u);
    }

    const u32 list = find(game, stack, root, text_08C98BBC, 0x50u);
    if (list != 0u) {
        put(game, self + 0x15Cu, list);
        find_into(game, stack, list, text_08C98BC8, 0x4Cu, self + 0xD0u);
        find_into(game, stack, list, text_08C98BD0, 0x48u, self + 0xD4u);
        const u32 first = word(game, word(game, self + 0xD4u) + 0x90u);
        put(game, self + 0x180u, first);
        const u32 second = word(game, first + 0x54u);
        put(game, self + 0x184u, second);
        put(game, self + 0x188u, word(game, second + 0x54u));
        find_into(game, stack, list, text_08C98BDC, 0x44u, self + 0xD8u);
        const u32 third = word(game, list + 0x90u);
        put(game, self + 0x18Cu, third);
        put(game, self + 0x190u, word(game, third + 0x54u));
        build_rows(game, stack, self, list);
    }
}
// Descriptor +4: (x, y, width, height) entries; a negative fourth value sets the scale the later ones are divided by.
void load_points(Game &game, u32 stack, u32 self, u32 data) {
    const u32 list_at = data + 4u;
    const u32 list = checked(game, word(game, list_at));
    const s32 count = static_cast<s32>(call_virtual(game, list, 0x7Cu, {list}).v0);
    const u32 vector = self + 0x230u;
    reserve_16byte_vector_elements(game, vector, static_cast<u32>(count));
    erase_sixteen_byte_record_range(game, vector, word(game, vector), word(game, vector + 4u));
    if (count <= 0) return;
    float scale_x = 1.0f;
    float scale_y = 1.0f;
    u32 negatives = self + 0x210u;
    for (s32 n = 0; n != count; ++n) {
        const u32 offset = static_cast<u32>(n) * 16u;
        element_at(game, stack + 0x18Cu, checked(game, word(game, list_at)), static_cast<u32>(n));
        s32 value[3];
        for (u32 part = 0u; part < 3u; ++part) {
            const u32 slot = stack + 0x2Cu - 4u * part;
            const u32 outer = checked(game, word(game, stack + 0x18Cu));
            element_at(game, slot, outer, part);
            const u32 item = checked(game, word(game, slot));
            value[part] = static_cast<s32>(call_virtual(game, item, 0x3Cu, {item}).v0);
            gt_core_holder_destroy(game, slot);
        }
        const u32 outer = checked(game, word(game, stack + 0x18Cu));
        element_at(game, stack + 0x20u, outer, 3u);
        const u32 item = checked(game, word(game, stack + 0x20u));
        const s32 fourth = static_cast<s32>(call_virtual(game, item, 0x3Cu, {item}).v0);
        gt_core_holder_destroy(game, stack + 0x20u);
        if (fourth < 0) {
            const u32 entry = word(game, vector) + offset;
            scale_x = static_cast<float>(value[0]);
            scale_y = static_cast<float>(value[1]);
            const float third = static_cast<float>(value[2]);
            put(game, entry + 0xCu, 0u);
            put_float(game, entry + 8u, third);
            put_float(game, entry, scale_x);
            put_float(game, entry + 4u, scale_y);
            put(game, negatives, word(game, vector) + offset);
            negatives += 4u;
        } else {
            const float x = static_cast<float>(value[0]) / scale_x;
            const float y = static_cast<float>(value[1]) / scale_y;
            const float width = static_cast<float>(value[2]) / scale_x;
            const float height = static_cast<float>(fourth) / scale_y;
            const u32 entry = word(game, vector) + offset;
            put_float(game, entry, x);
            put_float(game, entry + 0xCu, height);
            put_float(game, entry + 4u, y);
            put_float(game, entry + 8u, width);
        }
        gt_core_holder_destroy(game, stack + 0x18Cu);
    }
}
// Descriptor +8: colours, four 0..255 components each, kept as floats in 32-byte records.
void load_colours(Game &game, u32 stack, u32 self, u32 data) {
    const u32 list_at = data + 8u;
    const u32 list = checked(game, word(game, list_at));
    const s32 count = static_cast<s32>(call_virtual(game, list, 0x7Cu, {list}).v0);
    const u32 vector = self + 0x23Cu;
    reserve_elements_3(game, vector, static_cast<u32>(count));
    erase_vector4_element_range(game, vector, word(game, vector), word(game, vector + 4u));
    if (count <= 0) return;
    for (s32 n = 0; n != count; ++n) {
        const u32 offset = static_cast<u32>(n) << 5;
        element_at(game, stack + 0x18Cu, checked(game, word(game, list_at)), static_cast<u32>(n));
        for (u32 part = 0u; part < 4u; ++part) {
            const u32 slot = stack + 0x1Cu - 4u * part;
            const u32 entry = offset + word(game, self + 0x23Cu);
            const u32 outer = checked(game, word(game, stack + 0x18Cu));
            element_at(game, slot, outer, part);
            const u32 item = checked(game, word(game, slot));
            const float component = call_virtual(game, item, 0x54u, {item}).f0 / 255.0f;
            put(game, entry + 0x10u, 0xFFFFFFFFu);
            put_float(game, entry + 4u * part, component);
            gt_core_holder_destroy(game, slot);
        }
        gt_core_holder_destroy(game, stack + 0x18Cu);
    }
}
// Descriptor +0xC: the title string, set on the screen and then released (reference count at the body's -4).
void load_title(Game &game, u32 stack, u32 self, u32 data) {
    const u32 holder = checked(game, word(game, data + 0xCu));
    call_virtual(game, holder, 0xCu, {stack + 0xCu, holder});
    set_map_transform_matrix(game, self, word(game, stack + 0xCu));
    const u32 chars = word(game, stack + 0xCu);
    const u32 body = chars - 12u;
    if (body != &g_empty_string_sentinel) {
        const s32 before = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
        if (before <= 0) String_free_block(game, body);
    }
}
// Four limits from descriptor +0x10, each scaled and capped at 99999999.
void load_limits(Game &game, u32 stack, u32 self, u32 data) {
    const u32 language = get_game_region_code(game);
    const bool differs = static_cast<u32>(gt_libc_strcmp(game, language, text_08C98C18)) != 0u;
    const u32 factor = differs ? 1u : 0x64u;
    const u32 list_at = data + 0x10u;
    for (u32 n = 0u; n != 4u; ++n) {
        const u32 list = checked(game, word(game, list_at));
        element_at(game, stack + 8u, list, n);
        const u32 item = checked(game, word(game, stack + 8u));
        const u32 raw = call_virtual(game, item, 0x4Cu, {item}).v0;
        gt_core_holder_destroy(game, stack + 8u);
        const u64 product = static_cast<u64>(raw) * factor;
        const u32 limit = product > 99999999u ? 99999999u : static_cast<u32>(product);
        put(game, self + 0x280u + 4u * n, limit);
    }
}
void reset_state(Game &game, u32 stack, u32 self, u32 root) {
    put8(game, self + 0xCu, 0xFFu);
    put(game, self + 0x27Cu, 0xFFFFFFFFu);
    put8(game, self + 0xBu, 0xFFu);
    put8(game, self + 0xAu, 0xFFu);
    put8(game, self + 0xDu, 0xFFu);
    put(game, self + 0x294u, 0u);
    put(game, self + 0x20u, 0u);
    put8(game, self + 0xEu, 0u);
    for (u32 n = 0u; n != 4u; ++n) {
        const u32 widgets = self + 0xB0u + 4u * n;
        const u32 pairs = self + 0x2A8u + 8u * n;
        const u32 widget = word(game, widgets);
        put(game, widgets + 0x1E8u, 0x481907FFu);
        put_float(game, stack + 0x190u, static_cast<float>(static_cast<s32>(n << 4)));
        set_bounds_2(game, widget, 0u, stack + 0x190u, 0u, 0u);
        put(game, pairs, 0u);
        put(game, pairs + 4u, 0u);
    }
    make_name(game, stack, 4u, text_08C98C1C);
    lookup_named_value_by_key(game, root, self + 0x2D8u, stack + 4u);
    drop_name(game, stack, 4u);
    put8(game, self + 8u, 1u);
}

} // namespace

// The screen's setup: self = screen object, mode (5 and up loads four limits), data = descriptor. Clears two pointer tables, looks
// every widget up by name, fills two vectors from the descriptor's lists, sets its title and resets the state.
GT_FUNCTION(0x08813284u, set_up_screen_widgets, Void, (Game &game, Ptr<Object_0880DE48> self, u32 mode, Ptr<Object_08813284_2> data)) {
    GT_FRAME(0x230u);
    const u32 stack = frame.at(0u);
    for (u32 n = 0u; n != 0x57u; ++n) self->nodes[n] = 0u;
    for (u32 n = 0u; n != 0x24u; ++n) self->f180[n] = 0u;
    const Ptr<Object_08893730_result> record = get_screen_widget_record(game, self->widget, 0u);
    mWidget_holder_from(game, stack + 0x188u, address_of(data->f0));
    const Ptr<Object_08813284_root> root = word(game, stack + 0x188u);
    gt_core_holder_destroy(game, stack + 0x188u);
    self->nodes[86u] = root;

    build_widgets(game, stack, self, root, record);

    for (u32 n = 0u; n != 4u; ++n) {
        const Ptr<Object_08813284_root> widget = self->nodes[n + 35u];
        const Ptr<Object_08813284_child> child = find(game, stack, widget, text_08C98C00, 0x34u);
        mActor_reset(game, child->actor);
    }
    find_into(game, stack, root, text_08C98C08, 0x30u, self + 0x160u);

    load_points(game, stack, self, data);
    load_colours(game, stack, self, data);
    load_title(game, stack, self, data);
    if (static_cast<s32>(mode) >= 5) load_limits(game, stack, self, data);
    reset_state(game, stack, self, root);
}

} // namespace gt::game
