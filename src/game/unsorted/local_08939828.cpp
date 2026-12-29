// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

namespace vfpu {
using namespace gt::vfpu;
inline u32 read_scalar_bits(auto &context, u32 index) { return context.vfpu_scalar_bits(index); }
}

} // namespace

// Builds a stack buffer of ((self->field_4->field_18 + 0x1E) & ~0xF) bytes and runs func_089393B4(self, source, buffer)
// then func_089396F8(self, buffer, destination) over it.
GT_FUNCTION(0x08939828u, func_08939828, Void, (Game &game, Ptr<Object_089382B0> self, Ptr<u8> source, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {30u, 0x1Cu}, {31u, 0x20u}});
    VariableFrame locals(game, 0u);
    const u32 count = word(game, self->f4 + 0x18u);
    const Ptr<u8> buffer = locals.alloca_bytes(count, 0x1Eu, 4);
    func_089393B4(game, self, source, buffer);
    func_089396F8(game, self, buffer, destination);
}

// Builds a stack array of (word at 0x08D4069C) words rounded up to 16 bytes, fills it with func_08ADE2B4(buffer, 0), which
// returns the count, and hands buffer, count and self to func_08ADFD8C.
GT_FUNCTION(0x08ADFFF4u, func_08ADFFF4, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {30u, 0x18u}, {31u, 0x1Cu}});
    VariableFrame locals(game, 0u);
    func_08AEB808(game);
    const Ptr<u32> buffer = locals.alloca_bytes(g_08D4069C * 4u, 0xFu, 4);
    const u32 count = func_08ADE2B4(game, buffer, 0u);
    func_08AEB82C(game);
    func_08ADFD8C(game, buffer, static_cast<s32>(count), self);
}

// Gets an object from func_08B0A5F0(self, mode ^ 2) and returns its virtual +0xF0(object, mode == 2 ? value : -1, extra),
// or 0 when there is no object; the result is also left in v1.
GT_FUNCTION(0x08B0A6E0u, func_08B0A6E0, Word, (Game &game, Ptr<Object_08B0A5F0> self, u32 mode, u32 value, u32 extra)) {
    GT_FRAME(0x10u);
    const u32 kind = mode ^ 2u;
    const u32 middle = kind == 0u ? value : 0xFFFFFFFFu;
    const SavedAndReloaded saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    VisibleRegisters visible(game);
    visible.set(0u, middle);
    visible.set(1u, extra);
    const Ptr<Object_08B0A5F0_result> object = func_08B0A5F0(game, self);
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(game, object, 0xF0u, {object, middle, extra}).v0;
    high_word_before(game, answer);
    return answer;
}

// Distance between two points made from the 3-vector at `vector` by the two 4x4 matrices (VFPU), times `scale`.
// The original and the old C differ here only in the bits of a NaN left in the VFPU registers.
GT_FUNCTION(0x08B54104u, func_08B54104, Float, (Game &game, u32 vector, u32 first_matrix, u32 second_matrix, float scale)) {
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, first_matrix + 0x10u * column);
    vfpu::move_to(game.ctx, unaligned_word(game, vector), 0x01u);
    vfpu::move_to(game.ctx, unaligned_word(game, vector + 4u), 0x21u);
    vfpu::move_to(game.ctx, unaligned_word(game, vector + 8u), 0x41u);
    vfpu::transform(game.ctx, 2u, 0x28u, 1u, 4u, 3u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, second_matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 2u, 4u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 2u, 2u, 0u, 4u);
    vfpu::unary(game.ctx, 16u, 3u, 0x61u, 1u);
    vfpu::transform(game.ctx, 0u, 0x24u, 2u, 4u, 4u);
    vfpu::scale(game.ctx, 1u, 1u, 3u, 3u);
    vfpu::scale(game.ctx, 0u, 0u, 3u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 1u, 1u, 0u, 3u);
    vfpu::dot(game.ctx, 1u, 1u, 1u, 3u);
    vfpu::unary(game.ctx, 22u, 1u, 1u, 1u);
    return psp_mul(scale, float_of(vfpu::read_scalar_bits(game.ctx, 1u)));
}

// Looks up `value` (index func_08B5C2B0(value)) in the table at *(state + 4), bounded by the count at state + 8, and ends in
// func_08B5D3DC(out, value, entry). A zero or out-of-range entry is reported (func_08B5AFDC); if that returns, the original
// runs on into func_08B5D72C with its frame still open.
GT_FUNCTION(0x08B5D6B0u, func_08B5D6B0, Void, (Game &game, Ptr<Object_08B5D3DC> out, Ptr<Object_08B5D6B0_1> state, u32 value)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 index = func_08B5C2B0(game, value);
    const u32 last = state->f8 - 1u;
    u32 entry = 0u;
    if (index <= last) entry = state->f4[index];
    if (entry == 0u) {
        func_08B5AFDC(game, text_08CB57AC);
        const Ptr<Object_08B5D3DC> first = later_argument(game, 0u);
        const Ptr<Object_08B5D6B0_1> second = later_argument(game, 1u);
        const Ptr<Object_08B5D72C_2> third = later_argument(game, 2u);
        func_08B5D72C(game, first, second, third);
        return;
    }
    frame.close();
    func_08B5D3DC(game, out, value, entry);
}

// A variadic-style wrapper (spills a2..t3 into its own dead frame): returns func_08C46D6C(object).
GT_FUNCTION(0x08C46D74u, func_08C46D74, Word, (Game &game, Ptr<Object_08AFD524> object, u32)) {
    GT_SHARED_FRAME(0x30u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    for (u32 number = 2u; number < 8u; ++number) put(game, frame.at(0x10u + 4u * number), later_argument(game, number));
    return func_08C46D6C(game, object);
}

} // namespace gt::game
