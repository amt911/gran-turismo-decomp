// Structured rewrites of functions from 08A72364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills a result (a0, a1, output at a2) with 0x08A77148 into sp+4; when it holds an object, 0x08A76AAC copies it to sp+8,
// its virtual slot 0x20 is called with (a2, sp+8), and both temporaries are destroyed. Returns 1 when the body ran, else 0.
GT_FUNCTION(0x08A772E4u, func_08A772E4, Word, (Game &game, u32 self, Ptr<Object_08808608> input, u32 output)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    func_08A5D438(game, first);
    func_08A77148(game, self, first, input);
    u32 result = 0u;
    if (word(game, first) != 0u) {
        put(game, frame.at(0u), self);
        func_08A76AAC(game, second, frame.at(0u));
        const u32 object = word(game, first);
        result = 1u;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x20u, {object, second, output});
        gt_core_holder_destroy(game, second);
    }
    gt_core_holder_destroy(game, first);
    return result;
}

// Like 0x08A772E4 but the output is a1 and the object's virtual slot 0x1C is called with (a1, sp+8).
GT_FUNCTION(0x08A776F8u, func_08A776F8, Word, (Game &game, u32 self, u32 output, Ptr<Object_08808608> input)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    func_08A5D438(game, first);
    func_08A77148(game, self, first, input);
    u32 result = 0u;
    if (word(game, first) != 0u) {
        put(game, frame.at(0u), self);
        func_08A76AAC(game, second, frame.at(0u));
        const u32 object = word(game, first);
        result = 1u;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x1Cu, {object, output, second});
        gt_core_holder_destroy(game, second);
    }
    gt_core_holder_destroy(game, first);
    return result;
}

} // namespace gt::game
