// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 holder, u32 tag) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 data = word(game, holder);
    if (data == kEmptyStringRep + 0xCu) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, data - 0xCu);
}

u32 call_name(Game &game, u32 child, u32 out_slot) {
    u32 answer = 0u;
    u32 method_table = 0u;
    method_table = word(game, child);
    answer = word(game, method_table + 0xCu);
    return call_pointer(game, answer, {out_slot, child}).v0;
}

} // namespace

// 0x08A425E4 (out = a0, node = a1, name = a2, depth = a3): serializes `node` into the game string at `out` (v0 = out). The
// name is a game string: when its rep's first word is zero (an empty name) the node is a container and only its children are
// written, each through `name = child->slot 0xC`, get_entry_or_empty(node, name) and serialize_items_to_xml(found, name, depth + 1).
// With a name, `depth` spaces of indentation are built at the frame +0x54 and moved into the holder at +0x48 (only when
// depth > 0), then "<" + name, then every attribute of collect_names_into_array(node): " " + name, "=\"", its value
// (get_attribute(node, name)->+0x44) and "\""; then, if the node's own value (+0x44) or its children (collect_keys_into_array) are
// not empty, ">", the value, and one recursive write per child (with "\n" after the value and the indentation before the
// closing tag when there are children) followed by "</" + name + ">\n"; when both are empty, " />\n" instead. Every
// temporary string is released through its use count, and the "HObject" / "MDomNodeList" / "MDomNode" / "HArray" checks are
// gt_core_null_object_check calls (a `jr ra` stub in this build, so the code continues with the null pointer, as the original does).
GT_FUNCTION(0x08A425E4u, serialize_to_xml, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A40FB0_1> node, Ptr<u32> name, u32 depth)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0xE0u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08B88F44, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(Object_08A42370, local_1C, 0x1Cu);
    GT_LOCAL(Object_08B88F44, local_20, 0x20u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(Object_08B88F44, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(Object_08B88F44, local_34, 0x34u);
    GT_LOCAL(Object_08B85EB8, local_3C, 0x3Cu);
    *out = kEmptyStringRep + 0xCu;
    put(game, frame.at(0xA0u), name);   // the original spills a2 / a3 to the frame at entry
    put(game, frame.at(0xA4u), depth);
    // The child/attribute list at `holder` (its words +0x14 / +0x18 bound the pointer array); a null holder is reported and
    // then read as one, as the original does.
    const auto array = [&](Ptr<u32> holder) -> u32 {
        if (*holder == 0u) (void)gt_core_null_object_check(game);
        return *holder;
    };
    const auto count = [&](Ptr<u32> holder) -> u32 {
        const Ptr<Object_08A425E4_list> list = array(holder);
        return (list->end - list->begin) >> 2;
    };
    const auto element = [&](Ptr<u32> holder, u32 i) -> u32 { return word(game, word(game, array(holder) + 0x14u) + 4u * i); };
    if (word(game, *name - 0xCu) == 0u) {
        // A container: its children are written in order, each through the list the shared node holds under its name.
        GT_LOCAL(u32, children, 0x4Cu);
        collect_keys_into_array(game, &children, node);
        GT_LOCAL(u32, names, 0x48u);
        GT_LOCAL(u32, shared, 0x40u);
        GT_LOCAL(Object_08A42370, fragment, 0x44u);
        for (u32 i = 0u; i < count(&children); ++i) {
            const u32 child = element(&children, i);
            if (child == 0u) (void)gt_core_null_object_check(game);
            call_name(game, child, address_of(names));
            get_entry_or_empty(game, &shared, node, address_of(names));
            const Ptr<Object_08A40BF8> found = shared;
            if (found == 0u) (void)gt_core_null_object_check(game);
            serialize_items_to_xml(game, &fragment, found, &names, word(game, frame.at(0xA4u)) + 1u);
            append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&fragment));
            release_string(game, address_of(fragment), frame.at(0xEu));
            gt_core_holder_destroy(game, &shared);
            release_string(game, address_of(names), frame.at(0xDu));
        }
        gt_core_holder_destroy(game, &children);
        return;
    }
    // The indentation: depth spaces, built in the 0x40-byte buffer at +0x54 and moved into the holder at +0x48.
    GT_LOCAL(u32, indent, 0x48u);
    indent = kEmptyStringRep + 0xCu;
    if (static_cast<s32>(depth) > 0) {
        const u32 spaces = frame.at(0x54u);
        gt_libc_memset(game, spaces, 0x20u, 0x40u);
        put8(game, spaces + word(game, frame.at(0xA4u)), 0u);
        String_from_text(game, &local_3C, spaces, frame.at(0xFu));
        String_assign(game, &indent, pointer_cast<u32>(&local_3C));
        release_string(game, address_of(local_3C), frame.at(0xCu));
    }
    append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&indent));
    // The opening tag.
    GT_LOCAL(Object_08B89054_1, opening, 0x38u);
    concatenate_text_and_string(game, pointer_cast<u32>(&opening), table_xml_opening_text, word(game, frame.at(0xA0u)));
    append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), &opening);
    release_string(game, address_of(opening), frame.at(0xBu));
    // The attributes: name, "=\"", value, "\"".
    GT_LOCAL(u32, attrs, 0x4Cu);
    collect_names_into_array(game, &attrs, node);
    for (u32 i = 0u; i < count(&attrs); ++i) {
        const u32 attribute = element(&attrs, i);
        if (attribute == 0u) (void)gt_core_null_object_check(game);
        call_name(game, attribute, frame.at(0x54u));
        concatenate_text_and_string(game, &local_30, table_xml_local_text, frame.at(0x54u));
        String_copy(game, &local_34, &local_30);
        String_append_text(game, pointer_cast<Object_08BEED1C>(&local_34), text_08CADD10, 2u);
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&local_34));
        release_string(game, address_of(local_34), frame.at(0xAu));
        release_string(game, address_of(local_30), frame.at(9u));
        get_attribute(game, address_of(local_28), node, frame.at(0x54u));
        const Ptr<Object_08A425E4_value> value = local_28;
        if (value == 0u) (void)gt_core_null_object_check(game);
        String_copy(game, &local_2C, address_of(value->text));
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&local_2C));
        release_string(game, address_of(local_2C), frame.at(8u));
        gt_core_holder_destroy(game, &local_28);
        String_append_text(game, pointer_cast<Object_08BEED1C>(out), table_xml_output_text_1, 1u);
        release_string(game, frame.at(0x54u), frame.at(7u));
    }
    // The value and the children decide whether the tag opens or closes itself.
    GT_LOCAL(u32, kids, 0x50u);
    const Ptr<u32> member = address_of(node->f44);
    collect_keys_into_array(game, &kids, node);
    String_copy(game, frame.at(0x24u), member);
    bool content = word(game, word(game, frame.at(0x24u)) - 0xCu) != 0u;
    if (!content) content = count(&kids) != 0u;
    release_string(game, frame.at(0x24u), frame.at(6u));
    if (!content) {
        String_append_text(game, pointer_cast<Object_08BEED1C>(out), text_08CADD28, 4u);
    } else {
        String_append_text(game, pointer_cast<Object_08BEED1C>(out), table_xml_output_text_2, 1u);
        String_copy(game, &local_20, member);
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&local_20));
        release_string(game, address_of(local_20), frame.at(5u));
        if (count(&kids) != 0u) (void)String_append_text(game, pointer_cast<Object_08BEED1C>(out), table_xml_output_text_3, 1u);
        for (u32 i = 0u; i < count(&kids); ++i) {
            const u32 child = element(&kids, i);
            if (child == 0u) (void)gt_core_null_object_check(game);
            call_name(game, child, frame.at(0x54u));
            get_entry_or_empty(game, &local_18, node, frame.at(0x54u));
            const Ptr<Object_08A40BF8> found = local_18;
            if (found == 0u) (void)gt_core_null_object_check(game);
            serialize_items_to_xml(game, &local_1C, found, frame.at(0x54u), word(game, frame.at(0xA4u)) + 1u);
            append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&local_1C));
            release_string(game, address_of(local_1C), frame.at(4u));
            gt_core_holder_destroy(game, &local_18);
            release_string(game, frame.at(0x54u), frame.at(3u));
        }
        if (count(&kids) != 0u) (void)append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&indent));
        concatenate_text_and_string(game, &local_10, text_08CADD20, word(game, frame.at(0xA0u)));
        String_copy(game, &local_14, &local_10);
        String_append_text(game, pointer_cast<Object_08BEED1C>(&local_14), text_08CADD24, 2u);
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(&local_14));
        release_string(game, address_of(local_14), frame.at(2u));
        release_string(game, address_of(local_10), frame.at(1u));
    }
    gt_core_holder_destroy(game, &kids);
    gt_core_holder_destroy(game, &attrs);
    release_string(game, address_of(indent), frame.at(0u));
}

} // namespace gt::game
