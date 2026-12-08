// New batch, main session 541: drafted from tools.disasm. These were never verified because the gate could not run
// them with useful inputs; the shape lines in /tmp/claude-1000/shapes_main541.txt describe the argument structs so the
// synthetic generator can build valid inputs. Before registering: run the four audits (frame_audit, literal_check,
// sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_541_p16 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call whose result is a float in $f0: v0 starts as the target (the callee's own
// address), as call_indirect does for the word-returning case.
float call_virtual_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// 0x08A4FB80 (a0 = object): looks up a record, fills the four bytes at +4..+7 and the half at +0x12; v0 = 1 on
// success, 0 when either lookup fails.

// 0x08AB4168 (a0 = returned object, a1 = an argument, a2 = pointer to the source object): builds a temporary from
// the source's virtual slot 0x3C, gives it to a1, releases it, then returns a0.

// 0x08BE5DC0 (a0 = container, a1 = destination, a2 = source): copes `count` 0x28-byte records from a2 into a1, where
// count = (*(a0+4) - a2) / 0x28, then finishes the tail with 0x08BE593C; v0 = a1.

// 0x08BECA44 (a0 = container, a1 = element buffer): drops the record at a1 by shifting the following 0x30-byte
// records down one slot, then destroys the vacated last record through its virtual slot 0; v0 = a1.

// 0x08BEDF34 (a0 = sentinel, a1 = an argument, a2 = another): walks the circular list at *(a0) (nodes followed at
// +0) until it comes back to a0, and for every node whose +8 matches, allocates and copies it, then unlinks it.

// 0x08C0D458 (a0 = container, a1 = position, a2 = source record): inserts a 0x40-byte record before `position`,
// growing through 0x08C0D100 when the range is empty or the position is not the tail; v0 = the slot address.

// 0x08C20910 (a0 = object, a1 = list): for every pair in the object's +8 count, stores two words of the list into
// whatever the temporary at sp holds through its virtual slot 0xA0.

// 0x08C49C28 (a0 = container, a1 = destination, a2 = source): copies `count` 0x54-byte records from a2 to a1 with
// count = (*(a0+4) - a2) / 0x54, then releases the tail with 0x08C47024; v0 = a1.

// 0x08936FAC (a0 = object): installs the vtable 0x08CC67B8, destroys the 0x2C-slot arrays at +0x8C and +0x13C and
// the two at +0x1EC / +0x1F0, tears down +0x2D0 and +0x1F4, then tail-calls 0x08B64654(this).

// 0x089C0450 (a0 = output, a1 ignored, a2 = selector, a3 = pointer to the source object): selector > 0 stores the
// source's virtual slot 0x3C at +0x248 of the object at sp+8; otherwise reads +0x248 into the output.

// 0x08A083F0 (a0 = output, a2 = selector, a3 = pointer to the source object): selector > 0 takes the source's
// virtual slot 0x3C, else -1; the temporary at sp+4 then answers through its virtual slot 0x1B0 with that value and
// the result is turned into the output by 0x08A87EEC.

// The float-member getter/setter family (0x08A394CC, 0x089C2AC8, 0x089C2BB0): a2 > 0 stores the source's virtual
// slot 0x54 result at `offset` of the looked-up object; else reads `offset` into the output through 0x08A87EEC.
void float_member(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 assert_object, u32 assert_source, u32 offset) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call(rt, ctx, lookup, {sp + 8u});
        const u32 object = word(rt, sp + 8u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_object});
        const u32 node = word(rt, source);
        if (node == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_source});
        const float value = call_virtual_float(rt, ctx, word(rt, word(rt, node) + 0x54u), {node});
        put_float(rt, object + offset, value);
        call(rt, ctx, 0x08A5B9ECu, {sp + 8u});
    } else {
        call(rt, ctx, lookup, {sp});
        const u32 object = word(rt, sp);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_object});
        const float value = float_at(rt, object + offset);
        (void)call_guest(rt, ctx, 0x08A87EECu, {sp + 4u}, {value});
        if (out != sp + 4u) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp + 4u)});
        call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
        call(rt, ctx, 0x08A5B9ECu, {sp});
    }
}

// After a call the asm leaves v0, v1 and f0 as the callee returned them, on every path.
void take_result_089C2AC8(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
}

// 0x089C2AC8 (a0 = out, a2 = selector, a3 = source): the same float-member accessor as float_member, at +0x90.
// Written out in full so that v1, f0, f12 and a1 follow the asm on each path.
void func_089C2AC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    // Prologue spills: callees see them in memory, and keep s0-s2 as the asm sets them.
    put(rt, sp + 0x14u, ctx.gpr[17]);
    ctx.gpr[17] = out;
    put(rt, sp + 0x10u, ctx.gpr[16]);
    ctx.gpr[16] = source;
    put(rt, sp + 0x1Cu, ctx.gpr[31]);
    put(rt, sp + 0x18u, ctx.gpr[18]);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        ctx.gpr[18] = sp + 8u;
        take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x089C2238u, {sp + 8u}, {}));
        const u32 object = word(rt, sp + 8u);
        ctx.gpr[17] = object;
        if (object == 0u) take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CA6164u}, {}));
        const u32 node = word(rt, source);
        ctx.gpr[16] = node;
        if (node == 0u) take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CA6138u}, {}));
        const u32 vtable = word(rt, node);
        const u32 target = word(rt, vtable + 0x54u);
        ctx.gpr[2] = target;
        ctx.gpr[3] = vtable;
        const GuestResult result = call_guest(rt, ctx, target, {node}, {});
        take_result_089C2AC8(ctx, result);
        put_float(rt, object + 0x90u, result.f0);
        take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5B9ECu, {sp + 8u}, {}));
    } else {
        take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x089C2238u, {sp}, {}));
        const u32 object = word(rt, sp);
        ctx.gpr[16] = object;
        if (object == 0u) take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CA6164u}, {}));
        const float value = float_at(rt, object + 0x90u);
        ctx.fpr[12] = value;
        ctx.gpr[16] = sp + 4u;
        take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A87EECu, {sp + 4u}, {value}));
        // The delay slot of `beq out, sp+4` loads a1 on both paths.
        ctx.gpr[5] = word(rt, sp + 4u);
        if (out != sp + 4u) take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp + 4u)}, {}));
        take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5B9ECu, {sp + 4u}, {}));
        take_result_089C2AC8(ctx, call_guest(rt, ctx, 0x08A5B9ECu, {sp}, {}));
    }
    ctx.gpr[31] = word(rt, sp + 0x1Cu);
    ctx.gpr[18] = word(rt, sp + 0x18u);
    ctx.gpr[17] = word(rt, sp + 0x14u);
    ctx.gpr[16] = word(rt, sp + 0x10u);
}

// 0x08A41554 (a0 = object returned and read at +0, a1 = list): walks the list from *(a1+0x38) to the sentinel
// a1+0x30; for each node builds a temporary from its +0x10 and pushes it into the vector at (*(a0))+0x14.

// 0x08BBF7E8 (a0 = source begin, a1 = source end, a2 = destination): copy-constructs every 0x14-byte element of the
// source range into the destination, cloning the 16-byte sub-vector at +4..+0xF; v0 = the destination end.

// The two-step property accessor (0x08828BA4 / 0x08828C8C): a2 > 0 writes a boolean from the source's virtual slot
// 0x3C through set_fn, else reads through get_fn into the output built by 0x08A97A6C.
void property_pair(Runtime &rt, AllegrexContext &ctx, u32 get_fn, u32 set_fn) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    call(rt, ctx, 0x088248E4u, {sp + 4u});
    const u32 object = word(rt, sp + 4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 holder = word(rt, object + 0x14u);
    call(rt, ctx, 0x08A5B9ECu, {sp + 4u});
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 node = word(rt, source);
        if (node == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, node) + 0x3Cu), {node});
        call(rt, ctx, set_fn, {holder, value != 0u ? 1u : 0u});
    } else {
        const u32 value = call(rt, ctx, get_fn, {holder});
        call(rt, ctx, 0x08A97A6Cu, {sp, value});
        if (out != sp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
        call(rt, ctx, 0x08A5B9ECu, {sp});
    }
}


// 0x08833574 (a0 = output): resolves an object through three lookups, and for a positive count builds and copies a
// range of that many entries into the output through 0x08A44D9C.

// 0x08834104 (a0 = output, a2 = selector, a3 = pointer to the source object): resolves an object, feeds the source's
// virtual slot 0x3C (or zero for selector <= 0) through 0x0885E22C and builds the output with 0x08A97A6C.

// 0x0884C8E8 (a0 = output, a2 = selector, a3 = pointer to the source object): a signed half at +0x22 of the looked-up
// object; selector > 0 stores the source's virtual slot 0x3C there, else reads it into the output.

// 0x0885017C (a0 = output): resolves an object, copies its +0x248..+0x254 block into a 0x10-byte allocation, hands
// it to 0x08A52AB8, then bumps the global counter at 0x08CE2CEC and returns its new value.

// 0x088BE160 (a0 = object): advances the small state machine held at *(a0+0x24) from the byte fields +0x10..+0x13
// and re-evaluates the float at +0x1C from the tables (virtual/thunk 0x08BDEE0) or from *(a0+4)+0x1360.

} // namespace

#define NEW541(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_541_p16::name, gt::ReturnKind::kind)
NEW541(0x089C2AC8u, func_089C2AC8, Void);
} // namespace new_batch_main_541_p16
} // namespace gt::game
