// New batch, main session 60: 80 functions of 420-500 bytes the recompiler emitted, none decompiled before, written by hand as
// structured C from `tools.disasm` (draft: verified later by the synthetic gate). Locals are named after what the asm does with
// them; G[n] appears only at the call boundary. v0 is left as the original leaves it on every exit path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_60_p45 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// `lw v0, (object); lw t9, slot(v0); jalr t9`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments, floats);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
float float_bits(u32 bits) { return std::bit_cast<float>(bits); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// trunc.w.s
s32 truncate(AllegrexContext &ctx, float value) { return static_cast<s32>(ctx.fpu_float_to_word(value, 1u)); }

// 0x0893B824 (a0 = object, a1 = mode 0/1/other, a2, f12 = value): scales the value by the mode (0: divided by the float at
// word(+0xC)+0x68, 1: times 100), truncates it, sets the byte at +0x74E of the record at word(+8) to 13 when it is too large
// (>= 4 for mode 0, >= 40 for mode 1) and calls 0x0893B6EC when the byte at +0x74A is below 13; the value times 0x38D1B717 (capped
// at 1.0) goes to +0x744 when it is at least 0.2 and above the stored one (or none is stored); v0 = 0x18 then.

// 0x08B5CE18 (a0 = this, a1 = source, a2): copies a table object: this+0 = a2, +8 = the count (source +8); two arrays of `count`
// words (source +4 and +0xC, allocated with 0x08B6461C) hold the same pointers, each non-null one counted with 0x08B6085C(p + 4, 1);
// then +0x10 is a block of 6 words (zero) whose strings (source +0x10) are copied with 0x08B35F60 / 0x08B6461C / 0x08B79A88 until
// the first null one. v0 = what the last call or the null test left (see the two exits).

// 0x08B7721C (a0 = a size, a1 = output): looks the size up in the descending list of blocks at 0x08D72CF4 (the first block whose word
// +0 is <= the size, 0x08B76AC0 takes the entry), and when that fails moves blocks of the list at 0x08D72CF8 into the first one,
// kept sorted by word +0 (descending), until 0x08B76AC0 answers. The entry found gets 0x08C7A8A8(word 0x08D72CEC) and, when it
// exists, two words go to the output and 0x08B75EDC / 0x08B75DA0 copy its data; v0 = the entry (0 when none).

// 0x089275B0 (a0 = object, a1 = list): picks the next entry of the list `a1` for the object: the position is the one 0x088DA1C8 answers
// for 0x089275A8(object), moved by the sum of two virtual answers (slot 0x28 of two members of 0x089273D8(object), arguments 1 and 2:
// -1 / +1) and wrapped into [0, count-1], and moved on while 0x088E1ADC refuses the entry; when the position changed
// the entry is handed to 0x08927440 and the byte at +0x1FC5 becomes 1. v0 = 1 when it changed, else 0.

// 0x0892B268 (a0 = vector of byte pairs (begin, end), a1, a2 = parameters): stores 0.1f at (a2 + 0x2C) + 4; when a pair of type 0x10
// has a later pair with the same value class (0x0892B240) and a non-zero type, stores 0.5f there instead; then calls
// 0x0892AE14 once per pair with a block of (2, 0x20) on the frame, the pair's index (0x08B21590) looking up a halfword in one of two
// tables (type 1 reads the signed table negated, unless the halfword at a2 + 4 is set, which skips the call).
// v0 = a2 + 0x2C for an empty vector, else the end word read last.

// 0x08991140 and 0x089912E8 (a0 = this): the same destructor. Stores two vtable words, takes a string slot of the frame (0x08A399C0 with 0x08CF6ED8), hands
// it to the member at +0x12C (0x08A5BAD8), releases the 128 shared strings of the array at +0x228 (0x08B60804 / 0x08B8542C) unless
// their header is the shared empty one at 0x08D74FD0, frees the two arrays at +0x214 and +0x1FC (0x08BEEA84 / 0x08A5BC54), releases the
// string at +0x160 the same way and ends with 0x0897D548(this + 0x130), 0x08A5B9EC(this + 0x12C) and 0x08995714(this).
void destroy_with_arrays(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 member = self + 0x12Cu;
    const u32 slot = frame.at(4u);
    put(rt, self, 0x08CCC840u);
    put(rt, self + 0x38u, 0x08CCCA9Cu);
    call(rt, ctx, 0x08A399C0u, {slot, 0x08CF6ED8u});
    const u32 text = word(rt, slot);
    if (member != slot) call(rt, ctx, 0x08A5BAD8u, {member, text});
    const u32 table = self + 0x228u;
    call(rt, ctx, 0x08A5B9ECu, {slot});
    if (table != 0u && table != self + 0x428u) {
        u32 end = self + 0x428u;
        u32 cursor;
        do {
            cursor = end - 4u;
            const u32 item = word(rt, cursor);
            const u32 header = item - 0xCu;
            if (kEmptyString != header) {
                const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {item - 4u, 0xFFFFFFFFu}));
                if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(3u)});
            }
            end = cursor;
        } while (table != cursor);
    }
    const u32 reference = self + 0x130u;
    put(rt, reference, 0x08CCE158u);
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x214u), word(rt, self + 0x218u), frame.at(2u)});
    {
        const u32 base = word(rt, self + 0x214u);
        const u32 size = static_cast<u32>((static_cast<s32>(word(rt, self + 0x21Cu) - base)) >> 2);
        if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, size << 2, 4u});
    }
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1FCu), word(rt, self + 0x200u), frame.at(1u)});
    {
        const u32 base = word(rt, self + 0x1FCu);
        const u32 size = static_cast<u32>((static_cast<s32>(word(rt, self + 0x204u) - base)) >> 2);
        if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, size << 2, 4u});
    }
    const u32 string = word(rt, self + 0x160u);
    const u32 header = string - 0xCu;
    if (kEmptyString != header) {
        const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x0897D548u, {reference});
    call(rt, ctx, 0x08A5B9ECu, {member});
    call(rt, ctx, 0x08995714u, {self});
}

// A vector member (begin, end, capacity words at `offset`): `release(begin, end, scratch)` is called and the storage freed when
// it was allocated, as 0x08A5BC54(begin, bytes, 4) with the capacity in words rounded to whole words.
void release_vector(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 offset, u32 release, u32 scratch) {
    call(rt, ctx, release, {word(rt, self + offset), word(rt, self + offset + 4u), frame.at(scratch)});
    const u32 base = word(rt, self + offset);
    const u32 words = static_cast<u32>(static_cast<s32>(word(rt, self + offset + 8u) - base) >> 2);
    if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, words << 2, 4u});
}

// 0x089AE074 and 0x089AE21C (a0 = this): the same destructor. Vtable word, two handles released (0x08B35254), a member at +0x178
// (0x08BF8B64), a vector at +0x12C, two strings (0x08A5B9EC at +0xB8, +0x68), six owned pointers (0x08A5B930, null ones skipped),
// three vectors at +0x30, +0x24, +0x18 and 0x08A780B0(this).
void destroy_with_vectors(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBB598u);
    call(rt, ctx, 0x08B35254u, {word(rt, self + 0xB0u)});
    call(rt, ctx, 0x08B35254u, {word(rt, self + 0x58u)});
    call(rt, ctx, 0x08BF8B64u, {self + 0x178u});
    release_vector(rt, ctx, frame, self, 0x12Cu, 0x08BF919Cu, 3u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0xB8u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x68u});
    for (const u32 offset : {0x54u, 0x50u, 0x4Cu, 0x48u, 0x44u, 0x40u}) {
        const u32 owned = word(rt, self + offset);
        if (owned != 0u) call(rt, ctx, 0x08A5B930u, {owned});
    }
    release_vector(rt, ctx, frame, self, 0x30u, 0x08BF8B48u, 2u);
    release_vector(rt, ctx, frame, self, 0x24u, 0x08BF8B48u, 1u);
    release_vector(rt, ctx, frame, self, 0x18u, 0x08BF8B48u, 0u);
    call(rt, ctx, 0x08A780B0u, {self});
}

// 0x08A38540 (a0 = output string, a1, a2 = mode, a3 = pair of strings): mode below 2 builds from the string made of a1 (0x08A38038)
// a value 0x08B1EEF0(object + 0x14) and passes it to 0x08A83160; otherwise two numbers are read from the strings at a3 and a3 + 4
// (0x08A85940 / 0x08A855E8), a float is computed by 0x08B1EFBC(object + 0x14, (float) first, (float) second) and its truncation is
// formatted by 0x08A85B1C. The result string goes to a0 (0x08A5BAD8) unless a0 is the frame slot; the frame strings are released
// (0x08A5B9EC); a null object reports 0x08A5BB7C with a text. v0 = the last release's result.

// 0x08A61018 (a0 = result, a1 = list object): after 0x08A76AA0(a0), walks the nodes after the sentinel at a1 + 0x18 (the list head at
// a1 + 0x18 holds the first node): the node's string goes to the slot at a1 + 0x14 when that is not the node's own, the node is unlinked
// (0x08B5C094), its string released and the node freed (0x08A5BC54(node, 0xC, 4)); then 0x08A63F1C(object, 0) says what comes next:
// 0 and 1 hand a string of the object (0x08A615C4 / 0x08A6158C) to a0, 2 appends a new node (0x08A5BC20, 0x08A61BD0, 0x08B5C078) and
// formats the object into a frame string (0x08A61E3C). v0 = a0.

// 0x08A6EB58 (a0 = result string, a1 = pointer to an object): the object (null reports 0x08A5BB7C) answers virtual slot 0xC into a frame
// string, copied by 0x08B88F44; the first occurrence of the text at 0x08CB07C4 and of the one at 0x08CB07C8 are each erased
// (0x08B8634C(string, position, min(length - position, 1), 0); a position past the end reports 0x08B5AEDC and ends the search);
// the result goes through 0x08A6D2D4 into a0 and the frame strings are released unless they are the shared empty string 0x08D74FD0.
// v0 = 0x08D70000 (a lui leftover) when no release call ran, else the last call's result.
// Unsure (asm): the a1 a callee leaves in the position-past-the-end path, taken as the found position.

// 0x08AC4CB8 (a0, a1 = stream object, a2 = lower bound, a3 = span, t0 = optional flag byte): reads a range (offset, length, position)
// from 0x08C7AD00(a0, ...) and checks it lies inside [a2, a2 + a3]; the stream's size (virtual slot 0x1C answers an object holding a
// 64-bit size at +0xB8 / +0xBC) must exceed the 32-bit position; then slot 0x14 seeks (a high word < 0 fails), slot 0x10 reads
// `length` bytes at offset; the flag byte is set to 1 when fewer than `length` came back and a positive count goes to
// 0x08C7ACC8(a0, count) (a negative answer fails). v0 = the count, 0 for nothing to read, -1 for a failure.

// 0x08B22894 (a0 = object): with the ring object at +0x64 (zero: v0 = 0, nothing else), after 0x08B344E0(this + 4) copies as many
// 0xF8-byte records as the count at +0x4C says: from the read position of the block at this + 0x40 (base + index * stride, words
// +0x10, +8, +0x14) into the write position of the ring (+0x10, +4, +0x14), each followed by 0x08B21C74(destination),
// 0x08B24A60(this + 0x40, 1) and 0x08B24A8C(ring, 1) (the ring first grows through 0x08B24A60(ring, 1) when its words +0x18 and +0xC
// are equal). Stores the last destination at +0x60 and the one before it (or the 0x08B24AB8 answer) at +0x5C; tail call 0x08B3457C(this + 4).

// 0x08B6065C (a0 = input buffer, a1 = output buffer): copies characters from the input buffer (get pointer +8, end +0xC; virtual slots
// 0x24 / 0x28 refill / advance) to the output buffer (put pointer +0x14, end +0x18; virtual slot 0x30 writes a run, slot 0x34 one
// character when full): runs of two or more go through slot 0x30, single characters straight to the put area or slot 0x34;
// stops at an end-of-input (-1), a short write or a refused character. v0 = the number of characters copied.

// 0x08C252FC (a0 = this vector of words, a1 = other): the vector copy assignment. Words are copied with 0x08A6A23C(dest, source);
// when the other has more elements than this one has room for, a new block is allocated (0x08A5BC20(bytes, 4)), filled by
// 0x08C250A0, the old range destroyed (0x08C24F04) and freed (0x08A5BC54); otherwise the elements are copied over this one's and
// the rest is constructed (0x08C250A0) or the surplus destroyed (0x08C24F98). End pointer = begin + count * 4. v0 = this.

// 0x08A1CECC (a0 = this, a1, a2 = parameter block, a3, t0 = result slot pointer, t1 = flag): initialises a session object: 0x08A1CDBC(this + 8),
// three strings of the block copied into this + 0x44 / +0x54 / +0x6C (0x08B7C830, 0xD / 0x14 / 0xD bytes), a1 / a3 stored at
// +0x38 / +0x68, a 16-byte constant (0x08C8E450) copied to +0x5E4, two block words at +0x7C / +0x80, zero at +0x5F4; then
// 0x08ACB5B4(this, this + 8), 0x08ACB1BC(this) until it answers zero and 0x08A1CB1C(this). The result slot gets 0 or the word at
// +0x84 (the flag selects when it must equal 0x7530 or the mode bits at +0x3C must be 1; mode 14 otherwise).
// v0 = 0, the 0x08A1CB1C answer or 14.

// Releases a counted string whose text starts at `text` (header 0xC bytes before it): unless it is the shared empty string, 0x08B60804
// (text - 4, -1) counts it down and a count that is not positive frees it with 0x08B8542C(header, slot).
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 text, u32 slot) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, slot});
}

// 0x08A6D698 (a0 = string object, a1 = result, a3 = pointer to an object): the object (null reports 0x08A5BB7C) answers virtual slot 0xC
// into a frame string; the position of that string in this + 0x14 is searched (0x08B8D750(this + 0x14, text, 0, length)); when found, the
// object's string again (slot 0xC) is spliced at that position (0x08B8634C(this + 0x14, position, min(its length, rest), 0));
// the result goes through 0x08A6D2D4 into a1 and the frame strings are released. v0 = the last call's result.
// Unsure (asm): a0 after the 0x08B5AEDC report (taken as the length of the string, the report not returning).

// 0x08B94ED0 (a0 = tree, a1 = hint node, a2 = pointer to the key): an ordered-map insert with a hint (header = a0 + 4, leftmost +0xC,
// rightmost +0x10, size +0x14, node key at +0x10, left child +0xC). A hint equal to the header appends after the rightmost node when the key is
// larger (0x08B94D30(tree, 0, rightmost, key)), else falls back to the plain insert 0x08B94DF8(tree, key); a hint whose key is
// larger or smaller than the new one is tried against its neighbour (0x08B5F174 previous / 0x08B5F100 next) and
// 0x08B94D30 places the node, 0x08B94DF8 searches from the top when the hint is no use; an equal key answers the hint. v0 = the node.

// 0x08C3E380 (a0 = heap of 8-byte entries (first word, second word), a1 = hole index, a2 = length, t0 / t1 = the value being inserted):
// the sift-down of a heap: while the hole has a right child (2 * hole + 2 < length) the larger child (compared by its second word as a
// signed number, then by the first word unsigned) moves up into the hole; a hole whose only child is the last entry takes it; then
// tail call 0x08C3E2A0(heap, hole, original hole, child index, t0, t1) places the value. v0 is left to the tail callee.

// 0x08C752BC (a0 = string object (data pointer at +0, length at data - 0xC, count at data - 4), a1 = position, a2 = source characters,
// a3 = count): the string insert of characters. A position past the length reports 0x08B5AEDC and a count that does not fit
// 0x08B5ADDC (neither returns); a source outside the string's own buffer, or a shared buffer, is a tail call of 0x08C74D38(this, pos, 0,
// source, count); otherwise the buffer is opened by 0x08C74B68(this, pos, 0, count) and the source (which may lie in it, moved by the
// gap) is copied to data + pos with 0x08B79A88 (one byte directly, a source that straddles the gap in two pieces). v0 = this.

// 0x0884D1E0 (a0 = result string, a1, a2 = mode, a3 = pointer to an object): with a2 > 0 the object (null reports 0x08A5BB7C) answers
// virtual slot 0xC into a frame string, which 0x08930170 turns into a 64-bit number stored at +0x18 / +0x1C of the record 0x0884C868(a1)
// returns; otherwise the record's 64-bit number (+0x18 / +0x1C) is formatted by 0x0892FFE0 into a 0x80-byte frame buffer, copied
// to a string (0x08B85EB8, 0x08A6D2D4) and put into a0 (0x08A5BAD8). The frame strings are released (0x08B60804 / 0x08B8542C)
// unless they are the shared empty string 0x08D74FD0. v0 = the last call's result, 0x08D74FD0 when the last release was skipped.

// 0x088B2E68 (a0 = this, a1 = count, a2): a constructor. Two vtable words, three empty members; with a count a block of count * 0x400 + 4
// bytes (0x08B6461C, the count in front, each 0x400-byte slot initialised by 0x088B4DB4) at +0x2DC, a pointer array at +0x2E4
// (count words) and a bit set at +0x2F0 ((count + 31) / 32 words, cleared by memset), generator constants at +0x2F8..+0x308, 0x088B3FC4(this + 0x310, count),
// flags at +0x328..+0x330, 0x08BB0C58 / 0x08BB0C78 on the members. v0 = the memset's result.

// 0x08978950 (a0 = object): when the bit vector at +0x74 (begin word +0x74 / bit offset +0x78, finish word +0x7C / bit +0x80,
// end of storage +0x84) has fewer than 32 free bits, a new one-word block (0x08A5BC20(4, 4)) takes the bits one by one (a word
// gets 32 of them), the old storage is freed (0x08A5BC54(begin, bytes, 4)) and the vector is reset to the new word. Then virtual slot
// 0x110 of the object answers a handle stored at +0x180 (0x08A5BA28), 0x089A94B8(handle, block of (0, 0, word 0x08CDE764, word
// 0x08CDE760)), virtual slot 0x18C of the handle, and the byte at +0x1B4 is cleared. v0 = the last virtual call's result.

// 0x089B80AC (a0 = this, a1 = a handle, a2 = flag byte): takes a frame string (0x08A36C3C; null reports 0x08A5BB7C) and hands it to
// 0x08A34DA8(string, 0x08CA5918); the object 0x089BD4DC(this) is updated by the flag: set copies this + 0x138 from word +0x15C
// (0x08B207A4), clear runs 0x089AA910(a1) and, when the object has bit 0x80 at +0x138, 0x089A3130 / 0x089B5CD4 / 0x08B207A4, then
// 0x089B7A08 and 0x089B6E88 with a1; both end with 0x089A301C(object, this) and 0x089AB114(a1, 0). The bytes +0x158 / +0x159 are
// cleared and, with an object at +0x130, a frame string made of a1 is passed to its virtual slot 0xCC (object, string, 1, string).
// v0 = the last call's result (0 without the object).

// 0x089DC10C (a0 = result string, a2 = mode, a3 = pointer to an object): the frame object at sp + 0xC is made by 0x089DB3B4. Mode 0 reads a
// number from the member at +0xE8 of it (0x08B20920 / 0x08B20968) and formats it into a0 (0x08B85EB8, 0x08A6D2D4, 0x08A5BAD8); mode 1
// takes the object (null reports 0x08A5BB7C), asks slot 0xC for a string and parses it into +0xE8 (0x08B20A54); other modes do nothing.
// Frame strings are released (0x08B60804 / 0x08B8542C) unless they are the shared empty string. v0 = 0x08A5B9EC's result.

// 0x08ABEAEC (a0 = this): a pool allocator. After 0x08B344E0(this + 0x11C) (lock) the 16 pools of four words at this + 0x1C (capacity,
// used, storage, free list) are tried in turn for one with used < capacity; its first use allocates the storage (0x08B6461C(capacity * 0x20 + 4),
// each 0x20-byte slot made by 0x08AD408C) and the free list (capacity words, slot addresses); the entry at free_list[used] is taken and
// used incremented. 0x08B3457C(this + 0x11C) unlocks; a found entry is initialised by 0x08AD401C(entry, this, pool index).
// v0 = the entry (0 when every pool is full).

// 0x08C2F130 (a0 = this vector of strings, a1 = other): the vector copy assignment of 0x08C252FC for string elements: elements are
// assigned with 0x08A5BAD8(dest, source word) (skipped when both are the same address); the new block is filled by 0x08C2DC4C, the old
// range destroyed by 0x08B856B0 and the surplus by 0x08B85754. v0 = this.

// 0x088F0064 (a0 = this, a1 = a stream value): reads a record from the stream block at sp + 4 (0x08BB8B40 four bytes at this + 0xC8 .. 0xCB,
// the byte at +0xC9 copied to +0xB7; the second read's result is the stream of the third), then 0x08BB8B6C reads a count n into sp + 8;
// n elements of 0x54 bytes are read into the vector at word(+0xCC) (0x088F1278, a new default element 0x088F1310 past its size), n
// eight-byte ones (0x088F0FAC, default 0x088F0EF4), and n bytes into the array at +0xD4 (0x08BB8B98), each followed by
// 0x088EFC00(this, index). v0 = 0 after a full read, else 0x08BB8B6C's result (n = 0).

// 0x08B1837C (a0 = result record, a1 = path): fills a file-information record. After 0x08B0CE58 the path is stat'ed (0x08C7A848 into
// a frame block: mode at +0, 64-bit size at +8 / +0xC). A negative status stores 0x08B1830C(status) at +0 and ends; a positive one gives
// kind 0 / flag 0; for a regular entry other than a FIFO (mode & 0xF000 != 0x1000) of at least 9 bytes the file is opened (0x08B33C0C),
// its first 8 bytes read (0x08B33D3C, into a 64-byte-aligned frame buffer) and closed (0x08B33A24): a header word of 0xFFF7EEC5 or
// 0xFEFDDB45 makes kind 2 / flag 1 with the negated second word as the value at +0x10. The record gets kind at +4, flag at +8, value at +0x10,
// 0 at +0x14, size low / high at +0x18 / +0x1C and 0 at +0. v0 = the record.

// 0x08BC1AFC (a0 = registry (word +0 = implementation, 0: v0 = 0), a1 = pointer to a name string, a2 = pointer to a member-function pair
// (function word, adjustment), a3 = object): under the lock (0x08B34888(impl + 0x6C) .. 0x08BBCFA0(registry)) the list at impl + 0x98
// is searched for an entry named like the string (equal lengths, 0x08B36170 on the common part). Found with a flag byte at +0x14:
// the handler (a 0x14-byte node with the vtable 0x08CC52D0, object, function, adjustment, made by 0x08B62344) is appended to the
// entry's list at +0x18 (head, tail, count); found without the flag: the member function is called at once on object + (adjustment >> 1)
// (a virtual one, adjustment bit 0, through the vtable). v0 = 1 when found, else 0.

// 0x08B7AE14 (a0 = arena): tears an arena down unless it is the main one (word at 0x08CE0E60: v0 = 0x08CE0000, a lui leftover). The block at
// +0x40 gets 0x08B82318(arena, block) after its two words are set (+4 = word +0x44, +8 = 1 << that), then the chains at +0x48,
// the 15 chains of the table at +0x4C (and the table), the circular chain at +0x148 (ending at the sentinel arena + 0x14C) and the
// block at +0x54 are freed (0x08B82318 / 0x08B354A4); a callback at +0x3C (when +0x38 is set) is called with the arena, the flagged (bit
// 0x80) 0x5C-byte records of the chain at +0x25C have their word +0x10 freed and cleared, and a last tail call frees the chain's head
// (0x08B7ADCC(arena, word +0x25C)). v0 = whatever the last step left.

// 0x088A4F94 (a0 = this): a destructor. Vtable words, 0x088A3750(this), the member at +0x318 (0x088A8420, then 0x08BAE078 / 0x08B35254 on
// its handles at +0x338 / +0x33C and 0x08BAC238 / 0x08B35254 on +0x32C / +0x330), the object at +0x274 (virtual slot 0 with the word at +0x270;
// both cleared), the four 0xC-byte sub-objects at +0x134..+0x158 and the four 0x1C-byte ones at +0xC4..+0x118 destroyed in reverse
// (slot 0 of each), 0x088A7548(this + 8). v0 = 0x08CC2AE8 (the final vtable word).

// 0x089CDDF8 (a0 = this, a1 = a handle, a2 = pointer to a string): under the lock 0x08CF5134 (0x08B344E0 .. 0x08B3457C) the string at
// this + 0x188 is stored through two frame strings made by 0x08969188(string, 0x08CF6ED8); the object in the first (null reports 0x08A5BB7C)
// is given the handle (0x089BA4D8) and 0x089BA6CC(object, 0). With a non-empty string a2 its object (0x08969178) gets 0x089BA6CC(object, this + 0xE8),
// bit 14 of its word +0xE0 cleared and 0x089BAA60(object, handle). The string at +0x188 then takes a2 (0x08A5BAD8) and
// 0x089AB114(handle, word +0x188) runs under the lock. v0 = the last release's result.

// 0x08B122C4 (a0 = directory path): the size of a directory tree. The directory is opened (0x08C7A850; a negative status is returned sign-extended
// as a 64-bit value in v0 / v1) and every entry read (0x08C7A858 into a frame record: mode at +0x10, size low at +0x18, name at +0x68):
// a regular entry (mode & 0xF000 == 0x2000) adds its size rounded up to 512; a directory other than "." / ".." has its path
// built in a heap string (0x08B35F60 lengths, 0x08B2B5E0 block, 0x08B23928 / 0x08B23A70 appends), measured by a recursive call and freed
// (0x08B35254); a negative recursive total ends the walk with that error. 0x08C7A860 closes the directory. v0 / v1 = the 64-bit total.

// 0x088FB728 (a0 = box (minimum x y z, maximum at +0xC), a1 = first output, a2 = second output, a3 = segment (start 3 floats, end at +0xC),
// t0 = direction 3 floats): clips a segment against the box, axis by axis. An axis where the start lies below the minimum
// (direction must be positive) or above the maximum (direction must be negative) gives the two clipped points through 0x088FB274(output, start,
// direction, axis, f12 = bound) and 0x088FB3D8(box, out1, out2, axis + 1); a start inside the slab with a non-zero direction copies
// the start (0x08B79BAC, 12 bytes), clips with the bound the direction points to and does the same; a zero direction goes on to the next
// axis. v0 = 0 when no clip applies (or the direction points away), else 0x088FB3D8's result.

// 0x088BDA50 (a0 = object, a1, a2, a3 = pointer to an object, f12 = a time): wraps the time into [0, period) where the period is the float virtual slot
// 0x14 of the object answers (a period of zero or less returns 0.0), builds the keyframe list in the frame (0x088C50B8(frame, object, 6)),
// finds the first keyframe (0x088C50C4, float at +0x14) later than the wrapped time and evaluates the one before it and the one
// after it (with wrap-around, 0x088C52A0 / 0x088C5324) with 0x088BD8F8(keyframe, a1, a3's holder, a2, f12 = the float at word(a3) + 0x1360).
// f0 = the smaller of the two results (the first one when they compare as not less).

// 0x088567F4 and 0x08856AD8 (a0 = result string, a2 = count, a3 = pointer to an object): reads two numbers (0x088A5A48 from 0x08854678(0x088547C4's object)
// into frame words +0x10 / +0x14); with count > 0 and a non-null object whose virtual slot 0x3C answers non-zero, formats with the
// string 0x08C9E520 (the value of 0x08B48F04 truncated, 0x08B48C30, the second number, 0x08B48CFC), else with 0x08C9E518
// (the value, 0x08B48C30) into a 0x80-byte frame buffer (0x08B3767C), copied into a string (0x08B85EB8, 0x08A6D2D4) and put into a0 (0x08A5BAD8).
// Frame strings are released unless they are the shared empty string. v0 = the last call's result (0x08D74FD0 when the release is skipped).
void format_numbers(Runtime &rt, AllegrexContext &ctx, u32 read_pair, u32 scale_function, u32 first_function) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    constexpr u32 kSource = 0x08D6950Cu;
    GuestFrame frame(ctx, 0xD0u);
    const u32 result = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 holder = ctx.gpr[7];
    call(rt, ctx, 0x088547C4u, {frame.at(0xCu)});
    u32 object = word(rt, frame.at(0xCu));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    const u32 reader = call(rt, ctx, 0x08854678u, {object});
    call(rt, ctx, read_pair, {reader, frame.at(0x10u), frame.at(0x14u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    const float value = float_at(rt, frame.at(0x10u));
    bool plain = true;
    if (count > 0) {
        object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
        plain = call_virtual(rt, ctx, object, 0x3Cu, {object}).v0 == 0u;
    }
    const float scaled = call_full(rt, ctx, scale_function, {kSource}, {value}).f0;
    const u32 truncated = ctx.fpu_float_to_word(scaled, 1u);
    if (plain) {
        const u32 first = call(rt, ctx, first_function, {kSource});
        call(rt, ctx, 0x08B3767Cu, {frame.at(0x18u), 0x80u, 0x08C9E518u, truncated, first});
    } else {
        const u32 first = call(rt, ctx, first_function, {kSource});
        const u32 second = word(rt, frame.at(0x14u));
        const u32 third = call(rt, ctx, 0x08B48CFCu, {kSource});
        call(rt, ctx, 0x08B3767Cu, {frame.at(0x18u), 0x80u, 0x08C9E520u, truncated, first, second, third});
    }
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), frame.at(0x18u), frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    if (result != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 text = word(rt, frame.at(4u));
    ctx.gpr[2] = kEmptyString;
    release_counted(rt, ctx, text, frame.at(0u));
}

// 0x088E44BC (a0 = pair of objects (word +0 = A, word +4 = B or 0), a1 = a record): the virtual slot 0x34 of A answers non-zero (B's, when A's is
// zero): A's word +0x530 is set to 3 when it was zero (and 1 is returned either way); otherwise a state is read from A's world (0x08B089F8(A + 0xA8),
// a byte at record + 0x81 after 0x088ED3F4), 0x08B0979C / 0x08B09A7C and 0x088ECAC8 refresh A and B, and slot 0x24 of A and of B (arguments the
// 0x08B08A94 result and 0x088D4808's) and slot 0x2C (with the byte) must all answer non-zero; then the words +0x530 of both become 1 and 0x08B089DC
// closes the world. v0 = 1 on success or the early cases, else 0.
void func_088E44BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 pair = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    u32 first = word(rt, pair);
    if (call_virtual(rt, ctx, first, 0x34u, {first}).v0 != 0u) {
        first = word(rt, pair);
        if (word(rt, first + 0x530u) == 0u) put(rt, first + 0x530u, 3u);
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 second = word(rt, pair + 4u);
    if (second != 0u && call_virtual(rt, ctx, second, 0x34u, {second}).v0 != 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 world = word(rt, word(rt, pair) + 0xA8u);
    u32 flag = 0u;
    if (call(rt, ctx, 0x08B089F8u, {world}) == 0u && record != 0u) {
        call(rt, ctx, 0x088ED3F4u, {word(rt, pair), record});
        flag = byte_at(rt, record + 0x81u);
    }
    const u32 clock = call(rt, ctx, 0x08B0979Cu);
    call(rt, ctx, 0x08B09A7Cu, {clock});
    call(rt, ctx, 0x088ECAC8u, {word(rt, pair)});
    if (word(rt, pair + 4u) != 0u) call(rt, ctx, 0x088ECAC8u, {word(rt, pair + 4u)});
    const u32 a_object = word(rt, pair);
    const u32 a_function = word(rt, word(rt, a_object) + 0x24u);
    const u32 a_state = call(rt, ctx, 0x08B08A94u, {world});
    const u32 a_extra = call(rt, ctx, 0x088D4808u);
    if (call(rt, ctx, a_function, {a_object, a_state, a_extra}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 b_object = word(rt, pair + 4u);
    if (b_object != 0u) {
        const u32 b_function = word(rt, word(rt, b_object) + 0x24u);
        const u32 b_state = call(rt, ctx, 0x08B08A94u, {world});
        const u32 b_extra = call(rt, ctx, 0x088D4808u);
        if (call(rt, ctx, b_function, {b_object, b_state, b_extra}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    first = word(rt, pair);
    if (call_virtual(rt, ctx, first, 0x2Cu, {first, flag}).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 other = word(rt, pair + 4u);
    if (other != 0u && call_virtual(rt, ctx, other, 0x2Cu, {other, flag}).v0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, word(rt, pair) + 0x530u, 1u);
    if (word(rt, pair + 4u) != 0u) put(rt, word(rt, pair + 4u) + 0x530u, 1u);
    call(rt, ctx, 0x08B089DCu, {world});
    ctx.gpr[2] = 1u;
}

// 0x088F05BC (a0 = object): with the object at +4 (zero: nothing, v0 untouched) and its six words at +8..+0x1C set, the byte at +0x24 non-zero and the
// word at +0xE8 non-zero: 0x088D9CCC(object) must answer zero and 0x088DAA84(object) non-zero; then for each halfword index of the vector at
// +0xDC..+0xE4 the record of 0x54 bytes in the table at word(+0xCC) gets 0x088F187C(record, this + 4, index), and each index with a byte
// at +0xD4 gets 0x088F13A4(record, this + 4, index, signed byte) = n, then 0x088EFD54(this, second word, first word, index) for each of
// the n word pairs at record + 4. v0 = 0 for the refused cases, 0x088D9CCC's answer when it is non-zero, else the end pointer word(+0xE4).

// 0x08B05DC4 (a0 = this, a1, a2): four vectors resized to a size derived from a1 / a2: after 0x08C4B740(this), 0x08C4B7A0(this + 0xC),
// 0x08C4B800(this + 0x18), 0x08C4B860(this + 0x24) and the word +0x30 = a2, the vector at +0 (0x70-byte elements) gets a1 + 6 elements, the
// one at +0xC (24-byte) a2 + 2, the one at +0x18 (4-byte) a1 + 6 and the one at +0x24 (2-byte) a2 + 2: a larger one is cut
// (erase calls 0x08C4B284 / 0x08C4B43C / 0x08C4B174 / 0x08C49930), a smaller one grown with the frame's fill block (0x08C4C0A0 /
// 0x08C4BD80 / 0x08C4BB10 / 0x08C4B8C0). The element counts come from the byte differences. v0 = the last call's result.

// 0x0880DE48 (a0 = object, a1): fills a 0x3C-byte frame record (0x08B10170(frame + 0xC0, a1, frame + 0x50, 0x38, 1), copied to frame + 0x10); a
// non-zero first word returns it in v0. Otherwise 0x0896A35C is called twice on the object at +0x98 (with a frame word in t0 then in a3), two
// unsigned words at frame + 0x60 / +0x64 become floats, 0x08B67C24(frame, frame + 4, 0x3C8EFA35 * the float at +0x74) gives a sine / cosine
// pair, and a 3x3 block at this + 0x248 is stored from them and the floats at +0x68, +0x6C, +0x70 of the frame (+0x248 = t * cos, +0x24C = t * sin,
// +0x254 = -(t * sin), +0x258 = t * cos, +0x260 / +0x264 the corrections, zeros at +0x250, +0x25C, +0x268). v0 = this + 0x248.

// 0x0882F7A0 (a0 = result string, a1, a2 = count of objects, a3 = array of object pointers): with count > 0, flags from objects 1..3
// of the array (slot 0x3C of each, non-zero answers; null reports 0x08A5BB7C) and the text of a1 (0x088297A8 -> 0x088294D0) are given to
// 0x08861CB0(text, first object's string, flags..., 0) where the first object's string comes from 0x08847008 / 0x08846E50 (zero when the
// first object pointer is null); the answer goes through 0x08A97A6C into a0 (0x08A5BAD8) and the frame strings are released
// (0x08A5B9EC). v0 = the last release's result (untouched for count <= 0).

// 0x0888AD94 (a0 = context, a1 = index, a2 = source record): without the flag byte +0x12 and with the halfword +0x14 below 2 nothing happens (v0 = 1).
// Otherwise the destination record at context + 0x12B8 + index * 0xA8 takes, for each of the first n entries (n = 0x10 with the flag, else
// the byte +0x13), the source's value (word +0x28 + 4i, word +0x68 + 4i and the pair +0x18 / +0x1C) when 0x0888A998(context, current) refuses
// the current one or the value differs and the context byte +0x1C35 differs from `source < current`; then the 64-bit sum of the
// accepted current values (up to the first refusal) is stored at +0x20 / +0x24, the first 16 bytes and the fields +0x10..+0x14 are copied
// from the source (+0x11 = +0x12 = 1, +0x13 = byte +0x13, +0x14 = 0). v0 = the byte +0x10 of the source.

// 0x08C3308C (a0, a1 = source object, a2 = result string): 0x08C319D8(source, frame + 0x10) gives a count n and 0x08A813F4 makes the output
// object in the frame string +0x14; for each of the n items: the source's word +4 (null reports 0x08A5BB7C) is read into a frame string
// (0x08C313B4), a second one is built (0x08A76AA0, 0x08C32AD4), a node (0x18 bytes, vtable 0x08CB6B88, made by 0x08A5BC20 / 0x08A76ACC,
// 0x08A6972C) is wrapped (0x08A76AB4, 0x08A69D68) and the output object's virtual slot 0xA0 is called with them; the frame strings are
// released (0x08A5B9EC; the shared empty one 0x08D74FD0 aside, 0x08B60804 / 0x08B8542C). At the end the output string goes to a2
// (0x08A5BAD8) and is released. v0 = the last release's result.

// A vector of 4-byte elements with begin / end / capacity-end words at `vector`: push_back of the string at `element`, as the original does it:
// room left: the element is constructed in place (0x08A76ABC(end, element), skipped for a null end) and end += 4; else 0x08B8A03C(vector, end, element).
void push_back_string(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 element) {
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call(rt, ctx, 0x08B8A03Cu, {vector, end, element});
        return;
    }
    u32 next = end;
    if (end != 0u) {
        call(rt, ctx, 0x08A76ABCu, {end, element});
        next = word(rt, vector + 4u);
    }
    put(rt, vector + 4u, next + 4u);
}

// 0x0881DD34 (a0 = result object (word +0 = a list holder), a1 = an object, a2 = flag byte): after 0x08A98A70(a0), for the 30 64-bit entries at a1 + 0x354
// (stride 8) that are not the pair (-1, -1) (0x088A5EE0 reads one): with the flag, the entry (0x088A5EE0 / 0x088A6164 and a code from
// 0x0881A8C0) is made into a frame string by 0x0884CD28; without it the string comes from 0x08857EE4(frame, entry, 0). Either way
// it is appended to the vector at word(a0) + 0x14 (a null holder reports 0x08A5BB7C) and released. The first (-1, -1) entry ends the walk.
// v0 = a0.

// 0x089E583C (a0 = this, a1 = index): bit 3 of the word +0x150 and a positive float at +0x164 turn on a scaling: f20 = 0x089E4E3C(this) /
// 0x089E4E28(this) and f21 = 0x089E56D4(this) * (float at +0x140) + (float)(half +0x120 + half +0x122); otherwise f20 = 1.0 and f21 = 0. The target object is word
// +0x190 when it is set and the word +0x19C equals the index, else the word +0xC of 0x089E5814(this, index), else the word +0x15C (zero:
// v0 = 0). The record of 0x089E5814(this, index) gives four floats (offset by f21, scaled by f20) for 0x0896A9C4(object, four float
// addresses...), bit 14 of the object's word +0xE0 is set from flag bits 16 & 17 of the record's word +0x20 and bits 19 / 20 go to
// 0x089687D8 / 0x08968850. v0 = the object.

// 0x08B96974 (a0 = vector of strings (begin, end, capacity-end words), a1 = position, a2 = pointer to the value): the single-element insert.
// With room left the last element is constructed one slot further (0x08B9432C(end, end - 4)), the value is copied to a frame
// string, the elements after the position are shifted back one by one (0x08B957D8(dest, source)), the value is assigned to the position
// and the frame string released (0x08B60804 / 0x08B93554 unless it is the shared empty string 0x08D75298). Without room a new block of
// twice the size (0x08B35DA0; a size of 0x3FFFFFFF reports 0x08B5ADDC) receives the elements before the position (0x08B96910), the value
// (0x08B9432C) and the elements after it, the old range is destroyed (0x08B9688C) and freed (0x08B35254).
// v0 = 0x08D75298 / the last call's result in the first case, new begin + new byte size in the second.
void func_08B96974(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyString = 0x08D75298u;
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    u32 end = word(rt, self + 4u);
    if (end != word(rt, self + 8u)) {
        if (end != 0u) {
            call(rt, ctx, 0x08B9432Cu, {end, end - 4u});
            end = word(rt, self + 4u);
        }
        end += 4u;
        const u32 temporary = frame.at(4u);
        put(rt, self + 4u, end);
        call(rt, ctx, 0x08B9432Cu, {temporary, value});
        const u32 new_end = word(rt, self + 4u);
        const s32 shifts = static_cast<s32>((new_end - 8u - position)) >> 2;
        if (shifts > 0) {
            u32 destination = new_end - 4u;
            u32 source = new_end - 8u;
            for (s32 done = 0; done != shifts; ++done) {
                destination -= 4u;
                source -= 4u;
                call(rt, ctx, 0x08B957D8u, {destination, source});
            }
        }
        call(rt, ctx, 0x08B957D8u, {position, temporary});
        const u32 text = word(rt, temporary);
        ctx.gpr[2] = kEmptyString;
        if (text - 0xCu != kEmptyString) {
            const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
            if (count <= 0) call(rt, ctx, 0x08B93554u, {text - 0xCu, frame.at(0u)});
        }
        return;
    }
    u32 begin = word(rt, self);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (size == 0x3FFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08C9F840u});
    u32 capacity = 1u;
    u32 bytes;
    u32 block = 0u;
    bool allocate = true;
    if (size != 0u) {
        capacity = size << 1;
        if (capacity < size) {
            bytes = 0xFFFFFFFCu;
        } else {
            bytes = capacity << 2;
            allocate = capacity != 0u;
        }
    } else {
        bytes = capacity << 2;
    }
    if (allocate) {
        block = call(rt, ctx, 0x08B35DA0u, {bytes});
        begin = word(rt, self);
    }
    const u32 head = call(rt, ctx, 0x08B96910u, {begin, position, block, frame.at(3u)});
    if (head != 0u) call(rt, ctx, 0x08B9432Cu, {head, value});
    const u32 tail = call(rt, ctx, 0x08B96910u, {position, word(rt, self + 4u), head + 4u, frame.at(2u)});
    call(rt, ctx, 0x08B9688Cu, {word(rt, self), word(rt, self + 4u), frame.at(1u)});
    const u32 old = word(rt, self);
    if (old != 0u) call(rt, ctx, 0x08B35254u, {old});
    ctx.gpr[2] = block + bytes;
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, tail);
    put(rt, self, block);
}

// 0x088EFA1C (a0 = this, a2 = pointer to a 0x92-byte block or 0): the bytes +0xC8 = 8, +0xC9 / +0xCA / +0xCB = 0; the block (or the table at
// 0x08CDD650 for a null a2) is copied to this + 0x24; 0x088EF8B0(this + 0xB6), 0x088EF814(this + 0xB6) when the word +0x20 is set, the byte +0xC9 = the
// byte +0xB7; then the records of the vector at word(+0xCC) (0x54-byte ones from word +0, count +4; eight-byte ones from word +8, count
// +0xC) are run through 0x08BB8784 / 0x08BB8838 with two frame functor blocks (0x088F12E0, 0x088F0F08). v0 = 0x08BB8838's result.

// 0x08A12C54 (a0 = this): a constructor. 0x089C1614(this), the vtable word, members made by 0x08B28D34 (+0x10, +0x200), 0x08C15D40 (+0x5C), 0x08B2410C (+0xA0),
// 0x08A19CC0 (+0x140, +0x178), 0x08ACECFC / 0x08ACCF00 / 0x08A128E0 / 0x08ACCC38 / 0x08ACCBA0 on +0x240, +0x78, +0x8C, +0x1CC, +0x1E0; a callback
// record (0, 0x10000, 0x08A13BE0, this) in the frame goes through 0x08B2E314 / 0x08B2E134 / 0x08B1B92C into +0x3C; the other words and bytes are
// zeroed (1.0f at +0x1B0 / +0x1B4, 4 at +0x1B8) and 0x08ACF184(word 0x08CFFAAC, 1) ends it. v0 = that call's result.

// The PSP's x / x for a value that is zero, infinite or NaN (always invalid): the default NaN, a NaN operand passed through.
float psp_invalid_quotient(float value) {
    if (std::isnan(value)) return value;
    return std::bit_cast<float>(0x7FC00000u);
}

// 0x08B6AD94 (f12 = x, f13 = y): fmodf. y zero, x infinite or NaN gives (x * y) / (x * y); y NaN gives x * y; |x| < |y| gives x and
// |x| == |y| a zero with x's sign (the table at 0x08C96218); otherwise the shift-and-subtract remainder on the mantissas, rebuilt
// as a normal or a subnormal float. f0 = the result.

// A counted string released as the 0x08D75298 family does it: unless it is the shared empty string, 0x08B60804(text - 4, -1) counts it down and
// a count that is not positive frees it with 0x08B93554(header, slot).
void release_counted_map(Runtime &rt, AllegrexContext &ctx, u32 text, u32 slot) {
    const u32 header = text - 0xCu;
    if (header == 0x08D75298u) return;
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B93554u, {header, slot});
}

// 0x0886C44C (a0 = object, a1 = key source, a2 = value text): makes a frame key string from a1 (0x08B93CD8) and looks it up in the string map
// at word(a0 + 4) + 0x1F4 (0x08B93E98 finds the node, comparing the lengths and 0x08B36170 on the common part); a missing key inserts a node
// (key, empty value: 0x08B9432C twice, 0x08B94A58) and the value text (length 0x08B35F60) is assigned to the node's string at +0x14
// (0x08B945C4). The frame strings are released. v0 = the last call's result.

// 0x088B6C1C (a0 = this, a1 = pointer to an id (byte, byte, halfword), a2 = pointer to another id, a3 = pointer to a point (2 floats)): the
// positions of ids are looked up with 0x088B6698 (and the extents 0x088B6600 / 0x088B66E8) from 4-byte id blocks written to the frame. With
// P = pos(a2 id) - half the sum of the two extents, A = pos(a2 id) - pos(a1 id) and B = point - pos of the first lookup, the
// cross-product test (A.x * B.y - A.y * B.x style, signs checked on both) gives v0 = 1 when the products are both negative / positive as in
// the original (see the asm), else 0.

// 0x089CA288 (a0 = this, a1 = pointer to an object, a2, a3): makes a frame string from (a2, a3) (0x089C8818), a handle block from it
// (0x08A69654, 0x08A5BC20(0x38, 4), 0x08A7E914, 0x08A76AB4 into frame + 0x10, 0x08A69D68) and, between 0x089C843C(this) and 0x089C83A4(this), lets
// 0x089C9CE4(string, object) accept it: then both the object's and the member +0x3C's handles get 0x08A7CE50, the object's virtual slots 0x12C and
// 0x130 run and 0x08A7DE18(member, 0x08A7BCC0(handle)) ends. v0 = 1 when accepted, else 0.

// 0x08A1F5D4 (a0 = result string, a1 = mode, a2 = array of object pointers): mode 1 asks the first object (null reports 0x08A5BB7C) for a string (virtual slot
// 0xC into the frame), mode 2 also the second object (word +4); the global at 0x08CF68E8 and the string(s) go to 0x08A4D2D4, its answer through 0x08A97A6C into
// a0 (0x08A5BAD8) and the frame strings are released (0x08A5B9EC; the shared empty string 0x08D74FD0 aside, 0x08B60804 / 0x08B8542C).
// Other modes return 2. v0 = the last call's result (0x08D74FD0 when mode 1 skipped its release).

// 0x08A81C60 (a0 = this, a1 = pointer to an object pointer): with a non-null object whose virtual slot 0x90 answers non-zero, an iterator is made
// (slot 0xA8 into frame + 8) and walked while the iterator's object (word +0x14) answers non-zero to slot 8 (slot 0xC advances): each step copies
// its handle (0x08A76ABC) into frame + 0xC, asks it for a string (slot 0x84, flag 0) and 0x08A818A0(frame + 0x10, this, string); a non-null
// result makes the string again (slot 0x84, flag 1) and calls this's virtual slot 0xA0 with it. A null pointer reports 0x08A5BB7C.
// v0 = 0 for the early exits, else the last release's result.

// 0x08ACAA20 (a1 = directory path, a2 = output array of 68-byte entries or 0, a3 = capacity, t0 = pointer to the count): lists the regular files of a
// directory whose name is at least 8 characters long, starts with the text at 0x08CB49C8 (3 chars) and ends with the text at 0x08CB49CC (5 chars):
// each match (at most 0x80 are looked at) is copied (0x08B7C830, 0x40 bytes) to the output with its size word at +0x40 while there is room.
// The count is stored when the end of the directory is reached. v0 = 0x80001000 for invalid arguments, 0x08ACA144's answer when the directory
// cannot be opened, else 0.

// 0x08C4CD2C (a0 = first node of a chain (word +8 = next, word +4 = text), a1 = string to append to): the chain is written to the string
// from its end back to its start, the last node (the one without a next) skipped: each text is appended with 0x08B952A8(string, text, length)
// (length 0x08B35F60), preceded by ", " (the text at 0x08CB5288, 2) when the string is not empty. A chain longer than 6 nodes recurses on
// the 6th node first. The first node's append is a tail call. v0 = whatever the last call left (untouched for a chain of one node).

// 0x08854000 (a0 = this (word +0 = the registry, null reports 0x08A5BB7C), a1 = table of 12-byte records (kind, text, extra), kind 2 ends it):
// for each record of kind 0 or 1 a frame string is made from the text (0x08A69B3C), a 0x38-byte handler (0x08A5BC20) is built from a fixed second text
// (0x08C9D7EC for kind 1, 0x08C9D7F4 for kind 0; 0x08A69B3C, 0x08A52660, 0x08A69D68), given its vtable (0x08CB7CA8 / 0x08CB79B8), wrapped (0x08A52AB0) and registered
// with 0x08A535A4(registry, string, wrapper, -1, extra); the frame strings are released (0x08A5B9EC, 0x08A69D68). v0 = 2.

// 0x088855A0 (a0 = this): with an object at +0x40 the vertex count at +0x9A is cleared, bit 0 of the word +0x28 of the object at +0x44 is
// cleared and, when the halfword +0x7A (number of points) is positive, set again; the bounding box of the points (0x088854DC(this, frame + 0x18, index) fills
// a point and answers non-zero), widened by 1.2 on every side, is kept in the frame (maximum at +0, minimum at +0xC, started at -/+ the largest float)
// and its 8 corners are written as 12-byte vertices from this + 0x9C (x chooses minimum / maximum by the outer loop, y by the middle, z by the
// inner one) with the count at +0x9A growing by one per vertex. v0 = 8 after the corners, 0 without the object, the object pointer when
// there are no points.

// 0x088E4EF8 (a0 = pair of objects (word +0 = A, word +4 = B or 0), a1, a2 = record or 0): the world of A (word +0xA8) is set up with
// 0x08B08DEC(world, 0x088D5DF8(a1)); a record adds 0x08B08F1C / 0x08B08EB4 / 0x08B090A8 from its words +0x84 / +0x80 / +0x7C and, when
// 0x08B089F8(world) is zero, 0x088ED3F4 on A and B; 0x08B0979C / 0x08B09A7C and 0x088ECAC8 refresh A and B; the virtual slot 0x24 of A and of B
// (arguments the 0x08B08A94 result and 0x088D4808's) must answer non-zero, then 0x08B08AC0 / 0x088D5028, slot 0x28 of A (1) and B (0), the words
// +0x530 of both set to 1 and 0x08B08D84(world, 1), 0x08B089DC(world). v0 = 1 on success, 0 on a refusal.

// 0x0886D3AC (a0 = object, a1 = integer key, a2 = value text): the integer map at word(a0 + 4) + 0x1C4 is searched (0x08B93AB0); a missing key
// inserts a node (key, empty string: 0x08B9432C, 0x08B94ED0 with the hint) and the text is assigned to the node's string at +0x14 (0x08B945C4, length 0x08B35F60);
// the frame strings are released. For key 0 the text is also parsed (0x08930170, 0x08930EBC into frame + 8 / +0xC) and the number formatted
// (0x0892C8B8 / 0x0892C880 or the fixed text 0x08C8913C, 0x089311EC with a 0x100-byte buffer) and passed to 0x0886C44C(this, 0x08C9F764 / 0x08C9F774, ...).
// v0 = the last call's result.

} // namespace
} // namespace new_batch_main_60_p45
} // namespace gt::game

#define NEW_MAIN60(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_60_p45::name, gt::ReturnKind::kind)
NEW_MAIN60(0x088E44BCu, func_088E44BC, Word);
NEW_MAIN60(0x08B96974u, func_08B96974, Word);
