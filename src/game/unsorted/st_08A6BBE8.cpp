// Structured rewrites of functions from 08A6BBE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a string from name, converts it, hands the result to 0x08A8220C on the object held at holder[0], then destroys both
// temporaries. Returns what 0x08A8220C returned.
GT_FUNCTION(0x08A6BBE8u, func_08A6BBE8, Word, (Game &game, Ptr<Object_08808608> holder, Ptr<u8> name)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0x4u);
    const u32 converted = frame.at(0x8u);
    const Ptr<Object_08A8220C> object = holder->f0[0u];
    if (object == 0u) gt_core_null_object_check(game);
    func_08B85EB8(game, text, name, frame.at(0x1u));
    func_08A6D2D4(game, converted, text);
    const u32 result = func_08A8220C(game, object, converted);
    gt_core_holder_destroy(game, converted);

    const u32 characters = word(game, text);
    const u32 body = characters - 0xCu;
    if (body != 0x08D74FD0u) {  // not the shared empty string
        const s32 references = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (references <= 0) func_08B8542C(game, body);
    }
    return result;
}

} // namespace gt::game
