// Structured rewrites of functions from 08AF4294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies the holder's object (word at +4, else the word at +8) to self: runs the object's virtual at vtable + 8 with
// (self, object), or builds a record on the stack (0x08B4E648) and applies it (0x08B4E734). Returns self in v0.
GT_FUNCTION(0x08AF4294u, func_08AF4294, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x50u);
    u32 object = word(game, holder + 4u);
    if (object == 0u) object = word(game, holder + 8u);
    if (object != 0u) {
        call_virtual(game, object, 8u, {self, object});
    } else {
        func_08B4E648(game, frame.at(0u));
        func_08B4E734(game, self, frame.at(0u));
    }
    return self;
}

// Fills the result record (a0) from the source (a1): +4 = 0x08B65F0C(1 / source[+0x14]) * 0x42E52EE0, +0x10 =
// source[+0x14] / source[0], +8 = 0x08AF49B4(source), +0xC = 0x08AF49D0(source).
GT_FUNCTION(0x08AF4504u, func_08AF4504, Void, (Game &game, u32 result, u32 source)) {
    Frame frame(game, 0x10u);
    const float inverse = func_08B65F0C(game, 1.0f / float_at(game, source + 0x14u));
    put_float(game, result + 4u, inverse * float_of(0x42E52EE0u));
    put_float(game, result + 0x10u, float_at(game, source + 0x14u) / float_at(game, source));
    const float value_b = func_08AF49B4(game, source);
    put_float(game, result + 8u, value_b);
    const float value_c = func_08AF49D0(game, source);
    put_float(game, result + 0xCu, value_c);
}

// Builds a record (self = a0) from the source (a1) and amount (f12): asks the source's virtual +0xC for a vector in
// the stack slot, 0x08AF4478(self, vector, amount), the source's virtual +8 into the frame, then 0x08AF4504.
GT_FUNCTION(0x08AF4580u, func_08AF4580, Void, (Game &game, u32 self, u32 source, float amount)) {
    Frame frame(game, 0xA0u);
    const u32 vector = frame.at(0x40u);
    call_virtual(game, source, 0xCu, {vector, source}, {amount});
    func_08AF4478(game, self, vector, amount);
    call_virtual(game, source, 8u, {frame.at(0u), source});
    func_08AF4504(game, self, frame.at(0u));
}

// index = 0x08AF5668(self); returns 0 when index is negative, else self[+0x9C] + index * 128.
GT_FUNCTION(0x08AF569Cu, func_08AF569C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08AF5668(game, self, a1, a2, a3);
    if (signed_of(index) < 0) {
        return 0u;
    }
    return word(game, self + 0x9Cu) + index * 128u;
}

// Builds the out matrix (a0): translation from the position a1 (0x08B4E9D4) and the matrix of the vector a2
// (0x08B4B114) sent to out. With axis a3 non-zero and order t0 under 6, runs the three axis setters
// 0x08B4F2E4/0x08B4F3B0/0x08B4F47C in the order's permutation. v0 = last call, or order < 6 when axis is 0.
GT_FUNCTION(0x08AF5830u, func_08AF5830, Void, (Game &game, u32 out, u32 position, u32 vector, u32 axis, u32 order)) {
    Frame frame(game, 0xB0u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x80u, word(game, position));
    put(game, sp + 0x84u, word(game, position + 4u));
    put(game, sp + 0x88u, word(game, position + 8u));
    put_float(game, sp + 0x8Cu, 1.0f);
    put_float(game, sp + 0x50u, 1.0f);
    put_float(game, sp + 0x64u, 1.0f);
    put_float(game, sp + 0x78u, 1.0f);
    for (const u32 offset : {0x60u, 0x70u, 0x54u, 0x74u, 0x58u, 0x68u, 0x5Cu, 0x6Cu, 0x7Cu}) put(game, sp + offset, 0u);
    func_08B4E9D4(game, out, sp + 0x50u);
    put(game, sp, word(game, vector));
    put(game, sp + 4u, word(game, vector + 4u));
    put(game, sp + 8u, word(game, vector + 8u));
    put(game, sp + 0xCu, word(game, vector + 0xCu));
    func_08B4B114(game, sp, sp + 0x10u, 0.0f, 0.0f, 0.0f);
    func_08B4E9D4(game, out, sp + 0x10u);
    if (axis == 0u) {
        return;
    }
    if (order >= 6u) {
        return;
    }
    static constexpr u32 kSetters[3] = {0x08B4F2E4u, 0x08B4F3B0u, 0x08B4F47Cu};
    static constexpr u32 kOffsets[3] = {0u, 4u, 8u};
    static constexpr unsigned kOrders[6][3] = {{2u, 1u, 0u}, {0u, 2u, 1u}, {1u, 0u, 2u},
                                              {1u, 2u, 0u}, {2u, 0u, 1u}, {0u, 1u, 2u}};
    for (unsigned step = 0; step < 3u; ++step) {
        const unsigned slot = kOrders[order][step];
        call_address(game, kSetters[slot], {out}, {float_at(game, axis + kOffsets[slot])});
    }
}

// When object[+0x9C] is set: builds the optional whole vector (a3, default 0/0/0/1) at sp + 0xC and the optional part
// vector (t0, default 0/0/0) at sp, then calls 0x08AF5D60(object, u16[+0x8C], whole, part, a1, a2). v0 = flag if clear.
GT_FUNCTION(0x08AF61A4u, func_08AF61A4, Void,
            (Game &game, u32 object, u32 forwarded_1, u32 forwarded_2, u32 whole_source, u32 part_source)) {
    Frame frame(game, 0x30u);
    const u32 flag = word(game, object + 0x9Cu);
    if (flag == 0u) {
        return;
    }
    float whole_x = 0.0f, whole_y = 0.0f, whole_z = 0.0f, whole_w = 1.0f;
    if (whole_source != 0u) {
        whole_x = float_at(game, whole_source);
        whole_y = float_at(game, whole_source + 4u);
        whole_z = float_at(game, whole_source + 8u);
        whole_w = float_at(game, whole_source + 0xCu);
    }
    float part_x = 0.0f, part_y = 0.0f, part_z = 0.0f;
    if (part_source != 0u) {
        part_x = float_at(game, part_source);
        part_y = float_at(game, part_source + 4u);
        part_z = float_at(game, part_source + 8u);
    }
    put_float(game, frame.at(0xCu), whole_x);
    put_float(game, frame.at(0x10u), whole_y);
    put_float(game, frame.at(0x14u), whole_z);
    put_float(game, frame.at(0x18u), whole_w);
    put_float(game, frame.at(0u), part_x);
    put_float(game, frame.at(4u), part_y);
    put_float(game, frame.at(8u), part_z);
    func_08AF5D60(game, object, u16_at(game, object + 0x8Cu), frame.at(0xCu), frame.at(0u), forwarded_1, forwarded_2);
}

// Copies the 3-float vector at a2 to the stack, 0x08AF56D8(answer, a3, t0, t1), then 0x08B4BAA8(self, sp),
// 0x08B4AA34(a1, a1, sp) and 0x08B4B858(self, answer).
GT_FUNCTION(0x08AF639Cu, func_08AF639C, Void, (Game &game, u32 self, u32 other, u32 vector, u32 source, u32 offsets, u32 mode)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    const u32 answer = frame.at(0xCu);
    func_08AF56D8(game, answer, source, offsets, mode);
    put(game, sp, word(game, vector));
    put(game, sp + 4u, word(game, vector + 4u));
    put(game, sp + 8u, word(game, vector + 8u));
    func_08B4BAA8(game, self, sp);
    func_08B4AA34(game, other, other, sp);
    func_08B4B858(game, self, answer);
}

} // namespace gt::game
