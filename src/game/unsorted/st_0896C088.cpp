// Structured rewrites of functions from 0896C088 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x0896C088u, func_0896C088, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x450u);
    GT_LOCAL(Object_08BEAD88_2, local_8, 8u);
    GT_LOCAL(Object_08BEAD88_2, local_10, 0x10u);
    GT_LOCAL(Object_08BEA080_2, local_18, 0x18u);
    GT_LOCAL(Object_08BEA7C0_2, local_410, 0x410u);
    const u32 name = frame.at(4u);
    const u32 get_name = object->f0->f108;
    func_08B85EB8(game, name, 0x08CA2880u, frame.at(1u));
    call_pointer(game, get_name, {object, name});

    // Release the temporary string unless it is the shared empty one.
    const u32 text = word(game, name);
    const u32 string_block = text - 0xCu;
    const u32 empty_block = 0x08D74FD0u;
    if (string_block != empty_block) {
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, string_block);
        }
    }

    const Ptr<Object_08808D54> reference = func_089BA3DC(game);
    if (reference != 0u) gt_core_object_retain_weak(game, reference);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, reference);

    func_08B8D51C(game, object, 0x08CA2904u, 0x0896D994u, 0u);
    func_08B8D51C(game, object, 0x08CA2910u, 0x0896DA20u, 0u);
    func_08B8D51C(game, object, 0x08CA291Cu, 0x0896DAACu, 0u);
    func_08B8D51C(game, object, 0x08CA2928u, 0x0896DB38u, 0u);
    func_08B8D51C(game, object, 0x08CA2934u, 0x0896DBC4u, 0u);
    func_08B8D51C(game, object, 0x08CA2940u, 0x0896DC4Cu, 0u);
    func_08B87108(game, object, 0x08CA294Cu, 0x08969438u);
    func_08B87108(game, object, 0x08CA2958u, 0x08969500u);
    func_08B87108(game, object, 0x08CA2964u, 0x08969658u);
    func_08B87108(game, object, 0x08CA2970u, 0x08969770u);
    func_08B87108(game, object, 0x08CA297Cu, 0x08969880u);
    func_08B87108(game, object, 0x08CA298Cu, 0x0896DCD4u);
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA25B8u, 0x08C8BCFCu, frame.at(0x430u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA25C0u, 0x08C8BCECu, frame.at(0x420u));
    copy_member_465(game, address_of(local_410), 0x08C8BCDCu);
    func_08BEA7C0(game, object, 0x08CA2998u, &local_410, 0u);
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA27D0u, 0x08C8BCD4u, frame.at(0x408u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA24D8u, 0x08C8BCC4u, frame.at(0x3F8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA24CCu, 0x08C8BCB4u, frame.at(0x3E8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA24C4u, 0x08C8BCA4u, frame.at(0x3D8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2580u, 0x08C8BC94u, frame.at(0x3C8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA25ACu, 0x08C8BC84u, frame.at(0x3B8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2594u, 0x08C8BC74u, frame.at(0x3A8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2598u, 0x08C8BC64u, frame.at(0x398u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA29A8u, 0x08C8BC54u, frame.at(0x388u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA29ACu, 0x08C8BC44u, frame.at(0x378u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA29B0u, 0x08C8BC34u, frame.at(0x368u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA29B4u, 0x08C8BC24u, frame.at(0x358u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA29B8u, 0x08C8BC14u, frame.at(0x348u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA29BCu, 0x08C8BC04u, frame.at(0x338u));
    func_08B878E8(game, object, 0x08CA29C0u, 0x0896DD54u, 0x0896DD54u);
    func_08B878E8(game, object, 0x08CA29D0u, 0x0896DE90u, 0x0896DE90u);
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, 0x08CA29E0u, 0x08C8BBF4u, frame.at(0x328u));
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, 0x08CA29F0u, 0x08C8BBE4u, frame.at(0x318u));
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, 0x08CA29FCu, 0x08C8BBD4u, frame.at(0x308u));
    func_08B878E8(game, object, 0x08CA2A0Cu, 0x0896DFCCu, 0x0896DFCCu);
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, 0x08CA2790u, 0x08C8BBC4u, frame.at(0x2F8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A14u, 0x08C8BBB4u, frame.at(0x2E8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A20u, 0x08C8BBA4u, frame.at(0x2D8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, 0x08CA27A0u, 0x08C8BB94u, frame.at(0x2C8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A2Cu, 0x08C8BB84u, frame.at(0x2B8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A34u, 0x08C8BB74u, frame.at(0x2A8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA27B4u, 0x08C8BB64u, frame.at(0x298u));
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, 0x08CA2798u, 0x08C8BB54u, frame.at(0x288u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A3Cu, 0x08C8BB44u, frame.at(0x278u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A44u, 0x08C8BB34u, frame.at(0x268u));
    bind_property_465(game.rt, game.ctx, 0x08BEA65Cu, object, 0x08CA27A8u, 0x08C8BB24u, frame.at(0x258u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A4Cu, 0x08C8BB14u, frame.at(0x248u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A58u, 0x08C8BB04u, frame.at(0x238u));
    bind_property_465(game.rt, game.ctx, 0x08BEAB8Cu, object, 0x08CA2A64u, 0x08C8BAF4u, frame.at(0x228u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A6Cu, 0x08C8BAE4u, frame.at(0x218u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A78u, 0x08C8BAD4u, frame.at(0x208u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2618u, 0x08C8BAC4u, frame.at(0x1F8u));
    func_08B878E8(game, object, 0x08CA25F8u, 0x0896E0ECu, 0x0896E0ECu);
    func_08B878E8(game, object, 0x08CA2608u, 0x0896E380u, 0x0896E380u);
    func_08B878E8(game, object, 0x08CA25E8u, 0x0896E380u, 0x0896E380u);
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2530u, 0x08C8BAB4u, frame.at(0x1E8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2540u, 0x08C8BAA4u, frame.at(0x1D8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2550u, 0x08C8BA94u, frame.at(0x1C8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA4E0u, object, 0x08CA27C4u, 0x08C8BA84u, frame.at(0x1B8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA27BCu, 0x08C8BA74u, frame.at(0x1A8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2824u, 0x08C8BA64u, frame.at(0x198u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2620u, 0x08C8BA54u, frame.at(0x188u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2628u, 0x08C8BA44u, frame.at(0x178u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2634u, 0x08C8BA34u, frame.at(0x168u));
    func_08B878E8(game, object, 0x08CA2A84u, 0x0896E614u, 0x0896E614u);
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, 0x08CA2644u, 0x08C8BA24u, frame.at(0x158u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, 0x08CA2654u, 0x08C8BA14u, frame.at(0x148u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, 0x08CA2664u, 0x08C8BA04u, frame.at(0x138u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, 0x08CA2674u, 0x08C8B9F4u, frame.at(0x128u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2684u, 0x08C8B9E4u, frame.at(0x118u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2694u, 0x08C8B9D4u, frame.at(0x108u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA26A4u, 0x08C8B9C4u, frame.at(0xF8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA26B4u, 0x08C8B9B4u, frame.at(0xE8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA364u, object, 0x08CA2778u, 0x08C8B9A4u, frame.at(0xD8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA26E8u, 0x08C8B994u, frame.at(0xC8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA26F8u, 0x08C8B984u, frame.at(0xB8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2708u, 0x08C8B974u, frame.at(0xA8u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2714u, 0x08C8B964u, frame.at(0x98u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2720u, 0x08C8B954u, frame.at(0x88u));
    bind_property_465(game.rt, game.ctx, 0x08BEA978u, object, 0x08CA2730u, 0x08C8B944u, frame.at(0x78u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2740u, 0x08C8B934u, frame.at(0x68u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2754u, 0x08C8B924u, frame.at(0x58u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA25D8u, 0x08C8B914u, frame.at(0x48u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA25C8u, 0x08C8B904u, frame.at(0x38u));
    bind_property_465(game.rt, game.ctx, 0x08BEA1E8u, object, 0x08CA2A90u, 0x08C8B8F4u, frame.at(0x28u));
    copy_member_465(game, address_of(local_18), 0x08C8B8E4u);
    func_08BEA080(game, object, 0x08CA2A9Cu, &local_18);
    func_08B87108(game, object, 0x08CA2AACu, 0x0896E8F0u);
    copy_member_465(game, address_of(local_10), 0x08C8B8DCu);
    func_08BEAD88(game, object, 0x08CA2ABCu, &local_10);
    copy_member_465(game, address_of(local_8), 0x08C8B8D4u);
    return func_08BEAD88(game, object, 0x08CA2ACCu, &local_8);
}

} // namespace gt::game
