// shape_batch_17: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_17 {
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

[[maybe_unused]] u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[maybe_unused]] s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
[[maybe_unused]] s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// Builds a temporary from a3, converts it through a virtual, drops the string it returned.
void func_08A2D764(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 holder = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    if (count <= 0) return;
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAC2A0u});
    const u32 method = word(rt, word(rt, object) + 0xCu);
    call_indirect(rt, ctx, method, {sp + 8u, object});
    call(rt, ctx, 0x08A2D338u, {sp + 4u, out});
    const u32 converted = word(rt, sp + 4u);
    if (converted == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAC2A8u});
    const u32 found = call(rt, ctx, 0x08A2D1B8u, {converted});
    call(rt, ctx, 0x08B09660u, {found, word(rt, sp + 8u)});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
    const u32 text = word(rt, sp + 8u);
    const u32 rep = text - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (rep != 0x08D74FD0u) {
        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, sp});
    }
}

// Walks a list of nodes and releases (or only visits) every valid id each node holds.
void func_08AE7F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 options = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 head = word(rt, owner + 0x1Cu);
    u32 flag = static_cast<s32>(word(rt, head + 8u)) < 0 ? 1u : 0u;
    u32 node = flag == 0u ? head : 0u;
    const u32 release = word(rt, options + 4u);
    while (node != 0u) {
        u32 count = byte_at(rt, node + 0x36u);
        if (static_cast<std::int8_t>(count) > 0) {
            s32 index = 0;
            u32 slot = node + 0x30u;
            do {
                const s32 id = signed_half(rt, slot + 8u);
                if (id >= 0) {
                    call(rt, ctx, 0x08AEF874u, {static_cast<u32>(id), 2u, 0u, 0u});
                    if (release != 0u) {
                        call(rt, ctx, 0x08AEF1A8u, {static_cast<u32>(signed_half(rt, slot + 8u))});
                        count = byte_at(rt, node + 0x36u);
                        rt.memory().store16(slot + 8u, 0xFFFFu);
                    } else {
                        count = byte_at(rt, node + 0x36u);
                    }
                }
                ++index;
                slot += 2u;
            } while (index < static_cast<std::int8_t>(count));
        }
        const u32 next = word(rt, node + 4u);
        flag = static_cast<s32>(word(rt, next + 8u)) < 0 ? 1u : 0u;
        node = flag != 0u ? 0u : next;
    }
    ctx.gpr[2] = flag;
}

// Reads a float pair through two member-function pointers and formats it into a string for a1.
void func_08BEBDF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(rt, word(rt, object) + pointer);
    const u32 first = call_indirect(rt, ctx, method, {object, pointer, base, delta});
    const u32 second_delta = word(rt, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(rt, word(rt, second) + word(rt, self + 0x1Cu));
    else
        target = word(rt, self + 0x1Cu);
    const u32 pair = call_indirect(rt, ctx, target, {second, first});
    put(rt, sp + 4u, word(rt, pair));
    put(rt, sp + 8u, word(rt, pair + 4u));
    call(rt, ctx, 0x08BE90D8u, {sp, sp + 4u});
    if (out != sp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}

// Evaluates two floats and hands them to a member-function pointer (tail call).
void func_08BFC0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[6];
    const u32 source = ctx.gpr[8];
    float first_value;
    float second_value;
    u32 target;
    u32 second;
    u32 object;
    {
        gt::GuestFrame frame(ctx, 0x20u);
        const GuestResult a = call_guest(rt, ctx, 0x08AA2898u, {source}, {});
        ctx.gpr[2] = a.v0;
        ctx.gpr[3] = a.v1;
        first_value = a.f0;
        const GuestResult b = call_guest(rt, ctx, 0x08AA2898u, {source + 4u}, {});
        ctx.gpr[2] = b.v0;
        ctx.gpr[3] = b.v1;
        second_value = b.f0;
        const u32 delta = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 pointer = word(rt, self + 0x14u);
        const u32 adjusted = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
        u32 method = pointer;
        if ((delta & 1u) != 0u) method = word(rt, word(rt, adjusted) + pointer);
        object = call_indirect(rt, ctx, method, {adjusted, delta, pointer, method});
        const u32 second_delta = word(rt, self + 0x20u);
        second = object + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
        if ((second_delta & 1u) != 0u) {
            const u32 entry = word(rt, second) + word(rt, self + 0x1Cu);
            target = word(rt, entry);
            ctx.gpr[2] = entry;
        } else {
            target = word(rt, self + 0x1Cu);
            ctx.gpr[2] = 0u;
        }
    }
    ctx.fpr[12] = first_value;
    ctx.fpr[13] = second_value;
    ctx.gpr[25] = target;
    gt::tail_call(ctx, target, {second, object});
}

// Converts an unsigned 64-bit tick count and a millisecond value to seconds and passes a request on.
void func_0888B980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const s32 milliseconds = static_cast<s32>(ctx.gpr[7]);
    const u32 extra = ctx.gpr[8];
    gt::GuestFrame frame(ctx, 0xB0u);
    const u32 sp = frame.at(0u);
    const float length = static_cast<float>(milliseconds) / 1000.0f;
    const u32 source = word(rt, self + 4u);
    put(rt, sp + 0x10u, extra);
    put(rt, sp + 0xCu, second);
    put(rt, sp + 8u, first);
    put(rt, sp, 0x13u);
    put_float(rt, sp + 0x14u, length);
    const u32 low = call(rt, ctx, 0x088D9C70u, {source, first, second, static_cast<u32>(milliseconds), extra});
    const u32 high = ctx.gpr[3];
    float ticks;
    if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {low, high, 0u, 0u})) > 0) {
        const GuestResult converted = call_guest(rt, ctx, 0x08B6EF68u, {low, high}, {});
        ctx.gpr[2] = converted.v0;
        ctx.gpr[3] = converted.v1;
        ticks = converted.f0;
    } else {
        const u32 half_low = (low & 1u) | ((high << 31) | (low >> 1));
        const u32 half_high = high >> 1;
        const GuestResult converted = call_guest(rt, ctx, 0x08B6EF68u, {half_low, half_high}, {});
        ctx.gpr[2] = converted.v0;
        ctx.gpr[3] = converted.v1;
        ticks = converted.f0 + converted.f0;
    }
    const float seconds = ticks / 1000.0f;
    const u32 sink = word(rt, self + 0x18u);
    put_float(rt, sp + 0x18u, seconds);
    call(rt, ctx, 0x088936A4u, {sink, sp});
}

// Looks a value up through two temporary handles and applies it to the first.
void func_08A087AC(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 key = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A08228u, {sp});
    call(rt, ctx, 0x08A03E58u, {sp + 4u, key});
    u32 value = 0xFFFFFFFFu;
    if (count >= 2) {
        const u32 object = word(rt, key + 4u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90B8u});
        const u32 table = word(rt, object);
        value = call_indirect(rt, ctx, word(rt, table + 0x3Cu), {object});
    }
    const u32 target = word(rt, sp);
    u32 source = word(rt, sp + 4u);
    if (target == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CA90C0u});
        source = word(rt, sp + 4u);
    }
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90F8u});
    call(rt, ctx, 0x08A086B0u, {target, source + 0x20u, value});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}

// Wildcard match of a string against a pattern with '*' and '?'; recursive.
void func_08AD8AF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pattern = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x10u);
    const s32 symbol = signed_byte(rt, pattern);
    u32 matched = 0u;
    if (symbol == 0x2A) {
        if (call(rt, ctx, 0x08AD8AF0u, {pattern + 1u, text}) != 0u) {
            matched = 1u;
        } else if (signed_byte(rt, text) != 0) {
            if (call(rt, ctx, 0x08AD8AF0u, {pattern, text + 1u}) != 0u) matched = 1u;
        }
    } else if (symbol == 0) {
        matched = static_cast<u32>(signed_byte(rt, text)) < 1u ? 1u : 0u;
    } else if (symbol == 0x3F) {
        if (signed_byte(rt, text) != 0)
            matched = call(rt, ctx, 0x08AD8AF0u, {pattern + 1u, text + 1u}) != 0u ? 1u : 0u;
    } else if (symbol == signed_byte(rt, text)) {
        matched = call(rt, ctx, 0x08AD8AF0u, {pattern + 1u, text + 1u}) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = matched;
}

// Walks a list of nodes and updates every valid id of the nodes of one kind.
void func_08AE832C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 options = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 head = word(rt, owner + 0x1Cu);
    const u32 fourth = word(rt, options + 0xCu);
    const u32 kind = word(rt, options + 4u);
    u32 flag = static_cast<s32>(word(rt, head + 8u)) < 0 ? 1u : 0u;
    u32 node = flag == 0u ? head : 0u;
    const u32 third = word(rt, options + 8u);
    while (node != 0u) {
        if (word(rt, node + 8u) == kind) {
            u32 count = byte_at(rt, node + 0x36u);
            if (static_cast<std::int8_t>(count) > 0) {
                s32 index = 0;
                u32 slot = node + 0x38u;
                do {
                    const s32 id = signed_half(rt, slot);
                    ++index;
                    slot += 2u;
                    if (id >= 0) {
                        call(rt, ctx, 0x08AEF874u, {static_cast<u32>(id), 7u, third, fourth});
                        count = byte_at(rt, node + 0x36u);
                    }
                } while (index < static_cast<std::int8_t>(count));
            }
        }
        const u32 next = word(rt, node + 4u);
        flag = static_cast<s32>(word(rt, next + 8u)) < 0 ? 1u : 0u;
        node = flag != 0u ? 0u : next;
    }
    ctx.gpr[2] = flag;
}

// __push_heap over (unsigned low, signed high) keys: sift the value up from the hole.
void func_08C3E2A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    s32 hole = static_cast<s32>(ctx.gpr[5]);
    const s32 top = static_cast<s32>(ctx.gpr[6]);
    const u32 low = ctx.gpr[8];
    const s32 high = static_cast<s32>(ctx.gpr[9]);
    s32 parent = static_cast<s32>(static_cast<u32>(hole) - 1u) / 2;
    while (top < hole) {
        const u32 from = first + (static_cast<u32>(parent) << 3);
        const s32 parent_high = static_cast<s32>(word(rt, from + 4u));
        if (!(high < parent_high)) {
            if (parent_high != high) break;
            if (!(low < word(rt, from))) break;
        }
        const u32 moved_high = word(rt, from + 4u);
        const u32 moved_low = word(rt, from);
        const u32 to = first + (static_cast<u32>(hole) << 3);
        put(rt, to, moved_low);
        put(rt, to + 4u, moved_high);
        hole = parent;
        parent = static_cast<s32>(static_cast<u32>(parent) - 1u) / 2;
    }
    const u32 slot = first + (static_cast<u32>(hole) << 3);
    put(rt, slot, low);
    put(rt, slot + 4u, static_cast<u32>(high));
    ctx.gpr[2] = slot;
}

// Stores a pair in entry `index` (0x30 bytes) and mirrors it to linked neighbours of another type.
void func_089756C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    s32 index = static_cast<s32>(ctx.gpr[5]);
    const u32 source = ctx.gpr[6];
    const u32 offset = static_cast<u32>(index) * 0x30u;
    const u32 entry = word(rt, self + 0xA8u) + offset;
    put(rt, entry + 0x28u, word(rt, source));
    put(rt, entry + 0x2Cu, word(rt, source + 4u));
    const s32 following = static_cast<s32>(static_cast<u32>(index) + 1u);
    u32 base = word(rt, self + 0xA8u);
    const u32 type = word(rt, offset + base + 8u);
    --index;
    if (type == 1u && index >= 0) {
        const u32 previous = base + static_cast<u32>(index) * 0x30u;
        if (word(rt, previous + 8u) == 0u) {
            put(rt, previous + 0x28u, word(rt, source));
            put(rt, previous + 0x2Cu, word(rt, source + 4u));
        }
    }
    base = word(rt, self + 0xA8u);
    if (word(rt, offset + base + 8u) != 0u) {
        ctx.gpr[2] = offset + base;
        return;
    }
    const u32 end = word(rt, self + 0xACu);
    const u32 next = base + static_cast<u32>(following) * 0x30u;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - base) >> 4) * 0xAAAAAAABu);
    if (following < count && word(rt, next + 8u) == 1u) {
        put(rt, next + 0x28u, word(rt, source));
        put(rt, next + 0x2Cu, word(rt, source + 4u));
    }
    ctx.gpr[2] = 1u;
}

// Fetches a string through a virtual, converts it and assigns it to the output string.
void func_08A724B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    call(rt, ctx, 0x08A71E70u, {sp + 4u});
    const u32 object = word(rt, sp + 4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0A94u});
    const u32 table = word(rt, object);
    call_indirect(rt, ctx, word(rt, table + 0x108u), {sp + 8u, object});
    call(rt, ctx, 0x08A6D2D4u, {sp + 0xCu, sp + 8u});
    if (out != sp + 0xCu) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp + 0xCu)});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0xCu});
    const u32 text = word(rt, sp + 8u);
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, sp});
    }
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
}

// Splits a path-like string piece by piece until nothing is left; logs when the pool is missing.
void func_08AEA91C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    u32 current = call(rt, ctx, 0x08ADC0F8u, {first, second});
    if (current != 0u) {
        for (;;) {
            const u32 next = call(rt, ctx, 0x08AEAB24u, {current, sp, 2u, 0x08C91DA4u, 0x08C91DA8u, 0x08C91D1Cu});
            if (signed_byte(rt, next) == 0 && signed_byte(rt, sp) == 0) break;
            call(rt, ctx, 0x08AEA378u, {current});
            current = next;
        }
        ctx.gpr[2] = 1u;
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91D20u, 0x2C3u, 0x08C91DACu, first, second});
    ctx.gpr[2] = 0u;
}

// Spreads a 16-word block into registers and stack slots for the sixteen-element constructor.
void func_08B50C8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x50u);
    const u32 sp = frame.at(0u);
    float values[16];
    for (u32 i = 0u; i < 16u; ++i) values[i] = float_at(rt, source + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put(rt, sp + i * 4u, self + 0x20u + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put_float(rt, sp + 0x20u + i * 4u, values[8u + i]);
    for (u32 i = 0u; i < 8u; ++i) ctx.fpr[i] = values[8u + i];
    ctx.gpr[2] = self + 0x20u;  // v0 and v1 go into the call as the address registers they were
    ctx.gpr[3] = self + 0x24u;
    const GuestResult result = call_guest(
        rt, ctx, 0x08B50EFCu,
        {self, self + 4u, self + 8u, self + 0xCu, self + 0x10u, self + 0x14u, self + 0x18u, self + 0x1Cu},
        {values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7]});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Reads a value through two member-function pointers, formats it into a string for a1.
void func_08BF8490(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(rt, word(rt, object) + pointer);
    const u32 first = call_indirect(rt, ctx, method, {object, pointer, base, delta});
    const u32 second_delta = word(rt, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(rt, word(rt, second) + word(rt, self + 0x1Cu));
    else
        target = word(rt, self + 0x1Cu);
    const u32 value = call_indirect(rt, ctx, target, {second, first});
    call(rt, ctx, 0x08A76ABCu, {sp, value});
    call(rt, ctx, 0x08BF7C60u, {sp + 4u, sp});
    if (out != sp + 4u) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp + 4u)});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}
// func_08BF8490 with other constants:
void func_08BFDC6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(rt, word(rt, object) + pointer);
    const u32 first = call_indirect(rt, ctx, method, {object, pointer, base, delta});
    const u32 second_delta = word(rt, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(rt, word(rt, second) + word(rt, self + 0x1Cu));
    else
        target = word(rt, self + 0x1Cu);
    const u32 value = call_indirect(rt, ctx, target, {second, first});
    call(rt, ctx, 0x08A76ABCu, {sp, value});
    call(rt, ctx, 0x08BF7C60u, {sp + 4u, sp});
    if (out != sp + 4u) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp + 4u)});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}

// Reads a value through two member-function pointers, formats it with a temporary into a1.
void func_08C13628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(rt, word(rt, object) + pointer);
    const u32 first = call_indirect(rt, ctx, method, {object, pointer, base, delta});
    const u32 second_delta = word(rt, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(rt, word(rt, second) + word(rt, self + 0x1Cu));
    else
        target = word(rt, self + 0x1Cu);
    const u32 value = call_indirect(rt, ctx, target, {second, first});
    call(rt, ctx, 0x089FA280u, {sp + 4u, value});
    call(rt, ctx, 0x08C0C384u, {sp, sp + 4u});
    if (out != sp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
    call(rt, ctx, 0x08A5B9ECu, {sp});
    call(rt, ctx, 0x089F9B74u, {sp + 4u});
}

// Builds a request from a1, lets the owner's sink fill it and stores the answer in a2.
void func_08C32088(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    call(rt, ctx, 0x08C319D8u, {request, sp});
    call(rt, ctx, 0x08A950D0u, {sp + 4u, 0u, word(rt, sp), 0x10u});
    const u32 buffer = word(rt, sp + 4u);
    const u32 sink = word(rt, request + 4u);
    const u32 data = word(rt, buffer + 0x14u);
    const u32 length = word(rt, sp);
    if (sink == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    const u32 table = word(rt, sink);
    call_indirect(rt, ctx, word(rt, table + 0x110u), {sink, data, length});
    const u32 current = word(rt, out);
    if (current != 0u) {
        const u32 vtable = word(rt, current);
        call_indirect(rt, ctx, word(rt, vtable + 0xF4u), {current, sp + 4u});
    } else {
        ctx.gpr[2] = 0u;
        if (out != sp + 4u) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp + 4u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
}

// Updates the fade of an effect and answers whether it has finished.
void func_08835218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x20u);
    if ((word(rt, self + 0x60u) & 0x40000u) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 source = word(rt, self + 0x7Cu);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B580u});
    const u32 channel = call(rt, ctx, 0x088294D0u, {source});
    const u32 mode = byte_at(rt, self + 0x81u);
    const float time = float_at(rt, self + 0x84u);
    const GuestResult set = call_guest(rt, ctx, 0x0885F068u, {channel, mode}, {time});
    ctx.gpr[2] = set.v0;
    ctx.gpr[3] = set.v1;
    const GuestResult progress = call_guest(rt, ctx, 0x0885F07Cu, {channel}, {});
    ctx.gpr[2] = progress.v0;
    ctx.gpr[3] = progress.v1;
    const u32 target = word(rt, self + 0x78u);
    const float remaining = 1.0f - progress.f0;
    if (target != 0u) {
        const GuestResult applied = call_guest(rt, ctx, 0x08967538u, {target}, {remaining});
        ctx.gpr[2] = applied.v0;
        ctx.gpr[3] = applied.v1;
    }
    u32 done = 0u;
    if (byte_at(rt, self + 0x80u) == 0u) {
        if (byte_at(rt, self + 0x81u) != 0u)
            done = remaining <= 0.0f ? 1u : 0u;
        else
            done = 1.0f <= remaining ? 1u : 0u;
    }
    ctx.gpr[2] = done;
}

// Registers the object a list entry names when its name matches one of three.
void func_08879A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    call(rt, ctx, 0x08AB85F0u, {sp + 4u});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {sp + 4u});
    if (static_cast<s32>(word(rt, sp + 0xCu)) > 0) {
        const u32 item = call(rt, ctx, 0x088756F0u, {self, 0u, key});
        if (item != 0u) {
            bool named = call(rt, ctx, 0x0886A950u, {item, 0x08CA008Cu}) != 0u;
            if (!named) named = call(rt, ctx, 0x0886A950u, {item, 0x08CA0088u}) != 0u;
            if (!named) named = call(rt, ctx, 0x0886A950u, {item, 0x08CA0094u}) != 0u;
            if (named) call(rt, ctx, 0x0886B2E8u, {word(rt, self), item});
        }
    }
    const u32 text = word(rt, sp + 4u);
    const u32 rep = text - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    if (rep != 0x08D75298u) {
        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (left <= 0) call(rt, ctx, 0x08B93554u, {rep, sp});
    }
}

// Runs the two hooks of a pair-of-elements operation (first called, second tail called).
void func_088A1444(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 table = ctx.gpr[6];
    const float amount = ctx.fpr[12];
    u32 hook;
    u32 data = 0u;
    {
        gt::GuestFrame frame(ctx, 0x20u);
        const u32 ids = word(rt, table + 0x10u);
        const u32 base = word(rt, table + 8u);
        const u32 first_offset = static_cast<u32>(signed_half(rt, first * 2u + ids)) * 0x430u;
        const u32 second_id = second * 2u + ids;
        u32 other = 0u;
        if (second != 0xFFFFFFFFu) other = base + static_cast<u32>(signed_half(rt, second_id)) * 0x430u;
        const u32 element = base + first_offset;
        const u32 before = word(rt, table + 0x24u);
        ctx.gpr[2] = before;
        if (before != 0u) {
            const u32 user = word(rt, table + 0x28u);
            ctx.fpr[12] = amount;
            call_indirect(rt, ctx, before, {first, second, element, other, user, base}, {amount});
        } else {
            ctx.gpr[6] = element;
            ctx.gpr[7] = other;
            ctx.gpr[8] = second_id;
        }
        hook = word(rt, table + 0x2Cu);
        if (hook != 0u) data = word(rt, table + 0x30u);
    }
    ctx.fpr[12] = amount;
    if (hook != 0u) {
        ctx.gpr[25] = hook;
        gt::tail_call(ctx, hook, {first, second, data});
    }
}

// Like func_089756C0 for the pair at +0x20, with the neighbour types swapped.
void func_089755D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    s32 index = static_cast<s32>(ctx.gpr[5]);
    const u32 source = ctx.gpr[6];
    const u32 offset = static_cast<u32>(index) * 0x30u;
    const u32 entry = word(rt, self + 0xA8u) + offset;
    put(rt, entry + 0x20u, word(rt, source));
    put(rt, entry + 0x24u, word(rt, source + 4u));
    const s32 following = static_cast<s32>(static_cast<u32>(index) + 1u);
    u32 base = word(rt, self + 0xA8u);
    const u32 type = word(rt, offset + base + 8u);
    --index;
    if (type == 0u && index >= 0) {
        const u32 previous = base + static_cast<u32>(index) * 0x30u;
        if (word(rt, previous + 8u) == 1u) {
            put(rt, previous + 0x20u, word(rt, source));
            put(rt, previous + 0x24u, word(rt, source + 4u));
        }
    }
    base = word(rt, self + 0xA8u);
    ctx.gpr[2] = offset + base;
    if (word(rt, offset + base + 8u) != 1u) return;
    const u32 end = word(rt, self + 0xACu);
    const u32 next = base + static_cast<u32>(following) * 0x30u;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - base) >> 4) * 0xAAAAAAABu);
    ctx.gpr[2] = 0xAAAAAAABu;
    if (following < count) {
        const u32 next_type = word(rt, next + 8u);
        ctx.gpr[2] = next_type;
        if (next_type == 0u) {
            put(rt, next + 0x20u, word(rt, source));
            put(rt, next + 0x24u, word(rt, source + 4u));
        }
    }
}

// Forwards a message of kind 1 or 2 to the handler of its target.
void func_089976AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = ctx.gpr[5];
    const u32 kind = ctx.gpr[6];
    const u32 message = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    if (kind == 1u) {
        call(rt, ctx, 0x08996570u, {sp + 4u, second, kind, message});
        const u32 handler = word(rt, sp + 4u);
        if (handler == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA43BCu});
        call(rt, ctx, 0x08997034u, {handler, message, 0u});
        call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
        return;
    }
    ctx.gpr[2] = 2u;
    if (kind != 2u) return;
    call(rt, ctx, 0x08996570u, {sp, second, kind, message});
    const u32 handler = word(rt, sp);
    if (handler == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA43BCu});
    const u32 object = word(rt, message + 4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA42E0u});
    const u32 table = word(rt, object);
    const u32 value = call_indirect(rt, ctx, word(rt, table + 0x30u), {object});
    call(rt, ctx, 0x08997034u, {handler, message, value});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}

// Destructor thunk entry (this - 0x18): releases the three members and the base.
void func_08BBB540(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0x18u;
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    put(rt, self, 0x08CC3F68u);
    put(rt, self + 4u, 0x08CC3FA0u);
    put(rt, self + 0x18u, 0x08CC3FBCu);
    if (self + 0x1Cu != 0u) {
        u32 slot = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left, slot -= 0xCu) {
            const u32 begin = word(rt, slot);
            const u32 end = word(rt, slot + 4u);
            call(rt, ctx, 0x08BBAE24u, {begin, end, sp});
            const u32 storage = word(rt, slot);
            if (storage != 0u) call(rt, ctx, 0x08B35254u, {storage});
        }
    }
    put(rt, self + 0x18u, 0x08CC4040u);
    put(rt, self + 4u, 0x08CC4020u);
    put(rt, self, 0x08CC1730u);
    call(rt, ctx, 0x08AF20E8u, {self});
}

// Destructor thunk entry (this - 0xC): drops the shared count, then restores the base vtables.
void func_08BC2214(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0xCu;
    gt::GuestFrame frame(ctx, 0x10u);
    const u32 shared = word(rt, self + 0x14u);
    put(rt, self, 0x08CC4200u);
    put(rt, self + 8u, 0x08CC4250u);
    put(rt, self + 0xCu, 0x08CC4264u);
    if (shared != 0u) {
        const u32 uses = word(rt, shared + 4u);
        put(rt, shared + 4u, uses - 1u);
        if (uses == 1u) {
            const u32 table = word(rt, shared);
            call_indirect(rt, ctx, word(rt, table + 8u), {shared});
            const u32 weaks = word(rt, shared + 8u);
            put(rt, shared + 8u, weaks - 1u);
            if (weaks == 1u) {
                const u32 again = word(rt, shared);
                call_indirect(rt, ctx, word(rt, again + 0xCu), {shared});
            }
        }
    }
    put(rt, self, 0x08CBF518u);
    put(rt, self + 0xCu, 0x08CBF560u);
    put(rt, self + 8u, 0x08CBF548u);
    ctx.gpr[2] = 0x08CBF548u;
}

// Deleting form of the destructor thunk (this - 0xC): as above, then frees the object.
void func_08BC22FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0xCu;
    {
        gt::GuestFrame frame(ctx, 0x10u);
        const u32 shared = word(rt, self + 0x14u);
        put(rt, self, 0x08CC4200u);
        put(rt, self + 8u, 0x08CC4250u);
        put(rt, self + 0xCu, 0x08CC4264u);
        if (shared != 0u) {
            const u32 uses = word(rt, shared + 4u);
            put(rt, shared + 4u, uses - 1u);
            if (uses == 1u) {
                const u32 table = word(rt, shared);
                call_indirect(rt, ctx, word(rt, table + 8u), {shared});
                const u32 weaks = word(rt, shared + 8u);
                put(rt, shared + 8u, weaks - 1u);
                if (weaks == 1u) {
                    const u32 again = word(rt, shared);
                    call_indirect(rt, ctx, word(rt, again + 0xCu), {shared});
                }
            }
        }
        put(rt, self + 0xCu, 0x08CBF560u);
        put(rt, self + 8u, 0x08CBF548u);
        put(rt, self, 0x08CBF518u);
        ctx.gpr[2] = 0x08CBF548u;
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Reads a float and passes it through two member-function pointers into a string for a1.
void func_08BF28C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const u32 source = ctx.gpr[8];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    const GuestResult read = call_guest(rt, ctx, 0x08AA2898u, {source}, {});
    ctx.gpr[2] = read.v0;
    ctx.gpr[3] = read.v1;
    const float amount = read.f0;
    const u32 delta = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(rt, word(rt, object) + pointer);
    const u32 first = call_indirect(rt, ctx, method, {object, delta, pointer, method});
    const u32 second_delta = word(rt, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(rt, word(rt, second) + word(rt, self + 0x1Cu));
    else
        target = word(rt, self + 0x1Cu);
    ctx.fpr[12] = amount;
    const u32 value = call_indirect(rt, ctx, target, {second, first}, {amount}).v0;
    call(rt, ctx, 0x08B8C564u, {sp, value});
    if (out != sp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}

// Clears slot `index` of a 56-byte-entry table and counts the live entries down.
void func_0887B1F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 counter;
    {
        gt::GuestFrame frame(ctx, 0x10u);
        if (index >= 0) {
            const u32 slot = static_cast<u32>(index) * 56u + self;
            const u32 child = word(rt, slot + 0x60u);
            if (child != 0u) {
                const u32 table = word(rt, child);
                call_indirect(rt, ctx, word(rt, table + 0xD0u), {child, static_cast<u32>(index)});
            }
            const u32 owner = word(rt, self);
            if (owner != 0u) {
                const u32 table = word(rt, owner);
                call_indirect(rt, ctx, word(rt, table + 0x28u), {owner, static_cast<u32>(index)});
                call(rt, ctx, 0x088A23ECu, {word(rt, self), static_cast<u32>(index)});
            }
            const u32 bits = self + 0x28u + static_cast<u32>((index >> 5) * 4);
            put(rt, bits, word(rt, bits) & ~(1u << (static_cast<u32>(index) & 31u)));
            const u32 packed = word(rt, self + 0x24u);
            const u32 live = static_cast<u32>(static_cast<s32>(packed << 2) >> 2) - 1u;
            counter = (packed & 0xC0000000u) | (live & 0x3FFFFFFFu);
            put(rt, self + 0x24u, counter);
        } else {
            counter = word(rt, self + 0x24u);
        }
    }
    ctx.gpr[2] = counter << 2;
    if (static_cast<s32>(counter << 2) <= 0) gt::tail_call(ctx, 0x0887B0DCu, {self});
}

// Static constructors and destructors of one translation unit.
void func_089C4CD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    if (initialize == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority != 0xFFFFu) return;
        {
            gt::GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08A92114u,
                 {0x08CF4E7Cu, 0x08CA630Cu, 0x80u, 0x089C40ACu, 0x089C79E4u, 0x089C40D0u});
            call(rt, ctx, 0x08B28DCCu, {0x08CF4E98u});
            call(rt, ctx, 0x08A92114u,
                 {0x08CF4E64u, 0x08CA6318u, 0x4D0u, 0x089C410Cu, 0x089C85A0u, 0x089C4130u});
        }
        gt::tail_call(ctx, 0x08A92114u,
                      {0x08CF4E4Cu, 0x08CA632Cu, 0x260u, 0x089C4560u, 0x089C8674u, 0x089C4584u});
        return;
    }
    ctx.gpr[2] = 1u;
    if (initialize != 0u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    gt::tail_call(ctx, 0x08B28DC4u, {0x08CF4E98u});
}

// Builds a display string from two properties of an object and assigns it to the output.
void func_08A20424(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 context = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 formatter = call(rt, ctx, 0x08AC32A4u, {out, context, key});
    call(rt, ctx, 0x08A76ABCu, {sp + 4u, key});
    u32 object = word(rt, sp + 4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA6B4u});
    u32 table = word(rt, object);
    const u32 name = call_indirect(rt, ctx, word(rt, table + 0xDCu), {object, 0u});
    object = word(rt, sp + 4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA6B4u});
    table = word(rt, object);
    const u32 extra = call_indirect(rt, ctx, word(rt, table + 0xD8u), {object});
    const u32 text = call(rt, ctx, 0x08AC416Cu, {formatter, name, extra});
    call(rt, ctx, 0x08A97A6Cu, {sp, text});
    if (out != sp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
    call(rt, ctx, 0x08A5B9ECu, {sp});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
}

// Destructor thunk entry (this - 0x18), deleting form: releases the members and frees the object.
void func_08BBB450(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0x18u;
    gt::GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    put(rt, self, 0x08CC3F68u);
    put(rt, self + 4u, 0x08CC3FA0u);
    put(rt, self + 0x18u, 0x08CC3FBCu);
    if (self + 0x1Cu != 0u) {
        u32 slot = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left, slot -= 0xCu) {
            const u32 begin = word(rt, slot);
            const u32 end = word(rt, slot + 4u);
            call(rt, ctx, 0x08BBAE24u, {begin, end, sp});
            const u32 storage = word(rt, slot);
            if (storage != 0u) call(rt, ctx, 0x08B35254u, {storage});
        }
    }
    put(rt, self + 0x18u, 0x08CC4040u);
    put(rt, self + 4u, 0x08CC4020u);
    put(rt, self, 0x08CC1730u);
    call(rt, ctx, 0x08AF20E8u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

// Entry that only forwards to the function at 0x08805184 with (0, 0xFFFF).
void func_0880522C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08805184u, {0u, 0xFFFFu});
}

} // namespace shape_batch_17
} // namespace gt::game

#define SHAPE17(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_17::name, gt::ReturnKind::kind)

SHAPE17(0x08A2D764u, func_08A2D764, Word);
SHAPE17(0x08AE7F3Cu, func_08AE7F3C, Word);
SHAPE17(0x08BEBDF0u, func_08BEBDF0, Word);
SHAPE17(0x08BFC0C4u, func_08BFC0C4, Word);
SHAPE17(0x0888B980u, func_0888B980, Word);
SHAPE17(0x08A087ACu, func_08A087AC, Word);
SHAPE17(0x08AD8AF0u, func_08AD8AF0, Word);
SHAPE17(0x08AE832Cu, func_08AE832C, Word);
SHAPE17(0x08C3E2A0u, func_08C3E2A0, Word);
SHAPE17(0x089756C0u, func_089756C0, Word);
SHAPE17(0x08A724B4u, func_08A724B4, Word);
SHAPE17(0x08AEA91Cu, func_08AEA91C, Word);
SHAPE17(0x08B50C8Cu, func_08B50C8C, Word);
SHAPE17(0x08BF8490u, func_08BF8490, Word);
SHAPE17(0x08BFDC6Cu, func_08BFDC6C, Word);
SHAPE17(0x08C13628u, func_08C13628, Word);
SHAPE17(0x08C32088u, func_08C32088, Word);
SHAPE17(0x08835218u, func_08835218, Word);
SHAPE17(0x08879A18u, func_08879A18, Word);
SHAPE17(0x088A1444u, func_088A1444, Word);
SHAPE17(0x089755D8u, func_089755D8, Word);
SHAPE17(0x089976ACu, func_089976AC, Word);
SHAPE17(0x08BBB540u, func_08BBB540, Word);
SHAPE17(0x08BC2214u, func_08BC2214, Word);
SHAPE17(0x08BC22FCu, func_08BC22FC, Word);
SHAPE17(0x08BF28C0u, func_08BF28C0, Word);
SHAPE17(0x0887B1F4u, func_0887B1F4, Word);
SHAPE17(0x089C4CD0u, func_089C4CD0, Word);
SHAPE17(0x08A20424u, func_08A20424, Word);
SHAPE17(0x08BBB450u, func_08BBB450, Word);
SHAPE17(0x0880522Cu, func_0880522C, Word);
