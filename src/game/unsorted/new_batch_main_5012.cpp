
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
// ---- 0x08C5355C: solves a 2x2 linear system ----
// a0 = the matrix in column-major order (m00, m10, m01, m11), a1 = the two-float answer, a2 = b (two floats). The
// matrix and b are copied into the frame. Row 0 is swapped with row 1 (in the matrix and in b) when |m00| < |m10|; the
// pivot's magnitude is what the two zero checks compare, and 0x08B4D1BC then leaves row 1 = row 1 + factor * row 0
// and b[1] += factor * b[0] with factor = -m10/m00 (the caller adds b's part itself). A zero pivot answers 0.
// Otherwise the back substitution writes b[1]/m11 and then (b[0] - x1*m01)/m00 to a1 and v0 = 1.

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

} // namespace
} // namespace new_batch_main_222
} // namespace gt::game

#define MAIN222(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_222::name, gt::ReturnKind::kind)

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
//    block with unaligned swl/swr stores at sp+0..sp+0xB for the import platform::net_adhoc_matching_send_data; the header layout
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
// ---------------------------------------------------------------------------------------------------
// 0x088EC7D8 (a0 = object, a1 = a {text, length, .., byte +9, word +0x1C} record, a2 / a3 = two output
// words): the object's +0x538 holder runs its virtual 0xD4; when the record has a text and a length a
// block is built on the stack (`length` bytes of the text through gt_libc_memcpy and, behind them, the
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
// vector is assigned from the tree's owner and erased (assign_word_vector, erase_render_page_word_range). lower_bound(tree,
// &key) (find_event_tree_lower_bound) either finds a node whose key at +0x10 is not above the key, or a hint_insert
// (hint_insert_first_tree_family) with the key and a zero second word makes one. The node's +0x14 receives a 12-byte
// object (operator_new) whose words are 0x08CCEAC8, 0x08BF8A30 and 0; then the object's +0x14 member is
// told about the tree through 0x0897876C and the guard at frame +0x1C takes the vtable 0x08CCEAB8.
// Every pointer of the temporary vector whose object does not carry 0x200 in its +0x138 flags is pushed
// back into a2 (the inline push_back, insert_word_into_pointer_vector when the vector is full) and, under the lock again,
// a2 is assigned the temporary; the byte self+0x3C is set, 0x08B1C47C runs, the vector is emptied
// (func_08BF8B48 then free_memory) and the guard is released (0x089FD82C). v0 is the last call's.

// 0x08A473D0 (a0 = the string to build, a1 = the source string): when the word at 0x08D69524 is below
// 10 and its bit in 0x3D8 is set, the source is copied through a COW string that turned every '.' (0x2E)
// into a ',' (0x2C) (push_back inline, the growth through reserve_byte_string_capacity), that copy is rebuilt from its
// bytes (String_from_text) and assigned (String_assign); otherwise the source is assigned directly. The
// result is constructed at a0 from the string's bytes (String_from_text) and a0 is answered. Each temporary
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
// 0x08B472AC (a0 = object with a list at +0x2C): the list's count (count_linked_list_nodes_unlocked) sizes two arrays on
// the stack: one 0x0C-byte record per entry, and one vtable word per entry. Walking the list from
// +0x30, an entry whose vtable's byte at +0x30 is set gives a record {vtable[0], 0xB0E, 0} and its
// vtable in the word array, until the count is reached or the list ends. That call descriptor list goes
// to func_08C7AE18(records, count, 0, 1); a null answer, or a negative one other than 0x80410717, ends
// the function. Otherwise each record again walks its entry: a state word at +8 with 0x100 / 0x200 /
// 0x800, or 2 / 4 / 8, selects the object (the word array entry) for the object's 0x94 and then 0xA4
// virtual with the object's vtable word as the second argument; in the 2 / 4 / 8 arm a byte at +0x31
// sends it to accept_connection instead, and a byte at +0x32 picks receive_datagram over receive_stream_messages after
// has_nonzero_key / has_matching_entry marked it (the marked arm's 0x94 virtual carries 1 in a2). v0 is the
// queue's answer, 0 when the list is empty, or the last virtual call's.

// 0x088B0818 (a0 = object with a tree at +8 under the lock +0x20, a1 = a key string, a2 = a pair
// {object, control block}): under the lock, a null pair does nothing. The key is copy-constructed at
// frame +4 (String_construct_characters) and looked up (find_string_lower_bound); the end marker is self+0xC. At a node the
// key's cell is compared with the node's key cell (+0x10) through gt_libc_memcmp over the shorter
// length, a non-zero answer used as is and otherwise the length difference: below zero inserts.
// copy_construct_string copy-constructs the pair at frame +0x10, insert_key_with_hint inserts it with the found node
// as the hint and the temporary's control block (frame +0x18) and key cell (frame +0x10) are
// released. Then the node's +0x14 takes the object (it and the passed control block get a reference
// each), the control block it held at +0x18 is released and replaced, and the passed control block's
// extra reference is released. The key temporary (frame +4) goes and the lock is released; v0 is the
// unlock's.

// ---------------------------------------------------------------------------------------------------
// 0x089DEBD4 (a0 = object, a1 = a holder whose word is an object with a count): the object's +0x140
// word, xor 0x80 and shifted right 7, picks one of its 12-byte vectors at +0xE0 + 0xC * bit + 0xC
// (begin, end, capacity). The holder's object answers its count through the 0x7C virtual (a null one is
// reported by gt_core_null_object_check first): with a count the vector is resized to it (erase_float_pairs when it
// already holds more, otherwise fill_insert_float_pairs), and for every index two floats are fetched: the object's
// 0x84 virtual fills a temporary (index), that temporary's 0x84 (0) fills another, whose 0x54 virtual
// answers the float stored at the entry's +0 (gt_core_holder_destroy releases it); then the first temporary's
// 0x84 (1) and 0x54 give the float at the entry's +4. Both temporaries are released each round. v0 is
// the holder when the loop ends. A zero count instead empties the vector (its three words swapped with
// a zero vector on the frame, func_08BF0BF0) and frees its storage (gt_libc_free).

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

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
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
// --- a vector of 32-byte elements: insert `count` copies of a value at a position ---
//
// a0 = the vector {begin, finish, end of storage}, a1 = the position, a2 = the count, a3 = the value.
// With room left past the finish, the elements after the position move up and the new range is filled; otherwise a
// new block is allocated (max(size, count) more elements), the head, the fill and the tail are built into it and
// the old block is destroyed and freed.

// --- a 4x4 linear solve with partial pivoting ---
//
// a0 = the matrix (its 4x4 floats copied into the frame), a1 = the four floats the solution is written to, a2 =
// the four right-hand values. The frame holds four columns of four floats 0x10 bytes apart (column c, row r at
// 0x10 + 0x10c + 4r) and the right-hand side at sp; the pivot search swaps rows in every column, the elimination
// factors the rows below the pivot, and the back substitution divides by the diagonal. v0 = 1 when it solved, 0 at
// a zero pivot.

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
// (else return with the unlock's result) and word +0xCC picks the path — 0 runs the platform::mpeg_get_atrac_au dispatch and its
// 0x08ACCD54 / 0x08B2440C / 0x08B24580 follow-up, 1 runs up to 16 attempts of the platform::mpeg_get_pcm_au dispatch with a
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
