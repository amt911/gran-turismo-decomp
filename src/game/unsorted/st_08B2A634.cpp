// Structured rewrites of functions from 08B2A634 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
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
    if (signed_of(answer) < 0) put(rt, &g_08D68CF8, 7u);
}

} // namespace

} // namespace st_08B2A634
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2A634;

// Forwards a0-a2 with a3 = 0x08B2A3D0 and a fifth argument pointing to a stack pair {a3, t0}. With t0 == 0 it tail-jumps
// to 0x08C501D8, otherwise it calls 0x08C501E0.
GT_FUNCTION(0x08B2A634u, func_08B2A634, Void, (Game &game, Ptr<Object_08B2A634> first, u32 second, Ptr<Object_08B1EDE8> third, u32 value, u32 extra)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08C501E0_4, local_0, 0u);
        if (extra != 0u) {
            local_0.f0 = value;
            local_0.f4 = extra;
            func_08C501E0(game, first, second, third, 0x08B2A3D0u, &local_0);
            return;
        }
    }
    func_08C501D8(game, first, second, third, 0x08B2A3D0u);
}

// Asks 0x08B2A680(a2, a3, t0, 0; two float constants) for a length; unless negative, copies that many bytes from a2 + 8
// to a0. Returns 1 when copied, 0 otherwise.
GT_FUNCTION(0x08B2A7ECu, func_08B2A7EC, Word, (Game &game, Ptr<Object_0880D054_2> destination, u32, Ptr<Object_08B2A680> source, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    const s32 length = signed_of(func_08B2A680(game, source, second, third, 0u, float_of(0x3EA770CAu), float_of(0x3F5BC524u)));
    u32 copied = 0u;
    if (length >= 0) {
        gt_libc_memcpy(game, destination, address_of(source->f8), static_cast<u32>(length));
        copied = 1u;
    }
    return copied;
}

// Unlinks the node at a1 from the table a0: previous at +8, next at +0xC, list heads at table + 0x10 + 4 * index, the index
// given by 0x08B2C4A4. Returns table + 4 * index.
GT_FUNCTION(0x08B2C720u, func_08B2C720, Void, (Game &game, Ptr<Object_08B2C2E0> table, Ptr<Object_08B2C42C_1> node)) {
    GT_FRAME(0x10u);
    const u32 index = func_08B2C4A4(game, table, node->f4 - node);
    const Ptr<Object_08B2C42C_1> previous = node->f8;
    const Ptr<Object_08B2C42C_1> next = node->fC;
    if (previous == 0u) {
        table->f10[index] = next;
    } else {
        previous->fC = next;
    }
    if (next != 0u) next->f8 = previous;
}

// Sets the vtable 0x08CDA710 of object a0, runs 0x08B2C2C8 on its member at +0x58, then tail-calls 0x08B2C8A0(a0, a1, a2).
GT_FUNCTION(0x08B2C9B0u, func_08B2C9B0, Word, (Game &game, Ptr<Object_08B2C2E0> object, u32 first, u32 second)) {
    {
        GT_FRAME(0x10u);
        object->f0 = methods_08CDA710;
        func_08B2C2C8(game, address_of(object->f58));
    }
    return func_08B2C8A0(game, object, first, second);
}

// Event handler: a1 + 4 holds event bits. Unless 0x08D68CF8 is 1, bit 0x80 with bit 1 starts a worker (handle kept at
// 0x08D68D58); with other bits it sets the state 0x08D68D40. The busy byte is 0x08D68D4C. Returns 0.
GT_FUNCTION(0x08B2D314u, func_08B2D314, Word, (Game &game, u32, Ptr<Object_08B2D314_1> message)) {
    constexpr Ptr<Object_08B2D314_state_address> state_address = &g_08D68D40;
    constexpr Ptr<u8> busy_address = &g_08D68D4C;
    constexpr Ptr<Object_08B2D314_handle_address> handle_address = &g_08D68D58;
    GT_FRAME(0x20u);
    const u32 running = g_08D68CF8;
    *busy_address = 1u;
    if (running == 1u) {
        *busy_address = 0u;
        return 0u;
    }
    const u32 events = message->f4;
    if ((events & 0x80u) == 0u) {
        *busy_address = 0u;
        return 0u;
    }
    if ((events & 1u) != 0u) {
        put(game, frame.at(0u), 0xFFu);
        state_address->f0 = 1u;
        const u32 handle = call_address(game, 0x08C7AA18u, {text_08CB53E8, 0x08B2D824u, 0x20u, 0x1000u, 0x00200000u, 0u, 1u}).v0;
        handle_address->f0 = handle;
        if (signed_of(handle) < 0) {
            state_address->f0 = 2u;
        } else {
            call_address(game, 0x08C7A9D0u, {handle, 4u, frame.at(0u)});
            *busy_address = 0u;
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
    state_address->f0 = state;
    *busy_address = 0u;
    return 0u;
}

// Shutdown: closes the handle at 0x08CE0C78 if not negative (and sets it to -1), then releases and clears the positive
// value at 0x08D68D64.
GT_FUNCTION(0x08B2DD88u, func_08B2DD88, Void, (Game &game)) {
    constexpr Ptr<u32> handle_address = &g_08CE0C78;
    constexpr Ptr<u32> block_address = &g_08D68D64;
    GT_FRAME(0x10u);
    const s32 handle = signed_of(*handle_address);
    if (handle >= 0) {
        call_address(game, 0x08C7AF68u, {static_cast<u32>(handle)});
        *handle_address = 0xFFFFFFFFu;
    }
    const s32 block = signed_of(*block_address);
    if (block > 0) {
        call_address(game, 0x08C7A9C0u, {static_cast<u32>(block)});
        *block_address = 0u;
    }
}

// Reads a 64-bit value through 0x08C7B008, 0x08C7B000, 0x08C7B010 and 0x08B2DE94 using stack buffers; returns -1 (both
// words) when the first or third step answers nonzero.
GT_FUNCTION(0x08B2DEE4u, func_08B2DEE4, DoubleWord, (Game &game)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B2DE94, local_10, 0x10u);
    if (call_address(game, 0x08C7B008u, {frame.at(0u)}).v0 != 0u) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    call_address(game, 0x08C7B000u, {frame.at(0u), frame.at(8u)});
    if (call_address(game, 0x08C7B010u, {address_of(local_10), frame.at(8u)}).v0 != 0u) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return func_08B2DE94(game, &local_10);
}

// Samples the 64-bit difference 0x08B2DEE4() - 0x08B2DF58() until it comes out the same twice in a row, and returns it.
GT_FUNCTION(0x08B2DFB4u, func_08B2DFB4, DoubleWord, (Game &game)) {
    GT_FRAME(0x20u);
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
GT_FUNCTION(0x08B2EEB8u, func_08B2EEB8, Void, (Game &game, Ptr<Object_08B2EDD4> object)) {
    GT_FRAME(0x220u);
    const u32 state = object->f0;
    if (state == 2u) {
        const u32 code = call_address(game, 0x08C7B168u, {object->fC}).v0;
        if (code == 0x80111102u) {
            return;
        }
        if (code != 0x80020139u && signed_of(code) >= 0) object->f4 = 1u;
        return;
    }
    if (state != 1u) {
        return;
    }
    const Ptr<u8> name = object->f8;
    if (name == 0u) return;
    const u32 path = frame.at(0u);
    const u32 builder = frame.at(0x100u);
    const u32 text = frame.at(0x10Cu);
    put(game, builder + 4u, 0x100u);
    put(game, builder, text);
    put(game, builder + 8u, 0u);
    put8(game, text, 0u);
    func_08B23928(game, builder, text_08CB5488);
    func_08B23A70(game, builder, object->f8);
    func_08B1CD8C(game, builder, table_08C93A74);
    func_08B0EB48(game, word(game, builder), path, 0x100u);
    u32 handle = call_address(game, 0x08C7A900u, {path, 0u, 0u}).v0;
    while (signed_of(handle) <= 0) {
        func_08B2E064(game);
        handle = call_address(game, 0x08C7A900u, {path, 0u, 0u}).v0;
    }
    object->f10 = handle;
    call_address(game, 0x08C7A8E8u, {handle, 0u, 0u, 0u, 0u});
    object->f4 = 1u;
}

} // namespace gt::game

