// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08836544u, func_08836544, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = self->f0->f108;
    func_08B85EB8(game, name_string, 0x08C9B7B8u, frame.at(1u));
    call_pointer(game, base_setup, {self, name_string});
    const u32 data = word(game, name_string);
    const u32 rep = data - 12u;
    if (rep != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, rep);
    }
    const Ptr<Object_08808D54> held = func_08A76A94(game);
    if (held != 0u) gt_core_object_retain_weak(game, held);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, held);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08835DDCu);
    const auto method = [&](Ptr<u8> name, u32 code) { func_08B878E8(game, self, name, code, code); };
    const auto property = [&](Ptr<u8> name, u32 code) { func_08B86FB0(game, self, name, code); };
    property(0x08C9B810u, 0x088359E0u);
    property(0x08C9B82Cu, 0x0883728Cu);
    property(0x08C9B840u, 0x0883712Cu);
    method(0x08C9B854u, 0x08835C58u);
    method(0x08C9B85Cu, 0x08835E1Cu);
    method(0x08C9B86Cu, 0x08835F04u);
    method(0x08C9B87Cu, 0x08835F8Cu);
    method(0x08C9B88Cu, 0x08836014u);
    method(0x08C9B8A4u, 0x0883609Cu);
    method(0x08C9B8BCu, 0x088362A0u);
    method(0x08C9B8CCu, 0x08836538u);
    method(0x08C9B8DCu, 0x08836294u);
    method(0x08C9B8ECu, 0x0883652Cu);
    method(0x08C9B8FCu, 0x08837120u);
    method(0x08C9B90Cu, 0x08836288u);
    method(0x08C9B920u, 0x08836520u);
    method(0x08C9B934u, 0x0883627Cu);
    method(0x08C9B948u, 0x08836514u);
    method(0x08C9B95Cu, 0x08837114u);
    return func_08B86FB0(game, self, 0x08C9B970u, 0x08836844u);
}

// Registers the script methods and properties of one object class after building its base name; self is the object.
GT_FUNCTION(0x08A22E38u, func_08A22E38, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const u32 name_string = frame.at(4u);
    const u32 base_setup = self->f0->f108;
    func_08B85EB8(game, name_string, 0x08CAAA84u, frame.at(1u));
    call_pointer(game, base_setup, {self, name_string});
    const u32 data = word(game, name_string);
    const u32 rep = data - 12u;
    if (rep != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, rep);
    }
    const Ptr<Object_08808D54> held = func_08A76A94(game);
    if (held != 0u) gt_core_object_retain_weak(game, held);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, held);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A2240Cu);
    const auto method = [&](Ptr<u8> name, u32 code) { func_08B878E8(game, self, name, code, code); };
    const auto property = [&](Ptr<u8> name, u32 code) { func_08B87108(game, self, name, code); };
    method(0x08CAAADCu, 0x08A224C8u);
    method(0x08CAAAF0u, 0x08A225B0u);
    method(0x08CAAB08u, 0x08A22698u);
    method(0x08CAAB1Cu, 0x08A22210u);
    method(0x08CAAB30u, 0x08A22780u);
    method(0x08CAAB4Cu, 0x08A22868u);
    method(0x08CAAB5Cu, 0x08A22950u);
    method(0x08CAAB6Cu, 0x08A22A38u);
    method(0x08CAAB80u, 0x08A22B20u);
    method(0x08CAAB94u, 0x08A22C08u);
    property(0x08CAABA4u, 0x08A22090u);
    method(0x08CAABB8u, 0x08A235F8u);
    method(0x08CAABC8u, 0x08A22E28u);
    method(0x08CAABDCu, 0x08A22E18u);
    method(0x08CAABF0u, 0x08A22E08u);
    property(0x08CAAC04u, 0x08A233B0u);
    property(0x08CAAC1Cu, 0x08A23118u);
    property(0x08CAAC34u, 0x08A21ED4u);
    return func_08B87108(game, self, 0x08CAAC3Cu, 0x08A21EDCu);
}

} // namespace gt::game
