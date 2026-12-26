// Structured rewrites of functions from 089C12F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C12F4 {

using namespace gt::game::structured;

// If a2 is not null and 0x089660E8(a2) answers 0, tail-calls the virtual slot +0x1EC of a2 with (a2, a1, a0); otherwise
// returns 0.
void func_089C36D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    if (object != 0u && call(rt, ctx, 0x089660E8u, {object}) == 0u) {
        tail_call(ctx, word(rt, word(rt, object) + 0x1ECu), {object, source, self});
    }
    give(ctx, 0u);
}

} // namespace st_089C12F4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C12F4;

// Locks the mutex at self+0x2B0, fills a member at self+0x230 from `argument`, calls virtual slot 0x1C on the object at
// self+0x264 (with self+0x22C) when it exists, then unlocks the mutex as a tail call.
GT_FUNCTION(0x089C12F4u, func_089C12F4, Void, (Game &game, u32 self, u32 value)) {
    const u32 mutex = self + 0x2B0u;
    const u32 member = self + 0x22Cu;
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    gt_libc_page_heap_heap_lock(game, mutex);
    func_08B855E0(game, self + 0x230u, value);
    const u32 object = word(game, self + 0x264u);
    if (object != 0u) call_virtual(game, object, 0x1Cu, {object, member});
    frame.close();
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Stores `object` at self+0x78 and tail-calls 0x0896A35C(object, self+0x80, self+0x84, self+0x88, self+0x8C).
GT_FUNCTION(0x089C172Cu, func_089C172C, Void, (Game &game, u32 self, u32 object)) {
    put(game, self + 0x78u, object);
    func_0896A35C(game, object, self + 0x80u, self + 0x84u, self + 0x88u, self + 0x8Cu);
}

// Initializes the object at a0 with the class name 0x08CF6ED8 (0x08A0FD20) and tail-calls the cast/init 0x089C218C(a0, a1).
GT_FUNCTION(0x089C2238u, func_089C2238, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    func_08A0FD20(game, out, 0x08CF6ED8u);
    frame.close();
    func_089C218C(game, out, source);
}

// Constructor: base 0x089B0EAC(self), vtable 0x08CCD190, +0x180 = -1, +0x184 = 2, member at +0x188 initialized by 0x08AFB4B4,
// +0x25C = 0; then rounds the two floats at 0x08CDE760/0x08CDE764 to whole numbers and stores them at +0xC/+8 of the object
// pointed to by 0x08CF68E8. Leaves v0/v1 as the address high half / loaded target.
GT_FUNCTION(0x089C5000u, func_089C5000, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    func_089B0EAC(game, self, a1);
    put(game, self, 0x08CCD190u);
    put(game, self + 0x180u, 0xFFFFFFFFu);
    put(game, self + 0x184u, 2u);
    func_08AFB4B4(game, self + 0x188u);
    put(game, self + 0x25Cu, 0u);
    const s32 first_whole = gt::trunc_word(float_at(game, 0x08CDE760u));
    const s32 second_whole = gt::trunc_word(float_at(game, 0x08CDE764u));
    const u32 target = word(game, 0x08CF68E8u);
    put_float(game, target + 0xCu, static_cast<float>(first_whole));
    put_float(game, target + 8u, static_cast<float>(second_whole));
    return 0x08CF0000u;
}

} // namespace gt::game

GT_DECOMP(0x089C36D4u, gt::game::st_089C12F4::func_089C36D4, gt::ReturnKind::Word);
