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
GT_FUNCTION(0x08A772E4u, resolve_member_and_invoke, Word, (Game &game, u32 self, Ptr<u32> input, u32 output)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    func_08A5D438(game, &first);
    resolve_member_chain(game, self, pointer_cast<Object_08A77148_1>(&first), input);
    u32 result = 0u;
    if (first != 0u) {
        local_0 = self;
        Holder_copy_2(game, address_of(second), address_of(local_0));
        const u32 object = first;
        result = 1u;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x20u, {object, address_of(second), output});
        gt_core_holder_destroy(game, &second);
    }
    gt_core_holder_destroy(game, &first);
    return result;
}

// Like 0x08A772E4 but the output is a1 and the object's virtual slot 0x1C is called with (a1, sp+8).
GT_FUNCTION(0x08A776F8u, resolve_member_chain_to_output, Word, (Game &game, u32 self, u32 output, Ptr<u32> input)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    func_08A5D438(game, &first);
    resolve_member_chain(game, self, pointer_cast<Object_08A77148_1>(&first), input);
    u32 result = 0u;
    if (first != 0u) {
        local_0 = self;
        Holder_copy_2(game, address_of(second), address_of(local_0));
        const u32 object = first;
        result = 1u;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x1Cu, {object, output, address_of(second)});
        gt_core_holder_destroy(game, &second);
    }
    gt_core_holder_destroy(game, &first);
    return result;
}

} // namespace gt::game
