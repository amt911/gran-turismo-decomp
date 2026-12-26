// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void element_copy_value(Runtime &rt, u32 dest, u32 source) {
    const u32 first = word(rt, source + 4u);
    const u32 second = word(rt, source + 8u);
    const float f0 = float_at(rt, source + 0xCu);
    const float f1 = float_at(rt, source + 0x10u);
    const float f2 = float_at(rt, source + 0x14u);
    const float f3 = float_at(rt, source + 0x18u);
    const float f4 = float_at(rt, source + 0x1Cu);
    put(rt, dest + 4u, first);
    put(rt, dest + 8u, second);
    put_float(rt, dest + 0xCu, f0);
    put_float(rt, dest + 0x10u, f1);
    put_float(rt, dest + 0x14u, f2);
    put_float(rt, dest + 0x18u, f3);
    put_float(rt, dest + 0x1Cu, f4);
}

} // namespace

GT_FUNCTION(0x08C0D100u, func_08C0D100, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    constexpr u32 kElementLimit = 0x3FFFFFFu;
    constexpr u32 kElementSize = 0x40u;
    constexpr u32 kElementVtable = 0x08CCFC90u;
    Frame frame(game, 0x80u);
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        // Full: 2 * size elements (0x40 bytes when empty), the element at position, then the tail.
        const u32 begin = word(game, vector);
        s32 size = static_cast<s32>(end - begin) >> 6;
        if (static_cast<u32>(size) == kElementLimit) {
            // std::__throw_length_error("vector::_M_insert_aux"): does not return.
            func_08B5ADDC(game, 0x08CA85BCu);
            return;
        }
        u32 bytes;
        if (size == 0) {
            bytes = kElementSize;
        } else {
            const u32 doubled = static_cast<u32>(size) << 1;
            bytes = doubled < static_cast<u32>(size) ? 0u - kElementSize : doubled << 6;
        }
        const u32 fresh = func_08A5BC20(game, bytes, 4u);
        const u32 constructed = func_08BE8588(game, word(game, vector), position, fresh);
        if (constructed != 0u) {
            element_copy_value(game, constructed, value);
            put(game, constructed, kElementVtable);  // delay slot of the first call
            func_089FA280(game, constructed + 0x20u, value + 0x20u);
            func_089FA280(game, constructed + 0x30u, value + 0x30u);
        }
        const u32 end_stale = word(game, vector + 4u);
        const u32 copied_to = func_08BE8588(game, position, end_stale, constructed + kElementSize);
        const u32 begin_again = word(game, vector);
        func_08BE5988(game, begin_again, word(game, vector + 4u), frame.at(0u));
        const u32 begin_final = word(game, vector);
        if (begin_final != 0u) {
            func_08A5BC54(game, begin_final);
        }
        const u32 new_end = fresh + bytes;
        put(game, vector + 8u, new_end);
        put(game, vector + 4u, copied_to);
        put(game, vector, fresh);
        return;
    }
    if (end != 0u) {
        // Move the last element into the slot being appended, so the insert has a hole to shift into.
        const u32 last = end - kElementSize;
        element_copy_value(game, end, last);
        put(game, end, kElementVtable);  // delay slot of the first call
        func_089FA280(game, end + 0x20u, last + 0x20u);
        func_089FA280(game, end + 0x30u, last + 0x30u);
        end = word(game, vector + 4u);
    }
    put(game, vector + 4u, end + kElementSize);
    // The value's own copy on the frame: vtable at +4, its body from +8, members at +0x24 / +0x34.
    put(game, frame.at(4u), kElementVtable);
    put(game, frame.at(8u), word(game, value + 4u));
    put(game, frame.at(0xCu), word(game, value + 8u));
    for (u32 index = 0u; index < 5u; ++index)
        put_float(game, frame.at(0x10u + 4u * index), float_at(game, value + 0xCu + 4u * index));
    func_089FA280(game, frame.at(0x24u), value + 0x20u);
    func_089FA280(game, frame.at(0x34u), value + 0x30u);
    const u32 new_end = word(game, vector + 4u);
    const u32 hole = new_end - 2u * kElementSize;
    const s32 moves = static_cast<s32>(hole - position) >> 6;
    for (s32 index = 0; index < moves; ++index) {
        const u32 target = hole - static_cast<u32>(index) * kElementSize;
        const u32 source = hole - (static_cast<u32>(index) + 1u) * kElementSize;
        element_copy_value(game, target, source);
        func_089FB570(game, target + 0x20u, source + 0x20u);
        func_089FB570(game, target + 0x30u, source + 0x30u);
    }
    put_float(game, position + 0xCu, float_at(game, frame.at(0x10u)));
    put_float(game, position + 0x10u, float_at(game, frame.at(0x14u)));
    put(game, position + 4u, word(game, frame.at(8u)));
    put_float(game, position + 0x14u, float_at(game, frame.at(0x18u)));
    put_float(game, position + 0x18u, float_at(game, frame.at(0x1Cu)));
    put_float(game, position + 0x1Cu, float_at(game, frame.at(0x20u)));
    put(game, position + 8u, word(game, frame.at(0xCu)));
    func_089FB570(game, position + 0x20u, frame.at(0x24u));
    func_089FB570(game, position + 0x30u, frame.at(0x34u));
    put(game, frame.at(4u), kElementVtable);
    func_089F9B74(game, frame.at(0x34u));
    func_089F9B74(game, frame.at(0x24u));
    func_089D6684(game, frame.at(4u));
}

} // namespace gt::game
