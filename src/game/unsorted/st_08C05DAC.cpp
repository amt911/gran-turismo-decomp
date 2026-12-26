// Structured rewrites of functions from 08C05DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C05DAC {

using namespace gt::game::structured;

namespace {

// The code address of a member function pointer {function, adjust} on `object`: with the low bit of adjust set, `function` is
// an offset into the table at +0 of the adjusted object.
static u32 member_function_r551(Runtime &rt, u32 object, u32 adjust, u32 function) {
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) != 0u) return word(rt, word(rt, target) + function);
    return function;
}

} // namespace

} // namespace st_08C05DAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C05DAC;

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then the member at self+0x1C/+0x20 on its answer, which
// writes a temporary string; builds a holder from it, assigns that to `output` and releases both. a0 = self, a1 = output, a2 = holder.
GT_FUNCTION(0x08C05DACu, func_08C05DAC, Void, (Game &game, u32 self, u32 output, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 object = word(game, holder);
    const u32 function = word(game, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(game, member_function_r551(game, object, adjust, function), {receiver, function, object}).v0;
    const u32 second_adjust = word(game, self + 0x20u);
    const u32 second_target = member_function_r551(game, answer, second_adjust, word(game, self + 0x1Cu));
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    call_pointer(game, second_target, {frame.at(4u), second_receiver, answer});
    func_08BE9EEC(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {  // the shared empty string is not counted
        return;
    }
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
}

// Inserts a copy of the 0xC-byte value at position in the vector {begin, end, capacity end}, doubling the storage when full.
// a0 = vector, a1 = position, a2 = value.
GT_FUNCTION(0x08C1FC90u, func_08C1FC90, Word, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            const u32 third = word(game, end - 4u);
            const u32 second = word(game, end - 8u);
            const u32 first = word(game, end - 0xCu);
            put(game, end + 8u, third);
            put(game, end, first);
            put(game, end + 4u, second);
            end = word(game, vector + 4u);
        }
        const u32 last = end - 0xCu;
        // Exact division by 12: a shift, then the inverse of 3 modulo 2^32 (not the same as / 12 for a stray position).
        const s32 moves = signed_of(static_cast<u32>(signed_of(last - position) >> 2) * 0xAAAAAAABu);
        put(game, vector + 4u, end + 0xCu);
        const u32 third = word(game, value + 8u);
        const u32 first = word(game, value);
        const u32 second = word(game, value + 4u);
        if (moves > 0) {
            u32 destination = last;
            for (s32 i = 0; i < moves; ++i) {
                const u32 source = destination - 0xCu;
                const u32 moved_first = word(game, source);
                const u32 moved_second = word(game, source + 4u);
                const u32 moved_third = word(game, source + 8u);
                put(game, destination, moved_first);
                put(game, destination + 4u, moved_second);
                put(game, destination + 8u, moved_third);
                destination = source;
            }
        }
        put(game, position + 4u, second);
        put(game, position, first);
        put(game, position + 8u, third);
        return first;
    }

    u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 2) * 0xAAAAAAABu;
    if (size == 0x15555555u) {
        const u32 answer = static_cast<u32>(func_08B5ADDC(game, 0x08CB026Cu));
        size = answer;
    }
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 12u;
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    const u32 slot = func_08C1FC50(game, word(game, vector), position, storage);
    if (slot != 0u) {
        const u32 third = word(game, value + 8u);
        const u32 first = word(game, value);
        const u32 second = word(game, value + 4u);
        put(game, slot + 8u, third);
        put(game, slot, first);
        put(game, slot + 4u, second);
    }
    const u32 new_end = func_08C1FC50(game, position, word(game, vector + 4u), slot + 0xCu);
    func_08C1FC40(game, word(game, vector), word(game, vector + 4u));
    const u32 begin = word(game, vector);
    if (begin != 0u) func_08A5BC54(game, begin);
    put(game, vector + 8u, storage + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, storage);
    return storage + bytes;
}

// Builds a 0x24-byte object for `owner` (second argument), copies into it the two words of `range` (third) and of `pair`
// (fourth), wraps it in a holder and hands that holder to the first argument.
GT_FUNCTION(0x08C28418u, func_08C28418, Word, (Game &game, u32 self, u32 owner, u32 range, u32 pair)) {
    Frame frame(game, 0x40u);
    const u32 range_second = word(game, range + 4u);
    const u32 range_first = word(game, range);
    const u32 pair_first = word(game, pair);
    const u32 pair_second = word(game, pair + 4u);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, object, owner);
    put(game, object, 0x08CD4180u);
    put(game, object + 0x18u, range_second);
    put(game, object + 0x14u, range_first);
    put(game, object + 0x20u, pair_second);
    put(game, object + 0x1Cu, pair_first);
    put(game, frame.at(0u), object);
    // a3 still holds the upper half of the address 0x08B867AC the original compares against.
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, self, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

} // namespace gt::game
