// Main-session batch 532: 30 functions the extra seeds made emittable, hand-written as structured C from `tools.disasm`.
// Twenty of them are one family GT's parameter tables use everywhere: build a temporary key object on the frame, look the
// object up, read one value out of it, assign the result into the caller's string and destroy both temporaries. The rest
// are destructor-shaped bodies (vtable stores, virtual releases), a binary-tree insert, a handle-driven record walk and
// two 16-byte record copies. No names: none has evidence. Unverified drafts: the gate decides which of them register.
//
// Nothing here is copied from the recompiler's output. Call order, delay slots and the v0 of every exit path are the
// original's; argument registers the callee reads are set as the original sets them, and the callee-saved registers
// (s0-s7, f20+) are left untouched, which is what the prologues' save/restore amounts to.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_532 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order;
// what is not passed stays as the caller had it). Afterwards v0 is the callee's, as after the `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee whose $f0 the next instruction reads: v0 / v1 / f0 come back as the callee left them.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// A call with float arguments in $f12, $f13, … as well; the whole result is handed back.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 and v1 are what the callee starts with (a slot that never writes v0
// answers its own address).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_indirect(rt, ctx, ctx.gpr[2], arguments);
}
// The other spelling, `lw v0, 0(object); lw v1, slot(v0); jalr v1` (`lui v0` in between keeps its value): here v0 is the
// vtable, which is what a slot that never writes v0 answers.
u32 call_vtable_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                      std::initializer_list<u32> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call_floats(rt, ctx, ctx.gpr[3], arguments, {}).v0;
}

// The null-object assert of the value-object library: func_08A5BB7C(text).
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;

// `producer(object)` fills a value object at `object_address`; a null one trips the library assert at `message`.
u32 produce(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 object_address, u32 message) {
    call(rt, ctx, producer, {object_address});
    const u32 object = word(rt, object_address);
    if (object == 0u) call(rt, ctx, kAssert, {message});
    return object;
}
// The end of a body that built a value object at `temporary`: assigned to `target` (skipped when the target is that
// temporary itself), then the temporary is destroyed.
void keep_temporary(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, kAssign, {target, word(rt, temporary)});
    call(rt, ctx, kDestroy, {temporary});
}
// The same, then the object the value was read from is destroyed too.
void keep_string(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary, u32 object_address) {
    keep_temporary(rt, ctx, target, temporary);
    call(rt, ctx, kDestroy, {object_address});
}

// Wrapper shape 1: the value is the word at `field` of the produced object, copied into the frame at `value_offset`;
// func_08A76AAC builds the string from its address.
void string_of_field(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 field, u32 message, const GuestFrame &frame,
                     u32 object_offset, u32 value_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    put(rt, frame.at(value_offset), word(rt, object + field));
    call(rt, ctx, 0x08A76AACu, {frame.at(string_offset), frame.at(value_offset)});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// Wrapper shape 2: the value is `getter(object)`, handed to func_08A85B1C(string, value).
void string_of_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message, const GuestFrame &frame,
                      u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const u32 value = call(rt, ctx, getter, {object});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(string_offset), value});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// Wrapper shape 3: `getter(object)` answers a float in $f0, put in $f12 for func_08A87EEC(string).
void string_of_float_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message,
                            const GuestFrame &frame, u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const float value = call_float(rt, ctx, getter, {object});
    call_floats(rt, ctx, 0x08A87EECu, {frame.at(string_offset)}, {value});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// Wrapper shape 4: the value is `getter(object)` again, handed to func_08A6D2D4(string, value).
void string_of_object_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message,
                             const GuestFrame &frame, u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const u32 value = call(rt, ctx, getter, {object});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(string_offset), value});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}
// The variant whose temporary sits at sp + 8, the word of the looked-up object at sp and the value at sp + 4.
void field_insert(Runtime &rt, AllegrexContext &ctx, u32 create, u32 null_text, u32 field) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(8u);
    const u32 slot = frame.at(4u);
    call(rt, ctx, create, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, kAssert, {null_text});
    put(rt, frame.at(0u), word(rt, object + field));
    call(rt, ctx, 0x08A76AACu, {slot, frame.at(0u)});
    if (destination != slot) call(rt, ctx, kAssign, {destination, word(rt, slot)});
    call(rt, ctx, kDestroy, {slot});
    call(rt, ctx, kDestroy, {temporary});
}

// --- the wrapper family -------------------------------------------------------------------------------------------

void func_08A3B2A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    string_of_getter(rt, ctx, 0x08A3A9D0u, 0x08A3A328u, 0x08CAD544u, frame, 0u, 4u);
}
// 0x08A406E4: the object func_08A3F684 builds at frame+4 (null trips 0x08CADA84); func_08A4064C formats it into the
// string at frame+0 with a 0x80-byte buffer at frame+8.

// --- one-off bodies -----------------------------------------------------------------------------------------------

// 0x08A073E0 (the object arrives in a0 AND a1; a1 is the one that is kept): func_089A8B68(object) with its $f0 kept
// aside, func_089A8B80(object), then the object's virtual slot 0x10C with a1 = word(0x08C8CC00), a2 = 2, a3 = the
// frame record {0, 0, first $f0, second $f0} and t0 = t1 = 0. The `bne` self-loop in the original only burns v0, which
// the `lui` right after overwrites.

// 0x08A19BA0 (self, value, holder): self->+0x28 = value; the object at *holder answers self->+0x2C through its virtual
// slot 0xDC (a1 = 0) and self->+0x30 is its word at +0x1C. A null *holder trips 0x08CA9DAC both times.

// 0x08B26D0C(base, first, index, link) → index, or `first` on the one path where the `bltzl` skips its delay: the
// insert of node `index` (16-byte nodes, key at +0 compared unsigned, signed 16-bit link at +6) into the tree rooted at
// `first`. `first` < 0 is the empty tree; otherwise the walk starts at node[first] and follows the links while the key
// does not sort before a node's, then the parent's link is rewritten with `index` and node[index] inherits the link it
// displaced. v0 is `index` unless the walk stopped with a negative parent (a1 then still holds `first`).

// 0x08B63A70(self, key, value, bias) → 1 when a record matched, 0 when the walk ran out: func_08B63614 decodes the
// handle at self->+0xC - bias - 1 into frame+0, func_08B63924(class, handle) makes the object, func_08B639D8(object,
// key, &value) tests it, and the decode restarts from the answer until one fails.

// 0x08BBEC68(begin, end, out) → out advanced past the last copy: each 16-byte record of [begin, end) is placed by
// func_08B9432C(out, record) and its words +0xC, +4, +8 copied; out = 0 skips the copy but still counts the record.

// 0x08BBF048(begin, end, out): the body above, instruction for instruction (a second emitted copy of one template).

// 0x0882FB48: the one member of the insert family that converts before it destroys the temporary — 0x0885EDF8's record
// is read at +0x5BA (a byte) and func_08A97A6C builds the value at frame+0 from it.
void func_0882FB48(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, kAssert, {0x08C9A2F8u});
    const u32 found = call(rt, ctx, 0x088294D0u, {object});
    const u32 record = call(rt, ctx, 0x0885EDF8u, {found});
    call(rt, ctx, kDestroy, {temporary});
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0u), rt.memory().load8(record + 0x5BAu)});
    if (destination != frame.at(0u)) call(rt, ctx, kAssign, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, kDestroy, {frame.at(0u)});
}

// 0x088333C0: create(frame+4) → lookup → destroy(frame+4) → 0x0885EDF8, whose result plus 0xC is the value.
void func_088333C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, kAssert, {0x08C9A2F8u});
    const u32 found = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, kDestroy, {temporary});
    const u32 converted = call(rt, ctx, 0x0885EDF8u, {found});
    call(rt, ctx, 0x08848DB8u, {frame.at(0u), converted + 0xCu});
    if (destination != frame.at(0u)) call(rt, ctx, kAssign, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, kDestroy, {frame.at(0u)});
}

// 0x0884BA94 / 0x0884BB28: create(frame+0) → lookup → the conversion's 64-bit answer (v0 low, v1 high, a1 untouched)
// goes to func_08A5DEE8(frame+4, a1, v0, v1); the frame+4 object is assigned and both temporaries destroyed.

// 0x088512FC: the conversion 0x088A5AE4 answers a float in $f0, put in $f12 for func_08A87EEC(frame+0).
void func_088512FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, kAssert, {0x08C9D3BCu});
    const u32 found = call(rt, ctx, 0x08854678u, {object});
    call(rt, ctx, kDestroy, {temporary});
    const float value = call_float(rt, ctx, 0x088A5AE4u, {found});
    call_floats(rt, ctx, 0x08A87EECu, {frame.at(0u)}, {value});
    if (destination != frame.at(0u)) call(rt, ctx, kAssign, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, kDestroy, {frame.at(0u)});
}

// 0x08869BB4 (self, key, value, $f12 = amount): under the object's lock func_08B344E0(self), find the entry at +0x1B0
// with func_0886A020, take its member 4 (func_0886A9A0), and the object func_08B93734 answers gets
// func_0887051C($f12 = 0, $f13 = amount, $f14 = 0); the lock is released in a tail call.

// 0x088E59A0(self): each of the members at +4 (only when it exists) and +0 has its virtual slot 0x10 called and its
// +0x530 word cleared; then func_08B08D54 / func_08B08D84 run on the first member's +0xA8, and v0 = (its virtual slot
// 0x38 answered non-zero).
void func_088E59A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 second = word(rt, self + 4u);
    if (second != 0u) {
        call_vtable_in_v0(rt, ctx, second, 0x10u, {second});
        put(rt, word(rt, self + 4u) + 0x530u, 0u);
    }
    call_slot(rt, ctx, word(rt, self), 0x10u, {word(rt, self)});
    put(rt, word(rt, self) + 0x530u, 0u);
    call(rt, ctx, 0x08B08D54u, {word(rt, word(rt, self) + 0xA8u)});
    call(rt, ctx, 0x08B08D84u, {word(rt, word(rt, self) + 0xA8u), 0u});
    ctx.gpr[2] = 0u < call_slot(rt, ctx, word(rt, self), 0x38u, {word(rt, self)}) ? 1u : 0u;
}

// 0x089B9794 / 0x08A024C8: the temporary at frame+8, the word it holds at +0x70 / +0xF8 in frame+0, the value at
// frame+4.

// 0x089BA264: the temporary at frame+0, the object's virtual slot 0x114 at frame+4, the slot at frame+8.
void func_089BA264(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 argument = frame.at(4u);
    const u32 slot = frame.at(8u);
    call(rt, ctx, 0x089BA1E4u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, kAssert, {0x08CA5C04u});
    put(rt, argument, call_slot(rt, ctx, object, 0x114u, {object}));
    call(rt, ctx, 0x08A76AACu, {slot, argument});
    if (destination != slot) call(rt, ctx, kAssign, {destination, word(rt, slot)});
    call(rt, ctx, kDestroy, {slot});
    call(rt, ctx, kDestroy, {temporary});
}
// func_089BA264 with other constants:
void func_0896585C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 argument = frame.at(4u);
    const u32 slot = frame.at(8u);
    call(rt, ctx, 0x089657BCu, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, kAssert, {0x08CA2498u});
    put(rt, argument, call_slot(rt, ctx, object, 0x118u, {object}));
    call(rt, ctx, 0x08A76AACu, {slot, argument});
    if (destination != slot) call(rt, ctx, kAssign, {destination, word(rt, slot)});
    call(rt, ctx, kDestroy, {slot});
    call(rt, ctx, kDestroy, {temporary});
}

// 0x089BEE8C (a1 = the key, a2 = the count, a3 = the source): with a positive count the object at *a3 decides the flag
// through its virtual slot 0x3C (non-zero answers 1; a null object trips 0x08CA5E6C); the record func_089BEE4C(frame,
// key) then gets the flag at +0x2AC (a null one trips 0x08CA5EB4) and is destroyed.
} // namespace
} // namespace new_batch_main_532
} // namespace gt::game

#define NEW532(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_532::name, gt::ReturnKind::kind)
NEW532(0x0882FB48u, func_0882FB48, Word);
NEW532(0x088333C0u, func_088333C0, Word);
NEW532(0x088512FCu, func_088512FC, Word);
NEW532(0x088E59A0u, func_088E59A0, Word);
NEW532(0x089BA264u, func_089BA264, Word);
NEW532(0x0896585Cu, func_0896585C, Word);
NEW532(0x08A3B2A8u, func_08A3B2A8, Word);
