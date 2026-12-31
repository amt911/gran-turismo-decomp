// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void copy_pair(Game &game, u32 to, u32 from) {
    const u32 low = word(game, from);
    const u32 high = word(game, from + 4u);
    put(game, to, low);
    put(game, to + 4u, high);
}
// Copies two value pairs (source, source - 8) into the frame (copy, copy - 8) and registers them under `name`.
static void add_with_pairs(Game &game, void (*add)(Game &, u32, u32, u32, u32), u32 object, u32 name, u32 copy, u32 source) {
    copy_pair(game, copy, source);
    copy_pair(game, copy - 8u, source - 8u);
    add(game, object, name, copy, copy - 8u);
}

} // namespace

// Sets up the object: runs its virtual at +0x108, replaces the weak reference at +0x38, then registers its named
// entries (value pairs, handler pairs and single handlers) one by one.
GT_FUNCTION(0x089D31C0u, mListBox_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x1D0u);
    GT_LOCAL(Object_08C034DC_2, local_88, 0x88u);
    GT_LOCAL(Object_08C0333C_2, local_190, 0x190u);
    const u32 text = frame.at(4u);
    const u32 setup = object->method_table->registration_method;
    String_from_text(game, text, text_08CA69B8, frame.at(1u));
    call_pointer(game, setup, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
    }

    const Ptr<Object_08808D54> linked = mScrollRange_the_class(game);
    if (linked != 0u) gt_core_object_retain_weak(game, linked);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, linked);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089D0BA0u);

    add_with_pairs(game, func_08C03728, object, text_08CA6A64, frame.at(0x1A0u), method_08C8CF98);

    copy_pair(game, address_of(local_190), method_08C8CF88);
    register_mlistbox_bound_method(game, object, text_08CA6A70, &local_190, 0u);

    add_with_pairs(game, func_08C03728, object, text_08CA6A84, frame.at(0x188u), method_08C8CF80);
    add_with_pairs(game, func_08C03728, object, text_08CA67CC, frame.at(0x178u), method_08C8CF70);
    add_with_pairs(game, func_08C03728, object, text_08CA67D8, frame.at(0x168u), method_08C8CF60);
    add_with_pairs(game, register_member_binding_2, object, text_08CA67E4, frame.at(0x158u), method_08C8CF50);
    add_with_pairs(game, register_member_binding_2, object, text_08CA67F8, frame.at(0x148u), method_08C8CF40);
    add_with_pairs(game, register_member_binding_2, object, text_08CA6804, frame.at(0x138u), method_08C8CF30);
    add_with_pairs(game, func_08C031D8, object, text_08CA6838, frame.at(0x128u), method_08C8CF20);
    add_with_pairs(game, func_08C031D8, object, text_08CA6848, frame.at(0x118u), method_08C8CF10);
    add_with_pairs(game, func_08C031D8, object, text_08CA6850, frame.at(0x108u), method_08C8CF00);
    add_with_pairs(game, func_08C031D8, object, text_08CA686C, frame.at(0xF8u), method_08C8CEF0);
    add_with_pairs(game, func_08C031D8, object, text_08CA687C, frame.at(0xE8u), method_08C8CEE0);

    register_attribute(game, object, text_08CA6890, 0x089D0BE0u, 0x089D0BE0u);

    add_with_pairs(game, func_08C031D8, object, text_08CA6858, frame.at(0xD8u), method_08C8CED0);
    add_with_pairs(game, register_member_binding_2, object, text_08CA6810, frame.at(0xC8u), method_08C8CEC0);
    add_with_pairs(game, register_member_binding_2, object, text_08CA6820, frame.at(0xB8u), method_08C8CEB0);
    add_with_pairs(game, register_member_binding_2, object, text_08CA682C, frame.at(0xA8u), method_08C8CEA0);
    copy_pair(game, frame.at(0x98u), method_08C8CE90);
    copy_pair(game, frame.at(0x90u), method_08C8CE88);
    register_member_binding(game, object, text_08CA68A4, frame.at(0x98u), frame.at(0x90u));

    register_attribute(game, object, text_08CA6A90, 0x089D2EC4u, 0x089D2EC4u);
    register_attribute(game, object, text_08CA6AA0, 0x089D2FCCu, 0x089D2FCCu);
    register_attribute(game, object, text_08CA6AB0, 0x089D30D4u, 0x089D30D4u);

    static constexpr u32 handlers[][2] = {
        {text_08CA6AC0, 0x089D0D4Cu}, {text_08CA6ACC, 0x089D0E28u}, {text_08CA6AD8, 0x089CDD40u}, {text_08CA6AE8, 0x089D0F04u},
        {text_08CA6AF8, 0x089D02B8u}, {text_08CA6B08, 0x089D0F94u}, {text_08CA6B18, 0x089CF6D4u}, {text_08CA6B28, 0x089D1118u},
        {text_08CA6B38, 0x089CEEBCu}, {text_08CA6B48, 0x089D11E4u}, {text_08CA6B5C, 0x089CED30u}, {text_08CA6B70, 0x089D12B0u},
        {text_08CA6B84, 0x089CEBA4u}, {text_08CA6B98, 0x089D137Cu}, {text_08CA6BA8, 0x089CEA18u}, {text_08CA6BB8, 0x089D1448u},
        {text_08CA6BC8, 0x089CE750u}, {text_08CA6BD8, 0x089D1514u}, {text_08CA6BEC, 0x089CE5C4u}, {text_08CA6C00, 0x089CFDA0u},
        {text_08CA6C10, 0x089CF2B0u},
    };
    for (const auto &entry : handlers) register_native_method(game, object, entry[0], entry[1]);

    copy_pair(game, address_of(local_88), method_08C8CE80);
    bind_mlistbox_native_method(game, object, text_08CA6C20, &local_88);

    register_attribute(game, object, text_08CA68B4, 0x089D15E0u, 0x089D15E0u);

    add_with_pairs(game, register_member_binding_2, object, text_08CA68C4, frame.at(0x80u), method_08C8CE78);
    add_with_pairs(game, register_member_binding_2, object, text_08CA68D0, frame.at(0x70u), method_08C8CE68);
    add_with_pairs(game, register_member_binding_2, object, text_08CA68DC, frame.at(0x60u), method_08C8CE58);
    add_with_pairs(game, register_member_binding_2, object, text_08CA68EC, frame.at(0x50u), method_08C8CE48);
    add_with_pairs(game, register_member_binding_2, object, text_08CA6C2C, frame.at(0x40u), method_08C8CE38);
    add_with_pairs(game, func_08C031D8, object, text_08CA68FC, frame.at(0x30u), method_08C8CE28);
    add_with_pairs(game, register_member_binding_2, object, text_08CA690C, frame.at(0x20u), method_08C8CE18);

    register_attribute(game, object, text_08CA6C34, 0x089D2FCCu, 0x089D2FCCu);
    register_attribute(game, object, text_08CA6C48, 0x089D30D4u, 0x089D30D4u);

    copy_pair(game, frame.at(0x10u), method_08C8CE08);
    copy_pair(game, frame.at(0x8u), method_08C8CE00);
    return register_member_binding(game, object, text_08CA68A4, frame.at(0x10u), frame.at(0x8u));
}

} // namespace gt::game
