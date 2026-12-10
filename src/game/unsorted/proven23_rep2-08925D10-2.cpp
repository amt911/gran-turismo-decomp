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
namespace new_batch_main_215_p23 {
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
void func_08925D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 in_a1 = ctx.gpr[5];
    const u32 in_a2 = ctx.gpr[6];
    const u32 in_a3 = ctx.gpr[7];
    u32 live_a1 = in_a1;
    u32 live_a2 = in_a2;
    GuestFrame frame(ctx, 0x10u);
    const auto record_index = [&] { return word(rt, self + 4u) + word(rt, self + 0xCu) * 0x268u; };
    // A virtual query: the object's vtable slot with (object, argument). call_slot_keep keeps f0 as the callee
    // leaves it (the exit's f0 is the last callee's), and the callee starts with v0 = the slot. The asm reloads v1
    // after every query, so only v0 (the answer) is read here.
    const auto query = [&](u32 slot, u32 argument) {
        return call_slot_keep(rt, ctx, self, slot, {self, argument, live_a2, in_a3}).v0 != 0u;
    };
    if (record_index() == 0u) {
        // The asm returns with v0 still holding the self[+4] word it loaded first, and v1 holding self[+0xC]
        // (loaded before its madd, which writes no GPR).
        ctx.gpr[2] = word(rt, self + 4u);
        ctx.gpr[3] = word(rt, self + 0xCu);
        return;
    }
    put(rt, self + 0x14u, word(rt, self + 0x10u));
    const u32 first_field = word(rt, call(rt, ctx, 0x0892BB10u, {record_index(), live_a1, live_a2, in_a3}) + 0x28u);
    live_a1 = first_field;
    live_a2 = word(rt, self + 0xCu);  // reloaded after the first call (`lw a2, 0xC(s0)`)
    put(rt, self + 0x10u, first_field);
    put(rt, self + 0x18u, first_field & ~word(rt, self + 0x14u));
    const u32 seconds = call(rt, ctx, 0x0892BB10u, {record_index(), live_a1, live_a2, in_a3});
    put_float(rt, self + 0x1Cu, call_keep(rt, ctx, 0x089299C8u, {seconds + 0x2Cu, live_a1, live_a2, in_a3}).f0);
    const u32 thirds = call(rt, ctx, 0x0892BB10u, {record_index(), live_a1, live_a2, in_a3});
    put_float(rt, self + 0x20u, call_keep(rt, ctx, 0x089299D0u, {thirds + 0x2Cu, live_a1, live_a2, in_a3}).f0);
    put(rt, self + 0x28u, word(rt, self + 0x24u));
    const u32 fourth_field = word(rt, call(rt, ctx, 0x0892BB10u, {record_index(), live_a1, live_a2, in_a3}) + 0x24u);
    put(rt, self + 0x2Cu, fourth_field & ~word(rt, self + 0x28u));
    put(rt, self + 0x34u, word(rt, self + 0x30u));
    put(rt, self + 0x24u, fourth_field);
    put(rt, self + 0x30u, 0u);
    if (word(rt, self + 8u) == 0u) {
        if (query(0x18u, 1u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 1u);
        if (query(0x18u, 2u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 2u);
        if (query(0x18u, 0x20u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 4u);
        const u32 flags = word(rt, self + 0x30u);
        if ((flags & 6u) == 0u) {
            if (query(0x18u, 4u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 8u);
            if (query(0x18u, 8u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 0x10u);
        }
    } else {
        if (query(0x28u, 8u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 1u);
        if (query(0x1Cu, 0x12u)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 2u);
        if (query(0x28u, 0xAu)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 0x20u);
        if (query(0x28u, 0xCu)) put(rt, self + 0x30u, word(rt, self + 0x30u) | 0x80u);
    }
    // v1 is the flags word on every path that reaches the end (the asm's last reload of it).
    ctx.gpr[3] = word(rt, self + 0x30u);
    ctx.gpr[2] = word(rt, self + 0x30u) & ~word(rt, self + 0x34u);
    put(rt, self + 0x38u, ctx.gpr[2]);
}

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
} // namespace new_batch_main_215_p23
} // namespace gt::game

#define NEW215(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_215_p23::name, gt::ReturnKind::kind)
NEW215(0x08925D10u, func_08925D10, Word);
