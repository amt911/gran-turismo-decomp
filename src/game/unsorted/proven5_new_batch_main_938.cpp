// New batch 938 (main session): functions no gated batch registers, written by hand from `tools/disasm` as structured
// C (named locals, `G[n]` only at the call boundary). Draft batch, not yet verified by the differential gate; the input
// shapes of its arguments live in /home/andres/repos/gt-ops/shapes/shapes_main938.txt.
// Two families repeat. The bulk are the std::string reporters of the 0x08A5xxxx value-object library: a constructor
// (producer) fills a frame slot, a null object trips that library's assert, a getter/field of the object is formatted
// into a second frame slot, and the result is assigned to a0 (unless a0 is the temporary itself) and both temporaries
// released. The rest are: a virtual-call reporter over a 6-word frame record, an assignment pair, the formatter wrapper
// at frame 0xA0, and the 16-byte-node ordered-tree insert of 0x08B26D0C.
// `tools.sp_loads` lists 27 `lw $s0, 0x0($sp)` / `lw $s0, 0x4($sp)` in the reporters: s0 is reused there as the produced
// object (the caller's s0 is restored from 0x10($sp) at the end), which the shape helpers model as a local, so the flag
// is benign.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_938_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same where the code after the call reads v1 / f0: those are the callee's, as after the `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// The same with a float argument in $f12.
u32 call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Saves the caller's callee-saved registers and restores them on scope exit: the body sets them where the asm sets them
// (a callee may read them) and the caller's values come back.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx) {
        for (const unsigned reg : registers) {
            indexes_[count_] = reg;
            values_[count_] = ctx.gpr[reg];
            ++count_;
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < count_; ++i) ctx_.gpr[indexes_[i]] = values_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned indexes_[8]{};
    u32 values_[8]{};
    unsigned count_{};
};

// The value-object library: 0x08A5BAD8(dst, src word) assigns, 0x08A5B9EC(object) releases, 0x08A5BB7C(message) asserts.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kAssert = 0x08A5BB7Cu;

// Shape 1 (34 instructions, frame 0x20): `producer(frame+0)` leaves the object at frame+0; `getter(object)`'s word goes
// through 0x08A85B1C into the string at frame+4; the string is assigned to a0 unless a0 is that string; both released.
void string_of_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message) {
    const u32 target = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u});
    GuestFrame frame(ctx, 0x20u);
    const u32 object_slot = frame.at(0u);
    const u32 string_slot = frame.at(4u);
    ctx.gpr[18] = target;
    ctx.gpr[17] = string_slot;
    ctx.gpr[4] = object_slot;
    call_set(rt, ctx, producer, {object_slot});
    ctx.gpr[4] = message;  // the `bnez` delay slot
    ctx.gpr[16] = word(rt, object_slot);
    if (ctx.gpr[16] == 0u) call_set(rt, ctx, kAssert, {message});
    const u32 value = call_set(rt, ctx, getter, {ctx.gpr[16]});
    call_set(rt, ctx, 0x08A85B1Cu, {string_slot, value});
    if (target != string_slot) call_set(rt, ctx, kAssign, {target, word(rt, string_slot)});
    call_set(rt, ctx, kRelease, {string_slot});
    call_set(rt, ctx, kRelease, {object_slot});
}

// Shape 2 (34 instructions, frame 0x20): the object at frame+4, the string at frame+0; `getter(object)`'s word goes
// through 0x08A6D2D4(string, word), then the usual assignment and release.
void string_of_object_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message) {
    const u32 target = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u});
    GuestFrame frame(ctx, 0x20u);
    const u32 string_slot = frame.at(0u);
    const u32 object_slot = frame.at(4u);
    ctx.gpr[18] = object_slot;
    ctx.gpr[17] = target;
    ctx.gpr[4] = object_slot;
    call_set(rt, ctx, producer, {object_slot});
    ctx.gpr[4] = message;
    ctx.gpr[16] = word(rt, object_slot);
    if (ctx.gpr[16] == 0u) call_set(rt, ctx, kAssert, {message});
    const u32 value = call_set(rt, ctx, getter, {ctx.gpr[16]});
    call_set(rt, ctx, 0x08A6D2D4u, {string_slot, value});
    if (target != string_slot) call_set(rt, ctx, kAssign, {target, word(rt, string_slot)});
    call_set(rt, ctx, kRelease, {string_slot});
    call_set(rt, ctx, kRelease, {object_slot});
}

// Shape 3 (34 instructions, frame 0x20): shape 1 with a getter that answers a float in $f0, formatted by
// 0x08A87EEC(string, $f12).
void string_of_float_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message) {
    const u32 target = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u});
    GuestFrame frame(ctx, 0x20u);
    const u32 object_slot = frame.at(0u);
    const u32 string_slot = frame.at(4u);
    ctx.gpr[18] = target;
    ctx.gpr[17] = string_slot;
    ctx.gpr[4] = object_slot;
    call_set(rt, ctx, producer, {object_slot});
    ctx.gpr[4] = message;
    ctx.gpr[16] = word(rt, object_slot);
    if (ctx.gpr[16] == 0u) call_set(rt, ctx, kAssert, {message});
    const GuestResult answer = call_keep(rt, ctx, getter, {ctx.gpr[16]});
    ctx.fpr[12] = answer.f0;
    call_setf(rt, ctx, 0x08A87EECu, {string_slot}, {answer.f0});
    if (target != string_slot) call_set(rt, ctx, kAssign, {target, word(rt, string_slot)});
    call_set(rt, ctx, kRelease, {string_slot});
    call_set(rt, ctx, kRelease, {object_slot});
}

// Shape 4 (34 instructions, frame 0x20): the object at frame+0, its word at `field` copied to frame+4 (the jal's delay
// slot) and formatted by 0x08A76AAC(string at frame+8, &value), then the usual assignment and release.
void string_of_field(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 field, u32 message) {
    const u32 target = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u});
    GuestFrame frame(ctx, 0x20u);
    const u32 object_slot = frame.at(0u);
    const u32 value_slot = frame.at(4u);
    const u32 string_slot = frame.at(8u);
    ctx.gpr[18] = target;
    ctx.gpr[17] = string_slot;
    call_set(rt, ctx, producer, {object_slot});
    ctx.gpr[4] = message;
    ctx.gpr[16] = word(rt, object_slot);
    if (ctx.gpr[16] == 0u) call_set(rt, ctx, kAssert, {message});
    const u32 value = word(rt, ctx.gpr[16] + field);
    put(rt, value_slot, value);
    call_set(rt, ctx, 0x08A76AACu, {string_slot, value_slot});
    if (target != string_slot) call_set(rt, ctx, kAssign, {target, word(rt, string_slot)});
    call_set(rt, ctx, kRelease, {string_slot});
    call_set(rt, ctx, kRelease, {object_slot});
}

void func_08979738(Runtime &rt, AllegrexContext &ctx) {
    string_of_getter(rt, ctx, 0x08978000u, 0x08977760u, 0x08CA2F94u);
}


void func_0898AEA8(Runtime &rt, AllegrexContext &ctx) {
    string_of_object_getter(rt, ctx, 0x089896CCu, 0x08989414u, 0x08CA39F0u);
}



void func_089BBD28(Runtime &rt, AllegrexContext &ctx) {
    string_of_field(rt, ctx, 0x089BB3A8u, 0x54u, 0x08CA5CB0u);
}


void func_089C0160(Runtime &rt, AllegrexContext &ctx) {
    string_of_getter(rt, ctx, 0x089BEE4Cu, 0x089BF490u, 0x08CA5EB4u);
}






void func_089F2BA8(Runtime &rt, AllegrexContext &ctx) {
    string_of_object_getter(rt, ctx, 0x089F2518u, 0x089F1744u, 0x08CA8158u);
}













// 0x08A406E4 (a0 = the output string, frame 0xA0): 0x08A3F684(frame+4, a1) builds the object (null trips 0x08CADA84),
// 0x08A4064C(string at frame+0, object, frame+8, 0x80) formats it; the string is assigned to a0 unless a0 is it, and
// both temporaries are released.

// 0x08A073E0 (a1 = self, frame 0x30): 0x089A8B68(self) is called with the $f0 it answers kept aside, then
// 0x089A8B80(self) with that $f0 moved into $f20 (its own answer is the second). The virtual slot 0x10C of
// self->+0 then runs with a1 = word(0x08C8CC00), a2 = 2, a3 = the frame record {0, 0, first $f0, second $f0},
// t0 = t1 = 0. v0 is the virtual call's answer; $f20 comes back from the frame as the original restores it. The `lui v0`
// in front of the record stores only feeds the delay slot's 0x08C8CC00 load, so it is not reproduced.

// 0x08A19BA0 (a0 = self, a1 = value, a2 = the holder, frame 0x10): self->+0x28 = value; the object at *holder (null
// trips 0x08CA9DAC) answers its virtual slot 0xDC with (object, 0), stored at self->+0x2C; *holder is read again and
// its word at +0x1C goes to self->+0x30 and into v0.

// 0x08B26D0C (a0 = the 16-byte-node array, a1 = first node index (-1 = empty), a2 = the node to link): the word at +0
// of a node is its unsigned key, the signed half at +6 the index of its successor. A new key that is smaller than
// first's (or an empty tree) makes node[a2] the head, its link the old head. Otherwise the walk follows the links
// through nodes whose key is not greater, remembering the parent; at the end the parent's link (or, when the walk never
// left a node, node[a2]'s own link) takes the displaced entry and node[a2].link takes the walked-out one. v0 = a2.

} // namespace
} // namespace new_batch_main_938_p5
} // namespace gt::game

#define NEW938(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_938_p5::name, gt::ReturnKind::kind)
NEW938(0x08979738u, func_08979738, Word);
NEW938(0x0898AEA8u, func_0898AEA8, Word);
NEW938(0x089BBD28u, func_089BBD28, Word);
NEW938(0x089C0160u, func_089C0160, Word);
NEW938(0x089F2BA8u, func_089F2BA8, Word);
