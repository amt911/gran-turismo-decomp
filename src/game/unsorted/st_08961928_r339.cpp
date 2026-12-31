// Structured rewrites of functions from 08961928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961928_r339 {

using namespace gt::game::structured;

namespace {

// Raises the control block's count at +0x2C between its lock (0x08B34888) and unlock (0x08B34B24).
static void add_control_reference_r339(Runtime &rt, AllegrexContext &ctx, u32 control) {
    call(rt, ctx, 0x08B34888u, {control});
    put(rt, control + 0x2Cu, word(rt, control + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {control});
}

// Under the lock: a zero count destroys the control block, else the count drops and at zero the pair at +0x34 / +0x38 is
// taken and released after the unlock. `pass_owner` hands `owner` as third argument to the second object's release.
static void drop_control_reference_r339(Runtime &rt, AllegrexContext &ctx, u32 control, bool pass_owner, u32 owner) {
    call(rt, ctx, 0x08B34888u, {control});
    if (word(rt, control + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {control});
        const u32 item = word(rt, control + 0x38u);
        if (item != 0u) {
            call_virtual(rt, ctx, item, 0u, {item, word(rt, control + 0x34u)});
            put(rt, control + 0x38u, 0u);
            put(rt, control + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {control});
        call(rt, ctx, 0x08B64654u, {control});
        return;
    }
    put(rt, control + 0x2Cu, word(rt, control + 0x2Cu) - 1u);
    u32 first = 0u;
    u32 second = 0u;
    if (word(rt, control + 0x2Cu) == 0u) {
        const u32 pending = word(rt, control + 0x34u);
        if (pending != 0u) {
            second = word(rt, control + 0x38u);
            first = pending;
            put(rt, control + 0x34u, 0u);
            put(rt, control + 0x38u, 0u);
        }
        if (u8_at(rt, control + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {control});
    }
    call(rt, ctx, 0x08B34B24u, {control});
    if (first != 0u) call_virtual(rt, ctx, first, 8u, {first});
    if (second == 0u) return;
    if (pass_owner) {
        call_virtual(rt, ctx, second, 0u, {second, first, owner});
    } else {
        call_virtual(rt, ctx, second, 0u, {second, first});
    }
}

} // namespace

} // namespace st_08961928_r339
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08961928_r339;

// Builds a 0x6C-byte node (class 0x08CC68D0) from the four-word record at `source`, wires it into the control block of
// `holder`, registers a 0x14-byte counted wrapper around it, then releases the temporary holders. a0 = source, a1..a3 = three
// words, t0 = holder pointer, t1 = a word, t2 = pair of body and control block.
GT_FUNCTION(0x08961928u, create_and_step_load_task, Void, (Game &game, Ptr<Object_088D8B20_1> source, u32 arg1, u32 arg2, u32 arg3, Ptr<Object_0889C2C0_5> holder, u32 arg5, Ptr<Object_08961928_6> pair)) {
    const u32 body = pair->body;
    const u32 block = pair->block;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    const Saved saved(game.rt, game.ctx, frame, {{30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                      {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x34u}});
    retain_block(game, body);
    const Ptr<Object_08BE0828_2> self = static_cast<u32>(operator_new(game, 0x6Cu));
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(self));
    self->f30 = 0x08BE27C4u;
    self->method_table = pointer_cast<Object_08BE0668_table>(methods_08CC68D0);
    self->f38 = block;
    self->f20 = 0u;
    self->weak_count = 0u;
    self->f28 = 0u;
    self->base_block = 0u;
    self->f34 = 0u;
    self->body = body;
    retain_block(game, body);
    self->f40 = source->f0;
    const Ptr<Object_088D8B20_previous> second_source = source->first_previous.previous;
    self->f44 = second_source;
    retain_block(game, second_source);
    self->middle = source->middle;
    const Ptr<Object_088D8B20_previous> fourth_source = source->second_previous.previous;
    self->f4C = fourth_source;
    retain_block(game, fourth_source);
    String_construct_characters(game, address_of(self->text), arg1, frame.at(0u));
    self->f54 = arg2;
    self->f58 = arg3;
    self->f5C = arg5;
    self->f64 = 0u;
    self->f68 = 0u;
    const Ptr<Object_0890A188_user> control = holder->user;
    add_control_reference_r339(game.rt, game.ctx, control);
    put(game, frame.at(4u), self);
    add_control_reference_r339(game.rt, game.ctx, control);
    add_control_reference_r339(game.rt, game.ctx, control);
    const Ptr<Object_08BE0668> wrapper = static_cast<u32>(operator_new(game, 0x14u));
    wrapper->f4 = 1u;
    wrapper->f8 = 1u;
    wrapper->method_table = methods_08CC6910;
    wrapper->child = self;
    wrapper->control = control;
    add_control_reference_r339(game.rt, game.ctx, control);
    local_8 = wrapper;
    drop_control_reference_r339(game.rt, game.ctx, control, false, 0u);
    if (local_8 == 0u) call_virtual(game, self, 4u, {self});
    drop_control_reference_r339(game.rt, game.ctx, control, true, self);
    assign_counted_node_pointer(game, address_of(local_8), self + 0x20u, self);
    step_load_task(game, word(game, frame.at(4u)));
    release_block(game, local_8);
    drop_control_reference_r339(game.rt, game.ctx, control, false, 0u);
    release_block(game, body);
}

} // namespace gt::game
