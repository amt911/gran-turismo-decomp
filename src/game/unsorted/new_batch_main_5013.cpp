
// ===== merged from draft batch 231 (mergedrafts.sh) =====
// New batch (main-session batch 231): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Draft only — not through the differential gate yet. No names: none has evidence.
// Not drafted here (seen, left alone): 0x08882030 (its pivot loop walks 18 words from sp while only the first seven
// are written, so it reads its own saved registers and the caller's frame — the frame has to be modelled word for word
// before the gate can compare it) and 0x08B30A6C (it hands 0x08B308FC and 0x08B30660 an $a1 that only the preceding
// 0x08B2F774 call's leftover can supply, and both callees read $a1 before writing it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_231 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose answer is a two-word struct in $v0/$v1 (`lw a1, 0(v1)` and friends read the second word).
struct Pair {
    u32 v0;
    u32 v1;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}

// s0-s7, fp and f20-f31 are callee-saved: the original keeps values in them and gives the caller's back on every exit.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) gpr_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12u; ++i) fpr_[i] = ctx.fpr[20u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12u; ++i) ctx_.fpr[20u + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// 0x088C58F0 (a0 = object, a1/a2/a3 = three float outputs, t0/t1/t2 = three word outputs, $f12-$f15 = x/y/z/w, plus
// the two words at the caller's stack top): asks the object's virtual at +8 whether the point is inside, then resolves
// the four corner offsets through 0x088C5834 and writes the chosen distances out. v0 = 1 when the point was hit, else 0.

// 0x08A511E0 (a0 = object, a1 = a name/handle argument): fills the object from a 0xA8-byte descriptor the file helpers
// read into its frame, allocates the two strips and the two line tables, then starts the worker thread at 0x08A5176C.
// Every failure path logs 0x08CF6D34 and returns.

// 0x08A7A0D8 (a0 = map holder whose tree header sits at +0x10, a1 = key pointer, a2 = value holder pointer): the map's
// insert: an existing key gets the value assigned (a null value erases the node and frees it); when the value's object
// answers its +0x28 virtual the value goes through its +0x64 instead; a missing key gets a node built from the key and
// inserted at the lower bound, creating the tree header when the map is empty. When the map empties, the header is
// destroyed and the tree pointer cleared.

// 0x08B036F8 (a0 = object with a candidate count in bits 25-29 of +0x1FC and a byte-pair array at +0x1C0, a1 = a target
// object, a2/a3 = two position sources, t0 = a float distance output, t1 = a vector output, t2 = a float output): walks
// the object's byte pairs, measures each candidate's distance and keeps the nearest one. v0 = the chosen pair's index,
// or -1 when no candidate was closer than zero.

// 0x08C53264 (a0 = a 3x3 matrix in nine words, a1 = the three-float answer, a2 = the three-float right-hand side):
// solves the system on a frame copy — pivots by swapping the matrix's columns and the vector's entries (the pivot is the
// largest magnitude found in the step's column), eliminates below it with 0x08B4D650, then substitutes back into the
// answer. v0 = 1 when it solved, 0 when a pivot was exactly zero.
} // namespace
} // namespace new_batch_main_231
} // namespace gt::game

#define NEW231(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_231::name, gt::ReturnKind::kind)

// ===== merged from draft batch 232 (mergedrafts.sh) =====
// New batch (main-session batch 232): functions written by hand from `tools/disasm` as structured C.
// Draft only — not through the differential gate yet. No names: none has evidence.
//
// Two of the functions (0x0886473C, 0x08A79DD4) start from the drafts of new_batch_main_26.cpp and are
// re-read against the asm here; the rest are new. All seven are refcounted-container or table-walk
// shapes: the intrusive holder helper (retain word +4, shared count +8, virtuals +8 / +0xC) recurs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_232 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: several shapes here read the callee's v1
// (the high word of a 64-bit result) after the call.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// s0-s7 are callee-saved: the original keeps values in them and restores the caller's on every exit.
struct SavedCallee {
    AllegrexContext &ctx;
    std::array<u32, 8> saved;
    explicit SavedCallee(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCallee() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedCallee(const SavedCallee &) = delete;
    SavedCallee &operator=(const SavedCallee &) = delete;
};

// 0x0886473C (a0 = the owner object): destroys the range container at +0x4490 / +0x44A0. The three words
// at +0x44A0 are moved into a stack temporary and cleared, the range is destroyed (0x08B8FE44) and its
// first holder released, 0x08B90024 clears what is left; the temporary's words +0x1C / +0x20 / +0x24 /
// +0x28 go to +0x44AC / +0x44B0 (holder) / +0x44B4 / +0x44B8 (holder). Then the two temporary holders
// are released, the range is destroyed a second time and the sub-object at +0x4490 is destroyed.

// 0x08A79DD4 (a0 = map holder with its tree at +0x10, a1 = the value holder, a2 = the key, a3 = a pointer
// to the object the key maps to): an existing key copies the node's object into the holder — through the
// object's virtual at +0x60 when its +0x28 check answers, else by a plain holder assignment — and resets
// the holder to empty otherwise; a missing key inserts the value the object supplies at +0xCC / +0x60 once
// the holder is empty. Only an empty holder (word 0) reaches the insert. v0 = word(holder) until then.

// 0x08A2FB84 (a0 = the output holder, a1 = unused, a2 = the argument count, a3 = a four-pointer record):
// with fewer than two arguments it answers 1. The record's first object's slot 0x50 gives the pair
// (v0, v1) the manager call takes as a2 / a3, its +8 object's slot 0x3C gives t2 (with three arguments)
// and its +0xC object's slot 0x30 gives t3 (with four, else 1). The record's +4 object is looked up twice
// (0x08A443E0, then 0x08A6BF34) and 0x08A76F20 decides between them:
//   - hit on the first: 0x08A449B8 fills a temporary from the record at +4; the manager 0x08B30660 runs
//     (t1 = its word +0x18, t0 = its word +0x14, two zero stack arguments), its result goes through
//     0x08A97A6C into a second temporary that is assigned to the output holder, and both temporaries are
//     released;
//   - hit on the second: the object's virtual at +0xC fills the temporary, the manager runs (t0 = the
//     temporary's word, t1 = word(t0 - 0xC)), the result is assigned as above, and the temporary's pointer
//     is released through the intrusive header at -0xC / -4 (0x08B60804, then 0x08B8542C at its frame+0x10);
//   - neither: 0x08A97A6C's empty value is assigned and released.

// 0x08B43B3C (a0 = the owner object, a2 / a3 = the low / high word of a 64-bit key): walks the bucket
// table at +0x454 (+0x400: one flag byte per bucket, +0x480: the bucket count) for the first bucket whose
// flag byte is set, then the singly linked list hanging off that bucket (next at +8, item at +0). An item
// counts when 0x08B3E6E8 accepts it, its word +0x10 is set and the distance between the key and the item's
// 64-bit pair at +0x20 / +0x24 (absolute value, unsigned) is at least that word; the object's virtual at
// +0x90 must then answer the item's signed half at +0x16. The item stores the key at +0x20 / +0x24 and, when
// 0x08B3E6BC accepts it, 0x08B3E65C runs, the key goes to +0x18 / +0x1C and a request record is built at sp
// (word +0x14 = 0x4E29, +0x8 / +0xC = the first call's v0 / v1, then 0x08B47AD4 with word(item+0xC)+0x18 and
// 0x08B47B40); 0x08B79A88 fills the record's +0x18 from the item's +0x58. With the item's bytes +0x14 and
// +0x15 both clear the object's list at +0x8DC is walked (0x08B42618 per entry whose half differs from the
// object's virtual +0x90 and whose byte +5 is set); otherwise 0x08B42A90 takes the request with the half at
// sp+0. Both end with 0x08B47ACC(sp).

// 0x088AECC8 (a0 = the vehicle state): one steering/attitude step, all floats. The frame builds a point
// pair at sp (0x08B67C24 with the float at +0x14 gives sp+0 / sp+4), a zero point at sp+0x28 from the
// object selected by the index at +0x3DC (records of 0x28 bytes from +0x280, the object at +0x28 of the
// record holds two floats pitted against the object's +0x8 / +0xC), 0x08B4AD90 builds the pair at sp+0x18
// from sp+0x48 and the record's +0x14; the heading pair at sp+0x20 is the +0x3C / +0x40 pair plus that
// pair scaled by the float at +0x48. 0x088AD680 and 0x088ACA78 integrate (sp+0x10 / sp+0x20 / sp+0x30), the
// cross product of sp+0x28 with sp+0x10 over +0x430 updates the float at +0x48, the merged pair at sp+0x8
// is scaled by 1/+0x42C and added into the +0x3C pair, and the heading at +0x44 grows by (sp+0x38)/+0x42C.
// The +0x44 clamp only fires for an unordered / negative value; when the heading is positive and the +0x3C
// pair is longer than 5.0 the heading is negated. With the word at +0x3FC set, +0x400..+0x418 are filled
// (0x089552E8's +0xC float times 0.3 into +0x404) and +0x43F is set. v0 is not a result: $f0 = sqrt of the
// squared length of sp+0x10.

} // namespace
} // namespace new_batch_main_232
} // namespace gt::game

#define NEW232(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_232::name, gt::ReturnKind::kind)

// ===== merged from draft batch 233 (mergedrafts.sh) =====
// New batch main-233 (main session draft, unverified): functions the gate could not reach with useful inputs.
// Written by hand from `tools.disasm` as structured C; every call is a guest call, and v0 is what the asm leaves in it
// on every exit. Skipped, with the reason:
//   0x08B5F7EC, 0x08B5FE68: streambuf scan loops (an underflow at three places in the middle of the loop, the state
//     machine entered from four different points) — not written as structured C without the risk of a silent branch
//     difference the gate would only find once a route reaches them.
//   0x08BB404C: allocator plus red-black-tree insert (bnel chains, rotations) — unclear.
//   0x08A8CE2C: STL container assign/splice with iterator proxies and shared-null sentinels — unclear.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_233 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// 0x08B38160 (a0 = walker, a1 = node, a2 = value, a3 = extra): dispatches on the halfword at +8 of the object the
// node's +4 points to (a jump table of six cases, everything else returns 0) and walks the node's +0x14 / +0x1C
// children through 0x08B380C4, which stores an indexed entry built from the temporary pairs at sp+0 / sp+8.

// 0x08A1D07C (a0 = object, a1 = mode, a2 = source words, a3 = record, t0 = value): constructs the base at a0+8, copies
// six blocks out of the source struct and fills the record words into the object. Mode 8 registers the two stack
// temporaries (sp+0x14 / sp+0x44 / sp+0x28) in the object at a0+0x5D0..+0x5D8 instead of copying into it and then
// measures the run, storing the size at a0+0x608; every other mode just runs the iteration.

// 0x08A1E0BC (a0 = object, a1 = output, a2 = source, a3 = mode, t0 = list): builds a formatted string out of the list's
// two entries and, in mode 3, out of the 20-byte records of the collection at list+8, then hands it to 0x08A1D398.
// The short path (mode < 2) passes no record array and no output struct at all.

} // namespace
} // namespace new_batch_main_233
} // namespace gt::game

#define NEW233(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_233::name, gt::ReturnKind::kind)

// ===== merged from draft batch 235 (mergedrafts.sh) =====
// New batch main 235 (main session): functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools.disasm` as structured C; a draft batch, not verified by the differential gate yet.
//
// Drafted: 0x0897C134, 0x08B19A8C, 0x08BF5120, 0x08839A44 (config/symbol_addrs.txt: MRaceSpec::getShuffleParams),
// 0x0887B40C, 0x088679D4. Skipped: 0x08A91AEC — a smart-pointer container walk (a std::map-like tree of intrusive
// reference-counted nodes, a virtual dispatch on the node's key, an insert through 0x08A9032C and a control-block
// release with a custom deleter at -0xC/-0x4 of the pointer); the argument registers of several calls there are set
// only by an earlier callee's leftovers and the destructor sequence's lifetime rules could not be pinned down by hand.
//
// The input shapes the synthetic generator needs are in /tmp/claude-1000/shapes_main235.txt (as requested for this
// batch); `config/synth_shapes.txt` takes one struct per address, so the exact register values some of these need
// (0x08B19A8C's a0 = 1 / a1 = 0xFFFF) are recorded there as corpus recipes instead.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_235 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// --- calls -------------------------------------------------------------------------------------------------------------------
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call that leaves v0/v1/f0 as the callee left them (several of these read the callee's v1 next).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result;
}
// --- 0x088679D4 --------------------------------------------------------------------------------------------------------------
// (self = a0, point = a1 a float[3], text = a2, out = a3, f12 = f29, f13 = f24, f14 = f26): transforms the point through
// self's two matrices at +0x4390 / +0x4290, sets the graphics state block (0x08CF68E8) up for a text run and walks the
// text, one byte per glyph, until the accumulated width passes 10.7; the four bytes -0x1E/-0x80/-0xA6/0 go where the run
// overflowed and the run is handed to 0x08A4DB50(self's state, the transformed point, f12 = the width).

// --- 0x08BF5120 -------------------------------------------------------------------------------------------------------------
// (vector = a0 {begin +0, end +4, capacity +8}, position = a1, value = a2): the compiler's `vector<40-byte
// element>::insert(position, value)`. A copy of the last element is appended at the end slot, the elements from the
// position up are shifted one slot up (the last 8 bytes of each in a second copy), and the element built from `value` in
// the frame (vtable 0x08CCE6E0, its +4/+8 words and its seven floats) goes to the position; the frame temporary is then
// handed to 0x089D6684. With end == capacity the storage doubles (0x08A5BC20), 0x08BE6BD4 copies the two ranges around
// the new element, 0x08BE593C destroys the old ones and 0x08A5BC54 frees the old block.

// --- 0x0887B40C -------------------------------------------------------------------------------------------------------------
// (self = a0, first = a1, second = a2): builds a two-position element from self (0x089626C8's v0/v1 minus first /
// second) through 0x08962AC0, appends it to the 16-byte-element vector built at sp+0x3C (0x08B904D8(…, 1); a full
// vector goes through 0x08B8F81C with a1 = end) with both shared members' use counts raised, destroys the temporary,
// builds the second element and moves it into the frame element at sp+0x48 with 0x08B8F81C-free reference counting
// (up on the new block, 0x08B8ED98-style release with the virtual slots 8/0xC on the old), then hands the vector to
// self+0x10 (0x08B9A958), destroys the frame element and releases the vector (0x08B8FE44, 0x08B35254).

} // namespace
} // namespace new_batch_main_235
} // namespace gt::game

#define NEWMAIN235(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_235::name, gt::ReturnKind::kind)

// ===== merged from draft batch 236 (mergedrafts.sh) =====
// New batch main-236 (main-session draft, unverified): functions the gate could not reach with useful inputs, written by
// hand from `tools.disasm` as structured C. Their synthetic input shapes are the batch's shapes file (to be merged into
// config/synth_shapes.txt): a0 is an object for update_tilt_from_wheel_gaps, a normal soft-double record for add_unpacked_doubles, an empty
// vector for the two fill-inserts and the stream object for compress_next_chunk.
// `tools.frame_audit`: 0 wrong. `tools.literal_check`: 0 missing with three --allow entries (0x0FFFFFFF of add_unpacked_doubles
// and 0x38E38E39 / 0xB6DB6DB7 of the two fill-inserts are built by a `lui` / `ori` pair whose destination register
// differs, so the tool does not resolve them). `tools.sp_loads`: none. `tools.arg_reads`: one, update_adler32's `t1`, which
// the callee itself sets to 0xFFF0 in the branch delay slot before it first reads it.
// Skipped, with the reason:
//   0x089EB244: a container refresh that builds four shared-handle temporaries on the frame (constructors 08A76AA0 /
//     08A76AAC, release 08A5B9EC / 08A5BAD8, list insert 08A85B1C) and asks a1 through three counters before it publishes
//     them. Every block depends on the state left by the previous one, and a wrong temporary's release changes a heap
//     object the cases never compare — not written without a route that reaches it.
//   0x088C9C08: the sprite-batch builder (the sibling of draw_end_faded_strip, hot_batch_319) — read and understood, but its two
//     nested record loops (self[0x28] blocks x 2 passes x 20 records) cost 20 guest calls per record, so a synthetic case
//     would take minutes; left for a route that reaches it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_236 {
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
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08C4C0A0 (a0 = vector, a1 = position, a2 = count, a3 = value): the same fill-insert for 112-byte elements
// (0xB6DB6DB7 after an arithmetic >> 4, so element = 0x70). Detailed shape as fill_insert_records_2: room path (the value to the
// frame temporary at +0xC, copy_112_byte_records constructing the last `count` elements past the end, the backwards element copy,
// fill_112_byte_record_range filling) or the tail path (fill_112_byte_records, copy_112_byte_records_2, fill_112_byte_record_range), and the full path
// (gt_libc_malloc allocation with throw_length_error(0x08CB4AFC) beyond 0x2492492, copy_112_byte_records_3 prefix and tail,
// fill_112_byte_records_2 copies, func_08C498B4 destruction, gt_libc_free free). v0 = block + bytes on the full path, the last
// call's answer otherwise, and the caller's own v0 when count is 0.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08B70F70 (a0 = lhs, a1 = rhs, a2 = out): the soft-float double add over the library's records of 0x18 bytes
// {class, sign, exponent, -, mantissa low at +0x10, mantissa high at +0x14}, where class 0 and 1 are the NaNs, 2 zero,
// 3 normal and 4 infinity (unpack_double's unpacking). v0 is a pointer: the NaN operand itself for a class below 2, the
// infinity of either operand, the NaN record 0x08C966B0 when two infinities of different signs meet, the zero operand
// unless both are zero (then `out` with class 2 and the sign the two share), and `out` for two normals. There the
// exponents are compared: an absolute distance of 64 or more drops the smaller mantissa (the answer takes the larger
// exponent), otherwise the smaller mantissa is shifted right by the distance, keeping the bits it drops in bit 0 of the low
// word. Equal signs add the two 64-bit mantissas, different signs subtract the smaller from the larger (a.sign 1: rhs -
// lhs, else lhs - rhs) and negate a negative difference; the result is stored with its sign and the larger exponent, then
// normalized: class 3 goes to out[0], the mantissa is shifted left (exponent down) while the high word minus one (the
// borrow of the low word counted) is below 0x0FFFFFFF, and one right shift with the dropped bit kept runs when the high
// word is above 0x1FFFFFFF.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08B28768 (a0 = self): one read step of the platform's binary stream reader. self[0x98] is cleared and, with the
// pending flag self[0x56] set, the virtual self[0][8] runs and reset_match_table(self). Then self[0x30] = the mode table
// 0x08C93798[self[4]], s2 = self[0x88] (the buffer), end = s2 + self[0x8C], consumed = self[0x68], left = self[0x6C]. With
// the pending flag still set the state self[8] selects a record read into the buffer: 1 needs 0xA bytes (write_gzip_header
// with self[0xC]), 2 needs 2 (write_zlib_header), 3 needs 8 (write_tagged_trailer), each advancing the buffer; a short buffer runs the
// virtual self[0][0xC] and answers 0. The credit loop (self[0x60], clamped to 0xFFFF, against `left`) stores the progress
// in self[0x5C..0x7C], asks compress_or_store_block(self) and walks the buffer by each credit until `left` is used up, summing into
// self[0x70]; self[0x58] says whether a record was completed (self[0x57] and the credit test decide). A completed record
// then runs set_output_window(self, 0) and pad_to_byte_boundary(self), and the state 1 (gt_game_crc32) / 2 (update_adler32) answer is
// stored at self[0xA0] / self[0x9C] and written big-endian into the buffer when self[0x58] is set (8 and 4 bytes, the
// second block 4 bytes of self[0x70] / the first 4 are not). The virtual self[0][0xC] runs once more when a record was
// written, then self[0x98] = 1, self[0x94] = the bytes written since self[0x88] and v0 = 1; the failure paths answer 0.

} // namespace
} // namespace new_batch_main_236
} // namespace gt::game

#define NEW236(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_236::name, gt::ReturnKind::kind)

// ===== merged from draft batch 237 (mergedrafts.sh) =====
// Main-session batch 237: functions that no earlier batch wrote, read word by word from tools.disasm (branch targets and
// relocations resolved by the tool, every delay slot read as part of its branch's path). The differential gate is the
// judge; every body here is structured C with named locals and G[n] only at the call boundary.
//
// Static audits (run before the first gate, as docs/agents/decomp-workflow.md asks):
//  - frame_audit: 0 wrong (0x088871DC 0x60, 0x088C9F48 0x30, 0x08B5F7EC 0x50, 0x08B5FE68 0x30, 0x08B6A500 0x20).
//  - literal_check: 0 missing.
//  - sp_loads 0x088871DC: nine `lw s0, off(sp)` reload what a callee wrote into the frame (+0x14, +0xC, +4); each is
//    modelled with word(rt, frame.at(off)) and the release uses it.
//  - arg_reads: 0x08B58874 (five calls) reads a2/a3 only inside the blocks its a0 switch selects for other arguments
//    (08B58994, the 16-bit pair case); the paths taken here (0x6F, 0x70, 0x6A, 0x6D, 0x8002, 2) never reach it.
//  - Shapes for the synthetic generator: /tmp/claude-1000/shapes_main237.txt (config/synth_shapes.txt format).
//
// Not drafted: 0x08BB404C (a pool block list plus a vector push plus red-black tree rebalancing, read but not trusted)
// and 0x08A8CE2C (holder/map/vector juggling across six exit paths); both left for a later session rather than guessed.
//
// The stream functions (read_line_until_delimiter, ignore_until_delimiter) are the C++ library's getline / ignore on the engine's string and
// stream classes: the sentry at 0x08C55FDC answers the byte at the frame, the streambuf at word(stream + word(vtable - 0xC) + 0x78)
// keeps its read window at +8 / +0xC, its vtable slots 0x24 (read and advance) and 0x28 (fill and peek) answer a byte,
// 0x08C54CFC ORs the state flags at +0x14 of the stream's base, 0x08C74B68 assigns/clears the string, 0x08C75AF8 appends
// characters and 0x08C75840 grows its buffer. The string's representation (append_character_2, already decompiled) is a data
// pointer in the string object with size at data - 0xC, capacity at data - 8, a flag at data - 4 and the terminator byte
// read from 0x08CDBE28.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_237 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call whose v0 / v1 / f0 stay in the registers like the original's: each result register is current after
// the call, and a callee that never writes v0 hands its own entry v0 on (the caller's, as after a `jal`).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}

// -------------------------------------------------------------------------------------------------------------------------------------------------

// submit_accepted_items(a0 = collection, a1 = argument, a2 = iterator/source, a3 = key): walks the collection's items 0 .. count-1.
// count = collection->vtable[0x24](collection); each item is asked as (out = {object @ +0x10, counted @ +0x14}) through
// collection->vtable[0x28](&out, collection, index). With an object, source->vtable[0x18](source, index) gives an entry whose
// virtual 0xC and 0x10 must both answer non-zero; then the key's own virtual 0x64 yields a value compared with the index
// (word +0x24 of the frame), an optional holder at collection + 0x24 fills word +0x20, and the object's virtual 0x10 runs
// with seven arguments (a1 = the call's a1, a2 = source->vtable[0x20](source, index), a3 =
// source->vtable[0x24](source, index), t0 = the key, t1 = +0x20, t2 = +0x24). A global object (0x08CFFAAC) then gets the
// item's pair by address through its virtual 0x1C, and both counted references (the copy and the item's) are released.
// v0 ends as the collection's vtable word (the loop's last load) or the count when it is not positive.

// -------------------------------------------------------------------------------------------------------------------------------------------------

// read_line_until_delimiter(a0 = stream, a1 = string, a2 = delimiter): the C++ library's getline(istream, string, char). The sentry
// (0x08C55FDC(&ok, stream, 1)) not ok sets flag 4 and answers the stream. Otherwise the string is cleared (0x08C74B68(string,
// 0, size, 0)) and the streambuf's window is scanned in chunks of min(0x3FFFFFFC - consumed, available) (0x08B79998 finds the
// delimiter, 0x08C75AF8 appends the run before it); a chunk under 2 bytes appends one character itself (size at data - 0xC,
// capacity at data - 8, the 0x08C758FC shape) and reads the next. End of stream (-1) answers flag 2, running past
// 0x3FFFFFFB bytes flag 4, and the delimiter consumes one byte and ends the line; a line with nothing consumed ORs 4 in.
// The streambuf's vtable slot 0x28 fills and peeks, 0x24 reads and advances. v0 = the stream on every exit.

// -------------------------------------------------------------------------------------------------------------------------------------------------

// ignore_until_delimiter(a0 = stream, a1 = count, a2 = delimiter): the C++ library's ignore(int n, int delim). A delimiter of -1
// is the other overload at 0x08B649D4 (its answer is the stream). Otherwise: gcount (stream + 4) = 0, the sentry not ok
// answers the stream, and a count of 0 or less too. The scan keeps gcount and skips the streambuf's window in chunks of
// min(count - gcount, available); a chunk under two bytes skips one byte itself and reads the next (the byte skipped is
// known not to be the delimiter). A delimiter at the current byte is then consumed (+1 to gcount, the window's window
// advances, or the slot 0x28 fills it), a stream end sets flag 2 (eofbit) and answers the stream. A count of 0x7FFFFFFF
// first ignores the limit (gcount = 0x80000000) unless the current byte is the delimiter or the end; when it stops, gcount
// is put back to 0x7FFFFFFF. v0 = the stream on every exit.

// -------------------------------------------------------------------------------------------------------------------------------------------------

// draw_stage_sprites(this, a1): a graphics setup pass. Without its words +0xC, +0x10, +0x14, +0x18 or with a negative +0x1C / +0x20
// it does nothing; otherwise 0x08AF6D14(this[0x18]) must answer non-zero and a fixed sequence of the graphics library runs
// (0x08B5711C, 0x08B58874, 0x08B5877C with f12 = 0.05f, 0x08B54FB8, 0x08B58A74, 0x08B58AD0(1,1,1,1), 0x08B55AAC pairs,
// 0x08B55B90, 0x08B584D0(0x400, 0x302, 0x303), 0x08B58874(2)). Each of the +0x28 stages at this + index*0x108 then runs
// 0x08AF6CE0(array[word(this + 0x1C)] + index*0x98, 0) and two 0x088C9918(this, stage + 0x60 / +0xA0, 0 / 1) with the float
// at stage + 0x160, then the same pair with +0xE0 / +0x120 and the float at +0x164. With a non-negative +0x24:
// 0x08AF6CE0(array[word(this + 0x24)] + ...), 0x08B584D0(0x400, 0x302, 1), 0x088C9C08(this, a1), 0x08B54FB8(0x8002),
// 0x08B58A74(1), 0x08B58874(0x6D) and a tail call of 0x08B58874(0x6A). A negative +0x24 tail-calls 0x08AFBEF4(this, s5,
// word(this + 0x24), a3) instead; a3 is word(this + 0x18) once the loop ran, else the caller's.

// -------------------------------------------------------------------------------------------------------------------------------------------------

// compute_arcsine_2(x = f12) -> f0: the library arc sine (fdlibm's asinf; the coefficients at 0x08CB6320..0x08CB6344 are its
// pS5..pS0 and qS4..qS1). |x| > 1 answers the PSP's default NaN (the asm's (x - x) / (x - x)); |x| == 1 answers
// x * pi/2 + x * -4.37e-8 (the split constant at 0x08CB6310 / 0x08CB6314). |x| <= 0x31FFFFFF answers huge + x > 1 -> x.
// |x| < 0.5 answers x + x * (p/q) over t = x*x. Otherwise z = (1 - |x|)/2, p and q over z, s = sqrtf(z): |x| > 0.975
// answers pi/2 - (2*(s + s*w) + 4.37e-8) with w = p/q, else pi/4 - (2*s*w - (-2*c - 4.37e-8) - (pi/4 - 2*s12)) with
// c = (z - s12*s12)/(s + s12) and s12 = s with its low 12 bits cleared; the bit pattern of x (s2 > 0) keeps or negates it.
// f12 and f0 end equal on every exit. The operands are bounded, so the PSP's inf * 0 NaN cannot arise here. The NaN of
// the |x| > 1 answer is the default one (0x7FC00000, from 0/0); a NaN *argument* comes back quieted by the original, and
// quiet_NaN() is the same bit pattern for every payload of the synthetic and captured inputs.

} // namespace
} // namespace new_batch_main_237
} // namespace gt::game

#define NEWMAIN237(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_237::name, gt::ReturnKind::kind)

// ===== merged from draft batch 238 (mergedrafts.sh) =====
// Main-session batch 238: functions the earlier batches left out. Written by hand from `tools/disasm`; the routes the
// gate runs never reach them with useful inputs, so each function's comment ends with the input shape a synthetic case
// needs (`ADDRESS reg:aN=struct:SIZE [field:+OFF=ptr|int:LO..HI]`, config/synth_shapes.txt syntax; this batch's lines
// travel with the PR rather than in that file).
// No names: none has evidence (the addresses are the names).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_238 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A call with no argument register set by hand (the callee only takes what the caller already has).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// 0x0891EB20(self = a0, ramp = a1, flag = a2): advances the four-phase ramp held on `ramp` (float value at +0x218,
// phase at +0x21C, "started" flag at +0x220, row at +0x224, table selector at +0x228), clamps the progress to 1.0 and
// calls 0x0891E2A8(self, ramp, &copy, progress) with one 0x48-byte row of the table the selector picks
// (1: 0x08CF2604, 2: 0x08CF252C, 3: 0x08CF2454, else 0x08CF26DC), row `ramp->+0x224`, copied onto the frame. Phase 0
// with a negative row first draws a seed (0x08B1ED60(0x08CF28A8) -> 0x08B1EFF8 -> x4, trunc.w.s) into +0x228, or 3 when
// the flag byte is set; phase 3 clears the ramp's +0x1E0 side (0x089281E4) and moves to phase 4. v0 = self.
// The compared cases need a1 = a ramp object whose +0x218..+0x228 and +0x1E0 live in guest memory (shapes: a1 struct 576).

// 0x08AE3158(self = a0, user = a1, column = a2, mode = a3, count = t0): takes the first node of the static list at
// 0x08D4095C whose +8 is not negative, unlinks it, allocates a slot (mode 0: acquire_free_slot(0, self->+0x10) with the
// scale at 0x08CDE620 / count; mode 1: the same with 500000.0 / count; other modes only relink the node at the end of
// the list), fills the record up to +0x6C from self and the 0x08CDFC70.. tables, and links it in front of self +0x14
// (bit 1 of self->+0xC set). A missing node or a failed allocation returns 0 (the debug log at word(0x08CDFB3C)
// gates the assert calls). v0 = the node, or 0.
// Compared cases need a0 = a struct of at least 0x18 bytes whose +0x10 is a live pointer (shapes: a0 struct 32,
// +0x10 ptr); a2 is a table index (a small number), a3 selects the path (0 or 1 allocates) and t0 divides.

// 0x08AEE144(owner = a0, index = a1): creates the indexed sub-manager of the global audio state at 0x08D41AD0.
// 0x08AD8960(owner, 0x08C92378, 0x08D41FB0, 0x10) and 0x08AD8960(owner, 0x08C9238C, 0x08D41FB4, 0x4000) register it,
// the fields +0x4E8..+0x530 are reset, then handle = 0x08AD84B4(index << 5, 1) goes to +0x500. With a handle, five
// sub-objects are created in order (+0x4F0, +0x4F4, +0x4F8, +0x4FC, +0x4EC, then platform::start_thread on +0x4EC); the first four
// failures log line 0xB37, the fifth 0xB3F, the last 0xB45 (only when word(0x08CDFB3C) bit 0 is set) and fall to the
// cleanup, which releases every non-negative handle (+0x4EC, +0x4FC, +0x4F8, +0x4F4, +0x4F0 with -1) and destroys
// +0x500. Success sets word(0x08D41AD0 + 0x4DC) = 1 and returns 1, every other path returns 0.
// The compared cases need a0 = a live string/struct 0x08AD8960 can read (shapes: a0 struct 64); a1 is an index.

// 0x08C0E874(container = a0, position = a1, count = a2, elements = a3): inserts `count` copies of the 12-byte element
// range at a3 into the container's block at `position`. The container is {block at +0, position field at +4, end at +8}
// of 12-byte elements. The count estimate is `((end - pos) >> 2) * 0xAAAAAAAB` (the compiler's multiply, the low half
// as the code takes it). Not below `count` grows the block: bytes = (est + max(est, count)) * 12 through
// 0x08A5BC20, then 0x08C0E0F8(block, position, new_block, &flag), 0x08C0E1AC(new_block, count, a3, &flag),
// 0x08C0E0F8(position, pos, count * 12 + temp, &flag), 0x08C0DC90(block, pos, &flag), the old block freed with
// 0x08A5BC54, and the three fields replaced. Otherwise a temporary 12-byte guard object is set on the frame (its block
// from 0x08B35840(0x10, size), size = ((a3+4 - *a3) & ~0x1F), filled by 0x08C0D7F8), the tail moved when the distance
// to `position` is below `count` (0x08C0E054 then a backward 0x08C0E654 loop) or the head filled (0x08C0E30C,
// 0x08C0E258), 0x08C0E814 closes it, 0x08BE5888 destroys the guard and 0x08B35254 frees it. v0 is the entry v0 with
// count == 0, else the last call's.
// The compared cases need a0 = a container whose +0 is a live block (shapes: a0 struct 16, +0 ptr) and a3 = a live
// 12-byte range (shapes: a3 struct 16).

// 0x08990A1C(reader = a0): splits the text the reader's stream (a0->+0x12C) delivers into lines. 0x08A39BE0(stream,
// buffer, 0x101) reads up to 0x101 bytes onto the frame (NUL-terminated at the returned length); the line counter is
// reader->+0x224, reader->+0x220 the pending one, the lines live in the smart-pointer array at +0x228 (4 bytes each) and
// the byte marks at +0x428. When the two counters differ, 0x0898D9E8(reader, &+0x224, 0x80, -1) resets the pending
// line; otherwise the current line's holder is re-acquired (0x08B855E0) and released (0x08B60804 / 0x08B8542C), the mark
// byte set and 0x0898D9E8(reader, &+0x224, 0x80, 1) advances the counter (then &+0x220 when both became equal). Each
// line: the text up to the '\n' is built by 0x08B85EB8 and assigned into the line's slot (0x08B89054), its holder
// released; a line with a '\n' also advances the counters as above. The slot index the no-'\n' tail uses is `s1`, which
// the code never sets on that path (it reads it): 0x08D74FD0 << 2 after a '\n' line, the caller's s1 on the first.
// Returns the number of lines that advanced the counter (the caller's s6 when neither branch ran).
// The compared cases need a0 = a reader whose +0x12C stream and +0x220../+0x228 counters are live (shapes: a0 struct 1024, +0x12C ptr, the two counters small ints).

// 0x089D291C(self = a0, value = a1): rebuilds the self's two object lists under the heap lock at 0x08CF5134.
// Lock; take first = self->+0x198 and last = self->+0x19C (storing `first` back to +0x19C when they differ, else
// last = -1); unlock; 0x089CE09C(self, first) zero returns 0. A map at sp+0x20 (0x08A983D8(..., 0x08CF6ED8)) is
// filled: when 0x089CFC00(self, first) is zero, 0x089CEE5C(self, first, 1), 0x089CE9B8(self, first, 0), 0x089CF978 and
// 0x089CF8C8 (both non-zero to go on), then holder slots sp+0x1C / sp+0x18: 0x08A98C1C(&slot, 1) -> reset the map's
// value, reset slot +0x14 of the map's word to the new holder; every path continues where the map's word at +0 and the
// holder at sp+0x20 are non-zero: two holders at sp+0x28 / sp+0x2C (0x08A76AA0), a holder from `value` at sp+0x14 with
// 0x08A76AAC, the map reset, a holder at sp+0x24 and the virtual at vtable +0xCC of self->+0x180 with (self->+0x180,
// &sp+0x24, 2, &sp+0x28); then, when self->+0x184 is set and last != first, the same with three holders (sp+0x28,
// sp+0x2C, sp+0x30), two integer holders from `first` / `last` (0x08A85B1C), slot 0xCC with (..., &sp+0x24, 3,
// &sp+0x28). Every holder is destroyed (0x08A5B9EC) and the map's holder too; v0 is 0x089CE09C's zero or the last
// destroy's.
// The compared cases need a0 = a live self with +0x180/+0x184 object pointers (shapes: a0 struct 416, those + ptr).

// 0x08A543C8(container = a0, parameter = a1, holder = a2): walks the tree of `holder`'s object and applies it to
// `container`. object = *holder; slot 0x90(object) zero takes the other shape: slot 0xD4(object) zero returns,
// otherwise the virtual at word(word(parameter) + 0xE0) with (parameter, 0, slot 0xDC(object, 0), slot 0xD8(object)).
// The walking shape builds an iterator at sp+8 (slot 0xA8(&iterator, object)) and loops: slot 8 of the iterator's
// +0x14 object zero ends it (0x08A5B9EC(&iterator)); otherwise slot 0xC advances it and the body builds a holder from
// +0x10 of the entry's +0x14 via 0x08A76ABC, fills sp+4 with slot 0x84(&sp+4, object, 0), sp+0x10 with slot 0x5C(...,
// object, 0), destroys sp+4, fills sp+0x14 with slot 0x84(&sp+0x14, object, 1), looks the entry up (0x08C1D1AC of
// container + 0x38 and sp+0x10) and, unless it is container + 0x3C, calls 0x08A57B54(&sp, &entry->+0x14 object + 0xC,
// parameter + 0x18, entry->+0x14 object->+0x10 + (parameter->+0x1C or parameter->+0x18->+0xC)) and slot 0xF4 of the
// result with (&sp, sp+0x14); then destroys sp, sp+0x14, 0x08A69D68(sp+0x10) and sp+0xC. Every call is a null-checked
// virtual (`lw v1, 0(object); lw v0, slot(v1); jalr v0`), 0x08A5BB7C only being called with the class name of a null one.
// The compared cases need a0 = the container and a2 = a live holder (shapes: a2 struct 16, +0 ptr).

} // namespace
} // namespace new_batch_main_238
} // namespace gt::game

#define MAIN238(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_238::name, gt::ReturnKind::kind)
