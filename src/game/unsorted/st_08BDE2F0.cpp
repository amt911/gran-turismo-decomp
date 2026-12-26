// Structured rewrites of functions from 08BDE2F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDE2F0 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_zr468(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

} // namespace st_08BDE2F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BDE2F0;

// Stores the float argument f12 at frame+0 and calls 0x0896A9C4(a0, 0, 0, frame+0, 0); returns what the call leaves.
GT_FUNCTION(0x08BE96B0u, func_08BE96B0, Void, (Game &game, u32 object, float value)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0u), value);
    func_0896A9C4(game, object, 0u, 0u, frame.at(0u), 0u);
}

// Calls two functions picked from the pairs at self +0x14/+0x18 and +0x1C/+0x20 (an odd member holds a table offset; the
// second call gets the first answer), then builds a holder from the result, assigns it to `output` and releases it.
GT_FUNCTION(0x08BEB7BCu, func_08BEB7BC, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 member = word(game, self + 0x18u);
    const u32 object = word(game, holder);
    const u32 adjust = word(game, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, word(game, target) + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, object}).v0;
    const u32 second_member = word(game, self + 0x20u);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    u32 second_function = 0u;
    if ((second_member & 1u) != 0u) {
        const u32 table = word(game, second_target);
        second_function = word(game, table + word(game, self + 0x1Cu));
    } else {
        second_function = word(game, self + 0x1Cu);
    }
    const u32 result = call_address(game, second_function, {second_target, second_member, answer}).v0;
    func_08B88F44(game, frame.at(4u), result);
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 text = word(game, frame.at(4u));
    if (text - 0xCu != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) func_08B8542C(game, text - 0xCu);
    }
}

// Drops the record at `buffer` from the vector at `container` (0x30-byte records, end at +4): the later records move
// down by one (the 0x2C bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns buffer.
GT_FUNCTION(0x08BECA44u, func_08BECA44, Word, (Game &game, u32 container, u32 buffer)) {
    Frame frame(game, 0x10u);
    u32 end = word(game, container + 4u);
    if (buffer + 0x30u != end) {
        const s32 units = signed_of(end - (buffer + 0x30u)) >> 4;
        // Exact division by 3: the low word of the product with the inverse of 3.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xAAAAAAABu);
        if (moved > 0) {
            u32 record = buffer;
            for (s32 index = 0; index != moved; ++index, record += 0x30u) {
                for (u32 offset = 4u; offset < 0x30u; offset += 4u) put(game, record + offset, word(game, record + 0x30u + offset));
            }
            end = word(game, container + 4u);
        }
    }
    const u32 last = end - 0x30u;
    put(game, container + 4u, last);
    const u32 table = word(game, end - 0x30u);
    call_address(game, word(game, table), {last});
    return buffer;
}

// Removes the record at `destination` from the vector at `self` (0x28-byte records, end at +4): the later records move
// down by one (the 0x24 bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns destination.
GT_FUNCTION(0x08BF4814u, func_08BF4814, Word, (Game &game, u32 self, u32 destination)) {
    Frame frame(game, 0x10u);
    u32 end = word(game, self + 4u);
    if (destination + 0x28u != end) {
        const s32 units = signed_of(end - (destination + 0x28u)) >> 3;
        // Exact division by 5: the low word of the product with the inverse of 5.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xCCCCCCCDu);
        if (moved > 0) {
            u32 record = destination;
            for (s32 index = 0; index != moved; ++index, record += 0x28u) {
                for (u32 offset = 4u; offset < 0x28u; offset += 4u) put(game, record + offset, word(game, record + 0x28u + offset));
            }
            end = word(game, self + 4u);
        }
    }
    const u32 last = end - 0x28u;
    put(game, self + 4u, last);
    const u32 table = word(game, end - 0x28u);
    call_address(game, word(game, table), {last});
    return destination;
}

} // namespace gt::game
