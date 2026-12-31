// Structured rewrites of functions from 089C12F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_089C12F4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C12F4;

// Locks the mutex at self+0x2B0, fills a member at self+0x230 from `argument`, calls virtual slot 0x1C on the object at
// self+0x264 (with self+0x22C) when it exists, then unlocks the mutex as a tail call.
GT_FUNCTION(0x089C12F4u, set_movie_name, Void, (Game &game, Ptr<Object_089C12F4> self, Ptr<u32> value)) {
    const u32 mutex = self + 0x2B0u;
    const u32 member = self + 0x22Cu;
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    gt_libc_page_heap_heap_lock(game, mutex);
    String_assign(game, address_of(self->movie_name), value);
    const u32 object = self->f264;
    if (object != 0u) call_virtual(game, object, 0x1Cu, {object, member});
    frame.close();
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Stores `object` at self+0x78 and tail-calls 0x0896A35C(object, self+0x80, self+0x84, self+0x88, self+0x8C).
GT_FUNCTION(0x089C172Cu, set_object_and_get_rectangle, Void, (Game &game, Ptr<mMoveActor> self, u32 object)) {
    self->target_object = object;
    get_rectangle_by_mode(game, object, address_of(self->base_box.x), address_of(self->base_box.y), address_of(self->base_box.z), address_of(self->base_box.w));
}

// Initializes the object at a0 with the class name 0x08CF6ED8 (0x08A0FD20) and tail-calls the cast/init 0x089C218C(a0, a1).
GT_FUNCTION(0x089C2238u, mMoveActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    func_08A0FD20(game, out, &g_empty_holder);
    frame.close();
    mMoveActor_take_or_empty(game, out, source);
}

// Constructor: base 0x089B0EAC(self), vtable 0x08CCD190, +0x180 = -1, +0x184 = 2, member at +0x188 initialized by 0x08AFB4B4,
// +0x25C = 0; then rounds the two floats at 0x08CDE760/0x08CDE764 to whole numbers and stores them at +0xC/+8 of the object
// pointed to by 0x08CF68E8. Leaves v0/v1 as the address high half / loaded target.
GT_FUNCTION(0x089C5000u, mRenderContextPSP_construct_2, Word, (Game &game, Ptr<Object_08809BB0_1> self, u32 a1)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    mRenderContext_construct(game, pointer_cast<Object_089A8CA8>(self), a1);
    self->method_table = pointer_cast<Object_08988F44_answer>(methods_of_mRenderContextPSP);
    self->colour_state.f8 = 0xFFFFFFFFu;
    self->colour_state.fC = 2u;
    Class_08CD77F0_construct(game, self + 0x188u);
    put(game, self + 0x25Cu, 0u);
    const s32 first_whole = gt::trunc_word(g_default_height);
    const s32 second_whole = gt::trunc_word(g_default_width);
    const Ptr<Object_089C5000_target> target = g_game_global;
    target->fC = static_cast<float>(first_whole);
    target->f8 = static_cast<float>(second_whole);
    return 0x08CF0000u;
}

} // namespace gt::game

