// Functions that share the helpers of this file.
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Stores the two floats at self + 0x18 and + 0x20, turns the second (through 0x08B70F28 and the double helpers: times pi, then
// 0x08B71720 with 180.0) into an angle, and leaves 0x08B662C4(angle) at self + 0x24 and 0x08B66524(angle) at self + 0x28.
GT_FUNCTION(0x088F65E4u, set_value_and_angle, Void, (Game &game, Ptr<Object_088F65E4> self, float first, float degrees)) {
    GT_FRAME(0x20u);
    self->f18 = first;
    self->degrees = degrees;
    const u64 wide = float_to_double(game, degrees);
    const u64 scaled = multiply_doubles(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32), 0x54442D18u, 0x400921FBu);
    const u64 radians = divide_doubles(game, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32), 0u, 0x40668000u);
    const float angle = double_to_float(game, static_cast<u32>(radians), static_cast<u32>(radians >> 32));
    self->cosine = compute_cosine_2(game, angle);
    self->sine = compute_sine_2(game, angle);
}

// Tears down the object: its vtable becomes 0x08CCE158; the vectors at +0xE4 and +0xCC each go through 0x08BEEA84 and free their
// storage (0x08A5BC54) when the begin is not null; the owner at +0x30 is released by 0x08B60804 (and 0x08B8542C when that answers
// 0 or less) unless it is the shared empty one. Returns 0x0897D548(object).
GT_FUNCTION(0x08BEF6F4u, Class_08CCE158_destroy, Word, (Game &game, Ptr<Object_0897D5D0> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCE158);
    const Ptr<Object_089ACCA0_1> list_e4 = address_of(object->right_vector);
    func_08BEEA84(game, list_e4->begin, list_e4->end);
    const Ptr<Object_08984824_answer> begin_e4 = list_e4->begin;
    if (begin_e4 != 0u) free_memory(game, begin_e4);
    const Ptr<Object_089ACCA0_1> list_cc = address_of(object->left_vector);
    func_08BEEA84(game, list_cc->begin, list_cc->end);
    const Ptr<Object_08984824_answer> begin_cc = list_cc->begin;
    if (begin_cc != 0u) free_memory(game, begin_cc);
    const u32 owner = object->style;
    const u32 header = owner - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 released = exchange_and_add(game, owner - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(released) <= 0) String_free_block(game, header);
    }
    return func_0897D548(game, pointer_cast<u32>(object));
}

} // namespace gt::game
