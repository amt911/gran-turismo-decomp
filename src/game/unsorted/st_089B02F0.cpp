// Structured rewrites of functions from 089B02F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B02F0 {

using namespace gt::game::structured;

// Update of the object in a0 with f12 stored at +0x110: under lock 0x08CF4A7C applies a pending change (byte +0x3C), then
// runs 0x089A8978 on the elements of the list at +0x24 (unless byte +0x6D) and refreshes the holder if its value changed.
void func_089B02F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, self + 0x110u, float_argument(ctx, 0));
    if (call(rt, ctx, 0x08B3453Cu, {0x08CF4A7Cu}) != 0u) {
        if (u8_at(rt, self + 0x3Cu) != 0u) {
            put8(rt, self + 0x3Cu, 0u);
            const u32 before = call(rt, ctx, 0x089AAC8Cu, {self});
            call(rt, ctx, guest::heap_lock, {0x08CF4A54u});
            call(rt, ctx, 0x08BFBB38u, {self + 0x24u, self + 0x18u});
            call(rt, ctx, guest::heap_unlock, {0x08CF4A54u});
            const u32 after = call(rt, ctx, 0x089AAC8Cu, {self});
            if (before != after) {
                const u32 owner = word(rt, self + 0x14u);
                const u32 shared = call(rt, ctx, 0x089D5B30u);
                call(rt, ctx, 0x0897BB18u, {owner, shared});
                put(rt, owner + 0x1B0u, 0u);
                const u32 bits = word(rt, self + 0x70u);
                if ((bits & 1u) != 0u) call(rt, ctx, 0x08977390u, {owner, 0u});
                if ((bits & 2u) != 0u) call(rt, ctx, 0x08977390u, {owner, 1u});
                if (after != 0u) {
                    const u32 inverted = bit_field(word(rt, after + 0x138u), 7u, 1u) ^ 1u;
                    put8(rt, self + 0xF8u, inverted);
                    put8(rt, self + 0xF9u, inverted);
                    const u32 mode = word(rt, after + 0x120u);
                    if (mode == 1u) {
                        call(rt, ctx, 0x089AF5E8u, {self, 0u});
                    } else if (mode == 2u) {
                        call(rt, ctx, 0x089AF5E8u, {self, 1u});
                    }
                }
                call(rt, ctx, 0x089AFF3Cu, {self, 0u});
                call(rt, ctx, 0x089B0284u, {self, 0u});
                call(rt, ctx, 0x089B00BCu, {self});
            }
        }
        call(rt, ctx, guest::heap_unlock, {0x08CF4A7Cu});
    }
    if (u8_at(rt, self + 0x6Du) == 0u) {
        u32 cursor = word(rt, self + 0x24u);
        const u32 end = word(rt, self + 0x28u);
        for (; cursor != end; cursor += 4u) {
            call(rt, ctx, 0x089A8978u, {self, word(rt, cursor)});
        }
    }
    const u32 found = call(rt, ctx, 0x089AB0C8u, {self});
    if (found != 0u) {
        const u32 expected = call(rt, ctx, 0x089BD4DCu, {found});
        const u32 current = call(rt, ctx, 0x089AAC8Cu, {self});
        if (expected != current) {
            const u32 owner = word(rt, self + 0x14u);
            call(rt, ctx, 0x08A0BE48u, {frame.at(0u), self, found});
            call(rt, ctx, 0x0897783Cu, {owner, frame.at(0u)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
            call(rt, ctx, 0x089AB114u, {self, 0u});
        }
    }
    call(rt, ctx, 0x089AB274u, {self});
}

// Tail call of 0x089B25B4 on the global object at 0x08CF49D4.
void func_089B2E88(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B25B4u, {word(rt, 0x08CF49D4u)});
}

// 0x089B30F8 fills a zeroed four-float block from a1 (also given the output a0); the block is then copied to a0.
void func_089B3190(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), 0u);
    put(rt, frame.at(0x4u), 0u);
    put(rt, frame.at(0x8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x089B30F8u, {frame.at(0u), source, out});
    if (out == frame.at(0u)) return;
    const float first = float_at(rt, frame.at(0x0u));
    const float last = float_at(rt, frame.at(0xCu));
    put_float(rt, out, first);
    put_float(rt, out + 0xCu, last);
    const float second = float_at(rt, frame.at(0x4u));
    const float third = float_at(rt, frame.at(0x8u));
    put_float(rt, out + 0x4u, second);
    put_float(rt, out + 0x8u, third);
}

// Tail call of 0x089B35BC with the arguments (1, 0xFFFF).
void func_089B367C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B35BCu, {1u, 0xFFFFu});
}

// Unless the word at +0x14 of what 0x08BFD278 returns is set, hands the object in a0 to 0x08A027C8.
void func_089B3A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BFD278u, {self});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A027C8u, {self});
}

// Tail call of 0x089B3BB0 on the global object at 0x08CF4B8C.
void func_089B3CD8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B3BB0u, {word(rt, 0x08CF4B8Cu)});
}

// Tail call of 0x089B4840 with the arguments (1, 0xFFFF).
void func_089B4890(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B4840u, {1u, 0xFFFFu});
}

// Tail call of 0x089B4E2C on the global object at 0x08CF4BB8.
void func_089B4FB8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B4E2Cu, {word(rt, 0x08CF4BB8u)});
}

// Tail call of 0x089B50E4 with the arguments (1, 0xFFFF).
void func_089B5134(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B50E4u, {1u, 0xFFFFu});
}

// For each node of the list at a0+0x84 (link +0x54): virtual +0x19C, then +0x1B4 if bit 19 of a0+0x60 is set, else +0x1B0.
void func_089B527C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, self + 0x84u);
    if (node == 0u) return;
    do {
        call_virtual(rt, ctx, node, 0x19Cu, {node});
        const bool alternate = (word(rt, self + 0x60u) & 0x00080000u) != 0u;
        call_virtual(rt, ctx, node, alternate ? 0x1B4u : 0x1B0u, {node});
        node = word(rt, node + 0x54u);
    } while (node != 0u);
    give(ctx, 0u);
}

// Tail call of 0x089B56F8 on the global object at 0x08CF4BD4.
void func_089B57D8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089B56F8u, {word(rt, 0x08CF4BD4u)});
}

// Tail call of 0x089B5A3C with the arguments (1, 0xFFFF).
void func_089B5B30(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089B5A3Cu, {1u, 0xFFFFu});
}

} // namespace st_089B02F0
} // namespace gt::game

GT_DECOMP(0x089B02F0u, gt::game::st_089B02F0::func_089B02F0, gt::ReturnKind::Word);
GT_DECOMP(0x089B2E88u, gt::game::st_089B02F0::func_089B2E88, gt::ReturnKind::Word);
GT_DECOMP(0x089B3190u, gt::game::st_089B02F0::func_089B3190, gt::ReturnKind::Word);
GT_DECOMP(0x089B367Cu, gt::game::st_089B02F0::func_089B367C, gt::ReturnKind::Word);
GT_DECOMP(0x089B3A18u, gt::game::st_089B02F0::func_089B3A18, gt::ReturnKind::Word);
GT_DECOMP(0x089B3CD8u, gt::game::st_089B02F0::func_089B3CD8, gt::ReturnKind::Word);
GT_DECOMP(0x089B4890u, gt::game::st_089B02F0::func_089B4890, gt::ReturnKind::Word);
GT_DECOMP(0x089B4FB8u, gt::game::st_089B02F0::func_089B4FB8, gt::ReturnKind::Word);
GT_DECOMP(0x089B5134u, gt::game::st_089B02F0::func_089B5134, gt::ReturnKind::Word);
GT_DECOMP(0x089B527Cu, gt::game::st_089B02F0::func_089B527C, gt::ReturnKind::Word);
GT_DECOMP(0x089B57D8u, gt::game::st_089B02F0::func_089B57D8, gt::ReturnKind::Word);
GT_DECOMP(0x089B5B30u, gt::game::st_089B02F0::func_089B5B30, gt::ReturnKind::Word);
