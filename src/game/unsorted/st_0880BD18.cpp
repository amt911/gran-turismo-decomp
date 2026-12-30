// Structured rewrites of functions from 0880BD18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBA.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BD18 {

using namespace gt::game::structured;

namespace {

// The digit's record (four floats, 16 bytes each) in the table whose pointer is at `table`; the float at +8 of the table, less one,
// is the digit of the record at +0x300.
static u32 digit_record_r40(Runtime &rt, u32 table, s32 digit) {
    const u32 base = word(rt, table);
    const u32 first = static_cast<u32>(gt::trunc_word(float_at(rt, base + 8u))) - 1u;
    return base + 0x300u + (static_cast<u32>(digit) - first) * 16u;
}
// Hands the record's four floats to 0x089DB078 for one slot of the object; v0 holds the record's address when it starts.
static void draw_record_r40(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 record) {
    give(ctx, record);
    call(rt, ctx, 0x089DB078u, {target, slot},
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}

} // namespace

} // namespace st_0880BD18
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0880BD18;

// Constructor of the object at `self`: runs the base constructor 0x0896BDF8, then stores the vtables 0x08CBA148 and
// 0x08CBA380 and clears the words at +0xE8 and +0xEC.
GT_FUNCTION(0x0880BD18u, mSceneFace_construct_2, Word, (Game &game, Ptr<mSceneFace> self)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mSceneFace;
    self->secondary_method_table = methods_08CBA380;
    self->current_object.f4 = 0u;
    self->current_object.f0 = 0u;
    return methods_of_mSceneFace;
}

} // namespace gt::game
