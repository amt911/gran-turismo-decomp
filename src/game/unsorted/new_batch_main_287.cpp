// ---- from main-session batch 253 (draft dbb327661444bffe110bea1cbccc6b66f42e371a) ----
// New batch, main session 253: five long functions (282-296 instructions) the recompiler emits and nothing had taken, written
// as structured C from `tools.disasm` (every branch target read; a `jal`'s delay slot read as "before the call", only a
// `bnel` / `beql` delay slot as "when the branch is taken"). Drafted, not verified: no gate ran on them here.
//
// The two that had an earlier draft (0x08C21D48, 0x08BCD6A8, from `new_batch_main_42.cpp` at 720e308) were re-read against the
// asm line by line: 0x08BCD6A8 tail-calls the vtable of the block it just took over, which the old draft only did when a second
// word was non-zero (it tail-called address 0 otherwise) and 0x08C21D48 enters its "reachable fewer than held" second loop with
// the stale s2 (`self`) when `reached == 0`, which is kept as the asm leaves it.
//
// The roles below come from the accesses, not from the game: `self` is a0, `counted` a reference-counted object whose strong
// counter sits at +4 and weak one at +8 and whose vtable words at +8 and +0xC run when a counter reaches zero (the ll / sc pairs
// read as a plain load and store, as `src/game/unsorted/hot_batch_90.cpp` does: one host thread, and the `sc` success flag is 1
// in v0 either way). No name is claimed: none of these functions has evidence for one.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_253 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee-saved registers s0-s7 / fp as they were at entry (the original saves and restores them).
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08C21D48 (a0 = self, a1 = argument): splices two counted-pointer sequences. 0x08A6158C(argument) answers the source holder
// and 0x08A6159C(argument, word(self+8)) the destination list, kept at frame +0x20; 0x08A76ABC(frame +0x14, holder) fills a
// first temporary whose virtual word 0x78 decides whether 0x08A98C1C(frame +0x18, 1) then 0x08A5BAD8 / 0x08A5B9EC rebuild
// frame +0x14. The element at frame +0x14 answers virtual word 0x7C = the count the destination list already holds (s7 =
// word(self+8)): equal counts run over every element with the temporary at frame +0x10 (word 0x84 is asked for the element's
// index, word 0xC4 takes the temporary), more reached than held runs the elements past the held count through frame +8 and then
// the rest through frame +8 as well (0x08A76AA0), fewer reached than held runs the held ones through frame +4 and then
// 0x08A98C1C(frame +0x18, reached - held + 1) over the range with the last element through word 0xC4. Every null element reports
// through 0x08A5BB7C, each temporary is released with 0x08A5B9EC. 0x08A61584(argument, frame +0x14) closes it; v0 is the last
// call's answer.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08BCD6A8 (a0 = self): the destructor of a composite object. The owner at self+4 is locked (0x08B34888), its 0x30 byte marks
// the "destroying" state around 0x08B34B2C when its 0x2C counter is not zero (0x08B34B24 unlocks in both cases), self+0x540 is
// told about it (0x08BBC0A0), the counted object at self+0x53C is released, the pair at self+0x528 / 0x52C is released through its
// vtable's first word, the sub-object vtables at 0x3C / 0x6C / 0x70 / 0x74 are stored (0x74 twice, the last store wins) and the
// counted objects at 0x38 / 0x2C / 0x1C / 0x14 / 0xC / 4 are released. Then the owner's own teardown: locked again; with its
// 0x2C counter zero the block at 0x38 is released through its vtable's first word, 0x08B28BE0(owner) runs and the work goes on
// in a tail call to 0x08B64654(owner); otherwise the counter goes down one and, when it reaches zero, the block at 0x34 / 0x38 is
// taken over (released through its vtable at +8) and the pair (block at 0x38, block at 0x34) goes to a tail call through the
// vtable of the former. With no such pair the function returns with the unlock's v0.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0890F1C0 (a0 = out, a1 = owner, a2 = key) -> 0 or 1: 0x08B0EC60(frame +0x60, owner) fills a 0x3C-byte record that is copied
// to frame +0x18; a non-zero first word returns 0. 0x089624EC(key) answers its argument, a pair {object +0, counted block +4} (an
// empty one zeroes frame +0x10 / +0x14). Otherwise, under the lock at object +0x6C (0x08B34888 / 0x08B34B24),
// 0x08B2CB18(object + 8, record word +0x10, 0x80) gives a handle, stored at frame +0x10; the block's use count rises four times
// and falls three (releases), a 0x18-byte control block {vtable 0x08CC2F90, counts 1 / 1, handle, object, block} is allocated
// (0x08B62344) at frame +0x14 and 0x08B8E380(frame +0x14, handle, handle) links it. `out` is assigned {frame +0x10, frame
// +0x14} like a shared pointer (a changed block counts up, the old one is released); frame +0x14 is released again. When out's
// first word is non-zero a closure {0x0890EF6C, out, pointer, record word +0x10} is registered with
// 0x08AC0C38(owner, closure pointer, closure, 1), 0x08AC0B50() runs and the answer is 1, else 0.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08BE476C (a0 = out, a1 = pair, a2 = argument, a3 = extra) -> out: pair is {object +0, counted block +4}. A non-empty pair:
// under the lock at object +0x6C (0x08B34888 / 0x08B34B24) 0x08B2CB18(object + 8, argument, extra) gives a handle h; the block's
// use count rises four times and falls three (releases), a 0x18-byte control block {vtable 0x08CC2F90, counts 1 / 1, h, object,
// block} is allocated (0x08B62344) at frame +0xC and 0x08B8E380(frame +0xC, h, h) links it; frame +8 = h. An empty pair zeroes
// frame +8 / +0xC. Then 0x08BE43B0(frame +0, frame +8) fills a frame pair, a 0xA0-byte object (0x08B62344;
// 0x08BE45C4(object, frame +0, argument, 0) initialises it) and a 0x10-byte control block {vtable 0x08CC6928, counts 1 / 1,
// object} are allocated and stored at out +0 / +4; the object is torn down when that control allocation fails
// (0x08BE427C(object + 0x98, object), 0x08B28BE0(object + 0x6C), 0x08B2C3BC(object + 8), its +4 block released,
// 0x08B64654(object)), 0x08B8E380(out + 4, object, object) links the pair and both frame blocks (+4 and +0xC) are released.
// Returns out.

} // namespace
} // namespace new_batch_main_253
} // namespace gt::game

#define NEW253(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_253::name, gt::ReturnKind::kind)

// ---- from main-session batch 254 (draft b1de6376269b6fdb9404042db669f21a9df9cbda) ----
// New batch main 254: four large functions (956-1204 bytes) the recompiler emits and no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the
// differential gate. Three of them started as the unverified drafts in hot_batch_116 / 117 / 118 ("compared 0 in
// the full gate"), re-read line by line against the asm and fixed where they differed; the input shapes in
// /tmp/claude-1000/shapes_main254.txt are the other half of the work: these functions dereference their
// arguments, so the synthetic generator needs to know what each one points at.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_254 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose result is the v0 the caller's next instruction sees (and the next call is handed).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// The compiler's division of a byte distance by an element size: (asm `lui 0xCCCC` / `ori 0xCCCD`) a distance >> 2 is a
// multiple of 5 for 20-byte elements, so the low word of the product is the count (0xCCCCCCCD * 5 = 2^34 + 1).
constexpr u32 kDivideByFive = 0xCCCCCCCDu;
// The same for 12-byte entries (asm `lui 0xAAAA` / `ori 0xAAAB`: 0xAAAAAAAB * 3 = 2^33 + 1).
constexpr u32 kDivideByThree = 0xAAAAAAABu;
// The empty-rep string the libstdc++ copy-on-write strings share (asm `lui 0xA` / `addiu -0x7268`).
constexpr u32 kEmptyStringRep = 0x08D75298u;
// The source location 0x08A5BB7C is called with when an entry's node pointer (entry + 4) is null.
constexpr u32 kEntryAssert = 0x08CB39CCu;

// ---------------------------------------------------------------------------------------------------------------------
// 0x08874C04(self, a1, text): the record at self + 0x14 is prepared from `text` ("name:sub%extra"). With bit 0 of
// the halfword at holder + 0x26 set, a 0x68-byte object is built (vtables 0x08CBFB30 then 0x08CBFAF0, the two
// empty-string reps 0x08D752A4 at +0xC / +0x10, +0x24 / +0x25 cleared and bit 16 of the word at +0x24 cleared) and
// put into the holder's shared pointer at holder + 0 / +4 through a 0x10-byte control block (vtable 0x08CBFBB0,
// counts 1 / 1) and 0x08B8E380; the replaced control block's uses are released (counts at +4 and +8, slots 8 and
// 0xC). Then the text is split at the last ':' (0x3A) and the last '%' (0x25): the part before the ':' goes to
// sp + 8, the part after the '%' to sp + 0x28, and the middle part to sp + 0x48. When sp + 8 equals the literal at
// 0x08C9F99C and 0x0886AF64(a1) is non-zero, sp + 0x108 = formatted(sp + 0x108, 0x08C9F9A4, middle) and
// sp + 0x188 = formatted(sp + 0x188, 0x08C9F9B8, middle); the object then stores a1's results from 0x0886B0A4 (at
// the holder's +8) and 0x0886B0C8(a1, 0) (at +4), sets bit 16 of the holder's +0x24, and copies the alternate
// (byte +0x24 = 2, strings at +0xC / +0x10 through 0x08B35F60 / 0x08B945C4) or just the middle part (byte = 1, at
// +0xC). Ends 0x08B99268(self + 0x14) and 0x0886BC14(a1); v0 = 1.

// ---------------------------------------------------------------------------------------------------------------------
// 0x0894106C(self, a1, first_word, second_word, mode, f12 = x, f13 = y, f14 = z, f15 = angle) -> 0: the object's
// frame setup. With state = self[2] and spec = self[3], 0x089545BC fills the 5-word vector at sp + 8; for mode 2 / 1
// the offset spec->+0 / -spec->+0x70 is rotated by 0x08B498AC(angle) into x and y. The vector {x, z, -y} with the two
// words goes to the virtual slot 8 of the object at self[5] (when set); state +0x10 / +0x14 / +0x18 / +0x690 / +0x694
// and the cells +0x6FC / +0x700 / +0x704 are set and 0x0893C3E4 / 0x08954870 run. For the four records
// 0x08955300(self, i): a position from the transform 0x0893C780, the record's bytes +0xE9..+0xED and floats +0xBC /
// +0xD0 from the transform's fields (0x08954618 / 0x08954670 / 0x08954688); the counts go to state +0x69D / +0x69E and
// bit 4 of state +0xC is cleared. A second pass sets each record's floats +0x54 / +0x58 / +0xCC / +0x10 / +0x14 /
// +0x18 / +0x1C / +0xC from spec through 0x0894E9B4 / 0x0894E714 / 0x0893D0F4 / 0x0893D064. Then 0x08945F6C(self, 1),
// the angle 0x08B4A430(spec->+0x60 - +0x64, spec->+0x18) added to state +0x6FC, 0x0893C3E4 again, state +0x18 from
// spec->+0x5C / state->+0x3C, 0x08954870 and the copies into state +0x764.. / +0x770; unless the byte state +3 is 4,
// 0x0895A004(self[0], byte state +0).

// ---------------------------------------------------------------------------------------------------------------------
// 0x08BC9A34(result, owner_arg, a, b, t0): the shared-object construction of 0x08BD25E4 for a 0xA4-byte object
// (vtable 0x08CC5200, +0x30 = 0x08BC7ED8, +0x38 = owner_arg, members at +0x20 / +0x28 / +0x2C / +0x34 / +0x80..
// cleared) whose two 0x20-element members (+0x3C, +0x5C) are built by 0x08B3767C(member, 0x20, 0x08CA0F38 /
// 0x08CA0F40, 0x089312DC(a, b)); the owner O = *(t0) is counted under its own lock 0x08B34888 / 0x08B34B24 (three
// times, one of them after result[0] = object; the 0x14-byte control block has vtable 0x08CC5240, counts 1 / 1,
// +0xC = object, +0x10 = O, and gets the fourth count). result[1] = control, then the incoming count drops through
// the lock (O + 0x2C, weak holder +0x34 / +0x38, byte +0x30, 0x08B34C1C, 0x08B28BE0, 0x08B64654) three times: before
// the "no control block -> virtual slot 4 on the object" check, and twice around 0x08BBD79C(result + 4, object + 0x20,
// object). v0 = result.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08C366E8(first, last, depth): the quicksort loop over an array of 12-byte entries {string +0, node +4, byte +8}.
// The order is the node's key at +0x14 (`slt`), then the strings at +0 (0x08B35FD8); an entry whose node is null goes
// through 0x08A5BB7C(0x08CB39CC) first. Sixteen entries or fewer return (v0 = 1, the leftover of the size test); with
// depth 0 the range is handed to 0x08C36494(first, last, last). Otherwise each round takes depth - 1, picks the median
// of first / middle / last-1 (copied into the frame element at sp: word +0, 0x08AAE214(sp + 4, pivot + 4), byte +8),
// partitions [first, last) around that copy with 0x08C35D44 (v0 = the cut), releases the copy (0x08A5B9EC(sp + 4)),
// sorts [cut, last) recursively with the reduced depth, moves last to cut and repeats while 17 entries or more
// remain; the round whose counter reaches the incoming depth hands the rest to 0x08C36494 instead (v0 = that call's
// result, as the asm leaves it, and v0 = the round counter when the range ran short first).
bool entry_less(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right) {
    u32 left_node = word(rt, left + 4u);
    if (left_node == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {kEntryAssert});
        left_node = word(rt, left + 4u);
    }
    u32 right_node = word(rt, right + 4u);
    if (right_node == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {kEntryAssert});
        right_node = word(rt, right + 4u);
    }
    const s32 left_key = signed_of(word(rt, left_node + 0x14u));
    const s32 right_key = signed_of(word(rt, right_node + 0x14u));
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return signed_of(call(rt, ctx, 0x08B35FD8u, {word(rt, left), word(rt, right)})) < 0;
}
} // namespace
} // namespace new_batch_main_254
} // namespace gt::game

#define NEW254(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_254::name, gt::ReturnKind::kind)

// ---- from main-session batch 255 (draft 21db5ffcd38e5f17fbe360cba0335951ba0d4224) ----
// New batch 255 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; this is a draft batch, not yet
// verified by the differential gate. The helpers below cover the shapes this batch repeats: a plain
// guest call, a call through a vtable slot, and the FPU's r3000-style arithmetic (every invalid
// operation or NaN operand gives the PSP's default NaN 0x7FC00000, not the host's).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_255 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kDefaultNaN = 0x7FC00000u;
// FILE::_flags bit 5, the end-of-file mark the seek paths clear with `ins v0, 0, 5, 1`.
constexpr u32 kEndOfFile = 0x20u;

// mul.s: hot::psp_mul carries the FPU's inf * 0 case (the PSP's NaN, not the host's); a quiet NaN
// operand gives the default NaN here as well.
float fmul(float a, float b) {
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    return psp_mul(a, b);
}
float fadd(float a, float b) {
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    if (std::isinf(a) && std::isinf(b) && ((a > 0.0f) != (b > 0.0f))) return std::bit_cast<float>(kDefaultNaN);
    return a + b;
}
float fsub(float a, float b) {
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    if (std::isinf(a) && std::isinf(b) && ((a > 0.0f) == (b > 0.0f))) return std::bit_cast<float>(kDefaultNaN);
    return a - b;
}

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0 / v1 / f0 as the callee left them: a callee that never writes v0 hands
// the previous one on, and the caller's f0 is the callee's.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A call through a vtable slot: `lw v0, slot(vtable); jalr v0` leaves the slot's address in v0 at the
// call, so a callee that never writes v0 answers it.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                      std::initializer_list<u32> arguments = {}) {
    const u32 target = word(rt, word(rt, object) + offset);
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
// 0x089641C4(dst, src): one 16-byte quad (VFPU lv.q / sv.q), skipped when both point at the same place.
void copy_quad(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    (void)call(rt, ctx, 0x089641C4u, {destination, source});
}
// The original's two delay loops (`addiu v0, v0, -1` with the same instruction in the delay slot); they
// only burn time and leave v0 = -1, which the call after them overwrites.
void spin(u32 start) {
    u32 value = start;
    do { value -= 2u; } while (value != 0xFFFFFFFFu);
}

} // namespace
} // namespace new_batch_main_255
} // namespace gt::game

#define NEW255(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_255::name, gt::ReturnKind::kind)

// ---- from main-session batch 257 (draft 802eb2fda7ae3d79dce3fe35a61ad9b96c8c31d3) ----
// New batch, main session 257: long functions the recompiler emitted that no earlier batch took, written by hand as
// structured C from `tools.disasm`. Drafts only: every one is still unverified until the differential gate runs it.
//
//  0x0881FEF4  walks the scene behind an object and fills an output block (started from the draft of commit 69238b3 and
//              re-read against the asm: the mode guard there is inverted, and the last smart-pointer release leaves v0
//              as the original does).
//  0x08815DBC  a per-frame display update of an object: a mode change through the vtable, three slot updates, a
//              countdown counter, the digits, then the value blocks.
//  0x08B6683C  the two-operand soft-float core of the statically linked libgcc: a stack record per operand shape, its
//              single rounding helper 0x08B685B0, and errno (EDOM / EINVAL) at the record's exception word.
//
// v0 (and v1 where the original answers a pair) is left as the original leaves it on every exit: the last call's result
// where the original ends with a `jal`, the address it compares against where it ends with a `lui`/`addiu`, the record's
// pair, or the caller's v0 on an early return.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_257 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}

// The usual release of a smart-pointer slot: nothing when it holds the static block 0x08D74FD0, else 0x08B60804 decides
// (a count; 0 or less releases) and 0x08B8542C releases with `extra` as its second argument. v0 is left as the original
// leaves it: the constant address it compares first, then the count (while it is positive), then the release's result.
void release_slot(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 extra) {
    const u32 value = word(rt, slot);
    const u32 block = value - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, extra});
}

// --- 0x08815DBC: a0 = the object (its byte at +0xC is the shown mode, +0xD the shown flag, +0x23C / +0x5C / +0x60 / +0x64 /
// +0x68 / +0x6C / +0x88 the display blocks, +0x20 a running value, +0x26C the last time and +0x270 / +0x274 / +0x278 three
// counters), a1 = the state block (its word +0xA8 is the mode, +0x8C the time, +0x90 a scale, +0x94 / +0x98 / +0x9C three
// session counts, +0xB0 the level, +0x108 a flag byte, +0x110 a mode word). A mode change goes through 0x0880F6B0 (when the
// state asks for mode 1) or 0x0880F7E0; the three +0xD0 / +0xD4 / +0xD8 blocks take the time (0x08810010); a countdown at
// +0x278 is restarted from the time delta (level / 10); the digit count at +0x274 is advanced with 0x0880DBCC (counting
// down from 9) or 0x0880DC94 (counting up); then the two value blocks are shaped by 0x08812198 from the session counts,
// the three +0x6C / +0x68 / +0x64 slots are set (0x08810FAC, only on a mode change), the +0x20 value grows by the session
// count and 0x08A69B3C / 0x08969160 / 0x08A7BFD0 produce one more block that 0x08812198 takes.
//
// v0: the sign-extended byte the last early exit compared (the shown mode), or the state's mode word at +0x110.

} // namespace
} // namespace new_batch_main_257
} // namespace gt::game

#define NEW257(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_257::name, gt::ReturnKind::kind)

// ---- from main-session batch 258 (draft f2ff5503a599dbb44805fb6e1d4a8e6b734f97c4) ----
// New batch main 258 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools.disasm` as structured C; a draft batch, not verified by the differential gate yet.
//
// Drafted: 0x08962AC0 (a shared-pointer pair assignment), 0x08A8D574 (the scope walk behind func_08A8DAB4, a vector
// append then a tail jump here).
// Skipped: 0x08C661C4 — a formatting path through a global table and facet-like objects: it resolves 0x08D77484 /
// 0x08D77498 through 0x08B5C2B0, indexes the result, calls virtual slots 0x10 / 0x14 / 0x18 / 0x8 / 0xC of the looked-up
// objects and keeps their -0xC / -0x4 headers (0x08B6461C, 0x08C742D8, 0x08C74884, 0x08C75524, 0x08B60804); a 0x100-byte
// buffer filled 0..0xFF, compared with 0x08B36170 and copied with 0x08B79A88 feeds two further 0x08B64C80 lookups. The
// lifetimes of those facet pointers could not be pinned down by hand, so it is left for a pass that can check them.
// Skipped: 0x089F1AEC — a matrix build: ~90 float multiplies/adds whose operands are reused across f16..f31, several of
// them in the delay slots of the three 0x08A06E94 calls and two 0x089A8B68 / 0x089A8B80 answers, then four 0x089641C4 row
// writes and a virtual slot 0x10C call with six arguments. Transcribing that arithmetic without the gate risks a silent
// value difference that only shows in the callee's writes, so it is left for a pass that can compare it.
//
// The input shapes the synthetic generator needs are in /tmp/claude-1000/shapes_main258.txt (as requested for this
// batch); `config/synth_shapes.txt` takes one struct per address, so the other argument registers of each of these two
// functions fall back to the generator's own arena layout.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_258 {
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

// --- 0x08962AC0: the reference counting of the shared-pointer control blocks --------------------------------

// 0x08962AC0 (out = a0, self = a1, source = a2): assigns the two shared pointers the source pair names to `out`, the
// pair's first word through func_08BE476C(out + 0x10, self, source[0], 0x80) and the second through the member at
// self + 8. out's four words are zeroed first. A set source[0] stores the new pointer, moves the reference from the
// temporary when out[1] did not hold it already (otherwise the temporary's own reference is released), releases the
// block it replaced and finally releases the temporary's reference. A set source[1] rebuilds the member: func_089625E0
// fixes the pointer, a 0x18-byte control block (vtable 0x08CC2FA8, use and weak count 1, the pointer at +0xC, the
// member's pointer at +0x10, its old control block at +0x14) comes from func_08B62344, func_08B8E380 fills out + 8..+0xC
// through func_08BE449C(out + 8, temporary pair at sp + 0, source[1], member + 8) and the replaced control block is
// released. The old block's counts are the asm's own: three increments and three releases around the allocation.

// --- 0x08A8D574: the symbol-scope lookup of the vector append --------------------------------------------------
// func_08A5BAD8(dst, *(src)): the asm's assignment, skipped when dst is the very object src names (the
// `beql s6, v0` / address compare the compiler leaves at every member assignment).
void assign_holder(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    if (destination != source) (void)call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
}
// func_08A759E0(out, vector, 0) builds a holder for item 0 (func_08A6972C), its word is read before func_08A69D68
// destroys the temporary, and the word is compared with the type's empty rep.
bool probe_first_item(Runtime &rt, AllegrexContext &ctx, u32 out, u32 vector, u32 empty_rep) {
    (void)call(rt, ctx, 0x08A759E0u, {out, vector, 0u});
    const u32 found = word(rt, out);
    const u32 empty = word(rt, empty_rep);  // `lw s1, %lo(global)`: the rep pointer the global holds
    (void)call(rt, ctx, 0x08A69D68u, {out});
    return found == empty;
}

} // namespace
} // namespace new_batch_main_258
} // namespace gt::game

#define NEWMAIN258(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_258::name, gt::ReturnKind::kind)

// ---- from main-session batch 259 (draft 8d18069a38eafb9773a544391030c601d6078a41) ----
// New batch 259 (main session): functions no src/ file defines or registers, written by hand from
// `tools/disasm` as structured C. This is a draft: the differential gate has not run on it yet.
// Delay slots are read as "before the branch / call"; v0 (and f0 where the original ends with it)
// is what the asm leaves on every exit. s0-s7 / fp / ra and f20-f31 are callee-saved: the bodies set
// them where the asm sets them and put the caller's values back.
//
// Two of the four addresses this batch was given are left out, both libstdc++ library code (AGENTS.md: the
// statically linked SDK/libstdc++ is kept as asm until the game code is done, and neither pasted nor guessed):
//   - 0x08B6300C: a vtable member (its address appears only as a slot of the .rodata table at 0x08CDC024, next to
//     the 0x08B62674..0x08B62EA0 members and the `St9exception` / `St13...` typeinfo names) and only in .eh_frame;
//     no `jal` or `j` in .text reaches it. A 20-block `num_get`-shaped state machine over iterator pairs.
//   - 0x08C6A6C0: likewise a vtable member, slot 0x08CDB960 of the 0x08C59xxx / 0x08C6Axxx locale-and-istream
//     cluster (0x08C5AC7C's comment already calls that key a locale facet). Same shared-block maze; a faithful
//     structured rewrite is not something this draft can stand behind without the gate.
// Both need their input shapes (iterator pairs, facet objects) before they can ever be compared; skipping them
// here keeps the batch's two verified-able bodies honest.
//
// Static audits of the two bodies below (`tools.frame_audit` 0 wrong, `tools.literal_check` 0 missing):
//   - `tools.sp_loads`: the two `lw $s0, 4($sp)` at 088D85C0 / 088D8664 are modelled — s0 is the word at sp + 4,
//     which 0x08B8E380 may have written, and the C++ re-reads it from the frame (`word(rt, slot4)`).
//   - `tools.arg_reads`: 0x08B2CB18's a3 / t0 and 0x08B8E380's a3-t3 are the two known harmless kinds: the first is
//     the same three-argument call the already decompiled 0x0890F1C0 makes, the second only spills the registers it
//     is handed into its own frame (a va-list prologue) and the harness ignores that dead stack.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_259 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31 are callee-saved too.
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// 0x088D81C4 (a0 = object): resource-load loop. 0x08B28C44(object + 0x6CC) runs first every round; a nonzero word at
// object + 0x14 opens the body, and the byte at object + 0x6F8 ends the loop (its value is v0). The body builds the
// name "crs/" at sp + 8, loads object + 4 with 0x088D5FDC(object + 4, sp + 0xC, 0x3C), resolves the name through
// 0x08B0EC60 into a 0x3C-byte record at sp + 0x90, and takes the word at +0 / the one at +0x10 of its copy: with the
// first one zero the second one is the value that goes on. The two words at object + 0x6B4 / + 0x6B8 are reset and
// the old owner released; a nonzero value then looks up the entry at object + 0x6A4 (0x089624EC returns it), locks
// the node at +0x6C, fills a 0x80-byte block at node + 8 (0x08B2CB18) into a new 0x18-byte holder (vtable
// 0x08CC2F90), and moves the pair into the two slots with their reference counts. Everything else is bookkeeping:
// 0x08B8E380(&slot, pointer, pointer), 0x088FE08C(object + 0x18, sp + 8, +0x6B4, value), 0x088D6048(object + 4,
// sp + 8, 0x40), object + 0x640's 0x088E6A9C, the two words at +0x6C0 / +0x6C4 into +0x20 / +0x24 of *object+0x130,
// and 0x088FF228(object + 0x14, sp + 8).

// 0x088C8AE8 (a0 = object, f12 / f13 = two limits): fills a grid of 12-byte records from the object's blocks.
// 0x088D2C30(object + 4, kind) selects the two record kinds (6 or 2 for the first, 6 or 1 for the second; 9 resp. 8
// when the probe answers nonzero). The row pitch is the constant 5.0 at object + 0xAC8 (at least 1), the column pitch
// at +0xAC4, and the records go to object + 0x250 with the count at +0xACC (capacity 0x8C; a full array drops the
// rest). 0x088D32E0(record, object + 4, kind, value) builds a record; 0x08B4AA68 / 0x08B4AA34 subtract / add 3-float
// vectors, 0x08B4A720 returns the squared length, 0x08B4A5E8 scales in place and 0x088C896C(object, vector) takes
// each result. v0 is 0, except on the early exit of the row-count clamp (the value just stored) and the two early
// returns that zero the byte at object + 8.

} // namespace
} // namespace new_batch_main_259
} // namespace gt::game

#define NEW259(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_259::name, gt::ReturnKind::kind)

