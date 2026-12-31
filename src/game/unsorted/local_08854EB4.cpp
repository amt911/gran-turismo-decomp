// Functions that share the helpers of this file.
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Frees a reference-counted string block unless it is the shared empty string.
void release_string_018(Game &game, u32 text) {
    const u32 characters = word(game, text);
    const u32 block = characters - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, block);
}

} // namespace

// Script binding setup of the class object: names it, keeps a weak reference to the class at +0x38 and registers
// its attributes and methods.
GT_FUNCTION(0x08854EB4u, mCarParameter_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, name, 4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, &name, text_08C9E188, frame.at(1u));
    call_pointer(game, set_name, {object, address_of(name)});
    release_string_018(game, address_of(name));

    const Ptr<Object_08808D54> parent = hObject_the_class(game);
    if (parent != 0u) gt_core_object_retain_weak(game, parent);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, parent);

    const auto method = [&](u32 label, u32 handler) { register_native_method(game, object, label, handler); };
    const auto accessor = [&](u32 label, u32 handler) { register_attribute(game, object, label, handler, handler); };

    register_method_by_symbol(game, object, &g_method_symbol, 0x08855698u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08858090u);
    method(text_08C9E1C4, 0x088556D8u);
    method(text_08C9E1D0, 0x088548B0u);
    register_named_method(game, object, text_08C9E1D8, 0x0885576Cu);
    method(text_08C9E1E0, 0x08854908u);
    method(text_08C9E1EC, 0x088549C4u);
    method(text_08C9E200, 0x088557B4u);
    method(text_08C9E20C, 0x088558F8u);
    method(text_08C9E218, 0x08855990u);
    method(text_08C9E224, 0x08855B74u);
    method(text_08C9E234, 0x08854A78u);
    method(text_08C9E248, 0x08854ACCu);
    method(text_08C9E258, 0x08855C68u);
    method(text_08C9E26C, 0x08855D78u);
    method(text_08C9E284, 0x08855E54u);
    method(text_08C9E298, 0x08855F30u);
    method(text_08C9E2A8, 0x088554D8u);
    method(text_08C9E2BC, 0x0885600Cu);
    accessor(text_08C9E2CC, 0x088560B8u);
    accessor(text_08C9E2D4, 0x088561B0u);
    accessor(text_08C9E2DC, 0x088562A8u);
    accessor(text_08C9E2EC, 0x088563A0u);
    method(text_08C9E2F4, 0x088564B0u);
    register_attribute_with_one_handler(game, object, text_08C9E300, 0x08856544u, 0u);
    accessor(text_08C9E310, 0x088565D8u);
    method(text_08C9E320, 0x08854B20u);
    method(text_08C9E338, 0x08854B74u);
    method(text_08C9E344, 0x08854BC8u);
    method(text_08C9E34C, 0x088566E8u);
    method(text_08C9E358, 0x088567F4u);
    method(text_08C9E368, 0x088569CCu);
    method(text_08C9E374, 0x08856AD8u);
    method(text_08C9E384, 0x08856CB0u);
    method(text_08C9E390, 0x08856D40u);
    method(text_08C9E3A0, 0x08856E5Cu);
    accessor(text_08C9E3A8, 0x08856EF8u);
    accessor(text_08C9E3B8, 0x08856FF8u);
    accessor(text_08C9E3CC, 0x088570F8u);
    accessor(text_08C9E3E0, 0x088571F8u);
    accessor(text_08C9E3F0, 0x088572F8u);
    method(text_08C9E410, 0x08854C1Cu);
    accessor(text_08C9E420, 0x088573F8u);
    method(text_08C9E42C, 0x088574F0u);
    method(text_08C9E438, 0x08857584u);
    method(text_08C9E448, 0x08857618u);
    method(text_08C9E45C, 0x0885765Cu);
    method(text_08C9E46C, 0x08857704u);
    method(text_08C9E480, 0x08857798u);
    method(text_08C9E48C, 0x088578B0u);
    method(text_08C9E494, 0x0885794Cu);
    method(text_08C9E4A0, 0x088579E8u);
    method(text_08C9E4B8, 0x088579E8u);
    method(text_08C9E4C0, 0x08857A78u);
    register_script_members(game, object);
    return register_native_method(game, object, text_08C9E4CC, 0x0885468Cu);
}

} // namespace gt::game
