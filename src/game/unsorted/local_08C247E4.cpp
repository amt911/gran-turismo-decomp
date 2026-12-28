// Functions that share the helpers of this file.
#include "gt/types/08AB.hpp"
#include "gt/types/08C2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Scalar { Half, Byte };

} // namespace

// 0x08C247E4: a byte at +0x14 from the object's vtable slot 0x44.
GT_FUNCTION(0x08C247E4u, func_08C247E4, Word, (Game &game, Ptr<Object_08AB133C> self, Ptr<Object_08C247E4_1> holder)) {
    Frame frame(game, 0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x44u, {object}).v0;
    if (Scalar::Byte == Scalar::Half) put16(game, self + 0x14u, result);
    else self->f14 = result;
    return result;
}

} // namespace gt::game
