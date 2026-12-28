// Structured rewrites of functions from 088DFF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DFF0C_r2145 {

using namespace gt::game::structured;

} // namespace st_088DFF0C_r2145
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DFF0C_r2145;

// Builds a node at frame+4 through 0x08B85EB8, runs the virtual +0x108(self, frame+4), releases the node (0x08B60804 and
// maybe 0x08B8542C) unless it is the empty marker, calls 0x08A719AC, keeps the result in self+0x38 after 0x08A5BA08 on
// it and 0x08A5B930 on the old one, then registers two callbacks (0x08B8850C, 0x08B87108).
GT_FUNCTION(0x08A8964Cu, func_08A8964C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const u32 node = frame.at(4u);
    // The virtual method is looked up before the node is built.
    const Ptr<Object_0880FA20_table> table = self->f0;
    const u32 method = table->f108;
    func_08B85EB8(game, node, 0x08CB1A40u, frame.at(1u));
    call_address(game, method, {self, node});
    const u32 head = word(game, node);
    const u32 base = head - 0xCu;
    // 0x08A719AC gets whatever the release left in the first two argument registers.
    Ptr<Object_08808D54> result = 0u;
    if (base == 0x08D74FD0u) {
        result = func_08A719AC(game);
    } else if (signed_of(func_08B60804(game, head - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, base);
        result = func_08A719AC(game);
    } else {
        result = func_08A719AC(game);
    }
    if (result != 0u) gt_core_object_retain_weak(game, result);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, result);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A89528u);
    return func_08B87108(game, self, 0x08CB1A4Cu, 0x08A89750u);
}

} // namespace gt::game

