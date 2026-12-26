// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct StaticChain {
    u32 outer_guard;
    u32 chain_slot;
    u32 inner_guard;
    u32 record;
    u32 vtable;
    u32 tail;
};
struct StaticForward {
    u32 object;
    u32 value;
    u32 record;
};
template <typename Initialise>
void run_once(Game &game, u32 guard, Initialise initialise) {
    if (s8_at(game, guard) != 0u) return;
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
    initialise();
    func_08B64494(game, guard);
}
bool initialise_statics_and_forward(Game &game, const StaticChain &chain, u32 object, StaticForward &forward) {
    Frame frame(game, 0x20u);
    if (object == 0u) return false;
    const u32 value = call_virtual(game, object, 8u, {object}).v0;
    run_once(game, chain.outer_guard, [&] {
        run_once(game, 0x08D750F0u, [&] {
            put(game, 0x08D752A8u, 0u);
            put(game, 0x08D752ACu, 0x08D752B4u);
            put(game, 0x08D752B0u, 0x08CBF670u);
        });
        put(game, chain.chain_slot, 0x08D752A8u);
    });
    run_once(game, chain.inner_guard, [&] {
        put(game, chain.record, 0u);
        put(game, chain.record + 4u, chain.chain_slot);
        put(game, chain.record + 8u, chain.vtable);
    });
    forward.object = object;
    forward.value = value;
    forward.record = chain.record;
    frame.close();
    return true;
}

} // namespace

// Initialises three guarded statics, then forwards the object and its virtual result to func_08B9A4C4; returns 0 for a null object.
GT_FUNCTION(0x08B9A72Cu, func_08B9A72C, Word, (Game &game, u32 object)) {
    static constexpr StaticChain chain{0x08D75098u, 0x08D75344u, 0x08D75090u, 0x08D75338u, 0x08CBF934u, 0x08B9A4C4u};
    StaticForward forward{};
    if (!initialise_statics_and_forward(game, chain, object, forward)) return 0u;
    return func_08B9A4C4(game, forward.object, forward.value, forward.record, 0u);
}

// Initialises three guarded statics, then forwards the object and its virtual result to func_08BA3AD4; returns 0 for a null object.
GT_FUNCTION(0x08BA415Cu, func_08BA415C, Word, (Game &game, u32 object)) {
    static constexpr StaticChain chain{0x08D750D8u, 0x08D75DE0u, 0x08D750D0u, 0x08D75DD4u, 0x08CC0FD8u, 0x08BA3AD4u};
    StaticForward forward{};
    if (!initialise_statics_and_forward(game, chain, object, forward)) return 0u;
    return func_08BA3AD4(game, forward.object, forward.value, forward.record, 0u);
}

// Initialises three guarded statics, then forwards the object and its virtual result to func_08BA4830; returns 0 for a null object.
GT_FUNCTION(0x08BA4A78u, func_08BA4A78, Word, (Game &game, u32 object)) {
    static constexpr StaticChain chain{0x08D75088u, 0x08D75330u, 0x08D75080u, 0x08D75324u, 0x08CBF930u, 0x08BA4830u};
    StaticForward forward{};
    if (!initialise_statics_and_forward(game, chain, object, forward)) return 0u;
    return func_08BA4830(game, forward.object, forward.value, forward.record, 0u);
}

} // namespace gt::game
