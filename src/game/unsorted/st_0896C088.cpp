// Structured rewrites of functions from 0896C088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896C088 {

using namespace gt::game::structured;

namespace {

// An 8-byte member descriptor from the constant data, copied to the stack.
static void copy_member_465(Runtime &rt, u32 to, u32 from) {
    const u32 low = word(rt, from);
    const u32 high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}
// Registers a property with two member descriptors (at member and member - 8), passed in stack copies at slot and slot - 8.
static void bind_property_465(Runtime &rt, AllegrexContext &ctx, u32 binder, u32 object, u32 name, u32 member, u32 slot) {
    copy_member_465(rt, slot, member);
    copy_member_465(rt, slot - 8u, member - 8u);
    call(rt, ctx, binder, {object, name, slot, slot - 8u});
}

} // namespace

} // namespace st_0896C088
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0896C088;

// Script binding setup of `object`: names it through its virtual +0x108, takes a weak reference into +0x38 and registers
// all its methods and properties by name.
GT_FUNCTION(0x0896C088u, mWidget_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x450u);
    GT_LOCAL(Object_08BEAD88_2, local_8, 8u);
    GT_LOCAL(Object_08BEAD88_2, local_10, 0x10u);
    GT_LOCAL(Object_08BEA080_2, local_18, 0x18u);
    GT_LOCAL(Object_08BEA7C0_2, local_410, 0x410u);
    const u32 name = frame.at(4u);
    const u32 get_name = object->method_table->registration_method;
    String_from_text(game, name, text_08CA2880, frame.at(1u));
    call_pointer(game, get_name, {object, name});

    // Release the temporary string unless it is the shared empty one.
    const u32 text = word(game, name);
    const u32 string_block = text - 0xCu;
    const u32 empty_block = &g_empty_string_sentinel;
    if (string_block != empty_block) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, string_block);
        }
    }

    const Ptr<Object_08808D54> reference = mNode_the_class(game);
    if (reference != 0u) gt_core_object_retain_weak(game, reference);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, reference);

    register_attribute_with_one_handler(game, object, text_08CA2904, 0x0896D994u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA2910, 0x0896DA20u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA291C, 0x0896DAACu, 0u);
    register_attribute_with_one_handler(game, object, text_08CA2928, 0x0896DB38u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA2934, 0x0896DBC4u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA2940, 0x0896DC4Cu, 0u);
    register_native_method(game, object, text_08CA294C, 0x08969438u);
    register_native_method(game, object, text_08CA2958, 0x08969500u);
    register_native_method(game, object, text_08CA2964, 0x08969658u);
    register_native_method(game, object, text_08CA2970, 0x08969770u);
    register_native_method(game, object, text_08CA297C, 0x08969880u);
    register_native_method(game, object, text_08CA298C, 0x0896DCD4u);
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA25B8, method_08C8BCFC, frame.at(0x430u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA25C0, method_08C8BCEC, frame.at(0x420u));
    copy_member_465(game, address_of(local_410), data_08C8BCDC);
    func_08BEA7C0(game, object, text_08CA2998, &local_410, 0u);
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA27D0, method_08C8BCD4, frame.at(0x408u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA24D8, method_08C8BCC4, frame.at(0x3F8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA24CC, method_08C8BCB4, frame.at(0x3E8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA24C4, method_08C8BCA4, frame.at(0x3D8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2580, method_08C8BC94, frame.at(0x3C8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA25AC, method_08C8BC84, frame.at(0x3B8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, data_widget_property_3a8, method_08C8BC74, frame.at(0x3A8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, data_widget_property_398, method_08C8BC64, frame.at(0x398u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, data_widget_property_388, method_08C8BC54, frame.at(0x388u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, data_widget_property_378, method_08C8BC44, frame.at(0x378u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA29B0, method_08C8BC34, frame.at(0x368u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA29B4, method_08C8BC24, frame.at(0x358u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA29B8, method_08C8BC14, frame.at(0x348u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA29BC, method_08C8BC04, frame.at(0x338u));
    register_attribute(game, object, text_08CA29C0, 0x0896DD54u, 0x0896DD54u);
    register_attribute(game, object, text_08CA29D0, 0x0896DE90u, 0x0896DE90u);
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, text_08CA29E0, method_08C8BBF4, frame.at(0x328u));
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, text_08CA29F0, method_08C8BBE4, frame.at(0x318u));
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, text_08CA29FC, method_08C8BBD4, frame.at(0x308u));
    register_attribute(game, object, text_08CA2A0C, 0x0896DFCCu, 0x0896DFCCu);
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, text_08CA2790, method_08C8BBC4, frame.at(0x2F8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A14, method_08C8BBB4, frame.at(0x2E8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A20, method_08C8BBA4, frame.at(0x2D8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, text_08CA27A0, method_08C8BB94, frame.at(0x2C8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A2C, method_08C8BB84, frame.at(0x2B8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A34, method_08C8BB74, frame.at(0x2A8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA27B4, method_08C8BB64, frame.at(0x298u));
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, text_08CA2798, method_08C8BB54, frame.at(0x288u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A3C, method_08C8BB44, frame.at(0x278u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A44, method_08C8BB34, frame.at(0x268u));
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, text_08CA27A8, method_08C8BB24, frame.at(0x258u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A4C, method_08C8BB14, frame.at(0x248u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A58, method_08C8BB04, frame.at(0x238u));
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, text_08CA2A64, method_08C8BAF4, frame.at(0x228u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A6C, method_08C8BAE4, frame.at(0x218u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A78, method_08C8BAD4, frame.at(0x208u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2618, method_08C8BAC4, frame.at(0x1F8u));
    register_attribute(game, object, text_08CA25F8, 0x0896E0ECu, 0x0896E0ECu);
    register_attribute(game, object, text_08CA2608, 0x0896E380u, 0x0896E380u);
    register_attribute(game, object, text_08CA25E8, 0x0896E380u, 0x0896E380u);
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2530, method_08C8BAB4, frame.at(0x1E8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2540, method_08C8BAA4, frame.at(0x1D8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2550, method_08C8BA94, frame.at(0x1C8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA4E0u, object, text_08CA27C4, method_08C8BA84, frame.at(0x1B8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA27BC, method_08C8BA74, frame.at(0x1A8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2824, method_08C8BA64, frame.at(0x198u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2620, method_08C8BA54, frame.at(0x188u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2628, method_08C8BA44, frame.at(0x178u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2634, method_08C8BA34, frame.at(0x168u));
    register_attribute(game, object, text_08CA2A84, 0x0896E614u, 0x0896E614u);
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, text_08CA2644, method_08C8BA24, frame.at(0x158u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, text_08CA2654, method_08C8BA14, frame.at(0x148u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, text_08CA2664, method_08C8BA04, frame.at(0x138u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, text_08CA2674, method_08C8B9F4, frame.at(0x128u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2684, method_08C8B9E4, frame.at(0x118u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2694, method_08C8B9D4, frame.at(0x108u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA26A4, method_08C8B9C4, frame.at(0xF8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA26B4, method_08C8B9B4, frame.at(0xE8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, text_08CA2778, method_08C8B9A4, frame.at(0xD8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA26E8, method_08C8B994, frame.at(0xC8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA26F8, method_08C8B984, frame.at(0xB8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2708, method_08C8B974, frame.at(0xA8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2714, method_08C8B964, frame.at(0x98u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2720, method_08C8B954, frame.at(0x88u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, text_08CA2730, method_08C8B944, frame.at(0x78u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2740, method_08C8B934, frame.at(0x68u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2754, method_08C8B924, frame.at(0x58u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA25D8, method_08C8B914, frame.at(0x48u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA25C8, method_08C8B904, frame.at(0x38u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, text_08CA2A90, method_08C8B8F4, frame.at(0x28u));
    copy_member_465(game, address_of(local_18), method_08C8B8E4);
    func_08BEA080(game, object, text_08CA2A9C, &local_18);
    register_native_method(game, object, text_08CA2AAC, 0x0896E8F0u);
    copy_member_465(game, address_of(local_10), method_08C8B8DC);
    func_08BEAD88(game, object, text_08CA2ABC, &local_10);
    copy_member_465(game, address_of(local_8), method_08C8B8D4);
    return func_08BEAD88(game, object, text_08CA2ACC, &local_8);
}

} // namespace gt::game
