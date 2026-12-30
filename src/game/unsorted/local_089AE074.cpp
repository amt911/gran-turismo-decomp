// Functions that share the helpers of this file.
#include "gt/globals/08CBB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x089AE074 and 0x089AE21C (a0 = this): the same destructor. Vtable word, two handles released (0x08B35254), a member at +0x178
// (0x08BF8B64), a vector at +0x12C, two strings (0x08A5B9EC at +0xB8, +0x68), six owned pointers (0x08A5B930, null ones skipped),
// three vectors at +0x30, +0x24, +0x18 and 0x08A780B0(this).
u32 destroy_with_vectors(Game &game, u32 self) {
    GT_FRAME(0x20u);
    put(game, self, methods_of_mRenderContext);
    gt_libc_free(game, word(game, self + 0xB0u));
    gt_libc_free(game, word(game, self + 0x58u));
    clear_circular_holder_list(game, self + 0x178u);
    {
        func_08BF919C(game, word(game, self + 0x12Cu), word(game, self + 0x12Cu + 4u));
        const u32 base = word(game, self + 0x12Cu);
        const u32 words = static_cast<u32>(static_cast<s32>(word(game, self + 0x12Cu + 8u) - base) >> 2);
        if (base != 0u) free_memory(game, base);
    }
    gt_core_holder_destroy(game, self + 0xB8u);
    gt_core_holder_destroy(game, self + 0x68u);
    for (const u32 offset : {0x54u, 0x50u, 0x4Cu, 0x48u, 0x44u, 0x40u}) {
        const u32 owned = word(game, self + offset);
        if (owned != 0u) gt_core_object_release_weak(game, owned);
    }
    {
        func_08BF8B48(game, word(game, self + 0x30u), word(game, self + 0x30u + 4u));
        const u32 base = word(game, self + 0x30u);
        const u32 words = static_cast<u32>(static_cast<s32>(word(game, self + 0x30u + 8u) - base) >> 2);
        if (base != 0u) free_memory(game, base);
    }
    {
        func_08BF8B48(game, word(game, self + 0x24u), word(game, self + 0x24u + 4u));
        const u32 base = word(game, self + 0x24u);
        const u32 words = static_cast<u32>(static_cast<s32>(word(game, self + 0x24u + 8u) - base) >> 2);
        if (base != 0u) free_memory(game, base);
    }
    {
        func_08BF8B48(game, word(game, self + 0x18u), word(game, self + 0x18u + 4u));
        const u32 base = word(game, self + 0x18u);
        const u32 words = static_cast<u32>(static_cast<s32>(word(game, self + 0x18u + 8u) - base) >> 2);
        if (base != 0u) free_memory(game, base);
    }
    return SlotObject_destroy(game, self);
}

} // namespace

GT_FUNCTION(0x089AE074u, destroy_render_context_vectors, Word, (Game &game, Ptr<Object_089A8CA8> self)) {
    return destroy_with_vectors(game, self);
}

GT_FUNCTION(0x089AE21Cu, mRenderContext_destroy, Word, (Game &game, Ptr<Object_089A8CA8> self)) {
    return destroy_with_vectors(game, self);
}

} // namespace gt::game
