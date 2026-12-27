// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08AB6654u, func_08AB6654, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x70u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CB40B4u, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_08A70C44(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08AB63ACu);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08AB621Cu);
    func_08B87108(game, object, 0x08CB40C4u, 0x08AB6564u);
    func_08C3BA48(game, object, 0x08CB40D0u, copy_constant(game, frame.at(0x58u), 0x08C904A0u));
    func_08C3B8AC(game, object, 0x08CB40DCu, copy_constant(game, frame.at(0x50u), 0x08C90498u));
    func_08C3B710(game, object, 0x08CB40E8u, copy_constant(game, frame.at(0x48u), 0x08C90490u));
    func_08C3B574(game, object, 0x08CB40F0u, copy_constant(game, frame.at(0x40u), 0x08C90488u));
    func_08C3B3D8(game, object, 0x08CB40FCu, copy_constant(game, frame.at(0x38u), 0x08C90480u));
    func_08C3B23C(game, object, 0x08CB4108u, copy_constant(game, frame.at(0x30u), 0x08C90478u));
    func_08C3B0A0(game, object, 0x08CB4114u, copy_constant(game, frame.at(0x28u), 0x08C90470u));
    func_08C3AF04(game, object, 0x08CB4120u, copy_constant(game, frame.at(0x20u), 0x08C90468u));
    func_08C3AD68(game, object, 0x08CB412Cu, copy_constant(game, frame.at(0x18u), 0x08C90460u));
    func_08C3ABCC(game, object, 0x08CB4138u, copy_constant(game, frame.at(0x10u), 0x08C90458u));
    func_08C3AA30(game, object, 0x08CB4144u, copy_constant(game, frame.at(8u), 0x08C90450u));
    return func_08B878E8(game, object, 0x08CB4154u, 0x08AB6414u, 0x08AB6414u);
}

} // namespace gt::game
