// Structured rewrites of functions from 088BB178 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BB178 {

using namespace gt::game::structured;

namespace {

// A tail call with one float argument in f12.
static void float_call_tail_531(AllegrexContext &ctx, float value, u32 target, std::initializer_list<u32> arguments) {
    ctx.fpr[12] = value;
    tail_call(ctx, target, arguments);
}

} // namespace

} // namespace st_088BB178
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BB178;

// Builds a generated record at `out` from `base`+`offset` (two default-100 percentages), `record2` (level byte and a
// letter byte) and `record3` (+0xC word); `block` holds the gates at +0xE/+0xF, the two 0x089468C0 handles at +0x228/+0x234
// and the bytes +8/+0xA/+0xB copied to out. Returns base->+0xA (v0) and base->+0xB (v1).
GT_FUNCTION(0x088BB178u, func_088BB178, Void, (Game &game, u32 out, u32 base, u32 record2, u32 record3, u32 block, u32 offset)) {
    Frame frame(game, 0x30u);
    const u32 pair = base + offset;
    u32 first = u8_at(game, pair);
    u32 second = u8_at(game, pair + 4u);
    const u32 gate = u8_at(game, block + 0xFu);
    if (first == 0u) first = 100u;
    if (second == 0u) second = 100u;
    const s32 word_c = s32_at(game, record3 + 0xCu);
    u32 extra = 0u;
    if (gate == 0u) {
        first -= static_cast<u32>(7 * (word_c % 3));
    }
    if (u8_at(game, block + 0xEu) == 0u) {
        const s32 seven = word_c * 7;
        const s32 divided = seven / 5;
        const u32 remainder5 = static_cast<u32>(divided) * 5u - static_cast<u32>(seven);
        const u32 sign = static_cast<u32>(word_c) >> 31u;
        const u32 parity = ((static_cast<u32>(word_c) + sign) & 1u) - sign;
        second -= parity * 4u;
        extra = remainder5 * 2u;
    }
    const u32 letter_source = u8_at(game, record2 + 3u);
    const float scale = float_of(0x3C23D70Au);
    const u32 letter = (static_cast<u32>((word_c + 1) % 3) * 3u) + 0x61u;
    const float letter_a = psp_mul(static_cast<float>(static_cast<s32>(letter_source * 5u)), scale);
    const float letter_b = psp_mul(static_cast<float>(static_cast<s32>(letter)), scale);
    put_float(game, out + 0x14u, psp_mul(letter_a, letter_b));
    const u32 percent = u8_at(game, base + 9u);
    put8(game, out + 0x97u, percent);
    if (percent != 0u) {
        const float share = static_cast<float>(static_cast<s32>((percent - 1u) & 0xFFu)) / 100.0f;
        const float scaled_first = func_089468C0(game, block + 0x228u, share);
        first = static_cast<u32>(gt::trunc_word(static_cast<float>(static_cast<s32>(first)) * scaled_first));
        const float scaled_second = func_089468C0(game, block + 0x234u, share);
        second = static_cast<u32>(gt::trunc_word(static_cast<float>(static_cast<s32>(second)) * scaled_second));
    }
    if (first != 100u) put_float(game, out + 4u, psp_mul(static_cast<float>(static_cast<s32>(first)), scale));
    if (second != 100u) put_float(game, out + 0xCu, psp_mul(static_cast<float>(static_cast<s32>(second)), scale));
    const s32 level = static_cast<s32>(u8_at(game, record2 + 2u)) - 100;
    const float level_scale = float_of(0x3E8E38E4u);
    const float height = psp_mul(static_cast<float>(level), level_scale);
    put_float(game, out + 0x10u, height);
    if (extra != 0u) {
        put_float(game, out + 0x10u, height + psp_mul(static_cast<float>(static_cast<s32>(extra)), level_scale));
    }
    const u32 kind = u8_at(game, base + 8u);
    put8(game, out + 0x96u, kind < 6u ? kind : 0u);
    const u32 low = u8_at(game, base + 0xAu);
    put8(game, out + 0x98u, low);
    const u32 high = u8_at(game, base + 0xBu);
    put8(game, out + 0x99u, high);
}

// Runs 0x088BAE08(self, a1, a3, t0) and 0x088BB3F8(self, list), then, when 0x08949A08(list->+0) is nonzero, scales the
// float at self+8 by 0.95. `a1`, `a3`, `t0` are passed straight through to the first call.
GT_FUNCTION(0x088BB44Cu, func_088BB44C, Void, (Game &game, u32 self, u32 a1, u32 list, u32 a3, u32 a4)) {
    Frame frame(game, 0x10u);
    func_088BAE08(game, self, a1, a3, a4);
    func_088BB3F8(game, self, list);
    if (func_08949A08(game, word(game, list)) != 0u) {
        put_float(game, self + 8u, psp_mul(float_at(game, self + 8u), float_of(0x3F733333u)));
    }
}

// Looks up `object` with 0x088BBC40; when found, copies the entry's float at +0x14 (from 0x088BBC70(object, 1)) into
// `out` if non-null, and returns f0 = the float at word(object+0x24)+0x1C with v0 = that word. Otherwise f0 = 0.
GT_FUNCTION(0x088BBCF8u, func_088BBCF8, Float, (Game &game, u32, u32 object, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 found = func_088BBC40(game, object);
    if (found == 0u) {
        return 0.0f;
    }
    if (out != 0u) {
        const u32 entry = func_088BBC70(game, object, 1u);
        put_float(game, out, float_at(game, entry + 0x14u));
    }
    const u32 holder = word(game, object + 0x24u);
    return float_at(game, holder + 0x1Cu);
}

// Looks up `key` with 0x088BBC40; when found, 0x088BBDB8(key) answers an object and f0 = its float at +0x14,
// otherwise f0 = 0.
GT_FUNCTION(0x088BBE0Cu, func_088BBE0C, Float, (Game &game, u32, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 found = func_088BBC40(game, key);
    if (found == 0u) {
        return 0.0f;
    }
    const u32 object = func_088BBDB8(game, key);
    return float_at(game, object + 0x14u);
}

} // namespace gt::game
