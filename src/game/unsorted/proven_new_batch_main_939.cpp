// Main-session batch 939: 30 functions the earlier passes drafted or skipped, written by hand as structured C from
// `tools.disasm` and checked against the asm line by line (delay slots, v0 on every exit, signed compares, saved
// registers). Two families: the std::string wrappers of the 0x0881xxxx/0x0896xxxx/0x089Bxxxx libraries (a producer fills
// a temporary on the frame, a getter converts it, the string is built and handed to the caller's string), and a handful
// of list/record walks. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_939 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order; what
// is not passed stays as the caller had it). Afterwards v0 is the callee's, as after the `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// The callee-saved registers a body keeps values in: the original saves them in its prologue and restores them before it
// returns (or before the tail jump), so the caller's values come back.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            if (count_ < 8u) {
                registers_[count_] = reg;
                values_[count_] = ctx_.gpr[reg];
                ++count_;
            }
        }
    }
    ~SavedRegisters() {
        while (count_ != 0u) {
            --count_;
            ctx_.gpr[registers_[count_]] = values_[count_];
        }
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    unsigned registers_[8]{};
    u32 values_[8]{};
};

// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
// Its null-object assert: func_08A5BB7C(message).
constexpr u32 kAssert = 0x08A5BB7Cu;

// `producer(object)` fills a value object at `object_address`; a null one trips the library assert at `message`.
u32 produce(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 object_address, u32 message) {
    call_set(rt, ctx, producer, {object_address});
    const u32 object = word(rt, object_address);
    if (object == 0u) call_set(rt, ctx, kAssert, {message});
    return object;
}

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
void keep_temporary(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

// The same, then the object the value was read from is destroyed too — the tail of most wrappers below.
void keep_string(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary, u32 object_address) {
    keep_temporary(rt, ctx, target, temporary);
    call_set(rt, ctx, kDestroy, {object_address});
}

// Wrapper shape 6: the object is destroyed first, then `field` of `getter(object)` (the getter's answer is kept in a
// register across the destroy) goes through `formatter` into the string.
void string_of_destroyed_field(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 field, u32 formatter,
                               u32 message, const GuestFrame &frame, u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const u32 record = call_set(rt, ctx, getter, {object});
    call_set(rt, ctx, kDestroy, {frame.at(object_offset)});
    call_set(rt, ctx, formatter, {frame.at(string_offset), word(rt, record + field)});
    keep_temporary(rt, ctx, out, frame.at(string_offset));
}

// Wrapper shape 6b: the object is destroyed first, then the word at +0x14 of it is handed to `reader` and the answer goes
// through `formatter` into the string.
void string_of_destroyed_member(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 reader, u32 formatter, u32 message,
                                const GuestFrame &frame, u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const u32 member = word(rt, object + 0x14u);
    call_set(rt, ctx, kDestroy, {frame.at(object_offset)});
    const u32 value = call_set(rt, ctx, reader, {member});
    call_set(rt, ctx, formatter, {frame.at(string_offset), value});
    keep_temporary(rt, ctx, out, frame.at(string_offset));
}

// Wrapper shape 1b: the value is `getter(object)`, stored at `value_offset` and formatted from there into the string.
void string_of_int_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message,
                          const GuestFrame &frame, u32 object_offset, u32 value_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    put(rt, frame.at(value_offset), call_set(rt, ctx, getter, {object}));
    call_set(rt, ctx, 0x08A76AACu, {frame.at(string_offset), frame.at(value_offset)});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}

// Wrapper shape 5: `getter(object)` answers a 64-bit value (v0/v1) that func_08A83160(string, a1, low, high) formats.
// a1 is not written by the body: it reaches the formatter as the getter left it.
void string_of_pair(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message, const GuestFrame &frame,
                    u32 object_offset, u32 string_offset) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(object_offset), message);
    const GuestResult value = call_guest(rt, ctx, getter, {object}, {});
    ctx.gpr[2] = value.v0;
    ctx.gpr[3] = value.v1;
    ctx.fpr[0] = value.f0;
    call_set(rt, ctx, 0x08A83160u, {frame.at(string_offset), ctx.gpr[5], value.v0, value.v1});
    keep_string(rt, ctx, out, frame.at(string_offset), frame.at(object_offset));
}

// The chain wrappers: `producer(sp)` fills a temporary at sp, `converter(object)` makes an entry out of it,
// `reader(entry)` answers the value (skipped when it is 0) and `formatter(sp + 4, value)` builds the string there.
void string_of_chain(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 message, u32 converter, u32 reader,
                     u32 formatter) {
    const u32 target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = produce(rt, ctx, producer, frame.at(0u), message);
    const u32 entry = call_set(rt, ctx, converter, {object});
    u32 value = entry;
    if (reader != 0u) value = call_set(rt, ctx, reader, {entry});
    call_set(rt, ctx, formatter, {frame.at(4u), value});
    keep_string(rt, ctx, target, frame.at(4u), frame.at(0u));
}

} // namespace

// 0x08B63A70 (a0 = self, a1 = key, a2 = &value, a3 = bias): the handle at self->+0xC minus bias minus one is decoded by
// func_08B63614(handle, &slot); a zero handle ends the walk with v0 = 0. Otherwise func_08B63924(self, handle) makes the
// object and func_08B639D8(object, key, &value) tests it: on a match v0 = 1, otherwise the walk restarts from the
// decoder's answer.

// 0x08BBEC68 (begin, end, out) -> out advanced past the last copy: each 16-byte record of [begin, end) is placed by
// func_08B9432C(out, record) and its words +4, +8, +0xC copied; `out` = 0 skips the copy but still counts the record.

// 0x08BBF048 (begin, end, out): func_08BBEC68 again, instruction for instruction (two emitted copies of one template).

// 0x0880C020 (a0 = self): under the lock at self, func_08A76AAC builds a value object from 0x08CF6ED8 which is assigned
// to the string at self+0x208 and destroyed; self->+0x200 is cleared, func_0886924C(self+0x30, {0, 0}) and
// func_088691D8(self+0x30) run, and the unlock ends the function.
void func_0880C020(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08B344E0u, {self});
    call_set(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
    if (self + 0x208u != frame.at(0u)) call_set(rt, ctx, kAssign, {self + 0x208u, word(rt, frame.at(0u))});
    call_set(rt, ctx, kDestroy, {frame.at(0u)});
    put(rt, self + 0x200u, 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    call_set(rt, ctx, 0x0886924Cu, {self + 0x30u, frame.at(4u)});
    call_set(rt, ctx, 0x088691D8u, {self + 0x30u});
    call_set(rt, ctx, 0x08B3457Cu, {self});
}

// 0x088185F4 (a0 = the destination string): func_08817FCC fills a temporary at sp + 4, func_08817A54 converts it, the
// temporary is destroyed and the word at +0x10 of the converted record goes through func_08A85B1C into the string at sp,
// which is assigned to a0 and destroyed. A null object trips the assert at 0x08C98D6C.
void func_088185F4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_field(rt, ctx, 0x08817FCCu, 0x08817A54u, 0x10u, 0x08A85B1Cu, 0x08C98D6Cu, frame, 4u, 0u);
}

// 0x0881D87C (a0 = the destination string): the same shape, the value being the word at +4 of the converted record.
void func_0881D87C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_field(rt, ctx, 0x0881BD98u, 0x0881B068u, 4u, 0x08A85B1Cu, 0x08C98F48u, frame, 4u, 0u);
}

// 0x0881D908 (a0 = the destination string): the same shape, the value being the word at +0.

// 0x088258D4 (a0 = the destination string): func_088248E4 fills a temporary at sp + 4 whose null trips the assert at
// 0x08C99B4C, the word at +0x14 of it is kept, the temporary destroyed, and func_0885BDA8 of that word formatted by
// func_08A97A6C into sp. The string is assigned to a0 and destroyed.
void func_088258D4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_member(rt, ctx, 0x088248E4u, 0x0885BDA8u, 0x08A97A6Cu, 0x08C99B4Cu, frame, 4u, 0u);
}

// 0x08825AE8: the same wrapper, reading through func_0885D010.
void func_08825AE8(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_member(rt, ctx, 0x088248E4u, 0x0885D010u, 0x08A97A6Cu, 0x08C99B4Cu, frame, 4u, 0u);
}

// 0x0882629C: the same wrapper, reading through func_0885BCC0.
void func_0882629C(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_member(rt, ctx, 0x088248E4u, 0x0885BCC0u, 0x08A97A6Cu, 0x08C99B4Cu, frame, 4u, 0u);
}

// 0x08826328: the same wrapper, reading through func_0885BD24 and formatting with func_08A85B1C.
void func_08826328(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_member(rt, ctx, 0x088248E4u, 0x0885BD24u, 0x08A85B1Cu, 0x08C99B4Cu, frame, 4u, 0u);
}

// 0x088263B4: the same wrapper, reading through func_0885BD30 and formatting with func_08A85B1C.
void func_088263B4(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_destroyed_member(rt, ctx, 0x088248E4u, 0x0885BD30u, 0x08A85B1Cu, 0x08C99B4Cu, frame, 4u, 0u);
}

// 0x0896DA20 (a0 = the destination string): func_08969244 fills a temporary at sp whose null trips the assert at
// 0x08CA2880, func_08965BCC answers a word from it, and func_08A76AAC builds the string at sp + 8 out of sp + 4. The
// string is assigned to a0; string and temporary are destroyed in that order.
void func_0896DA20(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_int_getter(rt, ctx, 0x08969244u, 0x08965BCCu, 0x08CA2880u, frame, 0u, 4u, 8u);
}
// func_0896DA20 with other constants:
void func_0896D994(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_int_getter(rt, ctx, 0x08969244u, 0x08968A38u, 0x08CA2880u, frame, 0u, 4u, 8u);
}

// 0x0896DAAC: the same wrapper, reading through func_08968A98.
void func_0896DAAC(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_int_getter(rt, ctx, 0x08969244u, 0x08968A98u, 0x08CA2880u, frame, 0u, 4u, 8u);
}

// 0x0896DB38: the same wrapper, reading through func_08968770.

// 0x089BFEF0 (a0 = the destination string): func_089BEE4C fills a temporary at sp (assert at 0x08CA5EB4 when null),
// func_089BF1B0 answers the 64-bit value v0/v1 and func_08A83160 formats it into the string at sp + 4.

// 0x089BFF7C: the same wrapper, reading through func_089BF228.

// 0x089C0008: the same wrapper, reading through func_089BF2A0.
void func_089C0008(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx, {16, 17, 18});
    GuestFrame frame(ctx, 0x20u);
    string_of_pair(rt, ctx, 0x089BEE4Cu, 0x089BF2A0u, 0x08CA5EB4u, frame, 0u, 4u);
}

// 0x08A3F458 (a0 = the destination, a1 = the record whose byte table sits at +0x14, a2 = the holder of the object):
// the virtual slot 0x3C of *a2 is looked up in the byte table of a1+0x14 by func_08B21590, func_08A85B1C formats the
// answer into the string at sp, func_08A76ABC hands that string to a0 and it is destroyed. v0 = a0. A null *a2 trips
// the assert at 0x08CADA48.

// 0x08A79420 (a0 = the destination, a1 = the holder of the object, a2 = second, a3 = third): the virtual slot 0xB0 of
// *a1 is called as (sp, object, a2, a3) and fills the string at sp, which is assigned to a0 and destroyed. A null *a1
// trips the assert at 0x08CB0E38.

// 0x08B10EF0 (no arguments): a one-shot table walk. When the flag byte at 0x08D47494 is already set the body is a tail
// jump to func_08B2E064. Otherwise the byte is set, func_08B17924 runs, and the lists at 0x08D77350 (next at +0, value at
// +4 through func_08B10E58) and at 0x08D47460 (next at +8, value at +0 through func_08B10598) are walked. v0 = 0.

// 0x08B14E34 (a0 = the target record, a2, a3, t0, t1 & 0xFF = the fields; a1 is not read): func_08B18534 builds a
// 0x3C-byte record in the frame out of (a2, a3, t0, t1 & 0xFF) and it is copied to a0. v0 = a0.

// 0x08B87CAC (a0 = the object, a destructor): the vtable 0x08CB88A8 is stored at *this, the block at +0x44 (its -0xC
// not being 0x08D74FD0) released through func_08B60804(block - 4, -1) and, unless that answered positive,
// func_08B8542C(block - 0xC, sp); then func_08B87B60(this + 0x2C, word +0x34), func_08B87AB0(this + 0x14, word +0x1C) and
// func_08A780B0(this), whose answer is v0.

// 0x08BDA64C (a0 = first, a1 = last): a range shorter than 0x88 bytes is only handed to func_08BDA574 in a tail jump;
// otherwise func_08BDA574(first, first + 0x80) runs and every 8-byte element from first + 0x80 on goes through
// func_08BDA4F0(element, sp, element + 8), the pair copied to sp first. v0 = the last call's answer.

// 0x08BEE82C (a0 = the list head, a1 = the key): walks the list from word(a0) while func_089FD6E0(key, node's word at
// +8) answers nonzero: func_08B5C094(node), func_08A5B9EC(node + 8) and func_08A5BC54(node, 0xC, 4) free it. A head that
// is the list itself returns it; otherwise v0 = the node that closed the walk.

// 0x08C2C4E0 (a0 = first, a1 = last, a2 = source): every 0xC-byte element from first on (stopping at last) gets
// func_08A6A23C(element, source), the source's word at +4 at +4, and — unless the element is the source — the source's
// word at +8 through func_08A5BAD8(element + 8, that word). v0 = element + 8 on that skipped path, else the assign's.

// 0x0881F048 (a0 = the destination string): func_0881BD98 fills a temporary at sp + 4 (assert at 0x08C98F48 when null),
// func_0881B068 converts it, the temporary is destroyed, func_0881C89C(sp, converted, 0) builds the string at sp, and
// that string is assigned to a0 and destroyed.

// 0x08843D64 (a0 = the destination string): func_088435A8 fills a temporary at sp (assert 0x08C9C7CC), func_08843404
// makes an entry of it, func_088D46B8 answers the value and func_08A85B1C formats it into the string at sp + 4.

// 0x08851390: the same chain, func_088547C4 / func_08854678 / func_088A5A90 (assert 0x08C9D3BC).

// 0x08856CB0: the same chain as 0x08851390 with the assert message at 0x08C9E188.

} // namespace new_batch_main_939
} // namespace gt::game

#define NEW939(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_939::name, gt::ReturnKind::kind)
NEW939(0x0880C020u, func_0880C020, Word);
NEW939(0x088185F4u, func_088185F4, Word);
NEW939(0x0881D87Cu, func_0881D87C, Word);
NEW939(0x088258D4u, func_088258D4, Word);
NEW939(0x08825AE8u, func_08825AE8, Word);
NEW939(0x0882629Cu, func_0882629C, Word);
NEW939(0x08826328u, func_08826328, Word);
NEW939(0x088263B4u, func_088263B4, Word);
NEW939(0x0896DA20u, func_0896DA20, Word);
NEW939(0x0896D994u, func_0896D994, Word);
NEW939(0x0896DAACu, func_0896DAAC, Word);
NEW939(0x089C0008u, func_089C0008, Word);
