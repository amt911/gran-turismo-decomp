// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies the two-word constant at source into a frame slot and gives the slot.
u32 copy_constant(Game &game, u32 destination, u32 source) {
    const u32 low = word(game, source);
    const u32 high = word(game, source + 4u);
    put(game, destination, low);
    put(game, destination + 4u, high);
    return destination;
}

} // namespace

// Script registration of an object: names it through its virtual method, keeps a weak handle at +0x38,
// then registers its methods and the named two-word constants.
GT_FUNCTION(0x08AB6654u, hBinaryReader_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x70u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB40B4, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = hStreamReader_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08AB63ACu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08AB621Cu);
    register_native_method(game, object, text_08CB40C4, 0x08AB6564u);
    func_08C3BA48(game, object, text_08CB40D0, copy_constant(game, frame.at(0x58u), method_08C904A0));
    func_08C3B8AC(game, object, text_08CB40DC, copy_constant(game, frame.at(0x50u), method_08C90498));
    func_08C3B710(game, object, text_08CB40E8, copy_constant(game, frame.at(0x48u), method_08C90490));
    func_08C3B574(game, object, text_08CB40F0, copy_constant(game, frame.at(0x40u), method_08C90488));
    func_08C3B3D8(game, object, text_08CB40FC, copy_constant(game, frame.at(0x38u), method_08C90480));
    func_08C3B23C(game, object, text_08CB4108, copy_constant(game, frame.at(0x30u), method_08C90478));
    func_08C3B0A0(game, object, text_08CB4114, copy_constant(game, frame.at(0x28u), method_08C90470));
    func_08C3AF04(game, object, text_08CB4120, copy_constant(game, frame.at(0x20u), method_08C90468));
    func_08C3AD68(game, object, text_08CB412C, copy_constant(game, frame.at(0x18u), method_08C90460));
    func_08C3ABCC(game, object, text_08CB4138, copy_constant(game, frame.at(0x10u), method_08C90458));
    func_08C3AA30(game, object, text_08CB4144, copy_constant(game, frame.at(8u), method_08C90450));
    return register_attribute(game, object, text_08CB4154, 0x08AB6414u, 0x08AB6414u);
}

} // namespace gt::game
