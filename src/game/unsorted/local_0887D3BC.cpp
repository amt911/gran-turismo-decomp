// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the last use of a shared block: the dispose call at +8 and, if the weak count reaches zero, reports true so the
// caller can tail-call the destroy function at +0xC.
static bool release_until_destroy(Game &game, u32 block) {
    if (block == 0u || !count_down(game, block + 4u)) return false;
    call_virtual(game, block, 8u, {block});
    return count_down(game, block + 8u);
}

// Tail-calls the destroy function of `block` (slot +0xC), leaving the table pointer in v0 as the original does.
static u32 tail_destroy(Game &game, u32 block) {
    const u32 table = word(game, block);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0xCu), {block}).v0;
}

// Releases the shared block at `block`, returning the value v0 holds afterwards (the incoming value when it is null).
static u32 release_block_result(Game &game, u32 block, u32 current) {
    if (block == 0u) return current;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

} // namespace

// Releases the shared block at +0x54 of `self` (clearing +0x50 / +0x54), then the block held by the entry of the table at
// +0x58 that the byte at +0x25 of the table picks. Returns the table offset, 1, or the destroy result.
GT_FUNCTION(0x0887D3BCu, release_shared_blocks, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0887D3BC_block> block = self->block;
    self->f50 = 0u;
    self->block = 0u;
    release_block(game, block);
    const Ptr<Object_08BA3B84> table = pointer_cast<Object_08BA3B84>(self->slot.target);
    const u32 offset = u8_at(game, table + 0x25u) * 8u + 0x10u;
    const Ptr<Object_0887D3BC_entry> entry = table + offset;
    const u32 held = entry->held;
    entry->f4 = 0u;
    entry->held = 0u;
    if (!release_until_destroy(game, held)) return held == 0u ? offset : 1u;
    frame.close();
    return tail_destroy(game, held);
}

// Runs 0x0887D3BC on `self`, then releases the shared blocks at +0x5C and +0x54.
GT_FUNCTION(0x0887D4ECu, func_0887D4EC, Void, (Game &game, Ptr<Object_0887D38C> self)) {
    GT_FRAME(0x10u);
    release_shared_blocks(game, self);
    release_block(game, self->slot.control);
    const Ptr<Object_0887D3BC_block> second = self->block;
    if (!release_until_destroy(game, second)) return;
    frame.close();
    tail_destroy(game, second);
}

// Destructor of `self`: the owned objects at +4 / +8 (virtual +0x2C), 0x08880874, then the shared blocks at +0x34, +0x18
// and +0x10. Returns what v0 holds at the early return, or the destroy result of the last block.
GT_FUNCTION(0x088809E8u, destroy_objects_and_shared_blocks, Word, (Game &game, Ptr<Object_08880874> self)) {
    GT_FRAME(0x10u);
    for (u32 offset = 4u; offset <= 8u; offset += 4u) {
        const u32 owned = word(game, self + offset);
        if (owned == 0u) continue;
        call_virtual(game, owned, 0x2Cu, {owned});
        put(game, self + offset, 0u);
    }
    release_owner_and_clear_flag(game, self);
    release_block(game, self->owner);
    const u32 block = self->block;
    self->method_table = methods_08CBF368;
    const u32 before = release_block_result(game, block, methods_08CBF368);
    const Ptr<Object_088809E8_last> last = self->last;
    if (!release_until_destroy(game, last)) return last == 0u ? before : 1u;
    frame.close();
    return tail_destroy(game, last);
}

} // namespace gt::game
