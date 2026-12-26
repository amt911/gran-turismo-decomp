// Structured rewrites of functions from 08B2A634 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2A634 {

using namespace gt::game::structured;

namespace {

// Writes `value` to the handle with request 0x03416102 (a 4-byte block on the stack). A negative answer sets the state
// word 0x08D68CF8 to 7; v0 stays the answer.
static void send_value_636(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 value) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), value);
    give(ctx, value);
    const u32 answer = call(rt, ctx, 0x08C7A828u, {handle, 0x03416102u, frame.at(0u), 4u, 0u, 0u});
    if (signed_of(answer) < 0) put(rt, 0x08D68CF8u, 7u);
}

} // namespace

// Closes according to the state word 0x08D68CFC: 2 closes both 0x08CB5400 and 0x08CB541C, 3 runs 0x08C7B160(a0) first,
// 1 closes only the second. Clears the state; returns the last close answer, or 0.
void func_08B2D45C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state_address = 0x08D68CFCu;
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, state_address);
    u32 answer = 0u;
    if (state == 1u || state == 2u || state == 3u) {
        if (state == 1u) {
        } else {
            if (state == 3u) {
                call(rt, ctx, 0x08C7B160u, {value});
            } else {
            }
            call(rt, ctx, 0x08C7B158u, {0x08CB5400u, 0u, 0u});
        }
        answer = call(rt, ctx, 0x08C7B158u, {0x08CB541Cu, 0u, 0u});
    }
    put(rt, state_address, 0u);
    give(ctx, answer);
}

// Sends the value 1 to the handle a0 (request 0x03416102); a failure sets the state 0x08D68CF8 to 7.
void func_08B2D78C(Runtime &rt, AllegrexContext &ctx) {
    send_value_636(rt, ctx, argument(ctx, 0), 1u);
}

// Sends the value 2 to the handle a0 (request 0x03416102); a failure sets the state 0x08D68CF8 to 7.
void func_08B2D7D8(Runtime &rt, AllegrexContext &ctx) {
    send_value_636(rt, ctx, argument(ctx, 0), 2u);
}

} // namespace st_08B2A634
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2A634;

// Forwards a0-a2 with a3 = 0x08B2A3D0 and a fifth argument pointing to a stack pair {a3, t0}. With t0 == 0 it tail-jumps
// to 0x08C501D8, otherwise it calls 0x08C501E0.
GT_FUNCTION(0x08B2A634u, func_08B2A634, Void, (Game &game, u32 first, u32 second, u32 third, u32 value, u32 extra)) {
    {
        Frame frame(game, 0x20u);
        if (extra != 0u) {
            put(game, frame.at(0u), value);
            put(game, frame.at(4u), extra);
            func_08C501E0(game, first, second, third, 0x08B2A3D0u, frame.at(0u));
            return;
        }
    }
    func_08C501D8(game, first, second, third, 0x08B2A3D0u);
}

// Asks 0x08B2A680(a2, a3, t0, 0; two float constants) for a length; unless negative, copies that many bytes from a2 + 8
// to a0. Returns 1 when copied, 0 otherwise.
GT_FUNCTION(0x08B2A7ECu, func_08B2A7EC, Word, (Game &game, u32 destination, u32, u32 source, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    const s32 length = signed_of(func_08B2A680(game, source, second, third, 0u, float_of(0x3EA770CAu), float_of(0x3F5BC524u)));
    u32 copied = 0u;
    if (length >= 0) {
        gt_libc_memcpy(game, destination, source + 8u, static_cast<u32>(length));
        copied = 1u;
    }
    return copied;
}

// Unlinks the node at a1 from the table a0: previous at +8, next at +0xC, list heads at table + 0x10 + 4 * index, the index
// given by 0x08B2C4A4. Returns table + 4 * index.
GT_FUNCTION(0x08B2C720u, func_08B2C720, Void, (Game &game, u32 table, u32 node)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B2C4A4(game, table, word(game, node + 4u) - node);
    const u32 slot = table + index * 4u;
    const u32 previous = word(game, node + 8u);
    const u32 next = word(game, node + 0xCu);
    if (previous == 0u) {
        put(game, slot + 0x10u, next);
    } else {
        put(game, previous + 0xCu, next);
    }
    if (next != 0u) put(game, next + 8u, previous);
}

// Sets the vtable 0x08CDA710 of object a0, runs 0x08B2C2C8 on its member at +0x58, then tail-calls 0x08B2C8A0(a0, a1, a2).
GT_FUNCTION(0x08B2C9B0u, func_08B2C9B0, Word, (Game &game, u32 object, u32 first, u32 second)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CDA710u);
        func_08B2C2C8(game, object + 0x58u);
    }
    return func_08B2C8A0(game, object, first, second);
}

// Event handler: a1 + 4 holds event bits. Unless 0x08D68CF8 is 1, bit 0x80 with bit 1 starts a worker (handle kept at
// 0x08D68D58); with other bits it sets the state 0x08D68D40. The busy byte is 0x08D68D4C. Returns 0.
GT_FUNCTION(0x08B2D314u, func_08B2D314, Word, (Game &game, u32, u32 message)) {
    constexpr u32 state_address = 0x08D68D40u;
    constexpr u32 busy_address = 0x08D68D4Cu;
    constexpr u32 handle_address = 0x08D68D58u;
    Frame frame(game, 0x20u);
    const u32 running = word(game, 0x08D68CF8u);
    put8(game, busy_address, 1u);
    if (running == 1u) {
        put8(game, busy_address, 0u);
        return 0u;
    }
    const u32 events = word(game, message + 4u);
    if ((events & 0x80u) == 0u) {
        put8(game, busy_address, 0u);
        return 0u;
    }
    if ((events & 1u) != 0u) {
        put(game, frame.at(0u), 0xFFu);
        put(game, state_address, 1u);
        const u32 handle = call_address(game, 0x08C7AA18u, {0x08CB53E8u, 0x08B2D824u, 0x20u, 0x1000u, 0x00200000u, 0u, 1u}).v0;
        put(game, handle_address, handle);
        if (signed_of(handle) < 0) {
            put(game, state_address, 2u);
        } else {
            call_address(game, 0x08C7A9D0u, {handle, 4u, frame.at(0u)});
            put8(game, busy_address, 0u);
        }
        return 0u;
    }
    u32 state = 8u;
    if ((events & 2u) != 0u) {
        state = 3u;
    } else if ((events & 0x40u) != 0u) {
        state = 4u;
    } else if ((events & 0x20u) != 0u) {
        state = 5u;
    } else if ((events & 8u) != 0u) {
        state = 6u;
    } else if ((events & 0x10u) != 0u) {
        state = 7u;
    }
    put(game, state_address, state);
    put8(game, busy_address, 0u);
    return 0u;
}

// Shutdown: closes the handle at 0x08CE0C78 if not negative (and sets it to -1), then releases and clears the positive
// value at 0x08D68D64.
GT_FUNCTION(0x08B2DD88u, func_08B2DD88, Void, (Game &game)) {
    constexpr u32 handle_address = 0x08CE0C78u;
    constexpr u32 block_address = 0x08D68D64u;
    Frame frame(game, 0x10u);
    const s32 handle = s32_at(game, handle_address);
    if (handle >= 0) {
        call_address(game, 0x08C7AF68u, {static_cast<u32>(handle)});
        put(game, handle_address, 0xFFFFFFFFu);
    }
    const s32 block = s32_at(game, block_address);
    if (block > 0) {
        call_address(game, 0x08C7A9C0u, {static_cast<u32>(block)});
        put(game, block_address, 0u);
    }
}

// Reads a 64-bit value through 0x08C7B008, 0x08C7B000, 0x08C7B010 and 0x08B2DE94 using stack buffers; returns -1 (both
// words) when the first or third step answers nonzero.
GT_FUNCTION(0x08B2DEE4u, func_08B2DEE4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x30u);
    if (call_address(game, 0x08C7B008u, {frame.at(0u)}).v0 != 0u) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    call_address(game, 0x08C7B000u, {frame.at(0u), frame.at(8u)});
    if (call_address(game, 0x08C7B010u, {frame.at(0x10u), frame.at(8u)}).v0 != 0u) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return func_08B2DE94(game, frame.at(0x10u));
}

// Samples the 64-bit difference 0x08B2DEE4() - 0x08B2DF58() until it comes out the same twice in a row, and returns it.
GT_FUNCTION(0x08B2DFB4u, func_08B2DFB4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x20u);
    u64 previous = ~u64{0};
    while (true) {
        const u64 minuend = func_08B2DEE4(game);
        const u64 subtrahend = func_08B2DF58(game);
        const u64 difference = minuend - subtrahend;
        if (difference == previous) break;
        previous = difference;
    }
    return pair(static_cast<u32>(previous), static_cast<u32>(previous >> 32));
}

// Step of the state object a0. State 1 with a name at +8: builds the path, opens it (retrying), keeps the handle at +0x10
// and sets byte +4. State 2: checks the result of 0x08C7B168(word +0xC). Any other state returns 2.
GT_FUNCTION(0x08B2EEB8u, func_08B2EEB8, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x220u);
    const u32 state = word(game, object);
    if (state == 2u) {
        const u32 code = call_address(game, 0x08C7B168u, {word(game, object + 0xCu)}).v0;
        if (code == 0x80111102u) {
            return;
        }
        if (code != 0x80020139u && signed_of(code) >= 0) put8(game, object + 4u, 1u);
        return;
    }
    if (state != 1u) {
        return;
    }
    const u32 name = word(game, object + 8u);
    if (name == 0u) return;
    const u32 path = frame.at(0u);
    const u32 builder = frame.at(0x100u);
    const u32 text = frame.at(0x10Cu);
    put(game, builder + 4u, 0x100u);
    put(game, builder, text);
    put(game, builder + 8u, 0u);
    put8(game, text, 0u);
    func_08B23928(game, builder, 0x08CB5488u);
    func_08B23A70(game, builder, word(game, object + 8u));
    func_08B1CD8C(game, builder, 0x08C93A74u);
    func_08B0EB48(game, word(game, builder), path, 0x100u);
    u32 handle = call_address(game, 0x08C7A900u, {path, 0u, 0u}).v0;
    while (signed_of(handle) <= 0) {
        func_08B2E064(game);
        handle = call_address(game, 0x08C7A900u, {path, 0u, 0u}).v0;
    }
    put(game, object + 0x10u, handle);
    call_address(game, 0x08C7A8E8u, {handle, 0u, 0u, 0u, 0u});
    put8(game, object + 4u, 1u);
}

} // namespace gt::game

GT_DECOMP(0x08B2D45Cu, gt::game::st_08B2A634::func_08B2D45C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D78Cu, gt::game::st_08B2A634::func_08B2D78C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D7D8u, gt::game::st_08B2A634::func_08B2D7D8, gt::ReturnKind::Word);
