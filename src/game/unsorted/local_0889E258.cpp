// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_method(Game &game, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    return call_pointer(game, target, arguments).v0;
}

void increment(Runtime &rt, u32 address) {
    put(rt, address, word(rt, address) + 1u);
}

u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

} // namespace

GT_FUNCTION(0x0889E258u, func_0889E258, Void, (Game &game, u32 self, u32 source)) {
    const Frame original_frame(game, 0x20u);
    const u32 control = word(game, source + 4u);
    const u32 raw = word(game, source);
    if (control != 0u) increment(game, control + 4u);
    const u32 owner = word(game, self + 0x24u);  // read after the first raise: the count word may alias it
    if (control != 0u) increment(game, control + 4u);
    func_08B34888(game, owner);
    if (word(game, owner + 0x2Cu) == 0u) {
        func_0889DE18(game, self);
    } else {
        const u32 slot = owner + 0x34u;
        if (control != 0u) increment(game, control + 4u);
        const u32 node = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, node, 0x08CC2530u);
        put(game, node + 4u, self);
        put(game, node + 8u, raw);
        put(game, node + 0xCu, control);
        if (control != 0u) increment(game, control + 4u);
        if (word(game, slot) != node) {
            const u32 held = word(game, slot + 4u);
            if (held != 0u) {
                const u32 vtable = word(game, held);
                call_method(game, vtable, word(game, vtable), {held});
                put(game, slot + 4u, 0u);
                put(game, slot, 0u);
            }
            put(game, slot, node);
            const u32 guard = 0x08D75F08u;
            if (s8_at(game, guard) == 0) {
                if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
                    put(game, 0x08D75F10u, 0x08CC2560u);
                    func_08B64494(game, guard);
                }
            }
            put(game, slot + 4u, 0x08D75F10u);
        }
        if (control != 0u && decrement(game, control + 4u) == 1u) {
            const u32 vtable = word(game, control);
            call_method(game, vtable, word(game, vtable + 8u), {control});
            if (decrement(game, control + 8u) == 1u) {
                const u32 second = word(game, control);
                call_method(game, second, word(game, second + 0xCu), {control});
            }
        }
    }
    func_08B34B24(game, owner);
    if (control == 0u) return;
    if (decrement(game, control + 4u) == 1u) {
        const u32 vtable = word(game, control);
        call_method(game, vtable, word(game, vtable + 8u), {control});
        if (decrement(game, control + 8u) == 1u) {
            const u32 second = word(game, control);
            call_method(game, second, word(game, second + 0xCu), {control});
        }
    }
    if (decrement(game, control + 4u) != 1u) {
        return;
    }
    {
        const u32 vtable = word(game, control);
        call_method(game, vtable, word(game, vtable + 8u), {control});
    }
    if (decrement(game, control + 8u) != 1u) {
        return;
    }
    const u32 vtable = word(game, control);
    call_address(game, word(game, vtable + 0xCu), {control});
}

} // namespace gt::game
