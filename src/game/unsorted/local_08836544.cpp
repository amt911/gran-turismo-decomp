// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Registers the script methods and properties of another object class; self is the object.
GT_FUNCTION(0x08836544u, mRaceSound_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = self->method_table->registration_method;
    String_from_text(game, name_string, text_08C9B7B8, frame.at(1u));
    call_pointer(game, base_setup, {self, name_string});
    const u32 data = word(game, name_string);
    const u32 rep = data - 12u;
    if (rep != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
    }
    const Ptr<Object_08808D54> held = hObject_the_class(game);
    if (held != 0u) gt_core_object_retain_weak(game, held);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, held);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08835DDCu);
    const auto method = [&](u32 name, u32 code) { register_attribute(game, self, name, code, code); };
    const auto property = [&](u32 name, u32 code) { register_named_method(game, self, name, code); };
    property(text_08C9B810, 0x088359E0u);
    property(text_08C9B82C, 0x0883728Cu);
    property(text_08C9B840, 0x0883712Cu);
    method(text_08C9B854, 0x08835C58u);
    method(text_08C9B85C, 0x08835E1Cu);
    method(text_08C9B86C, 0x08835F04u);
    method(text_08C9B87C, 0x08835F8Cu);
    method(text_08C9B88C, 0x08836014u);
    method(text_08C9B8A4, 0x0883609Cu);
    method(text_08C9B8BC, 0x088362A0u);
    method(text_08C9B8CC, 0x08836538u);
    method(text_08C9B8DC, 0x08836294u);
    method(text_08C9B8EC, 0x0883652Cu);
    method(text_08C9B8FC, 0x08837120u);
    method(text_08C9B90C, 0x08836288u);
    method(text_08C9B920, 0x08836520u);
    method(text_08C9B934, 0x0883627Cu);
    method(text_08C9B948, 0x08836514u);
    method(text_08C9B95C, 0x08837114u);
    return register_named_method(game, self, text_08C9B970, 0x08836844u);
}

// Registers the script methods and properties of one object class after building its base name; self is the object.
GT_FUNCTION(0x08A22E38u, mSoundContext_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = self->method_table->registration_method;
    String_from_text(game, name_string, text_08CAAA84, frame.at(1u));
    call_pointer(game, base_setup, {self, name_string});
    const u32 data = word(game, name_string);
    const u32 rep = data - 12u;
    if (rep != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
    }
    const Ptr<Object_08808D54> held = hObject_the_class(game);
    if (held != 0u) gt_core_object_retain_weak(game, held);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, held);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A2240Cu);
    const auto method = [&](u32 name, u32 code) { register_attribute(game, self, name, code, code); };
    const auto property = [&](u32 name, u32 code) { register_native_method(game, self, name, code); };
    method(text_08CAAADC, 0x08A224C8u);
    method(text_08CAAAF0, 0x08A225B0u);
    method(text_08CAAB08, 0x08A22698u);
    method(text_08CAAB1C, 0x08A22210u);
    method(text_08CAAB30, 0x08A22780u);
    method(text_08CAAB4C, 0x08A22868u);
    method(text_08CAAB5C, 0x08A22950u);
    method(text_08CAAB6C, 0x08A22A38u);
    method(text_08CAAB80, 0x08A22B20u);
    method(text_08CAAB94, 0x08A22C08u);
    property(text_08CAABA4, 0x08A22090u);
    method(text_08CAABB8, 0x08A235F8u);
    method(text_08CAABC8, 0x08A22E28u);
    method(text_08CAABDC, 0x08A22E18u);
    method(text_08CAABF0, 0x08A22E08u);
    property(text_08CAAC04, 0x08A233B0u);
    property(text_08CAAC1C, 0x08A23118u);
    property(text_08CAAC34, 0x08A21ED4u);
    return register_native_method(game, self, text_08CAAC3C, 0x08A21EDCu);
}

} // namespace gt::game
