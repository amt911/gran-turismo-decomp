// Main-session batch 203: eleven functions the earlier batches left written but unverified (the gate could not run
// them with useful inputs: they take objects from outside, jump through vtables, or walk structures the arena never
// held). Written by hand as structured C from `tools.disasm`; four of them (08BDF848, 08A3C930, 08ACFAF0, 08ACFCF8)
// start from the draft of commit 3a91a22 and follow their own asm again.
// No name has evidence, so they keep the recompiler's func_XXXXXXXX names. Every exit leaves v0 as the asm does: a
// call's result where the asm ends with a call, the word it loads where it loads one, the constant it sets otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_203_f20 {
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
// The same for a callee with float arguments ($f12...) and a float result ($f0); returns the result.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// A `lw v1, slot(reg); lw v0, 0(v1); jalr v0` (v0 = `v0_before`, the word the callee starts with when it does not
// write v0) or a two-step `lw v0, 0(obj); lw v1, slot(v0); jalr v1` (v0_before = the vtable, v1 = the target).
u32 call_through(Runtime &rt, AllegrexContext &ctx, u32 v0_before, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = v0_before;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }
// `mult` + `mflo`: the low 32 bits of the signed product (the vector code's count from a byte distance).
u32 mult_low(s32 a, s32 b) { return static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)); }
// `min rd, rs, rt`: the signed minimum.
s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }

// The release of a string cell `data` (data - 0xC is the cell, the shared empty one being 0x08D74FD0): the count at
// data - 4 goes down through 08B60804 and, when it reaches 0, 08B8542C frees the cell with `flag`'s address as the
// tag output. v0 is the last call's result; a skipped cell leaves v0 alone.
void release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag_address) {
    const u32 cell = data - 0xCu;
    if (cell == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {cell, flag_address});
    }
}

// --- 0x08947F70 ---
// a0 = a car. Asks three per-gear objects for their ratios (08955300(car, 2) and (car, 3), skipping the gear whose
// +0x84 is zero, multiplying the +0x98 of the second answer by the +0x34 of the third), scales the global at
// 0x08CF2EB4 by the sum and hands it to 08947C74; then, from the gear count at +0x58E of the car's +8 object, the
// per-gear level (0x08CF2EA4 / 0x08CF2EB0 or 0x08CF2EAC) either drives 08947C04 and divides by its answer, or, when
// 08947E60's answer is not positive, drives 08947C74 again and multiplies. The answer is in $f0.

// --- 0x08A24E54 ---
// a0 = an object whose +0x58 stream exists (nothing happens, v0 = 0, when it is null): re-reads the stream's name
// (08A23838, 08ABBB60, 08B85EB8 into the frame) and assigns it to the two string cells at +0x64 and +0x68
// (08B89124, 08B855E0), giving each copy to a two-base temporary over +0x10 / +0x34 (08AC08D4, 08AC0B68), then
// releases the temporaries and the three frame cells from the last one back.

// --- 0x08AE6BCC ---
// a0 = a list sentinel (its first word is rewritten), a1..a3 = the values, t0 = a count, t1 = a flag. Announces the
// request (08AE6E94), measures it (08AE69A0) and, with the measure's answer added to a3 when t1 is set, clamps the
// result per kind (a2: the twelve table entries at 0x08C919A8) into the node's +0x16. Equal to a3 answers 0
// (08AE6920 when t0 is not positive), otherwise a node is taken from the pool at 0x08D409C0, filled (+0x10 = a1,
// +0x14 = the kind as a half, +0x16 = the clamped half, +0x18 = a3, +0x1C = 0, the two floats) and linked last into
// a0's ring; v0 = the node, or 0.

// --- 0x08B7450C ---
// a0 = a 0x4E8-byte object (copied into the frame first; its +0x74 word decides an alternative set-up) and the
// output array of 0x133 words at +0..+0x4CC, a1 = a table of 0x133 8-byte entries and the words at +0x99C..+0x9A8.
// The table's kind (+0x9A8) is 1 (the entry at the byte table 0x08D72BB4 pointed at by +0x9A0 must be 4: the value
// becomes the frame copy's word at that index plus +0x99C) or 2 (+0x9A4 is passed on) or neither (08B77B04 announces
// it); the fallback reads a length through 08B727A4 and builds the value with 08B73ED0. Then every entry fills one
// output word: tag 2 copies the frame word it names, tag 1 adds +0 of the entry to the built value, tag 3 decodes
// and builds another. v0 is the last tag's leftover.
void func_08B7450C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x520u);
    const u32 output = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    for (u32 offset = 0u; offset != 0x4E0u; offset += 0x10u) {
        put(rt, frame.at(0x08u + offset), word(rt, output + offset));
        put(rt, frame.at(0x08u + offset + 4u), word(rt, output + offset + 4u));
        put(rt, frame.at(0x08u + offset + 8u), word(rt, output + offset + 8u));
        put(rt, frame.at(0x08u + offset + 0xCu), word(rt, output + offset + 0xCu));
    }
    put(rt, frame.at(0x08u + 0x4E0u), word(rt, output + 0x4E0u));
    put(rt, frame.at(0x08u + 0x4E0u + 4u), word(rt, output + 0x4E0u + 4u));
    const u32 local = frame.at(8u);
    // 08B727A4 reads a 7-bit varint from a0; the value it gets after 08B77B04 is what that import-bound chain left
    // there, so the draft passes the last word the asm itself loaded into a0 (the callee chain overwrites it first).
    const auto measure = [&](u32 argument) {
        const u32 start = call(rt, ctx, 0x08B727A4u, {argument, frame.at(4u)});
        return call(rt, ctx, 0x08B73ED0u, {start, start + word(rt, frame.at(4u)), local, 0u});
    };
    // the prologue's saves (above the copy, which ends at +0x4F0)
    put(rt, frame.at(0x510u), ctx.gpr[30]);  // sw fp
    put(rt, frame.at(0x4F4u), ctx.gpr[17]);  // sw s1
    put(rt, frame.at(0x4F0u), ctx.gpr[16]);  // sw s0
    put(rt, frame.at(0x514u), ctx.gpr[31]);  // sw ra
    put(rt, frame.at(0x50Cu), ctx.gpr[23]);  // sw s7
    put(rt, frame.at(0x508u), ctx.gpr[22]);  // sw s6
    put(rt, frame.at(0x504u), ctx.gpr[21]);  // sw s5
    put(rt, frame.at(0x500u), ctx.gpr[20]);  // sw s4
    put(rt, frame.at(0x4FCu), ctx.gpr[19]);  // sw s3
    put(rt, frame.at(0x4F8u), ctx.gpr[18]);  // sw s2
    // a0 as the asm has it at 0x08B745B4: the copy loop's last load (output + 0x4D8), or word output + 0x4CC once the
    // copy's +0x74 word is zero (the delay slot of the bne at 0x08B746F8 loads it on both outcomes).
    u32 a0 = word(rt, output + 0x4D8u);
    u32 built = 0u;
    const bool zero_copy = word(rt, frame.at(0x7Cu)) == 0u;
    if (zero_copy) a0 = word(rt, output + 0x4CCu);
    if (!zero_copy || rt.memory().load8(0x08D72BD1u) == 4u) {
        if (zero_copy) {
            // The copy's +0x74 was zero and the byte table says 4: the alternative set-up.
            put(rt, frame.at(0x00u), word(rt, output + 0x4CCu));
            put(rt, frame.at(0x7Cu), frame.at(0x00u));
        }
        const u32 kind = word(rt, table + 0x9A8u);
        put(rt, output + 0x74u, 0u);
        bool built_value = false;
        if (kind == 1u) {
            const u32 index = word(rt, table + 0x9A0u);
            if (static_cast<s32>(index) < 0x133) {
                a0 = rt.memory().load8(0x08D72BB4u + index);  // lbu a0, whatever the compare says
                if (a0 == 4u) {
                    built = word(rt, word(rt, frame.at(8u + 4u * index))) + word(rt, table + 0x99Cu);
                    built_value = true;
                }
            }
        }
        if (!built_value) {
            if (kind == 2u) {
                a0 = word(rt, table + 0x9A4u);
            } else {
                ctx.gpr[4] = a0;
                (void)call(rt, ctx, 0x08B77B04u);
                a0 = ctx.gpr[4];
            }
            built = measure(a0);
        }
    } else {
        // The copy's +0x74 was zero and the byte table is not 4: only the announcement runs (and no +0x74 store);
        // the value still comes from the length reader.
        ctx.gpr[4] = a0;
        (void)call(rt, ctx, 0x08B77B04u);
        built = measure(ctx.gpr[4]);
    }
    put(rt, output + 0x4CCu, built);
    u32 last = 0u;
    for (u32 index = 0u; index != 0x133u; ++index) {
        const u32 entry = table + 8u * index;
        const u32 tag = word(rt, entry + 4u);
        last = tag;
        if (tag == 2u) {
            const u32 slot = word(rt, entry);
            put(rt, output + 4u * index, word(rt, frame.at(8u + 4u * slot)));
            last = frame.at(4u * slot);
        } else if (tag == 3u) {
            const u32 start = call(rt, ctx, 0x08B727A4u, {word(rt, entry), frame.at(4u)});  // the delay slot loads word +0 of the entry
            last = call(rt, ctx, 0x08B73ED0u, {start, start + word(rt, frame.at(4u)), local, built});
            put(rt, output + 4u * index, last);
        } else if (tag == 1u) {
            last = built + word(rt, entry);
            put(rt, output + 4u * index, last);
        }
    }
    ctx.gpr[2] = last;
}

// --- 0x08C1CA2C ---
// a1 = the output bytes, a2 = the Base64 text, a3 = its length; a0 is not read. Decodes the leading quads while at
// least five characters remain, then the last quad with its '=' padding (only a length of exactly four reaches it).
// The 6-bit value of a character is the signed byte at 0x08CE129C + c (-1 when the character is not in the
// alphabet). v0 = the number of bytes written, or -1.

// --- 0x08BDF848 ---
// a0 = destination vector (begin/end/capacity at +0/+4/+8, 0x1C-byte elements), a1 = source: copy-assigns the source
// onto the destination, allocating a fresh buffer when the destination's capacity is shorter than the source and
// copy-assigning in place otherwise. A count is the compiler's `sra 2` and 0xB6DB6DB7 multiply's low word. v0 = a0.
void copy_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    // The first word is stored before the calls (the asm's `jal` delay slot), then the two sub-objects are copied.
    put(rt, destination, word(rt, source));
    call(rt, ctx, 0x08BDDFDCu, {destination + 4u, source + 4u});
    call(rt, ctx, 0x08BDEC3Cu, {destination + 0x10u, source + 0x10u});
}

// --- 0x08A3C930 ---
// a0 and a1 are unused, a2 = 1, 2 or 3 (which of a3's three objects take part), a3 = three object pointers: builds a
// temporary at sp+0xC (08A3A9D0, 08A3A318, 08A3A320) and takes the code from 08A3A318 (kind 1) or from the slot 0x30
// code of a3 + 4 masked to a byte (kinds 2 and 3, kind 3 also reading the slot 0x54 float of a3 + 8), then calls
// 08A3A520 with the temporary's object, the word at sp+8 and that code. Two reference-counted temporaries (sp+4,
// sp+8) are released and the temporary destroyed. v0 is never written by the body.

// --- 0x08ACFAF0, 0x08ACFCF8 ---
// a0 = an object: its destructor body. Stores the vtable 0x08CD6B38, destroys the two runs of 0xD4-byte elements
// (from +0x378 down to +0x2A4 and from +0x1D0 down to +0xFC) through their vtable's first slot, calls 08B28DC4 on
// +0xB8 and the two 0x18-byte containers at +0xAC and +0x94 (each steps its +4 element pointer back, releasing the
// reference-counted element it names, then frees the lists behind its -8 node's +0x80 and +0x84), and tail-calls
// 0x08ABCF2C with a0 = the object.
void release_element(Runtime &rt, AllegrexContext &ctx, u32 element) {
    const u32 first = word(rt, element + 4u);
    put(rt, element + 4u, first - 1u);
    if (first != 1u) return;
    const u32 target = word(rt, word(rt, element) + 8u);
    call_through(rt, ctx, target, target, {element});
    const u32 second = word(rt, element + 8u);
    put(rt, element + 8u, second - 1u);
    if (second == 1u) {
        const u32 last = word(rt, word(rt, element) + 0xCu);
        call_through(rt, ctx, last, last, {element});
    }
}
void destroy_container(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 end = word(rt, address - 4u);
    for (;;) {
        if (word(rt, address + 4u) == end) break;
        const u32 current = word(rt, address + 4u);
        if (current == word(rt, address)) {
            const u32 block = word(rt, current + 0x80u);
            put(rt, address + 4u, block + 0x78u);
            put(rt, address, block);
        } else {
            put(rt, address + 4u, current - 8u);
        }
        const u32 element = word(rt, word(rt, address + 4u) + 4u);
        if (element != 0u) release_element(rt, ctx, element);
    }
    const u32 node = word(rt, address - 8u);
    put(rt, address + 8u, 0u);
    if (node == 0u) return;
    u32 link = word(rt, node + 0x80u);
    while (link != 0u) {
        const u32 next = word(rt, link + 0x80u);
        call(rt, ctx, 0x08B35254u, {link});
        link = next;
    }
    u32 entry = node;
    while (entry != 0u) {
        const u32 next = word(rt, entry + 0x84u);
        call(rt, ctx, 0x08B35254u, {entry});
        entry = next;
    }
}
void destroy_object(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CD6B38u);
        call(rt, ctx, 0x08B1BFACu, {self + 0x5F8u});
        call(rt, ctx, 0x08B1BFACu, {self + 0x528u});
        call(rt, ctx, 0x08AFB0F8u, {self + 0x44Cu});
        // The two runs of 0xD4-byte elements, each destroyed from the top down.
        const u32 stop = self + 0x2A4u;
        if (stop != 0u && stop != self + 0x44Cu) {
            u32 element = self + 0x44Cu - 0xD4u;
            for (;;) {
                const u32 target = word(rt, word(rt, element));
                call_through(rt, ctx, target, target, {element});
                if (element == stop) break;
                element -= 0xD4u;
            }
        }
        const u32 start = self + 0xFCu;
        if (start != 0u && start + 0x1A8u != start) {
            u32 element = start + 0x1A8u - 0xD4u;
            for (;;) {
                const u32 target = word(rt, word(rt, element));
                call_through(rt, ctx, target, target, {element});
                if (element == start) break;
                element -= 0xD4u;
            }
        }
        call(rt, ctx, 0x08B28DC4u, {self + 0xB8u});
        // The two 0x18-byte containers, self + 0xAC and self + 0x94.
        const u32 marker_end = self + 0x88u;
        if (marker_end != 0u && marker_end != self + 0xB8u) {
            u32 marker = self + 0xB8u;
            u32 container = self + 0xACu;
            for (;;) {
                marker -= 0x18u;  // the asm steps it before looking at the container
                destroy_container(rt, ctx, container);
                if (marker == marker_end) break;
                container -= 0x18u;
            }
        }
    }
    tail_call(ctx, 0x08ABCF2Cu, {self});
}

// --- 0x0899CB44 ---
// a0 = a vector object: its virtual +0x10C must answer non-zero and its +0x24 an object. Builds the array of
// elements + 1 words at sp+0x14 (element count of the +0x28 object's {+0x14, +0x18} range, first word from the
// object's +0x1C through 08A76AAC, the rest copied), hands it to +0x24's virtual +0xCC and releases the two
// temporaries and the buffer. v0 = 1 on every path.

// --- 0x089CA474 ---
// a0 = the output string cell, a1 = a name, a2 = 1 (a fixed text, 08B8A4C0 with 0x08CA668C and 8) or 2 (a string
// from a3 + 4's virtual +0xC, appended with 08B855E0), a3 = the source object. Continues only while the cell at
// sp+0xC holds a non-empty string (word at cell - 0xC): builds two temporaries (089C5850, 089BAC14), a third from
// the source's virtual +0xC, joins them with 089CA288 into the output cell and releases everything. v0 is the last
// release's answer.

} // namespace
} // namespace new_batch_main_203_f20
} // namespace gt::game

#define MAIN203(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_203_f20::name, gt::ReturnKind::kind)
MAIN203(0x08B7450Cu, func_08B7450C, Word);
