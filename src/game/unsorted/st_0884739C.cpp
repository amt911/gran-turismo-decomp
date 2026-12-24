// Structured rewrites of functions from 0884739C on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 parameter = call(rt, ctx, 0x08846E50u, {object});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    return parameter;
}

// The integer value of the script argument whose object pointer is at `slot` (virtual function +0x3C).
static u32 script_integer_r502(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

// Script method: with at least six arguments (a2 = count, a3 = argument array), sets three pairs of race parameter values.
void func_0884739C(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count < 6) return;
    const u32 parameter = race_parameter_r502(rt, ctx, frame.at(0u));
    u32 values[6];
    for (u32 i = 0u; i < 6u; ++i) values[i] = script_integer_r502(rt, ctx, arguments + i * 4u);
    call(rt, ctx, 0x088D4E68u, {parameter, 0u, values[0]});
    call(rt, ctx, 0x088D4E68u, {parameter, 1u, values[1]});
    call(rt, ctx, 0x088D4EE4u, {parameter, 0u, values[2]});
    call(rt, ctx, 0x088D4EE4u, {parameter, 1u, values[3]});
    call(rt, ctx, 0x088D4F48u, {parameter, 0u, values[4]});
    call(rt, ctx, 0x088D4F48u, {parameter, 1u, values[5]});
}

// Script method: with at least two arguments (a2 = count, a3 = argument array), passes both integers to 0x088D5988.
void func_088477A0(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;
    const u32 parameter = race_parameter_r502(rt, ctx, frame.at(0u));
    const u32 first = script_integer_r502(rt, ctx, arguments);
    const u32 second = script_integer_r502(rt, ctx, arguments + 4u);
    call(rt, ctx, 0x088D5988u, {parameter, first, second});
}

// Asks the source at +0x40 of the record at a0+0xC for an object and tail-calls its virtual +0x10 with a2; 0.0 when
// there is no source or object.
void func_08899410(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 source = word(rt, word(rt, self + 0xCu) + 0x40u);
        if (source != 0u) object = call_virtual(rt, ctx, source, 0x1Cu, {source});
    }
    if (object == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x10u), {object, value});
}

// Releases the shared-pointer block at a0+4: virtual +8 on the last use, then tail-calls virtual +0xC on the last weak use.
void func_0889B624(Runtime &rt, AllegrexContext &ctx) {
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        block = word(rt, argument(ctx, 0) + 4u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

} // namespace st_0884739C
} // namespace gt::game

GT_DECOMP(0x0884739Cu, gt::game::st_0884739C::func_0884739C, gt::ReturnKind::Void);
GT_DECOMP(0x088477A0u, gt::game::st_0884739C::func_088477A0, gt::ReturnKind::Void);
GT_DECOMP(0x08899410u, gt::game::st_0884739C::func_08899410, gt::ReturnKind::Float);
GT_DECOMP(0x0889B624u, gt::game::st_0884739C::func_0889B624, gt::ReturnKind::Word);
