// Functions that share the helpers of this file.
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void report_if_null(Game &game, u32 pointer) {
    if (pointer == 0u) gt_core_null_object_check(game);
}

void halfword_outputs(Game &game, u32 object, u32 offset, u32 out0, u32 out1, u32 out2, u32 out3) {
    const u32 outputs[4] = {out0, out1, out2, out3};
    for (u32 i = 0u; i < 4u; ++i) {
        if (outputs[i] == 0u) continue;
        put(game, outputs[i], static_cast<u32>(s16_at(game, object + offset + 2u * i)));
    }
}

} // namespace

// Copies the four signed halfwords at object + 0x120 to the outputs that are not null.
GT_FUNCTION(0x0899A9E4u, func_0899A9E4, Void, (Game &game, u32 object, u32 out0, u32 out1, u32 out2, u32 out3)) {
    halfword_outputs(game, object, 0x120u, out0, out1, out2, out3);
}

// Changes the byte at self + 0x8C to flag (low 8 bits) and moves the value of func_089D9B88 to match; returns the byte if unchanged.
GT_FUNCTION(0x089D9DA4u, func_089D9DA4, Word, (Game &game, u32 self, u32 flag)) {
    const u32 wanted = flag & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 current = u8_at(game, self + 0x8Cu);
    if (current == wanted) return current;
    const float a = func_089D83F4(game, self);
    const float b = func_089D8410(game, self);
    float value = float_at(game, self + 0x9Cu);
    const float sum = a + b;
    float other = float_at(game, self + 0x90u);
    put8(game, self + 0x8Cu, wanted);
    other = other - a;
    value = value - sum;
    value = value - other;
    frame.close();
    // When both terms are NaN the result is that of b, as in `add.s f12, f0, f12`; a plain `b + value` lets the compiler swap them.
    return func_089D9B88(game, self, std::isnan(b) ? b + b : b + value);
}

// Copies the four signed halfwords at object + 0x118 to the outputs that are not null.
GT_FUNCTION(0x08A0D048u, func_08A0D048, Void, (Game &game, u32 object, u32 out0, u32 out1, u32 out2, u32 out3)) {
    halfword_outputs(game, object, 0x118u, out0, out1, out2, out3);
}

// Constructor of the object at self: sets its table and members; ends in func_08C22DDC on the member at +0x24.
GT_FUNCTION(0x08A62B98u, func_08A62B98, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCB980u);
    const u32 member = self + 0x24u;
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, func_08A5CB28(game));
    put(game, member + 4u, 0u);
    put(game, member + 8u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, func_08A72818(game, 0u, 0u, 0u, 1u));
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    func_08A76AA0(game, self + 0x4Cu);
    put(game, self + 0x50u, 0u);
    gt_core_holder_copy_2(game, self + 0x54u, 0x08CF6ED8u);
    put8(game, self + 0x58u, u8_at(game, 0x08CFF20Cu));
    frame.close();
    return func_08C22DDC(game, member, 0xAu);
}

// Returns the count at self->0x30->0x30->0x18 and stores it plus one there, reporting null links on the way.
GT_FUNCTION(0x08A8C384u, func_08A8C384, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, self + 0x30u);
    report_if_null(game, first);
    const u32 second = word(game, first + 0x30u);
    report_if_null(game, second);
    const u32 owner = word(game, self + 0x30u);
    const u32 count = word(game, second + 0x18u);
    report_if_null(game, owner);
    const u32 inner = word(game, owner + 0x30u);
    report_if_null(game, inner);
    put(game, inner + 0x18u, count + 1u);
    return count;
}

} // namespace gt::game
