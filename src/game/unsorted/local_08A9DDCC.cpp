// Functions that share the helpers of this file.
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_block_08A9DDCC(Game &game, u32 slot, u32 sink) {
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    const u32 data = word(game, slot);
    const u32 holder = data - 0xCu;
    if (holder == kEmpty) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if ((static_cast<s32>(0u) < static_cast<s32>(references))) return;
    String_free_block(game, holder);
}

} // namespace

// --- 0x08A9DDCC (a0 = this) -----------------------------------------------------------------------------------
// The vtable word 0x08CD48C0 at +0, 0x08A9DCB0(1), then the temporaries at +0x78, +0x74 and the block at +0x4C
// (0x08B28DC4) are released, then the shared blocks at +0x48 (sink sp + 1) and +0x44 (sink sp), the four temporaries at
// +0x40, +0x3C, +0x38 and +0x34, the blocks at +0x2C (0x08C2F9F0) and +0x24 (0x08C2F9A4), the list at +0xC
// (0x08C301B0 with the word at +0x14), and finally this itself goes to 0x08A5BB5C and to 0x08A5BC54(0x80, 4).
GT_FUNCTION(0x08A9DDCCu, Class_08CD48C0_destroy_and_free, Void, (Game &game, Ptr<Object_08A9CEFC> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD48C0;
    get_or_forget_instance(game, 1u);
    gt_core_holder_destroy(game, self + 0x78u);
    gt_core_holder_destroy(game, self + 0x74u);
    LightMutex_delete_mutex(game, self + 0x4Cu);
    release_block_08A9DDCC(game, self + 0x48u, frame.at(1u));
    release_block_08A9DDCC(game, self + 0x44u, frame.at(0u));
    gt_core_holder_destroy(game, self + 0x40u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, self + 0x38u);
    gt_core_holder_destroy(game, address_of(self->core_holder));
    destroy_list_nodes(game, self + 0x2Cu);
    free_list_nodes_3(game, address_of(self->list_head));
    destroy_string_subtree(game, address_of(self->string_tree), self->string_tree.subtree);
    func_08A5BB5C(game, address_of(self->method_table));
    free_memory(game, self);
}

} // namespace gt::game
