// Structured rewrites of functions from 088A9464 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A9464 {

using namespace gt::game::structured;

// Answers the object at +0x10 of a0, or the constant 0x08C89CDC when there is none; with an object, tail-calls
// 0x088A6088 with the object in a0 and its default string in v0.
void func_088A9464(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x10u);
    if (object == 0u) {
        give(ctx, 0x08C89CDCu);
        return;
    }
    tail_call(ctx, 0x088A6088u, {object});
}

// Forwards to the object at +0xC of a0 through 0x0893A808 when there is one, with 1 in v0; with no object it just
// answers 1.
void func_088A9504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0xCu);
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    tail_call(ctx, 0x0893A808u, {object});
}

// Runs 0x0896275C on *self and then tail-calls 0x0896275C on *self + 0x10.
void func_088AA698(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896275Cu, {word(rt, self)});
    const u32 second = word(rt, self) + 0x10u;
    tail_call(ctx, 0x0896275Cu, {second});
}

// Releases the object at a0: locks a0 + 0x20 (0x08B344E0), drops the shared references in its slots +0x50 and +0x58
// (each cleared first), clears the byte at +0x2DC, and tail-calls 0x08B3457C with a0 + 0x20.
void func_088AAF00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 inner = object + 0x20u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {inner});
    const u32 first = word(rt, object + 0x50u);
    put(rt, object + 0x4Cu, 0u);
    put(rt, object + 0x50u, 0u);
    if (first != 0u) release_block(rt, ctx, first);
    const u32 second = word(rt, object + 0x58u);
    put(rt, object + 0x54u, 0u);
    put(rt, object + 0x58u, 0u);
    if (second != 0u) release_block(rt, ctx, second);
    put8(rt, object + 0x2DCu, 0u);
    tail_call(ctx, 0x08B3457Cu, {inner});
}

// Tail-calls 0x088AB45C with a0 = word(a0 + 0x10) + a1 * 0x428 (a1 * 0x400 + a1 * 0x40 + a1 * 0x28).
void func_088AF2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 base = word(rt, object + 0x10u);
    tail_call(ctx, 0x088AB45Cu, {base + (index << 6) + (index << 10)});
}

// a0 = the thread object: answers 2 when its state at +8 reports no more work (+0xA8 set), 3 when one of the
// 0x08AC03E0 checks fails, 4 when a frame slot comes back empty, else 1. Drives the handler interface at +0x38 (virtuals
// +0x14..+0x2C), builds the two frame slots at +8 and +0x10 of the record at +0x48 through 0x08963418 /
// 0x089625E0 and 0x08B8E380, and copies the frame with 0x08B79A88.
void func_088AFBA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 state = word(rt, self + 8u);
    if (word(rt, state + 0xA8u) != 0u) {
        give(ctx, 2u);
        return;
    }
    const u32 handler = word(rt, self + 0x38u);
    call_virtual(rt, ctx, handler, 0x14u, {handler, word(rt, state + 0xB8u)});
    const u32 pending_interface = word(rt, self + 0x38u);
    if (call_virtual(rt, ctx, pending_interface, 0x18u, {pending_interface}) != 0u) {
        const u32 first_interface = word(rt, self + 0x38u);
        const u32 first = call_virtual(rt, ctx, first_interface, 0x1Cu, {first_interface});
        const u32 count_interface = word(rt, self + 0x38u);
        const u32 count = call_virtual(rt, ctx, count_interface, 0x18u, {count_interface});
        if (call(rt, ctx, 0x08AC03E0u, {self, first, count, 0u}) == 0u) {
            give(ctx, 3u);
            return;
        }
    }
    const u32 program_interface = word(rt, self + 0x38u);
    const u32 program = call_virtual(rt, ctx, program_interface, 0x24u, {program_interface});
    put(rt, self + 0x40u, program);
    const u32 stack_interface = word(rt, self + 0x38u);
    const u32 stack = call_virtual(rt, ctx, stack_interface, 0x28u, {stack_interface});
    put(rt, self + 0x44u, stack);
    const u32 current_interface = word(rt, self + 0x38u);
    const u32 current = call_virtual(rt, ctx, current_interface, 0x2Cu, {current_interface});
    put(rt, self + 0x5Cu, current);
    if (current == 0u) {
        const u32 program_base = word(rt, self + 0x40u);
        const u32 stack_base = word(rt, self + 0x44u);
        put(rt, frame.at(0x10u), program_base == 0u ? 0u : program_base + 0x100u);
        put(rt, frame.at(0x14u), stack_base == 0u ? 0u : stack_base + 0x80u);
        call(rt, ctx, 0x08963418u, {frame.at(0x18u), frame.at(0x10u)});
        const u32 holder = word(rt, self + 0x48u);
        const u32 slot_value = word(rt, frame.at(0x18u));
        put(rt, holder + 0x1Cu, slot_value);
        call(rt, ctx, 0x08BAEF98u, {holder + 0x20u, frame.at(0x1Cu)});
        put(rt, holder + 0x24u, word(rt, frame.at(0x20u)));
        call(rt, ctx, 0x08BAEF98u, {holder + 0x28u, frame.at(0x24u)});
        call(rt, ctx, 0x08B8ED98u, {frame.at(0x18u)});
        put(rt, self + 0x5Cu, word(rt, self + 0x48u) + 0x1Cu);
    }
    {
        const u32 record = word(rt, self + 0x48u);
        const u32 slot = record + 8u;
        const u32 resolved = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x5Cu)});
        const u32 payload = word(rt, resolved);
        if (payload == 0u) {
            put(rt, frame.at(0x08u), 0u);
            put(rt, frame.at(0x0Cu), 0u);
            put(rt, slot, 0u);
            call(rt, ctx, 0x08BAEF98u, {slot + 4u, frame.at(0x0Cu)});
        } else {
            const u32 payload_lock = payload + 0x6Cu;
            call(rt, ctx, 0x08B34888u, {payload_lock});
            const u32 copied = call(rt, ctx, 0x08B2CB18u, {payload + 8u, word(rt, self + 0x40u), 0x80u});
            call(rt, ctx, 0x08B34B24u, {payload_lock});
            const u32 owner = word(rt, resolved + 4u);
            const u32 parent = word(rt, resolved);
            retain_block(rt, ctx, owner);
            put(rt, frame.at(0x08u), copied);
            retain_block(rt, ctx, owner);
            retain_block(rt, ctx, owner);
            const u32 node = call(rt, ctx, 0x08B62344u, {0x18u});
            put(rt, node + 0x00u, 0x08CC2F90u);
            put(rt, node + 0x04u, 1u);
            put(rt, node + 0x08u, 1u);
            put(rt, node + 0x0Cu, copied);
            put(rt, node + 0x10u, parent);
            put(rt, node + 0x14u, owner);
            retain_block(rt, ctx, owner);
            put(rt, frame.at(0x0Cu), node);
            release_block(rt, ctx, owner);
            if (node == 0u) {
                const u32 parent_lock = parent + 0x6Cu;
                call(rt, ctx, 0x08B34888u, {parent_lock});
                call(rt, ctx, 0x08B2CE7Cu, {parent + 8u, copied});
                const u32 cache = call(rt, ctx, 0x08B2D1A8u, {parent + 8u});
                if (cache == word(rt, parent + 0x68u)) call(rt, ctx, 0x08B34CA0u, {parent_lock});
                call(rt, ctx, 0x08B34B24u, {parent_lock});
            }
            release_block(rt, ctx, owner);
            call(rt, ctx, 0x08B8E380u, {frame.at(0x0Cu), copied, copied});
            release_block(rt, ctx, owner);
            put(rt, slot, word(rt, frame.at(0x08u)));
            call(rt, ctx, 0x08BAEF98u, {slot + 4u, frame.at(0x0Cu)});
        }
    }
    release_block(rt, ctx, word(rt, frame.at(0x0Cu)));
    const u32 frame_object = word(rt, word(rt, self + 0x48u) + 8u);
    if (frame_object == 0u) {
        give(ctx, 4u);
        return;
    }
    const u32 position_interface = word(rt, self + 0x38u);
    const u32 position = call_virtual(rt, ctx, position_interface, 0x1Cu, {position_interface});
    const u32 length_interface = word(rt, self + 0x38u);
    const u32 length = call_virtual(rt, ctx, length_interface, 0x18u, {length_interface});
    call(rt, ctx, guest::memcpy, {frame_object, position, length});
    const u32 base_position_interface = word(rt, self + 0x38u);
    const u32 base = word(rt, word(rt, self + 0x48u) + 8u);
    const u32 base_position = call_virtual(rt, ctx, base_position_interface, 0x18u, {base_position_interface});
    const u32 limit_interface = word(rt, self + 0x38u);
    const u32 limit = call_virtual(rt, ctx, limit_interface, 0x24u, {limit_interface});
    const u32 end_position_interface = word(rt, self + 0x38u);
    const u32 end_position = call_virtual(rt, ctx, end_position_interface, 0x18u, {end_position_interface});
    if (call(rt, ctx, 0x08AC03E0u, {self, base + base_position, limit - end_position, 0u}) == 0u) {
        give(ctx, 3u);
        return;
    }
    if (word(rt, self + 0x44u) == 0u) {
        give(ctx, 1u);
        return;
    }
    {
        const u32 slot2 = word(rt, self + 0x48u) + 0x10u;
        const u32 resolved2 = call(rt, ctx, 0x089624F4u, {word(rt, self + 0x5Cu)});
        const u32 payload2 = word(rt, resolved2);
        if (payload2 == 0u) {
            put(rt, frame.at(0x00u), 0u);
            put(rt, frame.at(0x04u), 0u);
            put(rt, slot2, 0u);
            call(rt, ctx, 0x08BAEF98u, {slot2 + 4u, frame.at(0x04u)});
        } else {
            const u32 copied = call(rt, ctx, 0x089625E0u, {payload2, word(rt, self + 0x44u), 0x80u});
            const u32 owner = word(rt, resolved2 + 4u);
            const u32 parent = word(rt, resolved2);
            put(rt, frame.at(0x00u), copied);
            retain_block(rt, ctx, owner);
            retain_block(rt, ctx, owner);
            retain_block(rt, ctx, owner);
            const u32 node = call(rt, ctx, 0x08B62344u, {0x18u});
            put(rt, node + 0x00u, 0x08CC2FA8u);
            put(rt, node + 0x04u, 1u);
            put(rt, node + 0x08u, 1u);
            put(rt, node + 0x0Cu, copied);
            put(rt, node + 0x10u, parent);
            put(rt, node + 0x14u, owner);
            retain_block(rt, ctx, owner);
            put(rt, frame.at(0x04u), node);
            release_block(rt, ctx, owner);
            if (node == 0u) call(rt, ctx, 0x0896264Cu, {parent, copied});
            release_block(rt, ctx, owner);
            call(rt, ctx, 0x08B8E380u, {frame.at(0x04u), copied, copied});
            release_block(rt, ctx, owner);
            put(rt, slot2, word(rt, frame.at(0x00u)));
            call(rt, ctx, 0x08BAEF98u, {slot2 + 4u, frame.at(0x04u)});
        }
    }
    release_block(rt, ctx, word(rt, frame.at(0x04u)));
    const u32 second_object = word(rt, word(rt, self + 0x48u) + 0x10u);
    if (second_object == 0u) {
        give(ctx, 4u);
        return;
    }
    const u32 span_interface = word(rt, self + 0x38u);
    const u32 span = call_virtual(rt, ctx, span_interface, 0x28u, {span_interface});
    if (call(rt, ctx, 0x08AC03E0u, {self, second_object, span, 1u}) == 0u) {
        give(ctx, 3u);
        return;
    }
    give(ctx, 1u);
}

// Sets up a list head in a0 (a null pair at +0/+4, empty links at +0xC..+0x1C, the loop head at +0x14) and tail-calls
// 0x08B28D34 on a0 + 0x20.
void func_088B07B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 link = self + 0xCu;
    give(ctx, self);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, link);
    put(rt, self + 0x18u, link);
    put(rt, self + 0x1Cu, 0u);
    tail_call(ctx, 0x08B28D34u, {self + 0x20u});
}

// Same list-head setup as 0x088B07B8 and the same tail call on a0 + 0x20.
void func_088B07E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 link = self + 0xCu;
    give(ctx, self);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, link);
    put(rt, self + 0x18u, link);
    put(rt, self + 0x1Cu, 0u);
    tail_call(ctx, 0x08B28D34u, {self + 0x20u});
}

} // namespace st_088A9464
} // namespace gt::game

GT_DECOMP(0x088A9464u, gt::game::st_088A9464::func_088A9464, gt::ReturnKind::Word);
GT_DECOMP(0x088A9504u, gt::game::st_088A9464::func_088A9504, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088AA698u, gt::game::st_088A9464::func_088AA698, gt::ReturnKind::Word);
GT_DECOMP(0x088AAF00u, gt::game::st_088A9464::func_088AAF00, gt::ReturnKind::Word);
GT_DECOMP(0x088AF2F8u, gt::game::st_088A9464::func_088AF2F8, gt::ReturnKind::Word);
GT_DECOMP(0x088AFBA4u, gt::game::st_088A9464::func_088AFBA4, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088B07B8u, gt::game::st_088A9464::func_088B07B8, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088B07E8u, gt::game::st_088A9464::func_088B07E8, gt::ReturnKind::Word);
