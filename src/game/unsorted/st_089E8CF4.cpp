// Structured rewrites of functions from 089E8CF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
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
GT_FUNCTION(0x089E8CF4u, mIconBox_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x120u);
    GT_LOCAL(Object_08C0A010_2, local_8, 8u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x100u}, {17u, 0x104u}, {18u, 0x108u}, {19u, 0x10Cu}, {31u, 0x110u}});

    // The object's virtual +0x108 fills a string at frame+4, which is released right away.
    const u32 name_string = frame.at(4u);
    const u32 describe = self->method_table->registration_method;
    String_from_text(game, name_string, text_08CA7A10, frame.at(1u));
    call_address(game, describe, {self, name_string});
    const u32 characters = word(game, name_string);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
    }

    const Ptr<Object_08808D54> listener = mScrollArea_the_class(game);
    if (listener != 0u) gt_core_object_retain_weak(game, listener);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, listener);

    register_method_by_symbol(game, self, &g_method_symbol, 0x089E9504u);

    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, text_08CA7A70, frame.at(0xF8u), method_08C8D7B8, frame.at(0xF0u), method_08C8D7B0);
    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, text_08CA7A7C, frame.at(0xE8u), method_08C8D7A8, frame.at(0xE0u), method_08C8D7A0);
    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, text_08CA78EC, frame.at(0xD8u), method_08C8D798, frame.at(0xD0u), method_08C8D790);
    bind_property_zr907(game.rt, game.ctx, 0x08C09D7Cu, self, text_08CA78F8, frame.at(0xC8u), method_08C8D788, frame.at(0xC0u), method_08C8D780);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA7904, frame.at(0xB8u), method_08C8D778, frame.at(0xB0u), method_08C8D770);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA7918, frame.at(0xA8u), method_08C8D768, frame.at(0xA0u), method_08C8D760);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA7924, frame.at(0x98u), method_08C8D758, frame.at(0x90u), method_08C8D750);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, text_08CA7968, frame.at(0x88u), method_08C8D748, frame.at(0x80u), method_08C8D740);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, text_08CA7978, frame.at(0x78u), method_08C8D738, frame.at(0x70u), method_08C8D730);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, text_08CA7994, frame.at(0x68u), method_08C8D728, frame.at(0x60u), method_08C8D720);
    bind_property_zr907(game.rt, game.ctx, 0x08C09C00u, self, text_08CA7980, frame.at(0x58u), method_08C8D718, frame.at(0x50u), method_08C8D710);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA7930, frame.at(0x48u), method_08C8D708, frame.at(0x40u), method_08C8D700);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA7940, frame.at(0x38u), method_08C8D6F8, frame.at(0x30u), method_08C8D6F0);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA7950, frame.at(0x28u), method_08C8D6E8, frame.at(0x20u), method_08C8D6E0);
    bind_property_zr907(game.rt, game.ctx, 0x08C09A84u, self, text_08CA795C, frame.at(0x18u), method_08C8D6D8, frame.at(0x10u), method_08C8D6D0);

    register_attribute(game, self, text_08CA7A88, 0x089EBB1Cu, 0x089EBB1Cu);
    register_attribute(game, self, text_08CA7A98, 0x089EBC24u, 0x089EBC24u);
    register_attribute(game, self, text_08CA7AA8, 0x089EBD2Cu, 0x089EBD2Cu);
    register_native_method(game, self, text_08CA7AB8, 0x089E9544u);
    register_native_method(game, self, text_08CA7AC4, 0x089E9620u);
    register_native_method(game, self, text_08CA7AD0, 0x089E96FCu);
    register_native_method(game, self, text_08CA7AD8, 0x089E97D8u);
    register_native_method(game, self, text_08CA7AE4, 0x089E6160u);
    register_native_method(game, self, text_08CA7AF4, 0x089E98B4u);
    register_native_method(game, self, text_08CA7B04, 0x089E8894u);
    register_native_method(game, self, text_08CA7B14, 0x089E9944u);
    register_native_method(game, self, text_08CA7B24, 0x089E7A00u);
    register_native_method(game, self, text_08CA7B34, 0x089E9AC8u);
    register_native_method(game, self, text_08CA7B44, 0x089E7630u);
    register_native_method(game, self, text_08CA7B54, 0x089E9B94u);
    register_native_method(game, self, text_08CA7B68, 0x089E7450u);
    register_native_method(game, self, text_08CA7B7C, 0x089E9C60u);
    register_native_method(game, self, text_08CA7B90, 0x089E7270u);
    register_native_method(game, self, text_08CA7BA4, 0x089E9D2Cu);
    register_native_method(game, self, text_08CA7BB4, 0x089E709Cu);
    register_native_method(game, self, text_08CA7BC4, 0x089E9DF8u);
    register_native_method(game, self, text_08CA7BD4, 0x089E6D90u);
    register_native_method(game, self, text_08CA7BE4, 0x089E9EC4u);
    register_native_method(game, self, text_08CA7BF8, 0x089E6BB0u);
    register_native_method(game, self, text_08CA7C0C, 0x089E6460u);
    register_native_method(game, self, text_08CA7C1C, 0x089E6FA0u);
    const u32 method_low = method_08C8D6C8[0u];
    const u32 method_high = g_08C8D6CC;
    local_8.high = method_high;
    local_8.low = method_low;
    func_08C0A010(game, self, text_08CA7C2C, &local_8);
    register_attribute(game, self, text_08CA7C38, 0x089EBB1Cu, 0x089EBB1Cu);
    register_attribute(game, self, text_08CA7C48, 0x089EBC24u, 0x089EBC24u);
    return register_attribute(game, self, text_08CA7C5C, 0x089EBD2Cu, 0x089EBD2Cu);
}

} // namespace gt::game
