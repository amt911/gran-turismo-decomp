// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Runtime &rt, u32 to, u32 from, u32 words) {
    for (u32 index = 0u; index != words; ++index) put(rt, to + 4u * index, word(rt, from + 4u * index));
}

u32 float_to_u32(float value) {
    if (value >= 2147483648.0f) return static_cast<u32>(gt::trunc_word(value - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

u32 pack_alpha(float value) {
    const u32 index = float_to_u32(value);
    return index < 0x100u ? ((index << 24u) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

} // namespace

// 0x088C9C08 (a0 = this, a1 = the argument handed on): the sprite-batch builder its sibling 0x088C9F48 calls. With
// word(this + 0x28) rows it runs, 0x3F0 bytes per row and two passes of 20 records of 0x18 bytes per row (the blocks at
// this + 0xAB0 + 24*index + pass*0x1F8 + row*0x3F0): each record's four 0x18-byte corner vectors (offset +0xC of the
// record and of the next one, plus the two records themselves) are read into the frame by 0x088C98F0, run through
// 0x08B5A7F0, and the four vertices (0x18 bytes each: 0, 0.0f, the colour, the three floats) are written into a
// 0x60-byte object from 0x08B550E0(0x60). The colour is 0xFFFFFFFF and the two "alpha" fields are 204.0f, except the
// first record's first alpha (0.0f) and the last record's others (0.0f, which keeps the sibling colour); then
// 0x08B569A0(the third vertex), 0x08B56510, 0x08B555F8(object), 0x08B556A0(0, 0, 0x103, 0, 3, 0x103),
// 0x08B55588(4, 4) and 0x08B56940 run per record. v0 = word(this + 0x28) when it is not positive (0 at the end).
// The four-byte colour field of a vertex is (alpha << 24) | 0xFFFFFF for an alpha under 0x100, else 0xFFFFFFFF; the
// second pair ORs (alpha << 24) or 0x00FF0000 into the colour already built.
GT_FUNCTION(0x088C9C08u, func_088C9C08, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x90u);
    func_08AF26F0(game, argument_value);
    func_08B56A00(game, 0u);
    const s32 rows = signed_of(word(game, self + 0x28u));
    if (rows <= 0) {
        return;
    }
    const float one = 1.0f;
    u32 row_offset = 0u;  // sp + 0x48
    for (s32 row = 0; row < rows; ++row) {
        u32 pass = 0u;        // sp + 0x40
        u32 block = 0u;       // fp
        do {
            for (u32 index = 0u; index != 20u; ++index) {
                const u32 record = self + 0xAB0u + 24u * index + block + row_offset;
                const u32 next_record = self + 0xAB0u + 24u * (index + 1u) + block + row_offset;
                const float first_alpha = index == 0u ? 0.0f : 204.0f;
                const u32 object = func_08B550E0(game, 0x60u);
                const u32 colour = pack_alpha(first_alpha);
                func_088C98F0(game, record + 0xCu, frame.at(0x00u));
                func_088C98F0(game, record, frame.at(0x10u));
                func_088C98F0(game, next_record, frame.at(0x20u));
                func_088C98F0(game, next_record + 0xCu, frame.at(0x30u));
                for (u32 corner = 0u; corner != 4u; ++corner)
                    func_08B5A7F0(game, frame.at(0x10u * corner), frame.at(0x10u * corner));
                put(game, object + 0x00u, 0u);
                put_float(game, object + 0x04u, 0.0f);
                put(game, object + 0x08u, colour);
                put(game, object + 0x0Cu, word(game, frame.at(0x00u)));
                put(game, object + 0x10u, word(game, frame.at(0x04u)));
                put(game, object + 0x14u, word(game, frame.at(0x08u)));
                put_float(game, object + 0x18u, one);
                put_float(game, object + 0x1Cu, 0.0f);
                put(game, object + 0x20u, colour);
                put(game, object + 0x24u, word(game, frame.at(0x10u)));
                put(game, object + 0x28u, word(game, frame.at(0x14u)));
                put(game, object + 0x2Cu, word(game, frame.at(0x18u)));
                const float second_alpha = index == 19u ? 0.0f : 204.0f;
                const u32 second = float_to_u32(second_alpha);
                const u32 second_colour = (second < 0x100u ? (second << 24u) : 0x00FF0000u) | colour;
                put(game, object + 0x30u, 0u);
                put_float(game, object + 0x34u, one);
                put(game, object + 0x38u, second_colour);
                put(game, object + 0x3Cu, word(game, frame.at(0x30u)));
                put(game, object + 0x40u, word(game, frame.at(0x34u)));
                put(game, object + 0x44u, word(game, frame.at(0x38u)));
                put_float(game, object + 0x48u, one);
                put_float(game, object + 0x4Cu, one);
                put(game, object + 0x50u, second_colour);
                put(game, object + 0x54u, word(game, frame.at(0x20u)));
                put(game, object + 0x58u, word(game, frame.at(0x24u)));
                put(game, object + 0x5Cu, word(game, frame.at(0x28u)));
                func_08B569A0(game);
                func_08B56510(game);
                func_08B555F8(game, object);
                func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
                func_08B55588(game, 4u, 4u);
                func_08B56940(game);
            }
            ++pass;
            block += 0x1F8u;
        } while (pass != 2u);
        row_offset += 0x3F0u;
    }
}

// 0x08C4C0A0 (a0 = vector, a1 = position, a2 = count, a3 = value): the same fill-insert for 112-byte elements
// (0xB6DB6DB7 after an arithmetic >> 4, so element = 0x70). Same shape as func_08BF1298: room path (the value to the
// frame temporary at +0xC, func_08C4AD04 constructing the last `count` elements past the end, the backwards element
// copy, func_08C4B078 filling) or the tail path (func_08C4AE48, func_08C4B0D0, func_08C4B078), and the full path
// (func_08B35DA0 allocation with func_08B5ADDC(0x08CB4AFC) beyond 0x2492492, func_08C4B3C0 prefix and tail,
// func_08C4B35C copies, func_08C498B4 destruction, func_08B35254 free). v0 = block + bytes on the full path, the last
// call's answer otherwise, and the caller's own v0 when count is 0.
GT_FUNCTION(0x08C4C0A0u, func_08C4C0A0, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0xC0u);
    put(game, frame.at(0x80u), count);
    if (count == 0u) return;
    constexpr u32 kElement = 0x70u;              // 112 bytes
    constexpr u32 kInverseSeven = 0xB6DB6DB7u;   // / 7 after an arithmetic >> 4, i.e. / 112 bytes
    const u32 end = word(game, vector + 4u);
    const u32 spare = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 4) * kInverseSeven;
    if (spare < count) {
        const u32 begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4) * kInverseSeven;
        put(game, frame.at(8u), size);
        if (0x2492492u - size < count) func_08B5ADDC(game, 0x08CB4AFCu);
        const u32 grow = count < size ? size : count;  // _M_check_len's max(size, count)
        const u32 length = size + grow;
        u32 bytes = 0u;
        u32 block = 0u;
        u32 front = begin;
        if (length < size) {
            bytes = 0xFFFFFFE0u;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
            front = word(game, vector);
        } else if (length != 0u) {
            bytes = (length << 7) - (length << 4);  // 112 * length
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
            front = word(game, vector);
        }
        const u32 prefix_end = func_08C4B3C0(game, front, position, block);
        func_08C4B35C(game, prefix_end, count, value);
        const u32 new_end =
            func_08C4B3C0(game, position, word(game, vector + 4u), prefix_end + count * kElement);
        func_08C498B4(game, word(game, vector), word(game, vector + 4u));
        const u32 old = word(game, vector);
        if (old != 0u) gt_libc_free(game, old);
        put(game, vector + 8u, block + bytes);
        put(game, vector + 4u, new_end);
        put(game, vector, block);
        return;
    }
    const u32 temporary = frame.at(0xCu);
    copy_words(game, temporary, value, 28u);
    const u32 after_units = static_cast<u32>(signed_of(end - position) >> 4);
    const u32 after = after_units * kInverseSeven;
    if (count < after) {
        func_08C4AD04(game, end - count * kElement, end, end);
        const u32 source_end = end - count * kElement;
        const u32 moved = static_cast<u32>(signed_of(source_end - position) >> 4) * kInverseSeven;
        put(game, vector + 4u, word(game, vector + 4u) + count * kElement);
        if (signed_of(moved) > 0) {
            u32 from = source_end;
            u32 to = end;
            for (u32 index = 0u; index != moved; ++index) {
                from -= kElement;
                to -= kElement;
                copy_words(game, to, from, 28u);
            }
        }
         // the fill leaves v0 alone for an empty range
        func_08C4B078(game, position, position + count * kElement, temporary);
        return;
    }
    func_08C4AE48(game, end, count - after, temporary);
    put(game, vector + 4u, word(game, vector + 4u) + (count - after) * kElement);
    func_08C4B0D0(game, position, end, word(game, vector + 4u));
    put(game, vector + 4u, word(game, vector + 4u) + (after_units << 4));
    func_08C4B078(game, position, end, temporary);
}

} // namespace gt::game
