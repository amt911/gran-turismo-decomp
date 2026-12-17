
// ===== merged from draft batch 214 (mergedrafts.sh) =====
// New batch main-214 (draft, unverified): structured C written by hand from `tools.disasm`; the recompiler's
// translation was only read to settle an ambiguous delay slot. Input shapes for the synthetic generator are in
// /tmp/claude-1000/shapes_main214.txt (mirrored in the comment above each function).
// Nothing here is registered until the gate proves it: the registrations stay commented out.
//
// Audits (2026-11-21): frame_audit 0 wrong, literal_check 0 missing (one `--allow 0x088BDEE0:0x8CE0000`: the `lui`
// the last two loads use leaves the block's high half in v0, which no unrelocated immediate spells), arg_reads 2
// lines, both read:
//  - func_08B3F360 reads a1 at 08B3F378 (`addiu $a1, $a1, 1`) but preceding it at 08B3F3B4 (`a1 = a0`) on every path
//    that reaches it: the address-order scan's usual false positive.
//  - func_08B40950 reads t1 (`andi $s6, $t1, 0xFF` at 08B40958); func_08B42A90 sets it from the frame word the
//    original keeps there (ctx.gpr[9] = the masked t1 argument, the prologue's own `andi`), outside the call line.
//  sp_loads lists func_08A14D6C's `lw $s0, 0xC($sp)` at 08A14DC8/08A14DF0/08A14E74/08A14E94/08A14EE0/08A14EF4/
//  08A14F04/08A14F20: those belong to func_08A14D94, the function right after this 11-instruction one, because the
//  functions.tsv entry for 0x08A14D6C spans both.
// Left out on purpose (unsure, they stay recompiled): 0x08B6E52C (ext/ins bit fields over a 64-bit a0:a1, a table of
//  64-bit constants and a two-word result) and 0x08B8B9E8 (container insert: allocator, copy, destroy and a rotate over
//  two-word stack temporaries and an inlined multiply by 0xAAAAAAAB whose low half is kept).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_214 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee stay in the context, as they do after the original's `jal`.
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    take(ctx, result);
    return result;
}
// A call with a0-a3 / t0-t3 set in the original's order: what the callee does not take stays as the caller had it.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, {});
}
// The same with $f12-$f15 for the float arguments.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, floats);
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 = the table and v0 = the slot's function before the call, so a
// callee that never writes v0 hands its own address on.
GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                              std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// `lb` / `seb`: the sign-extended byte.
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// ---- functions ----

// 0x08A14D6C (a0 = object): 0x08B2E924(a0), then a tail jump to 0x08A14B14(a0); v0 is the first call's (a used
// object at entry needs no shape: the tail callee takes a0 as it is).
// shape: 0x08A14D6C reg:a0=struct:512

// 0x088BDEE0 (a0 = object, a1 = pass-through): reads the object's holder (+0x24), the state object (+0x14), the
// vector (+0x18), the world (+4) and an object (+8), builds a small vector in the frame (0x088C50B8 / 0x088C50C4),
// classifies it with 0x088B1A0C and 0x088BD6BC / 0x088BB664, scales the result (two 0x089468C0 profiles, 0x088BB5C4,
// the speed factor of the holder's +0x78 when the +0x48 mask is set, the speed byte at +2 of the classified vector
// over the state's +0x12 lookup in the world's +0x1318 table, and the world's +0x4B0 factor when that lookup is 0),
// then clamps it between the world's +0x1360 and 0x08CE30AC (0x08B6441C / 0x08B64494 set that bound first). The float
// is compared (v0 ends at the global block's high half).
// shape: 0x088BDEE0 reg:a0=struct:64 field:+0x4=ptr field:+0x8=ptr field:+0x14=ptr field:+0x18=ptr field:+0x1C=ptr field:+0x24=ptr

// 0x088F587C (a0 = output record, a1 = object, a2 = pass-through stored as its +2 half): with the object's +8
// holder's +2 byte zero, reads the object's +0xC (0x08949A08), classifies it (0x08955300 / 0x0893C780) and, when the
// class's +0x10C byte is set, picks one of 0x08CE9C88's three 0x84-byte entries from the class byte +0xE9 (bit masks
// 0x703C and 0x00700040 over 1 << byte), scales the class's +0x104 by 0.8 when 0x08949A08 answered non-zero, folds the
// entry's +0x20 and +0x6C through 0x089467AC, the square root (0x08B49D7C) and the entry's +0x7C/+0x80/+0x78 terms
// (clamped to 1.0; class byte 8 clears it), then fills the record: +0 (0x089552F4) and +2 (a2) halfwords, +4 the class
// byte, +8/+0x10/+0x14 positions, +0xC, +0x18 (0x0893C780's +0x10), +0x2C the scale, +0x1C..+0x28 four values of
// 0x0893C780's +0x18 with +0x28 trimmed by (record+0x20) * -0.05, and +0x30/+0x34/+0x38 from the class. v0 = 0x089552F4's.
// shape: 0x088F587C reg:a1=struct:16 field:+0x8=ptr field:+0xC=ptr

// 0x08B42A90 (a0 = manager, a1 = id, a2 = key, a3 = value, t0 = flagged byte, t1 = a mask kept in the frame, t2/t3 =
// ids): the manager's virtual +0xA4 must answer non-zero; its virtual +0xA0 answering non-zero clears the key's first
// byte, and with the key's byte non-zero the optional virtual +0x98 of +0xB0 runs and 0x08B429D0(manager, id, key,
// value, 1) ends the call. Otherwise the manager's +0x12C list is walked with the virtual +0x90 answer (0x08B344E0 /
// 0x08B3457C bracket the walk): a record matching (id, value) is skipped, one whose halfword is the +0x90 answer runs
// the +0x98 virtual when flagged, and the others take 0x08B40950(manager, record, id, key, value, mask) when the
// manager's +0x944 is set or the record's +0x28 is 4 (record byte +5 zero skipping ids 0x4E27, 6, 0x4E28, 0x4E29, 7,
// 0x2715, 0x4E2A). v0 = 0 when any call answered non-zero, 1 when only matches were counted, else whether t2|t3.
// shape: 0x08B42A90 reg:a2=struct:8 field:+0x0=int:0..1

// 0x08C728CC (a0 = a streambuf-like object, a1 = an optional second one): 0x08C70314 fills the frame's first word
// with a status byte. With an argument and that byte set it reserves (holder + 0x1E) & ~0xF bytes on the stack while
// 0x08C5F3E4 formats into them (0x08C5477C sizes the holder's pilot buffer, all inside a holder taken from the
// object's -0xC offset table), then the object's virtual +0x30 consumes them and 0x08C54CFC re-flags the object when
// the answer is not the count; the object's +8 is cleared either way. Both objects' +0xC flag word (reached through
// the -0xC offset table) then decides whether 0x08B62318 runs and, while the +0x78 member exists, its virtual +0x18:
// the answer -1 re-flags the object. v0 = a0.
// shape: 0x08C728CC reg:a1=struct:16 field:+0x4=ptr

// 0x08AFDA58 (a0 = object, a1/a2/a3, t0 = vector, t1 = count, t2, t3 = second object, the caller's 9th..12th words at
// sp + 0xE0/0xE4/0xE8/0xEC): for each of the count entries (0x10 bytes apart in the vector) 0x08B03170 fills the
// frame's +0x18, a negative answer skipping the entry; 0x08C46034's word pair, its second word's first pointer's three
// floats (+0x6C in the frame) and 0x08BDCCB8 + 0x08BAE2FC, 0x08C45D8C + 0x08BAE278 + 0x08BAE28C, 0x08BAC284,
// 0x08BAE364 and 0x08BAC270 + 0x08BAC428 build the matrices, and 0x08B01F0C (eight register arguments plus four words
// on the stack) returns the record to store: the +0x18 float at +0x30, half of the two objects' +0xD8 table floats
// +0x64/+0x68 at +0x24/+0x28 and their +0x6C product at +0x2C, with 1 << index ORed into the 12th argument's word.
// v0 = the caller's 11th word (the +0xE8 slot).
// shape: 0x08AFDA58 reg:a0=struct:256 field:+0xD8=ptr

// 0x08AA553C (a0 = the destination's string object, a1 = the directory's, a2 = the source's; each holds its character
// pointer at +0): an empty source (the length at word(src) - 0xC) or 0x08AA43CC(src) answering 0 assigns the source;
// otherwise 0x08AA4C64 cleans both strings into the frame's buffers (sp + 1 and sp + 0x401) and a relative path is built
// in a third (sp + 0x801): the directory and source common prefix is dropped, one "../" (the 08AA5688 stores) is
// written per remaining directory segment and the source's rest is copied in, the trailing '/' trimmed and a NUL
// written; 0x08B85EB8 formats that path into the destination. v0 = a0.
// shape: 0x08AA553C reg:a2=struct:16 field:+0x0=ptr

} // namespace
} // namespace new_batch_main_214
} // namespace gt::game

#define NEW214(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_214::name, gt::ReturnKind::kind)
// Registered only once the synthetic gate proves it (the gates cannot reach these with useful inputs yet).

// ===== merged from draft batch 215 (mergedrafts.sh) =====
// New batch 215 (main session): functions with no definition or registration in src/, written by hand from
// `tools/disasm` as structured C. Draft batch: not verified by the differential gate yet.
//
// Shapes this batch covers:
//   * a type-dispatched store (a chain of lazily built type ids vs the descriptor's word),
//   * the unguarded insertion sort of libstdc++ over 24-byte elements {word, word, halfword vector},
//   * a vector of 12-byte elements {refcounted pointer, word, holder} and its insert,
//   * a compressed stream's read: window commit, pending-section copy, the reader loop, window reset,
//   * a scene object's refresh from its record and its own virtual feature queries,
//   * a format-string scanner with a per-character conversion cache.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_215 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result ends in v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call that leaves v0/v1/f0 as the callee left them (a 64-bit result, a float result).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call (`lw v1, 0(object); lw v0, slot(v1); jalr v0`), keeping v0/v1/f0 as the callee
// leaves them: the callee starts with v0 = its own address, as the original's `lw v0, slot(v1)` leaves it.
GuestResult call_slot_keep(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                           std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void store16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(load8(rt, address)); }

// ===================================================================================================================
// 0x08C4D7D4
// ===================================================================================================================
// func_08C4D7D4(descriptor = a0, unused = a1, low = a2, high = a3): a type-dispatched store. The word at
// descriptor + 0 is a type id and descriptor + 4 the destination pointer; each test asks a lazily built id
// (0x08B9DDB0, 0x08C4D18C, 0x08BC473C, 0x08BC48B4, 0x08BC45C4, 0x08BC444C, 0x08BC42D4, 0x08B9E8D4, 0x08BC415C,
// 0x08BC3FE4, 0x08B9CEBC, 0x08BC4A2C) and, when it matches and the destination is not null, converts
// (low, high) with the matching function and stores the result there: float, a word pair, a byte, a halfword,
// a word, a word pair, or a bool. A matching id with a null destination goes on to the next test (the last one
// answers 0). v0 = 1 when something was stored, else 0.
//
// The id getters take no argument (they build and cache their own singleton, writing a0 before reading it), so
// the asm leaves a0 untouched before them and so does this draft.

// ===================================================================================================================
// 0x08B8B0BC
// ===================================================================================================================
// Elements are 24 bytes: {word at +0, word at +4, halfword vector at +8 (begin, end, capacity)}; they compare
// by that vector, and 0x08B8A72C(begin, end, begin, end) answers 1 when the left one is greater (unsigned
// halfwords).
constexpr u32 kElementSize = 0x18u;
constexpr u32 kElementVector = 8u;

// func_08B8B0BC(first, last): libstdc++'s __insertion_sort over those elements. For each element from the
// second on, a copy of it (its vector duplicated through 0x08A5BC20 / 0x08B8A654) goes either in front of
// everything (the range rotates right by one and the copy takes the first slot) or into the sorted part
// (0x08B8AFE8), and the copies' vectors are released (0x08B8A644, 0x08A5BC54).

// ===================================================================================================================
// 0x08C2B7F0
// ===================================================================================================================
// A vector of 12-byte elements {refcounted pointer at +0 (0x08A6972C copies, 0x08A6A23C assigns),
// word at +4, smart-pointer holder at +8 (0x08A76ABC copies, 0x08A5BAD8 resets)}. Its control block is
// {begin, finish, end of storage} at +0, +4, +8; 0x08C2B76C copy-constructs a range and 0x08C2B500 destroys
// one. 0x08B5ADDC(0x08CB1CA0) reports the length error of libstdc++.
constexpr u32 kNodeSize = 0xCu;
constexpr u32 kNodeHolder = 8u;

// func_08C2B7F0(vector, position, value): insert a copy of `value` before `position`. With room left the last
// element is copy-constructed one slot further, the elements [position, finish - 2) slide back, the copy of
// `value` goes into `position` and the temporary is destroyed. Without room, the new capacity is 1 element (an
// empty vector), twice the size, or 0xFFFFFFFC bytes when that overflows; the head and tail are copied around
// the gap (0x08C2B76C), the old range is destroyed (0x08C2B500) and freed, and the control block is updated.

// ===================================================================================================================
// 0x08C77D1C
// ===================================================================================================================
// The stream object's fields this function touches (transparent names, one per offset):
constexpr u32 kStreamReadBegin = 0x04u;  // where the pending window starts
constexpr u32 kStreamReadPosition = 0x08u;
constexpr u32 kStreamReadEnd = 0x0Cu;
constexpr u32 kStreamSavedA = 0x10u;  // the three-word save slot at 0x10, 0x14, 0x18
constexpr u32 kStreamSavedB = 0x14u;
constexpr u32 kStreamSavedC = 0x18u;
constexpr u32 kStreamBlock = 0x24u;  // the reader's work block (its own words)
constexpr u32 kStreamFlags = 0x2Cu;
constexpr u32 kStreamBase = 0x78u;
constexpr u32 kStreamWindow = 0x7Cu;
constexpr u32 kStreamRestarted = 0x81u;  // bytes
constexpr u32 kStreamBlockMode = 0x82u;
constexpr u32 kStreamPendingFrom = 0x84u;
constexpr u32 kStreamPendingEnd = 0x88u;
constexpr u32 kStreamPending = 0x8Cu;
constexpr u32 kStreamFilter = 0x90u;  // an object asked through its virtual slot 0x18
// The two errors of the reader path (0x08CB5D6C is a libstdc++ message, the assert takes the object it lacks).
constexpr u32 kReadErrorMessage = 0x08CB5D6Cu;

// func_08C77D1C(self, out, length): read up to `length` bytes of the decompressed stream into `out`, returning
// how many went there. A pending byte is handed out first, then the pending window is committed (the read
// pointers reset to the buffer base, the saved end restored), and either the plain path runs (0x08C7327C writes
// from the stream) or, with a short window, a filter object present, its slot 0x18 answering, the block flag set
// and the block-mode byte clear, the pending tail is copied out and the reader (0x08B61718 over the work block)
// fills the rest, resetting the window when it runs out of input.

// ===================================================================================================================
// 0x08925D10
// ===================================================================================================================
// func_08925D10(self): refresh a scene object's state from its record. The record's index is
// self[+4] + self[+0xC] * 0x268 (a zero index returns at once); 0x0892BB10 turns an index into the record.
// Its word +0x28 and +0x24 are kept with the previous ones (the +0x14 / +0x28 words say which bits were already
// seen), the floats at the record's +0x2C block come from 0x089299C8 / 0x089299D0, and the object's own virtual
// slots (0x18 with 1, 2, 0x20, 4, 8 — or 0x28 with 8, 0xA, 0xC and 0x1C with 0x12 when self[+8] is set) answer
// a feature mask at +0x30. v0 and +0x38 are the mask with the +0x34 bits cleared.

// ===================================================================================================================
// 0x08C5BA40
// ===================================================================================================================
// The conversion table 0x08B64C80(source + 0x6C) answers: a per-source object with a vtable and a 256-byte cache
// of converted characters at +0x11D (0 means "not converted yet").
constexpr u32 kConversionCache = 0x11Du;
// The output stream's fields: cursor and end of its write buffer, and its vtable slots (0x08 flush, 0x20 the
// character conversion, 0x34 a single character when the buffer is full).
constexpr u32 kStreamCursor = 0x14u;
constexpr u32 kStreamBufferEnd = 0x18u;

// One character through the conversion cache: the cached answer for the byte, else the table object's virtual
// slot 0x20 (called with the signed byte and 0), cached when it answers.
s32 convert_character(Runtime &rt, AllegrexContext &ctx, u32 table, u32 raw) {
    const u32 slot = table + (raw & 0xFFu);
    const s32 cached = static_cast<std::int8_t>(load8(rt, slot + kConversionCache));
    if (cached != 0) return cached;
    const s32 converted =
        static_cast<std::int8_t>(call_indirect(rt, ctx, word(rt, word(rt, table) + 0x20u), {table, raw, 0u}));
    if (converted != 0) store8(rt, slot + kConversionCache, static_cast<u32>(converted));
    return converted;
}

// func_08C5BA40(out = a0, state = a1, source = a2, c = a3, t0, begin = t1, end = t2): the format-string scanner.
// `state` is {stream word at +0, byte at +4} (the byte is set when a 0xFF went out, and its characters are then
// skipped); every byte of [begin, end) is converted (convert_character) and written to the stream at state[0]
// (whose buffer is flushed through virtual slot 0x34 when full). '%' starts an escape handed to the stream's
// virtual slot 8 with (out, state, source, c, t0, character, 0) or, for "%E<c>" / "%O<c>", with the character
// after the letter and the letter itself. v0 = the state word at the end. This draft declares a Word return:
// the original also leaves a stack word in v1 (only its low byte is written), which no caller reads.

} // namespace
} // namespace new_batch_main_215
} // namespace gt::game

#define NEW215(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_215::name, gt::ReturnKind::kind)

// ===== merged from draft batch 216 (mergedrafts.sh) =====
// New batch, main session 216: functions the recompiler emitted that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the
// differential gate. Every exit leaves v0 as the asm leaves it (including the early returns, where the
// value is the word or byte the original last loaded), a `jal`'s delay slot is modelled as running
// before the call, and a virtual call (`lw v0, slot(vtable); jalr v0`) starts with v0 = the target.
//
// Callees here are the game's own engine helpers (object updates, display-list writers, STL-like
// vector helpers); they run through call_guest, so they may block and their v0/v1/f0 reach the next
// instruction as after the original's call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_216 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline float f32(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call with its argument registers (a0-a3, t0-t3) set as the original sets them before the jal, and
// v0 / v1 / f0 left in the context as the callee leaves them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same with float arguments in $f12-$f19 and a float result in $f0.
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (an empty virtual
// returns its target, not the caller's previous v0).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}
// The word at `offset` of the object's vtable (the word at object[0]).
u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// ---------------------------------------------------------------------------------------------------------------------

// 0x08883010 (a0 = object, a1 = output 4x4 matrix, a2 = a state/handle): when a2 is non-zero it is resolved
// with func_088818A0 and a negative answer returns 0; then, through the object at a0[0xC]'s member at +0x4C
// (looked up by func_0889DD64), a case on the state writes a three-float vector at sp + 0 (func_08BA5174 with
// a1 = object + 0x59C / 0x5E4 / 0x5C0 / 0x608, or func_0888233C with object + 0x130 and mode 0/2/1/3, or a1 =
// the +0x50 member of the lookup plus 0x34 / 0xC4) and then builds the object's rotation matrix into a1 with
// func_08B4B114(object + 0x130, a1, f12 = [object+0x140], f13 = [object+0x144], f14 = [object+0x148]).
// State 13 first copies that matrix over sp + 0x10 (func_08B4E734) and refines it (func_08882E34 with
// object + 0x164); then sp + 0x10 is rewritten to an identity matrix whose fourth column is the vector from
// sp + 0 and multiplied into the output with func_08B4E9D4(a1, sp + 0x10). Returns 1.

// ---------------------------------------------------------------------------------------------------------------------

// 0x0887D6FC (a0 = object): first counts a1 = 0..func_0886B2E0(a0[0x60]) - 1 and runs func_0886A9E0(
// func_0886BC5C(a0[0x60], i), a0[0x50]) for each (the index is the second argument of the first call; the
// count is re-read on every pass). Then it walks the container a0[0x50] by index (its virtual slot 0xC is
// the count): an element whose virtual slot 0x18 answers 0 is skipped, otherwise the element is matched by
// func_08B7B8C4 against the seven words copied from D_08C8984C (+0x18 down to +0) using the element's
// virtual slots 0x10 and 0x14. The index of the match decides what is built from func_08B62344(0x7C or
// 0x78) and the element's a0[0x60], and the result is released with func_0886ADEC(cell, 1); a match on 1 or
// 3 also runs func_0886A9A0(cell, 3), func_08BA415C, func_08884720 and writes 0x90 at +0xC of the answer.
// No match falls through. v0 is the last call's result (the container's slot-0xC count on exit).

// ---------------------------------------------------------------------------------------------------------------------

// 0x088DC48C (a0 = a scene/race object): refreshes the object and its two entities, then notifies the
// members at +0x148 (slot 0x68 with the entity, a0[0x18] and the second entity), +0x14C (slot 0x14) and
// +0x5CC (slot 0xC), the effect at +0x154 (func_088F4A84), runs func_088DC1B8(self), func_088D1E14 /
// func_088D1E80 on a0[0x618], and lets +0x5C8 (slot 0x34) and +0x594 (func_088E7688) see the entities.
// With a0[0x640] set, func_088E5C88 opens it and every func_088D9F80(self) record i (func_088E4C08(writer, i))
// is filled: index at +0, 0xFFFF at +2, zero at +4, the block value 0x481907FF (or 0) at +8, +0x10..+0x4C
// and 0x00 at +0x50..+0x6E (16 halfwords), and a0[0x80] / a0[0x84] at +0x78 / +0x7C; without it, the
// halfword at +4 of a0[0x130] is copied to its +0xA. Then the object's flags are cleared (+0x1E = 1,
// +0xB0 = 0, +0x38..+0x44 of a0[0x130] = 0, +0xF of it = 0) and func_088D78D8(self, 1) runs, followed by
// a0[0x5BE] = 0. v0 is that last call's result.

// ---------------------------------------------------------------------------------------------------------------------

// 0x088C8330 (a0 = a scene object, a1 = a parameter object): nothing happens (v0 = 0) while a0[4] or the
// byte at a0[8] is 0 or a0[0] is null; a negative a0[0xC] returns it as it is. Otherwise it programs the
// graphics library's state through func_08B5711C / 08B58874 / 08B5877C / 08B54FB8 / 08B58A74 / 08B58AD0 /
// 08B55AAC / 08B55B90 / 08B584D0, positions the instance (func_08AF6CE0(table(a0[0]) + 152 * a0[0xC], 0))
// and, when a0[0xC4] >= 0, updates the two sub-objects at a0 + 0x44 (mode 1) and a0 + 0x84 (mode 0) with
// func_088C7948 once (the original's counter loop at 0x8498 only lets the first pass reach the body);
// with a0[0x148] < 0 as well, func_08B54FB8(2) and func_088C8130(a0, a1) run. A second block with
// a0[0xC4] >= 0 and a0[0x148] >= 0 runs func_08B54FB8(2) and func_088C7D50(a0, a1, 0.3). It ends with
// func_08B54FB8(0x8002), func_08B58A74(1), func_08B58874(0x6A) and a tail call of func_08AFBEF4(0x6A).

// ---------------------------------------------------------------------------------------------------------------------

// 0x089B2014 (Callee 0x089B1FCC) and 0x089B2324 (Callee 0x089B22A4): a script native that gathers `count`
// arguments into a vector of words {begin, end, capacity} at sp + 0x1C. With count <= 0 nothing happens (v0
// is the caller's). Otherwise the object holder[0] (a null one calls func_08A5BB7C(0x08CA50BC) first, each
// time it is read) answers its virtual slot 0x78: a non-zero answer makes the virtual slot 0x7C of the
// object the count and the vector is resized to that many words (func_08BF9B6C(vec, begin + 4n, end) when
// it is longer, else func_08BFB68C(vec, end, n - size, &0) fills with zero), then each word i is the answer
// of func_089A354C(&temp, temp2) after the virtual slot 0x84 of the object with (temp2, object, i) (each
// temporary is destroyed with func_08A5B9EC afterwards); a zero answer resizes to `count` words the same way
// and each word i is func_089A354C(&temp, holder + 4i). Then func_089AB370(&cell, handle), the object
// cell[0] (a null one calls func_08A5BB7C(0x08CA50C4)) gets Callee(cell[0], &vector), the cell is destroyed,
// func_08BF8B48(begin, end, sp) destroys the elements and the block is freed with
// func_08A5BC54(begin, ((capacity - begin) >> 2) << 2, 4). v0 = the last call's result, or the capacity in
// words when there is no block.
template <u32 Callee>
void gather_arguments(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    if (signed_of(count) <= 0) return;
    const u32 vector = frame.at(0x1Cu), vector_end = frame.at(0x20u), vector_capacity = frame.at(0x24u);
    put(rt, vector, 0u);
    put(rt, vector_end, 0u);
    put(rt, vector_capacity, 0u);  // the delay slot of the bnez
    const auto object = [&]() -> u32 {
        const u32 found = word(rt, holder);
        if (found == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA50BCu});
        return found;
    };
    // Resize the vector to `wanted` words: truncate it when it is longer, else fill the tail with zeros.
    const auto resize = [&](u32 wanted, u32 zero) {
        const u32 begin = word(rt, vector);
        const u32 end = word(rt, vector_end);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        put(rt, zero, 0u);  // the delay slot of the beqz
        if (wanted < size) {
            (void)call(rt, ctx, 0x08BF9B6Cu, {vector, begin + (wanted << 2), end});
        } else {
            (void)call(rt, ctx, 0x08BFB68Cu, {vector, end, wanted - size, zero});
        }
    };
    const u32 first = object();
    const u32 kind = call_slot(rt, ctx, slot_of(rt, first, 0x78u), {first});
    const u32 cell = frame.at(0xCu);
    if (kind != 0u) {
        const u32 second = object();
        const u32 wanted = call_slot(rt, ctx, slot_of(rt, second, 0x7Cu), {second});
        resize(wanted, frame.at(8u));
        for (u32 i = 0u; i != wanted; ++i) {
            const u32 slot = word(rt, vector) + (i << 2);
            const u32 current = object();
            (void)call_slot(rt, ctx, slot_of(rt, current, 0x84u), {frame.at(0x14u), current, i});
            (void)call(rt, ctx, 0x089A354Cu, {frame.at(0x18u), frame.at(0x14u)});
            const u32 value = word(rt, frame.at(0x18u));  // read before the destructor, stored in its delay slot
            put(rt, slot, value);
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        }
    } else {
        resize(count, frame.at(4u));
        u32 source = holder;
        for (u32 i = 0u; i != count; ++i) {
            const u32 slot = word(rt, vector) + (i << 2);
            (void)call(rt, ctx, 0x089A354Cu, {frame.at(0x10u), source});
            const u32 value = word(rt, frame.at(0x10u));
            put(rt, slot, value);
            (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
            source += 4u;
        }
    }
    (void)call(rt, ctx, 0x089AB370u, {cell, handle});
    const u32 target = word(rt, cell);
    if (target == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
    (void)call(rt, ctx, Callee, {target, vector});
    (void)call(rt, ctx, 0x08A5B9ECu, {cell});
    const u32 begin = word(rt, vector);
    (void)call(rt, ctx, 0x08BF8B48u, {begin, word(rt, vector_end), frame.at(0u)});
    const u32 block = word(rt, vector);
    const u32 words = static_cast<u32>(signed_of(word(rt, vector_capacity) - block) >> 2);
    ctx.gpr[2] = words;
    if (block != 0u) (void)call(rt, ctx, 0x08A5BC54u, {block, words << 2, 4u});
}

void func_089B2324(Runtime &rt, AllegrexContext &ctx) { gather_arguments<0x089B22A4u>(rt, ctx); }

} // namespace
} // namespace new_batch_main_216
} // namespace gt::game

#define MAIN216(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_216::name, gt::ReturnKind::kind)
MAIN216(0x089B2324u, func_089B2324, Word);

// ===== merged from draft batch 217 (mergedrafts.sh) =====
// New batch main 217: functions of 150-165 instructions that no earlier batch wrote, from `tools.disasm` as structured
// C (named locals, `G[n]` only where a call needs the argument registers). Role words describe access shapes; none of
// them is a game name.
//  - 0x08AF77DC: an 8-byte-entry stepper over a small state block (mode at +1 picks the index advance), no calls.
//  - 0x08B6E290: libm's floor on the soft-float library (double in a0/a1, double back in v0/v1; add 0x08B71328,
//    compare 0x08B71A90). Reads only the two 1e300 words at 0x08CB68D8 / 0x08CB68DC.
//  - 0x089C8C70: lookup-or-insert under the lock 0x08CF4E98 in the tree at self + 0x48 (was drafted in hot_batch_114;
//    rewritten here and checked against the asm again).
//  - 0x08B0B8CC: self-load of an archive reader (was drafted in hot_batch_114; rewritten here).
//  - 0x089E778C: a widget setter (icon box, index, render context, widget holder) under two locks.
//  - 0x08875F1C: release one level of the 5-deep state at this + 0x82C, then a tail call to 0x08875DB0.
// Left out on purpose (unsure of the surrounding C++ stream/locale contract): 0x08C65F04, 0x08C64D48, 0x08B649D4
// (libstdc++ formatting / stream-read internals).
// Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_217 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `jalr` call: the original sets v0 (or v1) to the target before it jumps.
u32 call_indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// A call that returns a 64-bit (or pair) value in v0/v1, both kept in the context as after the `jal`.
struct Pair {
    u32 low;
    u32 high;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<std::int32_t>(value); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline u32 bswap32(u32 value) { return __builtin_bswap32(value); }

constexpr u32 kLock = 0x08B344E0u;   // acquire, body, release
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kNullObject = 0x08A5BB7Cu;
constexpr u32 kEmptyString = 0x08D74FD0u;  // libstdc++'s shared empty rep

// The `ll/sc` steps of a reference count, as one read-modify-write (the PSP has one core and the host never preempts
// inside a decompiled body): v1 = the address, a0 = the old value, v0 = 1 (the successful `sc`).
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// One shared object's release: use count (+4) down; on the last use the virtual at slot 8 of its vtable runs, then the
// weak count (+8) goes down and, if that was the last one, the virtual at slot 0xC (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    if (count_down(rt, ctx, object + 8u)) call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// Releases the string whose data pointer sits at *slot (rep 0xC bytes before the data, its count at -4): nothing when it
// is the shared empty rep, else func_08B60804(&count, -1) steps the count and `release`(rep, frame) frees the old rep.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 frame_slot) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    if (rep == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {rep, frame_slot});
}

// --- 0x08AF77DC ---------------------------------------------------------------------------------------------------
// a0 = a state block: mode at +1 (0, 1 or 2), entry limit at +4, the 8-byte-entry array at +8 { float value; ... },
// cursor at +0x0C, lookahead at +0x0E, the float accumulator at +0x10, the counter at +0x14, a signed byte at +0x16 and
// the "finished" byte at +0x17. Nothing to do while the counter is positive (v0 = its signed value). Otherwise the
// accumulator takes $f12 and entries are consumed while |value| <= accumulator; the mode picks how the two indices
// advance at limit edges, and the counter grows by one for a negative entry (which also resets the accumulator once it
// is positive). When an entry no longer fits, the second loop walks back until the accumulator turns non-negative.

// --- 0x08B6E290 ---------------------------------------------------------------------------------------------------
// libm's floor, on the soft-float library: (a0, a1) is the double's low/high word, (v0, v1) the result's. The fraction
// bits are cut with the exponent's mask; a tiny positive value becomes +0, a tiny negative one -1.0, and a value whose
// exponent is 0x400 (inf or NaN) is added to itself. Whether a fraction really is there is asked through
// (x + 1e300) > 0 in the soft-float compare.

// --- 0x089C8C70 ---------------------------------------------------------------------------------------------------
// func_089C8C70(self, a, b): under the lock 0x08CF4E98 a lookup-or-insert in the tree at self + 0x48 (its end node is
// self + 0x4C) keyed by a name. The name is formatted (func_08B3767C into a 0x80-byte frame buffer from the template
// 0x08CA6664, *a, *b and func_08B49634(word 0x08D69524)) into a string (func_08B85EB8); func_08C00DB4(tree, name) finds
// it. Only when it is the end node is the value object (func_089F0AA4 / func_089F0AF4) built, the name made again, and
// the lower bound (func_08C00D14) compared with it (length-limited func_08B36170, then the lengths); when it is not
// already there the pair (func_08B88F44 / func_089F09EC) is inserted (func_08C0195C) and the value assigned to the
// entry's +0x14 (func_08A5BAD8) unless it already is it. Every string is released (empty rep, func_08B8542C) and the
// value objects destroyed.

// --- 0x08B0B8CC ---------------------------------------------------------------------------------------------------
// func_08B0B8CC(self, source): func_08B0B630(self); a reader object in the frame (func_08B0CC04) is opened on `source`
// (func_08B0C9AC with a {1, self->+0xC, self->+0x10} record when the byte self->+8 is set, else func_08B0C99C). When it
// opened (frame word +0x54 is 0): the first 16 bytes (func_08B0C650) must read 0x33627067 after a byte swap; then a
// second 16-byte header is read, its size field (byte-swapped) allocated (func_08B2B4D8(0x10, size)), the first 32
// header bytes stored in it unaligned, the remainder read into the block (func_08B0C650), func_08B0B508 and, for each of
// the byte-swapped count of entries at block +0xC, a (word, size rounded up to 16) pair read (func_08B0C650);
// func_08B0B1F8(block, block); self->+4 = block, self->+0 = 0. Then func_08B0C778; and when self->+0 or self->+4 and
// the callback self->+0x14 are set, that callback runs as (self, i) for i below the entry count (self->+0 ? its +0xC :
// byte-swapped +0xC of self->+4, read again every time). Ends with func_08B0C808(reader).

// --- 0x089E778C ---------------------------------------------------------------------------------------------------
// The icon box's widget setter, a0 = box, a1 = index, a2 = render context, a3 = the widget holder. Under the lock
// 0x08CF575C nothing happens when the index is outside 0..func_089E6B00(box) - 1 or the holder already holds what the
// element's +0xC holds; the element is read and its +0xC is swapped with the holder's word with transfer
// (func_08A5BAD8), and the box's last-touched index (+0x19C) gets a dirty flag (+0x1D8). The render context is attached
// to the widget (func_089BAA60) after the widget's +0x60 gets bit 3. A second holder (branched on 0x08CF6ED8) takes the
// same copy and the render context goes to its object too (func_089BA4D8); both holders are destroyed
// (func_08A5B9EC). A null widget object goes through func_08A5BB7C(0x08CA7A08) first.

// --- 0x08875F1C ---------------------------------------------------------------------------------------------------
// Release one level of the five-deep state at this + 0x82C: the current slot (word(self + 0x82C)) names an entry at
// self + 0x82C + slot * 8 whose +4 object's "busy" half-word (+0x26, bit 0) must be set and whose selected inner object
// (word(object + 0x14 + 8 * (1 - byte(object + 0x25)))) must have bit 0 of its +0x18. The object's +0x24 loses bit 16;
// when the inner object's +0x18 has bit 1 the frame holder at object + 0x10 + 8 * (1 - byte) is cleared and released,
// the object's +0x25 flips and func_088758C0 runs, and the state advances while it is below 5. Otherwise the same
// holder swap runs on object + 0x10 + 8 * byte. Both paths finish with func_0886BAF8(word(self)) or, when the frame
// holder was the released one, func_0886BB1C(word(self)); then, while the state is non-zero, the finished entry
// self + 0x82C + (state - 1) * 8 + 4 is handed to the tail call func_08875DB0(self, entry).

} // namespace
} // namespace new_batch_main_217
} // namespace gt::game

#define NEWMAIN217(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_217::name, gt::ReturnKind::kind)

// ===== merged from draft batch 218 (mergedrafts.sh) =====
// Main-session batch 218: constructor-shaped object builders and two long dispatch/loop bodies, structured C read from
// tools.disasm. The input shapes that make them runnable by the synthetic generator are in
// /tmp/claude-1000/shapes_main218.txt (copied into config/synth_shapes.txt where they verify).
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate;
// drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_218 {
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
// A `lw v1, 0(vtable); lw v0, slot(v1); jalr v0` call: v1 keeps the vtable and v0 the slot's address before the call,
// so a callee that never writes v0 answers its own address (as the original's caller then sees it).
GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    const u32 value = call_indirect(rt, ctx, function, arguments);
    return GuestResult{value, ctx.fpr[0], ctx.gpr[3], ctx.gpr[5]};
}
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A guest call with float arguments in $f12 / $f13 whose answer and v1 land back in the context.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A virtual call whose answer is a float in $f0 (the slot the original then stores with swc1).
float call_virtual_value(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    (void)call_virtual(rt, ctx, object, offset, arguments);
    return ctx.fpr[0];
}
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The `ll/sc` reference-count steps of a counted pointer (single-threaded here: the store always succeeds on the first
// try). Both leave v1 = the word's address and v0 = 1, the successful `sc`; the decrement also leaves a0 = the old value
// and answers whether it was 1 (the count reached zero).
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    put(rt, address, old + 1u);
}
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
// A counted pointer's release: its use count at +4 goes down; on the last use the virtual slot 8 runs, then the weak
// count at +8 and, when that was the last one too, slot 0xC (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// ---- 0x088FC794 / 0x088FCA30: the same constructor compiled twice (only the branch displacements differ) ----
// this = a0, source = a1 (16 bytes: word +0, counted pointer +4, word +8, counted pointer +0xC), other = a2, flag = a3.
// this[0] = the vtable 0x08CC4310; this[1] = a new 0x3C-byte object (func_08B62344, initialised by func_08B28D34);
// this[2..5] = source's four words (the two counted pointers incremented at their +4); this[0x30] = the low byte of a3;
// this[0x18..0x2C] = 0; func_08906A44(this + 0x34, source, other, this + 4); this[0x3C] = 0x08CC5470;
// func_08900A38(this + 0x6C); func_08910FA0(this + 0x528); the pair other->vtable[0x38](other) answers goes to
// this[0x530] / this[0x534]; func_08BC9A34(sp + 8, this, both) fills the counted pointer pair at sp + 8, func_08BC7ED8
// releases its first word, and the second word is released by the shared release (slot 8 / slot 0xC on the last use).
// Then func_089312DC(this[0x530], this[0x534]) is formatted into a 0x40-byte buffer (func_08B3767C) and
// func_08BC0808(this + 0x538, source, buffer, this + 4, 0x10, sp) runs on it; sp + 4's counted pointer is released the
// same way. v0 is left as the last call left it (the original leaves it unset: registered Void).
void construct_holder(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    put(rt, self, 0x08CC4310u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x3Cu});
    (void)call(rt, ctx, 0x08B28D34u, {object});
    put(rt, object + 0x2Cu, 0u);
    store8(rt, object + 0x30u, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x38u, 0u);
    put(rt, self + 4u, object);
    put(rt, self + 8u, word(rt, source));
    const u32 first = word(rt, source + 4u);
    put(rt, self + 0xCu, first);
    if (first != 0u) count_up(rt, ctx, first + 4u);
    put(rt, self + 0x10u, word(rt, source + 8u));
    const u32 second = word(rt, source + 0xCu);
    put(rt, self + 0x14u, second);
    if (second != 0u) count_up(rt, ctx, second + 4u);
    const u32 member = self + 4u;
    store8(rt, self + 0x30u, flag);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);  // the jal's delay slot: before func_08906A44 runs
    (void)call(rt, ctx, 0x08906A44u, {self + 0x34u, source, other, member});
    put(rt, self + 0x3Cu, 0x08CC5470u);
    (void)call(rt, ctx, 0x08900A38u, {self + 0x6Cu});
    (void)call(rt, ctx, 0x08910FA0u, {self + 0x528u});
    const GuestResult pair = call_virtual_full(rt, ctx, other, 0x38u, {other});
    put(rt, self + 0x530u, pair.v0);
    put(rt, self + 0x534u, pair.v1);
    put(rt, self + 0x538u, 0u);
    put(rt, self + 0x53Cu, 0u);
    const u32 list = self + 0x540u;
    put(rt, list + 4u, list);
    put(rt, self + 0x540u, list);  // the jal's delay slot: before func_08BC9A34 runs
    (void)call(rt, ctx, 0x08BC9A34u, {frame.at(8u), self, word(rt, self + 0x530u), word(rt, self + 0x534u)});
    (void)call(rt, ctx, 0x08BC7ED8u, {word(rt, frame.at(8u))});
    release_shared(rt, ctx, word(rt, frame.at(0xCu)));
    const u32 text = call(rt, ctx, 0x089312DCu, {word(rt, self + 0x530u), word(rt, self + 0x534u)});
    (void)call(rt, ctx, 0x08B3767Cu, {frame.at(0x10u), 0x40u, 0x08CA0F4Cu, text});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    (void)call(rt, ctx, 0x08BC0808u, {self + 0x538u, source, frame.at(0x10u), member, 0x10u, frame.at(0u)});
    release_shared(rt, ctx, word(rt, frame.at(4u)));
}

// ---- 0x08AE5D60 ----
// owner = a0, self = a1, flag = a2. self->vtable[0x2C](self) answering bit 0x80 set re-reads the code byte through
// self->vtable[0x34](self) and stores it at self[0x54]; otherwise the byte at self[0x54] is the code. The high nibble
// picks the case, the low one is the argument: 0x80 and 0x90 call func_08AE577C(owner, self, low, 0 / 1); 0xA0 calls
// func_08AE5BA8(self, low); 0xB0 calls func_08AE5878(self, low) and, when it answers 0, restores self[0x48] to the word
// saved before the first call and clears self[0x4C] (answering 0); 0xC0 / 0xD0 / 0xE0 / 0xF0 call func_08AE5B50 /
// func_08AE5BDC / func_08AE5BFC / func_08AE5C60 with (self, low). Anything else: when the low bit of the debug word
// D_08CDFB3C is set it reports through func_08AD83B8(D_08CDFB40, 0x08C9145C, 0x9AA, 0x08C918EC, code); with flag set it
// stores 1 at self[0x55]; then self->vtable[0x34](self). Answers 1 (0 from the 0xB0 case that restored the object).
// The out-of-range path (the code outside [self[0x84], self[0x85]] x [self[0x86], self[0x87]]) repacks the code as
// (code << 16) | (slot0x30(self, 1) << 8) | slot0x30(self, 0) and passes it with the word at
// word(word(self[0x10])[0x10])[8] to func_08AE0CD8, then dispatches as usual.

// ---- 0x088E06E8 ----
// self = a0. func_088DAA84(self) answering 0 returns; a non-zero word at self[0x130] + 0x40 or + 0x44 returns (v0 keeps
// that pointer); and ((self[0x660] - self[0x65C]) >> 4) below func_088DAA8C(self) returns. Otherwise, when self[0x640] is
// non-zero and func_088E5218 accepts it, the entries of self[0xC0] (0x2F8 bytes apart) are walked: with
// func_088E86D0(entry, sp, sp + 4) non-zero, func_088DC180(self[0x130], index, sp[0], sp[1]) runs on it. Then the same
// 0x2F8-byte entries are walked again: for each whose word at +4 is 1 and which func_088E85E8 and func_088E8778(entry,
// signed byte self[0x130][index + 0x58], signed byte self[0x130][index + 0x54]) accept, three calls on self[0x14C]
// (func_088F8D58, func_088F8A84 with the +0x58 byte, func_088F8D58), then slot 0x60 of self[0x148] with (self[0x148],
// index, word(entry + 0x1C) == 1, the third answer, the +0x54 byte, entry[0x2C]); when that third answer is non-zero its
// kind (func_088E85C4) 4 or 5 picks slots 0x10/0x1C with 1, otherwise slot 0x10 with byte 9 of the first answer and slot
// 0x1C with 0, then its bytes at +0xC (1) and +0xB (0) are set and, with self[0x134] non-zero, its slot 0x18 runs with
// (self[0x134], index, the two signed bytes). v0 is the last call's answer.

// ---- 0x089DE324 ----
// self = a0, holder = a1 (a pointer to the object). The bit is (self[0x140] ^ 0x100) >> 8 & 1, i.e. the selector between
// two 3-word vector blocks at self + 0x100 + 12 * bit: begin at +4, end at +8, capacity at +0xC. The object (asserted
// non-null through func_08A5BB7C) counts itself through its slot 0x7C; when that is 0 the vector is emptied (its three
// words moved to sp + 0x18 / 0x1C / 0x20, cleared in place, func_08BF0BF0(old begin, old end, sp) runs and a non-null old
// begin is freed by func_08B35254). Otherwise the vector is resized to that count (func_08BF1080(vector, begin + 8 *
// count) when it shrinks, else func_08BF1768(vector, count - elements, sp + 0x10)) and for every index i < count:
// object->slot0x84(sp + 0xC, object, i) and the object it hands back (sp + 0xC) -> slot0x84(sp + 8, it, 0), its
// slot0x54()'s float goes to entry[0] and func_08A5B9EC(sp + 8) releases it; then (sp + 0xC) -> slot0x84(sp + 4, it, 1),
// that one's slot0x54() float goes to entry[1] and func_08A5B9EC(sp + 4) and func_08A5B9EC(sp + 0xC) release both.
// entry = word(vector) + 8 * i, re-read from the vector each time.

// ---- 0x0897CE9C ----
// self = a0, key = a1, request = a2, params = a3. The stack object at sp + 0x18 (vtable 0x08CCE018, built by
// func_08B1FEB8) and the word at sp + 0x10 (vtable 0x08CCE048, -1 at sp + 0x14) are the query records for the two
// singleton accessors func_08B200F0 / func_08B1F028, both asked through their slot 0x18 with (key, record). A non-zero
// first answer sets the request flags from the word at sp + 0x20 (0x20 unless bits 0x22 are clear, then 0x40 / 0x80 /
// 0x100 for bits 0x11 / 0x44 / 0x88). After the second answer, func_089AA544(request) answering 0 makes func_089AA5A0
// repair it; func_089AA910(request) answering 0, or its answer with bit 0x80 of params[0x138] clear, runs
// func_0897C460(self, key, request, 0, 0) whose non-zero answer is the state (1), anything else 0. Without the first
// answer the function returns that state (v0 = v1 = it). Otherwise func_089AA95C(request, sp + 8, sp + 0xC) fills the two
// floats, a non-zero word at sp + 0x28 is waited out by counting up to it, and while the count at sp + 0x12C is non-zero
// the loop runs: func_08B20078(sp + 0x18, i) whose answer goes to func_089D6378 as a3, a new 0x3C-byte object
// (func_08A5BC20(0x3C, 4)) handed to it as a0, request as a1, params as a2, the flags as t0, 0 as t1 and the two floats
// of sp + 8 / sp + 0xC in f12 / f13, that object's vtable word set to 0x08CC9888, func_089D5E8C(sp + 4, sp) with the
// object at sp + 0, func_0897783C(self, sp + 4) and func_08A5B9EC(sp + 4). The loop leaves 1 as the answer (v1) and
// self[0x17C] = 0xFFFF; v0 = v1 at the end.

} // namespace
} // namespace new_batch_main_218
} // namespace gt::game

#define MAIN218(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_218::name, gt::ReturnKind::kind)


// ===== merged from draft batch 219 (mergedrafts.sh) =====
// Main-session batch 219 (unverified drafts): four functions of 162-169 instructions, written by hand from
// `tools.disasm` as structured C (named locals, `G[n]` only at the call boundary). The role words in the comments
// describe access shapes; none is a game name.
//
// Input shapes for the synthetic gate: /tmp/claude-1000/shapes_main219.txt (one line per address).
//
// Deliberately not attempted here, because the asm could not be read back with confidence yet:
//   0x089DEBD4  builds/clears a vector of 8-byte pairs through 0x08BF1080 / 0x08BF1768 and swaps three of its words
//   0x08B30660  dynamic stack frame (`subu sp, sp, v0`) plus `swl`/`swr` unaligned argument stores
//   0x08C51058  red-black-tree descent whose byte-compare loops share their exits with the walk
//   0x088CA2BC  nine arguments, three virtual calls and two stack records threaded through all of them
//   0x088FA60C  a four-float pair handed on in registers through 0x08BBBE54, whose sources the asm leaves open
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_219 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr float kHalfPi = std::bit_cast<float>(0x3FC90FDBu);  // the angle the easing helper multiplies by
// The messages the value-object helpers take in a0 when a pointer they were given is null.
constexpr u32 kValueMessage1 = 0x08CA2878u;
constexpr u32 kValueMessage2 = 0x08CA2880u;
constexpr u32 kHolderMessage = 0x08CA74F8u;
constexpr u32 kArrayMessage = 0x08CA752Cu;
// The value-object API: func_08A5BAD8(dst, word) moves a value, func_08A5B9EC(value) drops one.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;

// A guest call with the arguments in a0-a3 / t0-t3 and f12-f19; v0, v1 and f0 hold the callee's results afterwards,
// as the next instruction of the original sees them.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(obj); lw v0, slot(v1); jalr v0`: v0 is the target while the callee starts.
u32 call_method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments).v0;
}
// `lw v0, 0(obj); lw v1, slot(v0); jalr v1`: v0 still holds the vtable while the callee starts.
u32 call_method_table(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call(rt, ctx, ctx.gpr[3], arguments).v0;
}
inline u32 load8u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 load16s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// One element of the library's array of value objects: func_08A87EEC(temporary, f12) builds a float value at
// `temporary`, func_08A5BAD8 moves it into the array's table slot (word(array->+0x14) + 4 * index) unless that slot
// already is the temporary, and the temporary is dropped afterwards.
void store_value(Runtime &rt, AllegrexContext &ctx, u32 array, u32 index, u32 temporary, float value) {
    const u32 slot = word(rt, word(rt, array) + 0x14u) + index * 4u;
    call(rt, ctx, 0x08A87EECu, {temporary}, {value});
    if (slot != temporary) call(rt, ctx, kAssign, {slot, word(rt, temporary)});
    call(rt, ctx, kDestroy, {temporary});
}

// 0x08AD2438 (a0 = animator, a1 = a value handed to the callbacks, f13 = a progress in 0..1): the eased progress
// (the sine of the clamped progress times pi/2) scales the parameters of every node of the list at +0x2A4, or, when it
// is not positive, clears those nodes' values. Each node is 124 bytes at list + 12 + 124 * index; the index of the next
// node is the halfword at +0xE (negative ends the walk).

// 0x0896E0EC (a0 = the four-element array to fill, a1 = the object's type tag, a2 = mode, a3 = a source array):
// mode 0 makes an object of the tag, asks it for four floats (0x0896B260) and stores them into the array; mode 1 takes
// the floats from the four objects of the array built by func_08A98674 and hands them to the object (0x0896B324);
// any other mode does nothing. The object is destroyed at the end either way.

// 0x089DC564 (a0 = the four-element array to fill, a1 = the object's type tag, a2 = mode, a3 = a pointer to the source
// object): mode 0 makes an object of the tag, takes the four floats at +0x150 of what 0x089DA8FC answers and stores
// them; mode 1 asks *(a3) for a count (virtual slot 0x7C) and then, for each index up to four, the object slot 0x84
// builds (f(a0 = scratch, a1 = source, a2 = index)), whose virtual slot 0x54 gives the float. The array then goes to
// the object (0x089DB5CC). The object is destroyed at the end either way.

// 0x08C6FA80 (a0 = this, a1 = the sink): a writer-shaped object. The setup helper (0x08C55FDC) either answers a
// non-zero byte at frame +0, which takes the early path that just refreshes a flag word through 0x08C54CFC, or leaves
// the main path: the sink gets its own setup (0x08C74B68), a cursor is opened over the +0x6C block (0x08B5C450), a
// translation table is fetched (0x08B64C80) and closed again (0x08B5D34C), and then the writer's stream object at
// +0x78 is read character by character into an 128-byte buffer, skipping the codes the table marks with bit 3 and
// flushing every 128 bytes through 0x08C75AF8. v0 = this.

} // namespace
} // namespace new_batch_main_219
} // namespace gt::game

#define NEW219(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_219::name, gt::ReturnKind::kind)

// ===== merged from draft batch 220 (mergedrafts.sh) =====
// New batch main-220 (draft, unverified). Structured C from tools.disasm; four functions of the eight listed.
//
// Skipped (not drafted; each needs a decision the asm alone doesn't settle, not a guess):
//  - 0x089DC808, 0x089BAF40, 0x0881E0AC: std::list / std::vector manipulation inlined into the body (node relinking,
//    reference-counted element release, inlined push_back, temporaries on the frame that the callees at 0x08A5BAD8 /
//    0x08A5B9EC / 0x08A87EEC / 0x089DB3B4 fill), whose exact memory shape has to be read from those helpers first.
//  - 0x08AC48D0: 170 instructions of compiler-generated 64-bit comparisons (`slt`/`sltu` pairs, `ins`, `movn`) over the
//    words at +0x120..+0x134 selecting between stack slots; the asm never names the source operation, so the draft would
//    be a register-level transcription rather than structured C.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15):
// `call_set` / `call_setf` write them to ctx like the original does. Call results stay in v0 / v1 / f0 the way the
// recompiled callee leaves them (`call_keep`), because a callee that never writes v0 hands the caller's value on. The
// delay slot of a `jal` runs BEFORE the call; a likely branch's delay slot only when the branch is taken, the delay
// slot of a non-likely branch on both paths. v0 is set where the original sets it (including the paths that return the
// value the caller passed in). The dead stack is not reproduced, the frames that callees read are (GuestFrame, the
// original prologue's size).
//
// tools.sp_loads reports six `lw $s0/$s1` from the frame for func_08863340: they belong to the function that follows it
// (0x08863348), which the tool's range for a `j`-only stub swallows — this function is two instructions, `j 0x0886309C`
// and its delay slot.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_220 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 as the callee left them: what the next instruction of the original sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A call whose a0-a3 / t0-t3 the original sets before the jal.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame and restores
// them before it returns or tail-calls, and the harness compares them.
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
// A floating-point register as it was at entry (the callee-saved $f20 / $f21).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A record copied word by word into the frame (the original's straight-line `lwc1` / `swc1` pairs).
inline void copy_words(Runtime &rt, u32 destination, u32 source, unsigned words) {
    for (unsigned i = 0; i < words; ++i) put(rt, destination + 4u * i, word(rt, source + 4u * i));
}

// 0x08863340 (a0 = object): the whole body is `j 0x0886309C` with `lw $a0, 0x0($a0)` in the delay slot, so the word at
// +0 of the object becomes the callee's a0. v0 is left alone.

// 0x0891EE68 (a0 = output, a1 = state object, a2 = byte flag): a three-state timer on word(a1 + 0x21C).
//  - state 0: with a non-negative word(a1 + 0x224) the fraction is value(a1 + 0x218) / 180, otherwise the word at +0x224
//    is cleared, a random number is drawn (2 x 0x08B1EFF8(0x08B1ED60(0x08CF28A8)), truncated to a word) into
//    word(a1 + 0x228) — replaced by 1 when the flag byte is set — and the value is reloaded; then, at 180 or above, the
//    word at +0x224 is cleared, the one at +0x220 zeroed and the state word +0x21C advanced; the word at +0x224 is
//    cleared on both paths.
//  - state 1: byte +0xC0 and word +0x220 are set to 1 when +0x220 was zero; fraction = (value - 180) / 120, and at 300
//    or above the state becomes 2 with +0x220 cleared.
//  - state 2: the same with 1 when +0x220 was zero, fraction = (value - 300) / 180, and at 480 or above
//    0x089281E4(word(a1 + 0x1E0), 3) runs and the state becomes 3 with +0x220 cleared.
//  - any other state: fraction = 0.
// The fraction is clamped to 1 at the top, and the table word(a1 + 0x228) picks the base (1 -> 0x08CF22A4, else
// 0x08CF237C); the 0x48-byte record word(a1 + 0x224) records in is copied to the frame and 0x0891E2A8(output, state
// object, frame, fraction) runs. v0 = output.

// 0x08AD28A8 (a0 = object, a1 = entry): refreshes the entry's geometry from the object's field at +4 and hands three
// numbers to the entry's virtual slot 0xC. The object's virtual slot 8 runs first (a1 = 0, f12 = field[0x54]); the
// entry's +0x10 receives field[0x50] and its +0x14 the float 0x08AD11E4(object + 0x210, object + 0x234, field + 0x20,
// field + 0x2C) answers. 0x08B4AA68(frame, field + 0x20, object + 0x210) fills the frame's vector, whose
// (frame[0xC], frame[0x14]) is turned into an angle in quarter turns (0x08B4A430 with the sign of the negated second
// component, flipped to its absolute value when byte object[0x27A] is zero, times 0x3F22F983) into the entry's +0x18.
// The first slot 0xC call gets field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C] when it is below
// that limit; then the value 0x08AD23E4(object, f12 = max(that ramp with field[0x70] as answer, f13 = object[0x260]),
// scaled by object[0x244], goes to slot 0xC with a1 = 1.

// 0x088EFD54 (a0 = self, a1 = element word, a2 = unused key word, a3 = index): with the index inside the signed byte
// table at [self + 0xD4] and its byte non-zero, drives the entry the object at [self + 4] keeps for that index through
// 0x088F0F24(entry, object, index, word, flag). 0x088DD0E4(object, index) < 0 or byte self[0x24] != 1 returns; the word
// argument only drives 0x088F0F24 when the index is 3..5 and the table byte is -1, where the entry is taken from
// [self + 0xCC][8] and its threshold at +0x14 is compared with a fractional part computed from the object's +0xC
// virtual slot 0x5C object (its byte +0x19 in tens) and the +0xC object's virtual slot 0x14 (a float). v0 is the word
// the original has in it on that path.
void func_088EFD54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const s32 index = static_cast<s32>(ctx.gpr[7]);
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    if (index < 0) return;  // v0 untouched
    const u32 table = self + 0xD4u;
    if (!(index < static_cast<s32>(word(rt, table + 4u)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 byte_address = word(rt, table) + static_cast<u32>(index);
    if (signed_byte(rt, byte_address) == 0) {
        ctx.gpr[2] = byte_address;
        return;
    }
    const u32 object = word(rt, self + 4u);
    const u32 holder = self + 4u;  // the asm's $s5: the members at +4, +8 and +0xC
    const u32 upper = word(rt, call_set(rt, ctx, 0x088DF13Cu, {object, static_cast<u32>(index)}) + 0x14u);
    const u32 lower = word(rt, call_set(rt, ctx, 0x088DF13Cu, {object, static_cast<u32>(index)}) + 0x18u);
    put(rt, frame.at(0u), static_cast<s32>(upper) < 1 ? 1u : 0u);
    const u32 accepted = call_set(rt, ctx, 0x088DD0E4u, {object, static_cast<u32>(index)});
    if (accepted != 0u) return;  // v0 = the callee's answer
    if (byte_u(rt, self + 0x24u) != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 owner = word(rt, holder);
    if (owner == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (static_cast<u32>(value - 3u) >= 3u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (signed_byte(rt, byte_address) != -1) {
        ctx.gpr[2] = byte_address;
        return;
    }
    // The fractional part: tens of the slot-0x5C object's byte +0x19 against the slot-0x14 float, or FLT_MAX.
    float adjustment = std::bit_cast<float>(0x7F7FFFFFu);
    const u32 first = word(rt, holder + 8u);
    const u32 second = word(rt, holder + 4u);
    if (first != 0u && second != 0u) {
        const u32 described = call_indirect(rt, ctx, word(rt, word(rt, first) + 0x5Cu), {first, 0u});
        if (described != 0u) {
            const float span = static_cast<float>(-static_cast<s32>(byte_u(rt, described + 0x19u) * 10u));
            const float answer = call_indirect(rt, ctx, word(rt, word(rt, second) + 0x14u), {second}, {}).f0;
            if (answer < span) {
                adjustment = span - psp_mul(answer, static_cast<float>(ctx.fpu_float_to_word(span / answer, 1u)));
            } else if (span < 0.0f) {
                const float sum = span + answer;
                adjustment =
                    sum - psp_mul(answer, static_cast<float>(ctx.fpu_float_to_word(span / answer, 1u)));
            }
        }
    }
    // The visibility flag: 0 when the table's threshold is below the fractional part.
    const u32 array = word(rt, self + 0xCCu);
    u32 visible = 0u;
    if (!(static_cast<s32>(lower) < static_cast<s32>(upper))) {
        const float threshold = float_at(rt, word(rt, array) + static_cast<u32>(index) * 84u + 0x14u);
        visible = threshold < adjustment ? 0u : 1u;
    }
    const u32 entry = word(rt, array + 8u) + (static_cast<u32>(index) << 3);
    if (word(rt, frame.at(0u)) == 0u && visible == 0u) {
        tail_call(ctx, 0x088F0F24u, {entry, owner, static_cast<u32>(index), value, 0u});
        return;
    }
    (void)call_set(rt, ctx, 0x088F0F24u, {entry, owner, static_cast<u32>(index), value, 1u});
    if (word(rt, frame.at(0u)) != 0u) {
        ctx.gpr[2] = word(rt, frame.at(0u));
        return;
    }
    const u32 renewed = word(rt, word(rt, self + 0xCCu) + 8u) + (static_cast<u32>(index) << 3);
    tail_call(ctx, 0x088F0F24u, {renewed, owner, static_cast<u32>(index), value, 0u});
}

} // namespace
} // namespace new_batch_main_220
} // namespace gt::game

GT_DECOMP(0x088EFD54u, gt::game::new_batch_main_220::func_088EFD54, gt::ReturnKind::Word);
