// shape_batch_38: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_38 {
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

// Clamps a span of a counted buffer to what it holds and hands it on.
void func_08B47B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 length = rt.memory().load16(self + 0x0u);
    const u32 data = self + 0x18u;
    const u32 wanted = ctx.gpr[6];
    const u32 start = wanted < length ? wanted : length;
    u32 count = ctx.gpr[7];
    if (length < start + count) count = length - start;
    ctx.gpr[2] = length < start + ctx.gpr[7] ? 1u : 0u;
    ctx.gpr[3] = start;
    ctx.gpr[8] = wanted < length ? 1u : 0u;
    ctx.gpr[9] = data;
    gt::tail_call(ctx, 0x08B79A88u, {ctx.gpr[5], data + start, count, count});
}

// Calls the worker and negates its float result when the two indices have an odd sum.
void func_08B503EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 parity = (ctx.gpr[5] + ctx.gpr[6]) & 0x1u;
    ctx.gpr[2] = parity;
    if (parity == 0u) {
        gt::tail_call(ctx, 0x08B503ACu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, 0x08B503ACu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = -result.f0;
}
// func_08B503EC with other constants:
void func_08B50660(Runtime &rt, AllegrexContext &ctx) {
    const u32 parity = (ctx.gpr[5] + ctx.gpr[6]) & 0x1u;
    ctx.gpr[2] = parity;
    if (parity == 0u) {
        gt::tail_call(ctx, 0x08B504F4u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, 0x08B504F4u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = -result.f0;
}
void func_08B50900(Runtime &rt, AllegrexContext &ctx) {
    const u32 parity = (ctx.gpr[5] + ctx.gpr[6]) & 0x1u;
    ctx.gpr[2] = parity;
    if (parity == 0u) {
        gt::tail_call(ctx, 0x08B507FCu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, 0x08B507FCu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = -result.f0;
}

// Records an owner and a cleared word on the object the getter returns.
void func_08B7AD14(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B796C4u, {owner});
    put(rt, object + 0xA8u, owner);
    put(rt, object + 0xACu, 0u);
}

// Runs the per-slot routine for slots 0 to 7.
void func_08B83184(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (s32 slot = 0; slot < 0x8; ++slot) call(rt, ctx, 0x08B82DD4u, {static_cast<u32>(slot)});
    ctx.gpr[2] = 0u;
}

// This-adjusting thunk (-8).
void func_08BD2ACC(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BD2ADCu, {ctx.gpr[4] - 0x8u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// This-adjusting thunk (-8).
void func_08BD2B80(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BD2B90u, {ctx.gpr[4] - 0x8u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Picks the unsigned or signed form of a short by the stream base flags and formats it.
void func_08C70D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    const u32 wide = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(ctx.gpr[5])));
    const u32 vtable = word(rt, stream);
    const u32 base = stream + word(rt, vtable - 0xCu);
    const u32 flags = word(rt, base + 0xCu);
    const u32 mode = flags & 0x4Au;
    const bool as_unsigned = mode == 0x40u || mode == 0x8u;
    ctx.gpr[2] = mode == 0x40u ? flags : 0x8u;
    ctx.gpr[3] = 0x40u;
    gt::tail_call(ctx, 0x08C70A50u, {stream, as_unsigned ? (wide & 0xFFFFu) : wide, mode, wide});
}

// Pops one byte from a buffered stack, or asks the virtual refill when empty.
void func_08C730E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 top = word(rt, self + 0x8u);
    const u32 bottom = word(rt, self + 0x4u);
    if (bottom < top) {
        put(rt, self + 0x8u, top - 1u);
        ctx.gpr[2] = rt.memory().load8(top - 1u);
        return;
    }
    const u32 vtable = word(rt, self);
    const u32 target = word(rt, vtable + 0x2Cu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, target, {self, 0xFFFFFFFFu, top, top - 1u});
}

// Initialises a record with a 16-word table.
void func_0888A95C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[8];
    rt.memory().store16(self + 0x14u, static_cast<std::uint16_t>(ctx.gpr[5]));
    put(rt, self + 0x20u, ctx.gpr[6]);
    put(rt, self + 0x24u, ctx.gpr[7]);
    for (u32 i = 0; i != 0x10u; ++i) put(rt, self + 0x28u + i * 4u, word(rt, source + i * 4u));
    rt.memory().store8(self + 0x11u, 1u);
    ctx.gpr[2] = 1u;
}

// The pending kind of the attached record, or 0 when there is nothing new.
void func_088E864C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = word(rt, self + 0x2E4u);
    u32 result = 0u;
    if (record != 0u) {
        const u32 kind = rt.memory().load8(record + 0x36u);
        if (kind != 0u && word(rt, self + 0x1Cu) == 0u && rt.memory().load8(self + 0x18u) != kind) result = kind;
    }
    ctx.gpr[2] = result;
}

// Tests a flag mask in whichever of the two sources is attached.
void func_088FADF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mask = ctx.gpr[5];
    const u32 primary = word(rt, self + 0x4u);
    u32 result = 0u;
    if (primary != 0u) {
        result = (word(rt, primary + 0x3Cu) & mask) != 0u ? 1u : 0u;
    } else {
        const u32 fallback = word(rt, self);
        if (fallback != 0u) result = (word(rt, fallback + 0x98u) & mask) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}

// Index of a 16-byte entry in whichever table is attached.
void func_088FB050(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry = ctx.gpr[5];
    const u32 primary = word(rt, self + 0x4u);
    u32 result = 0u;
    if (primary != 0u) {
        result = static_cast<u32>(static_cast<s32>(entry - word(rt, primary + 0xA0u)) >> 4);
    } else {
        const u32 fallback = word(rt, self);
        if (fallback != 0u) result = static_cast<u32>(static_cast<s32>(entry - word(rt, fallback + 0x84u)) >> 4);
    }
    ctx.gpr[2] = result;
}

// Address of a 16-byte entry in whichever table is attached.
void func_088FB08C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5] << 4;
    const u32 primary = word(rt, self + 0x4u);
    u32 result = 0x08C8A45Cu;
    if (primary != 0u) {
        result = word(rt, primary + 0xA0u) + offset;
    } else {
        const u32 fallback = word(rt, self);
        if (fallback != 0u) result = word(rt, fallback + 0x84u) + offset;
    }
    ctx.gpr[2] = result;
}

// A time record (minutes, seconds, milliseconds) as milliseconds.
void func_089319C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 seconds = rt.memory().load8(record + 0x73u);
    const u32 minutes = rt.memory().load8(record + 0x72u);
    const u32 millis = rt.memory().load16(record + 0x10u);
    ctx.gpr[2] = seconds * 1000u + minutes * 0xEA60u + millis;
}
// func_089319C8 with other constants:
void func_08931A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 seconds = rt.memory().load8(record + 0x75u);
    const u32 minutes = rt.memory().load8(record + 0x74u);
    const u32 millis = rt.memory().load16(record + 0x12u);
    ctx.gpr[2] = seconds * 1000u + minutes * 0xEA60u + millis;
}
void func_08931A40(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 seconds = rt.memory().load8(record + 0x77u);
    const u32 minutes = rt.memory().load8(record + 0x76u);
    const u32 millis = rt.memory().load16(record + 0x14u);
    ctx.gpr[2] = seconds * 1000u + minutes * 0xEA60u + millis;
}

// Remaps the two bytes at +0x168 through an 8-entry table.
void func_089506D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (u32 i = 0; i != 0x2u; ++i) {
        u32 value = rt.memory().load8(self + i + 0x168u);
        ctx.gpr[2] = value < 0x8u ? 1u : 0u;
        if (value < 0x8u) value = rt.memory().load8(0x08CDE0A0u + value);
        rt.memory().store8(self + i + 0x168u, static_cast<std::uint8_t>(value));
    }
}

// Sets or clears bits of the 4-bit field at bit 4 of +0xE0.
void func_08967420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bits = ctx.gpr[5];
    const bool set = (ctx.gpr[6] & 0xFFu) != 0u;
    const u32 flags = word(rt, self + 0xE0u);
    u32 field = (flags >> 4) & 0xFu;
    field = set ? (field | bits) : (field & ~bits);
    const u32 result = (flags & ~(0xFu << 4)) | ((field & 0xFu) << 4);
    put(rt, self + 0xE0u, result);
    ctx.gpr[2] = result;
}

// Sets or clears bits of the 4-bit field at bit 8 of +0xE0.
void func_08967470(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bits = ctx.gpr[5];
    const bool set = (ctx.gpr[6] & 0xFFu) != 0u;
    const u32 flags = word(rt, self + 0xE0u);
    u32 field = (flags >> 8) & 0xFu;
    field = set ? (field | bits) : (field & ~bits);
    const u32 result = (flags & ~(0xFu << 8)) | ((field & 0xFu) << 8);
    put(rt, self + 0xE0u, result);
    ctx.gpr[2] = result;
}

// Whether the flag at +0x37 applies in the current mode (not in modes 0, 11, 12, 13).
void func_08983404(Runtime &rt, AllegrexContext &ctx) {
    u32 result = 0u;
    if (rt.memory().load8(ctx.gpr[4] + 0x37u) != 0u) {
        const u32 mode = word(rt, 0x08D69524u);
        const bool excluded = mode < 0xEu && ((1u << (mode & 31u)) & 0x3801u) != 0u;
        if (!excluded) result = 1u;
    }
    ctx.gpr[2] = result;
}

// Copies the seven fields of a record into the seven out pointers.
void func_08A33430(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, ctx.gpr[5], static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(self + 0x14u)))));
    put(rt, ctx.gpr[6], rt.memory().load8(self + 0x16u));
    put(rt, ctx.gpr[7], rt.memory().load8(self + 0x17u));
    put(rt, ctx.gpr[8], rt.memory().load8(self + 0x18u));
    put(rt, ctx.gpr[9], rt.memory().load8(self + 0x19u));
    const u32 sixth = rt.memory().load8(self + 0x1Au);
    put(rt, ctx.gpr[10], sixth);
    const u32 seventh = word(rt, self + 0x1Cu);
    put(rt, ctx.gpr[11], seventh);
    ctx.gpr[2] = seventh;
    ctx.gpr[3] = sixth;
}

// Constructor that links the object at the head of a global list and registers it.
void func_08ABDE50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    put(rt, self, 0x08CD6370u);
    const u32 node = self + 0x4u;
    const u32 head = word(rt, 0x08D77194u);
    put(rt, self + 0x4u, head);
    put(rt, node + 0x4u, self);
    put(rt, 0x08D77194u, node);
    ctx.gpr[2] = head;
    ctx.gpr[3] = node;
    gt::tail_call(ctx, 0x08B1DDECu, {self + 0xCu, 0x08CFFB58u, argument, self});
}
// func_08ABDE50 with other constants:
void func_08ABE008(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    put(rt, self, 0x08CD6370u);
    const u32 node = self + 0x4u;
    const u32 head = word(rt, 0x08D77194u);
    put(rt, self + 0x4u, head);
    put(rt, node + 0x4u, self);
    put(rt, 0x08D77194u, node);
    ctx.gpr[2] = head;
    ctx.gpr[3] = node;
    gt::tail_call(ctx, 0x08B1DDECu, {self + 0xCu, 0x08CFFB58u, argument, self});
}

// Looks up the two 48-byte records of an item and forwards them.
void func_08AF84C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 items = word(rt, self + 0x38u) + ctx.gpr[5] * 0x30u;
    const u32 index = rt.memory().load16(items + 0x2u);
    const u32 table = word(rt, self + 0x40u);
    const u32 extra = ctx.gpr[6];
    const u32 context = word(rt, self + 0x94u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = index << 4;
    gt::tail_call(ctx, 0x08AF84B0u, {items, table + index * 0x30u, context, extra, self});
}

// Changes the value of a 12-byte slot and resets its counter, unless unchanged or -1/-2.
void func_08AF8888(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4] + ctx.gpr[5] * 0xCu;
    const u32 value = ctx.gpr[6];
    if (word(rt, slot + 0x4u) == value) {
        ctx.gpr[2] = 0xFFFFFFFEu;
        return;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (value == 0xFFFFFFFEu || value == 0xFFFFFFFFu) return;
    put(rt, slot + 0x4u, value);
    put(rt, slot, 0u);
}

// Puts one character in a small string, or clears it when it already holds one.
void func_08B1CBC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = word(rt, self + 0x4u);
    const auto character = static_cast<std::uint8_t>(ctx.gpr[5]);
    if (state != 0u) {
        const u32 text = word(rt, self);
        if (state == 0x1u) {
            rt.memory().store8(text, 0u);
            put(rt, self + 0x8u, 0u);
        } else {
            rt.memory().store8(text, character);
            rt.memory().store8(word(rt, self) + 0x1u, 0u);
            put(rt, self + 0x8u, 0x1u);
        }
    }
    ctx.gpr[2] = self;
}

// Runs both halves of an operation and returns the first result.
void func_08B2E0F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B2E09Cu, {self});
    call(rt, ctx, 0x08B2E0ECu, {self});
    ctx.gpr[2] = result;
}

// Runs the routine on one of 32 24-byte entries; says whether the index was valid.
void func_08B3ED48(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = ctx.gpr[4] + index * 0x18u;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0u;
    if (index < 0x20u) {
        call(rt, ctx, 0x08B3E714u, {entry, 0x1u});
        ctx.gpr[2] = 1u;
    }
}

// Calls the system routine on one of four handles; an error code for a bad index.
void func_08B831F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 slot = 0x08D740ECu + index * 4u;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0x80440010u;
    if (index < 0x4u) call(rt, ctx, 0x08C7ABC8u, {word(rt, slot), 0x1u, 0x80440000u, 0x08D740ECu});
}

// Calls the system routine when the global handle is set.
void func_08B83F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = word(rt, 0x08D740F8u);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0u;
    if (handle != 0u) call(rt, ctx, 0x08C7B038u, {0x08D74100u, handle});
}

// a -= b * scale, three components.
void func_088F6388(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    const float first = float_at(rt, other);
    const float x = float_at(rt, out);
    const float y = float_at(rt, out + 0x4u);
    const float z = float_at(rt, out + 0x8u);
    put_float(rt, out, x - psp_mul(first, scale));
    put_float(rt, out + 0x4u, y - psp_mul(scale, float_at(rt, other + 0x4u)));
    put_float(rt, out + 0x8u, z - psp_mul(scale, float_at(rt, other + 0x8u)));
}

// Copy constructor step: the base copy, then the field at +0x120.
void func_08999744(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0D0CCu, {self, source});
    if (source != 0u) {
        ctx.gpr[2] = word(rt, source + 0x120u);
        put(rt, self + 0x120u, ctx.gpr[2]);
    }
}

// Position of a node in the list at +0xC, or -1.
void func_089B8940(Runtime &rt, AllegrexContext &ctx) {
    u32 node = word(rt, ctx.gpr[4] + 0xCu);
    const u32 wanted = ctx.gpr[5];
    if (node == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 position = 0u;
    while (node != wanted) {
        node = word(rt, node + 0x54u);
        ++position;
        if (node == 0u) {
            position = 0xFFFFFFFFu;
            break;
        }
    }
    ctx.gpr[2] = position;
}

// The child at +0x3C when it is populated (0 when it emptied), else the object itself.
void func_089BAB48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = self;
    const u32 child = word(rt, self + 0x3Cu);
    if (child != 0u && word(rt, child + 0x4u) != 0u) {
        const u32 current = word(rt, self + 0x3Cu);
        if (current != 0u) result = word(rt, current + 0x4u) != 0u ? current : 0u;
    }
    ctx.gpr[2] = result;
}

// Destructor: two members, then the base.
void func_08A754E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD3AE8u);
        call(rt, ctx, 0x08A5B9ECu, {self + 0x18u, ctx.gpr[5]});
        call(rt, ctx, 0x08A69D68u, {self + 0x14u});
    }
    gt::tail_call(ctx, 0x08A982D4u, {self});
}

// Prints the message when the debug flag is on.
void func_08AEACF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 message = ctx.gpr[4];
    const u32 enabled = word(rt, 0x08CDFB3Cu) & 0x4u;
    GuestFrame frame(ctx, 0x10u);
    if (enabled != 0u) call(rt, ctx, 0x08AD8464u, {0x08C91DE8u, message, ctx.gpr[6], ctx.gpr[7]});
}

// Forwards a virtual size query to the first child present; 8.0 by default.
void func_08AF418C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 child = word(rt, self + 0x4u);
    ctx.gpr[2] = self;
    if (child == 0u) {
        child = word(rt, self + 0x8u);
        ctx.fpr[0] = 8.0f;
        if (child == 0u) return;
    }
    const u32 vtable = word(rt, child);
    const u32 target = word(rt, vtable + 0x18u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, target, {child, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Sets the two values of a 12-byte slot; says whether anything changed.
void func_08AF88C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4] + ctx.gpr[5] * 0xCu;
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    u32 changed = 0u;
    if (word(rt, slot + 0x4u) != first || word(rt, slot + 0x8u) != second) {
        put(rt, slot + 0x8u, second);
        changed = 1u;
        put(rt, slot + 0x4u, first);
        put(rt, slot, 0u);
    }
    ctx.gpr[3] = changed;
    ctx.gpr[2] = changed;
}

// Whether the object is owned by the current thread and holds a lock count.
void func_08B18CAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self);
    const u32 current = call(rt, ctx, 0x08B9CEBCu, {self});
    u32 count = 0u;
    if (owner == current) count = word(rt, self + 0x4u);
    ctx.gpr[3] = count;
    ctx.gpr[2] = count != 0u ? 1u : 0u;
}

// Appends a character to a bounded string.
void func_08B1CC2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 length = word(rt, self + 0x8u);
    const u32 capacity = word(rt, self + 0x4u);
    const auto character = static_cast<std::uint8_t>(ctx.gpr[5]);
    if (capacity - length >= 0x2u) {
        const u32 next = length + 1u;
        rt.memory().store8(word(rt, self) + length, character);
        rt.memory().store8(word(rt, self) + next, 0u);
        put(rt, self + 0x8u, next);
    }
    ctx.gpr[2] = self;
}

// One damped integration step of a three-float state.
void func_08B28F8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float step = ctx.fpr[12];
    const float gain = psp_mul(step, ctx.fpr[14]);
    const float input = float_at(rt, self);
    const float velocity = float_at(rt, self + 0x4u);
    const float damping = psp_mul(step, ctx.fpr[13]);
    const float push = psp_mul(input, gain);
    const float position = float_at(rt, self + 0x8u);
    put(rt, self, 0u);
    float next = velocity + push;
    next = next - psp_mul(next, damping);
    const float travel = psp_mul(step, next);
    put_float(rt, self + 0x4u, next);
    put_float(rt, self + 0x8u, position + travel);
    ctx.gpr[2] = self;
}

// Adds two elements of a float array into another pair (stride 4).
void func_08B4D0DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 to = base + ctx.gpr[5] * 4u;
    const u32 from = base + ctx.gpr[6] * 4u;
    const float addend = float_at(rt, from);
    const float value = float_at(rt, to);
    const u32 second = base + (ctx.gpr[5] + 0x2u) * 4u;
    put_float(rt, to, value + addend);
    const float other = float_at(rt, from + 0x8u);
    put_float(rt, second, float_at(rt, second) + other);
    ctx.gpr[2] = to;
}

// Adds one 2D point of an array to another.
void func_08B4D11C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 to = base + ctx.gpr[5] * 8u;
    const u32 from = base + ctx.gpr[6] * 8u;
    const float addend = float_at(rt, from);
    const float value = float_at(rt, to);
    const u32 second = base + ctx.gpr[5] * 8u + 0x4u;
    put_float(rt, to, value + addend);
    const float other = float_at(rt, from + 0x4u);
    put_float(rt, second, float_at(rt, second) + other);
    ctx.gpr[2] = to;
}

// RGBA5551 to RGBA8888.
void func_08B57E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 packed = ctx.gpr[4];
    const u32 red5 = packed & 0x1Fu;
    const u32 green5 = (packed >> 5) & 0x1Fu;
    const u32 blue5 = (packed >> 10) & 0x1Fu;
    const u32 red = ((red5 >> 2) & ~(0x1Fu << 3)) | (red5 << 3);
    const u32 green = ((green5 >> 2) & ~(0x1Fu << 3)) | (green5 << 3);
    const u32 blue = ((blue5 >> 2) & ~(0x1Fu << 3)) | (blue5 << 3);
    const u32 alpha = ((packed >> 15) & 0x1u) != 0u ? 0xFFu : 0u;
    const u32 low = (red & ~0xFF00u) | ((green & 0xFFu) << 8);
    const u32 high = (blue & ~0xFF00u) | (alpha << 8);
    ctx.gpr[3] = high;
    ctx.gpr[2] = (low & 0xFFFFu) | (high << 16);
}

// Copies the seven words at +0x2C of the attached object out.
void func_08C59F4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = word(rt, ctx.gpr[4] + 0x8u);
    const u32 out = ctx.gpr[5];
    for (u32 i = 0; i != 0x7u; ++i) {
        ctx.gpr[2] = word(rt, source + 0x2Cu + i * 4u);
        put(rt, out + i * 4u, ctx.gpr[2]);
    }
}

// Constructor: vtable, a flag and cleared fields.
void func_08C5DAB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self + 0x4u, flag);
    put(rt, self, 0x08CDBAD8u);
    rt.memory().store8(self + 0x64u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    rt.memory().store8(self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    rt.memory().store8(self + 0x24u, 0u);
    rt.memory().store8(self + 0x25u, 0u);
    ctx.gpr[2] = 0x08CDBAD8u;
}

// Sets up the one-character buffer of a stream once.
void func_08C76D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 done = rt.memory().load8(self + 0x8Cu);
    ctx.gpr[2] = done;
    if (done != 0u) return;
    const u32 first = word(rt, self + 0x8u);
    const u32 end = word(rt, self + 0xCu);
    rt.memory().store8(self + 0x8Cu, 0x1u);
    put(rt, self + 0x84u, first);
    put(rt, self + 0x88u, end);
    put(rt, self + 0x8u, self + 0x83u);
    put(rt, self + 0xCu, self + 0x84u);
    put(rt, self + 0x4u, self + 0x83u);
    ctx.gpr[2] = first;
}

// Plane from a normal and a point: copies the normal, stores -dot, then validates it.
void func_088F6C10(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 normal = ctx.gpr[5];
    const u32 point = ctx.gpr[6];
    const float x = float_at(rt, normal);
    put_float(rt, out, x);
    const float y = float_at(rt, normal + 0x4u);
    put_float(rt, out + 0x4u, y);
    const float z = float_at(rt, normal + 0x8u);
    put_float(rt, out + 0x8u, z);
    const float px = float_at(rt, point);
    const float py = float_at(rt, point + 0x4u);
    const float pz = float_at(rt, point + 0x8u);
    const float dot = psp_mul(x, px) + psp_mul(y, py) + psp_mul(z, pz);
    ctx.fpr[0] = -dot;
    put_float(rt, out + 0xCu, -dot);
    gt::tail_call(ctx, 0x088F6AE4u, {out, normal, point, ctx.gpr[7]});
}

// Reads one value of a big-endian "Gcif" table; 0 when the magic is wrong.
void func_088FDB58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 magic = __builtin_bswap32(word(rt, self));
    const u32 offset = ctx.gpr[5] << 2;
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = 0x47636966u;
    if (magic != 0x47636966u) return;
    const u32 entry = __builtin_bswap32(word(rt, self + 0x24u)) + offset;
    const u32 where = __builtin_bswap32(word(rt, entry));
    const u32 bits = __builtin_bswap32(word(rt, where));
    ctx.fpr[0] = std::bit_cast<float>(bits);
    ctx.gpr[2] = bits;
}
// func_088FDB58 with other constants:
void func_088FDD90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 magic = __builtin_bswap32(word(rt, self));
    const u32 offset = ctx.gpr[5] << 2;
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = 0x47636966u;
    if (magic != 0x47636966u) return;
    const u32 entry = __builtin_bswap32(word(rt, self + 0x1Cu)) + offset;
    const u32 where = __builtin_bswap32(word(rt, entry));
    const u32 bits = __builtin_bswap32(word(rt, where));
    ctx.fpr[0] = std::bit_cast<float>(bits);
    ctx.gpr[2] = bits;
}

// Turns the two percentage settings into fractions.
void func_08949A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = rt.memory().load8(0x08CDE091u);
    const u32 first = rt.memory().load8(0x08CDE090u);
    put_float(rt, 0x08CDE08Cu, static_cast<float>(second) / 100.0f);
    put_float(rt, 0x08CDE088u, static_cast<float>(first) / 100.0f);
}

// Variadic wrapper: spills the arguments and calls the va_list form.
void func_08A4DB60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 arguments = frame.at(0x28u);
    put(rt, frame.at(0x28u), ctx.gpr[6]);
    put(rt, frame.at(0x2Cu), ctx.gpr[7]);
    put(rt, frame.at(0x30u), ctx.gpr[8]);
    put(rt, frame.at(0x34u), ctx.gpr[9]);
    put(rt, frame.at(0x38u), ctx.gpr[10]);
    put(rt, frame.at(0x3Cu), ctx.gpr[11]);
    put(rt, frame.at(0x0u), arguments);
    call(rt, ctx, 0x08A4D79Cu, {ctx.gpr[4], ctx.gpr[5], arguments, 0x1u, 0x0u, ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}

// Variadic virtual forwarder: records the va_list on the object and calls slot +0x20.
void func_08A9E224(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 vtable = word(rt, self);
    const u32 arguments = frame.at(0x18u);
    put(rt, frame.at(0x18u), ctx.gpr[6]);
    put(rt, frame.at(0x1Cu), ctx.gpr[7]);
    put(rt, frame.at(0x20u), ctx.gpr[8]);
    put(rt, frame.at(0x24u), ctx.gpr[9]);
    put(rt, frame.at(0x28u), ctx.gpr[10]);
    put(rt, frame.at(0x2Cu), ctx.gpr[11]);
    put(rt, self + 0x24u, arguments);
    const u32 target = word(rt, vtable + 0x20u);
    call_indirect(rt, ctx, target,
                  {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}

// Pops the top 16-byte entry of a stack into four out words.
void func_08AF2B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 stack = word(rt, ctx.gpr[4]);
    const u32 count = word(rt, stack + 0xA4u) - 1u;
    put(rt, stack + 0xA4u, count);
    const u32 entry = stack + (count << 4) + 0x60u;
    put(rt, ctx.gpr[5], word(rt, entry + 0x4u));
    put(rt, ctx.gpr[6], word(rt, entry + 0x8u));
    put(rt, ctx.gpr[7], word(rt, entry + 0xCu));
    ctx.gpr[2] = word(rt, entry + 0x10u);
    put(rt, ctx.gpr[8], ctx.gpr[2]);
}

// Reverses the bytes of each word of an array.
void func_08AFC784(Runtime &rt, AllegrexContext &ctx) {
    u32 at = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    if (count == 0u) return;
    for (u32 i = 0; i != count; ++i, at += 0x4u) {
        const std::uint8_t b0 = rt.memory().load8(at);
        const std::uint8_t b3 = rt.memory().load8(at + 0x3u);
        const std::uint8_t b1 = rt.memory().load8(at + 0x1u);
        const std::uint8_t b2 = rt.memory().load8(at + 0x2u);
        rt.memory().store8(at, b3);
        rt.memory().store8(at + 0x3u, b0);
        rt.memory().store8(at + 0x1u, b2);
        rt.memory().store8(at + 0x2u, b1);
    }
}

// Component-wise division of two 4-float vectors.
void func_08B4A95C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const u32 b = ctx.gpr[6];
    for (u32 offset = 0x0u; offset != 0x10u; offset += 0x4u) {
        const float divisor = float_at(rt, b + offset);
        put_float(rt, out + offset, float_at(rt, a + offset) / divisor);
    }
}

// Outer product of two 2D vectors into a 2x2 matrix.
void func_08B4E6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const u32 b = ctx.gpr[6];
    const float b0 = float_at(rt, b);
    put_float(rt, out, psp_mul(float_at(rt, a), b0));
    const float b1 = float_at(rt, b + 0x4u);
    put_float(rt, out + 0x8u, psp_mul(float_at(rt, a), b1));
    const float again = float_at(rt, b);
    put_float(rt, out + 0x4u, psp_mul(float_at(rt, a + 0x4u), again));
    const float a1 = float_at(rt, a + 0x4u);
    put_float(rt, out + 0xCu, psp_mul(a1, float_at(rt, b + 0x4u)));
}

// Returns the constant word at 0x08C95FF4 by way of the stack.
void func_08B608CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, 0x08C95FF4u);
    put(rt, frame.at(0x0u), value);
    ctx.gpr[2] = value;
}

// Writes one byte to a buffered stream, or calls the virtual overflow when full.
void func_08C7311C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 at = word(rt, self + 0x14u);
    const u32 end = word(rt, self + 0x18u);
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[5])));
    if (at < end) {
        rt.memory().store8(at, static_cast<std::uint8_t>(character));
        const u32 next = word(rt, self + 0x14u) + 1u;
        put(rt, self + 0x14u, next);
        ctx.gpr[2] = character & 0xFFu;
        ctx.gpr[3] = next;
        return;
    }
    const u32 vtable = word(rt, self);
    const u32 target = word(rt, vtable + 0x34u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, target, {self, character & 0xFFu, ctx.gpr[6], at});
}

// Tests one flag bit in whichever of the two sources is attached.
void func_088FADA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mask = 1u << (ctx.gpr[5] & 31u);
    const u32 primary = word(rt, self + 0x4u);
    u32 result = 0u;
    if (primary != 0u) {
        result = word(rt, primary + 0x38u) & (mask != 0u ? 1u : 0u);
    } else {
        const u32 fallback = word(rt, self);
        if (fallback != 0u) result = (word(rt, fallback + 0x94u) & mask) != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}

// Fills a two-word handle from whichever of the two sources is attached.
void func_088FB590(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 primary = word(rt, self + 0x4u);
    if (primary != 0u) {
        const u32 first = word(rt, primary + 0xACu);
        const u32 second = word(rt, primary + 0xB0u);
        put(rt, out, first);
        put(rt, out + 0x4u, second);
    } else {
        const u32 fallback = word(rt, self);
        if (fallback != 0u) {
            const u32 first = rt.memory().load16(fallback + 0x52u);
            const u32 second = word(rt, fallback + 0x90u);
            put(rt, out, first);
            put(rt, out + 0x4u, second);
        } else {
            put(rt, out, 0u);
            put(rt, out + 0x4u, 0u);
        }
    }
    ctx.gpr[2] = out;
}
// func_088FB590 with other constants:
void func_088FB668(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 primary = word(rt, self + 0x4u);
    if (primary != 0u) {
        const u32 first = word(rt, primary + 0x4Cu);
        const u32 second = word(rt, primary + 0x50u);
        put(rt, out, first);
        put(rt, out + 0x4u, second);
    } else {
        const u32 fallback = word(rt, self);
        if (fallback != 0u) {
            const u32 first = rt.memory().load16(fallback + 0x3Au);
            const u32 second = word(rt, fallback + 0x5Cu);
            put(rt, out, first);
            put(rt, out + 0x4u, second);
        } else {
            put(rt, out, 0u);
            put(rt, out + 0x4u, 0u);
        }
    }
    ctx.gpr[2] = out;
}

// Whether any of the 12-byte entries has its flag set.
void func_0890B480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 count = static_cast<s32>(word(rt, self + 0x5Cu));
    u32 found = 0u;
    for (s32 i = 0; i < count; ++i) {
        if (rt.memory().load8(self + 0x4Cu + static_cast<u32>(i) * 0xCu) != 0u) {
            found = 1u;
            break;
        }
    }
    ctx.gpr[2] = found;
}

// printf-style: formats into a stack buffer and prints it.
void func_08ADBE50(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = ctx.gpr[4];
    GuestFrame frame(ctx, 0x130u);
    put(rt, frame.at(0x114u), ctx.gpr[5]);
    put(rt, frame.at(0x118u), ctx.gpr[6]);
    put(rt, frame.at(0x11Cu), ctx.gpr[7]);
    put(rt, frame.at(0x120u), ctx.gpr[8]);
    put(rt, frame.at(0x124u), ctx.gpr[9]);
    put(rt, frame.at(0x128u), ctx.gpr[10]);
    put(rt, frame.at(0x12Cu), ctx.gpr[11]);
    const u32 buffer = frame.at(0x0u);
    call(rt, ctx, 0x08B373ECu, {buffer, format, frame.at(0x114u), ctx.gpr[7]});
    call(rt, ctx, 0x08ADBD84u, {buffer});
}

// Adds one 2D point of an array, scaled, to another.
void func_08B4D204(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    const u32 from = base + ctx.gpr[6] * 8u;
    const float first = float_at(rt, from);
    const u32 to = base + ctx.gpr[5] * 8u;
    const float addend = psp_mul(first, scale);
    const float value = float_at(rt, to);
    const u32 second = base + ctx.gpr[5] * 8u + 0x4u;
    put_float(rt, to, value + addend);
    const float next = float_at(rt, from + 0x4u);
    const float held = float_at(rt, second);
    put_float(rt, second, held + psp_mul(scale, next));
    ctx.gpr[2] = to;
}

} // namespace shape_batch_38
} // namespace gt::game

#define SHAPE38(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_38::name, gt::ReturnKind::kind)

SHAPE38(0x08B47B7Cu, func_08B47B7C, Word);
SHAPE38(0x08B503ECu, func_08B503EC, Float);
SHAPE38(0x08B50660u, func_08B50660, Float);
SHAPE38(0x08B50900u, func_08B50900, Float);
SHAPE38(0x08B7AD14u, func_08B7AD14, Word);
SHAPE38(0x08B83184u, func_08B83184, Word);
SHAPE38(0x08BD2ACCu, func_08BD2ACC, Word);
SHAPE38(0x08BD2B80u, func_08BD2B80, Word);
SHAPE38(0x08C70D2Cu, func_08C70D2C, Word);
SHAPE38(0x08C730E4u, func_08C730E4, Word);
SHAPE38(0x0888A95Cu, func_0888A95C, Word);
SHAPE38(0x088E864Cu, func_088E864C, Word);
SHAPE38(0x088FADF0u, func_088FADF0, Word);
SHAPE38(0x088FB050u, func_088FB050, Word);
SHAPE38(0x088FB08Cu, func_088FB08C, Word);
SHAPE38(0x089319C8u, func_089319C8, Word);
SHAPE38(0x08931A04u, func_08931A04, Word);
SHAPE38(0x08931A40u, func_08931A40, Word);
SHAPE38(0x089506D8u, func_089506D8, Void);
SHAPE38(0x08967420u, func_08967420, Word);
SHAPE38(0x08967470u, func_08967470, Word);
SHAPE38(0x08983404u, func_08983404, Word);
SHAPE38(0x08A33430u, func_08A33430, Word);
SHAPE38(0x08ABDE50u, func_08ABDE50, Word);
SHAPE38(0x08ABE008u, func_08ABE008, Word);
SHAPE38(0x08AF84C4u, func_08AF84C4, Word);
SHAPE38(0x08AF8888u, func_08AF8888, Void);
SHAPE38(0x08B1CBC0u, func_08B1CBC0, Word);
SHAPE38(0x08B2E0F8u, func_08B2E0F8, Word);
SHAPE38(0x08B3ED48u, func_08B3ED48, Word);
SHAPE38(0x08B831F8u, func_08B831F8, Word);
SHAPE38(0x08B83F04u, func_08B83F04, Word);
SHAPE38(0x088F6388u, func_088F6388, Void);
SHAPE38(0x08999744u, func_08999744, Word);
SHAPE38(0x089B8940u, func_089B8940, Word);
SHAPE38(0x089BAB48u, func_089BAB48, Word);
SHAPE38(0x08A754E4u, func_08A754E4, Word);
SHAPE38(0x08AEACF8u, func_08AEACF8, Void);
SHAPE38(0x08AF418Cu, func_08AF418C, Float);
SHAPE38(0x08AF88C4u, func_08AF88C4, Word);
SHAPE38(0x08B18CACu, func_08B18CAC, Word);
SHAPE38(0x08B1CC2Cu, func_08B1CC2C, Word);
SHAPE38(0x08B28F8Cu, func_08B28F8C, Word);
SHAPE38(0x08B4D0DCu, func_08B4D0DC, Void);
SHAPE38(0x08B4D11Cu, func_08B4D11C, Void);
SHAPE38(0x08B57E9Cu, func_08B57E9C, Word);
SHAPE38(0x08C59F4Cu, func_08C59F4C, Void);
SHAPE38(0x08C5DAB8u, func_08C5DAB8, Void);
SHAPE38(0x08C76D70u, func_08C76D70, Void);
SHAPE38(0x088F6C10u, func_088F6C10, Void);
SHAPE38(0x088FDB58u, func_088FDB58, Float);
SHAPE38(0x088FDD90u, func_088FDD90, Float);
SHAPE38(0x08949A68u, func_08949A68, Void);
SHAPE38(0x08A4DB60u, func_08A4DB60, Word);
SHAPE38(0x08A9E224u, func_08A9E224, Word);
SHAPE38(0x08AF2B20u, func_08AF2B20, Void);
SHAPE38(0x08AFC784u, func_08AFC784, Void);
SHAPE38(0x08B4A95Cu, func_08B4A95C, Void);
SHAPE38(0x08B4E6BCu, func_08B4E6BC, Void);
SHAPE38(0x08B608CCu, func_08B608CC, Word);
SHAPE38(0x08C7311Cu, func_08C7311C, Word);
SHAPE38(0x088FADA8u, func_088FADA8, Word);
SHAPE38(0x088FB590u, func_088FB590, Word);
SHAPE38(0x088FB668u, func_088FB668, Word);
SHAPE38(0x0890B480u, func_0890B480, Word);
SHAPE38(0x08ADBE50u, func_08ADBE50, Word);
SHAPE38(0x08B4D204u, func_08B4D204, Void);
