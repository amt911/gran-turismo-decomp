// Structured rewrites of functions from 0885F938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885F938 {

using namespace gt::game::structured;

namespace {

// Tail jump with float arguments (f12 on).
static void tail_call_float_r2192(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                  std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

} // namespace st_0885F938
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885F938;

// Destructor of the object at a0: sets vtable 0x08CC27E8, frees the byte array at +0xC (0x08B61FC0), destroys the object at
// +8 through virtual slot 4, destroys the items at +4 from the last to the first through virtual slot 0, frees the item
// block (0x08B61FC0), and sets vtable 0x08CC2990 (returned in v0).
GT_FUNCTION(0x088A2FA4u, destroy_byte_array_and_items, Word, (Game &game, Ptr<Object_088A2FA4> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 8u}, {31u, 0xCu}, {17u, 4u}, {16u, 0u}});
    self->method_table = methods_08CC27E8;
    const u32 bytes = self->fC;
    if (bytes != 0u) operator_delete_array(game, bytes);
    const u32 member = self->member;
    if (member != 0u) call_virtual(game, member, 4u, {member});
    const u32 head = self->head;
    if (head != 0u) {
        const u32 count = word(game, head - 4u);
        u32 item = head + count * 0x7Cu;
        if (head != item) {
            do {
                item -= 0x7Cu;
                call_virtual(game, item, 0u, {item});
            } while (self->head != item);
        }
        operator_delete_array(game, item - 4u);
    }
    self->method_table = methods_08CC2990;
    return methods_08CC2990;
}

// `holder` (a0) points to the owner word; takes the level record owner+0x38+384*(s8)(owner+8) through 0x08932558 and
// tail-calls 0x08930A9C(level id, v1 as 0x08932558 leaves it (the owner if untouched), a1, a2).
GT_FUNCTION(0x088A60E8u, copy_car_short_name_2, Void, (Game &game, Ptr<Object_0881AFA0_1> holder, Ptr<u8> first, u32 second)) {
    const Ptr<Object_088A5450> owner = holder->car_parameter[0u].f0;
    const s32 level = s8(owner->level_records.f4[0u]);
    const Ptr<Object_0892C9F0> record = owner + static_cast<u32>(level) * 384u + 0x38u;
    u64 result = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        result = func_08932558(game, record);
    }
    copy_car_short_name(game, static_cast<u32>(result), static_cast<u32>(result >> 32), first, second);
}

} // namespace gt::game

