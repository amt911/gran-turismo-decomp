// Structured rewrites of functions from 088DFF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DFF0C {

using namespace gt::game::structured;

} // namespace st_088DFF0C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DFF0C;

// Under the lock at self + 0x5E8: 0 unless entry = 0x088FE5B4(self->+0x14, key) and the words at +0x5D0 and +0x5D4 are
// all set; then 0x088F9CE4(self->+0x5D4, entry, key, a2, a3, t0, t1, 1). Returns that result.
GT_FUNCTION(0x088E0984u, func_088E0984, Word, (Game &game, u32 self, u32 key, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    const u32 lock = self + 0x5E8u;
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 result = 0u;
    const u32 entry = func_088FE5B4(game, word(game, self + 0x14u), key);
    if (entry != 0u && word(game, self + 0x5D0u) != 0u && word(game, self + 0x5D4u) != 0u) {
        result = func_088F9CE4(game, word(game, self + 0x5D4u), entry, key, third, fourth, fifth, sixth, 1u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// object = a0: when +0x5D0 and +0x5D4 are both set, locks +0x5E8, runs 0x088F9F00(word at +0x5D4), then tail-calls
// 0x08B3457C(+0x5E8); otherwise returns 0 with the first zero word in v0.
GT_FUNCTION(0x088E0C50u, func_088E0C50, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, object + 0x5D0u);
    if (first == 0u) {
        return first;
    }
    const u32 second = word(game, object + 0x5D4u);
    if (second == 0u) {
        return second;
    }
    const u32 part = object + 0x5E8u;
    gt_libc_page_heap_heap_lock(game, part);
    func_088F9F00(game, word(game, object + 0x5D4u));
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, part));
}

} // namespace gt::game

