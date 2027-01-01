// Structured rewrites of functions from 089D7524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x089D7300 with (1, 0xFFFF).
GT_FUNCTION(0x089D7524u, func_089D7524, Word, (Game &game)) {
    return initialize_static_tables_3(game, 0x1u, 0xFFFFu);
}

// Calls 0x08C044BC on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x0897D66C with self.
GT_FUNCTION(0x089D7D14u, func_089D7D14, Word, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089D7D14_answer> answer = get_static_map(game);
        if (answer->f14 != 0u) return answer;
    }
    return func_0897D66C(game);
}

// Tail-calls 0x089D84E8 with (1, 0xFFFF).
GT_FUNCTION(0x089D86DCu, mInterpolator_enlist_at_start, Word, (Game &game)) {
    return mInterpolator_enlist_class(game, 0x1u, 0xFFFFu);
}

// Calls 0x08C04F64 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x08A10154 with self.
GT_FUNCTION(0x089D8EB8u, mInterpolator_property_map, Word, (Game &game, Ptr<mInterpolator> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089D8EB8_answer> answer = get_minterpolator_property_map(game);
        if (answer->f14 != 0u) return answer;
    }
    return mActor_property_map(game, pointer_cast<mNode>(self));
}

// Returns 0x08CF0000 and tail-calls 0x089D9080 with the word at 0x08CF5294.
GT_FUNCTION(0x089D95C4u, mInterpolator_fill_class, Word, (Game &game)) {
    return mInterpolator_register_members(game, g_m_interpolator_class);
}

// Copies the word at src+0x10 into self+0x170+0x10 after 0x089641C4(self+0x170), unless src is already self+0x170.
GT_FUNCTION(0x089DA90Cu, assign_holder_member_from_source, Void, (Game &game, Ptr<Object_089DA90C> holder, Ptr<Object_089DA90C_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089DA90C_member> member = address_of(holder->member);
    if (member != source) {
        Vector4_assign(game, member, source);
        member->f10 = source->f10;
    }
}

// Tail-calls 0x089DA994 with (1, 0xFFFF).
GT_FUNCTION(0x089DAD84u, mImageShape_enlist_at_start, Word, (Game &game)) {
    return mImageShape_enlist_class(game, 0x1u, 0xFFFFu);
}

// Tail-calls 0x089DA994 with (0, 0xFFFF).
GT_FUNCTION(0x089DAD90u, mImageShape_enlist_at_end, Word, (Game &game)) {
    return mImageShape_enlist_class(game, 0u, 0xFFFFu);
}

// Locks the 0x08CF5400 mutex, ORs flags into self+0x140 from the low bytes of the three switches (0x400/0x800/0x1000),
// sets self+0x1BC to 1 when any is set, then unlocks and tail-calls 0x08B3457C.
GT_FUNCTION(0x089DB14Cu, mImageShape_update, Word, (Game &game, Ptr<Object_089DB14C> self, u32 set_400, u32 set_800, u32 set_1000)) {
    const u32 wants_400 = set_400 & 0xFFu;
    const u32 wants_800 = set_800 & 0xFFu;
    const u32 wants_1000 = set_1000 & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_image_shape_mutex);
        if (wants_400 != 0u) self->flags |= 0x400u;
        if (wants_800 != 0u) self->flags |= 0x800u;
        if (wants_1000 != 0u) self->flags |= 0x1000u;
        if (wants_400 != 0u || wants_800 != 0u || wants_1000 != 0u) {
            self->f1BC = 1u;
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_m_image_shape_mutex));
}

// Copies the word at src+0x10 into self+0x190+0x10 after 0x089641C4(self+0x190), unless src is already self+0x190.
GT_FUNCTION(0x089DB588u, set_outline_color, Void, (Game &game, Ptr<Object_089DB588> owner, Ptr<Object_089DB588_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089DB588_member> member = address_of(owner->f190);
    if (member != source) {
        Vector4_assign(game, member, source);
        member->f10 = source->f10;
    }
}

// Copies the word at other+0x10 into self+0x150+0x10 after 0x089641C4(self+0x150), unless other is already self+0x150.
GT_FUNCTION(0x089DB5CCu, set_color_2, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08811684_3> other)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A0B050> member = address_of(self->color);
    if (member != other) {
        Vector4_assign(game, member, other);
        member->color_index = other->color_index;
    }
}

// Calls 0x08C07064 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x0896BA38 with self.
GT_FUNCTION(0x089DB74Cu, mImageShape_property_map, Word, (Game &game, Ptr<mImageShape> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089DB74C_answer> answer = get_m(game);
        if (answer->f14 != 0u) return answer;
    }
    return mWidget_property_map(game, pointer_cast<mNode>(self));
}

} // namespace gt::game
