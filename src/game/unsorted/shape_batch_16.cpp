// shape_batch_16: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_16 {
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
} // namespace

// Writes a three-word GE texture-function command group into the list at +0x5C.
void func_08B5927C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = word(rt, self + 0xF8u);
    const u32 second = word(rt, self + 0xFCu);
    const u32 third = word(rt, self + 0x100u);
    u32 firstColour = word(rt, self + 0x104u);
    u32 secondColour = word(rt, self + 0x108u);
    u32 firstMode = first & 0xFu;
    if (first == 0u) {
        firstMode = 0xAu;
        firstColour = 0u;
    } else if (first == 1u) {
        firstColour = 0x00FFFFFFu;
        firstMode = 0xAu;
    }
    u32 secondMode = second & 0xFu;
    if (second == 0u) {
        secondMode = 0xAu;
        secondColour = 0u;
    } else if (second == 1u) {
        secondColour = 0x00FFFFFFu;
        secondMode = 0xAu;
    }
    const u32 list = word(rt, self + 0x5Cu);
    const u32 header = 0xDF000000u | ((third & 0x7u) << 8u) | (secondMode << 4u);
    put(rt, list, (header & ~0xFu) | (firstMode & 0xFu));
    u32 next = list + 4u;
    if (firstMode == 0xAu) {
        put(rt, list + 4u, 0xE0000000u | (firstColour & 0x00FFFFFFu));
        next = list + 8u;
    }
    u32 result = 0xE1000000u;
    if (secondMode == 0xAu) {
        result = 0xE1000000u | (secondColour & 0x00FFFFFFu);
        put(rt, next, result);
        next += 4u;
    }
    put(rt, self + 0x5Cu, next);
    ctx.gpr[2] = result;
}

// Calls a member-pointer getter for a float and an object, then tail-calls a member-pointer setter with both.
void func_08C38110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const GuestResult first = call_guest(rt, ctx, 0x08AA2898u, {ctx.gpr[8]}, {});
    ctx.gpr[2] = first.v0;
    ctx.gpr[3] = first.v1;
    const float value = first.f0;
    const u32 getAdjust = word(rt, self + 0x18u);
    const u32 base = word(rt, pointer);
    const u32 getEntry = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(getAdjust) >> 1);
    u32 getter = getEntry;
    if ((getAdjust & 1u) != 0u) {
        const u32 slot = word(rt, object) + getEntry;
        ctx.gpr[2] = slot;
        getter = word(rt, slot);
    }
    const u32 target = call(rt, ctx, getter, {object, getAdjust, getEntry, getter});
    const u32 setAdjust = word(rt, self + 0x20u);
    const u32 shift = static_cast<u32>(static_cast<s32>(setAdjust) >> 1);
    const u32 receiver = target + shift;
    u32 setter = 0u;
    ctx.gpr[2] = setAdjust & 1u;
    ctx.gpr[3] = shift;
    if ((setAdjust & 1u) != 0u) {
        const u32 entry = word(rt, self + 0x1Cu);
        const u32 slot = word(rt, receiver) + entry;
        ctx.gpr[3] = entry;
        ctx.gpr[2] = slot;
        setter = word(rt, slot);
    } else {
        setter = word(rt, self + 0x1Cu);
    }
    ctx.fpr[12] = value;
    gt::tail_call(ctx, setter, {receiver, target});
}

// Scales the integer at +0xF0 to seconds, hands it to four setters of one global object and finishes the screen setup.
void func_08ACF2D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const float seconds = psp_mul(static_cast<float>(static_cast<s32>(word(rt, self + 0xF0u))), std::bit_cast<float>(0x358637BDu));
    call(rt, ctx, 0x08ABF990u, {0x08D77204u});
    call(rt, ctx, 0x08ABF9B4u, {0x08D77204u});
    call_guest(rt, ctx, 0x08ABF924u, {0x08D77204u}, {seconds});
    call_guest(rt, ctx, 0x08ABF948u, {0x08D77204u}, {seconds});
    call_guest(rt, ctx, 0x08ABF96Cu, {0x08D77204u}, {seconds});
    call(rt, ctx, 0x08B5A2D4u);
    call(rt, ctx, 0x08ACF010u, {self});
    call(rt, ctx, 0x08ABFF20u, {0x08D771D0u, 0x08ABFC28u});
    call(rt, ctx, 0x08ACF12Cu, {self});
    call(rt, ctx, 0x08B2E2B8u, {0x320u});
    call(rt, ctx, 0x08B590D0u);
    gt::tail_call(ctx, 0x08B5A2E8u, {});
}

// Stores a clamped or flagged byte into a 6-wide table, the rule chosen by the request kind.
void func_08AE8118(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    const u32 kind = word(rt, request + 0x8u);
    u32 value = word(rt, request + 0xCu);
    const u32 row = word(rt, request + 0x4u);
    switch (kind) {
    case 0u:
        value = static_cast<s32>(value) < 0 ? 0u : static_cast<u32>(std::min(static_cast<s32>(value), 3));
        break;
    case 1u:
        value = static_cast<u32>(std::max(static_cast<s32>(value), 0));
        break;
    case 2u:
    case 3u:
    case 4u:
        put(rt, self + 0x98u, word(rt, self + 0x98u) | (1u << (row & 31u)));
        if (value == 0x7Fu) value = 0x80u;
        break;
    case 5u:
        put(rt, self + 0x9Cu, word(rt, self + 0x9Cu) | (1u << (row & 31u)));
        if (value == 0x7Fu) value = 0x80u;
        break;
    default:
        break;
    }
    const u32 slot = row * 6u + self + kind;
    rt.memory().store8(slot + 0x38u, static_cast<std::uint8_t>(value));
    ctx.gpr[2] = slot;
}

// Parses an entry (by id, or by name when the id is negative) and dispatches type 0x12; reports otherwise.
void func_08AEAA00(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), id);
    u32 found = 0u;
    if (static_cast<s32>(id) >= 0) {
        found = call(rt, ctx, 0x08ADC4E0u, {id, argument, frame.at(0x4u), frame.at(0x8u), frame.at(0xCu)});
    } else {
        ctx.gpr[8] = frame.at(0xCu);
        found = call(rt, ctx, 0x08ADC764u, {argument, frame.at(0x0u), frame.at(0x4u), frame.at(0x8u), frame.at(0xCu)});
    }
    if (found != 0u && word(rt, frame.at(0x4u)) == 0x12u) {
        call(rt, ctx, 0x08AEA91Cu, {word(rt, frame.at(0x0u)), word(rt, frame.at(0x8u))});
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91D20u, 0x2E6u, 0x08C91DCCu, argument});
    }
    ctx.gpr[2] = 0u;
}

// Builds a temporary resource from the object at +0x78, and stores one of its values at +0xB4.
void func_08974558(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A0FEC8u);
    call(rt, ctx, 0x08A5D438u, {frame.at(0x4u)});
    const u32 object = call(rt, ctx, 0x08A0F8C8u, {self});
    const u32 table = word(rt, object);
    const u32 made = call_indirect(rt, ctx, word(rt, table + 0x24u), {object});
    call(rt, ctx, 0x08A76724u, {frame.at(0x8u), self + 0x78u});
    call(rt, ctx, 0x08A7DA34u, {frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    call(rt, ctx, 0x08A75A88u, {frame.at(0x8u)});
    const u32 result = word(rt, frame.at(0x4u));
    if (result != 0u) {
        const u32 resultTable = word(rt, result);
        ctx.gpr[3] = resultTable;
        put(rt, self + 0xB4u, call_indirect(rt, ctx, word(rt, resultTable + 0x24u), {result}));
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
}
// func_08974558 with other constants:
void func_089A0980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A0FEC8u);
    call(rt, ctx, 0x08A5D438u, {frame.at(0x4u)});
    const u32 object = call(rt, ctx, 0x08A0F8C8u, {self});
    const u32 table = word(rt, object);
    const u32 made = call_indirect(rt, ctx, word(rt, table + 0x24u), {object});
    call(rt, ctx, 0x08A76724u, {frame.at(0x8u), self + 0x78u});
    call(rt, ctx, 0x08A7DA34u, {frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    call(rt, ctx, 0x08A75A88u, {frame.at(0x8u)});
    const u32 result = word(rt, frame.at(0x4u));
    if (result != 0u) {
        const u32 resultTable = word(rt, result);
        ctx.gpr[3] = resultTable;
        put(rt, self + 0xB4u, call_indirect(rt, ctx, word(rt, resultTable + 0x24u), {result}));
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
}
void func_089F7B14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A0FEC8u);
    call(rt, ctx, 0x08A5D438u, {frame.at(0x4u)});
    const u32 object = call(rt, ctx, 0x08A0F8C8u, {self});
    const u32 table = word(rt, object);
    const u32 made = call_indirect(rt, ctx, word(rt, table + 0x24u), {object});
    call(rt, ctx, 0x08A76724u, {frame.at(0x8u), self + 0x78u});
    call(rt, ctx, 0x08A7DA34u, {frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    call(rt, ctx, 0x08A75A88u, {frame.at(0x8u)});
    const u32 result = word(rt, frame.at(0x4u));
    if (result != 0u) {
        const u32 resultTable = word(rt, result);
        ctx.gpr[3] = resultTable;
        put(rt, self + 0xB4u, call_indirect(rt, ctx, word(rt, resultTable + 0x24u), {result}));
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
}
void func_08A04E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A0FEC8u);
    call(rt, ctx, 0x08A5D438u, {frame.at(0x4u)});
    const u32 object = call(rt, ctx, 0x08A0F8C8u, {self});
    const u32 table = word(rt, object);
    const u32 made = call_indirect(rt, ctx, word(rt, table + 0x24u), {object});
    call(rt, ctx, 0x08A76724u, {frame.at(0x8u), self + 0x78u});
    call(rt, ctx, 0x08A7DA34u, {frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    call(rt, ctx, 0x08A75A88u, {frame.at(0x8u)});
    const u32 result = word(rt, frame.at(0x4u));
    if (result != 0u) {
        const u32 resultTable = word(rt, result);
        ctx.gpr[3] = resultTable;
        put(rt, self + 0xB4u, call_indirect(rt, ctx, word(rt, resultTable + 0x24u), {result}));
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
}

// Static constructor/destructor pair: a0 = 1 builds the globals, a0 = 0 destroys them (a1 = 0xFFFF).
void func_08AC6C60(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (construct == 1u && priority == 0xFFFFu) {
        u32 entry = 0x08CFFD90u;
        do {
            put(rt, entry + 0x10u, 0u);
            put(rt, entry + 0x14u, 0u);
            entry += 0x1Cu;
        } while (entry != 0x08CFFE38u);
        call(rt, ctx, 0x08C3C230u, {0x08CFFD74u, 0x08CB4760u, 2u});
        call(rt, ctx, 0x08C3C1B4u, {0x08CFFD58u});
        gt::tail_call(ctx, 0x08B28DCCu, {0x08CFFD30u});
        return;
    }
    if (construct == 0u && priority == 0xFFFFu) {
        call(rt, ctx, 0x08B28DC4u, {0x08CFFD30u});
        call(rt, ctx, 0x08C3C274u, {0x08CFFD58u});
        gt::tail_call(ctx, 0x08C3C284u, {0x08CFFD74u});
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
}

// Destructor of an object with two vectors (32- and 16-byte elements); a1 is the object.
void func_08B896E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (self == 0u) return;
    call(rt, ctx, 0x08A5B9ECu, {self + 0x2D8u});
    call(rt, ctx, 0x08B891ACu, {word(rt, self + 0x23Cu), word(rt, self + 0x23Cu + 0x4u), frame.at(0x1u)});
    const u32 wide = word(rt, self + 0x23Cu);
    const u32 wideBytes = static_cast<u32>(static_cast<s32>(word(rt, self + 0x23Cu + 0x8u) - wide) >> 5) << 5u;
    ctx.gpr[2] = wide;
    ctx.gpr[5] = wideBytes;
    if (wide != 0u) call(rt, ctx, 0x08A5BC54u, {wide, wideBytes, 4u});
    call(rt, ctx, 0x08B891BCu, {word(rt, self + 0x230u), word(rt, self + 0x230u + 0x4u), frame.at(0x0u)});
    const u32 narrow = word(rt, self + 0x230u);
    const u32 narrowBytes = static_cast<u32>(static_cast<s32>(word(rt, self + 0x230u + 0x8u) - narrow) >> 4) << 4u;
    ctx.gpr[2] = narrow;
    if (narrow != 0u) call(rt, ctx, 0x08A5BC54u, {narrow, narrowBytes, 4u});
    call(rt, ctx, 0x08B64654u, {self});
}

// Queries a 64-bit time, adds a delay in milliseconds and submits a timed request to the object at +0x538.
void func_088ECBB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 delay = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, self);
    const u32 low = call_indirect(rt, ctx, word(rt, table + 0x18u), {self, 0u, second, third});
    const u32 high = ctx.gpr[3];
    const u32 ticks = delay * 1000u;
    const u32 sum = low + ticks;
    const u32 carry = sum < low ? 1u : 0u;
    const u32 queue = word(rt, self + 0x538u);
    put(rt, frame.at(0x0u), sum);
    put(rt, frame.at(0x4u), carry + high + static_cast<u32>(static_cast<s32>(ticks) >> 31));
    rt.memory().store16(frame.at(0xAu), static_cast<std::uint16_t>(first));
    rt.memory().store16(frame.at(0x8u), static_cast<std::uint16_t>(second));
    rt.memory().store8(frame.at(0xCu), static_cast<std::uint8_t>(third));
    const u32 queueTable = word(rt, queue);
    ctx.gpr[3] = queueTable;
    call_indirect(rt, ctx, word(rt, queueTable + 0xF4u), {queue, 0u, 0xFFFFFFFFu, 8u, frame.at(0x0u), 0x10u});
}

// Copies a buffer through a 4 KiB ring, flushing through the virtual at +0x120 each time it fills; returns the length.
void func_08A88C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 length = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    u32 done = 0u;
    if (length != 0u) {
        do {
            const u32 position = word(rt, self + 0x140u);
            u32 chunk = length - done;
            const u32 buffer = word(rt, self + 0x138u);
            if (!(chunk + position < 0x1000u)) chunk = 0x1000u - position;
            call(rt, ctx, 0x08B79A88u, {buffer + position, source + done, chunk});
            const u32 filled = chunk + word(rt, self + 0x140u);
            done += chunk;
            put(rt, self + 0x140u, filled);
            if (!(filled < 0x1000u)) {
                const u32 table = word(rt, self);
                const u32 flush = word(rt, table + 0x120u);
                ctx.gpr[2] = table;
                ctx.gpr[3] = flush;
                call(rt, ctx, flush, {self});
            }
        } while (done < length);
    }
    ctx.gpr[2] = done;
}

// Static initialiser: registers six name tables.
void func_08B188D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (construct != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (priority != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    call(rt, ctx, 0x08B2095Cu, {0x08D688B0u, 0x08C93130u, 7u});
    call(rt, ctx, 0x08B2095Cu, {0x08D688A8u, 0x08C930F0u, 8u});
    call(rt, ctx, 0x08B2095Cu, {0x08D688A0u, 0x08C930D0u, 4u});
    call(rt, ctx, 0x08B2095Cu, {0x08D68898u, 0x08C92F78u, 0x2Bu});
    call(rt, ctx, 0x08B2095Cu, {0x08D68890u, 0x08C92D20u, 0x4Bu});
    gt::tail_call(ctx, 0x08B2095Cu, {0x08D68888u, 0x08C92CC0u, 0xCu});
}

// Allocates and constructs an array of 0x440-byte elements plus a table of pointers, cleared.
void func_088AF108(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 bytes = count << 6u;
    const u32 first = call(rt, ctx, 0x08B6461Cu, {bytes});
    bytes += count << 10u;
    put(rt, self + 0xCu, first);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {bytes + 4u});
    put(rt, block, count);
    const u32 elements = block + 4u;
    if (count != 0u) {
        u32 element = elements;
        u32 index = 0u;
        do {
            call(rt, ctx, 0x088ABB20u, {element});
            index += 1u;
            element += 0x440u;
        } while (index != count);
    }
    put(rt, self + 0x10u, elements);
    const u32 pointers = call(rt, ctx, 0x08B6461Cu, {count << 2u});
    put(rt, self + 0x8u, pointers);
    rt.memory().store8(self + 0x20u, 1u);
    put(rt, self + 0x4u, count);
    ctx.gpr[2] = 1u;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 slot = 0u;
        do {
            const u32 base = word(rt, self + 0x8u);
            slot = (index << 2u) + base;
            index += 1u;
            put(rt, slot, 0u);
        } while (count != index);
        ctx.gpr[2] = slot;
    }
}

// Static initialiser: byte-swapped defaults (100, 500, 250) into a global block.
void func_088F0794(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    if (construct != 1u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (priority != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    const auto swapped = [](u32 value) { return ((value & 0x00FF00FFu) << 8u) | ((value >> 8u) & 0x00FF00FFu); };
    const std::uint16_t zero = static_cast<std::uint16_t>(swapped(0u));
    const std::uint16_t hundred = static_cast<std::uint16_t>(swapped(100u));
    const std::uint16_t fiveHundred = static_cast<std::uint16_t>(swapped(500u));
    const std::uint16_t twoFifty = static_cast<std::uint16_t>(swapped(250u));
    rt.memory().store16(0x08CDD652u, fiveHundred);
    rt.memory().store16(0x08CDD66Au, hundred);
    rt.memory().store16(0x08CDD6B6u, twoFifty);
    rt.memory().store16(0x08CDD6D8u, zero);
    rt.memory().store16(0x08CDD656u, zero);
    rt.memory().store16(0x08CDD65Cu, zero);
    rt.memory().store16(0x08CDD65Eu, hundred);
    rt.memory().store16(0x08CDD662u, zero);
    rt.memory().store16(0x08CDD664u, hundred);
    rt.memory().store16(0x08CDD668u, zero);
    rt.memory().store16(0x08CDD6BEu, zero);
    rt.memory().store16(0x08CDD6C0u, zero);
    rt.memory().store16(0x08CDD6C4u, zero);
    rt.memory().store16(0x08CDD6C6u, zero);
    rt.memory().store16(0x08CDD6CCu, zero);
    rt.memory().store16(0x08CDD6D2u, zero);
    rt.memory().store16(0x08CDD6D4u, zero);
    rt.memory().store16(0x08CDD6D6u, zero);
    ctx.gpr[2] = 0x08CE0000u;
}

// Calls a float getter of the script object and sets two values (1.0 and the result) on the target.
void func_089E11A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    call(rt, ctx, 0x089E1104u, {frame.at(0x0u)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7770u});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, word(rt, table + 0x54u), {object});
    const float value = ctx.fpr[0];
    const u32 target = word(rt, frame.at(0x0u));
    put_float(rt, frame.at(0xCu), 1.0f);
    put_float(rt, frame.at(0x10u), value);
    put(rt, frame.at(0x4u), 0u);
    put_float(rt, frame.at(0x8u), value);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA77A4u});
    call(rt, ctx, 0x089E0550u, {target, 0u, frame.at(0x4u)});
    const u32 again = word(rt, frame.at(0x0u));
    if (again == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA77A4u});
    call(rt, ctx, 0x089E0550u, {again, 1u, frame.at(0xCu)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}

// Notifies the object at +0x14 and replaces it with a new one, then resets the string at +0x18.
void func_08A70B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 held = self + 0x14u;
    const u32 old = word(rt, self + 0x14u);
    if (old != 0u) {
        const u32 table = word(rt, old);
        const u32 method = word(rt, table + 0x11Cu);
        ctx.gpr[2] = table;
        ctx.gpr[3] = method;
        call(rt, ctx, method, {old});
    }
    call(rt, ctx, 0x08A71E18u, {frame.at(0x8u), 0x08CF6ED8u});
    if (held != frame.at(0x8u)) call(rt, ctx, 0x08A5BAD8u, {held, word(rt, frame.at(0x8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    put(rt, frame.at(0x4u), 0x08D74FD0u + 0xCu);
    ctx.gpr[2] = 0x08D74FD0u + 0xCu;
    call(rt, ctx, 0x08B855E0u, {self + 0x18u, frame.at(0x4u)});
    const u32 text = word(rt, frame.at(0x4u));
    const u32 header = text - 0xCu;
    ctx.gpr[2] = text;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
}

// Unless busy, converts the argument to a string and passes it to the global object.
void func_08805444(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 busy = call(rt, ctx, 0x08B1A844u, {self});
    ctx.gpr[2] = 0x08CE0000u;
    if (busy != 0u) return;
    const u32 manager = word(rt, 0x08CE28A0u);
    if (manager == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97BF0u});
    const u32 holder = call(rt, ctx, 0x08A9BD30u, {manager});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97BF8u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), self, frame.at(0x1u)});
    call(rt, ctx, 0x08A7C194u, {object, frame.at(0x4u)});
    const u32 text = word(rt, frame.at(0x4u));
    const u32 header = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
}

// Script setter: converts the first argument to a string and assigns it to the destination.
void func_08808E60(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 arguments = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97FCCu});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, word(rt, table + 0xCu), {frame.at(0x4u), object});
    call(rt, ctx, 0x08808690u, {frame.at(0x8u), frame.at(0x4u)});
    if (destination != frame.at(0x8u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    const u32 text = word(rt, frame.at(0x4u));
    const u32 header = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
}

// Releases the child object and resets the three queues and the bit set of the object.
void func_088B1A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 child = word(rt, self + 0x330u);
    if (child != 0u) {
        const u32 table = word(rt, child);
        const u32 method = word(rt, table + 0x2Cu);
        ctx.gpr[2] = table;
        ctx.gpr[3] = method;
        call(rt, ctx, method, {child});
        put(rt, self + 0x330u, 0u);
    }
    call(rt, ctx, 0x088B40F8u, {self + 0x310u});
    const u32 count = word(rt, self + 0x2E0u);
    const u32 items = word(rt, self + 0x2DCu);
    put(rt, frame.at(0x4u), 0x088B4638u);
    put(rt, frame.at(0x8u), 0u);
    ctx.gpr[2] = 0x088B4638u;
    call(rt, ctx, 0x08BB0D40u, {items, items + (count << 10u), frame.at(0x4u)});
    const u32 low = ctx.gpr[2];
    const u32 high = ctx.gpr[3];
    const u32 pointerCount = word(rt, self + 0x2E8u);
    const u32 pointers = word(rt, self + 0x2E4u);
    put(rt, frame.at(0xCu), low);
    put(rt, frame.at(0x10u), high);
    put(rt, frame.at(0x20u), low);
    put(rt, frame.at(0x24u), high);
    put(rt, frame.at(0x0u), 0u);
    call(rt, ctx, 0x08BB0C78u, {pointers, pointers + (pointerCount << 2u), frame.at(0x0u)});
    const u32 bits = word(rt, self + 0x2F4u);
    const u32 first = word(rt, self + 0x2E4u);
    const u32 map = word(rt, self + 0x2F0u);
    put(rt, self + 0x2ECu, first);
    ctx.gpr[2] = first;
    call(rt, ctx, 0x08B36018u, {map, 0u, ((bits + 0x1Fu) >> 5u) << 2u});
    rt.memory().store8(self + 0x328u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
}

// If armed, seeds the 48-bit random generator (srand48 layout) and clears the pointer queue.
void func_088B2238(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    if (rt.memory().load8(self + 0x328u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 seed = word(rt, self + 0x2FCu);
    const u32 factorLow = word(rt, self + 0x300u);
    const u32 factorHigh = word(rt, self + 0x304u);
    const u32 upper = seed >> 16u;
    u32 low = (seed << 16u) | 0x330Eu;
    u32 high = upper;
    rt.memory().store8(self + 0x329u, 2u);
    ctx.gpr[2] = seed << 16u;
    ctx.gpr[3] = upper;
    if ((factorLow | factorHigh) != 0u) {
        low = call(rt, ctx, 0x08B708C4u, {low, upper, factorLow, factorHigh});
        high = ctx.gpr[3];
    }
    put(rt, self + 0x300u + 0x8u, low);
    put(rt, self + 0x300u + 0xCu, high);
    call(rt, ctx, 0x088B4080u, {self + 0x310u, 1u});
    const u32 end = word(rt, self + 0x2ECu);
    const u32 begin = word(rt, self + 0x2E4u);
    put(rt, frame.at(0x0u), 0x088B4938u);
    put(rt, frame.at(0x4u), 0u);
    ctx.gpr[2] = 0x088B4938u;
    call(rt, ctx, 0x08BB0C98u, {begin, end, frame.at(0x0u)});
    put(rt, frame.at(0x8u), ctx.gpr[2]);
    put(rt, frame.at(0xCu), ctx.gpr[3]);
    put(rt, frame.at(0x10u), ctx.gpr[2]);
    put(rt, frame.at(0x14u), ctx.gpr[3]);
}

// Advances the connection state: marks it, or sends the pending object to the sink at +0x538.
void func_088EB234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self);
    ctx.gpr[3] = table;
    if (call_indirect(rt, ctx, word(rt, table + 0x34u), {self}) != 0u) {
        if (word(rt, self + 0x530u) == 0u) put(rt, self + 0x530u, 3u);
        ctx.gpr[3] = 1u;
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 sink = word(rt, self + 0x538u);
    const u32 sinkTable = word(rt, sink);
    ctx.gpr[3] = sinkTable;
    if (call_indirect(rt, ctx, word(rt, sinkTable + 0x3Cu), {sink, word(rt, self + 0xA8u), flag}) == 0u) {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 target = word(rt, self + 0x538u);
    const u32 pending = word(rt, self + 0xA8u);
    const u32 targetTable = word(rt, target);
    const u32 send = word(rt, targetTable + 0x5Cu);
    ctx.gpr[2] = targetTable;
    const u32 data = call(rt, ctx, 0x08B08AC0u, {pending});
    const u32 size = call(rt, ctx, 0x088D4808u);
    call(rt, ctx, send, {target, data, size});
    put(rt, self + 0x574u, 0u);
    put(rt, self + 0x560u, 0u);
    put(rt, self + 0x564u, 0u);
    put(rt, self + 0x568u, 0u);
    put(rt, self + 0x570u, 0u);
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = 1u;
}

// Easing curve: base plus an exponential in-out step of height delta over t in [0, 1].
void func_089D6D8C(Runtime &rt, AllegrexContext &ctx) {
    const float t = ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float delta = ctx.fpr[14];
    GuestFrame frame(ctx, 0x20u);
    float result = base;
    if (t == 0.0f) {
        ctx.fpr[0] = result;
        return;
    }
    if (t == 1.0f) {
        result = base + delta;
    } else {
        const float doubled = t + t;
        const float shifted = doubled - 1.0f;
        const float half = psp_mul(delta, 0.5f);
        if (doubled < 1.0f) {
            const GuestResult power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(shifted, 10.0f)});
            ctx.gpr[2] = power.v0;
            ctx.gpr[3] = power.v1;
            result = base + psp_mul(half, power.f0);
        } else {
            const GuestResult power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(shifted, -10.0f)});
            ctx.gpr[2] = power.v0;
            ctx.gpr[3] = power.v1;
            result = base + psp_mul(half, 2.0f - power.f0);
        }
    }
    ctx.fpr[0] = result;
}

// Writes the GE scissor command pair: the intersection of two rectangles with the screen size.
void func_08B5965C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const auto half = [&](u32 offset) {
        return static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(self + offset)));
    };
    s32 left = half(0x130u);
    s32 top = half(0x132u);
    const s32 width = half(0x134u);
    const s32 height = half(0x136u);
    const s32 screenWidth = static_cast<s32>(rt.memory().load16(self + 0xB0u));
    const s32 screenHeight = static_cast<s32>(rt.memory().load16(self + 0xB2u));
    const u32 nested = rt.memory().load8(self + 0x148u);
    s32 right = std::min(left + width, screenWidth);
    s32 clippedTop = std::max(top, 0);
    s32 bottom = std::min(top + height, screenHeight);
    s32 clippedLeft = std::max(left, 0);
    if (nested != 0u) {
        const s32 innerLeft = half(0x140u);
        const s32 innerTop = half(0x142u);
        const s32 innerWidth = half(0x144u);
        const s32 innerHeight = half(0x146u);
        clippedLeft = std::max(clippedLeft, innerLeft);
        clippedTop = std::max(clippedTop, innerTop);
        right = std::min(right, innerLeft + innerWidth);
        bottom = std::min(bottom, innerTop + innerHeight);
    }
    u32 x0 = 0u;
    u32 y0 = 0u;
    u32 x1 = 0xFFFFFFFFu;
    u32 y1 = 0xFFFFFFFFu;
    if (!(right < clippedLeft) && !(bottom < clippedTop)) {
        y0 = static_cast<u32>(clippedTop);
        x0 = static_cast<u32>(clippedLeft);
        y1 = static_cast<u32>(bottom) - 1u;
        x1 = static_cast<u32>(right) - 1u;
    }
    const u32 list = word(rt, self + 0x5Cu);
    const u32 start = 0xD4000000u | ((y0 & 0x3FFu) << 10u) | (x0 & 0x3FFu);
    const u32 end = 0xD5000000u | ((y1 & 0x3FFu) << 10u) | (x1 & 0x3FFu);
    put(rt, list, start);
    put(rt, list + 4u, end);
    put(rt, self + 0x5Cu, list + 8u);
    ctx.gpr[2] = start;
    ctx.gpr[3] = end;
}

// Copy assignment: base class, then eight words and five one-bit flags.
void func_089E50C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0899AA68u, {self, source});
    if (source == 0u) return;
    u32 values[9];
    for (u32 index = 0u; index < 9u; ++index) values[index] = word(rt, source + 0x12Cu + index * 4u);
    for (u32 index = 0u; index < 9u; ++index) put(rt, self + 0x12Cu + index * 4u, values[index]);
    u32 bit = word(rt, source + 0x150u);
    u32 flags = (word(rt, self + 0x150u) & ~1u) | (bit & 1u);
    put(rt, self + 0x150u, flags);
    for (u32 position = 1u; position <= 4u; ++position) {
        bit = (word(rt, source + 0x150u) >> position) & 1u;
        flags = (flags & ~(1u << position)) | (bit << position);
        put(rt, self + 0x150u, flags);
    }
    ctx.gpr[2] = flags;
    ctx.gpr[3] = bit;
}

// Runs the lookup into a result record and returns a new three-word node from it, or an error code.
void func_08A4FF28(Runtime &rt, AllegrexContext &ctx) {
    const u32 query = ctx.gpr[5];
    const u32 status = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    call(rt, ctx, 0x08B10204u, {frame.at(0x40u), query, 1u});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, frame.at(offset), word(rt, frame.at(0x40u + offset)));
    if (word(rt, frame.at(0x0u)) != 0u) {
        put(rt, status, 0x80460005u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 node = call(rt, ctx, 0x08B62344u, {0xCu});
    put(rt, node, 0u);
    put(rt, node + 0x8u, 0u);
    put(rt, node + 0x4u, 0u);
    put(rt, node, word(rt, frame.at(0x20u)));
    put(rt, node + 0x8u, word(rt, frame.at(0x10u)));
    put(rt, status, 0u);
    ctx.gpr[2] = node;
}

// Static constructor/destructor: builds a table and a string (a0 = 1), releases the string (a0 = 0).
void func_08A6C258(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (construct == 1u && priority == 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        call(rt, ctx, 0x08A92114u, {0x08CFF34Cu, 0x08CB06ECu, 0x18u, 0x08A6BF48u, 0x08A6F4CCu, 0x08A6BF6Cu});
        call(rt, ctx, 0x08B85EB8u, {0x08CFF348u, 0x08C8EDDCu, frame.at(0x1u)});
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (construct != 0u || priority != 0xFFFFu) return;
    const u32 text = word(rt, 0x08CFF348u);
    const u32 header = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
}

// Fills a temporary 66 KiB block and turns it into a string assigned to the destination.
void func_08805EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10488u});
    call(rt, ctx, 0x08B36018u, {block, 0u, 0x10488u});
    call(rt, ctx, 0x08805D9Cu, {block});
    put(rt, frame.at(0x4u), word(rt, 0x08CE28E4u));
    call(rt, ctx, 0x08A53224u, {frame.at(0x8u), frame.at(0x4u)});
    const u32 object = word(rt, frame.at(0x8u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DCCu});
    call(rt, ctx, 0x08A52AB8u, {frame.at(0x0u), object, block, 0xFFFFFFFFu, 0x08805EF4u, 0u});
    if (destination != frame.at(0x0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
}

// Destructor of an object with three strings at +0x98 and one at +0x88; a1 is the object.
void func_08B96584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (self == 0u) return;
    const u32 first = self + 0x98u;
    u32 element = self + 0xBCu;
    if (first != 0u && first != element) {
        element -= 0xCu;
        bool more = true;
        do {
            const u32 text = word(rt, element + 0x8u);
            const u32 header = text - 0xCu;
            if (header != 0x08D75298u) {
                const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
                if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B93554u, {header, frame.at(0x1u)});
            }
            more = first != element;
            element -= 0xCu;
        } while (more);
    }
    const u32 name = word(rt, self + 0x88u);
    const u32 nameHeader = name - 0xCu;
    if (nameHeader != 0x08D75298u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {name - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B93554u, {nameHeader, frame.at(0x0u)});
    }
    call(rt, ctx, 0x08B64654u, {self});
}

// Script call: converts the first argument to a string and passes it to the widget at +0xE8.
void func_0880FC00(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 arguments = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    call(rt, ctx, 0x0880F0C0u, {frame.at(0x8u)});
    const u32 owner = word(rt, frame.at(0x8u));
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C986F4u});
    const u32 object = word(rt, arguments);
    const u32 widget = word(rt, owner + 0xE8u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C986DCu});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    call_indirect(rt, ctx, word(rt, table + 0xCu), {frame.at(0x4u), object});
    call(rt, ctx, 0x0880DE48u, {widget, word(rt, frame.at(0x4u))});
    const u32 text = word(rt, frame.at(0x4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
}

// Looks the object up for a1 and applies the string form of the first script argument to it.
void func_0882D3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 arguments = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xCu);
    ctx.gpr[2] = table;
    ctx.gpr[3] = method;
    call(rt, ctx, method, {frame.at(0x8u), object});
    call(rt, ctx, 0x088297A8u, {frame.at(0x4u), key});
    const u32 found = word(rt, frame.at(0x4u));
    if (found == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 target = call(rt, ctx, 0x088294D0u, {found});
    call(rt, ctx, 0x0885F43Cu, {target, word(rt, frame.at(0x8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    const u32 text = word(rt, frame.at(0x8u));
    const u32 header = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
}

// Static constructor: gives six singletons their vtables and fresh locks.
void func_0887CB50(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (construct != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    u32 object = call(rt, ctx, 0x08B9BFC0u);
    u32 lock = call(rt, ctx, 0x08B9BF48u);
    put(rt, object + 0x8u, lock);
    put(rt, object + 0x4u, 0x08CA00C0u);
    object = call(rt, ctx, 0x08B9ADA8u);
    lock = call(rt, ctx, 0x08B9BFC0u);
    put(rt, object + 0x8u, lock);
    put(rt, object + 0x4u, 0x08CA00CCu);
    object = call(rt, ctx, 0x08B9BFC0u);
    lock = call(rt, ctx, 0x08B9BF48u);
    put(rt, object + 0x8u, lock);
    put(rt, object + 0x4u, 0x08CA00C0u);
    object = call(rt, ctx, 0x08B9BED0u);
    lock = call(rt, ctx, 0x08B9BFC0u);
    put(rt, object + 0x8u, lock);
    put(rt, object + 0x4u, 0x08CA00E0u);
    ctx.gpr[2] = 0x08CA00E0u;
    object = call(rt, ctx, 0x08B9BE58u);
    lock = call(rt, ctx, 0x08B9BF48u);
    put(rt, object + 0x8u, lock);
    put(rt, object + 0x4u, 0x08CA00FCu);
    ctx.gpr[2] = 0x08CA00FCu;
    object = call(rt, ctx, 0x08B9BDE0u);
    lock = call(rt, ctx, 0x08B9BE58u);
    put(rt, object + 0x8u, lock);
    put(rt, object + 0x4u, 0x08CA00CCu);
}

// Resets the two strings at +0x14 and +0x18 (loading a default source when none) and refreshes the object.
void func_08A579FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 first = self + 0x14u;
    const u32 second = self + 0x18u;
    if (word(rt, self + 0x1Cu) == 0u) {
        call(rt, ctx, 0x08A76AA0u, {frame.at(0x8u)});
        call(rt, ctx, 0x08A56824u, {self, frame.at(0x8u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    }
    call(rt, ctx, 0x08A52AA8u, {frame.at(0x4u), 0x08CF6ED8u});
    if (first != frame.at(0x4u)) call(rt, ctx, 0x08A5BAD8u, {first, word(rt, frame.at(0x4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call(rt, ctx, 0x08A56000u, {frame.at(0x0u), 0x08CF6ED8u});
    if (second != frame.at(0x0u)) call(rt, ctx, 0x08A5BAD8u, {second, word(rt, frame.at(0x0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
    put(rt, self + 0x1Cu, 0u);
    call(rt, ctx, 0x08A77FF8u, {self});
}

// Static constructor/destructor of six globals.
void func_08805090(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (construct == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08AC92C4u, {0x08CE26B0u});
        call(rt, ctx, 0x08AC8C0Cu, {0x08CE26A4u});
        call(rt, ctx, 0x08ABA484u, {0x08CE2654u});
        call(rt, ctx, 0x08AC6A40u, {0x08CE2638u});
        call(rt, ctx, 0x08AC4510u, {0x08CE261Cu});
        gt::tail_call(ctx, 0x08AC858Cu, {0x08CE2600u, 0u});
        return;
    }
    if (construct != 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08AC85DCu, {0x08CE2600u});
    call(rt, ctx, 0x08AC45B0u, {0x08CE261Cu});
    call(rt, ctx, 0x08AC6AE0u, {0x08CE2638u});
    call(rt, ctx, 0x08ABA504u, {0x08CE2654u});
    call(rt, ctx, 0x08AC8C4Cu, {0x08CE26A4u});
    gt::tail_call(ctx, 0x08AC9304u, {0x08CE26B0u});
}

} // namespace shape_batch_16
} // namespace gt::game

#define SHAPE16(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_16::name, gt::ReturnKind::kind)

SHAPE16(0x08B5927Cu, func_08B5927C, Word);
SHAPE16(0x08C38110u, func_08C38110, Word);
SHAPE16(0x08ACF2D4u, func_08ACF2D4, Word);
SHAPE16(0x08AE8118u, func_08AE8118, Word);
SHAPE16(0x08AEAA00u, func_08AEAA00, Word);
SHAPE16(0x08974558u, func_08974558, Void);
SHAPE16(0x089A0980u, func_089A0980, Void);
SHAPE16(0x089F7B14u, func_089F7B14, Void);
SHAPE16(0x08A04E84u, func_08A04E84, Void);
SHAPE16(0x08AC6C60u, func_08AC6C60, Word);
SHAPE16(0x08B896E4u, func_08B896E4, Void);
SHAPE16(0x088ECBB0u, func_088ECBB0, Word);
SHAPE16(0x08A88C48u, func_08A88C48, Word);
SHAPE16(0x08B188D4u, func_08B188D4, Word);
SHAPE16(0x088AF108u, func_088AF108, Word);
SHAPE16(0x088F0794u, func_088F0794, Word);
SHAPE16(0x089E11A4u, func_089E11A4, Void);
SHAPE16(0x08A70B7Cu, func_08A70B7C, Void);
SHAPE16(0x08805444u, func_08805444, Word);
SHAPE16(0x08808E60u, func_08808E60, Word);
SHAPE16(0x088B1A90u, func_088B1A90, Word);
SHAPE16(0x088B2238u, func_088B2238, Word);
SHAPE16(0x088EB234u, func_088EB234, Word);
SHAPE16(0x089D6D8Cu, func_089D6D8C, Float);
SHAPE16(0x08B5965Cu, func_08B5965C, Word);
SHAPE16(0x089E50C0u, func_089E50C0, Word);
SHAPE16(0x08A4FF28u, func_08A4FF28, Word);
SHAPE16(0x08A6C258u, func_08A6C258, Word);
SHAPE16(0x08805EFCu, func_08805EFC, Void);
SHAPE16(0x08B96584u, func_08B96584, Void);
SHAPE16(0x0880FC00u, func_0880FC00, Void);
SHAPE16(0x0882D3E4u, func_0882D3E4, Word);
SHAPE16(0x0887CB50u, func_0887CB50, Word);
SHAPE16(0x08A579FCu, func_08A579FC, Word);
SHAPE16(0x08805090u, func_08805090, Word);
