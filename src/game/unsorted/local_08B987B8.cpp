// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes the table of the object and releases its four shared members (control blocks at +0x28, +0x20, +0x14, +0x0C). Gives what
// the original leaves in v0: the table, 1 after a count change, or what the last `destroy` returned.
u32 destroy_reference_members(Game &game, u32 object, u32 vtable) {
    GT_FRAME(0x10u);
    put(game, object, vtable);
    u32 result = vtable;
    const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 block = word(game, object + offsets[index]);
        if (block == 0u) continue;
        result = 1u;
        if (!count_down(game, block + 4u)) continue;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) continue;
        if (index != 3u) {
            result = call_virtual(game, block, 0xCu, {block}).v0;
            continue;
        }
        // The last one is a jump made after the frame is given back: v0 holds the table and v1 the weak counter's address.
        const u32 table = word(game, block);
        const u32 destroy = word(game, table + 0xCu);
        frame.close();
        low_word_before(game, table);
        high_word_before(game, block + 8u);
        return call_address(game, destroy, {block}).v0;
    }
    return result;
}

} // namespace

// Destructor of the reference members of `object`, with table 0x08CC2F78.
GT_FUNCTION(0x08B987B8u, Class_08CBFCA8_destroy, Word, (Game &game, Ptr<Object_08B97610> object)) {
    return destroy_reference_members(game, object, methods_08CC2F78);
}

// Destructor of the reference members of `object`, with table 0x08CC2F78.
GT_FUNCTION(0x08BAFF8Cu, Class_08CC2F78_destroy, Word, (Game &game, Ptr<Object_088AFB34> object)) {
    return destroy_reference_members(game, object, methods_08CC2F78);
}

} // namespace gt::game
