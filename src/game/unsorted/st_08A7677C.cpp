// Structured rewrites of functions from 08A7677C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises `object`: formats a text (0x08B85EB8) into the frame, calls the object's virtual +0x108(object, text), drops
// the text (release string 0x08D74FD0 skipped), creates a handle (0x08A76A94), retains it, releases the old +0x38 and stores
// it, registers a handler (0x08B878E8) and two 8-byte pairs from 0x08C8F1B8 / 0x08C8F1B0 via 0x08C28510.
GT_FUNCTION(0x08A80D88u, func_08A80D88, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C28510_2, local_8, 8u);
    GT_LOCAL(Object_08C28510_2, local_10, 0x10u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CB1574u, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 data = word(game, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header);
        }
    }
    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B878E8(game, object, 0x08CB1584u, 0x08A80BECu, 0x08A80BECu);
    const u32 pair_hi = word(game, 0x08C8F1B8u + 4u);
    const u32 pair_lo = word(game, 0x08C8F1B8u);
    local_10.f0 = pair_lo;
    local_10.f4 = pair_hi;
    func_08C28510(game, object, 0x08CF6FC0u, &local_10);
    const u32 second_hi = word(game, 0x08C8F1B0u + 4u);
    const u32 second_lo = word(game, 0x08C8F1B0u);
    local_8.f0 = second_lo;
    local_8.f4 = second_hi;
    return func_08C28510(game, object, 0x08CF6F9Cu, &local_8);
}

} // namespace gt::game
