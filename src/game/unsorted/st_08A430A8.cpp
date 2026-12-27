// Structured rewrites of functions from 08A430A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up in the list at self + 0x2C (self is argument 0): with *source (argument 2) zero through 0x08C1C5E0, otherwise
// builds a string and a holder from source and looks the string up through 0x08C1C1A8, then releases the holder and the
// string; returns what the last call leaves in v0 (the shared empty string address 0x08D74FD0 is in v0 on the early exits).
GT_FUNCTION(0x08A430A8u, func_08A430A8, Void, (Game &game, Ptr<Object_08A430A8> self, Ptr<Object_08808608> a1, Ptr<Object_08808608> source)) {
    Frame frame(game, 0x50u);
    const Ptr<Object_0896BF44> list = address_of(self->f2C);
    const u32 text = frame.at(0xCu);
    const u32 holder = frame.at(0x10u);
    if (source->f0[0u] == 0u) {
        func_08C1C5E0(game, list, a1);
        return;
    }
    func_08B88F44(game, text, a1);
    func_08A40C24(game, holder, source);
    const u64 both = func_08C1C1A8(game, list, text);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    put(game, frame.at(0x24u), high);
    put(game, frame.at(0x4u), low);
    put8(game, frame.at(0x8u), u8_at(game, frame.at(0x24u)));
    put(game, frame.at(0x20u), low);
    gt_core_holder_destroy(game, holder);
    const u32 chars = word(game, text);
    const u32 empty = 0x08D74FD0u;
    const u32 rep = chars - 0xCu;
    if (rep == empty) {
        return;
    }
    if (signed_of(func_08B60804(game, chars - 4u, 0xFFFFFFFFu)) > 0) {
        return;
    }
    func_08B8542C(game, rep);
}

} // namespace gt::game
