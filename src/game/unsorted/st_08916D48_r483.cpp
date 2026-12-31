// Structured rewrites of functions from 08916D48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0891.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08916D48_r483 {

using namespace gt::game::structured;

namespace {

static float virtual_float_r483(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                                std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

} // namespace st_08916D48_r483
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08916D48_r483;

// Updates the object's helper (+4) from a source and a provider (virtual +0x6C fills a frame point): re-keys the helper when
// the source's handle (+0xC, virtual +8) changed, averages the provider's point into the helper, and forwards the results to
// an optional receiver (t0). a2 is the flag that gates the whole update.
GT_FUNCTION(0x08916D48u, update_helper_from_provider, Void, (Game &game, Ptr<Object_08916AC0> self, Ptr<Object_08916D48_1> source, u32 flag, Ptr<Object_08916AC0_1> provider, Ptr<Object_08916D48_4> receiver, u32 update_argument)) {
    GT_FRAME(0x30u);
    if (flag == 0u) return;
    if (provider == 0u) return;
    const Ptr<Object_0890B014> helper = address_of(self->state);
    const u32 handle = source->handle;
    if (handle != 0u) {
        const u32 key = call_virtual(game, handle, 8u, {handle, source, flag, provider, receiver, update_argument}).v0;
        const bool stale = self->is_valid == 0u || key != self->cached_key;
        if (stale) {
            func_0890AF70(game);
            self->is_valid = 1u;
            self->cached_key = key;
            func_0890AEC4(game);
        }
    }
    const u32 count = call_virtual(game, provider, 0x6Cu, {provider, frame.at(0u)}).v0;
    const Ptr<float> point = func_0890AF40(game);
    if (count != 0u && point != 0u) {
        const float inverse = 1.0f / static_cast<float>(static_cast<s32>(count + 1u));
        for (u32 i = 0u; i < 3u; ++i) {
            const float sum = float_at(game, frame.at(4u * i)) + point[i];
            put_float(game, frame.at(4u * i), psp_mul(inverse, sum));
        }
        func_0890AF48(game);
    } else {
        func_0890AF48(game);
    }
    func_0890AEBC(game);
    func_0890AEB4(game);
    if (receiver == 0u) return;
    func_0890AF20(game, helper, frame.at(0u));
    call_virtual(game, receiver, 8u, {receiver, frame.at(0u)});
    const u32 forward = receiver->f0->fC;  // read before the call that yields the point
    const u32 helper_point = func_0890AF40(game);
    call_address(game, forward, {receiver, helper_point});  // v0 stays the point
}

} // namespace gt::game
