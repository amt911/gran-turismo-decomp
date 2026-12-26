// Functions that share the helpers of this file.
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_virtual_at(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    return call_virtual(game, object, slot, arguments).v0;
}

} // namespace

// 0x088E6548(holder): locks word(holder) + 0xEC, then for index 0..3 asks that object's virtual slot 0x50 with the
// index and sets byte object + 0x4AC + index to 1 when the answer is not 0; sets object + 0x52B to 1 and tail jumps to
// the unlock of object + 0xEC.
GT_FUNCTION(0x088E6548u, func_088E6548, Word, (Game &game, u32 holder)) {
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, word(game, holder) + 0xECu);
        for (u32 index = 0u; index != 4u; ++index) {
            const u32 object = word(game, holder);
            const u32 answered = call_virtual_at(game, object, 0x50u, {object, index});
            if (answered != 0u) put8(game, word(game, holder) + 0x4ACu + index, 1u);
        }
        const u32 object = word(game, holder);
        put8(game, object + 0x52Bu, 1u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, word(game, holder) + 0xECu));
}

} // namespace gt::game
