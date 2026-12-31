// Structured rewrites of functions from 0884739C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9C.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884739C {

using namespace gt::game::structured;

namespace {

// The race parameter object behind the handle that 0x08847008 builds in `holder`; the handle is released again.
static u32 race_parameter_r502(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x08847008u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08C9CBBC});
    const u32 parameter = call(rt, ctx, 0x08846E50u, {object});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    return parameter;
}

// The integer value of the script argument whose object pointer is at `slot` (virtual function +0x3C).
static u32 script_integer_r502(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08C9CB80});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

} // namespace st_0884739C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0884739C;

// Script method: with at least six arguments (a2 = count, a3 = argument array), sets three pairs of race parameter values.
GT_FUNCTION(0x0884739Cu, MRaceParameter_setBoostParams, Void, (Game &game, u32, u32, s32 count, u32 arguments)) {
    GT_FRAME(0x40u);
    if (count < 6) return;
    const u32 parameter = race_parameter_r502(game.rt, game.ctx, frame.at(0u));
    u32 values[6];
    for (u32 i = 0u; i < 6u; ++i) values[i] = script_integer_r502(game.rt, game.ctx, arguments + i * 4u);
    RaceParameter_set_boost_param_0(game, parameter, 0u, values[0]);
    RaceParameter_set_boost_param_0(game, parameter, 1u, values[1]);
    RaceParameter_set_boost_param_1(game, parameter, 0u, values[2]);
    RaceParameter_set_boost_param_1(game, parameter, 1u, values[3]);
    RaceParameter_set_boost_param_2(game, parameter, 0u, values[4]);
    RaceParameter_set_boost_param_2(game, parameter, 1u, values[5]);
}

// Script method: with at least two arguments (a2 = count, a3 = argument array), passes both integers to 0x088D5988.
GT_FUNCTION(0x088477A0u, MRaceParameter_setEventV, Void, (Game &game, u32, u32, s32 count, u32 arguments)) {
    GT_FRAME(0x30u);
    if (count < 2) return;
    const u32 parameter = race_parameter_r502(game.rt, game.ctx, frame.at(0u));
    const u32 first = script_integer_r502(game.rt, game.ctx, arguments);
    const u32 second = script_integer_r502(game.rt, game.ctx, arguments + 4u);
    RaceParameter_set_event_v(game, parameter, first, second);
}

// Asks the source at +0x40 of the record at a0+0xC for an object and tail-calls its virtual +0x10 with a2; 0.0 when
// there is no source or object.
GT_FUNCTION(0x08899410u, Class_08CC2220_get_child_float, Float, (Game &game, Ptr<Object_08898FF8> self, u32 a1, u32 value)) {
    Ptr<Object_08899410_object> object = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088984E4> source = word(game, self->slot_list + 0x40u);
        if (source != 0u) object = call_virtual(game, source, 0x1Cu, {source, a1}).v0;
    }
    if (object == 0u) {
        return 0.0f;
    }
    const Ptr<Object_08899410_table> table = object->table;
    low_word_before(game, table);
    return call_address(game, table->f10, {object, value}).f0;
}

// Releases the shared-pointer block at self+4: virtual +8 on the last use, then tail-calls virtual +0xC on the last weak use.
GT_FUNCTION(0x0889B624u, release_shared_block, Void, (Game &game, Ptr<Object_0889B624> self)) {
    Ptr<Object_0889B624_block> block = 0u;
    {
        GT_FRAME(0x10u);
        block = self->block;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_0889B624_table> table = block->table;
    call_address(game, table->release_method, {block});
}

} // namespace gt::game
