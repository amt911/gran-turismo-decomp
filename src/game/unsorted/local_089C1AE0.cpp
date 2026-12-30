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
GT_FUNCTION(0x089C1AE0u, reset_geometry, Void, (Game &game, Ptr<mMoveActor> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector4, local_10, 0x10u);
    GT_LOCAL(float, first, 0u);
    GT_LOCAL(float, second, 4u);
    const u32 object = self->target_object;
    if (object == 0u) return;
    get_rectangle_by_mode(game, object, 0u, 0u, &first, &second);
    set_object_and_get_rectangle(game, self, self->target_object);
    const float offset_y = self->scaled_box.y;
    const float offset_x = self->scaled_box.x;
    const float factor = self->factor;
    local_10.y = offset_y;
    local_10.x = offset_x;
    local_10.w = second;
    local_10.z = first;
    set_vector_and_factor(game, self, &local_10, factor);
    func_089C1AD4(game, self);
}

// Builds three temporaries (two strings, the second from `text`) and stores the pair returned by 0x08C35350 for self+0x24 in
// the structure on the stack.
GT_FUNCTION(0x08AAE678u, insert_key_value, Void, (Game &game, u32 self, Ptr<u32> context, Ptr<u32> text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(u32, first, 8u);
    const u32 second = frame.at(0xCu);
    Symbol_copy(game, &first, context);
    func_08AAE214(game, second, text);
    const u64 found = find_or_insert_appended_key(game, self + 0x24u, address_of(first));
    const u32 low = static_cast<u32>(found);
    put(game, frame.at(0x14u), static_cast<u32>(found >> 32));
    local_0 = low;
    local_4 = u8_at(game, frame.at(0x14u));
    put(game, frame.at(0x10u), low);
    gt_core_holder_destroy(game, second);
    Symbol_release(game, &first);
}

} // namespace gt::game
