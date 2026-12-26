// New batch main 537: 30 functions (168/176/180-byte shapes) the earlier batches drafted but could not gate with
// useful inputs, rewritten from `tools.disasm` and re-checked line by line against the asm.
// DRAFT: none has been through the differential gate yet (the main session writes, the verifier gates).
// No names: none has evidence. Synthetic input shapes: /tmp/claude-1000/shapes_main537.txt.
//
// Groups, each with its helper's comment above it:
//   * the multimap inserts keyed by a signed/unsigned byte (two instances of one shape);
//   * constructor-shaped functions (one base constructor plus two name tests, four instances);
//   * a long tail of one-off bodies with the original's delay-slot and v0 paths spelled out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_537_p23 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold its results, as after the original's `jal` / `jalr`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}
// --- the multimap inserts (2 addresses) ----------------------------------------------------------------------
// a1 = the map (moved to a0), a2 = the holder; `prepare` fills the frame for the map's key, read as the first
// byte of sp. With no node (the holder's first word zero), `insert` adds the key with sp+8 as its a0, the holder
// is released when it is not that slot, and the slot is destroyed. With a node, `insert` works on sp+4 and the
// node's virtual at vtable +0xF4 (a0 = node, a1 = sp+4) runs; the slot at sp+4 is destroyed last. v0 = that
// destruction's answer on both paths.
enum class KeyLoad { UnsignedByte, SignedByte };

// 0x08C328B4 (a0 = holder, a1 = object, a2 = the output holder): func_08A950D0 builds a 0x10-byte record at sp
// from the holder's word at +8; the object at a1 + 4 (reported through func_08A5BB7C against 0x08CB30B0 when null)
// takes its virtual at vtable +0x110 with a0 = the object, a1 = the record's word at +0x14 and a2 = the holder's
// word at +8. The output is released when it is not sp, then the record: v0 = that destruction's answer.

// 0x0885FCA4 (a0 = a holder): the object at the holder's word + 0x5AC is created by func_088D6AD0; a loop of at
// most 0x1C2 rounds waits for it: func_088D6B38 answers 1 (return 1), func_08B1A844 answers non-zero (return 0),
// the poll func_088D4C9C on its block at +4 non-zero with its byte at +0x5BC non-zero returns 0, and
// func_08B2E2B8(0x186A0) ends each round. A loop that runs out answers 0.

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run func_0886A8B8(+0, index 0..2, 0),
// func_0886AA0C for 2, 5 and 6, then release the member at +0x70 through the virtual at its vtable +0 (a1 = the
// word at +0x70) when +0x74 holds one; continue in the tail call func_0886A858(a0).

// 0x0888CAFC (a0 = object, a1 = the relation's index, a2 = a selector, a3 = a direction): func_088DA788(a0's word
// at +4) answers a record whose word at +0x618 is the table. Selector 1 reads the pair at +0x210 / +0x214 and the
// object's word at +0x70; any other selector's index at +0x30 picks a 0xC-byte entry into that table (words at
// +0x10 / +0x14) and the object's word at index*4 + 0x100. v0 = direction ? that word - the entry's : the entry's
// - that word; v1 (and a3) = a1's word at +0x14 minus the pair's second word (the other order when direction is set).

// 0x088B3D38 (a0 = a source, a1 = a destination sink): func_08BB15E4(sink, sp) with the source's count at +4 stored
// at sp first; every one of that many entries (word at +0 plus the index) goes through func_08BB1610(sink, entry);
// then func_088BA424(sink, word at +8, (word at +0xC + 0x1F) >> 5 << 2), func_08BB1610(sink, +0x12) and
// func_08BB163C(that answer, +0x13). v0 = the last answer.

// 0x088EC56C (a0 = the caller's first argument, a2 = the object): func_088EDD5C gets a 0x1C-byte stack descriptor
// built from the object's words at +0xC0 and the first answer's at +0x10 when the object's word at +0xB4 exists;
// the object's own virtual at vtable +0xA0 answers, and a non-zero answer runs func_088EE154(a0 = object, a1 =
// the caller's a0). v0 = 0 on the paths that do not call.

// 0x0893A4AC (a0 = object, a1, a2, a3): func_08939F4C(a0), func_0893A210(a0) gives a handle, func_0893A0D0(a0, it)
// stores a1 in it, func_0893A3A4(a0, it) stores a2, func_0893A104(a0, it) answers the slot where 1 is stored through
// func_0893A3DC(a0, it), and func_08B79A88 copies a3 into that slot's object with a2 = the object's word at +4; the
// work continues in the tail call func_08939F54(a0).

// 0x0896BABC (a0 = object): the destructor. Store the vtable 0x08CB92F8 and 0x08CB9530 at +0x38, func_08965B78 on
// the word at +0x80, func_08968F98 on the word at +0xD0, then the object at +0xCC - 0xC is released when it is not the
// table 0x08D74FD0 (func_08B60804 answers > 0, else func_08B8542C); release +0xA0, func_089B8884(+0x84),
// func_089BBAC8(a0), and func_08A5BC54(a0, 0xF0, 4). v0 = the last answer.

// 0x08A411A8 (a0 = object with a word vector at +0x14/+0x18, a1 = holder pointer, a2 = a value): the holder's
// index (virtual +0x3C) picks an element of the vector (each 4 bytes); a negative index leaves v0 = the index
// and an index past the end leaves v0 = the vector's begin (the asm's v0 at that point); otherwise
// func_08A40E90(sp, a2) fills a value object that func_08A5BAD8 assigns to the element unless it is the frame
// address, and func_08A5B9EC releases it.

// --- the counted-value emitters (6 instances) -------------------------------------------------------------
// (a0 = the counted value: low word +0x18, high word +0x1C; a1 = the destination; a3 = a pointer to the holder
// pointer). The holder's object is reported through func_08A5BB7C when null and then read through anyway; its
// virtual slot loads the low word into v0 and the high word into v1, which are compared with (a0's pair) as a
// 64-bit number in `order`; func_08A97A6C(sp, bool) builds a bool value object that func_08A5BAD8 copies into
// a1 unless it already is the frame address, and func_08A5B9EC releases it.
enum class PairOrder { UnsignedLess, UnsignedGreater, SignedLess, SignedGreater };

// 0x08A840F4 (a0 = the counted value's low word at +0x18 / high word at +0x1C, a1 = destination, a3 = holder
// pointer): the holder's virtual +0x4C is the shift count; the 64-bit value is shifted right by it (the asm's
// sllv/srlv/srav with the movn pair for counts >= 32) and func_08A83160(sp, count & 0x20, low, high) builds a
// value object that func_08A5BAD8 assigns to a1 unless it is the frame address; func_08A5B9EC releases it.

// 0x08AC7548 (a0 = object with a handle at +0x2C, a1 = a buffer, a2 = a destination word): under the global
// lock (func_08B344E0 / func_08B3457C) func_08C7AB40(handle, a1, a2, sp, sp + 4) runs with two frame words
// cleared. A non-negative answer stores the byte (+0x29) = (sp[0] != 0) and answers 0; a negative one answers 1
// and clears *a2 when it is one of the two Sony error codes (answer + 0x7F9CFFDD < 2), else answers 2 and sets
// the byte at +0x28.

// 0x08B471FC (a0 = object, a1 = holder pointer, a2 = a flag byte): func_08B3FA98(sp + 8, a1) then
// func_08B3F8A0(sp + 8) names the record func_08C7AE50(holder's object, name, sp, a0 + 0x8D, sp + 4, 0, 1)
// reads (sp + 4 = 0x2400). A non-negative answer with a clear flag calls the object's virtual +0xB0 with
// (object, sp + 8, a0 + 0x8D, sp + 4); otherwise v0 stays the call's answer.

// 0x08821558 (a0 = a pointer to the object pointer, a1 = a value, a2 = a byte selector): a frame pair is filled
// with a tag (0x08CBE7B0 when a2, else 0x08CBE7E0) and a1, handed to the object's func_08A997D0, and retagged
// 0x08CBE7C8; a null object is reported through func_08A5BB7C(0x08C99660) and used. v0 = 0x08CBE7C8.

// 0x0882F5C0 (a0 = destination): func_088297A8(sp + 4) fills a holder (reported through
// func_08A5BB7C(0x08C9A2F8) when null), func_088294D0 turns it into an object that is released (func_08A5B9EC)
// right away; func_0885E9D8(object) answers a 64-bit value whose (-1, -1) leaves v0 = -1, else it is asked
// again and func_08A5DEE8(sp, -1, low, high) builds a value object that func_08A5BAD8 assigns to a0 unless it is
// the frame address; func_08A5B9EC releases it.

} // namespace
} // namespace new_batch_main_537_p23
} // namespace gt::game

#define NEW537(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_537_p23::name, gt::ReturnKind::kind)
