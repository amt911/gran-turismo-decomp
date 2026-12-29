// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 dispatch_slot(Game &game, u32 self, u32 obj, u32 index, u32 field) {
    const u32 sub = obj + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, sub);
    const u32 entry = word(game, word(game, obj + field) + 0x14u) + (index << 2u);
    u32 object = word(game, entry);
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    const u32 vtable = word(game, object);
    call_pointer(game, word(game, vtable + 0xCu), {self, object});
    gt_libc_page_heap_heap_unlock(game, sub);
    return self;
}

} // namespace

GT_FUNCTION(0x08A9BE40u, func_08A9BE40, Word, (Game &game, u32 self, u32 owner, u32 index)) {
    GT_FRAME(0x20u);
    return dispatch_slot(game, self, owner, index, 0x78u);
}

GT_FUNCTION(0x08A9C014u, func_08A9C014, Word, (Game &game, u32 self, u32 owner, u32 index)) {
    GT_FRAME(0x20u);
    return dispatch_slot(game, self, owner, index, 0x74u);
}

} // namespace gt::game
