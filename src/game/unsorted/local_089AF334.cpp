// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// When the object's +0xC0 source is nonzero, compares the string at the pointer argument with four literals and updates
// the pair at +0xF0/+0xF4 (toggling byte +0xFB) when it changed.
GT_FUNCTION(0x089AF334u, mRenderContext_set_cursor, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Object_089AF334_1> string_pointer)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_089DFAAC_1, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    const Ptr<Object_08808D54> source = object->cursor;
    if (source == 0u) return;
    func_089DFAAC(game, source, &local_18, &local_1C);
    struct Literal {
        u32 text;
        u32 slot;
        u32 tag;
        u32 release_offset;
        bool swapped;
    };
    const auto compare = [&](const Literal &literal) {
        String_from_text(game, frame.at(literal.slot), literal.text, frame.at(literal.tag));
        const Ptr<Object_08838DA8_1> string = string_pointer->string;
        const Ptr<Object_08838DA8_1> built = word(game, frame.at(literal.slot));
        const u32 string_length = word(game, string - 0xCu);
        const u32 length_slot = frame.at(literal.swapped ? 0x20u : 0x24u);
        const u32 built_slot = frame.at(literal.swapped ? 0x24u : 0x20u);
        put(game, length_slot, string_length);
        const Ptr<Object_089AF334_header> header = built - 0xCu;
        const u32 built_length = header->f0;
        put(game, built_slot, built_length);
        u32 difference = string_length - built_length;
        const u32 shorter = word(game, built_length < string_length ? built_slot : length_slot);
        const u32 order = gt_libc_memcmp(game, string, built, shorter);
        if (order != 0u) difference = order;
        if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, built - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
        return difference;
    };
    u32 first;
    u32 second;
    if (compare({text_08CA510C, 0x14u, 7u, 6u, false}) == 0u) {
        first = 0u;
        second = 0u;
    } else if (compare({text_08CA511C, 0x10u, 5u, 4u, true}) == 0u) {
        first = local_18.f0 - 1u;
        second = 0u;
    } else if (compare({text_08CA5114, 0x0Cu, 3u, 2u, false}) == 0u) {
        first = 0u;
        second = local_1C - 1u;
    } else if (compare({text_08CA5128, 0x08u, 1u, 0u, true}) == 0u) {
        first = local_18.f0 - 1u;
        second = local_1C - 1u;
    } else {
        first = 0u;
        second = 0u;
    }
    if (first == object->target_x && second == object->target_y) return;
    const u32 toggled = object->fFA ^ 1u;
    object->target_x = first;
    object->fFB = toggled;
    object->target_y = second;
}

// Mode 1 with value 0xFFFF registers two callback sets and eight entries, returning the last registration call's result;
// other modes/values return 1 or 0xFFFF.
GT_FUNCTION(0x089D7300u, initialize_static_tables_3, Word, (Game &game, u32 mode, u32 value)) {
    if (mode != 1u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x50u);
    func_08B2095C(game, &g_easing_type_names, data_easing_type_names, 0x29u);
    func_08B2095C(game, &g_value_name_table_record, data_value_name_table, 2u);
    func_0897D534(game, &g_static_table_class_info, text_08CA70D4, 0x089D7D98u, 0x089D7D54u);
    struct Entry {
        u32 source;
        u32 slot;
        u32 name;
        u32 label;
    };
    const Entry entries[] = {{method_08C8D16C, 0x38u, data_08CF5250, text_08CA70EC},
                             {method_08C8D164, 0x30u, data_08CF5240, text_08CA70FC},
                             {method_08C8D15C, 0x28u, data_08CF5230, text_08CA7110},
                             {method_08C8D154, 0x20u, data_08CF5220, text_08CA7124},
                             {method_08C8D14C, 0x18u, data_08CF5210, text_08CA7134},
                             {method_08C8D144, 0x10u, data_08CF5200, text_08CA7144},
                             {method_08C8D13C, 0x08u, data_08CF51F0, text_08CA715C},
                             {method_08C8D134, 0x00u, data_08CF51E0, text_08CA7164}};
    u32 result = 0u;
    for (const Entry &entry : entries) {
        const u32 first = word(game, entry.source);
        const u32 second = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), first);
        put(game, frame.at(entry.slot + 4u), second);
        result = init_static_table_global_node(game, entry.name, entry.label, frame.at(entry.slot));
    }
    return result;
}

// Mode 1 with value 0xFFFF registers two callback sets and ten entries, returning the last registration call's result;
// other modes/values return 1 or 0xFFFF.
GT_FUNCTION(0x08A0D214u, mBox_enlist_class, Word, (Game &game, u32 mode, u32 value)) {
    if (mode != 1u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x60u);
    ClassRecord_enlist(game, &g_box_class_record, text_08CA948C, 0x120u, 0x08A0CF94u, 0x08A0DF10u, 0x08A0CFB8u);
    func_0897D534(game, &g_08CF6034, text_08CA948C, 0x08A0E0D4u, 0x08A0E090u);
    struct Entry {
        u32 source;
        u32 slot;
        u32 name;
        u32 label;
    };
    const Entry entries[] = {{method_08C8DFE8, 0x48u, data_box_48_symbol, text_08CA9494},
                             {method_08C8DFE0, 0x40u, data_box_40_symbol, text_08CA94A4},
                             {method_08C8DFD8, 0x38u, data_box_38_symbol, text_08CA94B4},
                             {method_08C8DFD0, 0x30u, data_box_30_symbol, text_08CA94C4},
                             {method_08C8DFC8, 0x28u, data_box_28_symbol, text_08CA94D8},
                             {method_08C8DFC0, 0x20u, data_box_20_symbol, text_08CA94E4},
                             {method_08C8DFB8, 0x18u, data_box_18_symbol, text_08CA94F0},
                             {method_08C8DFB0, 0x10u, data_box_10_symbol, text_08CA94F8},
                             {method_08C8DFA8, 0x08u, data_box_08_symbol, text_08CA9504},
                             {method_08C8DFA0, 0x00u, data_box_00_symbol, text_08CA9514}};
    u32 result = 0u;
    for (const Entry &entry : entries) {
        const u32 first = word(game, entry.source);
        const u32 second = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), first);
        put(game, frame.at(entry.slot + 4u), second);
        result = init_and_push_box_node(game, entry.name, entry.label, frame.at(entry.slot));
    }
    return result;
}

// Walks the list (two virtual dispatch modes) and forwards each item's values to the list's virtual methods; releases
// temporaries with the holder destroy call.
GT_FUNCTION(0x08A77D80u, hObject_assign_elements_from, Word, (Game &game, Ptr<Object_08A77D80> list, Ptr<Object_08A77D80_1> item_pointer)) {
    GT_FRAME(0x50u);
    const auto require = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    if (call_virtual(game, list, 0x78u, {list}).v0 != 0u) {
        u32 item = item_pointer->item;
        require(item, text_08CB0E38);
        const u32 count = call_virtual(game, item, 0x7Cu, {item}).v0;
        const u32 after_prepare = call_virtual(game, list, 0x80u, {list, count}).v0;
        if (count == 0u) return after_prepare;
        GT_LOCAL(u32, value, 8u);
        u32 index = 0u;
        u32 last = 0u;
        do {
            const u32 store = list->f0->f88;
            item = item_pointer->item;
            require(item, text_08CB0E38);
            call_virtual(game, item, 0x84u, {address_of(value), item, index});
            call_pointer(game, store, {list, index, address_of(value)});
            ++index;
            last = gt_core_holder_destroy(game, &value);
        } while (count != index);
        return last;
    }
    if (call_virtual(game, list, 0x90u, {list}).v0 == 0u) return 0u;
    u32 item = item_pointer->item;
    require(item, text_08CB0E38);
    GT_LOCAL(u32, first, 0xCu);
    GT_LOCAL(u32, second, 0x10u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, scratch, 0u);
    call_virtual(game, item, 0xA8u, {address_of(first), item});
    for (;;) {
        Ptr<Object_08A77D80_record> record = first;
        require(record, text_08CB0E90);
        Ptr<Object_08A77D80_member> member = record->member;
        if (call_virtual(game, member, 8u, {member}).v0 == 0u) {
            return gt_core_holder_destroy(game, &first);
        }
        call_virtual(game, member, 0xCu, {member});
        record = first;
        require(record, text_08CB0E90);
        Holder_copy_3(game, address_of(second), address_of(record->member->f4));
        const u32 store = list->f0->fA0;
        item = second;
        require(item, text_08CB0E38);
        call_virtual(game, item, 0x84u, {address_of(text), item, 0u});
        item = second;
        require(item, text_08CB0E38);
        call_virtual(game, item, 0x84u, {address_of(scratch), item, 1u});
        call_pointer(game, store, {list, address_of(text), address_of(scratch)});
        gt_core_holder_destroy(game, &scratch);
        gt_core_holder_destroy(game, &text);
        gt_core_holder_destroy(game, &second);
    }
}

} // namespace gt::game
