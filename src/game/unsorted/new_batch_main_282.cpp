// ---- from main-session batch 223 (draft c228d1b43862a03fd11a78cc1db4368ed9026b92) ----
// New batch main 223: functions the synthetic gate could not run for lack of valid inputs. Written by hand from
// `tools/disasm` as structured C; every delay slot is read as "before the call / branch", every argument register a
// callee reads is passed explicitly (a register the asm leaves as the previous callee's leftover is passed as it
// stands), and `v0` ends where the asm leaves it. Input shapes for the synthetic generator:
// /tmp/claude-1000/shapes_main223.txt. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_223 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// 0x08B38568 (self = a0, source = a1): builds a 0x10-byte result (v0 = its address, 0 when the optional built around
// word(self) at sp+8 is empty after 0x08B39804(&optional, &source_block, source) and 0x08B3A3D0(0x08CB5568) runs).
// The optional's +4 word is an array size through 0x08B37B44: that many words are allocated (0x08B6461C) into
// self + 4 and zeroed; 0x08B37B34(self) fills self + 8 and + 0xC, which 0x08B38160(self, &optional, self + 8,
// self + 0xC) uses. The result is the 0x10-byte object from 0x08B62344(0x10) after 0x08B37710: its +0xC word is
// 0x08B3D4B8's answer (read in the delay slot of the 0x08B3846C call, so it is the first call's), +8 is the count of
// self + 0x14 records ((self+0x18 - self+0x14) >> 4) and +4 an array of 8-byte entries (0x08B6461C(count << 3)), one
// per record: the byte at +4 is the record's +8 byte, the word at +0 the record's +0xC word, and the record's +9
// byte is cleared. The two temporaries at sp and sp+0x18 are released on the way out (their vtables set to
// 0x08CDA908 / 0x08CDA8F8 first).

// 0x08B38E74 (context = a0): the parser behind the bracket syntax. 0x08B38938(context) reads one character (-1 at
// the end): '^' (0x5E) before the value clears the flag stored at the result's +0x14, ']' (0x5D) as the first
// character reports 0x08CB55CC, and -1 reports 0x08CB55B0. Otherwise a 0x18-byte object is allocated
// (0x08B62344(0x18)): vtable 0x08CD93D8, +4/+8 zero, the +8 sub-object's +4/+8 zero, +0x14 the flag. Each pass then
// reads a character: '-' reads a second one (0x5D pushes the previous character's pair, the ('-', '-') pair and
// finishes; -1 is an error; anything else pushes (previous, second) and continues), 0x5D finishes, -1 is an error
// and anything else pushes (previous, previous) as a pair of the vector at object + 0x10. The pairs go through
// 0x08C4F48C when the vector is full, otherwise in place at its +4 pointer (a zero pointer becomes 8 without a
// store); the result object is put at context + 0x10 (releasing what was there) with its count raised, and the
// function answers 0 (its epilogue returns v1). Both errors destroy the new object through its virtual slot 4 and
// answer 0x08B388D4's result.

// 0x08B5C4B0 (destination = a0, source = a1): fills `destination` (word +0 = the data of the empty string at
// 0x08D774A4) from the source's word(+0) object's +0x10 name array: the first name (word +0) null runs
// 0x08C74FAC(destination, 0, word(0x08D77498), 1, 0x2A) instead; when the word at +4 exists, the five words of the
// array are compared with 0x08B35FD8(word i, word i+4) and, if none matches, the first name is appended with
// 0x08C74DD8(destination, name, 0x08B35F60(name)). A match reserves 0x80 bytes (0x08C75840), appends the word at
// 0x08C95ED8 (a global whose word is a string) and its length, an '=', the first name, then ';' and the word at
// 0x08C95ED8 + i for i = 4, 8, 12, 16, 20 (0x08C75AF8 with 0x08B35F60's length). v0 = destination.

} // namespace
} // namespace new_batch_main_223
} // namespace gt::game

#define MAIN223(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_223::name, gt::ReturnKind::kind)

// ---- from main-session batch 224 (draft 82d86f6a5a48aa6fcde0ea6fde5b285de039d6ea) ----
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

// ---- from main-session batch 225 (draft 4638a1abcc68654344cf6dd2fe246f1d10c0ee1b) ----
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

// ---- from main-session batch 226 (draft 897d049be6278361298b6a1e89aec351b92940d4) ----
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
} // namespace
} // namespace new_batch_main_226
} // namespace gt::game

#define MAIN226(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_226::name, gt::ReturnKind::kind)

// ---- from main-session batch 227 (draft 1fed1ba202f578b0a991949d5153db9f1cabe608) ----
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

// --- the menu car list 0x0881E0AC (MCarCollection::getCarsForMenu, adhoc registrar 0x383108) -----

// --- the member list 0x08A3013C -----------------------------------------------------------

} // namespace
} // namespace new_batch_main_227
} // namespace gt::game

#define MAIN227(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_227::name, gt::ReturnKind::kind)

// ---- from main-session batch 228 (draft 354eb505c9a2008ff3b314c77e2569720bcdc4df) ----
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

// ---------------------------------------------------------------------------------------------------------------------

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

