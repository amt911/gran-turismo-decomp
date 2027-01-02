// Structured rewrites of functions from 089B7A08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B7A08_r62 {

using namespace gt::game::structured;

} // namespace st_089B7A08_r62
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B7A08_r62;

// (object, count, holder): for count > 0 calls 0x08AC32A4(object), reads the object at the holder (null check
// 0x08CAA6B4), calls its virtual +0x54, and tail-calls 0x08AC337C with the first result and f0 as f12.
GT_FUNCTION(0x08A1FF94u, MSystemBGM_setVolume, Void, (Game &game, u32 object_arg, s32 count, Ptr<Object_08A1FF94_2> holder)) {
    u32 kept = 0u;
    float level = 0.0f;
    {
        GT_FRAME(0x10u);
        if (count <= 0) return;
        kept = func_08AC32A4(game);
        const Ptr<Object_08A1FF94_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->f0->f54;
        low_word_before(game, method);
        level = call_pointer(game, method, {object}).f0;
    }
    func_08AC337C(game, kept, level);
}

} // namespace gt::game
