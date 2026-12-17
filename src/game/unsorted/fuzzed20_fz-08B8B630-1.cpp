// Main-session batch 197: structured C from tools.disasm, one function at a time.
//
// Each function is written by hand from its own instructions: named locals, guest memory through the hot helpers, G[n] only at a
// call boundary. Callee-saved registers are never written (the original restores them before it returns or tail-calls), so there is
// no SavedRegs. The delay slot of a jal/jalr runs BEFORE the call, a bnel/beql/bgtzl/blezl delay slot only when the branch is taken,
// the delay slot of a plain branch on both paths. v0 (and v1/f0 where a caller could read them) is left as the original leaves it on
// every path. Frames reproduce the original's `addiu $sp, $sp, -N`.
//
// Skipped on purpose (unsure / not comparable): 0x08B754C4, 0x08B75710, 0x08B75B04 build a frame and then return through
// `addu $sp, $sp, $v1` with a restored $ra from the frame (setjmp/longjmp-shaped: the saved return address is reloaded from the
// frame), and the synthetic harness cannot compare those.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_197_f20 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call keeping v0 / v1 / f0 as the callee left them (a callee that writes no v0 hands the caller's own v0 on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The string-block release the SDK's string class uses (0x08B60804 / 0x08B8542C): a block whose header is the static 0x08D74FD0 stays.
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block, u32 flag) {
    const u32 header = block - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, flag});
}

// --- 0x08B51BF8: the next path segment of a character lexer ---------------------------------------------------------------
// The lexer at this + 0xC20 (0x08B51EE8 advances it: text at +0x18, length at +0x1C, position at +0x20, current character at +8,
// a has-character flag at +0xC, an ASCII flag at +0x10). 0x08B51F38 answers the current character entry (lexer + 4), or 0 at the end.
// The 0x800-byte buffer at this + 0x20 accumulates the characters of one segment; this + 0x18 holds its kind and this + 0x1C its
// length. A '"' toggles the quoted state and is copied like any other character; a '>' outside quotes ends the segment, and when the
// character copied before it was a '/' the segment is closed by a zero byte and the kind becomes 3.

// --- 0x08B8B630: std::__push_heap over 24-byte elements -------------------------------------------------------------------
// Element = {two words at +0 and +4, a vector of u16 at +8 (begin / end at +8 / +0xC, compared by 0x08B8A72C)}. a0 = base, a1 = hole
// index, a2 = top index, a3 = the value; the parent index is (hole - 1) / 2 (signed), and 0x08B8AD88 assigns the vector member. The
// loop moves the parent down while parent < value and stops at the top index, then puts the value into the hole. That last assignment
// is the original's `j 0x08B8AD88` (the epilogue sits in its delay slot), so the frame is closed and the function tail-calls it; only
// a value that already lies in the hole's slot skips the assignment and answers the value's first word.
void func_08B8B630(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 top = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    u32 hole = ctx.gpr[5];
    u32 tail_destination = 0u;
    u32 tail_source = 0u;
    bool tail = false;
    u32 left_a2 = ctx.gpr[6];  // a2/a3 as the original leaves them for the tail call (entry values until the loop sets them)
    u32 left_a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x30u);
        s32 parent = static_cast<s32>(hole - 1u) / 2;
        const auto slot = [&](u32 index) { return base + index * 24u; };
        const auto assign_vector = [&](u32 destination, u32 source) {
            if (destination != source) ctx.gpr[2] = call(rt, ctx, 0x08B8AD88u, {destination, source, destination, destination - 8u});  // a2/a3 from 0x08B8B704/08
        };
        // Returns true when the assignment is the function's tail call (the addresses differ).
        const auto place_value = [&]() -> bool {
            const u32 first = word(rt, value);
            const u32 second = word(rt, value + 4u);
            put(rt, slot(hole), first);
            put(rt, slot(hole) + 4u, second);
            ctx.gpr[2] = first;
            tail_destination = slot(hole) + 8u;
            tail_source = value + 8u;
            return tail_destination != tail_source;
        };
        bool done = false;
        if (static_cast<s32>(top) >= static_cast<s32>(hole)) {
            tail = place_value();
            done = true;
        }
        while (!done) {
            const u32 parent_slot = slot(static_cast<u32>(parent));
            const bool parent_less = call(rt, ctx, 0x08B8A72Cu,
                                          {word(rt, parent_slot + 8u), word(rt, parent_slot + 0xCu), word(rt, value + 8u),
                                           word(rt, value + 0xCu)}) != 0u;
            left_a2 = slot(hole) + 8u;  // 0x08B8B708 (a2) and 0x08B8B704 (a3), after the compare
            left_a3 = slot(hole);
            if (!parent_less) {
                tail = place_value();
                break;
            }
            const u32 parent_first = word(rt, parent_slot);
            const u32 parent_second = word(rt, parent_slot + 4u);
            put(rt, slot(hole), parent_first);
            put(rt, slot(hole) + 4u, parent_second);
            assign_vector(slot(hole) + 8u, parent_slot + 8u);
            hole = static_cast<u32>(parent);
            if (static_cast<s32>(top) >= static_cast<s32>(hole)) {
                tail = place_value();
                break;
            }
            parent = static_cast<s32>(hole - 1u) / 2;
        }
    }
    if (tail) tail_call(ctx, 0x08B8AD88u, {tail_destination, tail_source, left_a2, left_a3});
}

// --- 0x08BF9C34: merge of two ranges of 8-byte elements, backwards ---------------------------------------------------------
// a0 / a1 = first range [begin, end), a2 / a3 = second range, t0 = one past the destination; v0 = the new start. An element is two
// words; its key is the signed word at +0x134 of the object its first word points at. Equal keys compare the elements' second words
// (signed) and the larger one goes first, so the merge runs from the highest key down.
namespace {
void copy_elements_backward(Runtime &rt, u32 end, u32 destination, s32 count) {
    for (s32 i = 0; i < count; ++i) {
        end -= 8u;
        const u32 first = word(rt, end);
        const u32 second = word(rt, end + 4u);
        destination -= 8u;
        put(rt, destination, first);
        put(rt, destination + 4u, second);
    }
}
} // namespace

// --- 0x08916AC0: the pad status bits of an object written into a flag block -----------------------------------------------
// a0 = this, a1 = object, a2 = a byte. The virtual at +0x5C of the object's vtable answers a status word: bit 0x400 disables and so
// does a zero byte. The virtual at +0x50 answers a flag word whose bits 1, 4, 8, 0x10, 0x20 are written as the five values 2, 7, 3,
// 0xA, 0xB of the block at this + 4 (0x0890B030), then 0x0890AEAC gets (enabled, status & 1) and 0x0890B014's answer for index 2 goes
// to the byte at this + 0x15.

// --- 0x08B40514: reload a 0x230-byte parameter block into this ------------------------------------------------------------
// a0 = this, a1 = the block. The virtual at +0x9C of *this gates the whole thing; then, when the byte at block + 4 is set, the
// virtual at +0x54 of the object at this + 0xB0 is asked for (0x4E9B, 0, 1) and a negative answer aborts. The 0x348 bytes at
// this + 0x990 are cleared, the words at block + 5 (0x20 bytes) go to this + 0x998 and the 0x200 bytes at block + 0x25 to
// this + 0x9B8; the halfword at block + 0x22C becomes this + 0xBCE and 1 this + 0xBD0. Then this + 0x12C is locked, 0x08B402E4
// runs on (this, this + 0xBB8, -1, 1, 0), unlocked again, and the bytes at this + 0xB6, +0xB7, +0xBA become 1 with this + 0x93C = 0.
// --- 0x0884F138: copy a 0x80-byte message of a named object ---------------------------------------------------------------
// a0 = the destination string, a1 = passed on to 0x0884D660 (the string constructor's source), a2 = a signed count, a3 = a pointer to
// the object pointer. The string looked up in 0x0884D660 is released right after 0x0884D3D8 takes the message object out of it.
// With a positive count the object's virtual +0xC is asked into this frame's +0x10 and 0x08B7C830 copies 0x80 bytes from the buffer
// 0x08896FB0 answers to it; otherwise 0x08B85EB8 / 0x08A6D2D4 rebuild the destination. Each temporary block is released the SDK way.

// --- 0x088F024C: whether a table row's flag applies to a (row, column) key -------------------------------------------------
// a0 = this, a1 = a pointer to a two-word key. Every word at this + 4 .. +0x1C must be set, the byte at +0x24 must be set and the
// word at +0xE8 must not be zero; then the two checks 0x088D9CCC and 0x088DAA84 must answer 0 and non-zero. The row word of the key
// indexes the table object at this + 0xCC (row count at +4), the second word of the key is a column; a valid column answers 1 and a
// row whose byte in the array at this + 0xD4 is zero answers the array address. 0x088F12C0 then answers how many 8-byte entries at
// the table base + row * 84 + 4 to hand to 0x088EFD54.

// --- 0x08AAC96C: compare a named string with the one held by an object, then its table row ---------------------------------
// a0 = this, a1 = a pointer to the object pointer. The object's size word sits at -0xC of it. 0x08B85EB8 builds the temporary string
// for the name 0x08CB3374; 0x08B36170 compares both with the shorter of the two sizes and the first difference (or the size gap)
// decides. A zero result answers 1 without touching the this-side tables; otherwise this + 0x84 is locked, 0x08B88F44 copies the
// object into the frame, 0x08B29E88 builds the row handle, 0x08C34FE8 looks it up among the entries at this + 0x68 and the answer is
// whether it differs from the word at this + 0x6C. v0 = that answer (1 when the strings are equal).

// --- 0x089372C8: the largest low word of nine table entries read as a 64-bit value -----------------------------------------
// a0 = unused here, a1 = a name, a2 = a second key. Each of the nine words from 0x08CDDE0C to 0x08CDDE30 builds a temporary: a
// string from (a1, table word, a2), 0x08B0CE58 on this frame's +0x40, then 0x08B0EC60 into +0x180 whose block (0x30 bytes in
// 0x10-byte steps plus three words, as the original copies it) is moved to the frame and back onto +0x40. The 64-bit value at +0x50
// then wins when its high word is positive, or when it is zero and the low word is larger than the best so far. v0 = the best low
// word.
namespace {
void copy_block(Runtime &rt, u32 source, u32 destination) {
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        for (u32 inner = 0u; inner != 0x10u; inner += 4u)
            put(rt, destination + offset + inner, word(rt, source + offset + inner));
    }
    for (u32 offset = 0u; offset != 0xCu; offset += 4u)
        put(rt, destination + 0x30u + offset, word(rt, source + 0x30u + offset));
}
} // namespace

// --- 0x08B67C70: a converted float through the state at 0x08C96698 ---------------------------------------------------------
// f12 = the value. 0x08B6BE8C converts it and that is the answer when the state is -1; otherwise the state must pass 0x08B6EC94 for
// the converted value and for the incoming one, and the buffer 0x08B70F28 answers goes twice into the frame. The word pair at
// 0x08C96690 / 0x08C96694 (the low word's sign flipped when the incoming value is not positive) or, for state 0, 0x08CB6630 /
// 0x08CB6634 and 0x08CB6638 / 0x08CB663C go to the frame's +0x18. For state 2 the error 0x22 is stored through 0x08B77D40 first.
// 0x08B6E524 either accepts the pair or rejects it (then the frame's word +0x20 is stored through 0x08B77D40, if set) and
// 0x08B71EC8 answers the pair as a float; f0 = that answer (or the converted value on the early returns).
// --- 0x08C77F9C: read up to a count of bytes through a stream object ------------------------------------------------------
// a0 = the stream, a1 = the destination, a2 = the count. Without the stream object at +0x90, or when its virtual +0x18 answers zero,
// or without the flag 0x10 at +0x2C, or when the byte at +0x81 is set, the plain reader 0x08C73160 does the work. Otherwise the
// window at +0x10..+0x18 is examined: its limit is the smaller of the remaining window (the byte at +0x82 and the block size at
// +0x7C adjust it) and 0x400, and a count below that falls back to the plain reader too; 0x08B617E4 reads into the window and a
// short read answers the bytes read beyond the window. A full read moves the window (the position at +0x78, and with flag 0x10
// either a span from +0x7C or zeros) and answers the count.
// --- 0x08832E2C: build a 0x14C-byte string block from a key and a converted value -----------------------------------------
// a0 = the destination string, a1 = the key string, a2 = a signed count, a3 = a pointer to the object pointer. A positive count has
// the object's virtual +0x3C converted first. The temporary built by 0x088297A8 (from a1) is released through 0x08A5B9EC after
// 0x088294D0 / 0x0885EE58 turn it into a source block; 0x08B62344 allocates 0x14C bytes (cleared by 0x08B36018) and the 0x14C bytes
// 0x088936F8 answers are copied into it. 0x088221F4 builds a second temporary key whose block 0x08A52AB8 formats with 0x08829350 into
// this frame's +0; the destination takes it when it is not already that frame slot. Both temporaries are released last.
} // namespace
} // namespace new_batch_main_197_f20
} // namespace gt::game

#define NEW197(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_197_f20::name, gt::ReturnKind::kind)
NEW197(0x08B8B630u, func_08B8B630, Word);
