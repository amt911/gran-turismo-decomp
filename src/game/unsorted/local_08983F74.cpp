// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_cell(Game &game, u32 data, u32 flag) {
      // the delay slot of the beq
    if (data - 0xCu == 0x08D74FD0u) return;
    const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)func_08B8542C(game, data - 0xCu);
}

u32 ins_bits(u32 target, u32 source, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((source << pos) & mask);
}

} // namespace

// func_08983F74(this, object): copies the settings of `this` into the record r = D_08CF68E8 (the word at that address) using the answers of `object`'s accessors: s = func_089A8BF4(object) (a float) goes to func_08A4D57C(r, this[0x30]) and, as f12, to the two func_08964254 calls (this + 0x50, this + 0x80) whose results are stored in r[0x40] / r[0x44]; r[0x20] / r[0x24] / r[0x5C] /
// r[0x60] / r[0x64] / r[0x68] copy the floats at this + 0xBC, 0xC0, 0x48, 0x70, 0xA4, 0xA0; the flag word r[0x58] takes this[0x34] at bit 10, this[0x35] at 11, this[0x39] at 14, this[0x36] at 9 (a third func_08964254(this + 0x10, s) gives r[0x3C]), this[0xA8] at 12; then four more accessors (func_089A8B38 / B50 / B68 / B80) give the floats a, b, c, d and r[0x48] = a, r[0x4C] = b, r[0x50] = a + c, r[0x54] = b + d.
// With this[0x38] set func_08A4CCE8(r, this[0x3C]) is called (its low byte is stored at r[0x58], bit 8 is set); otherwise func_08A4D738(r, this[0xB4], this[0xB8]). When func_089A8CE0(object) is non-zero, bit 13 is set, the virtual slot 0x138 of the object runs with (object, 1) and its four floats at object + 0x140 are copied to r + 0x10; otherwise bit 13 is cleared. Bit 16 takes this[0xA9]. v0 = r[0x58].
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (visible != 0u)`
GT_FUNCTION(0x08983F74u, func_08983F74, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 record = word(game, 0x08CF68E8u);  // s0, the delay slot of the first jal
    const float scale = func_089A8BF4(game, object);  // f20
    func_08A4D57C(game, record, word(game, self + 0x30u));
    put_float(game, record + 0x20u, float_at(game, self + 0xBCu));
    put_float(game, record + 0x24u, float_at(game, self + 0xC0u));
    put_float(game, record + 0x5Cu, float_at(game, self + 0x48u));  // the delay slot of the jal
    const u32 first = func_08964254(game, self + 0x50u, scale);
    put(game, record + 0x40u, first);
    put_float(game, record + 0x60u, float_at(game, self + 0x70u));  // the delay slot of the jal
    const u32 second = func_08964254(game, self + 0x80u, scale);
    put(game, record + 0x44u, second);
    put_float(game, record + 0x68u, float_at(game, self + 0xA0u));
    put_float(game, record + 0x64u, float_at(game, self + 0xA4u));
    u32 flags = word(game, record + 0x58u);
    flags = ins_bits(flags, u8_at(game, self + 0x34u), 10u, 1u);
    flags = ins_bits(flags, u8_at(game, self + 0x35u), 11u, 1u);
    flags = ins_bits(flags, u8_at(game, self + 0x39u), 14u, 1u);
    flags = ins_bits(flags, u8_at(game, self + 0x36u), 9u, 1u);
    put(game, record + 0x58u, flags);  // the delay slot of the jal
    const u32 third = func_08964254(game, self + 0x10u, scale);
    put(game, record + 0x3Cu, third);
    flags = ins_bits(word(game, record + 0x58u), u8_at(game, self + 0xA8u), 12u, 1u);
    put(game, record + 0x58u, flags);  // the delay slot of the jal
    const float a = func_089A8B38(game, object);
    const float b = func_089A8B50(game, object);
    const float c = func_089A8B68(game, object);
    const float d = func_089A8B80(game, object);
    put_float(game, record + 0x48u, a);
    put_float(game, record + 0x50u, a + c);
    put_float(game, record + 0x54u, b + d);
    put_float(game, record + 0x4Cu, b);
    if (u8_at(game, self + 0x38u) != 0u) {
        const u32 low = func_08A4CCE8(game, record, word(game, self + 0x3Cu));
        put8(game, record + 0x58u, low);
        flags = word(game, record + 0x58u) | 0x100u;
        put(game, record + 0x58u, flags);
    } else {
        func_08A4D738(game, record, float_at(game, self + 0xB4u), float_at(game, self + 0xB8u));
    }
    const u32 visible = func_089A8CE0(game, object);
    if (visible != 0u) {
        flags = word(game, record + 0x58u) | 0x2000u;
        put(game, record + 0x58u, flags);
        call_address(game, word(game, word(game, object) + 0x138u), {object, 1u});
        const u32 floats = object + 0x140u;  // addiu v0, s2, 0x140
        const float x0 = float_at(game, object + 0x140u), x1 = float_at(game, floats + 4u);
        flags = word(game, record + 0x58u);
        put_float(game, record + 0x10u, x0);
        put_float(game, record + 0x14u, x1);
        put_float(game, record + 0x18u, float_at(game, floats + 8u));
        put_float(game, record + 0x1Cu, float_at(game, floats + 0xCu));
    } else {
        flags = ins_bits(word(game, record + 0x58u), 0u, 13u, 1u);
        put(game, record + 0x58u, flags);
    }
    flags = ins_bits(flags, u8_at(game, self + 0xA9u), 16u, 1u);
    put(game, record + 0x58u, flags);
}

// func_08B544B0(a0, a1, bytes, count): writes a command run into the graphics library's display list (pointer D_08D6CE5C): n = (bytes + 3) & ~3 rounded to words / 4; D_08D6CDE4 = the list pointer + 8; each of the `count` entries stores the words {0xEB000000 | (offset & 0x3FF), 0xEC000000 | ((i & 0x3FF) << 10), 0xEE000000 | ((n - 1) & 0x3FF), 0xEA000000} at the list pointer + 8 + 16 * i
// (the offset grows by n); a jump word {0x10000000 | (end >> 24) << 16, 0x08000000 | (end & 0xFFFFFF)} opens the run and 0x0B000000 closes it; D_08D6CE5C = end. Then func_08B55AF8(0, a0, 4, 0x40), func_08B55860(a1, 3, 0x10), func_08B55924(0, 0x20, 0x20), func_08B557E0(0.0f, 0.0f), func_08B55820(n0 * D_08CB6198, count * D_08CB6198) with the float of `bytes` rounded and of `count`, ten func_08B55AAC(state, value) calls and a tail call to func_08B59838.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `const u32 words = static_cast<u32>(signed_of(signed_of(aligned) < 0 ? aligned + 3u : align`; `if (signed_of(count) > 0)`
GT_FUNCTION(0x08B544B0u, func_08B544B0, Void, (Game &game, u32 target, u32 second, u32 a2, u32 count)) {
    const Frame original_frame(game, 0x10u);
    const u32 aligned = (a2 + 3u) & ~3u;  // s0
    const u32 list = word(game, hot::kGuListPointer);   // t3
    const u32 words = static_cast<u32>(signed_of(signed_of(aligned) < 0 ? aligned + 3u : aligned) >> 2);  // a2
    put(game, 0x08D6CDE4u, list + 8u);
    u32 offset = 3u;       // t0
    u32 closing = 2u;      // v0
    if (signed_of(count) > 0) {
        u32 at = list;       // a1
        u32 position = 0u;   // t0
        for (u32 i = 0u; i != count; ++i, at += 0x10u) {
            put(game, at + 8u, ins_bits(0xEB000000u, position, 0u, 10u));
            put(game, at + 0xCu, ins_bits(0xEC000000u, i, 10u, 10u));
            position += words;
            put(game, at + 0x10u, ins_bits(0xEE000000u, words - 1u, 0u, 10u));
            put(game, at + 0x14u, 0xEA000000u);
        }
        offset = (count << 2) + 3u;
        closing = (count << 2) + 2u;
    }
    const u32 end = list + (offset << 2);  // t0
    put(game, list + (closing << 2), 0x0B000000u);
    put(game, list + 4u, ins_bits(0x08000000u, end, 0u, 24u));
    put(game, list, ins_bits(0x10000000u, end >> 24, 16u, 8u));
    put(game, hot::kGuListPointer, end);  // the delay slot of the jal
    func_08B55AF8(game, 0u, target, 4u, 0x40u);
    func_08B55860(game, second, 3u, 0x10u);
    func_08B55924(game, 0u, 0x20u, 0x20u);
    func_08B557E0(game, 0.0f, 0.0f);
    const float scale = float_at(game, 0x08CB6198u);
    const float f12 = static_cast<float>(signed_of(aligned)), f13 = static_cast<float>(signed_of(count));
    func_08B55820(game, hot::psp_mul(f12, scale), hot::psp_mul(f13, scale));
    for (const auto [state, value] : {std::pair<u32, u32>{9u, 0u}, {0xDu, 0u}, {8u, 0u}, {0x10u, 0u}, {0xEu, 0u}, {0xFu, 0xFFu}, {5u, 1u}, {6u, 1u}, {4u, 1u}, {3u, 1u}})
        func_08B55AAC(game, state, value);
    func_08B59838(game);
}

// func_08C30AD0(vector, position, value): insert a copy of the string `value` before `position` into a vector of string pointers {begin, end, capacity} (4-byte elements, the element copy is func_08B88F44(dest, source), the element assignment func_08B855E0(dest, source)). With room (end != capacity): a non-null end gets
// func_08B88F44(end, end - 4), the end grows by 4, a temporary at sp + 4 is made from `value` (func_08B88F44), n = (end' - 8 - position) >> 2 elements are moved up one slot from the last (func_08B855E0(dest, source)), position takes the temporary (func_08B855E0(position, sp + 4)) and the temporary is released (release_cell with a1 = sp).
// Without room: size = (end - begin) >> 2 (0x3FFFFFFF calls func_08B5ADDC(D_08CB2DA0)), bytes = 4 for an empty vector, size * 8 otherwise (-4 when the doubling overflowed), block = func_08A5BC20(bytes, 4), e = func_08C30A6C(begin, position, block, sp + 3), a non-null e gets func_08B88F44(e, value), last = func_08C30A6C(position, end, e + 4, sp + 2),
// func_08C309E8(begin, end, sp + 1) destroys the old elements, the old block is freed with func_08A5BC54(begin, ((capacity - begin) >> 2) * 4, 4) and the vector becomes {block, last, block + bytes}; v0 = block + bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (end != word(rt, vector + 8u))`; `if (end != 0u) (void)call_set(rt, ctx, 0x08B88F44u, {end, end - 4u});`; `if (signed_of(moved) > 0)`; `for (u32 done = 0u; done != moved; ++done)`; `if (size == 0x3FFFFFFFu) (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CB2DA0u});`; `bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;`; `if (e != 0u) (void)call_set(rt, ctx, 0x08B88F44u, {e, value});`
GT_FUNCTION(0x08C30AD0u, func_08C30AD0, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) (void)func_08B88F44(game, end, end - 4u);
        const u32 grown = word(game, vector + 4u) + 4u;
        put(game, vector + 4u, grown);
        const u32 temp = frame.at(4u);
        func_08B88F44(game, temp, value);
        const u32 top = word(game, vector + 4u);
        u32 source = top - 8u;
        const u32 moved = static_cast<u32>(signed_of(source - position) >> 2);
        if (signed_of(moved) > 0) {
            u32 dest = top - 4u;
            for (u32 done = 0u; done != moved; ++done) {
                dest -= 4u;
                source -= 4u;
                func_08B855E0(game, dest, source);
            }
        }
        func_08B855E0(game, position, temp);
          // v0 when the temporary holds the empty string
        release_cell(game, word(game, temp), frame.at(0u));
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (size == 0x3FFFFFFFu) (void)func_08B5ADDC(game, 0x08CB2DA0u);
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size << 1;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;
    }
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 e = func_08C30A6C(game, word(game, vector), position, block);
    if (e != 0u) (void)func_08B88F44(game, e, value);
    const u32 last = func_08C30A6C(game, position, word(game, vector + 4u), e + 4u);
    func_08C309E8(game, word(game, vector), word(game, vector + 4u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) (void)func_08A5BC54(game, old_begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, last);
    put(game, vector, block);
}

} // namespace gt::game
