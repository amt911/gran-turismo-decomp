// Functions that share the helpers of this file.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies an 8-byte value from `from` to `to`.
void copy_value(Game &game, u32 from, u32 to) {
    const u32 low = word(game, from);
    const u32 high = word(game, from + 4u);
    put(game, to, low);
    put(game, to + 4u, high);
}

} // namespace

// Sets up `object`: runs its virtual +0x108 with a temporary string, stores a new weakly held handle at +0x38, then registers two
// handlers and seven named members, each given by an 8-byte value.
GT_FUNCTION(0x08A957C4u, hByteData_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08C2D1E8_2, local_8, 8u);
    GT_LOCAL(Object_08C2D1E8_2, local_10, 0x10u);
    GT_LOCAL(Object_08C2D1E8_2, local_18, 0x18u);
    GT_LOCAL(Object_08C2D384_2, local_20, 0x20u);
    GT_LOCAL(Object_08C2D520_2, local_28, 0x28u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB21BC, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A955F8u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A94DE0u);

    // Two members take a pair of 8-byte values each, passed by address.
    copy_value(game, method_08C8F80C, frame.at(0x48u));
    copy_value(game, method_08C8F804, frame.at(0x40u));
    register_h(game, object, text_08CB21C8, frame.at(0x48u), frame.at(0x40u));
    copy_value(game, method_08C8F7FC, frame.at(0x38u));
    copy_value(game, method_08C8F7F4, frame.at(0x30u));
    register_h(game, object, text_08CB21D0, frame.at(0x38u), frame.at(0x30u));

    // The rest take one value by address.
    copy_value(game, method_08C8F7EC, address_of(local_28));
    add_native_method_with_pair(game, object, text_08CB21D8, &local_28);
    copy_value(game, method_08C8F7E4, address_of(local_20));
    register_byte_data_member_pair(game, object, text_08CB21E0, &local_20);
    copy_value(game, method_08C8F7DC, address_of(local_18));
    create_method_node_with_pair(game, object, table_08CF6FD0, &local_18);
    copy_value(game, method_08C8F7D4, address_of(local_10));
    create_method_node_with_pair(game, object, table_08CF6FC0, &local_10);
    copy_value(game, method_08C8F7CC, address_of(local_8));
    return create_method_node_with_pair(game, object, table_08CF6F9C, &local_8);
}

} // namespace gt::game
