// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/pictures.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Starts a query on self for first/second with value and count; extra goes to the virtual call and query words to render::make_textured_picture.
static u32 start_query(Game &game, u32 self, u32 first, u32 second, u32 value, u32 count, u32 extra, u32 query_t2,
                       u32 query_t3, u32 stacked) {
    Frame frame(game, 0x30u);
    call_virtual(game, self, 0x14u, {self, first, second, value, count, extra});
    put(game, self + 0x28u, signed_of(count) < 2 ? 0u : count);
    put(game, self + 0xCu, value);
    put(game, frame.at(0u), stacked);
    const u32 started =
        render::make_textured_picture(game, self + 0x2Cu, first, second, 0u, value, count, query_t2, query_t3) != 0u ? 1u : 0u;
    if (started != 0u) {
        const u32 table = word(game, self);
        put(game, self + 4u, first);
        put(game, self + 8u, second);
        call_pointer(game, word(game, table + 0x34u), {self, 0u, 0u, first, second});
    }
    return started;
}

} // namespace

// Starts a query on self (a0) for the words a1/a2, with value a3, count a4, and t1/t2 handed on to 0x08B52B70.
GT_FUNCTION(0x08AFA88Cu, start_query_2, Word, (Game &game, Ptr<Object_08AFA88C> self, u32 first, u32 second, u32 value, u32 count, u32 extra1, u32 extra2)) {
    return start_query(game, self, first, second, value, count, extra1, 0u, extra1, extra2);
}

// Starts a query on self (a0) for the words a1/a2, with value a3, count a4, and t1 handed on to 0x08B52B70 (flag 1).
GT_FUNCTION(0x08AFAE68u, start_flagged_query, Word, (Game &game, Ptr<Object_08AFA7E8> self, u32 first, u32 second, u32 value, u32 count, u32 extra1)) {
    return start_query(game, self, first, second, value, count, extra1, 1u, 0u, extra1);
}

} // namespace gt::game
