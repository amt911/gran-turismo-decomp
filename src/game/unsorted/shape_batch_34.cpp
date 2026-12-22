// shape_batch_34: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_34 {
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

// Writes to *out the object's address moved by the offset stored 12 bytes before its vtable.
void func_08C73F4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 table = word(rt, ctx.gpr[5]);
    const u32 offset = word(rt, table - 12u);
    ctx.gpr[5] = offset;
    put(rt, out, table + offset);
    ctx.gpr[2] = out;
    ctx.gpr[3] = table + offset;
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_0880A8A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBA128u;
    put(rt, self + 0x38u, 0x08CBA128u);
    put(rt, self, 0x08CB9EF0u);
    gt::tail_call(ctx, 0x0896BC0Cu, {self, 0x08CB9EF0u});
}
// func_0880A8A4 with other constants:
void func_0880A8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBA128u;
    put(rt, self + 0x38u, 0x08CBA128u);
    put(rt, self, 0x08CB9EF0u);
    gt::tail_call(ctx, 0x0896BC0Cu, {self, 0x08CB9EF0u});
}
void func_0880D9F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CB9788u;
    put(rt, self + 0x38u, 0x08CB9788u);
    put(rt, self, 0x08CB9550u);
    gt::tail_call(ctx, 0x0896BC0Cu, {self, 0x08CB9550u});
}
void func_0899218C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CCC4F0u;
    put(rt, self + 0x38u, 0x08CCC4F0u);
    put(rt, self, 0x08CCC310u);
    gt::tail_call(ctx, 0x089FFD5Cu, {self, 0x08CCC310u});
}
void func_089FC76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CC7C18u;
    put(rt, self + 0x38u, 0x08CC7C18u);
    put(rt, self, 0x08CC79C0u);
    gt::tail_call(ctx, 0x08A0DD40u, {self, 0x08CC79C0u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_0880D9DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CB9788u;
    put(rt, self + 0x38u, 0x08CB9788u);
    put(rt, self, 0x08CB9550u);
    gt::tail_call(ctx, 0x0896BC0Cu, {self, 0x08CB9550u});
}

// Sets the two words of the attached object, when there is one.
void func_08898648(Runtime &rt, AllegrexContext &ctx) {
    const u32 attached = word(rt, ctx.gpr[4] + 0x30u);
    if (attached != 0u) {
        put(rt, attached + 8u, ctx.gpr[6]);
        put(rt, attached + 4u, ctx.gpr[5]);
    }
    ctx.gpr[2] = attached;
}

// Stores a byte in entry `index` (0x440 bytes each) of the table at +0x10.
void func_088AF334(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = (index << 6) + (index << 10) + word(rt, ctx.gpr[4] + 0x10u);
    rt.memory().store8(entry + 0x43Eu, static_cast<std::uint8_t>(ctx.gpr[6]));
    ctx.gpr[2] = index << 10;
}

// Float of the slot chosen by a byte of the record.
void func_088BB15C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = ctx.gpr[6] + word(rt, ctx.gpr[5]);
    const u32 slot = rt.memory().load8(record + 0x1318u);
    ctx.gpr[2] = word(rt, ctx.gpr[5]);
    ctx.gpr[3] = (slot << 2) + ctx.gpr[4];
    ctx.fpr[0] = float_at(rt, (slot << 2) + ctx.gpr[4] + 0x7Cu);
}

// Copies a byte of the attached object, when there is one.
void func_088E832C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 value = word(rt, self + 0x2E4u);
    if (value != 0u) {
        value = rt.memory().load8(value + 0x36u);
        rt.memory().store8(self + 0x18u, static_cast<std::uint8_t>(value));
    }
    ctx.gpr[2] = value;
}

// Initialises a float and four words of 8.
void func_088E9504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x10u, 8u);
    put_float(rt, self, ctx.fpr[12]);
    put(rt, self + 4u, 8u);
    put(rt, self + 8u, 8u);
    put(rt, self + 0xCu, 8u);
    ctx.gpr[2] = 8u;
}

// Returns the signed byte at +0x4E and, when asked, the low bit of +0x4F.
void func_088F1198(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag_out = ctx.gpr[5];
    if (flag_out != 0u) put(rt, flag_out, rt.memory().load8(self + 0x4Fu) & 1u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(self + 0x4Eu))));
}

// Float of the attached object, -1 without one.
void func_08918EA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 attached = word(rt, ctx.gpr[4] + 0x200u);
    float value = -1.0f;
    if (attached != 0u) value = float_at(rt, attached + 8u);
    ctx.fpr[0] = value;
    ctx.gpr[2] = attached;
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_08976B64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CCCF68u;
    put(rt, self + 0x38u, 0x08CCCF68u);
    put(rt, self, 0x08CCCD10u);
    gt::tail_call(ctx, 0x08993ECCu, {self, 0x08CCCD10u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_08977088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CCABF0u;
    put(rt, self + 0x38u, 0x08CCABF0u);
    put(rt, self, 0x08CCA998u);
    gt::tail_call(ctx, 0x089FE990u, {self, 0x08CCA998u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_08992170(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CCC4F0u;
    put(rt, self + 0x38u, 0x08CCC4F0u);
    put(rt, self, 0x08CCC310u);
    gt::tail_call(ctx, 0x089FFD5Cu, {self, 0x08CCC310u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_089B5678(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CCB068u;
    put(rt, self + 0x38u, 0x08CCB068u);
    put(rt, self, 0x08CCAE88u);
    gt::tail_call(ctx, 0x089FFD5Cu, {self, 0x08CCAE88u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_089ED354(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CC8EA0u;
    put(rt, self + 0x38u, 0x08CC8EA0u);
    put(rt, self, 0x08CC8C48u);
    gt::tail_call(ctx, 0x08993ECCu, {self, 0x08CC8C48u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_089ED878(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CC89B0u;
    put(rt, self + 0x38u, 0x08CC89B0u);
    put(rt, self, 0x08CC8758u);
    gt::tail_call(ctx, 0x089FE990u, {self, 0x08CC8758u});
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_08A0390C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBB300u;
    put(rt, self + 0x38u, 0x08CBB300u);
    put(rt, self, 0x08CBB0A8u);
    gt::tail_call(ctx, 0x08A0298Cu, {self, 0x08CBB0A8u});
}

// Sets the word at +0x14 and clears the state after it.
void func_08A11F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x14u, ctx.gpr[5]);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x18u, 0u);
    rt.memory().store8(self + 0x1Cu, 0u);
    rt.memory().store8(self + 0x1Du, 0u);
    rt.memory().store8(self + 0x1Eu, 0u);
}

// First word of the object at +0x10, or of the one at +8 without it.
void func_08A5069C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object = word(rt, self + 0x10u);
    if (object == 0u) object = word(rt, self + 8u);
    ctx.gpr[2] = word(rt, object);
}

// Copies three fields into the output record.
void func_08A61A84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 third = word(rt, self + 0x3Cu);
    const u32 first = word(rt, self + 0x18u);
    const u32 second = word(rt, self + 0x34u);
    put(rt, out + 8u, third);
    put(rt, out, first);
    put(rt, out + 4u, second);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}

// Links the node at the head of the global list.
void func_08ABD198(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = ctx.gpr[4];
    put(rt, node, ctx.gpr[5]);
    put(rt, node + 4u, ctx.gpr[6]);
    const u32 head = word(rt, 0x08CFFABCu);
    put(rt, node + 8u, head);
    put(rt, 0x08CFFABCu, node);
    ctx.gpr[2] = head;
}

// Byte +0x5C of the global object, 0 without one.
void func_08AC2B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CFFCA0u);
    u32 value = 0u;
    if (object != 0u) value = rt.memory().load8(object + 0x5Cu);
    ctx.gpr[2] = value;
}

// Clears five words of the object at +4.
void func_08AF11AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    put(rt, object + 0x2A8u, 0u);
    put(rt, object + 0x298u, 0u);
    put(rt, object + 0x29Cu, 0u);
    put(rt, object + 0x2A0u, 0u);
    put(rt, object + 0x2A4u, 0u);
    ctx.gpr[2] = object;
}

// Jumps to one of two routines by the low byte of the sixth argument.
void func_08AF3E2C(Runtime &, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[9] & 0xFFu;
    ctx.gpr[9] = flag;
    if (flag != 0u) {
        gt::tail_call(ctx, 0x08AF3300u, {});
        return;
    }
    gt::tail_call(ctx, 0x08AF3870u, {});
}

// Word +0x40 of the object's table when the flag is set, else 0.
void func_08B08A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[5] & 0xFFu;
    ctx.gpr[5] = flag;
    u32 value = 0u;
    if (flag != 0u) value = word(rt, word(rt, ctx.gpr[4]) + 0x40u);
    ctx.gpr[2] = value;
}

// Constructor: points at the static buffer, capacity 0x8000.
void func_08B15530(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08D47880u);
    put(rt, self + 4u, 0x8000u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0x8000u;
}

// Clears a byte of the object at +0x54 and copies a pair into it.
void func_08B15B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x54u);
    rt.memory().store8(object + 0x30u, 0u);
    const u32 second = word(rt, ctx.gpr[5] + 4u);
    const u32 first = word(rt, ctx.gpr[5]);
    put(rt, object + 0x2Cu, second);
    put(rt, object + 0x28u, first);
    ctx.gpr[2] = object;
    ctx.gpr[3] = second;
}

// Resets the object, then jumps to the routine that goes on.
void func_08B1EC58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 1u;
    rt.memory().store8(self + 0xDu, 1u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    rt.memory().store8(self + 0xCu, 0u);
    gt::tail_call(ctx, 0x08B1EB50u, {self});
}

// value -= rate * step; returns the object.
void func_08B28F34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float rate = float_at(rt, self + 4u);
    const float value = float_at(rt, self);
    const float change = psp_mul(rate, ctx.fpr[12]);
    put_float(rt, self, value - change);
    ctx.fpr[0] = change;
    ctx.gpr[2] = self;
}

// The 64-bit value kept at +0x20.
void func_08B29320(Runtime &rt, AllegrexContext &ctx) {
    const u32 high = word(rt, ctx.gpr[4] + 0x24u);
    const u32 low = word(rt, ctx.gpr[4] + 0x20u);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// Clears the object, with -1 in two fields.
void func_08B2ED7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x10u, 0xFFFFFFFFu);
    put(rt, self, 0u);
    rt.memory().store8(self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// Adds the scalar to both floats of the pair.
void func_08B4A528(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = ctx.gpr[4];
    const float x = float_at(rt, pair);
    const float y = float_at(rt, pair + 4u);
    ctx.fpr[0] = x + ctx.fpr[12];
    ctx.fpr[12] = ctx.fpr[12] + y;
    put_float(rt, pair, ctx.fpr[0]);
    put_float(rt, pair + 4u, ctx.fpr[12]);
}

// Subtracts the scalar from both floats of the pair.
void func_08B4A544(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = ctx.gpr[4];
    const float x = float_at(rt, pair) - ctx.fpr[12];
    const float y = float_at(rt, pair + 4u) - ctx.fpr[12];
    put_float(rt, pair, x);
    put_float(rt, pair + 4u, y);
    ctx.fpr[0] = x;
}

// Divides both floats of the pair by the scalar.
void func_08B4A57C(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = ctx.gpr[4];
    const float x = float_at(rt, pair) / ctx.fpr[12];
    const float y = float_at(rt, pair + 4u) / ctx.fpr[12];
    put_float(rt, pair, x);
    put_float(rt, pair + 4u, y);
    ctx.fpr[0] = x;
}

// The 64-bit constant pair at 0x08C88094.
void func_08B8C410(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x08C88094u;
    ctx.gpr[2] = word(rt, 0x08C88094u);
    ctx.gpr[3] = word(rt, 0x08C88094u + 4u);
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_08BAE4EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBF428u;
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x14u, 0x08CC2760u);
    gt::tail_call(ctx, 0x08B64654u, {self, 0x08CC2760u});
}

// Installs both vtables.
void func_08BAE508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x14u, 0x08CC2760u);
    ctx.gpr[2] = 0x08CBF428u;
    ctx.gpr[3] = 0x08CC2760u;
}

// Constructor step: installs both vtables, then jumps to the base step.
void func_08BAE574(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBF428u;
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0xCu, 0x08CC2760u);
    gt::tail_call(ctx, 0x08B64654u, {self, 0x08CC2760u});
}

// Installs both vtables.
void func_08BAE688(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0xCu, 0x08CC2760u);
    ctx.gpr[2] = 0x08CBF428u;
    ctx.gpr[3] = 0x08CC2760u;
}

// Installs a vtable and writes the second word at the offset the vtable gives.
void func_08C70A34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = word(rt, ctx.gpr[5]);
    const u32 value = word(rt, ctx.gpr[5] + 4u);
    const u32 offset = word(rt, table - 12u);
    put(rt, self, table);
    put(rt, self + offset, value);
    ctx.gpr[2] = offset;
    ctx.gpr[3] = table;
}

// Copies one byte for a length of 1, else jumps to the general copy.
void func_08C73758(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
    if (ctx.gpr[6] != 1u) {
        gt::tail_call(ctx, 0x08B79A88u, {});
        return;
    }
    const u32 byte = rt.memory().load8(ctx.gpr[5]);
    rt.memory().store8(ctx.gpr[4], static_cast<std::uint8_t>(byte));
    ctx.gpr[2] = byte;
}

// Sets the length of a string and writes the terminator.
void func_08C73F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 length = ctx.gpr[5];
    const std::uint8_t terminator = rt.memory().load8(0x08CDBE28u);
    const u32 end = self + length;
    put(rt, self + 8u, 0u);
    put(rt, self, length);
    rt.memory().store8(end + 0xCu, terminator);
    ctx.gpr[2] = end;
    ctx.gpr[3] = terminator;
}

// Address 0x1C into the nested object, 0 without one.
void func_08866CB0(Runtime &rt, AllegrexContext &ctx) {
    u32 object = word(rt, word(rt, ctx.gpr[4]) + 0x5ACu);
    u32 result = 0u;
    if (object != 0u) result = word(rt, object + 0x5C8u) + 0x1Cu;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Forwards to the object at +0xC, when there is one.
void func_088A9180(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x0895534Cu, {object});
}

// Forwards to the object at +0xC, when there is one.
void func_088A91D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08955540u, {object});
}

// Forwards to the object at +0xC, when there is one.
void func_088A9504(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x0893A808u, {object});
}

// A 64-bit field of the object at +4, 0 without one.
void func_088CE3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[4] = object;
    u32 low = 0u;
    u32 high = 0u;
    if (object != 0u) {
        low = word(rt, object + 8u);
        high = word(rt, object + 0xCu);
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// A 64-bit field of the object at +4, 0 without one.
void func_088CE50C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[4] = object;
    u32 low = 0u;
    u32 high = 0u;
    if (object != 0u) {
        low = word(rt, object + 0x10u);
        high = word(rt, object + 0x14u);
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// Calls the routine on the object at +0x5C8 of the one at +4.
void func_088CE828(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[2] = owner;
    call(rt, ctx, 0x08917888u, {word(rt, owner + 0x5C8u)});
}

// Calls the routine on the object at +0x5C8 of the one at +4.
void func_088CEA14(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[2] = owner;
    call(rt, ctx, 0x08917898u, {word(rt, owner + 0x5C8u)});
}

// 1, or the word at +4 when the object is on and byte +0x15 is clear.
void func_089097C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = 1u;
    if (rt.memory().load8(self) != 0u && rt.memory().load8(self + 0x15u) == 0u) result = word(rt, self + 4u);
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// 100 times the halfword at +0x36 of the object at +4.
void func_08931868(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x36u))));
    const u32 twenty = (index << 2) + (index << 4);
    ctx.gpr[2] = twenty + (twenty << 2);
    ctx.gpr[3] = twenty << 2;
}

// 0 when the signed byte of the object at +8 is negative, else 1.
void func_08947AB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 8u);
    const s32 state = static_cast<std::int8_t>(rt.memory().load8(object + 0x77Du));
    ctx.fpr[0] = state < 0 ? 0.0f : 1.0f;
    ctx.gpr[2] = static_cast<u32>(state);
}

// Walks the circular list until it is back at its head.
void func_089FD58C(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = ctx.gpr[4];
    u32 node = word(rt, head);
    if (node != head) {
        node = word(rt, node);
        while (head != node) node = word(rt, node);
    }
    ctx.gpr[2] = node;
}

// Stores the seven fields of the record.
void func_08A33410(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x1Cu, ctx.gpr[11]);
    rt.memory().store16(self + 0x14u, static_cast<std::uint16_t>(ctx.gpr[5]));
    rt.memory().store8(self + 0x16u, static_cast<std::uint8_t>(ctx.gpr[6]));
    rt.memory().store8(self + 0x17u, static_cast<std::uint8_t>(ctx.gpr[7]));
    rt.memory().store8(self + 0x18u, static_cast<std::uint8_t>(ctx.gpr[8]));
    rt.memory().store8(self + 0x19u, static_cast<std::uint8_t>(ctx.gpr[9]));
    rt.memory().store8(self + 0x1Au, static_cast<std::uint8_t>(ctx.gpr[10]));
}

// Updates the flag word (bits 9 and 11 off, 10 on) and clears two counters.
void func_08A4CFAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 flags = word(rt, self + 0x58u);
    put(rt, self + 0x64u, 0u);
    flags &= ~0x200u;
    flags |= 0x400u;
    flags &= ~0x800u;
    put(rt, self + 0x58u, flags);
    put(rt, self + 0x68u, 0u);
    ctx.gpr[2] = flags;
}

// One of two global words, by the byte at +0x40.
void func_08A5A4C8(Runtime &rt, AllegrexContext &ctx) {
    if (rt.memory().load8(ctx.gpr[4] + 0x40u) != 0u) {
        ctx.gpr[2] = word(rt, 0x08CDF7C4u);
        return;
    }
    ctx.gpr[2] = word(rt, 0x08CDF7CCu);
}

// Marks the object and jumps to initialise the part at +8.
void func_08A76A54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    ctx.gpr[3] = 1u;
    rt.memory().store8(self + 4u, 1u);
    put(rt, self, 0u);
    gt::tail_call(ctx, 0x08A68FE4u, {self + 8u, 0x08CF6ED8u});
}

// Address of slot `index` (26 slots), or of the spare one when out of range.
void func_08AAC938(Runtime &, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    u32 slot = ctx.gpr[4] + (index << 2);
    const u32 inside = index < 0x1Au ? 1u : 0u;
    ctx.gpr[5] = inside;
    if (inside == 0u) slot = 0x08CF6FDCu;
    ctx.gpr[2] = slot;
}

// Counts down on message 10, then jumps to the common handler.
void func_08AB2BEC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 10u;
    if (ctx.gpr[5] == 10u) {
        const u32 count = word(rt, ctx.gpr[4] + 0x24u) - 1u;
        put(rt, ctx.gpr[4] + 0x24u, count);
        ctx.gpr[2] = count;
    }
    gt::tail_call(ctx, 0x08A70D40u, {});
}

} // namespace shape_batch_34
} // namespace gt::game

#define SHAPE34(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_34::name, gt::ReturnKind::kind)

SHAPE34(0x08C73F4Cu, func_08C73F4C, Word);
SHAPE34(0x0880A8A4u, func_0880A8A4, Word);
SHAPE34(0x0880A8C0u, func_0880A8C0, Word);
SHAPE34(0x0880D9F8u, func_0880D9F8, Word);
SHAPE34(0x0899218Cu, func_0899218C, Word);
SHAPE34(0x089FC76Cu, func_089FC76C, Word);
SHAPE34(0x0880D9DCu, func_0880D9DC, Word);
SHAPE34(0x08898648u, func_08898648, Word);
SHAPE34(0x088AF334u, func_088AF334, Void);
SHAPE34(0x088BB15Cu, func_088BB15C, Float);
SHAPE34(0x088E832Cu, func_088E832C, Word);
SHAPE34(0x088E9504u, func_088E9504, Word);
SHAPE34(0x088F1198u, func_088F1198, Word);
SHAPE34(0x08918EA8u, func_08918EA8, Float);
SHAPE34(0x08976B64u, func_08976B64, Word);
SHAPE34(0x08977088u, func_08977088, Word);
SHAPE34(0x08992170u, func_08992170, Word);
SHAPE34(0x089B5678u, func_089B5678, Word);
SHAPE34(0x089ED354u, func_089ED354, Word);
SHAPE34(0x089ED878u, func_089ED878, Word);
SHAPE34(0x08A0390Cu, func_08A0390C, Word);
SHAPE34(0x08A11F0Cu, func_08A11F0C, Void);
SHAPE34(0x08A5069Cu, func_08A5069C, Word);
SHAPE34(0x08A61A84u, func_08A61A84, Word);
SHAPE34(0x08ABD198u, func_08ABD198, Word);
SHAPE34(0x08AC2B90u, func_08AC2B90, Word);
SHAPE34(0x08AF11ACu, func_08AF11AC, Word);
SHAPE34(0x08AF3E2Cu, func_08AF3E2C, Word);
SHAPE34(0x08B08A3Cu, func_08B08A3C, Word);
SHAPE34(0x08B15530u, func_08B15530, Word);
SHAPE34(0x08B15B98u, func_08B15B98, Word);
SHAPE34(0x08B1EC58u, func_08B1EC58, Word);
SHAPE34(0x08B28F34u, func_08B28F34, Word);
SHAPE34(0x08B29320u, func_08B29320, DoubleWord);
SHAPE34(0x08B2ED7Cu, func_08B2ED7C, Word);
SHAPE34(0x08B4A528u, func_08B4A528, Void);
SHAPE34(0x08B4A544u, func_08B4A544, Void);
SHAPE34(0x08B4A57Cu, func_08B4A57C, Void);
SHAPE34(0x08B8C410u, func_08B8C410, DoubleWord);
SHAPE34(0x08BAE4ECu, func_08BAE4EC, Word);
SHAPE34(0x08BAE508u, func_08BAE508, Word);
SHAPE34(0x08BAE574u, func_08BAE574, Word);
SHAPE34(0x08BAE688u, func_08BAE688, Word);
SHAPE34(0x08C70A34u, func_08C70A34, Word);
SHAPE34(0x08C73758u, func_08C73758, Word);
SHAPE34(0x08C73F64u, func_08C73F64, Word);
SHAPE34(0x08866CB0u, func_08866CB0, Word);
SHAPE34(0x088A9180u, func_088A9180, Word);
SHAPE34(0x088A91D4u, func_088A91D4, Word);
SHAPE34(0x088A9504u, func_088A9504, Word);
SHAPE34(0x088CE3CCu, func_088CE3CC, DoubleWord);
SHAPE34(0x088CE50Cu, func_088CE50C, DoubleWord);
SHAPE34(0x088CE828u, func_088CE828, Word);
SHAPE34(0x088CEA14u, func_088CEA14, Word);
SHAPE34(0x089097C0u, func_089097C0, Word);
SHAPE34(0x08931868u, func_08931868, Word);
SHAPE34(0x08947AB8u, func_08947AB8, Float);
SHAPE34(0x089FD58Cu, func_089FD58C, Word);
SHAPE34(0x08A33410u, func_08A33410, Void);
SHAPE34(0x08A4CFACu, func_08A4CFAC, Word);
SHAPE34(0x08A5A4C8u, func_08A5A4C8, Word);
SHAPE34(0x08A76A54u, func_08A76A54, Word);
SHAPE34(0x08AAC938u, func_08AAC938, Word);
SHAPE34(0x08AB2BECu, func_08AB2BEC, Word);
