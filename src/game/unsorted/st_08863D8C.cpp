// Structured rewrites of functions from 08863D8C on, in address order (each was a register-style body before; same address, same behaviour).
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

// (self, a, b, c, d): stores the four words at self+4..+0x10 and resets the flags; v0 = 1.
GT_FUNCTION(0x08865F04u, func_08865F04, Void, (Game &game, Ptr<Object_08865F04> self, Ptr<Object_08865F04_1> a1, Ptr<Object_08865F04_2> a2, Ptr<Object_08865F04_2> a3, Ptr<Object_08865F04_4> a4)) {
    self->f4 = a1;
    self->f8 = a2;
    self->fC = a3;
    self->f10 = a4;
    self->f19 = 1u;
    self->f24 = 0u;
    self->f18 = 1u;
    self->f1C = 0u;
    self->f20 = 0u;
}

// (out, size, record, source, n, outputs): clears `out`, then under the lock 0x08CE2DCC resolves it in `record`, takes
// the source's value and refines it twice through the outputs (the first n are 48 bytes apart) or a local holder.
GT_FUNCTION(0x088661B8u, func_088661B8, Void, (Game &game, Ptr<u8> out, u32 size, Ptr<Object_088661B8_2> record, Ptr<Object_088661B8_3> source, s32 count, Ptr<Object_088661B8_5> outputs)) {
    constexpr u32 kLock = 0x08CE2DCCu;
    Frame frame(game, 0x50u);
    gt_libc_memset(game, out, 0u, size);
    gt_libc_page_heap_heap_lock(game, kLock);
    func_088666E8(game);
    const Ptr<u8> resolved = func_08866830(game, record, pointer_cast<Object_08866830_1>(out));
    Ptr<Object_088975D0_1> value = func_088A6AB4(game, source, resolved);
    func_08897B8C(game, frame.at(0u));
    CarDriverParameter_set_type(game, frame.at(0u), 0xFFFFFFFFu);
    for (s32 i = 0; i < 2; ++i, ++outputs) {
        value = func_088975D0(game, i < count ? outputs.address : frame.at(0u), value);
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
    func_088978B4(game, frame.at(0u));
}

// Writes five floats of the table at 0x08CE2DF4 through the pointers a1..t1 (v0 = the first float, f0 = the fourth).
GT_FUNCTION(0x08866980u, func_08866980, Void, (Game &game, u32, Ptr<float> a1, Ptr<float> a2, Ptr<float> a3, Ptr<float> a4, Ptr<float> a5)) {
    const float first = float_at(game, 0x08CE2DF4u);
    *a1 = first;
    const float second = float_at(game, 0x08CE2DF8u);
    *a2 = second;
    const float third = float_at(game, 0x08CE2DFCu);
    *a3 = third;
    const float fourth = float_at(game, 0x08CE2E00u);
    *a4 = fourth;
    *a5 = float_at(game, 0x08CE2E04u);
}

// Sets the word +0x18 of the object pointed to by 0x08CFFAAC to 1 (v0 = 1).
GT_FUNCTION(0x08866FA8u, func_08866FA8, Void, (Game &game)) {
    put(game, word(game, 0x08CFFAACu) + 0x18u, 1u);
}

// v0 = 0x08867150(word at *a0, a1, a2, a3, t0).
GT_FUNCTION(0x0886724Cu, func_0886724C, Word, (Game &game, Ptr<Object_0886724C> a0, u32 a1, Ptr<Vector3> a2, Ptr<Object_08867150_3> a3, Ptr<float> a4)) {
    Frame frame(game, 0x10u);
    return func_08867150(game, a0->f0, a1, a2, a3, a4);
}

} // namespace gt::game
