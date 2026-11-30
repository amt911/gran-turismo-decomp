
// ===== merged from draft batch 221 (mergedrafts.sh) =====
// New batch 221 (main session): draft-only, structured C written from `tools.disasm`. The differential gate decides which
// of them land: every body keeps the original's exits (v0 on each path), the call order, the delay slots (a `jal`'s
// delay slot runs before the callee) and the memory it writes. Shapes for the synthetic generator: the argument
// registers each function dereferences, one line per address.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_221 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same with the callee's float arguments in $f12-$f15.
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
void swap_floats(Runtime &rt, u32 first, u32 second) {
    const float value = float_at(rt, first);
    put_float(rt, first, float_at(rt, second));
    put_float(rt, second, value);
}

// ---- 0x08C5355C: solves a 2x2 linear system ----
// a0 = the matrix in column-major order (m00, m10, m01, m11), a1 = the two-float answer, a2 = b (two floats). The
// matrix and b are copied into the frame. Row 0 is swapped with row 1 (in the matrix and in b) when |m00| < |m10|; the
// pivot's magnitude is what the two zero checks compare, and 0x08B4D1BC then leaves row 1 = row 1 + factor * row 0
// and b[1] += factor * b[0] with factor = -m10/m00 (the caller adds b's part itself). A zero pivot answers 0.
// Otherwise the back substitution writes b[1]/m11 and then (b[0] - x1*m01)/m00 to a1 and v0 = 1.

// ---- 0x08889628: copy-assigns a container of intrusive reference-counted pointers (this = a0, source = a1) ----
// 0x08889244 prepares this from the source; the source's +0x10 count picks the sub-container at this+0x40, whose
// 0x44-byte block is 12*count+0x10 past this. Its pointer range is appended or assigned a range (0x08BA9DB8 /
// 0x08BA9710), the appended temporary is released, and then every element is copied: 0x088884C4 answers each
// {value, fresh} pair, fresh is counted twice on the assignment path (as the original does), the old pointer in the
// element's +4 is released with the new one stored in its slot right after the old +4 count dropped (the original's
// store sits in the delay slot of the branch around the destructor call), and the temporary is released again.
// v0 is what the last executed call or refcount store left, as in the original.
u32 refcount_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;  // a real `sc` leaves 1 on success
    return old;
}
void refcount_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
}
// A `lw v0, slot(vtable); jalr v0` call on a reference-counted object: the vtable word is re-read before every call.
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    call(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}
// One intrusive reference dropped: -1 at +4; on the last one the destructor at vtable slot 8 runs, then -1 at +8;
// on that last one the deallocator at vtable slot 0xC runs.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, ctx, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u, {object});
    if (refcount_decrement(rt, ctx, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}


// ---- 0x08B18534: fills a 0x40-byte entry array from a record file ----
// a0 = the object (0x08B0CE58 zeroes it first; the opened handle's error code lands at +0, the entry count at +0x10 and
// +0x14), a1 = the file name (also the first half of each entry's parse key), a2 = the destination array (0 when only
// counting, which makes the count -1 and the loop read to the end), a3 = how many entries to fill (the capacity), t0 = a
// flag byte: with it each entry whose type is not 3 also has its value parsed, through a string built as
// "<file> 0x08CB4C14 <entry name>" into the 0x3C-byte result at frame + 0x2B0.
// The record read into frame + 0x150 (type nibbles at +0, value at +8, name at +0x1A8, a word at frame + 0x2A8 zeroed
// before each read) gives 0 at end of file, a negative error code otherwise; records whose name matches either of the
// two keys are skipped without counting as an entry.

// ---- 0x088ACD24: one animation step of eight 2D entries ----
// a0 = the object: a point at +8 and another at +0x3C, and eight 0x44-byte entries from +0x60. An entry whose +0x24
// bit 1 is set has a point at +0x14/+0x18, a block pointer at +0x40 and a block index at +0x44: the block's 0x44-byte
// cells from +0x74 hold a point per cell. The projection of (entry point - cell) on (next cell - cell) decides:
// outside [0, 1] the flag is cleared and the step skipped; an anti-clockwise next cell (cross > 0) only clears the flag;
// otherwise half of (b * projection - a) is added to the +8 point and taken off the block's +8, and the same half of
// (b * dot(u, b) + u) (u = the object's +0x3C point minus the block's) is added to the +0x3C point and taken off the
// block's +0x3C, unless the cross of u and b is negative. All vectors are 2D, through the 0x08B4ACxx helpers.
// v0 ends as 8, the loop's last comparison value.

// ---- 0x08B398CC: the shared "current object" of a state slot ----
// a0 = the two-word answer {tag 0x08CDA908, object}, a1 = the owner, a2 = the state word. The pair at frame + 0x18 holds
// {0x08CDA908, 0} while the work runs, and the object it ends with is what the answer carries, with one extra count.
// State 0: 0x08B62344 allocates 0x24 bytes, 0x08B39484 constructs them from owner + 0xC, the object is counted, copied
// into the pair (its old object released: the count at +4 drops, and at zero the object's vtable slot +4 runs with it),
// the temporary pair destroyed (0x08C50CCC), and 0x08B39148(owner) stored as the state. State 2: 0x08B1EB40(word(owner))
// answers a second key, 0x08B39148(owner) is stored, 0x08B396D4 fills a temporary pair from the owner and the state, its
// object is copied into the pair the same way, and when the state is 3 the owner's byte at +0xD decides whether
// 0x08B39548(0x24-byte object, 4, that key, pair) replaces it once more. Any other state answers the pair as it stands.
// The address checks between two frame pairs never match; the copies keep them for the shape. v0 = a0.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    const u32 remaining = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, remaining);
    if (remaining != 0u) return;
    call(rt, ctx, word(rt, word(rt, object) + 4u), {object});
}


//// END FUNCTIONS
} // namespace
} // namespace new_batch_main_221
} // namespace gt::game

#define NEW221(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_221::name, gt::ReturnKind::kind)
//// END REGISTRATIONS

// ===== merged from draft batch 222 (mergedrafts.sh) =====
// Main-session batch 222: hand-written structured C from tools.disasm for functions no earlier batch drafted.
// None of them is verified yet; the input shapes live in /tmp/claude-1000/shapes_main222.txt.
// Left out on purpose: 0x08B6AF7C (the libm log kernel that hot_batch_112's 0x08B67418 calls) and 0x08B5FB4C (a
// libstdc++ stream-buffer extractor: `sb` of the delimiter, streambuf vtable slots 0x24 / 0x28) are statically linked
// SDK code, which is not a decompilation target while game code is (AGENTS.md § Target); 0x089B14F0 is game code but
// built out of libstdc++ container internals (a vector copy, then a map/tree insert with `operator new` and the tree
// rebalancing helpers 0x08BF9104 / 0x08BF99BC), so it could not be read with enough confidence in this session.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_222 {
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
// A callee that takes its first argument in a float register ($f12) as well.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, slot(vtable); jalr v0` with a0 = self, its result read as a float: `call_indirect` leaves v0 = the target
// at the callee's entry and v0 / v1 / f0 as the callee left them.
float virtual_float(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot) {
    return call_indirect(rt, ctx, word(rt, word(rt, self) + slot), {self}, {}).f0;
}
// The release build's `assert(holder)` (0x08A5BB7C is `jr $ra; nop`): a null holder keeps going, as the original does.
void check_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    if (holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {message});
}
constexpr u32 kEmptyHolderCheck = 0x08CA7EB4u;
constexpr u32 kObjectCheck = 0x08CA7F04u;
constexpr u32 kElementCheck = 0x08CA7E0Cu;
constexpr u32 kHolderDestroy = 0x08A5B9ECu;

// 0x08C481C8 (a0 = first record, a1 = end pointer, a2 = destination): copies the 0xF0-byte records from a0 up to (not
// including) a1 into a2, both walking by 0xF0. A null destination skips the record it lands on — the test is made every
// iteration, so a walk that starts null copies from the second record to 0xF0. v0 = the destination after the last
// record, i.e. a2 itself when a1 == a0.

// 0x088C686C (a1 = object with a vtable, a2 = keyframe block): the block's +0x10 and +0x14 add up to a fraction that
// wraps into [0, length) with the object's virtual length (vtable slot 0x14), once by subtracting and once, when it is
// below half a keyframe, by adding. The block's +0x8 feeds a temporary array (0x088C50B8 builds it, 0x088C50C4 returns
// element `index` of it, 0x40 bytes each) whose +0x14 fields are the keyframes. v0 = the index of the keyframe below the
// fraction, -1 below the first and the count at or past the last. The block's flags (+0) pick what is written into it:
// bit 0 the position at +0x28..+0x30, bit 2 the heading at +0x34..+0x3C (0x08B4A430 is atan2f, 0x08B498AC sincos),
// bit 1 the four words at +0x18..+0x24 taken from both elements' +0x38 / +0x3C.

// 0x089EEA4C = MGraphFace::changePoints (Adhoc native, registrar 0x383108): with a1 = the face's holder, a2 = argument
// count and a3 = the argument holders, it copy-assigns `count` points into the face's own list (count at +0x264, 8-byte
// points at +0x268) starting at the index the second argument answers through vtable slot 0x3C. The first argument is
// read as an array (0x08A98674) whose elements are two-number arrays; each point takes element[0] and element[1]. Fewer
// than two arguments mean index 0, and the copy never passes the face's own point count. Ends with 0x089EDEDC, which
// rebuilds the segment lengths (+0xA68 flag, +0xA6C distances). a0 (the native's result holder) is not touched.

// 0x08A54104 (a0 = container, a1 = output object, a2 = a holder): with *a2 empty, walks the container's node list
// (head at a0+0x44, sentinel a0+0x3C, next through 0x08B5F16C) and for each node builds a record with 0x08A57B54(
// sp+0xC, node[0x14]+0xC, a1+0x18, node[0x14][0x10] plus either a1+0x1C or a1[0x18][0xC]) and hands it to
// 0x08A56824(record, a2). With *a2 set, it asks that object's vtable slot 0x90 for permission and then iterates the
// object's cursor (slot 0xA8 fills one, slot 8 tests it, slot 0xC advances): each element's [0x14]+4 is turned into a
// pair by 0x08A76ABC, whose elements 0/1 go through slots 0x84 / 0x5C and then to 0x08A565C0(a1, first, second).

// 0x088B7F74 (a0 = object with a plane at +0x20, a1 / a2 = two objects whose positions are at +0x28..+0x30 and their
// offset triples at +0x64..+0x6C): a culling test of the two positions against the object's plane, then
// 0x088B723C(a0, f12 = reach) finds a shared list; 0x088B75D8(found, a1+0x28, a2+0x28, a0+0x40) fills it, whose
// entries (8 bytes, count at +0x40) are rescaled and finally reversed. v0 is the address a2+0x64 on the culling exits,
// 0 after the first null answer, 0x088B75D8's result when the list is empty, and found + 8 * (count/2 - 1) after a
// reversal.
void func_088B7F74(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 third = ctx.gpr[6];

    const float plane_x = float_at(rt, self + 0x20u);
    const float plane_y = float_at(rt, self + 0x24u);
    const float plane_z = float_at(rt, self + 0x28u);
    // Third minus second: position (+0x28..+0x30) and its offset triple (+0x64..+0x6C).
    const float dx = float_at(rt, third + 0x28u) - float_at(rt, other + 0x28u);
    const float dy = float_at(rt, third + 0x2Cu) - float_at(rt, other + 0x2Cu);
    const float dz = float_at(rt, third + 0x30u) - float_at(rt, other + 0x30u);
    const float distance = (psp_mul(dx, plane_x) + psp_mul(dy, plane_y)) + psp_mul(dz, plane_z);
    const float near_limit = -((float_at(rt, third + 0x60u) + float_at(rt, other + 0x54u)) - 0.5f);
    if (distance < near_limit) {
        ctx.gpr[2] = third + 0x64u;
        return;
    }
    const float far_limit =
        (float_at(rt, third + 0x54u) + float_at(rt, other + 0x60u)) + 10.0f;
    const float ex = float_at(rt, third + 0x64u) - float_at(rt, other + 0x64u);
    const float ey = float_at(rt, third + 0x68u) - float_at(rt, other + 0x68u);
    const float ez = float_at(rt, third + 0x6Cu) - float_at(rt, other + 0x6Cu);
    if (!(distance <= far_limit)) {
        const float facing = (psp_mul(ex, plane_x) + psp_mul(ey, plane_y)) + psp_mul(ez, plane_z);
        if (0.0f <= facing) {
            ctx.gpr[2] = third + 0x64u;
            return;
        }
    }
    // The two weight factors the list is rescaled with: the offset triple against the object's +0x40..+0x68 rows.
    const float weight_x =
        (psp_mul(ex, float_at(rt, self + 0x48u)) + psp_mul(ey, float_at(rt, self + 0x58u))) +
        psp_mul(ez, float_at(rt, self + 0x68u));
    const float weight_y =
        (psp_mul(ex, float_at(rt, self + 0x40u)) + psp_mul(ey, float_at(rt, self + 0x50u))) +
        psp_mul(ez, float_at(rt, self + 0x60u));
    if (weight_x == 0.0f) {
        ctx.gpr[2] = third + 0x64u;
        return;
    }
    const float spread =
        (psp_mul(dx, float_at(rt, self)) + psp_mul(dy, float_at(rt, self + 4u))) +
        psp_mul(dz, float_at(rt, self + 8u));
    const float reach = std::fabs(distance) + std::fabs(spread);

    const u32 found = call_f(rt, ctx, 0x088B723Cu, {self}, {reach}).v0;
    if (found == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x088B75D8u, {found, other + 0x28u, third + 0x28u, self + 0x40u});

    const u32 count = word(rt, found + 0x40u);
    if (count == 0u) {
        // v0 keeps 0x088B75D8's result.
        return;
    }
    const float divisor = -weight_x;
    for (u32 index = 0u, slot = found;; ++index, slot += 8u) {
        const float ratio = float_at(rt, slot + 4u) / divisor;
        const float offset = weight_y - float_at(rt, self + 0x98u);
        put_float(rt, slot, float_at(rt, slot) + psp_mul(ratio, offset));
        put_float(rt, slot + 4u, psp_mul(ratio, -float_at(rt, self + 0xA0u)));
        if (!(index + 1u < word(rt, found + 0x40u))) break;
    }
    ctx.gpr[2] = 0u;
    if (0.0f < weight_x) {
        // Reverse the entries, swapping an 8-byte pair from both ends count/2 times.
        const u32 half = count >> 1u;
        if (half != 0u) {
            u32 low = 0u;
            u32 high = count - 1u;
            do {
                const u32 from = found + (high << 3u);
                const u32 to = found + (low << 3u);
                const float head = float_at(rt, from);
                const float tail = float_at(rt, to);
                put_float(rt, to, head);
                ++low;
                --high;
                const float head_other = float_at(rt, to + 4u);
                const float tail_other = float_at(rt, from + 4u);
                put_float(rt, to + 4u, tail_other);
                put_float(rt, from + 4u, head_other);
                ctx.gpr[2] = to;
                put_float(rt, from, tail);
            } while (half != low);
        }
    }
}

} // namespace
} // namespace new_batch_main_222
} // namespace gt::game

#define MAIN222(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_222::name, gt::ReturnKind::kind)
MAIN222(0x088B7F74u, func_088B7F74, Word);

// ===== merged from draft batch 224 (mergedrafts.sh) =====
// New batch 224 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; this is a draft batch, not yet
// verified by the differential gate.
//
// The shapes the batch repeats: a call whose v0/v1/f0 the next instruction reads (call_keep), the
// compiler's virtual call (v1 = vtable, v0 = the slot), the standard library's COW string (a header
// at data-0xC: length, capacity, reference count) with its release / push_back inline, and the
// compiler's vector {begin, end, capacity}.
//
// Left (read, not written), 2 of the 9 addresses:
//  - 0x08B758A4: a coroutine/continuation resume — 0x08B7470C builds a 0x4E8-byte context on its frame
//    (the s0-s7/sp/ra record) and the 6 path writes word(frame+0x9B8) over its own saved ra before the
//    epilogue returns through it. setjmp/longjmp-shaped, so not drafted.
//  - 0x08B30660: reads two stack-passed arguments (lbu/lw at fp+0x60 / fp+0x64) and builds an argument
//    block with unaligned swl/swr stores at sp+0..sp+0xB for the import 0x08C7AEC0; the header layout
//    was not certain enough to write.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_224 {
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
// A guest call that leaves v0/v1/f0 as the callee left them: the instructions after it read the
// callee's registers, and a callee that never writes v0 hands the previous one on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: `lw v1, 0(object); lw v0, offset(v1); jalr v0` — v1 is the vtable at
// the call, v0 the slot, and afterwards both are the callee's.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// ---------------------------------------------------------------------------------------------------
// 0x088EC7D8 (a0 = object, a1 = a {text, length, .., byte +9, word +0x1C} record, a2 / a3 = two output
// words): the object's +0x538 holder runs its virtual 0xD4; when the record has a text and a length a
// block is built on the stack (`length` bytes of the text through func_08B79A88 and, behind them, the
// word 3 and two zero bytes), and the holder's 0x68 virtual with (the signed half at 0x08CDD3AC, the
// table 0x08CA0B44, 0, that block, 0) gives the first id (s4, -1 when skipped), whose 0x74 virtual
// result goes to *a2. The holder's 0x68 with (the signed half at self+0x58C, 0x08CA0B34, 0, 0, 0) gives
// the second id, whose 0x74 result goes to *a3. Then a 0x40-byte record at the frame is cleared and
// filled: +0 = -1, +2 = the holder's 0x90 virtual byte, +8 = the second id, +0xC = the first id,
// +0x10 = the length, +0x38 = 9, +0x3C / +0x3D = -1, +0x3E = 0, +0x3F = 1, +0x34 = 0, +0x35 = 1 and,
// when the record's byte at +9 is set, +0x30 = its word at +0x1C. The holder's 0x68 with (the signed
// half at self+0x578, 0x08CA0B5C, 0, record, 0) gives a third id (s1); the 0x74 virtual result goes to
// the third id's +4 when not null, the holder's 0xD8 virtual runs and v0 = that 0x74 result (s0).

// ---------------------------------------------------------------------------------------------------
// 0x089AFA10 (a0 = object, a1 = an object whose member +0x14 owns the tree, a2 = a vector to fill): the
// key comes from the getter 0x089FEDFC (the word at 0x08CF5C44); the tree at frame +0x20 is made empty
// (its header at +0x24: no root, links to itself, count 0) and, under the lock 0x08CF4AA4, the caller's
// vector is assigned from the tree's owner and erased (func_08BFBB38, func_08BF9B6C). lower_bound(tree,
// &key) (func_08BF9104) either finds a node whose key at +0x10 is not above the key, or a hint_insert
// (func_08BF99BC) with the key and a zero second word makes one. The node's +0x14 receives a 12-byte
// object (func_08B62344) whose words are 0x08CCEAC8, 0x08BF8A30 and 0; then the object's +0x14 member is
// told about the tree through 0x0897876C and the guard at frame +0x1C takes the vtable 0x08CCEAB8.
// Every pointer of the temporary vector whose object does not carry 0x200 in its +0x138 flags is pushed
// back into a2 (the inline push_back, func_08BFB9D8 when the vector is full) and, under the lock again,
// a2 is assigned the temporary; the byte self+0x3C is set, 0x08B1C47C runs, the vector is emptied
// (func_08BF8B48 then func_08A5BC54) and the guard is released (0x089FD82C). v0 is the last call's.

// ---------------------------------------------------------------------------------------------------
// The standard library's COW string: a cell header sits 0xC bytes before the data pointer (length at
// -0xC, capacity at -8, reference count at -4); the shared empty string is the cell 0x08D74FD0.
constexpr u32 kStringEmptyCell = 0x08D74FD0u;
constexpr u32 kStringExchangeAndAdd = 0x08B60804u;  // __exchange_and_add(int *, int), the old value
constexpr u32 kStringRepDestroy = 0x08B8542Cu;      // _Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kStringFromCString = 0x08B85EB8u;     // string(out, const char *, const allocator &)
constexpr u32 kStringAssign = 0x08B855E0u;          // operator=(const string &)
constexpr u32 kStringGrow = 0x08B864ECu;            // the growth of an append

// The release of the cell the string at `slot` holds: the shared empty cell does nothing, otherwise
// the reference count at data-4 goes down and at zero the cell is destroyed with `flag_slot` (the
// allocator argument the original passes from its frame).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag_slot) {
    const u32 data = word(rt, slot);
    if (data - 0xCu == kStringEmptyCell) {
        ctx.gpr[4] = slot;  // the branch's delay slot
        return;
    }
    const u32 references = call(rt, ctx, kStringExchangeAndAdd, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) {
        ctx.gpr[4] = slot;
        return;
    }
    ctx.gpr[4] = slot;
    (void)call(rt, ctx, kStringRepDestroy, {data - 0xCu, flag_slot});
}

// `basic_string::push_back` inline: the cell grows (func_08B864EC(slot, length + 1)) when its capacity
// is short or it is shared, then the byte goes at the current length, the reference count is cleared,
// the new length stored and the terminator written behind the byte.
void append_byte(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    const u32 data = word(rt, slot);
    const u32 length = word(rt, data - 0xCu);
    const u32 capacity = word(rt, data - 0x8u);
    const u32 shared = word(rt, data - 0x4u);
    const u32 want = length + 1u;
    if (capacity < want || static_cast<s32>(shared) > 0) (void)call(rt, ctx, kStringGrow, {slot, want});
    const u32 current = word(rt, slot);
    const u32 current_length = word(rt, current - 0xCu);
    put8(rt, current + current_length, value);
    put(rt, current - 0x4u, 0u);
    put(rt, current - 0xCu, want);
    put8(rt, current + want, 0u);
}

// 0x08A473D0 (a0 = the string to build, a1 = the source string): when the word at 0x08D69524 is below
// 10 and its bit in 0x3D8 is set, the source is copied through a COW string that turned every '.' (0x2E)
// into a ',' (0x2C) (push_back inline, the growth through func_08B864EC), that copy is rebuilt from its
// bytes (func_08B85EB8) and assigned (func_08B855E0); otherwise the source is assigned directly. The
// result is constructed at a0 from the string's bytes (func_08B85EB8) and a0 is answered. Each temporary
// cell is released (0x08B60804 / 0x08B8542C, the shared empty cell skipped).

// ---------------------------------------------------------------------------------------------------
// 0x088A7F1C (a0 = object, a1 = a transform, a2 = another, a3 = a third, t0 = the extra argument the
// first call gets, t1 = a fourth transform, f12 / f13 / f14 = three floats): the local matrix at
// a0+0x104 is rebuilt from a2 and a1 under their +0x50 and +0x38 halves (0x08BAE264, 0x08BAE250,
// 0x08BAE2B0, 0x08BAE2FC and 0x08BAE330 are the float library's pair, matrix and product helpers).
// When the matrix's +4 and +8 words differ, or the float at the word the matrix points to, +0xC, is
// below f12, the matrices are combined with the negated xyz of 0x08BAC230(a1, a3) and t1
// (0x08BAC284, 0x08BAE278) into three 4-vectors whose w is f12 / f13 / f14, which 0x0896108C adds to
// a0+0x104. v0 is that call's result (the matrix's word on the early exit).

// ---------------------------------------------------------------------------------------------------
// 0x08B472AC (a0 = object with a list at +0x2C): the list's count (func_08B1FDB0) sizes two arrays on
// the stack: one 0x0C-byte record per entry, and one vtable word per entry. Walking the list from
// +0x30, an entry whose vtable's byte at +0x30 is set gives a record {vtable[0], 0xB0E, 0} and its
// vtable in the word array, until the count is reached or the list ends. That call descriptor list goes
// to func_08C7AE18(records, count, 0, 1); a null answer, or a negative one other than 0x80410717, ends
// the function. Otherwise each record again walks its entry: a state word at +8 with 0x100 / 0x200 /
// 0x800, or 2 / 4 / 8, selects the object (the word array entry) for the object's 0x94 and then 0xA4
// virtual with the object's vtable word as the second argument; in the 2 / 4 / 8 arm a byte at +0x31
// sends it to func_08B46AA0 instead, and a byte at +0x32 picks func_08B471FC over func_08B4665C after
// func_08B3F910 / func_08B463D4 marked it (the marked arm's 0x94 virtual carries 1 in a2). v0 is the
// queue's answer, 0 when the list is empty, or the last virtual call's.

// ---------------------------------------------------------------------------------------------------
// Shared pointers of the standard library: an object's reference count sits at control+8 (the ll/sc
// loops of the original), and a released count of one runs the object's virtual 0xC with the control
// block as a0. Wide strings use their own empty cell (0x08D75298) and _M_destroy (0x08B93554).
void count_up(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }
u32 count_down(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    if (count_down(rt, control + 8u) == 1u) (void)call_virtual(rt, ctx, control, 0x0Cu, {control});
}
void release_wide_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag_slot) {
    if (data - 0xCu == 0x08D75298u) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(references) > 0) return;
    (void)call(rt, ctx, 0x08B93554u, {data - 0xCu, flag_slot});
}

// 0x088B0818 (a0 = object with a tree at +8 under the lock +0x20, a1 = a key string, a2 = a pair
// {object, control block}): under the lock, a null pair does nothing. The key is copy-constructed at
// frame +4 (func_08B93CD8) and looked up (func_08BAEE1C); the end marker is self+0xC. At a node the
// key's cell is compared with the node's key cell (+0x10) through func_08B36170 over the shorter
// length, a non-zero answer used as is and otherwise the length difference: below zero inserts.
// func_08B9432C copy-constructs the pair at frame +0x10, func_08BAFA9C inserts it with the found node
// as the hint and the temporary's control block (frame +0x18) and key cell (frame +0x10) are
// released. Then the node's +0x14 takes the object (it and the passed control block get a reference
// each), the control block it held at +0x18 is released and replaced, and the passed control block's
// extra reference is released. The key temporary (frame +4) goes and the lock is released; v0 is the
// unlock's.

// ---------------------------------------------------------------------------------------------------
// 0x089DEBD4 (a0 = object, a1 = a holder whose word is an object with a count): the object's +0x140
// word, xor 0x80 and shifted right 7, picks one of its 12-byte vectors at +0xE0 + 0xC * bit + 0xC
// (begin, end, capacity). The holder's object answers its count through the 0x7C virtual (a null one is
// reported by func_08A5BB7C first): with a count the vector is resized to it (func_08BF1080 when it
// already holds more, otherwise func_08BF1768), and for every index two floats are fetched: the object's
// 0x84 virtual fills a temporary (index), that temporary's 0x84 (0) fills another, whose 0x54 virtual
// answers the float stored at the entry's +0 (func_08A5B9EC releases it); then the first temporary's
// 0x84 (1) and 0x54 give the float at the entry's +4. Both temporaries are released each round. v0 is
// the holder when the loop ends. A zero count instead empties the vector (its three words swapped with
// a zero vector on the frame, func_08BF0BF0) and frees its storage (func_08B35254).

} // namespace
} // namespace new_batch_main_224
} // namespace gt::game

#define MAIN224(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_224::name, gt::ReturnKind::kind)

// ===== merged from draft batch 225 (mergedrafts.sh) =====
// Main-session batch 225: functions the extra seeds made emittable, written by hand as structured C from `tools.disasm`.
// Draft only (no gate run in this session): each body keeps the original's v0 on every exit path, every argument register a
// callee reads, the delay slot of a `jal` before the call, and the frame size of the original's prologue.
// Four of the eight candidates are here: 088DF790 (the object state reset), 08AE5878 (the input dispatch), 088FA60C (the
// segment-list projection) and 08B30284 (the stream/resource loader). Left out on purpose:
//   08C51058  an rb-tree hint-insert descent with an inlined size-then-bytes key compare (167 insns, four interleaved compare
//             loops); its branch structure was not decoded with enough confidence to write it faithfully.
//   08C28AC0  inserts through three stack temporaries with exception-abort paths (08A5BB7C(0x08CB15A0)) and two virtual slots.
//   08C67404  formats into a stack buffer with a *dynamic* frame (`subu sp` from a computed size, `ins`/`ext`), so the frame
//             audit cannot see it and the stack block has no fixed offset.
//   08B477D4  a 0x5A0-byte command-block state machine around ten virtual slots and two Sony imports; not modelled here.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_225 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v0 / v1 / f0 as the callee left them (a caller that reads v1 after the call).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with the argument registers written like the original writes them before the jal (a0-a3, t0-t3).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call(rt, ctx, target, arguments);
}

// `lw v0, off(a0); jalr v0`: v0 = the function pointer before the call, then the callee's v0 (one that never writes v0
// returns its own address).
u32 call_pointer(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

s32 signed_of(u32 value) { return static_cast<s32>(value); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// The callee-saved registers a body keeps state in: the original restores them before it returns or tail-calls.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    u32 saved_fp;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), saved_fp(c.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved_fp;
    }
};

// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.

// 0x08AE5878 (a0 = object, a1 = index): asks the object's +0x34 handler twice (first answer = `first`, second = `second`).
// When `first` lies inside the object's +0x88 / +0x89 signed-byte range the pair is packed into one opcode word
// ((index | 0xB0) << 16 | first << 8 | second) and sent through the object's +0x10 -> +0x10 -> +0x8 chain; then, and also for a
// `first` below +0x88, `first` selects a 0..0x7F action (table 0x08C916EC) that writes one of the object's input bit fields or
// forwards the request to 08AE85E8 / 08AE3678 / 08AE3708. Returns 1, or 0 when 08AE3708 reports no change.

// 0x088FA60C (a0 = object, a1 = out block, a2 = origin point, a3 = target point, t0 = the answer): walks the object's
// +0x4 segment list (088FAD1C fills {base, cursor, end} at sp+0x80; each 16-byte record's signed half at +0xC chains to the
// next through +0x10). The origin and the target are subtracted (08BAC428 at the entry) and each segment is projected on the
// x/z plane; the first segment whose two cross products agree gets its unit direction in the out block's first three floats,
// -(direction . segment start) at +0xC, 0.5 at +0x10 / +0x14 and 0 at +0x18. Returns t0, or -1 when the list is empty, the
// base is null or the list runs out. The two pair-returning helpers (08BAC270, 08BBBE54) hand their arguments back in v0:v1.
// Branches the routes do not take (checked against the asm by hand): the base-null exit (s3 == 0) and the empty list exit.

// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
} // namespace
} // namespace new_batch_main_225
} // namespace gt::game

#define MAIN225(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_225::name, gt::ReturnKind::kind)

// ===== merged from draft batch 226 (mergedrafts.sh) =====
// New batch main-226 (draft, unverified): eight functions the recompiler emitted that nothing in src/ defines yet.
// Written by hand from `tools.disasm` as structured C. None of them has a name with evidence, so everything keeps
// its address and the comments carry what the asm says. Input shapes for the synthetic generator:
// /tmp/claude-1000/shapes_main226.txt (see also config/synth_shapes.txt).
//
// The families:
//  - the string-keyed tree's insert-with-hint, three per-TU instantiations of the same body (0x08BAFA9C,
//    0x08C335FC, 0x08C4ECB0) that differ only in their two tree helpers;
//  - a vector insert-fill over 32-byte elements (0x08BBB178);
//  - a boxed value asked for a float, twelve type-tagged arms (0x08C4DC48);
//  - a 4x4 linear solve with partial pivoting (0x08C52F8C);
//  - a four-value builder with two modes (0x0896E614);
//  - a record parser with a variable-length stack array (0x08A2BA74).
// Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_226 {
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
// The same, keeping v0/v1/f0/a1 as the callee left them (the callees whose f0 the code stores, and the one whose
// a1 the next call reads).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with a value in $f12 (the elimination helper of the solve takes its factor there).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       float value) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// --- the string-keyed tree's insert-with-hint (three instantiations) ---
//
// The tree at a0: +0x04 the header node (what `end()` is), +0x0C a node compared against the hint, +0x10 the
// rightmost node, +0x14 the element count. A node: +0x08/+0x0C its children, +0x10 the key, a std::string whose
// characters are at the word read there and whose length is the word 0xC bytes before them.
// The instantiation supplies its own insert-unique (a0 = tree, a1 = key, answers the node) and insert-at-position
// (a0 = tree, a1 = 0 or the position itself, a2 = the position, a3 = the key, answers the node).
constexpr u32 kKeyCompare = 0x08B36170u;    // memcmp(left, right, shorter)
constexpr u32 kPreviousNode = 0x08B5F174u;  // --iterator
constexpr u32 kNextNode = 0x08B5F100u;      // ++iterator

// The original's key comparison: memcmp over the shorter length, the difference of the lengths breaking the tie.
s32 key_compare(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right) {
    const u32 left_length = word(rt, left - 0xCu);
    const u32 right_length = word(rt, right - 0xCu);
    const u32 shorter = left_length < right_length ? left_length : right_length;
    const s32 compared = static_cast<s32>(call(rt, ctx, kKeyCompare, {left, right, shorter}));
    if (compared != 0) return compared;
    return static_cast<s32>(left_length - right_length);
}
u32 node_key(Runtime &rt, u32 node) { return word(rt, node + 0x10u); }

// a0 = tree, a1 = the hint node, a2 = the key; v0 = the node the insert answered, or the hint when the key is
// already at that position (the iterator the original hands back then).
void insert_with_hint(Runtime &rt, AllegrexContext &ctx, u32 insert_unique, u32 insert_at) {
    const u32 tree = ctx.gpr[4];
    const u32 hint = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    if (hint == tree + 4u) {
        // The hint is end(): the new key goes after the rightmost node when it is greater than that node's key.
        if (word(rt, tree + 0x14u) != 0u) {
            const u32 key_data = word(rt, key);
            const u32 rightmost = word(rt, tree + 0x10u);
            if (key_compare(rt, ctx, node_key(rt, rightmost), key_data) < 0) {
                ctx.gpr[2] = call(rt, ctx, insert_at, {tree, 0u, rightmost, key});
                return;
            }
        }
        ctx.gpr[2] = call(rt, ctx, insert_unique, {tree, key});
        return;
    }
    const u32 key_data = word(rt, key);
    if (key_compare(rt, ctx, key_data, node_key(rt, hint)) >= 0) {
        // key >= the hint's key: the key belongs after the hint.
        if (key_compare(rt, ctx, node_key(rt, hint), key_data) >= 0) {
            ctx.gpr[2] = hint;  // equal: the key is the hint's own
            return;
        }
        if (word(rt, tree + 0x10u) == hint) {
            ctx.gpr[2] = call(rt, ctx, insert_at, {tree, 0u, hint, key});
            return;
        }
        const u32 next = call(rt, ctx, kNextNode, {hint});
        if (key_compare(rt, ctx, key_data, node_key(rt, next)) >= 0) {
            ctx.gpr[2] = call(rt, ctx, insert_unique, {tree, key});
            return;
        }
        // Between the hint and its successor: on the successor when the hint has a right child (the non-zero first
        // argument asks the callee to take the position's left slot), otherwise on the hint itself.
        if (word(rt, hint + 0xCu) != 0u) {
            ctx.gpr[2] = call(rt, ctx, insert_at, {tree, next, next, key});
        } else {
            ctx.gpr[2] = call(rt, ctx, insert_at, {tree, 0u, hint, key});
        }
        return;
    }
    // key < the hint's key: the key belongs before the hint.
    if (hint == word(rt, tree + 0xCu)) {
        ctx.gpr[2] = call(rt, ctx, insert_at, {tree, hint, hint, key});
        return;
    }
    const u32 previous = call(rt, ctx, kPreviousNode, {hint});
    if (key_compare(rt, ctx, node_key(rt, previous), key_data) >= 0) {
        ctx.gpr[2] = call(rt, ctx, insert_unique, {tree, key});
        return;
    }
    if (word(rt, previous + 0xCu) != 0u) {
        ctx.gpr[2] = call(rt, ctx, insert_at, {tree, hint, hint, key});
    } else {
        ctx.gpr[2] = call(rt, ctx, insert_at, {tree, 0u, previous, key});
    }
}


// --- a vector of 32-byte elements: insert `count` copies of a value at a position ---
//
// a0 = the vector {begin, finish, end of storage}, a1 = the position, a2 = the count, a3 = the value.
// With room left past the finish, the elements after the position move up and the new range is filled; otherwise a
// new block is allocated (max(size, count) more elements), the head, the fill and the tail are built into it and
// the old block is destroyed and freed.

// --- a boxed value asked for a float ---
//
// a0 = the box {type tag at +0, value pointer at +4}, a1 = where the float goes. Each arm compares the tag with
// one type's singleton and reads the value through the pointer with that type's conversion. v0 = 1 when an arm
// took it, 0 otherwise.
constexpr u32 kTagOneWordFloat = 0x08B9DDB0u;  // the type whose value is one raw float word
constexpr u32 kTagTwoWords = 0x08C4D18Cu;
constexpr u32 kTagSignedByte = 0x08BC473Cu;
constexpr u32 kTagUnsignedByteA = 0x08BC48B4u;
constexpr u32 kTagSignedHalf = 0x08BC45C4u;
constexpr u32 kTagUnsignedHalf = 0x08BC444Cu;
constexpr u32 kTagWordAsSigned = 0x08BC42D4u;
constexpr u32 kTagUnsignedWord = 0x08B9E8D4u;
constexpr u32 kTagPairFloat = 0x08BC415Cu;
constexpr u32 kTagFixed64 = 0x08BC3FE4u;
constexpr u32 kTagUnsignedByteB = 0x08B9CEBCu;
constexpr u32 kTagSignedByteB = 0x08BC4A2Cu;
constexpr u32 kPairToFloat = 0x08B6EF68u;   // (low word, high word) -> $f0
constexpr u32 kWordsToFloat = 0x08B71EC8u;  // (low word, high word) -> $f0, the two-word arm's own helper
constexpr u32 kFixed64Compare = 0x08B6EE4Cu;  // (low word, high word, 0, 0) -> int

// The tag word is read before the type function runs, as the original's call delay slot does.
bool tag_matches(Runtime &rt, AllegrexContext &ctx, u32 self, u32 type_function) {
    const u32 tag = word(rt, self);
    return tag == call(rt, ctx, type_function, {});
}
// The PSP's integer-to-float sequence for an unsigned word: GCC halves it (keeping the lowest bit) and doubles the
// result, which is exact for every input and is what the original executes.
float float_of_unsigned(u32 value) {
    if (static_cast<s32>(value) >= 0) return static_cast<float>(static_cast<s32>(value));
    const float half = static_cast<float>(static_cast<s32>((value >> 1) + (value & 1u)));
    return half + half;
}
float float_of_signed_byte(Runtime &rt, u32 address) { return static_cast<float>(static_cast<std::int8_t>(rt.memory().load8(address))); }
float float_of_signed_half(Runtime &rt, u32 address) { return static_cast<float>(static_cast<std::int16_t>(rt.memory().load16(address))); }
float float_of_unsigned_half(Runtime &rt, u32 address) { return static_cast<float>(rt.memory().load16(address)); }
float float_of_unsigned_byte(Runtime &rt, u32 address) { return static_cast<float>(rt.memory().load8(address)); }


// --- a 4x4 linear solve with partial pivoting ---
//
// a0 = the matrix (its 4x4 floats copied into the frame), a1 = the four floats the solution is written to, a2 =
// the four right-hand values. The frame holds four columns of four floats 0x10 bytes apart (column c, row r at
// 0x10 + 0x10c + 4r) and the right-hand side at sp; the pivot search swaps rows in every column, the elimination
// factors the rows below the pivot, and the back substitution divides by the diagonal. v0 = 1 when it solved, 0 at
// a zero pivot.

// --- a four-value builder: a temporary object, four values, moved into the caller's holder ---
//
// a0 = the caller's holder, a1 = the second argument the temporary's constructor is handed (the original leaves
// $a1 untouched, so the caller's value goes through), a2 = the mode, a3 = the source.
// Mode 0 reads four values into the frame (0x08966B20) and assigns them into a four-element vector; mode 1 builds
// the vector from the source (0x08A98674) and, when it holds exactly four elements, takes each element's virtual
// slot 0x3C and passes the four answers to 0x089668D8. Both release the vector, then the temporary object.
constexpr u32 kValueCtor = 0x08A85B1Cu;     // (element, value) -> a temporary the element may take
constexpr u32 kValueMove = 0x08A5BAD8u;     // (holder, source object)
constexpr u32 kValueRelease = 0x08A5B9ECu;  // (slot)
constexpr u32 kNullObject = 0x08A5BB7Cu;    // (message)

// One element assignment: the temporary is built from the value, the element takes the temporary's object unless
// it is the temporary itself, and the temporary is released.
void assign_element(Runtime &rt, AllegrexContext &ctx, u32 element, u32 slot, u32 value) {
    (void)call(rt, ctx, kValueCtor, {slot, value});
    const u32 temporary = word(rt, slot);
    if (element != slot) (void)call(rt, ctx, kValueMove, {element, temporary});
    (void)call(rt, ctx, kValueRelease, {slot});
}


// --- a record parser with a variable-length stack array ---
//
// a0 = the caller's holder. A temporary object (0x08A98A70) and a 0x290-byte text buffer are made; 0x08B31FAC
// fills the buffer and answers how many records it holds. Each record is 0x14 bytes of the buffer and one word of
// a stack array whose size the count picks (the original's `subu $sp`): the three 0x08A6BBE8 call sites take the
// record's string, its second string and its third field, each moved into the object the call answers unless that
// is the frame slot itself, and 0x08B8A03C stores the record into the object's list at +0x14. The array and the
// temporary are released at the end. v0 is the last release's.

} // namespace
} // namespace new_batch_main_226
} // namespace gt::game

#define MAIN226(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_226::name, gt::ReturnKind::kind)

// ===== merged from draft batch 227 (mergedrafts.sh) =====
// New batch 227 (main session): functions emitted by the recompiler that no src/ file defines or
// registers, none of which the gate could reach with useful inputs before the synthetic shapes of
// /tmp/claude-1000/shapes_main227.txt. Written by hand from `tools/disasm` (Ghidra pseudocode as a
// reading aid only); this is a draft batch, not yet verified by the differential gate.
//
// Conventions, as in the other batches: `call_set` writes the argument registers the original sets
// before the jal (a0-a3, t0-t3 in order) and leaves the rest as the caller had them, `call_keep`
// carries the callee's v0 / v1 / f0 on into the context; the delay slot of a call runs BEFORE the
// call; callee-saved registers (s0-s7, fp) are never written here (the original restores them);
// dead stack (saved registers, spills nothing reads) is not reproduced, the frames callees read are.
//
// Static audits after the last edit: `tools.frame_audit` 0 wrong, `tools.literal_check` 8 functions and
// 0 literals missing, `tools.arg_reads` 0 calls (the two that take the caller's untouched a1 pass it
// explicitly). `tools.sp_loads` lists nine callee-saved reloads, all modelled here as words of the
// frame: 0881E0EC / 0881E198 / 0881E24C / 0881E2CC (the collection in sp+8, the array in sp+0x10, the
// list in sp+0xC), 089BB048 (the found object in sp+0x20), 089DC860 / 089DC9E4 / 089DCA50 (the shape in
// sp+0x14) and 089DCA18 (the holder the slot-0x84 call fills at sp).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_227 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 sign_fill(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 31); }
inline u32 arithmetic_shift(u32 value, unsigned by) { return static_cast<u32>(static_cast<s32>(value) >> by); }

// A guest call whose v0 / v1 / f0 stay in the context like the original's (a callee that writes no v0
// hands the previous one on to the code after it — call_guest starts it with the caller's v0).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address,
                            std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A call with the argument registers set as the original sets them before the jal.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}

// The word at `offset` of the vtable the object's first word points to (the original's `lw v1, 0(o)`,
// `lw v0, N(v1)`, `jalr v0`).
inline u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// The release of a string cell whose data pointer is `data` (hot_batch_95's release_cell, with the
// caller's frame base as the flag): nothing when data - 0xC is the shared empty cell 0x08D74FD0,
// otherwise 0x08B60804(data - 4, -1) and, when its result is not positive, 0x08B8542C(data - 0xC, base).
// a1 after the release is not observable here: both call sites set it for their next call.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 base) {
    if (data - 0xCu == 0x08D74FD0u) return;
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, base});
}

// A call with one float argument in $f12 (0x08A87EEC's shape).
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// --- the scene lookup 0x089BAF40 ----------------------------------------------------------
//
// a0 = the scene, a1 = a holder whose word is a counted block (its header 0xC bytes before it). With
// that header zero the scene's key holder at +0x58 is reset to an empty one (0x08A696E4 /
// 0x08A6A23C / 0x08A69D68) and the function ends. Otherwise 0x08A7BDBC(self) answers a search
// object, the key at sp+0x14 is built (0x08A5D438) and looked up with the scene's name
// (0x08A7BCC0) through 0x08A7D5FC; a miss destroys the key. The cache 0x089BA9B4(self) may be null
// (then the argument's holder is copied into the scene's +0x58 and the key destroyed). With the
// cache, a second probe at sp+0x20 over the pair at sp+0x18 / sp+0x1C decides: a hit takes the value
// holder at sp+0x24 (the object's slot 0x1C, called with sp+0x24 and sp+0xC), compares it with the
// scene, and either keeps, inserts (0x08A7DE18 / 0x08A7F5FC / 0x08A6A23C / 0x08A7E6E0 around an
// object_retain + object_release pair) or just stores the scene's +0x58 into the cache entry; a miss
// (or a null probe) resets +0x58 from the wanted holder and stores the entry with 0x08A7E6E0.
// v0 is the last call's (the key holder's destruction), never a constant.
void scene_lookup(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    if (word(rt, word(rt, argument) - 0xCu) == 0u) {
        const u32 temporary = frame.at(0x10u);
        (void)call_set(rt, ctx, 0x08A696E4u, {temporary});
        (void)call_set(rt, ctx, 0x08A6A23Cu, {self + 0x58u, temporary});
        (void)call_set(rt, ctx, 0x08A69D68u, {temporary});
        return;
    }
    const u32 search = call_set(rt, ctx, 0x08A7BDBCu, {self});
    if (search == 0u) return;  // v0 = 0, as the search left it
    const u32 key = frame.at(0x14u);
    const u32 stored = frame.at(0x18u);
    const u32 wanted = frame.at(0x1Cu);
    const u32 probe = frame.at(0x20u);
    (void)call_set(rt, ctx, 0x08A5D438u, {key});
    const u32 name = call_set(rt, ctx, 0x08A7BCC0u, {self});
    (void)call_set(rt, ctx, 0x08A7D5FCu, {search, key, name});
    if (word(rt, key) == 0u) {
        (void)call_set(rt, ctx, 0x08A5B9ECu, {key});
        return;
    }
    const u32 cache = call_set(rt, ctx, 0x089BA9B4u, {self});
    if (cache == 0u) {
        const u32 temporary = frame.at(0u);
        (void)call_set(rt, ctx, 0x08A69654u, {temporary, argument});
        (void)call_set(rt, ctx, 0x08A6A23Cu, {self + 0x58u, temporary});
        (void)call_set(rt, ctx, 0x08A69D68u, {temporary});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {key});
        return;
    }
    (void)call_set(rt, ctx, 0x08A6972Cu, {stored, self + 0x58u});
    (void)call_set(rt, ctx, 0x08A69654u, {wanted, argument});
    (void)call_set(rt, ctx, 0x08A5D438u, {probe});
    (void)call_set(rt, ctx, 0x08A7D5FCu, {cache, probe, stored});
    if (word(rt, probe) == 0u) {
        if (word(rt, stored) != word(rt, wanted))
            (void)call_set(rt, ctx, 0x08A6A23Cu, {self + 0x58u, wanted});
        (void)call_set(rt, ctx, 0x08A7E6E0u, {cache, self + 0x58u, key});
    } else {
        const u32 value = frame.at(0x24u);
        const u32 slot = frame.at(0xCu);
        (void)call_set(rt, ctx, 0x08A76AA0u, {value});
        const u32 found = word(rt, probe);
        if (found == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CA0u});
        const u32 method = word(rt, word(rt, found) + 0x1Cu);
        (void)call_set(rt, ctx, 0x08A76AA0u, {slot});
        (void)call_keep(rt, ctx, method, {found, value, slot});  // a0 = the object, a1 / a2 the holders
        (void)call_set(rt, ctx, 0x08A5B9ECu, {slot});
        if (word(rt, value) != self) {
            const u32 inserted = frame.at(4u);
            (void)call_set(rt, ctx, 0x08A7F5FCu, {inserted, cache, wanted});
            (void)call_set(rt, ctx, 0x08A6A23Cu, {self + 0x58u, inserted});
            (void)call_set(rt, ctx, 0x08A69D68u, {inserted});
            (void)call_set(rt, ctx, 0x08A7E6E0u, {cache, self + 0x58u, key});
        } else if (word(rt, stored) != word(rt, wanted)) {
            const u32 inserted = frame.at(8u);
            (void)call_set(rt, ctx, 0x08A5BA28u, {self});
            (void)call_set(rt, ctx, 0x08A7DE18u, {cache, stored});
            (void)call_set(rt, ctx, 0x08A7F5FCu, {inserted, cache, wanted});
            (void)call_set(rt, ctx, 0x08A6A23Cu, {self + 0x58u, inserted});
            (void)call_set(rt, ctx, 0x08A69D68u, {inserted});
            (void)call_set(rt, ctx, 0x08A7E6E0u, {cache, self + 0x58u, key});
            (void)call_set(rt, ctx, 0x08A5B970u, {self});
        }
        (void)call_set(rt, ctx, 0x08A5B9ECu, {value});
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {probe});
    (void)call_set(rt, ctx, 0x08A69D68u, {wanted});
    (void)call_set(rt, ctx, 0x08A69D68u, {stored});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {key});
}

// --- the image-shape floats 0x089DC808 ----------------------------------------------------
//
// a0 = the output holder, a2 = the mode, a3 = a word whose first word is the holder object. The shape
// at sp+0x14 comes from 0x089DB3B4. Mode 0: a 4-element vector at sp+0x20 (0x08A98C1C) is filled with
// the four floats of the block 0x089DA904(shape) — each element replaced through a temporary holder
// at sp+0x10 / sp+0xC / sp+8 / sp+4 that 0x08A87EEC($f12) builds — and the vector replaces *out.
// Mode 1: the object's slot 0x7C gives a count, up to four floats are read from the sub-objects the
// object's slot 0x84 (a0 = sp, a1 = object, a2 = index) answers, each through that object's slot
// 0x54, into sp+0x20..sp+0x2C (all 1.0 first, sp+0x30 = -1); the shape is then updated through
// 0x089DA90C(shape, sp+0x20). Any other mode does nothing but the shape's destruction. v0 is the
// last call's (the shape holder's destruction at sp+0x14), not a constant.
void image_shape_floats(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 out = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 holder_pointer = ctx.gpr[7];
    const u32 shape_slot = frame.at(0x14u);
    (void)call_set(rt, ctx, 0x089DB3B4u, {shape_slot, ctx.gpr[5]});  // a1 is the caller's, never set here
    ctx.gpr[2] = 1u;  // the asm's v0 = 1 before the mode test
    if (mode == 0u) {
        (void)call_set(rt, ctx, 0x08A98C1Cu, {frame.at(0x20u), 4u});
        u32 shape = word(rt, shape_slot);
        if (shape == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA752Cu});
        const u32 floats = call_set(rt, ctx, 0x089DA904u, {shape});
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 element = word(rt, word(rt, frame.at(0x20u)) + 0x14u) + 4u * index;
            const u32 temporary = frame.at(0x10u - 4u * index);
            (void)call_float(rt, ctx, 0x08A87EECu, {temporary}, {float_at(rt, floats + 4u * index)});
            if (element != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {element, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        if (out != frame.at(0x20u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x20u))});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
    } else if (mode == 1u) {
        u32 holder = word(rt, holder_pointer);
        if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        const u32 count = call_indirect(rt, ctx, slot_of(rt, holder, 0x7Cu), {holder});
        put_float(rt, frame.at(0x20u), 1.0f);
        put(rt, frame.at(0x30u), 0xFFFFFFFFu);
        put_float(rt, frame.at(0x2Cu), 1.0f);
        put_float(rt, frame.at(0x28u), 1.0f);
        put_float(rt, frame.at(0x24u), 1.0f);
        if (count != 0u) {
            for (u32 index = 0u; index != 4u && index != count; ++index) {
                holder = word(rt, holder_pointer);
                if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
                const u32 target = frame.at(0u);
                const u32 vtable = word(rt, holder);  // the asm's v0 at the jalr (the slot goes in v1)
                ctx.gpr[2] = vtable;
                (void)call_keep(rt, ctx, word(rt, vtable + 0x84u), {target, holder, index});
                u32 value = word(rt, target);
                if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5CA0u});
                const GuestResult read = call_indirect(rt, ctx, slot_of(rt, value, 0x54u), {value}, {});
                put_float(rt, frame.at(0x20u) + 4u * index, read.f0);
                (void)call_set(rt, ctx, 0x08A5B9ECu, {target});
            }
        }
        holder = word(rt, shape_slot);
        if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA752Cu});
        (void)call_set(rt, ctx, 0x089DA90Cu, {holder, frame.at(0x20u)});
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {shape_slot});
}

// --- the menu car list 0x0881E0AC (MCarCollection::getCarsForMenu, adhoc registrar 0x383108) -----
//
// a0 = the output holder, a3 = the menu argument list. The collection object (0x0881BD98 at sp+8,
// 0x0881B068 to its engine object at sp+0x24) and the argument list (0x08A98674 at sp+0xC) are
// resolved; an empty array is built at sp+0x10 (0x08A98A70). For each argument (the list's
// [begin, end) word pairs at +0x14 / +0x18), the object's slot 0x50 answers two words, which
// 0x08930458 splits into a count (s6) and a key (s5 = the slot's v1, read in the call's delay slot);
// 0x0881A840(engine, -, slot's v0, key) then returns the flag buffer. Each of the count bytes gives
// the item count in its low nibble at +2: a positive one builds an item at sp+4 (0x0884CD28 with the
// index and the count) and pushes it into the array's vector at +0x14; when no item was built for an
// argument at all, one item with a zero index and count is built and pushed instead. Finally the
// array replaces *out (0x08A5BAD8) and the array and the list are destroyed.
void menu_car_list(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 out = ctx.gpr[4];
    const u32 arguments = ctx.gpr[7];
    const u32 self_holder = frame.at(8u);
    const u32 item = frame.at(4u);
    (void)call_set(rt, ctx, 0x0881BD98u, {self_holder, ctx.gpr[5]});  // a1 is the caller's, never set here
    u32 collection = word(rt, self_holder);
    if (collection == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 engine = call_set(rt, ctx, 0x0881B068u, {collection});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {self_holder});
    (void)call_set(rt, ctx, 0x08A98674u, {frame.at(0xCu), arguments});
    (void)call_set(rt, ctx, 0x08A98A70u, {frame.at(0x10u)});
    u32 index = 0u;
    for (;;) {
        const u32 list = word(rt, frame.at(0xCu));
        if (list == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
        const u32 begin = word(rt, list + 0x14u);
        if (!(index < arithmetic_shift(word(rt, list + 0x18u) - begin, 2))) break;
        u32 object = word(rt, begin + 4u * index);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98EFCu});
        const GuestResult method = call_indirect(rt, ctx, slot_of(rt, object, 0x50u), {object}, {});
        const u32 object_v0 = method.v0;
        const u32 object_v1 = method.v1;  // the call's delay slot keeps it for 0x0881A840
        const s32 count = static_cast<s32>(call_set(rt, ctx, 0x08930458u, {object_v0, object_v1}));
        const GuestResult items = call_keep(rt, ctx, 0x0881A840u, {engine, 0u, object_v0, object_v1});
        bool built = false;  // the asm's v1 flag is sticky over the inner loop
        if (count > 0) {
            const u32 buffer = items.v0;
            for (u32 position = 0u; position < static_cast<u32>(count); ++position) {
                const u32 length = rt.memory().load8(buffer + position + 2u) & 0xFu;
                if (length == 0u) continue;
                u32 array = word(rt, frame.at(0x10u));
                if (array == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
                array += 0x14u;
                (void)call_set(rt, ctx, 0x0884CD28u, {item, 0u, object_v0, object_v1, position, length});
                const u32 end = word(rt, array + 4u);
                if (end == word(rt, array + 8u)) {
                    (void)call_set(rt, ctx, 0x08B8A03Cu, {array, end, item});
                } else {
                    if (end != 0u) (void)call_set(rt, ctx, 0x08A76ABCu, {end, item});
                    put(rt, array + 4u, word(rt, array + 4u) + 4u);
                }
                (void)call_set(rt, ctx, 0x08A5B9ECu, {item});
                built = true;
            }
        }
        if (!built) {
            u32 array = word(rt, frame.at(0x10u));
            if (array == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
            array += 0x14u;
            (void)call_set(rt, ctx, 0x0884CD28u, {frame.at(0u), 0u, object_v0, object_v1, 0u, 0u});
            const u32 end = word(rt, array + 4u);
            if (end == word(rt, array + 8u)) {
                (void)call_set(rt, ctx, 0x08B8A03Cu, {array, end, frame.at(0u)});
            } else {
                if (end != 0u) (void)call_set(rt, ctx, 0x08A76ABCu, {end, frame.at(0u)});
                put(rt, array + 4u, word(rt, array + 4u) + 4u);
            }
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
        ++index;
    }
    const u32 array = frame.at(0x10u);
    if (out != array) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, array)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {array});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
}

// --- the member list 0x08A3013C -----------------------------------------------------------
//
// a0 = the output holder. The engine 0x08B09A04(0x08CF6648) is asked (0x08B2FC48) for up to 0x10
// records of 0x98 bytes at sp+0x20; the count it returns (0 or less ends the function) sizes a vector
// at sp+0x1C (0x08A98C1C) and a variable-length array of 4-byte holders just below the frame
// (0x08A6BA44 each). Per record, four labeled parts are appended to that record's holder — the 64-bit
// value at +0/+4 through 0x08A5DEE8, the text at +0x10 through 0x08B85EB8 and 0x08A6D2D4, the word
// at +8 through 0x08A85B1C, the byte at +0x90 through 0x08A97A6C — and the holder is assigned into
// the vector's element `i` (0x08A76ABC). The vector then replaces *out (0x08A5BAD8); the array's
// holders and the vector at sp+0x1C are destroyed, the array in reverse order.
void member_list(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA00u);
    const u32 fp = frame.at(0u);
    const u32 out = ctx.gpr[4];
    const u32 engine = call_set(rt, ctx, 0x08B09A04u, {0x08CF6648u});
    const s32 count = static_cast<s32>(call_set(rt, ctx, 0x08B2FC48u, {engine, fp + 0x20u, 0x10u, 1u, 1u}));
    if (count <= 0) return;
    const u32 vector = fp + 0x1Cu;
    (void)call_set(rt, ctx, 0x08A98C1Cu, {vector, static_cast<u32>(count)});
    const u32 array_base = ctx.gpr[29] - ((static_cast<u32>(count) - 1u) * 4u + 0x20u);
    ctx.gpr[29] = array_base;
    for (u32 index = 0u; index < static_cast<u32>(count); ++index)
        (void)call_set(rt, ctx, 0x08A6BA44u, {array_base + 4u * index});
    const u32 empty = fp + 4u;
    for (u32 index = 0u; index < static_cast<u32>(count); ++index) {
        const u32 record = fp + 0x20u + 0x98u * index;
        const u32 text = fp + 0x30u + 0x98u * index;
        const u32 holder = array_base + 4u * index;
        // the 64-bit value at the record's +0 / +4
        {
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7BCu});
            const u32 temporary = fp + 0x18u;
            (void)call_set(rt, ctx, 0x08A5DEE8u, {temporary, 0u, word(rt, record), word(rt, record + 4u)});
            if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        // the text at the record's +0x10
        {
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7C4u});
            const u32 made = fp + 0x10u, part = fp + 0x14u;
            (void)call_set(rt, ctx, 0x08B85EB8u, {made, text, fp + 1u});
            (void)call_set(rt, ctx, 0x08A6D2D4u, {part, made});
            if (slot != part) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, part)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {part});
            release_string(rt, ctx, word(rt, made), fp);
        }
        // the word at the record's +8
        {
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7D0u});
            const u32 temporary = fp + 0xCu;
            (void)call_set(rt, ctx, 0x08A85B1Cu, {temporary, word(rt, record + 8u)});
            if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        // the byte at the record's +0x90
        {
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7D8u});
            const u32 temporary = fp + 8u;
            (void)call_set(rt, ctx, 0x08A97A6Cu, {temporary, rt.memory().load8(record + 0x90u)});
            if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        // the holder becomes the vector's element `index` (the element's address is computed in the
        // call's delay slot, from the vector's begin pointer)
        const u32 element = word(rt, word(rt, vector) + 0x14u) + 4u * index;
        (void)call_set(rt, ctx, 0x08A76ABCu, {empty, holder});
        if (element != empty) (void)call_set(rt, ctx, 0x08A5BAD8u, {element, word(rt, empty)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {empty});
    }
    if (out != vector) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, vector)});
    for (u32 index = static_cast<u32>(count); index > 0u; --index)
        (void)call_set(rt, ctx, 0x08A5B9ECu, {array_base + 4u * (index - 1u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {vector});
    ctx.gpr[29] = fp;
}

// --- the shared-object text 0x08A30594 ----------------------------------------------------
//
// a0 = the output holder, a2 = a count (0 or less returns before anything happens, leaving v0 as the
// caller had it), a3 = a word whose first word is the HObject. Builds a line into the string builder
// at sp+0x28 (0x08A6BA44) out of the lookup 0x08B2F8A4(engine, object's slot 0x3C, sp+0x30):
// "address" + the word at sp+0x30, "nickname" + the pointer at sp+0x34 (converted into sp+0xD8 by
// 0x08A950D0, or the constant 0x08CF6ED8 when null), "index" + the pointer again, a fourth part that
// 0x08B85EB8 builds at sp+0x10 out of the text at sp+0x48, the 64-bit value at sp+0x38 through
// 0x08A5DEE8, the 64-bit value at sp+0xD0 through 0x08A83160; then the builder's text is copied to
// sp+4 (0x08A76ABC) and assigned to *out (0x08A5BAD8) before every temporary is destroyed.
// Every append has the same shape: the builder's slot for the label (0x08A6BBE8) in `slot`, a
// temporary at a fixed stack offset that a constructor fills, the assignment into the slot when the
// slot is not the temporary itself, and the temporary's destruction (0x08A5B9EC).
void shared_object_text(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x200u);
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 holder_pointer = ctx.gpr[7];
    if (count <= 0) return;
    const u32 holder = word(rt, holder_pointer);
    const u32 engine = call_set(rt, ctx, 0x08B09A04u, {0x08CF6648u});
    if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAC378u});
    const u32 name = call_indirect(rt, ctx, slot_of(rt, holder, 0x3Cu), {holder});
    if (call_set(rt, ctx, 0x08B2F8A4u, {engine, name, frame.at(0x30u)}) == 0u) return;
    const u32 builder = frame.at(0x28u);
    (void)call_set(rt, ctx, 0x08A6BA44u, {builder});
    // "address" + the word at sp+0x30
    {
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC7ECu});
        const u32 temporary = frame.at(0x24u);
        (void)call_set(rt, ctx, 0x08A85B1Cu, {temporary, word(rt, frame.at(0x30u))});
        if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    const u32 nickname = word(rt, frame.at(0x34u));
    if (nickname != 0u) {
        // "nickname" + the pointer converted into the 16-element buffer at sp+0xD8
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC7F0u});
        const u32 temporary = frame.at(0x20u);
        (void)call_set(rt, ctx, 0x08A950D0u, {temporary, frame.at(0xD8u), nickname, 0x10u});
        if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    } else {
        // "nickname" + the constant holder 0x08CF6ED8
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC7F0u});
        const u32 temporary = frame.at(0x1Cu);
        (void)call_set(rt, ctx, 0x08A76AACu, {temporary, 0x08CF6ED8u});
        if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    // "index" + the pointer again
    {
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC7F8u});
        const u32 temporary = frame.at(0x18u);
        (void)call_set(rt, ctx, 0x08A85B1Cu, {temporary, nickname});
        if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    // the fourth part: 0x08B85EB8(sp+0x10, sp+0x48, sp+1) then a copy at sp+0x14
    {
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC800u});
        const u32 made = frame.at(0x10u), part = frame.at(0x14u);
        (void)call_set(rt, ctx, 0x08B85EB8u, {made, frame.at(0x48u), frame.at(1u)});
        (void)call_set(rt, ctx, 0x08A6D2D4u, {part, made});
        if (slot != part) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, part)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {part});
        release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0u));
    }
    // the 64-bit value at sp+0x38 through 0x08A5DEE8
    {
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC80Cu});
        const u32 temporary = frame.at(0xCu);
        (void)call_set(rt, ctx, 0x08A5DEE8u,
                       {temporary, 0u, word(rt, frame.at(0x38u)), word(rt, frame.at(0x3Cu))});
        if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    // the 64-bit value at sp+0xD0 through 0x08A83160
    {
        const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {builder, 0x08CAC820u});
        const u32 temporary = frame.at(8u);
        (void)call_set(rt, ctx, 0x08A83160u,
                       {temporary, 0u, word(rt, frame.at(0xD0u)), word(rt, frame.at(0xD4u))});
        if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    // the builder's text copied to sp+4, assigned to *out, destroyed
    const u32 copy = frame.at(4u);
    (void)call_set(rt, ctx, 0x08A76ABCu, {copy, builder});
    if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, copy)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {builder});
}

// --- the reply wait 0x08B477D4 -----------------------------------------------------------
//
// a0 = connection object, a1 / a2 / a3 = three words handed to the message builder (sp+0x5C,
// sp+0x58 and sp+0x60 of the local message), t0 = a peer word (a negative one returns 0 before
// anything happens), t1 = a mode byte. The function builds the message at sp+0x48, asks the object
// (0x08B464E0) whether something is pending for the peer, and then either sends (0x08C7AE48) or
// waits for the answer (0x08C7AE08, timeout 1000000). Returns 1 when the exchange went through and
// 0 otherwise. The 0x8041xxxx results are the network layer's error codes: 0x80410001 (not found)
// and a negative one other than 0x8041070C is a failure, 0x8041070C (timeout) takes the long path
// that copies 0x44 bytes of the peer's block back through the object's virtual slot 0x80.
// Every exit after the message has been built destroys it first (0x08B47ACC(sp+0x48), the shared tail
// at 0x08B47A6C); only the two checks before the build return without it.
u32 reply_exchange(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x5A0u);
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 peer = ctx.gpr[8];
    const u32 mode = ctx.gpr[9] & 0xFFu;
    if (rt.memory().load8(self + 0x8Cu) == 0u) return 0u;   // 0x08B47A7C: no message yet, nothing to destroy
    if (signed_of(peer) < 0) return 0u;
    u32 result;
    const u32 message = frame.at(0x48u);
    (void)call_set(rt, ctx, 0x08B47AB8u, {message});
    const GuestResult status = call_indirect(rt, ctx, slot_of(rt, self, 0x3Cu), {self}, {});
    put(rt, frame.at(0x50u), status.v0);
    put(rt, frame.at(0x54u), status.v1);
    put(rt, frame.at(0x5Cu), first);
    (void)call_set(rt, ctx, 0x08B47AE8u, {message, second, third});
    put(rt, frame.at(0u), 0u);
    if (call_set(rt, ctx, 0x08B464E0u, {self, peer}) != 0u) {
        (void)call_set(rt, ctx, 0x08B3FA98u, {frame.at(4u)});
        if (call_set(rt, ctx, 0x08B47708u, {self, peer, 0u, frame.at(4u)}) == 0u) {
            result = 0u;
        } else {
            const u32 object = call_set(rt, ctx, 0x08B3F8A0u, {frame.at(4u)});
            const u32 short_value = call_set(rt, ctx, 0x08B3FA54u, {frame.at(4u)});
            const u32 fourth = call_set(rt, ctx, 0x08B47BC0u, {message, 0u});
            const u32 fifth = call_set(rt, ctx, 0x08B47BB4u, {message});
            const u32 waited =
                call_set(rt, ctx, 0x08C7AE48u, {peer, object, short_value & 0xFFFFu, fourth, fifth, 0xF4240u, mode});
            if (signed_of(waited) < 0) {
                result = 0u;
            } else {
                put(rt, frame.at(0u), call_set(rt, ctx, 0x08B47BB4u, {message}));
                result = 1u;
            }
        }
    } else {
        put(rt, frame.at(0u), call_set(rt, ctx, 0x08B47BB4u, {message}));
        const u32 sent = call_set(rt, ctx, 0x08B47BC0u, {message, 0u});
        const u32 outcome = call_set(rt, ctx, 0x08C7AE08u, {peer, sent, frame.at(0u), 0xF4240u, mode});
        if (outcome == 0x80410001u) {
            result = 0u;
        } else if (signed_of(outcome) >= 0) {
            result = 1u;
        } else if (outcome != 0x8041070Cu) {
            result = 0u;
        } else {
            // 0x8041070C: the timeout path, the peer's 0x44-byte block copied back at sp+4
            (void)call_indirect(rt, ctx, slot_of(rt, self, 0x14u), {self});
            const u32 block = call_indirect(rt, ctx, slot_of(rt, self, 0x80u), {self, peer});
            if (block == 0u) {
                (void)call_indirect(rt, ctx, slot_of(rt, self, 0xA4u), {self, peer});
            } else {
                // two empty holder objects at sp+8 and sp+0x1E, then the zeros at sp+0x34..sp+0x47
                // (overwritten by the copy) and the 0x11 words of the peer's block at sp+4
                put(rt, frame.at(4u), 0u);
                (void)call_set(rt, ctx, 0x08B3FA98u, {frame.at(8u)});
                (void)call_set(rt, ctx, 0x08B3FA98u, {frame.at(0x1Eu)});
                (void)call_set(rt, ctx, 0x08B3F838u, {frame.at(8u)});
                (void)call_set(rt, ctx, 0x08B3F838u, {frame.at(0x1Eu)});
                rt.memory().store8(frame.at(0x34u), 0u);
                rt.memory().store8(frame.at(0x35u), 0u);
                rt.memory().store8(frame.at(0x36u), 0u);
                put(rt, frame.at(0x38u), 0u);
                put(rt, frame.at(0x3Cu), 0u);
                put(rt, frame.at(0x40u), 0u);
                put(rt, frame.at(0x44u), 0u);
                for (u32 index = 0u; index < 0x11u; ++index)
                    put(rt, frame.at(4u) + 4u * index, word(rt, block + 4u * index));
                (void)call_indirect(rt, ctx, slot_of(rt, self, 0xA4u), {self, peer});
                (void)call_indirect(rt, ctx, slot_of(rt, self, 0x94u), {self, frame.at(4u)});
            }
            (void)call_indirect(rt, ctx, slot_of(rt, self, 0x18u), {self});
            result = 0u;
        }
    }
    (void)call_set(rt, ctx, 0x08B47ACCu, {message});
    return result;
}

// --- the parse-token dispatcher 0x08B39148 ------------------------------------------------
//
// Every node is an intrusive counted object: the vtable at +0, the count at +4. `push_node` is the
// asm's store into the holder at `slot` (0x08B392BC..0x08B39388 and 0x08B39368): the old node's count
// is decremented (the decremented word is stored in the branch delay slot, before the conditional
// dispose call), the new node stored, and its count incremented.
void push_node(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 node) {
    const u32 old = word(rt, slot);
    if (old != 0u) {
        const u32 count = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, count);
        if (count == 0u) (void)call_set(rt, ctx, word(rt, word(rt, old) + 4u), {old});
    }
    put(rt, slot, node);
    put(rt, node + 4u, word(rt, node + 4u) + 1u);
}

// The allocator call 0x08B62344(size); zero means one byte there.
u32 allocate_node(Runtime &rt, AllegrexContext &ctx, u32 size) { return call_set(rt, ctx, 0x08B62344u, {size}); }

// A 0x0C-byte leaf whose only value is a word at +8 (case '$', the default token and '^').
u32 make_word_leaf(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 value) {
    const u32 node = allocate_node(rt, ctx, 0xCu);
    put(rt, node, vtable);
    put(rt, node + 8u, value);
    put(rt, node + 4u, 0u);
    return node;
}
// The same leaf with a halfword at +8 and a zero halfword at +0xA (the 0x08CD93B0 leaf).
u32 make_half_leaf(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 value) {
    const u32 node = allocate_node(rt, ctx, 0xCu);
    put(rt, node, vtable);
    rt.memory().store16(node + 8u, static_cast<std::uint16_t>(value));
    put(rt, node + 4u, 0u);
    rt.memory().store16(node + 0xAu, 0u);
    return node;
}

// The '.' node (0x18 bytes, vtable 0x08CDA938): a vector of 8-byte elements at +8 (begin / end / cap
// at +8 / +0xC / +0x10) which gets one zero element pushed into it, and a zero byte at +0x14.
void push_range_node(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self) {
    const u32 node = allocate_node(rt, ctx, 0x18u);
    put(rt, node + 4u, 0u);
    put(rt, node + 0xCu, 0u);
    put(rt, node + 0x10u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, node, 0x08CDA938u);
    rt.memory().store8(node + 0x14u, 0u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 begin = word(rt, node + 0xCu);
    if (begin == word(rt, node + 0x10u)) {
        (void)call_set(rt, ctx, 0x08C4F48Cu, {node + 8u, begin, frame.at(0u)});
    } else {
        if (begin != 0u) {
            put(rt, begin + 4u, 0u);
            put(rt, begin, 0u);
        }
        put(rt, node + 0xCu, begin + 8u);
    }
    push_node(rt, ctx, self + 0x10u, node);
}

void token_dispatch(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    s32 token = static_cast<s32>(call_set(rt, ctx, 0x08B38938u, {self}));
    u32 result = 0u;  // what v1 becomes on every path (v0 = v1 at the epilogue)
    switch (token) {
    case 0x24:  // '$': the token stream is at its end, else a value reference
        if (rt.memory().load8(word(rt, self + 8u)) == 0u)
            push_node(rt, ctx, self + 0x10u, make_half_leaf(rt, ctx, 0x08CD93B0u, 0xBu));
        else
            push_node(rt, ctx, self + 0x10u, make_word_leaf(rt, ctx, 0x08CD9388u, 0x24u));
        break;
    case 0x28: result = 2u; break;   // '('
    case 0x29: result = 3u; break;   // ')'
    case 0x2A: result = 6u; break;   // '*'
    case 0x2B: result = 7u; break;   // '+'
    case 0x2E:                       // '.': a range node
        push_range_node(rt, ctx, frame, self);
        break;
    case 0x3F: result = 8u; break;   // '?'
    case 0x5B:                       // '[': the sub-parser
        result = call_set(rt, ctx, 0x08B38E74u, {self});
        break;
    case 0x5C:                       // '\': the next token is taken and becomes the leaf's value
        token = static_cast<s32>(call_set(rt, ctx, 0x08B38938u, {self}));
        if (token == -1) {
            result = 0xDu;
            break;
        }
        push_node(rt, ctx, self + 0x10u, make_word_leaf(rt, ctx, 0x08CD9388u, static_cast<u32>(token)));
        break;
    case 0x5E:  // '^': at the end of the stream a 0x0A leaf, else a value reference
        if (word(rt, self + 8u) - 1u == word(rt, self + 4u))
            push_node(rt, ctx, self + 0x10u, make_half_leaf(rt, ctx, 0x08CD93B0u, 0xAu));
        else
            push_node(rt, ctx, self + 0x10u, make_word_leaf(rt, ctx, 0x08CD9388u, 0x5Eu));
        break;
    case 0x7B: result = 4u; break;   // '{'
    case 0x7C: result = 1u; break;   // '|'
    case 0x7D: result = 5u; break;   // '}'
    case -1:
        result = 0xDu;
        break;
    default:  // any other token: a value reference carrying the token
        push_node(rt, ctx, self + 0x10u, make_word_leaf(rt, ctx, 0x08CD9388u, static_cast<u32>(token)));
        break;
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

// --- the buffered reader 0x08AC48D0 ------------------------------------------------------
//
// a0 = a buffered stream (the iostream wrapper at +8, a 64-bit position at +0x120, the buffered
// window at +0x128: its 64-bit start and the 32-bit byte count at +0x130, the bytes at +0x134),
// a1 = destination, a2 = requested count. Returns the bytes delivered: the window is used while the
// position lies inside it, otherwise the stream is seeked to the 64-bit position rounded down to 64
// bytes (0 when the position is at or past the window's end with equal high words) and a chunk of
// (request rounded up to 1024 bytes, clamped to 0x2000, at least 0x400) bytes is read into it again.
u32 buffered_read(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    u32 destination = ctx.gpr[5];
    u32 size = ctx.gpr[6];
    u32 total = 0u;
    if (size == 0u) return 0u;
    for (;;) {
        u32 wrapped = 0u;
        u32 count = 0u;
        for (;;) {
            const u32 position_lo = word(rt, self + 0x120u);
            const u32 position_hi = word(rt, self + 0x124u);
            const u32 available = word(rt, self + 0x130u);
            const u32 base_lo = word(rt, self + 0x128u);
            const u32 base_hi = word(rt, self + 0x12Cu);
            const u32 end_lo = base_lo + available;
            const u32 end_hi = base_hi + (end_lo < base_lo ? 1u : 0u) + sign_fill(available);
            const u32 want_lo = position_lo + size;
            const u32 want_hi = position_hi + (want_lo < position_lo ? 1u : 0u);
            // inside the window: position >= start (the start's word pair <= the position's) and
            // position < end; the high words compare signed, the low ones unsigned.
            const bool after_start = signed_of(position_hi) > signed_of(base_hi) ||
                                     (position_hi == base_hi && position_lo >= base_lo);
            const bool before_end = signed_of(position_hi) < signed_of(end_hi) ||
                                    (position_hi == end_hi && position_lo < end_lo);
            if (after_start && before_end) {
                const bool window_ends_first = signed_of(end_hi) < signed_of(want_hi) ||
                                               (end_hi == want_hi && end_lo < want_lo);
                count = (window_ends_first ? end_lo : want_lo) - position_lo;
                break;
            }
            // not in the window: seek, then read a chunk into it. The position is rounded down to a
            // 64-byte boundary, except the at-or-past-the-end case with equal high words (0).
            u32 position = position_lo & ~63u;
            if (position_hi == end_hi && position_lo >= end_lo) position = 0u;
            const GuestResult sought = call_keep(rt, ctx, 0x08B0C5C0u, {self + 8u, 0u, position, 0u});
            if (sought.v0 != position) return 0xFFFFFFFFu;
            if (sought.v1 != 0u) return 0xFFFFFFFFu;
            const u32 request = (size + 0x3FFu) & ~0x3FFu;
            put(rt, frame.at(8u), request);
            put(rt, frame.at(4u), 0x2000u);
            put(rt, frame.at(0u), 0x400u);
            const u32 chosen = request < 0x2001u ? frame.at(8u) : frame.at(4u);
            u32 limit = word(rt, chosen);
            if (limit < 0x400u) limit = 0x400u;
            put(rt, frame.at(0xCu), self + 0x134u);
            put(rt, frame.at(0x10u), limit);
            const s32 got = signed_of(call_set(rt, ctx, 0x08B0C650u, {self + 8u, frame.at(0xCu), chosen, 0u}));
            if (got < 0) return static_cast<u32>(got);
            const u32 read = static_cast<u32>(got);
            const u32 read_hi = (position + read < position ? 1u : 0u) + arithmetic_shift(read, 31);
            if (signed_of(read) < signed_of(limit)) wrapped = 1u;
            put(rt, self + 0x128u, position);
            put(rt, self + 0x12Cu, 0u);
            put(rt, self + 0x130u, read);
            const u32 now_hi = word(rt, self + 0x124u);
            if (signed_of(now_hi) < signed_of(read_hi)) continue;
            if (now_hi != read_hi) return total;
            if (word(rt, self + 0x120u) < position + read) continue;
            return total;
        }
        // the window covers [position, position + count): copy from the window's byte area
        (void)call_set(rt, ctx, 0x08B79A88u,
                       {destination, self + 0x134u + (word(rt, self + 0x120u) - word(rt, self + 0x128u)), count});
        const u32 before_lo = word(rt, self + 0x120u);
        const u32 before_hi = word(rt, self + 0x124u);
        const u32 after_lo = before_lo + count;
        const u32 after_hi = before_hi + (after_lo < before_lo ? 1u : 0u) + arithmetic_shift(count, 31);
        total += count;
        destination += count;
        put(rt, self + 0x120u, after_lo);
        put(rt, self + 0x124u, after_hi);
        size -= count;
        if (wrapped != 0u) return total;
        if (size == 0u) return total;
    }
}

} // namespace
} // namespace new_batch_main_227
} // namespace gt::game

#define MAIN227(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_227::name, gt::ReturnKind::kind)

// ===== merged from draft batch 228 (mergedrafts.sh) =====
// New batch 228 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `.venv/bin/python -m tools.disasm` as structured C. This is a draft batch, not yet verified by the
// differential gate: the shapes the synthetic cases need are in /tmp/claude-1000/shapes_main228.txt.
//
// Cross-check before the gate: each of the four bodies below was also transcribed into a small MIPS interpreter that
// runs the function's own instructions with stub callees, and both ran on 120-1500 random inputs each (088FE6BC 1500,
// 089966DC 1500, 08B12D50 200 per failure path + 8 CRC passes + 2 full-record passes, 088676F0 600) with 0 differences
// in the compared memory and v0. That proves the reading of the asm, not the C: the gate still has to prove the C.
// The four functions left out are named at the end of the namespace: 0x08886B00 (a 0x230-byte std::string command
// parser), 0x08AB6BA0 (the GetFileModifyTime Adhoc native: an inlined 4x4 copy, five smart-pointer temporaries and two
// virtual calls), 0x08B26EB8 (a weighted-tree builder with an in-place heap and bit-length walks) and 0x089C79F0 (a
// recursive smart-pointer container walk) — each left because a misread there is likelier than the gain.
//
// The delay slot of a `jal` / `jalr` runs before the call, a `beql` / `bnel` / `bc1fl` / `bc1tl` delay slot only when
// the branch is taken, and the delay slot of any other branch on both paths (every such slot is named below).
// `call` stores each result in v0, as the asm does; f0-f19 are not compared by the harness (only f0 of a Float
// return), so a float local stays a C++ local unless the asm leaves it in a register a caller reads.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_228 {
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

// The `ll` / `sc` reference-count decrement (one thread: a plain load and store). The old value is returned and
// v1/a0/v0 are left as the original's ll/sc sequence leaves them (the `addiu`, the `sc` flag).
u32 atomic_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x088FE6BC (a0 = object): the object's counted members are dropped and the lock at +0x10 is released in a tail call.
//
// The object at +0 is a structure with reference-counted member pairs at (0x28, 0x2C), (0x20, 0x24), (0x08, 0x0C),
// (0x34, 0x38) and (0x3C, 0x40): the first word is the member pointer, the second the counted block whose strong
// counter is at +4 and whose weak counter is at +8 (the vtable words at offsets 8 and 0xC run when a counter reaches
// zero, see the `assign_counted` family of hot_batch_90). Each pair is cleared: a non-null member is nulled, its
// counted block is nulled and the count is released; the last pair tests only the counted block. Then the bytes at
// +8, +9 and +0xC of the object are cleared, and the function ends as a tail call to 0x08B3457C(object + 0x10), the
// unlock; v0 is that call's result. The lock 0x08B344E0(object + 0x10) is taken first. Every pair reads the object's
// inner pointer from +0 again: the four virtual calls may change it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (atomic_decrement(rt, ctx, object + 4u) != 1u) return;
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    (void)call_indirect(rt, ctx, word(rt, vtable + 8u), {object});  // the asm's `lw v1, 0(s0)` reloads it too
    if (atomic_decrement(rt, ctx, object + 8u) != 1u) return;
    const u32 weak_vtable = word(rt, object);
    ctx.gpr[3] = weak_vtable;
    (void)call_indirect(rt, ctx, word(rt, weak_vtable + 0xCu), {object});
}

void reset_counted_pair(Runtime &rt, AllegrexContext &ctx, u32 object, u32 pointer_offset, u32 counter_offset,
                        bool test_pointer) {
    if (test_pointer && word(rt, object + pointer_offset) == 0u) return;
    put(rt, object + pointer_offset, 0u);
    // The `beqz`'s delay slot stores the zero on both paths: read the counter first, then clear it.
    const u32 counted = word(rt, object + counter_offset);
    put(rt, object + counter_offset, 0u);
    if (counted != 0u) release_counted(rt, ctx, counted);
}


// ---------------------------------------------------------------------------------------------------------------------
// 0x089966DC (self, other, outX, outY): two floats derived from `other`'s transform, written through outX/outY.
//
// `other` is a scene object: 0x08965CE0(other) is its word at +0x4C (an anchor), and 0x0896A35C / 0x08969B98 fill four
// floats from a transform (position at the quad's +0/+4, size at +8/+0xC). When the anchor is not self's +0x130 word
// the quad is taken relative to that anchor (the 0x10/0x14 quad is subtracted from the 0x20/0x24 one). Then
// 0x0896A35C(self->+0x130) fills the 0/4/8/C quad and 0x0896A35C(self, 0, 0, sp+0x38, sp+0x3C) the 0x38/0x3C pair.
//
// With the quad's lower value (0x38/0x3C) below its upper one (0x8/0xC) the output is an interpolation (bit 0 of the
// flags at +0x12C for X, bit 1 for Y):
//   bit set:   scale = the quad's +0x20 value plus the delta (+0 / +4); a negative sum is 0, a sum that reaches the
//              distance (lower - sp+0x28 / sp+0x2C) is skipped (X: outX is left untouched and the Y half runs; Y: the
//              function returns with outY untouched), otherwise 1; then (limit < scale * distance - level) keeps
//              limit (lower - upper) and the result is stored only when negative (0 otherwise);
//   bit clear: (distance * 0.5 - level) clamped up to the limit and stored only when negative.
// With the lower value not below the upper one the quad's fourth word (sp+0x30 / sp+0x34) is stored unchanged.
// v0 ends as the flags word masked with the bit of the half that ran (0x12C & 1, & 2), as the asm leaves it; the
// `other == 0` early return leaves v0 alone.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B12D50 (self, index): true when `index`'s bit is set in the second bitmap, after marking it in the first one and
// hashing the block it selects.
//
// The byte at +0x258 opens the check (zero returns 0 with the lock taken and released). The bit (index & 7) of the byte
// at (word +0x268)[index >> 3] is tested: when already set the answer is the same bit of the second bitmap
// (+0x26C) and nothing else runs. Otherwise the bit is set and the sector index (index >> 7) is compared with +0x238:
// a new one locks +0x1B8, stores it, and 0x08B11F30(self, (word +0x234) + (sector << 11), word +0x23C, 0x800) refills
// the record block. Then 0x08B11F8C(self, self + 0x12C, index << 16) opens a read; a negative answer runs
// 0x08B11E3C(self) (which clears both bitmaps) and ends with the bitmap answer. Otherwise 0x20 passes of
// 0x08B33D3C(handle, word +0x270, 0x800) fill the buffer and four CRC chains (one per table kept in the globals
// 0x08CB616C, 0x08CB6170, 0x08CB6174, 0x08CB6178) accumulate over the 64 KiB; a pass that does not return 0x800
// releases the handle, clears the bitmaps and ends with the bitmap answer. Then the handle is released and the 16-byte
// record at (word +0x23C) + ((index << 4) & 0x7FF) is compared with the four CRCs: equal marks the bit of the second
// bitmap. The answer is always the second bitmap's bit. Lock +0x1E0 is held throughout. v0 = 0 or 1.
u32 crc_block(Runtime &rt, u32 pointer, u32 length, u32 crc, u32 table) {
    for (u32 n = 0u; n != length; ++n) {
        const u32 index = rt.memory().load8(pointer + n) ^ (crc >> 24);
        crc = word(rt, table + index * 4u) ^ (crc << 8);
    }
    return crc;
}


// ---------------------------------------------------------------------------------------------------------------------
// 0x088676F0 (self, unused, list, counter, voices, skip): the per-item voice weights of a sound mixer update.
//
// `list` holds {begin, end} of 8-byte items (a float at +0 and a payload word at +4). The mixer state `base` is
// 0x08893788(self + 0x600): (word(self + 0x600)) + sign-extended byte 1 of that word * 0x26D0 + 0xFD8. For every item,
// with `remaining` = the item count minus the items already processed:
//   weight = (|item[0]| - 100) * -0.01 + 1, clamped to [0, 1]; * 0.4 when remaining >= 2; 0 when remaining >= 4;
// the object's voice float at self + 4 * payload + 0x4260 is moved 8 % toward the weight, then (*voices)++ and the new
// value read: not above 0 ends the item there. When it is above 0, the counter is below 6 and remaining < 5, the item
// starts a voice: 0x088DA588(word(self + 0x5AC), payload) gives a voice object (null ends the item) whose virtual slot
// 0x50 opens it, 0x08892F74(base, counter, its answer) stores it, virtual slot 0x54 and 0x08892FE4(base, counter, its
// answer) store its second half, and 0x088DCD28(word(self + 0x5AC), payload) finds a record that
// 0x088A3BD0(record, sp, sp + 0x40) fills: the floats at sp+0x18, +0x1C, +0x14 go to base + 0x2644/0x265C/0x2674 +
// 4 * counter and the counter grows; a missing record (or the skipped payload equal to it) zeroes those three slots
// instead. The stored weight and the payload word go to base + 0x22C4 / + 0x22F4 + 4 * counter. The caller reads no
// return value (v0 is path-dependent in the original, so the registration is Void).

// Left out of this batch (not drafted):
// 0x08886B00 (a0, a1, a2): a 0x230-byte frame command parser — splits a '%' / ':' delimited text into three std::string
//   temporaries and matches them against 0x08CA06C0 / 0x08CA06C8 / 0x08CA06D8 / 0x08CA0700 before two 0x08B945C4 copies
//   that start the 0x68 object from a 0x184 temporary and finish through 0x08885994.
// 0x08AB6BA0 (the Adhoc native GetFileModifyTime, config/symbol_addrs.txt): copies a 4x4 through an inlined loop, then
//   five smart-pointer temporaries with virtual slots 0xC, 0x50, 0x54 and five releases, and ends through 0x08B60804 /
//   0x08B8542C on the 0x08D74FD0 sentinel.
// 0x08B26EB8 (a0, a1, a2): builds a weighted tree over 16-byte nodes (link/length/weight fields) with an in-place
//   heap-up/heap-down walk and the bit-length loop of a canonical-code builder.
// 0x089C79F0 (self, flags, node, list): recursive (calls itself) container walk with three smart-pointer temporaries
//   per level.

} // namespace
} // namespace new_batch_main_228
} // namespace gt::game

#define NEW228(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_228::name, gt::ReturnKind::kind)

// ===== merged from draft batch 229 (mergedrafts.sh) =====
// Main-session batch 229: hand-written structured C from `tools.disasm`.
// Draft only — nothing here is gate-verified yet; the input shapes live in /tmp/claude-1000/shapes_main229.txt.
// 0x0886D5A0's body comes from the main-64 draft (new_batch_main_64.cpp, `destroy_with_subobject`); fixed here: the
// sub-object word is read before the four 0x0886B600() calls (as the asm loads it), and the no-sub-object path keeps
// the last call's v0 instead of 0 (the original returns on its own there).
//
// Delay slots: `beql`/`bnel` (and every `bc1tl`) NULLIFY their delay slot when the branch is not taken, so the
// instruction there belongs to the taken path only; a plain `beq`/`bne`/`beqz`/`bnez`/`bltz`/`bgtz`/`blez` always
// executes it. 0x08B5FB4C's error flags (ios eofbit 2 / failbit 4) and 0x08ACD920's `s4 += 0x140` both ride on that
// distinction. A `jal`'s delay slot runs before the callee, and v0 of a call that sets nothing is what the caller
// passed to the previous one (the calls below go through `call_keep`, which stores v0 / v1 / f0 like the original).
//
// Left out on purpose (both statically linked SDK code, AGENTS.md § Target — game code first):
//   0x089B14F0  libstdc++ internals: an iterator-range vector copy followed by a map/tree insert built on
//               operator new (0x08B62344) and the tree rebalancing helpers 0x08BF9104 / 0x08BF99BC.
//   0x08C67BD8  the printf core: `alloca` on the argument list (ins/`subu sp, sp, v0`), `va_arg` walks and the
//               format dispatch through 0x08C5B850 / 0x08C59E34 / 0x08C5F858.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_229 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee left, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}

[[nodiscard]] u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[nodiscard]] s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
[[nodiscard]] s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

inline float fbits(u32 bits) { return std::bit_cast<float>(bits); }
inline u32 bits_of(float value) { return std::bit_cast<u32>(value); }
// The Allegrex pair lock at 0x08B344E0 / unlock at 0x08B3457C several of these wrap their body in.
constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;

// `lw v0, slot(vtable); jalr v0` on `object`: v0 = the target at the callee's entry, then the callee's v0.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 function = word(rt, word(rt, object) + slot);
    return call_indirect(rt, ctx, function, arguments);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x0886D5A0 (a0 = this): the destructor of an object whose sub-object at +4 owns a 0x1F8-block and three shared
// pointer-style control blocks. Stores the vtable, calls 0x0886BF44(this, 0) and four times 0x0886B600(), and when the
// sub-object exists releases the three members at +0x1C..+0x24 through their virtual +0x2C, clears the three small
// lists at +0x1F4/+0x1DC/+0x1C4 (by their +8 word), then releases the blocks at +0x13C, +0x108, +0x100 and +0xF4,
// runs the member destructors at +0x88 / +0x60 / +0x3C and finally the base at +0 (vtable 0x08CBF758) through
// 0x08B1FD74, and hands the sub-object to 0x08B64654 as a tail call. v0 is that tail call's result, or — with no
// sub-object — the last 0x0886B600() result (the function then returns on its own).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 block) {
    // +4 counts the users (the last one runs virtual +8), +8 the weak users (the last one runs virtual +0xC). The
    // original decrements with an ll/sc pair; a single store leaves the same word.
    const u32 users = word(rt, block + 4u);
    put(rt, block + 4u, users - 1u);
    if (users != 1u) return;
    (void)virtual_call(rt, ctx, block, 8u, {block});
    const u32 weak = word(rt, block + 8u);
    put(rt, block + 8u, weak - 1u);
    if (weak != 1u) return;
    (void)virtual_call(rt, ctx, block, 0xCu, {block});
}

// v0 = the sub-object, or 0 when there is none (then v0 keeps the last 0x0886B600() result).
u32 destroy_subobject(Runtime &rt, AllegrexContext &ctx, u32 self) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBF748u);
    (void)call_keep(rt, ctx, 0x0886BF44u, {self, 0u});
    const u32 inner = word(rt, self + 4u);
    for (u32 round = 0u; round != 4u; ++round) (void)call_keep(rt, ctx, 0x0886B600u);
    if (inner == 0u) return 0u;
    for (u32 slot = 0u; slot != 3u; ++slot) {
        const u32 member = word(rt, inner + 0x1Cu + 4u * slot);
        if (member == 0u) continue;
        (void)virtual_call(rt, ctx, member, 0x2Cu, {member});
        put(rt, inner + 0x1Cu + 4u * slot, 0u);
    }
    const u32 part = inner + 0xF8u;
    (void)call_keep(rt, ctx, 0x08B95120u, {inner + 0x1F4u, word(rt, inner + 0x1F4u + 8u)});
    (void)call_keep(rt, ctx, 0x08B93D3Cu, {inner + 0x1DCu, word(rt, inner + 0x1DCu + 8u)});
    (void)call_keep(rt, ctx, 0x08B95080u, {inner + 0x1C4u, word(rt, inner + 0x1C4u + 8u)});
    const u32 first_block = word(rt, inner + 0x13Cu);
    put(rt, part, 0x08CC6850u);
    if (first_block != 0u) release_shared(rt, ctx, first_block);
    put(rt, part, 0x08CC6838u);
    (void)call_keep(rt, ctx, 0x08B28DC4u, {part + 0x18u});
    const u32 second_block = word(rt, part + 0x10u);
    if (second_block != 0u) release_shared(rt, ctx, second_block);
    const u32 third_block = word(rt, part + 8u);
    if (third_block != 0u) release_shared(rt, ctx, third_block);
    const u32 fourth_block = word(rt, inner + 0xF4u);
    if (fourth_block != 0u) release_shared(rt, ctx, fourth_block);
    (void)call_keep(rt, ctx, 0x0887D4ECu, {inner + 0x88u});
    (void)call_keep(rt, ctx, 0x0890AFC0u, {inner + 0x60u});
    put(rt, inner + 0x38u, 0x08CBFF08u);
    (void)call_keep(rt, ctx, 0x0887C8E8u, {inner + 0x3Cu});
    put(rt, inner + 0x38u, 0x08CD7118u);
    put(rt, inner, 0x08CBF758u);
    (void)call_keep(rt, ctx, 0x08B1FD74u, {inner});
    return inner;
}


// ---------------------------------------------------------------------------------------------------------------
// 0x08B6AF7C (x in $f12): the natural logarithm of a float — fdlibm's `__ieee754_logf` kernel, read word by word
// from the asm: +-0 answers -two25 / 0 (+-inf), a negative x answers (x - x) / 0 (the 0/0 NaN), anything with the
// exponent field above 0x7F7FFFFF answers x + x (inf or a NaN), a subnormal is scaled up by 2^25 (k -= 25).
// The mantissa then picks x or x/2 around 2^23 + 0x4AFB20 and the exponent k becomes dk; f near 0 (the mantissa
// within 15 of 2^23) takes the R = f*f*(0.5 - f/3) form, everything else s = f/(2 + f) with the Lg1..Lg7 polynomial
// at 0x08CB63C4..0x08CB63F4. The 0xFFCF5C30 / 0x35C288 pair built from the mantissa picks the hfsq form or the
// R form of the correction. Result in $f0 (bits compared), as after each `div.s` / mul.s (psp_mul).

// ---------------------------------------------------------------------------------------------------------------
// 0x088E1808 (a0 = race object): the per-frame pass over the race's cars that fills one 0x38-byte slot per car in the
// table at word(race + 0x77C) + 0x38*index, for the first car whose slot is still empty (its +0x20 word is -1).
// Skipped entirely when 0x088E4AA8(word(race+0x640)) answers 0 (no session); with the completed count
// (word(+0x660) - word(+0x65C)) >> 4 not below 0x088DAA8C(race), the flag byte +0x5B5 is raised (through
// 0x088DC784(race, 1) when it was clear) and 0x088D62FC(race + 4) runs. Per car: the session must exist, 0x088D9E58
// (race) must be non-zero, the car's +0xC word non-zero and its +4 word 1, and 0x088E85E8(car) must be non-zero;
// 0x088E4860(session, index) gives a 64-bit stamp that must be in (0, now = 0x088D9C70's v0:v1) to run the
// 0x088E47B4 / 0x088F8A84 / 0x088E7F14 / 0x088DD714 / 0x088E4804 group. Then a car whose +0x1C word is not 1 is
// skipped; 0x088E8394(car, frame) gates the rest, and the slot is filled when the car's +4 word is 0 and the word
// 0x088E8394 wrote equals its +0x1C word (otherwise 0x088D6ECC(race, index) runs for a +4 word of 1). The record
// keeps the car, word(race+0x118) and word(race+0x124) and the car's +0x1C, +0x24, +0x28, +0x2C words, its +0x19
// byte and the index (-1 in +0x10, +0x20, +0x30 and +0x34); v0 = that byte. Without a record, v0 = the last
// 0x088D9F80(race) count.

// ---------------------------------------------------------------------------------------------------------------
// 0x08ACD920 (a0 = owner, a1 = state block): a submission/poll loop. Under the lock at state+0x80: byte +0xD4 clear
// (else return with the unlock's result) and word +0xCC picks the path — 0 runs the 0x08C7ADD8 dispatch and its
// 0x08ACCD54 / 0x08B2440C / 0x08B24580 follow-up, 1 runs up to 16 attempts of the 0x08C7AD88 dispatch with a
// 0x140-byte record per attempt at sp+0xC (0x08B79A88 copies word(word(state+0xB8)+0x10) / +0x14 into it, 0x1388 ms
// apart), anything else sleeps 20 s. The two words at sp+0x200C / sp+0x2010 (0x2000 / 0x1400 and the +0xC4 counter)
// and sp+0 are written exactly as the asm writes them. A null dispatch answer retries (LOOP), 0x80618001 with the
// owner's byte +0x304 set sleeps 10 s and raises byte state+0xC9, without it 0x08ACD86C(owner, state) runs, and any
// other answer clears byte state+0xD4 and returns.

// ---------------------------------------------------------------------------------------------------------------
// 0x088BD288 (a0 = holder, a1 = params, a2 = geometry pair at +0x44/+0x48, a3 = density record at +4/+0x1A8,
// t0 = extra word, f12 = a, f13 = b): a speed factor.
// a <= b leaves $f0 untouched (the function's only early answer). Otherwise i = (s8)byte(holder+0x12) picks an entry of
// 0x0894268C(word(params), 0, i) (a table of floats at +8, 4 bytes each) and of its second answer (+0x16C per entry);
// word(params)+0x13CC * 0.5 / word(params)+0x328 feeds 0x089468C0(answer + 0x224) whose result scales it, then
// * word(params)+0x137C * word(params)+0x1350. With word(0x088DF13C(word(params+8), word(params+0xC)) + 0x54) zero the
// first two of the four 0x118-byte entries at word(params+4) (their +0xCC floats) average that value. A positive
// float(record+4) scales it (unless float(object+0x1360) < 55.5555 or the half at +0x13E0 is below 500), a positive
// float(record+0x1A8) applies 0x088BB4B8(i, record, extra) as (1 - x) + x*result with a 0.1 floor, and the final
// geometry term uses float(record+0x44)/+0x48 (the +0x48 one dropped when byte(holder+0x28) is 1), the object's
// +0x13AC and 0x08B49CC8(float(holder+0x1C)). Result in $f0; f20-f24 are locals here, never written back.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B5FB4C (a0 = stream, a1 = buffer, a2 = size, a3 = delimiter as a signed char): istream::getline. The sentry at
// 0x08C55FDC(&sentry, stream, 1) decides; without it the buffer is only terminated and the state flags are merged.
// With it the streambuf at word(stream + word(word(stream) - 0xC) + 0x78) is drained one char at a time (0x24 is the
// underflow slot, 0x28 the one-char advance) up to size-1 chars, copying runs of 2+ with 0x08B79998 (find the
// delimiter) and 0x08B79A88 (copy), until the delimiter (consumed, cleared flags), end of file (eofbit 2) or a full
// buffer without a delimiter (failbit 4). The count at stream+4 rises per stored char; 0 leaves failbit set too, and
// 0x08C54CFC(stream + word(word(stream)-0xC), word(...+0x14) | flags) merges the flags. v0 = the stream.

} // namespace
} // namespace new_batch_main_229
} // namespace gt::game

#define NEW_MAIN229(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_229::name, gt::ReturnKind::kind)

// ===== merged from draft batch 230 (mergedrafts.sh) =====
// Main-session batch 230 — DRAFT ONLY, unverified (the gate is run by the main session).
//
// Written from `tools.disasm`; 0x08B04D98 starts from the body in hot_batch_97.cpp (written there, never registered) and was
// re-read against the asm word by word. Registers: arguments come in a0-a3 / t0-t1, results leave in v0 ("void" below means
// the original leaves no meaningful v0), every delay slot of a call is executed BEFORE the call, the delay slot of a
// `beql`/`bnel`/`bc1tl` only when the branch is taken. Float ops keep the original's order (psp_mul instead of `*` so the
// compiler cannot contract them into an fma and inf*0 gives the PSP's NaN).
//
// Left out of this batch (read, not written — unsure enough that a draft would guess):
//  - 0x08B6A844 and 0x08B69EBC: hand-written IEEE assembly from the linked libm (bit-field `ins` juggling, NaN/inf arms,
//    float arguments in f12/f13 and a double in a0/a1). A C transcription would have to reproduce NaN sign and rounding
//    choices the asm makes instruction by instruction; guessing them is worse than leaving the function recompiled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_230 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose result lands in v0 (the asm's v0 after a `jal` that the code then reads).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with float arguments; v0 / v1 / f0 end where the callee left them.
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The compiler's virtual call: v1 = the vtable (object[0]), the callee = vtable[slot].
GuestResult vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), arguments, {});
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ---------------------------------------------------------------------------------------------------------------------------
// 0x0892AE14 (a0 = flag word, a1 = table of two words, a2 = parameter block, a3 = command, t0 = amount, t1 = flag byte):
// the jump-table dispatcher of the parameter block's commands. Each command either returns at once or ends in a tail call;
// the block is written at +2 / +7 / +0x14 (bytes), +0x2C (float) and +0x34 (word). Commands 9, 10, 14 and 15 share the
// gate `movz v1, v0, t1`: `amount != 0` when the caller's flag byte is set, else `!(amount < 0x4000)`.
// v0: the original leaves the dispatch's own scratch value (the table address plus the command's index), never read back —
// registered Void.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08B04D98(out, size, a, b): builds the 0x120-byte object o = 0x08B62344(0x120) and stores it in out[0]. The intrusive list
// heads (a halfword -1 at +2 of a node, the node's own address or a neighbour's at +8) and the counters are linked by hand,
// then the seven members are initialised: 0x08C4A6B0(o, n), 0x08C4A4AC(o + 0x2C, n), 0x08C4A3B8(o + 0xA8, k),
// 0x08C4A2C4(o + 0x38, 2), 0x08C4A8F8(o + 0x44, 0x20), 0x08C4A7CC(o + 0x60, 4k or 0x100) and 0x08C4A594(o + 0x7C, n), with
// n = a (0x40 when a is 0) and k = b (0x40 when b is 0, and then sp[0] = 0x100 instead of 4k). The tuning floats follow, then
// out[4] = the address of a function-local static (guard 0x08D77330: when its byte is 0 and 0x08B6441C(guard) answers non-zero
// the static is set to 0x08CD79B0 and 0x08B64494(guard) closes it). The work goes on in the tail call 0x08B039F8(out, size or
// 0x60, 0x10), so v0 is that callee's.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08959704 (a0 = emitter object, a1 = state block, a2 = source block, a3 = count): copies the source's 0x34 bytes into the
// state, then integrates it for min(count, 300 * table byte) steps in chunks of (steps + 25) / 50. Per chunk: the two velocity
// words at +8 / +0xC take a step along +0x14 / +0x18 scaled by the chunk's rate, the position at +0x10 advances by
// rate * (+0x1C), and unless the chunk index is past `segment` (6 * table byte, or the chunk count) the block is rotated by
// its own heading through two 0x08B498AC evaluations (a sine/cosine pair written to the frame) and its +0x1C spins by +0x28.
// A non-empty global counter at 0x08CF3550 fades the scale 0x08CF354C per chunk. The state's 0x08CDE1F4-table bytes are the
// particle budget (+2) and the segment count (+6). v0: scratch (the last table read), not read back — registered Void.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x088F1588 (a0 = result block, a1 = holder {word a, word b, word c}, a2 = key): the camera-style follower. Looks the key up
// twice on *(a1) (0x088DCD90 for the object, 0x088DF13C for the float at +0), copies that float to +0 and counts the object's
// elements that answer non-zero through vtable slots +0x8C (count) and +0x90 (per index). `alive` is set when every element
// answered and 0x088EF924(*(a1 + 0x18)) answers 0; the state byte at +0x3A moves 1 -> 2 / -1, 2 -> -1, -1 -> 1 / 0 and any
// other value to 1 when alive. Then +4 = the object's slot +0x3C's word +4 through 0x08B499B8, the heading is turned into
// +8 / +0xC (0x08B498AC writes the pair into the frame), the slot's result fills +0x10 / +0x14 / +0x18 (the last one the
// length 0x08B49D7C computes from the first two), 0x088A4630 runs, and the holder's second object's +0x14 / +0x18 slots give
// +0x20 and the +0x1C counter stepping. The early path (no object) hands over to 0x088F0FBC. v0: the original leaves the last
// call's result, no caller reads it — registered Void.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08A2EEDC (a0 = destination, a1 = argument of the work object, a2 = count, a3 = key source): builds the work object at
// sp+0x88 (0x08B09F98), fills the descriptor at sp+0x58 twice (the same fill: halfword +0x5A = 0, bytes +0x5D = 1, +0x5E = 1,
// +0x5F = 0, words +0x60 = +0x68 = +0x74 = 0x4000, +0x64 = 0x100000, +0x6C = +0x70 = 0xC000, +0x78 = +0x7C = 0, +0x80 = -1,
// +0x84 = 0) with 0x08B09264 in between, and runs the key source through 0x08A6BA34 into the string at sp+4. Five keys of the
// table 0x08CAC5B4 / 0x08CAC780 / 0x08CAC788 / 0x08CAC794 are looked up (0x08A6BE64 finds, 0x08A6BBE8 loads the element, a
// null element reports 0x08CAC378), and the element's virtual slot 0x30 / 0x3C answer fills the descriptor's +0x84, +0x5E,
// +0x80 and +0x78. Then 0x08B0A52C(*(0x08CF6648), sp+8) and 0x08A97A6C(sp, answer) make a holder, which is assigned to the
// destination unless it is the frame itself; both temporaries and the work object are released. v0: the last release's,
// never read back — registered Void.
} // namespace
} // namespace new_batch_main_230
} // namespace gt::game

#define NEW230(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_230::name, gt::ReturnKind::kind)
