// New batch 180 (main session): 30 functions the recompiler emitted that no src/ file defines or registers
// (the two that had a body -- 0x08ADD674, 0x08B10EF0 -- were never registered). Hand-written structured C from
// `tools/disasm`, one function per address, no recompiler output copied. Draft batch: unverified, the synthetic
// gate decides which of them register.
//
// The shapes the batch repeats: the 0x08A5xxxx value-object library (func_08A5BAD8 assigns a holder,
// func_08A5B9EC destroys one, func_08A5BB7C is its null check), which is how the "format a value into a string"
// wrappers read; and the destructor shape -- vtable stores, a range destroyed, its storage released, then the base
// class's destructor.
//
// Three delay slots carry a value, and the C keeps them as the asm has them:
//   * 0x08ADD674: the word at table+0x44 is loaded in the delay slot of the blezl, so v0 holds +0x44 on *both*
//     exits (not +0x40).
//   * 0x08B10EF0: on a list that is empty the returned v0 is the address the `lui` built (0x08D4C500, which the
//     second walk's `lw ... -0x50A0(v0)` is based on), not a callee's result.
//   * 0x08BEE82C: the next link is loaded before the comparison call and v0 gets it before the loop branch.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_180 {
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
// The same with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order):
// what the call does not pass stays as the caller had it.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, target, arguments);
}
// A call whose 64-bit answer v0/v1 is read afterwards (the pair wrappers format it).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, ctx.gpr[2], arguments).v0;
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// The value-object library (the same helpers the earlier new_batch_* files use).
constexpr u32 kAssign = 0x08A5BAD8u;   // holder_reset(dst, word(src))
constexpr u32 kDestroy = 0x08A5B9ECu;  // holder_destroy(object)
constexpr u32 kCheck = 0x08A5BB7Cu;    // the empty release-build null check, called with a class name

// A producer call fills an object at `object_address`; a null answer trips the check at `message`.
u32 produce(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 object_address, u32 message) {
    call_set(rt, ctx, producer, {object_address});
    const u32 object = word(rt, object_address);
    if (object == 0u) call_set(rt, ctx, kCheck, {message});
    return object;
}
// The end of a wrapper: assigned to `target` (skipped when the target is the temporary itself), then destroyed.
void keep_temporary(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

// ---------------------------------------------------------------------------------------------------------------
// Destructors: vtable stores, a container destroyed, its storage released, then the base destructor.

// 0x08A05908 (a0 = the object, a destructor): vtable 0x08CC71A0 at +0 and 0x08CC738C at +0x38; the 0x20-byte-element
// range at +0xA8 (end +0xAC, limit +0xB0) destroyed through func_08BE5C58(begin, end, sp) and its storage released by
// func_08A5BC54(begin, (limit - begin) rounded down to 0x20, 4) when begin is non-null; func_089D8D30(self) ends it.

// 0x08AAEAAC (a0 = the object, a destructor): vtable 0x08CD5618 at +0; the 4-byte-element range at +0x3C (end +0x40,
// limit +0x44) through func_08C2ADCC(begin, end, sp) and its storage released (size rounded down to 4) when begin is
// non-null; then func_08C2AE10(self + 0x24, word +0x2C) and func_08AAE904(self).

// 0x089FCF30 (a0 = the object, a destructor): vtable 0x08CC7808 at +0 and 0x08CC79A4 at +0x38, the holder at +0x68
// destroyed, and the block at +0x64 released (its -0xC not being the shared empty 0x08D74FD0: func_08B60804(block - 4,
// -1) and, unless that answered positive, func_08B8542C(block - 0xC, sp)); func_089BBAC8(self) ends it.
void func_089FCF30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC7808u);
    put(rt, self + 0x38u, 0x08CC79A4u);
    call_set(rt, ctx, kDestroy, {self + 0x68u});
    const u32 block = word(rt, self + 0x64u);
    const u32 shared = block - 0xCu;
    if (shared != 0x08D74FD0u) {
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call_set(rt, ctx, 0x08B8542Cu, {shared, frame.at(0u)});
        }
    }
    call_set(rt, ctx, 0x089BBAC8u, {self});
}

// 0x08B87CAC (a0 = the object, a destructor): vtable 0x08CB88A8 at +0 (in the delay slot of the block's test, so on
// both paths); the block at +0x44 released when its -0xC is not the shared empty 0x08D74FD0 (func_08B60804(block - 4,
// -1) and, unless that answered positive, func_08B8542C(block - 0xC, sp)); then func_08B87B60(self + 0x2C, word +0x34),
// func_08B87AB0(self + 0x14, word +0x1C) and func_08A780B0(self).

// 0x08918734 (a0 = the object, a constructor): vtable 0x08CC58E0 at +0 and 0x08CC5AD0 at +0x1C, +0xC cleared, +0x20
// pointing at the object; func_08B62344(0x21B0) allocates the record stored at +8 and +0xC, func_08928E24(record)
// constructs it, its byte at +0x2180 is set to 1, the words at +0x10 / +0x14 to 1 and the bytes at +0x18..+0x1B
// cleared; v0 = 1.

// 0x08ADD674 (a0 = the object): the table at 0x08D40628's counter at +0x40 drops by one when self->+0x78 is set; when
// self->+0x70 is set its counter at +0x48 drops by one and func_08ADD504(self) runs; then, unless +0x40 is positive or
// +0x44 is, func_08ADEB40(0) runs. v0 is the +0x44 word (the blezl delay slot overwrites v0 on both exits), or the
// last call's result.

// 0x08ADFC64 (a0 = the object): func_08ADDCD4(a0, 0x08C9113C) answers a record; a null one leaves v0 = 0. When bit 3
// of its byte at +0x8B is clear: func_08AEB808, bit 3 set in the bytes at +0x8A and +0x8B, func_08AEB82C. Then
// func_08AEB808, bit 3 set in the word at +0xC, func_08AEB82C.

// ---------------------------------------------------------------------------------------------------------------
// The std::string wrappers (the 0x08A5xxxx value-object library builds the string, which is assigned and released).

// Shape 1: the object func_08817FCC / func_0881BD98 produces at frame+4, `getter(object)`'s answer in a register across
// the object's release, then the word at `field` of it through a formatter into the string at frame+0.
void string_of_destroyed_field(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 field, u32 formatter,
                               u32 message, const GuestFrame &frame) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(4u), message);
    const u32 record = call_set(rt, ctx, getter, {object});
    call_set(rt, ctx, kDestroy, {frame.at(4u)});
    call_set(rt, ctx, formatter, {frame.at(0u), word(rt, record + field)});
    keep_temporary(rt, ctx, out, frame.at(0u));
}

// Shape 2: the word at +0x14 of the produced object, read before its release, then `reader(member)`'s answer through a
// formatter into the string at frame+0.
void string_of_destroyed_member(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 reader, u32 formatter, u32 message,
                                const GuestFrame &frame) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(4u), message);
    const u32 member = word(rt, object + 0x14u);
    call_set(rt, ctx, kDestroy, {frame.at(4u)});
    const u32 value = call_set(rt, ctx, reader, {member});
    call_set(rt, ctx, formatter, {frame.at(0u), value});
    keep_temporary(rt, ctx, out, frame.at(0u));
}

// Shape 3: the object at frame+0, its value at frame+4 and the string at frame+8; `getter(object)` goes through
// func_08A76AAC(string, &value), then the string is assigned and both temporaries released.
void string_of_int_getter(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message,
                          const GuestFrame &frame) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(0u), message);
    put(rt, frame.at(4u), call_set(rt, ctx, getter, {object}));
    call_set(rt, ctx, 0x08A76AACu, {frame.at(8u), frame.at(4u)});
    keep_temporary(rt, ctx, out, frame.at(8u));
    call_set(rt, ctx, kDestroy, {frame.at(0u)});
}

// Shape 4: `getter(object)` answers a 64-bit value (v0/v1) that func_08A83160(string, a1, low, high) formats; the string
// is built at frame+4, the object lives at frame+0.
void string_of_pair(Runtime &rt, AllegrexContext &ctx, u32 producer, u32 getter, u32 message, const GuestFrame &frame) {
    const u32 out = ctx.gpr[4];
    const u32 object = produce(rt, ctx, producer, frame.at(0u), message);
    const GuestResult value = call_keep(rt, ctx, getter, {object});
    call_set(rt, ctx, 0x08A83160u, {frame.at(4u), ctx.gpr[5], value.v0, value.v1});
    keep_temporary(rt, ctx, out, frame.at(4u));
    call_set(rt, ctx, kDestroy, {frame.at(0u)});
}

// 0x088185F4: func_08817FCC builds the object, func_08817A54(object) answers a record whose word at +0x10 goes into
// func_08A85B1C(string, value); null record -> check 0x08C98D6C.

// 0x0881D87C: the same with func_0881BD98 / func_0881B068 and the word at +4 of the record.

// 0x0881D908: the same with the word at +0 of the record.

// 0x088258D4: func_088248E4 builds the object, the word at +0x14 of it goes through func_0885BDA8 into
// func_08A97A6C(string, value); null object -> check 0x08C99B4C.

// 0x08825AE8: the same through func_0885D010.

// 0x0882629C: the same through func_0885BCC0.

// 0x08826328: the same through func_0885BD24 and func_08A85B1C.

// 0x088263B4: the same through func_0885BD30 and func_08A85B1C.

// 0x0896DA20: func_08969244 builds the object, func_08965BCC(object) answers the value; check 0x08CA2880.

// 0x0896DAAC: the same with func_08968A98.

// 0x0896DB38: the same with func_08968770.

// 0x089BFEF0: func_089BEE4C builds the object, func_089BF1B0(object) answers a pair; check 0x08CA5EB4.

// 0x089BFF7C: the same with func_089BF228.

// 0x089C0008: the same with func_089BF2A0.

// 0x0880C020 (a0 = the object): under the lock on it, func_08A76AAC builds a value object from 0x08CF6ED8 that is
// assigned to the string at +0x208 and destroyed; +0x200 is cleared, func_0886924C(self + 0x30, {0, 0}) and
// func_088691D8(self + 0x30) run, and the unlock ends the function.

// 0x08A3F458 (a0 = the output string, a1 = the record, a2 = a pointer to the object): the object's virtual slot 0x3C
// (null -> check 0x08CADA48) goes through func_08B21590(record + 0x14, it) and func_08A85B1C(string, it);
// func_08A76ABC(a0, string) hands the string over and it is destroyed; v0 = a0.

// 0x08A79420 (a0 = the output string, a1 = a pointer to the object, a2 / a3 = arguments): the object's virtual slot
// 0xB0 (null -> check 0x08CB0E38) builds a value object at frame+0 with {frame, object, a2, a3}; it is assigned to a0
// and destroyed.

// ---------------------------------------------------------------------------------------------------------------
// The rest.

// 0x088FAD1C (a0 = the output record, a1 = the source): a 12-byte value is copied into a0 from a frame temporary that
// func_08900D94(frame, source->+4, a2) builds when source->+4 is set, else func_089032FC(frame + 0x10, source->+0, a2)
// when source->+0 is set (neither set leaves a0 untouched); v0 = a0.

// 0x089FA398 (a0 = the output record, a1 = the source range): a buffer of (source->+4 - source->+0) bytes rounded down
// to 0x20 is allocated by func_08B35840(0x10, size); the record gets {buffer, buffer, buffer + size, -1} and
// func_08C0D7F8(source->+0, source->+4, buffer, sp) copies the range in, its answer going to +4; v0 = that answer.

// 0x08B10EF0: a one-shot table walk. When the flag byte at 0x08D47494 is already set it is a tail jump to
// func_08B2E064 (v0 = the byte). Otherwise it is set, func_08B17924 runs, and the lists at 0x08D77350 (next at +0,
// value at +4 through func_08B10E58) and at 0x08D47460 (next at +8, value at +0 through func_08B10598) are walked.
// An empty second list returns the address the `lui` built (0x08D4C500), as the original does.

// 0x08B14E34 (a0 = the destination, a1 = a2, a2 = a3, a3 = t0, t0 = t1 & 0xFF): func_08B18534 builds a 0x3C-byte record
// in the frame from them and it is copied to a0 -- 0x30 bytes in 16-byte blocks, then the three words at frame+0x30;
// v0 = a0.

// 0x08BDA64C (a0 = first, a1 = last): a range shorter than 0x88 bytes is only handed on in a tail call to
// func_08BDA574(a0, a1, a2). Otherwise func_08BDA574(first, first + 0x80, a2) runs and every 8-byte element from
// first + 0x80 on goes through func_08BDA4F0(element, sp, element + 8) with the element's pair copied to sp first.

// 0x08BEE82C (a0 = the list head, a1 = the key): a head that is the list itself ends the walk with v0 = it. Otherwise
// the list is walked from word(a0) while func_089FD6E0(key, node's word at +8) answers nonzero; such a node is
// released by func_08B5C094(node), func_08A5B9EC(node + 8) and func_08A5BC54(node, 0xC, 4). v0 = the link that closed
// the walk (the list itself), loaded before the loop branch decides.

} // namespace
} // namespace new_batch_main_180
} // namespace gt::game

#define NEW180(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_180::name, gt::ReturnKind::kind)
NEW180(0x089FCF30u, func_089FCF30, Word);
