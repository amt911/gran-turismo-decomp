// Structured rewrites of functions from 08B2A634 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Forwards a0-a2 with a3 = 0x08B2A3D0 and a fifth argument pointing to a stack pair {a3, t0}. With t0 == 0 it tail-jumps
// to 0x08C501D8, otherwise it calls 0x08C501E0.
void func_08B2A634(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    u32 pair_address = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        pair_address = frame.at(0u);
        give(ctx, extra);
        if (extra != 0u) {
            put(rt, frame.at(0u), value);
            put(rt, frame.at(4u), extra);
            call(rt, ctx, 0x08C501E0u, {first, second, third, 0x08B2A3D0u, frame.at(0u)});
            return;
        }
    }
    tail_call(ctx, 0x08C501D8u, {first, second, third, 0x08B2A3D0u, pair_address});
}

// Asks 0x08B2A680(a2, a3, t0, 0; two float constants) for a length; unless negative, copies that many bytes from a2 + 8
// to a0. Returns 1 when copied, 0 otherwise.
void func_08B2A7EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const s32 length = signed_of(call(rt, ctx, 0x08B2A680u, {source, second, third, 0u},
                                      {float_of(0x3EA770CAu), float_of(0x3F5BC524u)}));
    u32 copied = 0u;
    if (length >= 0) {
        call(rt, ctx, guest::memcpy, {destination, source + 8u, static_cast<u32>(length)});
        copied = 1u;
    }
    give(ctx, copied);
}

// Unlinks the node at a1 from the table a0: previous at +8, next at +0xC, list heads at table + 0x10 + 4 * index, the index
// given by 0x08B2C4A4. Returns table + 4 * index.
void func_08B2C720(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x08B2C4A4u, {table, word(rt, node + 4u) - node});
    const u32 slot = table + index * 4u;
    const u32 previous = word(rt, node + 8u);
    const u32 next = word(rt, node + 0xCu);
    if (previous == 0u) {
        put(rt, slot + 0x10u, next);
    } else {
        put(rt, previous + 0xCu, next);
    }
    if (next != 0u) put(rt, next + 8u, previous);
    give(ctx, slot);
}

// Sets the vtable 0x08CDA710 of object a0, runs 0x08B2C2C8 on its member at +0x58, then tail-calls 0x08B2C8A0(a0, a1, a2).
void func_08B2C9B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDA710u);
        give(ctx, 0x08CDA710u);
        call(rt, ctx, 0x08B2C2C8u, {object + 0x58u});
    }
    tail_call(ctx, 0x08B2C8A0u, {object, first, second});
}

// Event handler: a1 + 4 holds event bits. Unless 0x08D68CF8 is 1, bit 0x80 with bit 1 starts a worker (handle kept at
// 0x08D68D58); with other bits it sets the state 0x08D68D40. The busy byte is 0x08D68D4C. Returns 0.
void func_08B2D314(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state_address = 0x08D68D40u;
    constexpr u32 busy_address = 0x08D68D4Cu;
    constexpr u32 handle_address = 0x08D68D58u;
    const u32 message = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 running = word(rt, 0x08D68CF8u);
    put8(rt, busy_address, 1u);
    if (running == 1u) {
        put8(rt, busy_address, 0u);
        give(ctx, 0u);
        return;
    }
    const u32 events = word(rt, message + 4u);
    if ((events & 0x80u) == 0u) {
        put8(rt, busy_address, 0u);
        give(ctx, 0u);
        return;
    }
    if ((events & 1u) != 0u) {
        put(rt, frame.at(0u), 0xFFu);
        put(rt, state_address, 1u);
        give(ctx, 0xFFu);
        const u32 handle = call(rt, ctx, 0x08C7AA18u, {0x08CB53E8u, 0x08B2D824u, 0x20u, 0x1000u, 0x00200000u, 0u, 1u});
        put(rt, handle_address, handle);
        if (signed_of(handle) < 0) {
            put(rt, state_address, 2u);
        } else {
            call(rt, ctx, 0x08C7A9D0u, {handle, 4u, frame.at(0u)});
            put8(rt, busy_address, 0u);
        }
        give(ctx, 0u);
        return;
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
    put(rt, state_address, state);
    put8(rt, busy_address, 0u);
    give(ctx, 0u);
}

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
            give(ctx, 1u);
        } else {
            if (state == 3u) {
                give(ctx, 1u);
                call(rt, ctx, 0x08C7B160u, {value});
            } else {
                give(ctx, 2u);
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

// Shutdown: closes the handle at 0x08CE0C78 if not negative (and sets it to -1), then releases and clears the positive
// value at 0x08D68D64.
void func_08B2DD88(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 handle_address = 0x08CE0C78u;
    constexpr u32 block_address = 0x08D68D64u;
    GuestFrame frame(ctx, 0x10u);
    const s32 handle = s32_at(rt, handle_address);
    give(ctx, static_cast<u32>(handle));
    if (handle >= 0) {
        call(rt, ctx, 0x08C7AF68u, {static_cast<u32>(handle)});
        put(rt, handle_address, 0xFFFFFFFFu);
    }
    const s32 block = s32_at(rt, block_address);
    give(ctx, static_cast<u32>(block));
    if (block > 0) {
        call(rt, ctx, 0x08C7A9C0u, {static_cast<u32>(block)});
        put(rt, block_address, 0u);
    }
}

// Reads a 64-bit value through 0x08C7B008, 0x08C7B000, 0x08C7B010 and 0x08B2DE94 using stack buffers; returns -1 (both
// words) when the first or third step answers nonzero.
void func_08B2DEE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08C7B008u, {frame.at(0u)}) != 0u) {
        give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08C7B000u, {frame.at(0u), frame.at(8u)});
    if (call(rt, ctx, 0x08C7B010u, {frame.at(0x10u), frame.at(8u)}) != 0u) {
        give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B2DE94u, {frame.at(0x10u)});
}

// Samples the 64-bit difference 0x08B2DEE4() - 0x08B2DF58() until it comes out the same twice in a row, and returns it.
void func_08B2DFB4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u64 previous = ~u64{0};
    while (true) {
        const u64 minuend = call_wide(rt, ctx, 0x08B2DEE4u);
        const u64 subtrahend = call_wide(rt, ctx, 0x08B2DF58u);
        const u64 difference = minuend - subtrahend;
        if (difference == previous) break;
        previous = difference;
    }
    give_pair(ctx, static_cast<u32>(previous), static_cast<u32>(previous >> 32));
}

// Step of the state object a0. State 1 with a name at +8: builds the path, opens it (retrying), keeps the handle at +0x10
// and sets byte +4. State 2: checks the result of 0x08C7B168(word +0xC). Any other state returns 2.
void func_08B2EEB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x220u);
    const u32 state = word(rt, object);
    if (state == 2u) {
        give(ctx, 2u);
        const u32 code = call(rt, ctx, 0x08C7B168u, {word(rt, object + 0xCu)});
        if (code == 0x80111102u) {
            give(ctx, 0x80020000u);
            return;
        }
        give(ctx, 0x80020139u);
        if (code != 0x80020139u && signed_of(code) >= 0) put8(rt, object + 4u, 1u);
        return;
    }
    if (state != 1u) {
        give(ctx, 2u);
        return;
    }
    const u32 name = word(rt, object + 8u);
    give(ctx, name);
    if (name == 0u) return;
    const u32 path = frame.at(0u);
    const u32 builder = frame.at(0x100u);
    const u32 text = frame.at(0x10Cu);
    put(rt, builder + 4u, 0x100u);
    put(rt, builder, text);
    put(rt, builder + 8u, 0u);
    put8(rt, text, 0u);
    give(ctx, text);
    call(rt, ctx, 0x08B23928u, {builder, 0x08CB5488u});
    call(rt, ctx, 0x08B23A70u, {builder, word(rt, object + 8u)});
    call(rt, ctx, 0x08B1CD8Cu, {builder, 0x08C93A74u});
    call(rt, ctx, 0x08B0EB48u, {word(rt, builder), path, 0x100u});
    u32 handle = call(rt, ctx, 0x08C7A900u, {path, 0u, 0u});
    while (signed_of(handle) <= 0) {
        call(rt, ctx, 0x08B2E064u, {handle});
        handle = call(rt, ctx, 0x08C7A900u, {path, 0u, 0u});
    }
    put(rt, object + 0x10u, handle);
    call(rt, ctx, 0x08C7A8E8u, {handle, 0u, 0u, 0u, 0u});
    put8(rt, object + 4u, 1u);
}

} // namespace st_08B2A634
} // namespace gt::game

GT_DECOMP(0x08B2A634u, gt::game::st_08B2A634::func_08B2A634, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A7ECu, gt::game::st_08B2A634::func_08B2A7EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C720u, gt::game::st_08B2A634::func_08B2C720, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C9B0u, gt::game::st_08B2A634::func_08B2C9B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D314u, gt::game::st_08B2A634::func_08B2D314, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D45Cu, gt::game::st_08B2A634::func_08B2D45C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D78Cu, gt::game::st_08B2A634::func_08B2D78C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2D7D8u, gt::game::st_08B2A634::func_08B2D7D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B2DD88u, gt::game::st_08B2A634::func_08B2DD88, gt::ReturnKind::Word);
GT_DECOMP(0x08B2DEE4u, gt::game::st_08B2A634::func_08B2DEE4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B2DFB4u, gt::game::st_08B2A634::func_08B2DFB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B2EEB8u, gt::game::st_08B2A634::func_08B2EEB8, gt::ReturnKind::Word);
