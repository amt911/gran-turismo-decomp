// New batch main 531: hand-written structured C from `tools.disasm` for the functions of main-session batch 531.
// Nothing is verified yet: the synthetic cases and the differential gate come later. Each body keeps the original's
// call order, delay slots (the store/sub that runs before the jal), every argument register a callee reads, the
// signedness of the shifts/compares and the v0 of every exit path (a tail call leaves v0 to the target).
//
// Families here: six 132-byte functions (a locked teardown, a state machine with two virtual slots, a boot-status
// probe, a table reset, a byte/block copy helper and a derived destructor); two std::string wrappers over a byte
// field; a locked table reset; a flag-setter that also queues a record; a free-list unlink; a hash walker; a record
// getter that locks and then tail-calls slot 0x1C; a destructor over 13 owned slots; a three-call query; and
// sixteen "format a value into a std::string" wrappers from the same library.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_531 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Runs the guest function at `target` and keeps its results in the caller's context like the original's `jal` does:
// v0 / v1 / f0 are the callee's, and a1 is its leftover $a1 (a caller-saved register a later call in the original
// would still see). Arguments go in a0-a3/t0-t3; registers past the list keep their current value, as in the asm.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same with float arguments ($f12..) as well.
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// `lw v0, 0(object); lw v1, slot(v0); jalr v1`: at entry v0 = the vtable and v1 = the target.
u32 call_vtable_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call(rt, ctx, ctx.gpr[3], arguments);
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: at entry v1 = the vtable and v0 = the target.
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ---- the std::string library wrappers (value-object pair 0x08A5BAD8 / 0x08A5B9EC, assert 0x08A5BB7C) -------------

constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kAssert = 0x08A5BB7Cu;

inline void keep_temporary(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, kAssign, {target, word(rt, temporary)});
    call(rt, ctx, kDestroy, {temporary});
}
inline void keep_string(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary, u32 object_address) {
    keep_temporary(rt, ctx, target, temporary);
    call(rt, ctx, kDestroy, {object_address});
}
inline u32 produce(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 object_address, u32 message) {
    call(rt, ctx, producer, {object_address});
    const u32 object = word(rt, object_address);
    if (object == 0u) call(rt, ctx, kAssert, {message});
    return object;
}
// The word at `field` of the produced object goes into a value object at value_offset; 0x08A76AAC formats it.
void string_of_field(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 field, u32 message, const GuestFrame &frame,
                     u32 object_offset, u32 value_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    put(rt, frame.at(value_offset), word(rt, object + field));
    call(rt, ctx, 0x08A76AACu, {frame.at(string_offset), frame.at(value_offset)});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// The value is `getter(object)`, formatted by 0x08A85B1C.
void string_of_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message, const GuestFrame &frame,
                      u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const u32 value = call(rt, ctx, getter, {object});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(string_offset), value});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// The value is `getter(object)` handed to 0x08A6D2D4.
void string_of_object_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message,
                             const GuestFrame &frame, u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const u32 value = call(rt, ctx, getter, {object});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(string_offset), value});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// The value is a float in f0 from `getter(object)`, formatted by 0x08A87EEC from $f12.
void string_of_float_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message,
                            const GuestFrame &frame, u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    call(rt, ctx, getter, {object});
    const float value = ctx.fpr[0];
    call_float(rt, ctx, 0x08A87EECu, {frame.at(string_offset)}, {value});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}

// ---- 0x08B09824 -----------------------------------------------------------------------------------------------------

// Under the lock at 0x08D473E8: func_08B09394(self->+0), func_08B3177C(self->+0 + 0x120), the virtual slot 0x20 of
// self->+0->+0x110 when it is set, and func_08B093D4(self) when the byte at self->+0 + 0x11C is set; the unlock is the
// tail call.

// ---- 0x08B181E0 -----------------------------------------------------------------------------------------------------

// Clears self->+0x1874, func_08B24D6C(self), the virtual slot 0x18 of self, then func_08B7B2E4(self + 0x1878):
// 0 runs func_08B25968(self) and 2 returns self intact; otherwise (and after the 0 case) virtual slot 0x1C(self, 1).

// ---- 0x08B322CC -----------------------------------------------------------------------------------------------------

// A bring-up probe: func_08B321C8() must be non-zero, then func_08B2EEB8(0x08D690FC), func_08C7AF50() and
// func_08C7AF48(0x8000, 0x11) must not be negative, and func_08C7AF38(0x08B322C4, 0) non-negative; its answer is
// kept at 0x08CE0C88 and the result is 1, else 0.

// ---- 0x08B82FFC -----------------------------------------------------------------------------------------------------

// When 0x08D72E4C holds 1: func_08C7ABB8 releases the four table pointers (0x08D740D8, 0x08D740EC, +4, +8) and the
// words 0x08D740E4 / 0x08D72E4C / 0x08D740E0 are cleared, answering 0; when it does not hold 1, the answer is
// 0x80440002 (a0's value at the early exit).

// ---- 0x08B8A43C -----------------------------------------------------------------------------------------------------

// func_08B8634C(a0, a1, a2, t0); when t0 is set, word(a0) + a1 is the destination: a single byte from a3 when t0 is 1,
// else func_08B79A88(destination, a3, t0). v0 is a0.

// ---- 0x08C798FC -----------------------------------------------------------------------------------------------------

// A derived destructor: the two vtable stores (+0 and +0xAC), func_08C786B4(self + 8), then the base vtable pair from
// 0x08CDC2F8 (its +4 / +8 words, the offset at first-0xC stored at self), self+4 cleared, the +0xAC vtable and
// func_08B6543C(self + 0xAC); the base destructor func_08B64654(self) is the tail call.

// ---- 0x08843E7C / 0x08843F04: std::string from a byte field ---------------------------------------------------------

// func_088435A8(object), func_08843404(object), byte at +0x80 into func_08A97A6C(string, byte); the string is assigned
// to target and both temporaries destroyed.
// The same wrapper reading the byte at +0x81.

// ---- 0x0885C538 -----------------------------------------------------------------------------------------------------

// Under the lock at self+8: func_0885E430(self->+4), the unlock, func_0885C3C8(self); then self->+0->+0x30/+0x34 are
// cleared and eight 8-byte entries at +0x38 store -1 in both words. v0 is the last entry's address (+0x38 of the base).

// ---- 0x0888D82C -----------------------------------------------------------------------------------------------------

// func_088DA788(self->+4, first) answers the object whose byte at +0x198 gets bit 0 set (flag 0, answering the object)
// or bit 1 set (flag set, queueing the 0x18-tagged record {second at +8, first at +0xC} to func_088936A4(self->+0x18)).
void func_0888D82C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);
    const u32 object = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u)});
    u32 state = byte_u(rt, object + 0x198u);
    if (flag == 0u) {
        state |= 1u;
        put8(rt, object + 0x198u, state);
        ctx.gpr[3] = state;
        ctx.gpr[2] = object;
        return;
    }
    state |= 2u;
    put8(rt, object + 0x198u, state);
    put(rt, frame.at(0u), 0x18u);
    put(rt, frame.at(8u), second);
    put(rt, frame.at(0xCu), first);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

// ---- 0x088A2364 -----------------------------------------------------------------------------------------------------

// Unlinks the free node `index` of the table at self->+0xC (a signed byte link per node): when the linked node is real
// it is marked -1 and func_088A2274 frees its 124-byte record (table self->+4); then `index` is marked and its record
// handed to func_088A2274 as the tail call.

// ---- 0x088BBC70 -----------------------------------------------------------------------------------------------------

// A hash walker: func_088C50B8(hash, self->+0x1C, byte at self->+0x24 + 0x10) starts it over self->+0x24->+0x11 words,
// func_088C5324 feeds it (count + 1) times (a negative count skips the loop) and func_088C50C4 finishes it.

// ---- 0x088DA8DC -----------------------------------------------------------------------------------------------------

// func_088E89CC(self->+0xC0 + 760*index), then the object func_088F8D58(self->+0x14C, index) is locked by
// func_088F8938, its virtual slot 0x10 is called with 0 and slot 0x1C(object, 0) is the tail call.

// ---- 0x0891FE68 -----------------------------------------------------------------------------------------------------

// A destructor: the 13 slots +0x250 .. +0x280 each release their object through virtual slot 4 and are cleared; then
// func_08925FF8(self) and the base destructor func_08B64654(self) as the tail call.

// ---- 0x08930F8C -----------------------------------------------------------------------------------------------------

// func_08931900(self) answers a pair; -1/-1 answers 0. Otherwise object = func_089363FC(self), value =
// func_08936578(object, $a1, low, high), and the answer is 1 when func_08938CB4(word(0x08CF2980), value, second) is
// non-zero, else 0.

// ---- 0x0896DC4C .. 0x089F2BA8: std::string wrappers ----------------------------------------------------------------


} // namespace
} // namespace new_batch_main_531
} // namespace gt::game

#define NEW531(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_531::name, gt::ReturnKind::kind)
NEW531(0x0888D82Cu, func_0888D82C, Word);
