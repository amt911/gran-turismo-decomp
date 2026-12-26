// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes the table of functions of an object and gives it back, as the destructors leave it in the result.
u32 put_table(Game &game, u32 object, u32 table) {
    put(game, object, table);
    return table;
}

} // namespace

// Runs the setup steps of `self` (its race parameter handle is at +4), then applies func_088D0924 to each of its listed entries.
// Race type 4 or 0 runs steps 2, 1, 4, 5 and 0; any other type runs steps 3 and 0.
GT_FUNCTION(0x088E9614u, func_088E9614, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 handle = self + 4u;
    if (RaceParameter_race_type(game, handle) != 0u && RaceParameter_race_type(game, handle) != 4u) {
        func_088E9520(game, self, 3u);
    } else {
        func_088E9520(game, self, 2u);
        func_088E9520(game, self, 1u);
        func_088E9520(game, self, 4u);
        func_088E9520(game, self, 5u);
    }
    func_088E9520(game, self, 0u);
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(func_088D9F80(game, self)); ++index) {
        const u32 address = (index << 1) + word(game, self + 0x138u);
        const u32 object = func_088DA788(game, self, u16_at(game, address));
        func_088D0924(game, object, index);
    }
}

// Destructor of `self`: releases the members at +0x18, +0xC and +8, then leaves the base table.
GT_FUNCTION(0x08A65444u, func_08A65444, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put_table(game, self, 0x08CD29A8u);
    gt_core_holder_destroy(game, self + 0x18u);
    func_08A75A88(game, self + 0xCu);
    func_08A69D68(game, self + 0x8u);
    return put_table(game, self, 0x08CD3638u);
}

// Destructor of `self`: releases the members at +0x18, +0x14 and +8, then leaves the base table.
GT_FUNCTION(0x08A65844u, func_08A65844, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put_table(game, self, 0x08CD2A48u);
    func_08A69D68(game, self + 0x18u);
    func_08A69D68(game, self + 0x14u);
    func_08A75A88(game, self + 0x8u);
    return put_table(game, self, 0x08CD3638u);
}

// Destructor of `self`: releases the member at +8, then leaves the base table.
GT_FUNCTION(0x08AC64BCu, func_08AC64BC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put_table(game, self, 0x08CD6690u);
    func_08B0C808(game, self + 0x8u);
    return put_table(game, self, 0x08CD6718u);
}

} // namespace gt::game
