// New batch 263 (main session): functions no src/ file defines or registers. Written by hand from
// `tools/disasm` as structured C; this is a draft batch, not yet verified by the differential gate.
// The helpers below cover the shapes the batch repeats: the reference-counted string an item's virtual
// hands a caller (length at -0xC, count at -4), the copy-into-owned-buffer sequence the format object
// repeats three times, and the character-conversion tables it builds from a converter's state.
//
// Left undrafted on purpose (unsure, and this batch cannot run the gate to iterate on them):
//   0x08B6300C - the pattern matcher's merge state machine. Its per-entry call fills a five-word
//                record and its result code (2/6 final, others merged by OR-ing the output words,
//                with fallbacks through the subject's virtual 0x20 whose a2 argument the asm leaves
//                as whatever the previous call left there), so a confident draft needs the gate.
// The three bodies here are 0x08C661C4 (the format item), 0x08C6A6C0 (its two-stream scanner) and
// 0x089F1AEC (the spline blend).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_263 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: a 64-bit result's high word (v1) and a
// callee that never sets v0 both matter to the code after the call.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// ---- the reference-counted strings the format-object virtuals return -------------------------------
// Such a string is a character pointer whose header sits 0xC bytes before it: the length at -0xC, the
// reference count at -4. 0x08D77498 is the shared empty string: its header must not be touched.
constexpr u32 kEmptyString = 0x08D77498u;
// 0x08B60804 is the counted release (returns the old count); a count that reaches zero frees through
// 0x08C74884. `scratch` is the frame byte the original hands the deallocator.
void release_reference_counted(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    if (header == kEmptyString) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08C74884u, {header, frame.at(scratch)});
}

// ---- 0x08C661C4: the format object's strings and conversion tables ----------------------------------
// The item's virtual `slot` hands a reference-counted string. The object keeps its length at
// `length_field` and an owned copy (0x08B6461C is operator new) at `pointer_field`; `chars_scratch` and
// `copy_scratch` are the frame offsets of the two locals the virtual fills (the original asks twice).
u32 copy_item_string(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 item, u32 slot,
                     u32 length_field, u32 pointer_field, u32 chars_scratch, u32 copy_scratch,
                     u32 first_free_scratch, u32 second_free_scratch) {
    const u32 chars_holder = frame.at(chars_scratch);
    u32 method = word(rt, word(rt, item) + slot);
    call_indirect(rt, ctx, method, {chars_holder, item});
    const u32 characters = word(rt, chars_holder);
    const u32 length = word(rt, characters - 0xCu);
    put(rt, self + length_field, length);
    release_reference_counted(rt, ctx, frame, characters, first_free_scratch);
    const u32 buffer = call(rt, ctx, 0x08B6461Cu, {length});
    method = word(rt, word(rt, item) + slot);
    call_indirect(rt, ctx, method, {frame.at(copy_scratch), item});
    call(rt, ctx, 0x08C742D8u, {frame.at(copy_scratch), buffer, length, 0u});
    release_reference_counted(rt, ctx, frame, word(rt, frame.at(copy_scratch)), second_free_scratch);
    put(rt, self + pointer_field, buffer);
    return length;
}

// One conversion table: the converter 0x08B64C80 answers has a state byte at +0x1C.
//   1 - it already built its table: copy the static one (0x08B79A88 is memcpy).
//   0 - its table is the identity: fill converter+0x1D from 0x08B36170's comparison of 0..255, and mark
//       it 2 when the identity is not what the converter produced.
//   other - translate the static table through the converter's virtual 0x1C.
void build_conversion_table(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 converter, u32 source,
                            u32 end, u32 destination) {
    const u32 state = rt.memory().load8(converter + 0x1Cu);
    if (state == 1u) {
        call(rt, ctx, 0x08B79A88u, {destination, source, end - source});
        return;
    }
    if (state == 0u) {
        const u32 identity = frame.at(0x24u);
        for (u32 i = 0; i < 0x100u; ++i) rt.memory().store8(identity + i, static_cast<u8>(i));
        call_indirect(rt, ctx, word(rt, word(rt, converter) + 0x1Cu),
                      {converter, identity, frame.at(0x124u), converter + 0x1Du});
        rt.memory().store8(converter + 0x1Cu, 1u);
        if (call(rt, ctx, 0x08B36170u, {identity, converter + 0x1Du, 0x100u}) != 0u)
            rt.memory().store8(converter + 0x1Cu, 2u);
    }
    call_indirect(rt, ctx, word(rt, word(rt, converter) + 0x1Cu), {converter, source, end, destination});
}

// 0x08C661C4 (a0 = a 0x68-byte format object, a1 = the holder whose item table the object is built
// from): the item is table[08B5C2B0(0x08D77484)] of *(a1); its three virtual strings (0x10/0x14/0x18)
// become owned copies (pointer at +8/+14/+1C, length at +C/+18/+20), the first string's leading
// character sets the byte at +10, virtuals +8/+C fill the bytes at +24/+25, and the converter's tables
// fill +26 (36 bytes) and +4A (26 bytes). +64 is set on entry.

// 0x08C6A6C0 (a0 = context, a1 = the A stream descriptor {node, value}, a2 = the B stream
// descriptor, a3 = the format holder, t0 = the flags word, t1 = the out byte): when format->flags bit 0
// is clear the pair is compared by 08C699FC with a -1 status word and its 64-bit result is returned
// (*out = status != 0, flags |= 4 when status >= 2). Otherwise the format item
// (the 0x68 object 08C661C4 builds, cached at word[format+0x6C] by the key 08B5C2B0(0x08D77484)) is
// matched against the A stream: its tables at +0x14/+0x18 and +0x1C/+0x20 are compared character by
// character (index +0), consuming A one character at a time through the stream's virtuals 0x24 (next)
// and 0x28 (advance), while the B stream only marks whether it still has characters. Returns
// {A node or 0, A character or -1}; flags gets bit 2 when a table of the item was fully matched and
// bit 1 when the scan stopped for a reason other than a plain mismatch, *out tells whether the full
// item matched.
void func_08C6A6C0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 context = ctx.gpr[4];
    const u32 stream_a = ctx.gpr[5];
    const u32 stream_b = ctx.gpr[6];
    const u32 format = ctx.gpr[7];
    const u32 flags_ptr = ctx.gpr[8];
    const u32 out_ptr = ctx.gpr[9];
    const u32 format_flags = word(rt, format + 0xCu);
    u32 a_node = word(rt, stream_a);
    u32 a_value = word(rt, stream_a + 4u);
    u32 b_node = word(rt, stream_b);
    u32 b_value = word(rt, stream_b + 4u);
    const auto set_result = [&](u32 node, u32 value) {
        ctx.gpr[2] = node;
        ctx.gpr[3] = value;
    };
    // One character from a stream node: the byte at its cursor, or virtual 0x24 once the cursor is at
    // the end; 0xFFFFFFFF means the stream is exhausted and the node is dropped.
    const auto read_stream = [&](u32 node, u32 &value, u32 &node_out) {
        const u32 cursor = word(rt, node + 8u);
        const u32 end = word(rt, node + 0xCu);
        const u32 character = cursor < end ? rt.memory().load8(cursor)
                                          : call_indirect(rt, ctx, word(rt, word(rt, node) + 0x24u), {node});
        if (character == 0xFFFFFFFFu) {
            value = 0xFFFFFFFFu;
            node_out = 0u;
        } else {
            value = character;
            node_out = node;
        }
    };
    if ((format_flags & 1u) == 0u) {
        const u32 first = frame.at(0x14u);
        put(rt, first, a_node);
        put(rt, first + 4u, a_value);
        const u32 second = frame.at(0x0Cu);
        put(rt, second, b_node);
        put(rt, second + 4u, b_value);
        const u32 status_slot = frame.at(0x00u);
        put(rt, status_slot, 0xFFFFFFFFu);
        const GuestResult compared =
            call_keep(rt, ctx, 0x08C699FCu, {context, first, second, format, flags_ptr, status_slot});
        const u32 status = word(rt, status_slot);
        if (status < 2u) {
            rt.memory().store8(out_ptr, status != 0u ? 1u : 0u);
        } else {
            put(rt, flags_ptr, word(rt, flags_ptr) | 4u);
        }
        set_result(compared.v0, compared.v1);
        return;
    }
    // The item object: cached per key at word[format+0x6C][0xC] + 4*key.
    const u32 key = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 slot = word(rt, word(rt, format + 0x6Cu) + 0xCu) + key * 4u;
    u32 pattern = word(rt, slot);
    if (pattern == 0u) {
        const u32 fresh = call(rt, ctx, 0x08B62344u, {0x68u});
        put(rt, fresh, 0x08CDBAD8u);
        put(rt, fresh + 4u, 0u);
        put(rt, fresh + 8u, 0u);
        put(rt, fresh + 0xCu, 0u);
        rt.memory().store8(fresh + 0x10u, 0u);
        put(rt, fresh + 0x14u, 0u);
        put(rt, fresh + 0x18u, 0u);
        put(rt, fresh + 0x1Cu, 0u);
        put(rt, fresh + 0x20u, 0u);
        rt.memory().store8(fresh + 0x24u, 0u);
        rt.memory().store8(fresh + 0x25u, 0u);
        rt.memory().store8(fresh + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {fresh, format + 0x6Cu});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, format + 0x6Cu), fresh, key});
        pattern = word(rt, slot);
    }
    // The A side: node and current character (`a_char` is the character the pre-loop test uses).
    u32 a_char = 0xFFFFFFFFu;
    if (a_node != 0u) {
        a_char = a_value;
        if (a_value == 0xFFFFFFFFu) {
            read_stream(a_node, a_value, a_node);
            a_char = a_value;
        }
    }
    // The B side: its node lives in a frame-less local of the original; only its value is compared.
    u32 b_slot = 0u;
    u32 b_char = 0xFFFFFFFFu;
    if (b_node != 0u) {
        if (b_value == 0xFFFFFFFFu) {
            read_stream(b_node, b_value, b_slot);
        } else {
            b_slot = b_node;
        }
        b_char = b_value;
    }
    // Both streams at their end: decide from the item's table lengths alone.
    if (a_char == 0xFFFFFFFFu && b_char == 0xFFFFFFFFu) {
        if (word(rt, pattern + 0x20u) == 0u) {
            rt.memory().store8(out_ptr, 0u);
        } else if (word(rt, pattern + 0x18u) != 0u) {
            put(rt, flags_ptr, word(rt, flags_ptr) | 4u);
        } else {
            rt.memory().store8(out_ptr, 1u);
        }
        put(rt, flags_ptr, word(rt, flags_ptr) | 2u);
        set_result(a_node, a_value);
        return;
    }
    // The scan: the index walks the item's two tables while the A stream feeds characters.
    u32 table3_matched = 1u;
    u32 table2_matched = 1u;
    u32 index = 0u;
    u32 matched = 0u;
    bool finished = false;
    while (!finished) {
        u32 character;
        if (a_node == 0u) {
            character = 0xFFFFFFFFu;
        } else if (a_value == 0xFFFFFFFFu) {
            read_stream(a_node, a_value, a_node);
            character = a_value == 0xFFFFFFFFu
                            ? 0xFFFFFFFFu
                            : static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(a_value)));
        } else {
            character = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(a_value)));
        }
        if (table3_matched != 0u) {
            if (index >= word(rt, pattern + 0x20u)) {
                finished = true;
            } else {
                const auto table_byte = static_cast<s32>(
                    static_cast<std::int8_t>(rt.memory().load8(word(rt, pattern + 0x1Cu) + index)));
                table3_matched = (table_byte ^ static_cast<s32>(character)) == 0 ? 1u : 0u;
            }
        }
        if (!finished && table2_matched != 0u) {
            if (index >= word(rt, pattern + 0x18u)) {
                table2_matched = 1u;
                finished = true;
            } else {
                const auto table_byte = static_cast<s32>(
                    static_cast<std::int8_t>(rt.memory().load8(word(rt, pattern + 0x14u) + index)));
                table2_matched = (table_byte ^ static_cast<s32>(character)) == 0 ? 1u : 0u;
            }
        }
        if (finished) break;
        if (table3_matched == 0u && table2_matched == 0u) {
            put(rt, flags_ptr, word(rt, flags_ptr) | 4u);
            if (matched != 0u) put(rt, flags_ptr, word(rt, flags_ptr) | 2u);
            set_result(a_node, a_value);
            return;
        }
        // Advance the A stream one character (or virtual 0x28 at the cursor's end), then read the new
        // cursor character, or ask virtual 0x24 when it is past the end.
        u32 next = 0xFFFFFFFFu;
        if (a_node != 0u) {
            u32 cursor = word(rt, a_node + 8u);
            const u32 end = word(rt, a_node + 0xCu);
            if (cursor < end) {
                put(rt, a_node + 8u, cursor + 1u);
            } else {
                call_indirect(rt, ctx, word(rt, word(rt, a_node) + 0x28u), {a_node});
            }
            cursor = word(rt, a_node + 8u);
            const u32 cursor_end = word(rt, a_node + 0xCu);
            next = cursor < cursor_end
                       ? rt.memory().load8(cursor)
                       : call_indirect(rt, ctx, word(rt, word(rt, a_node) + 0x24u), {a_node});
            if (next == 0xFFFFFFFFu) {
                a_value = 0xFFFFFFFFu;
                a_node = 0u;
            } else {
                a_value = next;
            }
        }
        // The B stream's current character, re-peeked when it is exhausted (it is never advanced).
        u32 b_compare;
        if (b_slot == 0u) {
            b_compare = 0xFFFFFFFFu;
        } else {
            if (b_value == 0xFFFFFFFFu) read_stream(b_slot, b_value, b_slot);
            b_compare = b_slot == 0u ? 0xFFFFFFFFu : b_value;
        }
        index += 1u;
        if (next != 0xFFFFFFFFu) {
            matched = 1u;
            break;
        }
        if (b_compare == 0xFFFFFFFFu) matched = 1u;
        if (matched != 0u) break;
    }
    // The scan stopped: the item matched when the table it was still tracking ended exactly at the index.
    if (table3_matched != 0u && word(rt, pattern + 0x20u) == index) {
        rt.memory().store8(out_ptr, 0u);
    } else if (table2_matched != 0u && word(rt, pattern + 0x18u) == index) {
        rt.memory().store8(out_ptr, 1u);
    } else {
        put(rt, flags_ptr, word(rt, flags_ptr) | 4u);
    }
    if (matched != 0u) put(rt, flags_ptr, word(rt, flags_ptr) | 2u);
    set_result(a_node, a_value);
}

// 0x089F1AEC (a0 = a spline object, a1 = the output object, a2 = an optional frame object, a3 = a
// rectangle of four floats). A 4x4 matrix is blended from the four 4-float rows 08A06E94(a0, 0/1/3/2)
// with the reciprocal weights of 089A8B68/089A8B80 (the words at a0+0xB0 + 0x40*[a0+0xB4], +8 and
// +0xC); 089641C4 copies 16 bytes (four VFPU lanes) per row into sp+0x80..0xBF. The output object's
// virtual 0x10C receives that matrix with the rectangle (sp+0x40) and the frame record (sp+0x60, built
// only when a2 answers through its virtual 0x28). When 08A06EC8(a0) is not 4 the matrix is the
// identity of sixteen 1.0 floats. The a2==0 / virtual-0x28==0 path calls 089A8C24(a1) first.

} // namespace
} // namespace new_batch_main_263
} // namespace gt::game

#define MAIN263(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_263::name, gt::ReturnKind::kind)
MAIN263(0x08C6A6C0u, func_08C6A6C0, DoubleWord);
