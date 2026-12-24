// Structured rewrites of functions from 0880BD18 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Constructor of the object at `self`: runs the base constructor 0x0896BDF8, then stores the vtables 0x08CBA148 and
// 0x08CBA380 and clears the words at +0xE8 and +0xEC.
void func_0880BD18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBA148u);
    put(rt, self + 0x38u, 0x08CBA380u);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0xE8u, 0u);
    give(ctx, 0x08CBA148u);
}

} // namespace st_0880BD18
} // namespace gt::game

GT_DECOMP(0x0880BD18u, gt::game::st_0880BD18::func_0880BD18, gt::ReturnKind::Word);
