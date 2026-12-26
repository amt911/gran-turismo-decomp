// Structured rewrites of functions from 089B02F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Update of the object in a0 with f12 stored at +0x110: under lock 0x08CF4A7C applies a pending change (byte +0x3C), then
// runs 0x089A8978 on the elements of the list at +0x24 (unless byte +0x6D) and refreshes the holder if its value changed.
GT_FUNCTION(0x089B02F0u, func_089B02F0, Word, (Game &game, u32 self, float f0)) {
    Frame frame(game, 0x30u);
    put_float(game, self + 0x110u, f0);
    if (func_08B3453C(game, 0x08CF4A7Cu) != 0u) {
        if (u8_at(game, self + 0x3Cu) != 0u) {
            put8(game, self + 0x3Cu, 0u);
            const u32 before = func_089AAC8C(game, self);
            gt_libc_page_heap_heap_lock(game, 0x08CF4A54u);
            func_08BFBB38(game, self + 0x24u, self + 0x18u);
            gt_libc_page_heap_heap_unlock(game, 0x08CF4A54u);
            const u32 after = func_089AAC8C(game, self);
            if (before != after) {
                const u32 owner = word(game, self + 0x14u);
                const u32 shared = func_089D5B30(game);
                func_0897BB18(game, owner, shared);
                put(game, owner + 0x1B0u, 0u);
                const u32 bits = word(game, self + 0x70u);
                if ((bits & 1u) != 0u) func_08977390(game, owner, 0u);
                if ((bits & 2u) != 0u) func_08977390(game, owner, 1u);
                if (after != 0u) {
                    const u32 inverted = bit_field(word(game, after + 0x138u), 7u, 1u) ^ 1u;
                    put8(game, self + 0xF8u, inverted);
                    put8(game, self + 0xF9u, inverted);
                    const u32 mode = word(game, after + 0x120u);
                    if (mode == 1u) {
                        func_089AF5E8(game, self, 0u);
                    } else if (mode == 2u) {
                        func_089AF5E8(game, self, 1u);
                    }
                }
                func_089AFF3C(game, self, 0u);
                func_089B0284(game, self, 0u);
                func_089B00BC(game, self);
            }
        }
        gt_libc_page_heap_heap_unlock(game, 0x08CF4A7Cu);
    }
    if (u8_at(game, self + 0x6Du) == 0u) {
        u32 cursor = word(game, self + 0x24u);
        const u32 end = word(game, self + 0x28u);
        for (; cursor != end; cursor += 4u) {
            func_089A8978(game, self, word(game, cursor));
        }
    }
    const u32 found = func_089AB0C8(game, self);
    if (found != 0u) {
        const u32 expected = func_089BD4DC(game, found);
        const u32 current = func_089AAC8C(game, self);
        if (expected != current) {
            const u32 owner = word(game, self + 0x14u);
            func_08A0BE48(game, frame.at(0u), self, found);
            func_0897783C(game, owner, frame.at(0u));
            gt_core_holder_destroy(game, frame.at(0u));
            func_089AB114(game, self, 0u);
        }
    }
    return func_089AB274(game, self);
}

// Tail call of 0x089B25B4 on the global object at 0x08CF49D4.
GT_FUNCTION(0x089B2E88u, func_089B2E88, Word, (Game &game)) {
    return func_089B25B4(game, word(game, 0x08CF49D4u));
}

// 0x089B30F8 fills a zeroed four-float block from a1 (also given the output a0); the block is then copied to a0.
GT_FUNCTION(0x089B3190u, func_089B3190, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0x8u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_089B30F8(game, frame.at(0u), source, out);
    if (out == frame.at(0u)) return;
    const float first = float_at(game, frame.at(0x0u));
    const float last = float_at(game, frame.at(0xCu));
    put_float(game, out, first);
    put_float(game, out + 0xCu, last);
    const float second = float_at(game, frame.at(0x4u));
    const float third = float_at(game, frame.at(0x8u));
    put_float(game, out + 0x4u, second);
    put_float(game, out + 0x8u, third);
}

// Tail call of 0x089B35BC with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B367Cu, func_089B367C, Word, (Game &game)) {
    return func_089B35BC(game, 1u, 0xFFFFu);
}

// Unless the word at +0x14 of what 0x08BFD278 returns is set, hands the object in a0 to 0x08A027C8.
GT_FUNCTION(0x089B3A18u, func_089B3A18, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 state = func_08BFD278(game);
        if (word(game, state + 0x14u) != 0u) return state;
    }
    return func_08A027C8(game, self);
}

// Tail call of 0x089B3BB0 on the global object at 0x08CF4B8C.
GT_FUNCTION(0x089B3CD8u, func_089B3CD8, Word, (Game &game)) {
    return func_089B3BB0(game, word(game, 0x08CF4B8Cu));
}

// Tail call of 0x089B4840 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B4890u, func_089B4890, Word, (Game &game)) {
    return func_089B4840(game, 1u, 0xFFFFu);
}

// Tail call of 0x089B4E2C on the global object at 0x08CF4BB8.
GT_FUNCTION(0x089B4FB8u, func_089B4FB8, Word, (Game &game)) {
    return func_089B4E2C(game, word(game, 0x08CF4BB8u));
}

// Tail call of 0x089B50E4 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B5134u, func_089B5134, Word, (Game &game)) {
    return func_089B50E4(game, 1u, 0xFFFFu);
}

// For each node of the list at a0+0x84 (link +0x54): virtual +0x19C, then +0x1B4 if bit 19 of a0+0x60 is set, else +0x1B0.
GT_FUNCTION(0x089B527Cu, func_089B527C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, self + 0x84u);
    if (node == 0u) return;
    do {
        call_virtual(game, node, 0x19Cu, {node});
        const bool alternate = (word(game, self + 0x60u) & 0x00080000u) != 0u;
        call_virtual(game, node, alternate ? 0x1B4u : 0x1B0u, {node});
        node = word(game, node + 0x54u);
    } while (node != 0u);
}

// Tail call of 0x089B56F8 on the global object at 0x08CF4BD4.
GT_FUNCTION(0x089B57D8u, func_089B57D8, Word, (Game &game)) {
    return func_089B56F8(game, word(game, 0x08CF4BD4u));
}

// Tail call of 0x089B5A3C with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B5B30u, func_089B5B30, Word, (Game &game)) {
    return func_089B5A3C(game, 1u, 0xFFFFu);
}

} // namespace gt::game
