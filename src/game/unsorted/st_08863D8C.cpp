// Structured rewrites of functions from 08863D8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08863D8C {

using namespace gt::game::structured;

namespace {

// The counted pair at `slot` (data) / `slot + 4` (count): data stored, the new count retained, the replaced one released, count stored.
static void counted_assign_511(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 data, u32 counted) {
    put(rt, slot, data);
    if (counted == word(rt, slot + 4u)) return;
    retain_block(rt, ctx, counted);
    release_block(rt, ctx, word(rt, slot + 4u));
    put(rt, slot + 4u, counted);
}

// Copies one 0x10-byte element (two counted pairs) and retains both counts.
static void counted_pair_copy_511(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    put(rt, destination, word(rt, source));
    put(rt, destination + 4u, word(rt, source + 4u));
    retain_block(rt, ctx, word(rt, source + 4u));
    put(rt, destination + 8u, word(rt, source + 8u));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    retain_block(rt, ctx, word(rt, source + 0xCu));
}

} // namespace

} // namespace st_08863D8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08863D8C;

// Stores the four words at self+4..+0x10 and resets the flags.
GT_FUNCTION(0x08865F04u, set_members_and_reset_flags, Void, (Game &game, Ptr<Object_08865F04> self, Ptr<Object_08865F04_1> first, Ptr<Object_08865F04_2> second, Ptr<Object_08865F04_2> third, Ptr<Object_08865F04_4> fourth)) {
    self->f4 = first;
    self->f8 = second;
    self->fC = third;
    self->f10 = fourth;
    self->f19 = 1u;
    self->f24 = 0u;
    self->f18 = 1u;
    self->f1C = 0u;
    self->f20 = 0u;
}

// (out, size, record, source, n, outputs): clears `out`, then under the lock 0x08CE2DCC resolves it in `record`, takes
// the source's value and refines it twice through the outputs (the first n are 48 bytes apart) or a local holder.
GT_FUNCTION(0x088661B8u, build_driver_parameters_from_record, Void, (Game &game, Ptr<u8> out, u32 size, Ptr<Object_088661B8_2> record, Ptr<Object_088661B8_3> source, s32 count, Ptr<Object_088661B8_5> outputs)) {
    constexpr u32 kLock = &g_car_parameter_record_mutex;
    GT_FRAME(0x50u);
    gt_libc_memset(game, out, 0u, size);
    gt_libc_page_heap_heap_lock(game, kLock);
    func_088666E8(game);
    const Ptr<u8> resolved = serialize_record_2(game, record, pointer_cast<Object_08866830_1>(out));
    Ptr<Object_088975D0_1> value = func_088A6AB4(game, source, resolved);
    Class_08CC1FF0_construct(game, frame.at(0u));
    CarDriverParameter_set_type(game, frame.at(0u), 0xFFFFFFFFu);
    for (s32 i = 0; i < 2; ++i, ++outputs) {
        value = copy_record_out(game, i < count ? outputs.address : frame.at(0u), value);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
    release_held_object_2(game, frame.at(0u));
}

// Writes five floats of the table at 0x08CE2DF4 through the five pointers.
GT_FUNCTION(0x08866980u, get_five_floats, Void, (Game &game, u32, Ptr<float> out_first, Ptr<float> out_second, Ptr<float> out_third, Ptr<float> out_fourth, Ptr<float> out_fifth)) {
    const float first = g_owner_view_x;
    *out_first = first;
    const float second = g_owner_view_y;
    *out_second = second;
    const float third = g_owner_view_a;
    *out_third = third;
    const float fourth = g_owner_view_b;
    *out_fourth = fourth;
    *out_fifth = g_owner_view_extra;
}

// Sets the word +0x18 of the object pointed to by 0x08CFFAAC to 1 (v0 = 1).
GT_FUNCTION(0x08866FA8u, func_08866FA8, Void, (Game &game)) {
    put(game, g_global_manager + 0x18u, 1u);
}

// Calls 0x08867150 with the first word of `holder` as its object.
GT_FUNCTION(0x0886724Cu, project_point_to_screen_2, Word, (Game &game, Ptr<Object_0886724C> holder, u32 index, Ptr<Vector3> source, Ptr<Object_08867150_3> screen, Ptr<float> depth)) {
    GT_FRAME(0x10u);
    return project_point_to_screen(game, holder->f0, index, source, screen, depth);
}

} // namespace gt::game
