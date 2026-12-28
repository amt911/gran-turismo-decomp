// Structured rewrites of functions from 089E8CF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E8CF4 {

using namespace gt::game::structured;

namespace {

// Hands a script binding two member descriptors (8-byte pairs), each copied to the stack first.
static void bind_property_zr907(Runtime &rt, AllegrexContext &ctx, u32 registrar, u32 object, u32 name, u32 getter_copy, u32 getter,
                                u32 setter_copy, u32 setter) {
    const u32 getter_low = word(rt, getter);
    const u32 getter_high = word(rt, getter + 4u);
    const u32 setter_low = word(rt, setter);
    const u32 setter_high = word(rt, setter + 4u);
    put(rt, getter_copy, getter_low);
    put(rt, getter_copy + 4u, getter_high);
    put(rt, setter_copy, setter_low);
    put(rt, setter_copy + 4u, setter_high);
    call(rt, ctx, registrar, {object, name, getter_copy, setter_copy, getter_high, setter_high});
}

} // namespace

} // namespace st_089E8CF4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E8CF4;

// Script-binding setup of an object (a0): registers its class, replaces the weak reference at +0x38, then binds its
// properties and methods by name.
GT_FUNCTION(0x089E8CF4u, func_089E8CF4, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x120u);
    GT_LOCAL(Object_08C0A010_2, local_8, 8u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x100u}, {17u, 0x104u}, {18u, 0x108u}, {19u, 0x10Cu}, {31u, 0x110u}});

    // The object's virtual +0x108 fills a string at frame+4, which is released right away.
    const u32 name_string = frame.at(4u);
    const u32 describe = self->f0->f108;
    func_08B85EB8(game, name_string, 0x08CA7A10u, frame.at(1u));
    call_address(game, describe, {self, name_string});
    const u32 characters = word(game, name_string);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header);
        }
    }

    const Ptr<Object_08808D54> listener = func_0899A8EC(game);
    if (listener != 0u) gt_core_object_retain_weak(game, listener);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, listener);

    func_08B8850C(game, self, 0x08CF6F14u, 0x089E9504u);

    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, 0x08CA7A70u, frame.at(0xF8u), 0x08C8D7B8u, frame.at(0xF0u), 0x08C8D7B0u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, 0x08CA7A7Cu, frame.at(0xE8u), 0x08C8D7A8u, frame.at(0xE0u), 0x08C8D7A0u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, 0x08CA78ECu, frame.at(0xD8u), 0x08C8D798u, frame.at(0xD0u), 0x08C8D790u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, 0x08CA78F8u, frame.at(0xC8u), 0x08C8D788u, frame.at(0xC0u), 0x08C8D780u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA7904u, frame.at(0xB8u), 0x08C8D778u, frame.at(0xB0u), 0x08C8D770u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA7918u, frame.at(0xA8u), 0x08C8D768u, frame.at(0xA0u), 0x08C8D760u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA7924u, frame.at(0x98u), 0x08C8D758u, frame.at(0x90u), 0x08C8D750u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, 0x08CA7968u, frame.at(0x88u), 0x08C8D748u, frame.at(0x80u), 0x08C8D740u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, 0x08CA7978u, frame.at(0x78u), 0x08C8D738u, frame.at(0x70u), 0x08C8D730u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, 0x08CA7994u, frame.at(0x68u), 0x08C8D728u, frame.at(0x60u), 0x08C8D720u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, 0x08CA7980u, frame.at(0x58u), 0x08C8D718u, frame.at(0x50u), 0x08C8D710u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA7930u, frame.at(0x48u), 0x08C8D708u, frame.at(0x40u), 0x08C8D700u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA7940u, frame.at(0x38u), 0x08C8D6F8u, frame.at(0x30u), 0x08C8D6F0u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA7950u, frame.at(0x28u), 0x08C8D6E8u, frame.at(0x20u), 0x08C8D6E0u);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, 0x08CA795Cu, frame.at(0x18u), 0x08C8D6D8u, frame.at(0x10u), 0x08C8D6D0u);

    func_08B878E8(game, self, 0x08CA7A88u, 0x089EBB1Cu, 0x089EBB1Cu);
    func_08B878E8(game, self, 0x08CA7A98u, 0x089EBC24u, 0x089EBC24u);
    func_08B878E8(game, self, 0x08CA7AA8u, 0x089EBD2Cu, 0x089EBD2Cu);
    func_08B87108(game, self, 0x08CA7AB8u, 0x089E9544u);
    func_08B87108(game, self, 0x08CA7AC4u, 0x089E9620u);
    func_08B87108(game, self, 0x08CA7AD0u, 0x089E96FCu);
    func_08B87108(game, self, 0x08CA7AD8u, 0x089E97D8u);
    func_08B87108(game, self, 0x08CA7AE4u, 0x089E6160u);
    func_08B87108(game, self, 0x08CA7AF4u, 0x089E98B4u);
    func_08B87108(game, self, 0x08CA7B04u, 0x089E8894u);
    func_08B87108(game, self, 0x08CA7B14u, 0x089E9944u);
    func_08B87108(game, self, 0x08CA7B24u, 0x089E7A00u);
    func_08B87108(game, self, 0x08CA7B34u, 0x089E9AC8u);
    func_08B87108(game, self, 0x08CA7B44u, 0x089E7630u);
    func_08B87108(game, self, 0x08CA7B54u, 0x089E9B94u);
    func_08B87108(game, self, 0x08CA7B68u, 0x089E7450u);
    func_08B87108(game, self, 0x08CA7B7Cu, 0x089E9C60u);
    func_08B87108(game, self, 0x08CA7B90u, 0x089E7270u);
    func_08B87108(game, self, 0x08CA7BA4u, 0x089E9D2Cu);
    func_08B87108(game, self, 0x08CA7BB4u, 0x089E709Cu);
    func_08B87108(game, self, 0x08CA7BC4u, 0x089E9DF8u);
    func_08B87108(game, self, 0x08CA7BD4u, 0x089E6D90u);
    func_08B87108(game, self, 0x08CA7BE4u, 0x089E9EC4u);
    func_08B87108(game, self, 0x08CA7BF8u, 0x089E6BB0u);
    func_08B87108(game, self, 0x08CA7C0Cu, 0x089E6460u);
    func_08B87108(game, self, 0x08CA7C1Cu, 0x089E6FA0u);
    const u32 method_low = word(game, 0x08C8D6C8u);
    const u32 method_high = word(game, 0x08C8D6CCu);
    local_8.f4 = method_high;
    local_8.f0 = method_low;
    func_08C0A010(game, self, 0x08CA7C2Cu, &local_8);
    func_08B878E8(game, self, 0x08CA7C38u, 0x089EBB1Cu, 0x089EBB1Cu);
    func_08B878E8(game, self, 0x08CA7C48u, 0x089EBC24u, 0x089EBC24u);
    return func_08B878E8(game, self, 0x08CA7C5Cu, 0x089EBD2Cu, 0x089EBD2Cu);
}

} // namespace gt::game
