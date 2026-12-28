// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// When the object at self+0x78 exists: gets two floats from it, builds the transform, applies self+0x90/0x94 with those
// two floats (factor self+0xA0) and finishes with 0x089C1AD4.
GT_FUNCTION(0x089C1AE0u, func_089C1AE0, Void, (Game &game, Ptr<Object_089C172C> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector4, local_10, 0x10u);
    GT_LOCAL(float, first, 0u);
    GT_LOCAL(float, second, 4u);
    const u32 object = self->f78;
    if (object == 0u) return;
    func_0896A35C(game, object, 0u, 0u, &first, &second);
    func_089C172C(game, self, self->f78);
    const float offset_y = self->f90.f4;
    const float offset_x = self->f90.f0;
    const float factor = self->fA0;
    local_10.y = offset_y;
    local_10.x = offset_x;
    local_10.w = second;
    local_10.z = first;
    func_089C19E8(game, self, &local_10, factor);
    func_089C1AD4(game, self);
}

// Builds three temporaries (two strings, the second from `text`) and stores the pair returned by 0x08C35350 for self+0x24 in
// the structure on the stack.
GT_FUNCTION(0x08AAE678u, func_08AAE678, Void, (Game &game, u32 self, Ptr<u32> context, Ptr<u32> text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(u32, first, 8u);
    const u32 second = frame.at(0xCu);
    func_08A6972C(game, &first, context);
    func_08AAE214(game, second, text);
    const u64 found = func_08C35350(game, self + 0x24u, address_of(first));
    const u32 low = static_cast<u32>(found);
    put(game, frame.at(0x14u), static_cast<u32>(found >> 32));
    local_0 = low;
    local_4 = u8_at(game, frame.at(0x14u));
    put(game, frame.at(0x10u), low);
    gt_core_holder_destroy(game, second);
    func_08A69D68(game, &first);
}

} // namespace gt::game
