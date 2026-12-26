// New batch (main session 947): the 43/44-instruction functions of the re-draft list, written as structured C from
// `tools.disasm`. Every body keeps the original's exits (`v0` on each path), the call order and the call's delay slot,
// arguments go in a0-a3 / t0-t3, and a callee-saved register the original keeps an argument in is a plain local here.
// Input shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main947.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_947 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0`, `v1`, `f0` and `a1` hold what the callee left, as after the original's `jal`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}
// --- the boxed-pair comparisons (6 addresses) ---------------------------------------------------------------
// a0 = the counted value (low word +0x18, high word +0x1C), a1 = destination, a3 = a pointer to the holder word.
// The holder's object is reported through func_08A5BB7C when null and then read anyway; its virtual at `slot` answers
// a 64-bit value (high in v1, low in v0), which is compared with a0's pair. `test` is the strict/non-strict
// comparison the asm performs, `sign_high` whether the high words compare signed (`slt`) or unsigned (`sltu`); the
// low words always compare unsigned. func_08A97A6C(frame, bool) builds the bool value object that func_08A5BAD8
// assigns to a1 unless it already is the frame address, and func_08A5B9EC destroys it.
enum class PairTest {
    Less,      // b < a, strict
    NotLessA,  // !(a < b), i.e. a >= b
    NotLessB,  // !(b < a), i.e. b >= a
};

// --- the one-off bodies -------------------------------------------------------------------------------------
// 0x08A142C8 (a0 = manager, a1 = a text cell): lock func_08B34888(manager + 0xAC) and wait out the word at +0x108
// (func_08B34B2C, the ll/sc pair) until it is 0, set it to 1; func_08B7C830 copies 0x1F bytes of the cell's word into
// +0x18D; unlock (func_08B34B24), func_08B28C74 on +0xD8, and the work continues in the tail call on the lock.

// 0x08A2D434 (a0 = object, a1 = a value): func_08B0979C(a0); func_08A2D338(frame, a1) builds a handle (checked
// against 0x08CAC2A8), func_08A2D1B8 reads its object, func_08B0A034 combines it with the first answer and
// func_08A97A6C stores the result in a record at frame+4; the record is assigned to a0 when a0 is not it, and the
// record then the handle are destroyed. v0 = the last destruction's answer.

// 0x08A9AF28 (a0 = the vector's owner, a1 = a wanted count): round the capacity up from 1 by doubling while it is
// below a1 + 1, then grow the vector at +0x14: func_08B85798 moves the elements when the capacity is below the count
// (begin + capacity * 4 .. end), else func_08B85F30 grows it (capacity - count). The temporary from func_08A76AA0 is
// destroyed; v0 = that destruction's answer.

// 0x08B59F6C (a0 = a table, a1 = the wanted word): a hash probe. The index byte at +0x202 (0xFF ends it) picks a
// 0x10-byte slot; its word at +8 is compared with the wanted one and the next index is the slot's byte at +3. A match
// runs func_08B59BC0(a0, +0x202, index) and func_08B59D6C(a0, index) and answers 1; no match (or a null wanted
// word) answers 0.

// 0x08BD5D54 (a0 = the map's holder, a1 = a key holder): walk the list at a0 + 0x98 while the nodes' strings (word at
// +8, length at -0xC) compare below the key's string (func_08B36170 over the shorter length); a node whose length
// equals the key's ends the walk. A non-zero compare advances to the node's next word. v0 = the node reached (a0 +
// 0x98 when the walk runs off the end).

// 0x0886E648 (a0 = object): the destructor. Store the vtable 0x08CBF770, run func_0886A8B8(self, index 0..2, 0) and
// func_0886AA0C for 2, 5 and 6, then release the member at +0x74 through its vtable slot 0 (a1 = the word at +0x70)
// when it is set; continue in the tail call func_0886A858(self).

// 0x0888CAFC (a0 = object, a1 = that callee's index, a2 = a selector, a3 = a direction): func_088DA788(object's word
// at +4) answers a record whose word at +0x618 is the table. Selector 1 reads the pair at +0x210 / +0x214 and the
// record's word at +0x70; any other selector's index at +0x30 picks a 0xC-byte entry (index * 16 - index * 4) of the
// table (words at +0x10 / +0x14) and the record's word at index * 4 + 0x100. v0 = the direction ? entry_first -
// object_word : object_word - entry_first; v1 (and a3) = the direction ? record_word - pair_second : pair_second -
// record_word.

// 0x088EC56C (a0 = argument, a1, a2 = object): the object's word at +0x538 is asked through its virtual at +0x74;
// when the object's word at +0xB4 exists, a 0x1C-byte descriptor on the frame (built from that word at +0xC0 and the
// first answer's word at +0x10) goes to func_088EDD5C, then the object's virtual at +0xA0 answers and a non-zero
// answer runs func_088EE154(object, argument). v0 = 0 on the paths that do not call it.

// 0x0893A4AC (a0 = object, a1, a2, a3 = a source): func_08939F4C(object), func_0893A210(object) gives a handle,
// func_0893A0D0(object, it) stores a1 in it, func_0893A3A4(object, it) stores a2, func_0893A104(object, it) answers
// the slot where 1 is stored through func_0893A3DC(object, it), and func_08B79A88 copies a3 into that slot's object
// with a2 = the object's word at +4; the work continues in the tail call func_08939F54(object).

// 0x0896BABC (a0 = object): the destructor. Store the vtable 0x08CB92F8 and 0x08CB9530 at +0x38, func_08965B78 on
// the word at +0x80, func_08968F98 on the word at +0xD0, then the object at +0xCC - 0xC is released when it is not the
// table 0x08D74FD0 (func_08B60804 answers > 0, else func_08B8542C); release +0xA0, func_089B8884(+0x84),
// func_089BBAC8(object), and func_08A5BC54(object, 0xF0, 4). v0 = the last answer.

// 0x08A411A8 (a0 = object with a word vector at +0x14/+0x18, a1 = a holder pointer, a2 = a value): the holder's
// index (virtual +0x3C) picks an element of the vector (4 bytes each); a negative index returns it, an index past the
// end returns the vector's begin word, and otherwise func_08A40E90(frame, a2) fills a value object that func_08A5BAD8
// assigns to the element unless it is the frame address, and func_08A5B9EC destroys it.

// 0x08A840F4 (a0 = the counted value's low word at +0x18 / high word at +0x1C, a1 = destination, a3 = a pointer to
// the holder word): the holder's virtual at +0x4C is the shift count; the 64-bit value is shifted right by it (the
// asm's sllv/srlv/srav with the movn pair for counts >= 32) and func_08A83160(frame, count & 0x20, low, high) builds
// a value object that func_08A5BAD8 assigns to a1 unless it is the frame address; func_08A5B9EC destroys it.

} // namespace
} // namespace new_batch_main_947
} // namespace gt::game

#define NEW947(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_947::name, gt::ReturnKind::kind)
