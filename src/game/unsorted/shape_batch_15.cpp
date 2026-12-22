// shape_batch_15: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// trunc.w.s as the PSP does it: NaN and overflow saturate.
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}
// The FPU's multiply with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a * b`.
[[maybe_unused]] float mul_keeping_nan(float a, float b) {
    return std::isnan(a) ? std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u) : psp_mul(a, b);
}
// The FPU's add with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a + b`.
[[maybe_unused]] float add_keeping_nan(float a, float b) {
    return std::isnan(a) ? std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u) : a + b;
}
} // namespace


void func_08A742F8(Runtime &rt, AllegrexContext &ctx) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    const u32 result = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    call(rt, ctx, 0x08AAB800u, {stream, static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(source + 0x14u)))});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = result;
}

void func_08A9706C(Runtime &rt, AllegrexContext &ctx) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    const u32 result = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    call(rt, ctx, 0x08AAB760u, {stream, static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(source + 0x14u)))});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = result;
}

void func_08AB11D8(Runtime &rt, AllegrexContext &ctx) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    const u32 result = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    call(rt, ctx, 0x08AAB850u, {stream, rt.memory().load16(source + 0x14u)});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = result;
}

void func_08AB2984(Runtime &rt, AllegrexContext &ctx) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    const u32 result = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    call(rt, ctx, 0x08AAB7B0u, {stream, rt.memory().load8(source + 0x14u)});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = result;
}

void func_08A5F250(Runtime &rt, AllegrexContext &ctx) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    const u32 result = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    const GuestResult made = call_guest(rt, ctx, 0x08AAB5DCu, {stream}, {});
    ctx.gpr[5] = made.a1;
    const u32 low = word(rt, source + 0x18u);
    const u32 high = word(rt, source + 0x1Cu);
    // the 64-bit value goes in a2/a3; a1 is what the constructor left
    call(rt, ctx, 0x08AAB98Cu, {stream, ctx.gpr[5], low, high});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = result;
}
// func_08A5F250 with other constants:
void func_08A843A0(Runtime &rt, AllegrexContext &ctx) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    const u32 result = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    const GuestResult made = call_guest(rt, ctx, 0x08AAB5DCu, {stream}, {});
    ctx.gpr[5] = made.a1;
    const u32 low = word(rt, source + 0x18u);
    const u32 high = word(rt, source + 0x1Cu);
    // the 64-bit value goes in a2/a3; a1 is what the constructor left
    call(rt, ctx, 0x08AAB940u, {stream, ctx.gpr[5], low, high});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    ctx.gpr[2] = result;
}

void func_08A80FAC(Runtime &rt, AllegrexContext &ctx) {
    // Builds a 0x18-byte node from the object in a1 and hands it to the holder in a0.
    const u32 holder = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 shared = word(rt, source + 0x20u);
    const u32 node = call(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, node, 0x08CD1F30u);
    call(rt, ctx, 0x08A76AA0u, {node + 4u});
    put(rt, node, 0x08CD41C8u);
    put(rt, frame.at(0u), source);
    call(rt, ctx, 0x08A76AACu, {node + 8u, frame.at(0u)});
    put(rt, node + 0x10u, source + 0x18u);
    put(rt, node + 0x14u, shared);
    put(rt, node + 0xCu, shared);
    call(rt, ctx, 0x08A851CCu, {holder, node});
    ctx.gpr[2] = holder;
}

void func_08AC8A58(Runtime &rt, AllegrexContext &ctx) {
    // Runs one step of the loop with the frame time in f12, or only flags that a step is wanted.
    const float step = ctx.fpr[12];
    if (rt.memory().load8(0x08CFFF99u) == 0u) {
        rt.memory().store8(0x08CFFF98u, 1u);
        return;
    }
    {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B344E0u, {0x08CFFF6Cu});
    const u32 first = call(rt, ctx, 0x08AEB954u, {});
    call(rt, ctx, 0x08AD9784u, {first});
    call(rt, ctx, 0x08AB9C48u, {});
    call(rt, ctx, 0x08AD95A0u, {});
    call(rt, ctx, 0x08AB9A9Cu, {});
    call(rt, ctx, 0x08B3457Cu, {0x08CFFF6Cu});
    call_guest(rt, ctx, 0x08AD96A0u, {}, {step});
    ctx.fpr[12] = step;
    }
    tail_call(ctx, 0x08AB9610u, {});
}

void func_088A16C0(Runtime &rt, AllegrexContext &ctx) {
    // Asks entry `index` of the table whether it is active; if so forwards the time step to its target.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float step = ctx.fpr[12];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 slot = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(word(rt, self + 0x10u) + (index << 1))));
        const u32 entry = word(rt, self + 8u) + ((((slot << 6) + (slot << 2)) - slot) << 4);
        if (call_indirect(rt, ctx, word(rt, word(rt, entry) + 0x7Cu), {entry, slot}) == 0u) return;
        target = call(rt, ctx, 0x0894CFF8u, {word(rt, self + 0x54u), index});
    }
    ctx.fpr[12] = step;
    tail_call(ctx, 0x08940610u, {target});
}

void func_088B1B64(Runtime &rt, AllegrexContext &ctx) {
    // Calls the update of every item of the list at +0x2E4.
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 cursor = word(rt, self + 0x2E4u);
    if (cursor == word(rt, self + 0x2ECu)) return;
    do {
        const u32 item = word(rt, cursor);
        cursor += 4u;
        const u32 owner = word(rt, item + 0x14u);
        const u32 found = call(rt, ctx, 0x088B44A4u, {item});
        call(rt, ctx, 0x088DF13Cu, {word(rt, item + 0x10u), word(rt, item + 0x14u)});
        ctx.fpr[12] = float_at(rt, ctx.gpr[2]);
        call(rt, ctx, 0x088B4108u, {argument, owner, found});
    } while (word(rt, self + 0x2ECu) != cursor);
}

void func_089A26AC(Runtime &rt, AllegrexContext &ctx) {
    // Walks the chain that starts at +0xF4, collecting into a small record on the stack.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A00AB0u, {self});
    if (call(rt, ctx, 0x08968DE4u, {self}) == 0u) return;
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08A16CFCu, {record});
    u32 node = word(rt, self + 0xF4u);
    while (node != 0u) {
        if (call(rt, ctx, 0x08A00448u, {self, node}) != 0u) call(rt, ctx, 0x08A16D08u, {record, node});
        node = call(rt, ctx, 0x08968A38u, {node});
    }
    call(rt, ctx, 0x08A16DC0u, {record, self});
    call_guest(rt, ctx, 0x08A16E88u, {record, self}, {float_at(rt, frame.at(0u)), float_at(rt, frame.at(4u))});
}

void func_089D58D0(Runtime &rt, AllegrexContext &ctx) {
    // For kind 7, stores whether the source's query answers non-zero into the object just made.
    const u32 source = ctx.gpr[7];
    const u32 first = ctx.gpr[5];
    if (ctx.gpr[6] != 7u) return;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089D5E94u, {ctx.gpr[4], first, 6u, source});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089D57ACu, {holder, first});
    const u32 made = word(rt, frame.at(0u));
    if (made == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6DB0u});
    const u32 object = word(rt, source + 0x18u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6D48u});
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
    rt.memory().store8(made + 0x3Cu, answer != 0u ? 1u : 0u);
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

void func_089D5A90(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x40-byte object and assigns it to the shared pointer in a0.
    const u32 result = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x40u, 4u});
    call_guest(rt, ctx, 0x089D6378u, {object, 0u, 0u, 0u, 0u, 0u}, {0.0f, 0.0f});
    put(rt, object, 0x08CC9758u);
    rt.memory().store8(object + 0x3Cu, 0u);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x089D5E8Cu, {temporary, frame.at(0u)});
    if (result != temporary) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

void func_08A9223C(Runtime &rt, AllegrexContext &ctx) {
    // Replaces the reference in the slot of the message's kind (below 0x1A), then chains to the base handler.
    const u32 self = ctx.gpr[4];
    const u32 message = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 kind = static_cast<s32>(word(rt, word(rt, message) + 8u));
        if (kind < 0x1A) {
            const u32 slot = (static_cast<u32>(kind) << 2) + self + 0x3Cu;
            u32 kept = 0u;
            const u32 reference = word(rt, value);
            if (reference != 0u) {
                kept = reference;
                call(rt, ctx, 0x08A5BA08u, {reference});
            }
            const u32 old = word(rt, slot);
            if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
            put(rt, slot, kept);
        }
    }
    tail_call(ctx, 0x08A7E7E8u, {self, message, value});
}

void func_08B17744(Runtime &rt, AllegrexContext &ctx) {
    // Takes a new buffer request (a2 = start, size) at +0x19DD, or queues it as pending.
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    const u32 range = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (rt.memory().load8(request + 0x15u) == 0u) {
        if (rt.memory().load8(self + 0x19DDu) == 0u) {
            put(rt, self + 0x19E0u, request);
            put(rt, self + 0x19F8u, 0u);
            put(rt, self + 0x19FCu, 0u);
            const u32 start = word(rt, range);
            const u32 size = word(rt, range + 4u);
            rt.memory().store8(self + 0x19DDu, 1u);
            put(rt, self + 0x1Cu, start + size);
            put(rt, self + 0x14u, start);
            put(rt, self + 0x18u, start);
            call(rt, ctx, 0x08B28C74u, {self + 0x18D4u, start, range});
        } else {
            const u32 size = word(rt, range + 4u);
            const u32 start = word(rt, range);
            put(rt, self + 0x19F0u, size);
            put(rt, self + 0x19ECu, start);
            call(rt, ctx, 0x08B28C74u, {self + 0x1984u, request, range});
        }
        call(rt, ctx, 0x08B28C44u, {self + 0x19B0u});
        result = word(rt, self + 0x19F8u);
        if (result == 0u) result = word(rt, self + 0x19F4u);
    }
    ctx.gpr[2] = result;
}

void func_088B43E8(Runtime &rt, AllegrexContext &ctx) {
    // Runs the virtual at +0x18 only when every part of the object is set; otherwise 0.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = self + 4u;
    const u32 second = self + 8u;
    ctx.gpr[2] = 0u;
    if (word(rt, self + 4u) == 0u || word(rt, self + 8u) == 0u) return;
    if (word(rt, second + 4u) == 0u || word(rt, second + 8u) == 0u || word(rt, first + 0x14u) == 0u ||
        word(rt, first + 0x18u) == 0u || word(rt, first + 0x1Cu) == 0u || word(rt, first + 0x24u) == 0u ||
        word(rt, first + 0x28u) == 0u || word(rt, first + 0x2Cu) == 0u)
        return;
    const u32 object = word(rt, self + 0x38u);
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, first});
}

void func_08A17428(Runtime &rt, AllegrexContext &ctx) {
    // Under the lock, reports or releases the request in a1.
    const u32 request = ctx.gpr[5];
    if (request == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {0x08CF6250u});
        const bool busy = rt.memory().load8(request + 0xE9u) != 0u;
        const u32 buffer = word(rt, request + 0xC8u);
        if (!busy && word(rt, request + 0xA8u) == 0u) {
            const u32 listener = word(rt, 0x08CF6248u);
            const u32 size = word(rt, request + 0xB8u);
            ctx.gpr[8] = listener;
            call_indirect(rt, ctx, word(rt, word(rt, listener) + 0x1Cu), {listener, buffer, size, 1u});
        } else if (buffer != 0u) {
            call(rt, ctx, 0x08B35254u, {buffer});
        }
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF6250u});
}

void func_08AE56D8(Runtime &rt, AllegrexContext &ctx) {
    // Steps the object in a1 until its done flag or delay stops the loop.
    const u32 owner = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 elapsed = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        if (static_cast<std::int8_t>(rt.memory().load8(object + 0x55u)) != 0 || static_cast<s32>(word(rt, object + 0x4Cu)) > 0) break;
        const u32 available = call(rt, ctx, 0x08ADAB0Cu, {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x1Cu)))});
        if (static_cast<s32>(available) <= 0) break;
        if (call(rt, ctx, 0x08AE4BB0u, {owner, object, 0u}) == 0u) return;
    }
    const u32 remaining = call(rt, ctx, 0x08ADAEECu, {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x1Cu)))});
    if (remaining != 0u) {
        ctx.gpr[2] = 1u;
        rt.memory().store8(object + 0x55u, 1u);
    } else {
        const u32 delay = word(rt, object + 0x4Cu);
        ctx.gpr[2] = delay - elapsed;
        if (static_cast<s32>(delay) > 0) put(rt, object + 0x4Cu, delay - elapsed);
    }
}
// func_08AE56D8 with other constants:
void func_08AE61C4(Runtime &rt, AllegrexContext &ctx) {
    // Steps the object in a1 until its done flag or delay stops the loop.
    const u32 owner = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 elapsed = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        if (static_cast<std::int8_t>(rt.memory().load8(object + 0x55u)) != 0 || static_cast<s32>(word(rt, object + 0x4Cu)) > 0) break;
        const u32 available = call(rt, ctx, 0x08ADAB0Cu, {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x1Cu)))});
        if (static_cast<s32>(available) <= 0) break;
        if (call(rt, ctx, 0x08AE5D60u, {owner, object, 0u}) == 0u) return;
    }
    const u32 remaining = call(rt, ctx, 0x08ADAEECu, {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x1Cu)))});
    if (remaining != 0u) {
        ctx.gpr[2] = 1u;
        rt.memory().store8(object + 0x55u, 1u);
    } else {
        const u32 delay = word(rt, object + 0x4Cu);
        ctx.gpr[2] = delay - elapsed;
        if (static_cast<s32>(delay) > 0) put(rt, object + 0x4Cu, delay - elapsed);
    }
}

void func_08B9F2AC(Runtime &rt, AllegrexContext &ctx) {
    // Boxes the seven words of a2 and swaps the box into the slot at a1, deleting the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 old = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 box = call(rt, ctx, 0x08B62344u, {0x20u});
        put(rt, box, 0x08CC05F8u);
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w6 = word(rt, source + 0x18u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        const u32 w4 = word(rt, source + 0x10u);
        const u32 w5 = word(rt, source + 0x14u);
        put(rt, box + 8u, w1);
        put(rt, box + 4u, w0);
        put(rt, box + 0xCu, w2);
        put(rt, box + 0x10u, w3);
        put(rt, box + 0x14u, w4);
        put(rt, box + 0x18u, w5);
        put(rt, box + 0x1Cu, w6);
        old = word(rt, slot);
        put(rt, slot, box);
        ctx.gpr[2] = box;
    }
    if (old != 0u) {
        const u32 table = word(rt, old);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 4u), {old});
    }
}
// func_08B9F2AC with other constants:
void func_08B9F370(Runtime &rt, AllegrexContext &ctx) {
    // Boxes the seven words of a2 and swaps the box into the slot at a1, deleting the old one.
    const u32 slot = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 old = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 box = call(rt, ctx, 0x08B62344u, {0x20u});
        put(rt, box, 0x08CC0308u);
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w6 = word(rt, source + 0x18u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        const u32 w4 = word(rt, source + 0x10u);
        const u32 w5 = word(rt, source + 0x14u);
        put(rt, box + 8u, w1);
        put(rt, box + 4u, w0);
        put(rt, box + 0xCu, w2);
        put(rt, box + 0x10u, w3);
        put(rt, box + 0x14u, w4);
        put(rt, box + 0x18u, w5);
        put(rt, box + 0x1Cu, w6);
        old = word(rt, slot);
        put(rt, slot, box);
        ctx.gpr[2] = box;
    }
    if (old != 0u) {
        const u32 table = word(rt, old);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 4u), {old});
    }
}

void func_08BAE450(Runtime &rt, AllegrexContext &ctx) {
    // Destructor entered through the second base (a0 - 4): releases the two ranges and their buffers.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC2C30u);
    put(rt, self + 4u, 0x08CC2C4Cu);
    call(rt, ctx, 0x088A8420u, {self});
    call(rt, ctx, 0x08BAE078u, {word(rt, self + 0x20u), word(rt, self + 0x24u), frame.at(1u)});
    const u32 second = word(rt, self + 0x20u);
    if (second != 0u) call(rt, ctx, 0x08B35254u, {second});
    call(rt, ctx, 0x08BAC238u, {word(rt, self + 0x14u), word(rt, self + 0x18u), frame.at(0u)});
    const u32 first = word(rt, self + 0x14u);
    if (first != 0u) call(rt, ctx, 0x08B35254u, {first});
    ctx.gpr[2] = 0x08CC2AB0u;
    ctx.gpr[3] = 0x08CC2A98u;
    put(rt, self, 0x08CC2AB0u);
    put(rt, self + 4u, 0x08CC2A98u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BAE448(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BAE450u, {ctx.gpr[4] - 4u});
}

void func_08BAE3A4(Runtime &rt, AllegrexContext &ctx) {
    // Destructor entered through the second base (a0 - 4): releases the two ranges and their buffers.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC2C30u);
    put(rt, self + 4u, 0x08CC2C4Cu);
    call(rt, ctx, 0x088A8420u, {self});
    call(rt, ctx, 0x08BAE078u, {word(rt, self + 0x20u), word(rt, self + 0x24u), frame.at(1u)});
    const u32 second = word(rt, self + 0x20u);
    if (second != 0u) call(rt, ctx, 0x08B35254u, {second});
    call(rt, ctx, 0x08BAC238u, {word(rt, self + 0x14u), word(rt, self + 0x18u), frame.at(0u)});
    const u32 first = word(rt, self + 0x14u);
    if (first != 0u) call(rt, ctx, 0x08B35254u, {first});
    put(rt, self + 4u, 0x08CC2A98u);
    put(rt, self, 0x08CC2AB0u);
    call(rt, ctx, 0x08B64654u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BAE39C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BAE3A4u, {ctx.gpr[4] - 4u});
}

void func_08C200C8(Runtime &rt, AllegrexContext &ctx) {
    // Looks up the object named by a1 and passes it to the manager held in a temporary reference.
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = call(rt, ctx, 0x08A61594u, {name});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A5D438u, {holder});
    const u32 source = word(rt, entry);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
    call(rt, ctx, 0x08A77148u, {source, holder, self + 8u});
    const u32 manager = word(rt, frame.at(0u));
    if (manager == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB028Cu});
    call_indirect(rt, ctx, word(rt, word(rt, manager) + 0x1Cu), {manager, entry, entry});
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

void func_089C44B0(Runtime &rt, AllegrexContext &ctx) {
    // Updates the active object once with the frame time, unless paused.
    const u32 self = ctx.gpr[4];
    const float step = ctx.fpr[12];
    u32 target = 0u;
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 paused = rt.memory().load8(self + 0x1B4u);
        ctx.gpr[2] = paused;
        if (paused != 0u) return;
        object = call(rt, ctx, 0x08977260u, {self});
        if (rt.memory().load8(object + 0x6Eu) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 other = call(rt, ctx, 0x08AFAA04u, {});
        call_indirect(rt, ctx, word(rt, word(rt, other) + 0x18u), {other});
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x160u), {object});
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x16Cu), {object}, {step});
        target = word(rt, word(rt, object) + 0x164u);
    }
    ctx.fpr[12] = step;
    tail_call(ctx, target, {object});
}

void func_08A6AB68(Runtime &rt, AllegrexContext &ctx) {
    // Creates a 0x18-byte object holding a temporary string and assigns it to the pointer in a0.
    const u32 result = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 temporary = frame.at(8u);
    call(rt, ctx, 0x08A696E4u, {text});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {object + 0x14u, text});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {temporary, frame.at(0u)});
    if (result != temporary) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    call(rt, ctx, 0x08A69D68u, {text});
}

void func_08B9F1E4(Runtime &rt, AllegrexContext &ctx) {
    // Boxes a copy of the structure in a2 and swaps the box into the slot at a1, deleting the old one.
    const u32 slot = ctx.gpr[5];
    u32 from = ctx.gpr[6];
    u32 old = 0u;
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 box = call(rt, ctx, 0x08B62344u, {0x78u});
        put(rt, box, 0x08CC07F8u);
        u32 to = box + 4u;
        const u32 end = from + 0x70u;
        do {
            const u32 w0 = word(rt, from);
            const u32 w1 = word(rt, from + 4u);
            const u32 w2 = word(rt, from + 8u);
            const u32 w3 = word(rt, from + 0xCu);
            put(rt, to, w0);
            put(rt, to + 4u, w1);
            put(rt, to + 8u, w2);
            put(rt, to + 0xCu, w3);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        last = word(rt, from);
        put(rt, to, last);
        old = word(rt, slot);
        put(rt, slot, box);
    }
    ctx.gpr[2] = last;
    if (old != 0u) {
        const u32 table = word(rt, old);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 4u), {old});
    }
}

void func_08BC3E48(Runtime &rt, AllegrexContext &ctx) {
    // Boxes a copy of the structure in a2 and swaps the box into the slot at a1, deleting the old one.
    const u32 slot = ctx.gpr[5];
    u32 from = ctx.gpr[6];
    u32 old = 0u;
    u32 last = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 box = call(rt, ctx, 0x08B62344u, {0x2Cu});
        put(rt, box, 0x08CC4590u);
        u32 to = box + 4u;
        const u32 end = from + 0x20u;
        do {
            const u32 w0 = word(rt, from);
            const u32 w1 = word(rt, from + 4u);
            const u32 w2 = word(rt, from + 8u);
            const u32 w3 = word(rt, from + 0xCu);
            put(rt, to, w0);
            put(rt, to + 4u, w1);
            put(rt, to + 8u, w2);
            put(rt, to + 0xCu, w3);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        last = word(rt, from + 4u);
        const u32 head = word(rt, from);
        put(rt, to + 4u, last);
        put(rt, to, head);
        old = word(rt, slot);
        put(rt, slot, box);
    }
    ctx.gpr[2] = last;
    if (old != 0u) {
        const u32 table = word(rt, old);
        ctx.gpr[2] = table;
        tail_call(ctx, word(rt, table + 4u), {old});
    }
}

void func_088359E8(Runtime &rt, AllegrexContext &ctx) {
    // Static constructor for this unit (a0 == 1, a1 == 0xFFFF): registers its globals.
    if (ctx.gpr[4] != 1u || ctx.gpr[5] != 0xFFFFu) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B2095Cu, {0x08CE2BDCu, 0x08C881BCu, 5u});
        call(rt, ctx, 0x08B2095Cu, {0x08CE2BD4u, 0x08C880FCu, 0x18u});
        call(rt, ctx, 0x08A92114u, {0x08CE2BB0u, 0x08C9B780u, 0xC0u, 0x08835948u, 0x08836838u, 0x0883596Cu});
    }
    tail_call(ctx, 0x08B2095Cu, {0x08CE2BCCu, 0x08C880DCu, 4u});
}

void func_0889FFDC(Runtime &rt, AllegrexContext &ctx) {
    // Weighted sum of two six-float records into a1.
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 a = word(rt, self + 8u);
    const u32 b = word(rt, self + 0xCu);
    const float wb = float_at(rt, self + 0x14u);
    const float wa = float_at(rt, self + 0x10u);
    // every product before the sums, as the original: with two NaNs the first operand's stays
    const float a0 = mul_keeping_nan(wa, float_at(rt, a + 0xA0u));
    const float b0 = mul_keeping_nan(wb, float_at(rt, b + 0xA0u));
    const float a5 = mul_keeping_nan(wa, float_at(rt, a + 0xA0u + 0x14u));
    const float b5 = mul_keeping_nan(wb, float_at(rt, b + 0xA0u + 0x14u));
    const float a1 = mul_keeping_nan(wa, float_at(rt, a + 0xA0u + 4u));
    const float b1 = mul_keeping_nan(wb, float_at(rt, b + 0xA0u + 4u));
    const float a2 = mul_keeping_nan(wa, float_at(rt, a + 0xA0u + 8u));
    const float b2 = mul_keeping_nan(wb, float_at(rt, b + 0xA0u + 8u));
    const float a3 = mul_keeping_nan(wa, float_at(rt, a + 0xA0u + 0xCu));
    const float b3 = mul_keeping_nan(wb, float_at(rt, b + 0xA0u + 0xCu));
    const float a4 = mul_keeping_nan(wa, float_at(rt, a + 0xA0u + 0x10u));
    const float b4 = mul_keeping_nan(wb, float_at(rt, b + 0xA0u + 0x10u));
    const float v0 = add_keeping_nan(a0, b0);
    const float v1 = add_keeping_nan(a1, b1);
    const float v2 = add_keeping_nan(a2, b2);
    const float v3 = add_keeping_nan(a3, b3);
    const float v4 = add_keeping_nan(a4, b4);
    const float v5 = add_keeping_nan(a5, b5);
    put_float(rt, out, v0);
    put_float(rt, out + 0x14u, v5);
    put_float(rt, out + 4u, v1);
    put_float(rt, out + 8u, v2);
    put_float(rt, out + 0xCu, v3);
    put_float(rt, out + 0x10u, v4);
}

void func_088A17A8(Runtime &rt, AllegrexContext &ctx) {
    // For an active entry `index` of the table: notifies the listener, then releases the entry.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 entry = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, self + 0x10u);
        const u32 base = word(rt, self + 8u);
        const u32 slot = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(table + (index << 1))));
        entry = base + ((((slot << 6) + (slot << 2)) - slot) << 4);
        if (call_indirect(rt, ctx, word(rt, word(rt, entry) + 0x7Cu), {entry, base}) == 0u) return;
        if (call(rt, ctx, 0x088A3844u, {entry}) == 0u) return;
        call(rt, ctx, 0x088AF2F8u, {word(rt, self + 0x50u), index});
    }
    tail_call(ctx, 0x088A3718u, {entry});
}

void func_089C48E4(Runtime &rt, AllegrexContext &ctx) {
    // Asks the object for its rectangle and sets it, rounding the position to whole pixels.
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 rect = frame.at(0u);
    put(rt, rect, 0u);
    put(rt, rect + 4u, 0u);
    put(rt, rect + 8u, 0u);
    put(rt, rect + 0xCu, 0u);
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x148u), {self, rect, argument});
    const u32 x = static_cast<u32>(trunc_w_s(float_at(rt, rect) + 0.5f));
    const u32 y = static_cast<u32>(trunc_w_s(float_at(rt, rect + 4u) + 0.5f));
    const u32 width = static_cast<u32>(trunc_w_s(float_at(rt, rect + 8u)));
    const u32 height = static_cast<u32>(trunc_w_s(float_at(rt, rect + 0xCu)));
    call(rt, ctx, 0x08B58874u, {0x77u});
    call(rt, ctx, 0x08B58978u, {x, y, width, height});
    call(rt, ctx, 0x08B59838u, {});
}

void func_08B1081C(Runtime &rt, AllegrexContext &ctx) {
    // Pumps the two queues at +0x4C and +0x58 until the stop flag at +0x9C is set.
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 second = self + 0x58u;
    const u32 first = self + 0x4Cu;
    u32 stop = 0u;
    for (;;) {
        stop = rt.memory().load8(self + 0x9Cu);
        if (stop != 0u) break;
        call(rt, ctx, 0x08B28C44u, {self + 0x64u});
        while (word(rt, first + 4u) != 0u) {
            stop = rt.memory().load8(self + 0x9Cu);
            if (stop != 0u) break;
            call_indirect(rt, ctx, word(rt, word(rt, self) + 0x40u), {self});
        }
        if (stop != 0u) break;
        while (word(rt, second + 4u) != 0u) {
            stop = rt.memory().load8(self + 0x9Cu);
            if (stop != 0u) break;
            call_indirect(rt, ctx, word(rt, word(rt, self) + 0x68u), {self});
        }
        if (stop != 0u) break;
    }
    ctx.gpr[2] = stop;
}

void func_088C7684(Runtime &rt, AllegrexContext &ctx) {
    // First of the up to eight choices of row a1 that the object accepts, else -1.
    const u32 self = ctx.gpr[4];
    u32 row = ctx.gpr[5];
    if (row >= 0xAu) row = 6u;
    GuestFrame frame(ctx, 0x20u);
    u32 entry = 0x08CDD1B8u + (row << 3);
    for (u32 count = 0u; count != 8u; ++count) {
        const u32 choice = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(entry)));
        ++entry;
        if (choice == 0xFFFFFFFFu) break;
        if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0x18u), {self, choice}) != 0u) {
            ctx.gpr[2] = choice;
            return;
        }
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}

void func_08AE3914(Runtime &rt, AllegrexContext &ctx) {
    // Finds or creates the entry for the message in a1 and stamps it with the owner's tag.
    const u32 self = ctx.gpr[4];
    const u32 message = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self + 0x10u);
    const u32 key = word(rt, message + 4u);
    const u32 extra = word(rt, message + 0xCu);
    const u32 tag = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(owner + 0x22u)));
    const u32 value = word(rt, message + 8u);
    call(rt, ctx, 0x08AE3604u, {self, key});
    if (call(rt, ctx, 0x08ADA4D8u, {tag}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[8] = extra;
    const u32 found = call(rt, ctx, 0x08AE3158u, {self, key, 1u, value, extra});
    if (found != 0u) {
        rt.memory().store16(found + 0x1Cu, static_cast<std::uint16_t>(tag));
    } else if (static_cast<s32>(tag) >= 0) {
        call(rt, ctx, 0x08ADA528u, {tag});
    }
}

void func_089A1A48(Runtime &rt, AllegrexContext &ctx) {
    // Sets the float at +0x24 of element a1 and carries it to the neighbours that are linked to it.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float value = ctx.fpr[12];
    const u32 offset = (index << 5) + (index << 3);
    put_float(rt, word(rt, self + 0xA8u) + offset + 0x24u, value);
    const u32 next = index + 1u;
    const u32 previous = index - 1u;
    const u32 elements = word(rt, self + 0xA8u);
    if (word(rt, elements + offset + 8u) == 1u && static_cast<s32>(previous) >= 0) {
        const u32 before = elements + (previous << 5) + (previous << 3);
        if (word(rt, before + 8u) == 0u) put_float(rt, before + 0x24u, value);
    }
    const u32 list = self + 0xA8u;
    const u32 base = word(rt, list);
    if (word(rt, base + offset + 8u) == 0u) {
        const s32 bytes = static_cast<s32>(word(rt, list + 4u) - base);
        const s32 count = static_cast<s32>(static_cast<u32>(bytes >> 3) * 0xCCCCCCCDu);
        const u32 after = base + (next << 5) + (next << 3);
        if (static_cast<s32>(next) < count && word(rt, after + 8u) == 1u) put_float(rt, after + 0x24u, value);
    }
}

void func_089A1990(Runtime &rt, AllegrexContext &ctx) {
    // Sets the float at +0x20 of element a1 and carries it to the neighbours that are linked to it.
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const float value = ctx.fpr[12];
    const u32 offset = (index << 5) + (index << 3);
    put_float(rt, word(rt, self + 0xA8u) + offset + 0x20u, value);
    const u32 next = index + 1u;
    const u32 previous = index - 1u;
    const u32 elements = word(rt, self + 0xA8u);
    if (word(rt, elements + offset + 8u) == 0u && static_cast<s32>(previous) >= 0) {
        const u32 before = elements + (previous << 5) + (previous << 3);
        if (word(rt, before + 8u) == 1u) put_float(rt, before + 0x20u, value);
    }
    const u32 list = self + 0xA8u;
    const u32 base = word(rt, list);
    if (word(rt, base + offset + 8u) == 1u) {
        const s32 bytes = static_cast<s32>(word(rt, list + 4u) - base);
        const s32 count = static_cast<s32>(static_cast<u32>(bytes >> 3) * 0xCCCCCCCDu);
        const u32 after = base + (next << 5) + (next << 3);
        if (static_cast<s32>(next) < count && word(rt, after + 8u) == 0u) put_float(rt, after + 0x20u, value);
    }
}

void func_08AC2554(Runtime &rt, AllegrexContext &ctx) {
    // Dispatches the message a1 by its four-letter kind; 1 when handled.
    const u32 self = ctx.gpr[4];
    const u32 message = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 kind = call(rt, ctx, 0x08AC2690u, {message});
    u32 handled = 0u;
    if (kind == 0x45584954u) {
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0x24u), {self, kind});
        handled = 1u;
    } else if (kind == 0x4A4D5046u) {
        const u32 local = frame.at(0u);
        call(rt, ctx, 0x08AC2730u, {local, message, 0u});
        const u32 argument = call(rt, ctx, 0x08AC28B8u, {local});
        call(rt, ctx, 0x08AC26DCu, {local});
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0x18u), {self, argument});
        handled = 1u;
    }
    ctx.gpr[2] = handled;
}

void func_08B97610(Runtime &rt, AllegrexContext &ctx) {
    // Swaps the word pairs of a "DXT1" texture (header starts D...DXT1) once, marking it 'd'; sets the done flag.
    const u32 self = ctx.gpr[4];
    const u32 header = word(rt, self + 8u);
    const auto letter = [&](u32 offset) { return static_cast<std::int8_t>(rt.memory().load8(header + offset)); };
    if (header != 0u && letter(0u) == 0x44 && letter(0x54u) == 0x44 && letter(0x55u) == 0x58 && letter(0x56u) == 0x54 &&
        letter(0x57u) == 0x31) {
        const u32 height = word(rt, header + 0x10u);
        const u32 width = word(rt, header + 0xCu);
        rt.memory().store8(header, 0x64u);
        s32 area = static_cast<s32>(width * height);
        if (area < 0) area = static_cast<s32>(static_cast<u32>(area) + 0xFu);
        const s32 blocks = area >> 4;
        u32 data = word(rt, self + 0x10u);
        for (s32 block = 0; block < blocks; ++block) {
            const u32 low = word(rt, data);
            const u32 high = word(rt, data + 4u);
            put(rt, data + 4u, low);
            put(rt, data, high);
            data += 8u;
        }
    }
    ctx.gpr[2] = 1u;
    rt.memory().store8(self + 0x2Cu, 1u);
}

void func_0880B9D8(Runtime &rt, AllegrexContext &ctx) {
    // Under the lock, clears both frame buffers and resets a few render states.
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {self});
        call(rt, ctx, 0x08B56A00u, {1u});
        call(rt, ctx, 0x08B569A0u, {});
        call(rt, ctx, 0x08B56A00u, {0u});
        call(rt, ctx, 0x08B569A0u, {});
        call(rt, ctx, 0x0886968Cu, {self + 0x30u, 0u});
        call(rt, ctx, 0x08B56A00u, {0u});
        call(rt, ctx, 0x08B56940u, {});
        call(rt, ctx, 0x08B56A00u, {1u});
        call(rt, ctx, 0x08B56940u, {});
        call(rt, ctx, 0x08B56A00u, {0u});
        call(rt, ctx, 0x08B54FB8u, {0x6Fu});
        call(rt, ctx, 0x08B54FB8u, {0x70u});
        call(rt, ctx, 0x08B54FB8u, {0x6Au});
        call(rt, ctx, 0x08B54FB8u, {0x6Cu});
        call(rt, ctx, 0x08B58AD0u, {1u, 1u, 1u, 1u});
        call(rt, ctx, 0x08B58A74u, {0u});
    }
    tail_call(ctx, 0x08B3457Cu, {self});
}

void func_08922EB8(Runtime &rt, AllegrexContext &ctx) {
    // Builds a translation matrix from +0x40 of the node in a1, then applies the rotations at +0x50.
    const u32 node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 matrix = frame.at(0u);
    const u32 position = node + 0x40u;
    const u32 angles = node + 0x50u;
    const float x = float_at(rt, node + 0x40u);
    const float z = float_at(rt, position + 8u);
    const float y = float_at(rt, position + 4u);
    put_float(rt, matrix + 0x30u, x);
    put_float(rt, matrix + 0x34u, y);
    put_float(rt, matrix + 0x38u, z);
    put_float(rt, matrix + 0x3Cu, 1.0f);
    put_float(rt, matrix, 1.0f);
    put_float(rt, matrix + 0x14u, 1.0f);
    put_float(rt, matrix + 0x28u, 1.0f);
    put(rt, matrix + 0x10u, 0u);
    put(rt, matrix + 0x20u, 0u);
    put(rt, matrix + 4u, 0u);
    put(rt, matrix + 0x24u, 0u);
    put(rt, matrix + 8u, 0u);
    put(rt, matrix + 0x18u, 0u);
    put(rt, matrix + 0xCu, 0u);
    put(rt, matrix + 0x1Cu, 0u);
    put(rt, matrix + 0x2Cu, 0u);
    call(rt, ctx, 0x08B4E9D4u, {node, matrix});
    call_guest(rt, ctx, 0x08B4F3B0u, {node}, {float_at(rt, angles + 4u)});
    call_guest(rt, ctx, 0x08B4F2E4u, {node}, {float_at(rt, node + 0x50u)});
    call_guest(rt, ctx, 0x08B4F47Cu, {node}, {-float_at(rt, angles + 8u)});
}

void func_08929CD0(Runtime &rt, AllegrexContext &ctx) {
    // Initialises the record in a3, registers it and tells the listener; returns the record.
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 record = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08929980u, {record, name, source, record});
    const u32 registry = word(rt, self + 4u);
    if (registry != 0u) {
        const u32 text = call(rt, ctx, 0x08B21894u, {source});
        const u32 hash = call(rt, ctx, 0x08B214D8u, {text, 0u});
        put(rt, record + 0x20u, (hash & 0x1FFu) | word(rt, record + 0x20u));
        const u32 found = call(rt, ctx, 0x0892A1A0u, {registry, name});
        if (found != 0u) call_indirect(rt, ctx, word(rt, word(rt, self) + 0xCu), {self, found + 4u, source, record});
    }
    ctx.gpr[2] = record;
}

void func_08B27198(Runtime &rt, AllegrexContext &ctx) {
    // Resets the object to its initial state (kind 9).
    const u32 self = ctx.gpr[4];
    auto &memory = rt.memory();
    put(rt, self + 4u, 9u);
    memory.store8(self + 0x57u, 1u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    memory.store16(self + 0x1Cu, 0u);
    memory.store16(self + 0x1Eu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    memory.store16(self + 0x3Cu, 0u);
    memory.store16(self + 0x3Eu, 0u);
    put(rt, self + 0x40u, 0u);
    memory.store16(self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    memory.store16(self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    memory.store16(self + 0x54u, 0u);
    memory.store8(self + 0x56u, 1u);
    memory.store8(self + 0x58u, 0u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x60u, 0u);
    put(rt, self + 0x64u, 0u);
    put(rt, self + 0x68u, 0u);
    put(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x74u, 0u);
    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x9Cu, 1u);
    put(rt, self + 0xA0u, 0u);
    memory.store8(self + 0x84u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x8Cu, 0u);
    memory.store8(self + 0x90u, 0u);
    put(rt, self + 0x94u, 0u);
    memory.store8(self + 0x98u, 0u);
    ctx.gpr[2] = 1u;
}

void func_08B330E0(Runtime &rt, AllegrexContext &ctx) {
    // Static constructor (a0 == 1) and destructor (a0 == 0) of this unit, both with a1 == 0xFFFF.
    const u32 what = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (what == 1u) {
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08B32EC4u, {0x08D691B4u});
            call(rt, ctx, 0x08B218D4u, {0x08D691D0u, word(rt, 0x08CE0D9Cu), 0x08D691B4u});
            const u32 head = word(rt, 0x08D773F0u);
            put(rt, 0x08D773F0u, 0x08D691C8u);
            put(rt, 0x08D691C8u, head);
            put(rt, 0x08D691C8u + 4u, 0x08D691D0u);
            return;
        }
        if (what != 0u || priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B218E8u, {0x08D691D0u});
    }
    tail_call(ctx, 0x08B32F64u, {0x08D691B4u});
}

} // namespace shape_batch_15
} // namespace gt::game

#define SHAPE15(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_15::name, gt::ReturnKind::kind)

SHAPE15(0x08A742F8u, func_08A742F8, Word);
SHAPE15(0x08A9706Cu, func_08A9706C, Word);
SHAPE15(0x08AB11D8u, func_08AB11D8, Word);
SHAPE15(0x08AB2984u, func_08AB2984, Word);
SHAPE15(0x08A5F250u, func_08A5F250, Word);
SHAPE15(0x08A843A0u, func_08A843A0, Word);
SHAPE15(0x08A80FACu, func_08A80FAC, Word);
SHAPE15(0x08AC8A58u, func_08AC8A58, Void);
SHAPE15(0x088A16C0u, func_088A16C0, Void);
SHAPE15(0x088B1B64u, func_088B1B64, Void);
SHAPE15(0x089A26ACu, func_089A26AC, Void);
SHAPE15(0x089D58D0u, func_089D58D0, Void);
SHAPE15(0x089D5A90u, func_089D5A90, Void);
SHAPE15(0x08A9223Cu, func_08A9223C, Void);
SHAPE15(0x08B17744u, func_08B17744, Word);
SHAPE15(0x088B43E8u, func_088B43E8, Word);
SHAPE15(0x08A17428u, func_08A17428, Void);
SHAPE15(0x08AE56D8u, func_08AE56D8, Void);
SHAPE15(0x08AE61C4u, func_08AE61C4, Void);
SHAPE15(0x08B9F2ACu, func_08B9F2AC, Void);
SHAPE15(0x08B9F370u, func_08B9F370, Void);
SHAPE15(0x08BAE450u, func_08BAE450, Void);
SHAPE15(0x08BAE448u, func_08BAE448, Void);
SHAPE15(0x08BAE3A4u, func_08BAE3A4, Void);
SHAPE15(0x08BAE39Cu, func_08BAE39C, Void);
SHAPE15(0x08C200C8u, func_08C200C8, Void);
SHAPE15(0x089C44B0u, func_089C44B0, Void);
SHAPE15(0x08A6AB68u, func_08A6AB68, Void);
SHAPE15(0x08B9F1E4u, func_08B9F1E4, Void);
SHAPE15(0x08BC3E48u, func_08BC3E48, Void);
SHAPE15(0x088359E8u, func_088359E8, Void);
SHAPE15(0x0889FFDCu, func_0889FFDC, Void);
SHAPE15(0x088A17A8u, func_088A17A8, Void);
SHAPE15(0x089C48E4u, func_089C48E4, Void);
SHAPE15(0x08B1081Cu, func_08B1081C, Void);
SHAPE15(0x088C7684u, func_088C7684, Word);
SHAPE15(0x08AE3914u, func_08AE3914, Word);
SHAPE15(0x089A1A48u, func_089A1A48, Void);
SHAPE15(0x089A1990u, func_089A1990, Void);
SHAPE15(0x08AC2554u, func_08AC2554, Word);
SHAPE15(0x08B97610u, func_08B97610, Word);
SHAPE15(0x0880B9D8u, func_0880B9D8, Void);
SHAPE15(0x08922EB8u, func_08922EB8, Void);
SHAPE15(0x08929CD0u, func_08929CD0, Word);
SHAPE15(0x08B27198u, func_08B27198, Void);
SHAPE15(0x08B330E0u, func_08B330E0, Void);
