// Structured rewrites of functions from 088BB178 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a generated record at `out` from `base`+`offset` (two default-100 percentages), `record2` (level byte and a
// letter byte) and `record3` (+0xC word); `block` holds the gates at +0xE/+0xF, the two 0x089468C0 handles at +0x228/+0x234
// and the bytes +8/+0xA/+0xB copied to out. Returns base->+0xA (v0) and base->+0xB (v1).
void func_088BB178(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    const u32 record2 = argument(ctx, 2);
    const u32 record3 = argument(ctx, 3);
    const u32 block = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 pair = base + offset;
    u32 first = u8_at(rt, pair);
    u32 second = u8_at(rt, pair + 4u);
    const u32 gate = u8_at(rt, block + 0xFu);
    if (first == 0u) first = 100u;
    if (second == 0u) second = 100u;
    const s32 word_c = s32_at(rt, record3 + 0xCu);
    u32 extra = 0u;
    if (gate == 0u) {
        first -= static_cast<u32>(7 * (word_c % 3));
    }
    if (u8_at(rt, block + 0xEu) == 0u) {
        const s32 seven = word_c * 7;
        const s32 divided = seven / 5;
        const u32 remainder5 = static_cast<u32>(divided) * 5u - static_cast<u32>(seven);
        const u32 sign = static_cast<u32>(word_c) >> 31u;
        const u32 parity = ((static_cast<u32>(word_c) + sign) & 1u) - sign;
        second -= parity * 4u;
        extra = remainder5 * 2u;
    }
    const u32 letter_source = u8_at(rt, record2 + 3u);
    const float scale = float_of(0x3C23D70Au);
    const u32 letter = (static_cast<u32>((word_c + 1) % 3) * 3u) + 0x61u;
    const float letter_a = psp_mul(static_cast<float>(static_cast<s32>(letter_source * 5u)), scale);
    const float letter_b = psp_mul(static_cast<float>(static_cast<s32>(letter)), scale);
    put_float(rt, out + 0x14u, psp_mul(letter_a, letter_b));
    const u32 percent = u8_at(rt, base + 9u);
    put8(rt, out + 0x97u, percent);
    if (percent != 0u) {
        const float share = static_cast<float>(static_cast<s32>((percent - 1u) & 0xFFu)) / 100.0f;
        const float scaled_first = call_float(rt, ctx, 0x089468C0u, {block + 0x228u}, {share});
        first = static_cast<u32>(gt::trunc_word(static_cast<float>(static_cast<s32>(first)) * scaled_first));
        const float scaled_second = call_float(rt, ctx, 0x089468C0u, {block + 0x234u}, {share});
        second = static_cast<u32>(gt::trunc_word(static_cast<float>(static_cast<s32>(second)) * scaled_second));
    }
    if (first != 100u) put_float(rt, out + 4u, psp_mul(static_cast<float>(static_cast<s32>(first)), scale));
    if (second != 100u) put_float(rt, out + 0xCu, psp_mul(static_cast<float>(static_cast<s32>(second)), scale));
    const s32 level = static_cast<s32>(u8_at(rt, record2 + 2u)) - 100;
    const float level_scale = float_of(0x3E8E38E4u);
    const float height = psp_mul(static_cast<float>(level), level_scale);
    put_float(rt, out + 0x10u, height);
    if (extra != 0u) {
        put_float(rt, out + 0x10u, height + psp_mul(static_cast<float>(static_cast<s32>(extra)), level_scale));
    }
    const u32 kind = u8_at(rt, base + 8u);
    put8(rt, out + 0x96u, kind < 6u ? kind : 0u);
    const u32 low = u8_at(rt, base + 0xAu);
    put8(rt, out + 0x98u, low);
    const u32 high = u8_at(rt, base + 0xBu);
    put8(rt, out + 0x99u, high);
    give_pair(ctx, low, high);
}

// Runs 0x088BAE08(self, a1, a3, t0) and 0x088BB3F8(self, list), then, when 0x08949A08(list->+0) is nonzero, scales the
// float at self+8 by 0.95. `a1`, `a3`, `t0` are passed straight through to the first call.
void func_088BB44C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088BAE08u, {self, argument(ctx, 1), argument(ctx, 3), argument(ctx, 4)});
    call(rt, ctx, 0x088BB3F8u, {self, list});
    if (call(rt, ctx, 0x08949A08u, {word(rt, list)}) != 0u) {
        put_float(rt, self + 8u, psp_mul(float_at(rt, self + 8u), float_of(0x3F733333u)));
    }
}

// Looks up `object` with 0x088BBC40; when found, copies the entry's float at +0x14 (from 0x088BBC70(object, 1)) into
// `out` if non-null, and returns f0 = the float at word(object+0x24)+0x1C with v0 = that word. Otherwise f0 = 0.
void func_088BBCF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x088BBC40u, {object});
    if (found == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    if (out != 0u) {
        const u32 entry = call(rt, ctx, 0x088BBC70u, {object, 1u});
        put_float(rt, out, float_at(rt, entry + 0x14u));
    }
    const u32 holder = word(rt, object + 0x24u);
    give(ctx, holder);
    give_float(ctx, float_at(rt, holder + 0x1Cu));
}

// Looks up `key` with 0x088BBC40; when found, 0x088BBDB8(key) answers an object and f0 = its float at +0x14,
// otherwise f0 = 0.
void func_088BBE0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x088BBC40u, {key});
    if (found == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    const u32 object = call(rt, ctx, 0x088BBDB8u, {key});
    give_float(ctx, float_at(rt, object + 0x14u));
}

// A float from the state record at word(self+0x24): the record's +0xA5 state (3/9 give 5.0; 4 with +0x14 set compares the
// float at word(self+8)+0x6C4 with 5.0; otherwise the +0x0F/+0x6D mode picks a tail call of 0x088BB704 / 0x088BB780 with
// f12 = that float and (a0 = [self+0x18], a1 = self+4)), then the +0x08 countdown and the +0x0E kind give an addition,
// and a nonzero +0x52 byte accepted by 0x088B1A18 adds byte * 0.33333f.
void func_088BC31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 relative = self + 4u;
    const u32 object = word(rt, self + 0x18u);
    const u32 record = word(rt, self + 0x24u);
    const u32 state = u8_at(rt, record + 0xA5u);
    if (state == 3u || state == 9u) {
        give_float(ctx, float_of(0x40A00000u));
        return;
    }
    if (state == 4u && u8_at(rt, record + 0x14u) != 0u) {
        const float limit = float_at(rt, word(rt, relative + 4u) + 0x6C4u);
        give_float(ctx, limit < float_of(0x41055556u) ? float_of(0x40A00000u) : float_of(0x41200000u));
        return;
    }
    const u32 mode = u8_at(rt, record + 0x0Fu);
    if (mode != 0u) {
        if (mode == 1u) {
            give_float(ctx, float_of(0x41200000u));
            return;
        }
        const s32 flag = s8_at(rt, object + 0x95u);
        const u32 scale_object = word(rt, relative + 4u);
        if (flag != 0) {
            give_float(ctx, float_of(0x41200000u));
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB780u, {object, relative});
        } else {
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB704u, {object, relative});
        }
        return;
    }
    if (u8_at(rt, record + 0x6Du) != 0u) {
        const s32 flag = s8_at(rt, object + 0x95u);
        const u32 scale_object = word(rt, relative + 4u);
        if (flag != 0) {
            give_float(ctx, float_of(0x41200000u));
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB780u, {object, relative});
        } else {
            float_call_tail_531(ctx, float_at(rt, scale_object + 0x6C4u), 0x088BB704u, {object, relative});
        }
        return;
    }
    const s32 flag = s8_at(rt, object + 0x95u);
    const u32 scale_object = word(rt, relative + 4u);
    float result = flag != 0 ? call_float(rt, ctx, 0x088BB780u, {object, relative}, {float_at(rt, scale_object + 0x6C4u)})
                             : call_float(rt, ctx, 0x088BB704u, {object, relative}, {float_at(rt, scale_object + 0x6C4u)});
    const s32 gate = s32_at(rt, record + 8u);
    const s32 remaining = gate < 0x7531 ? (gate > 0 ? gate : 0) : 0x7530;
    if (u8_at(rt, record + 0x0Eu) == 0u) {
        if (remaining > 0) {
            const s32 value = 5000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 200.0f) / float_of(0x459C4000u);
        }
    } else {
        if (remaining > 0) {
            const s32 value = 2000 - remaining / 3;
            if (value > 0) result = result + (static_cast<float>(value) * 40.0f) / float_of(0x44FA0000u);
        }
    }
    const u32 amount = u8_at(rt, record + 0x52u);
    if (amount == 0u) {
        give_float(ctx, result);
        return;
    }
    const u32 accepted = call(rt, ctx, 0x088B1A18u, {word(rt, self), u8_at(rt, record + 0x0Eu)});
    if (accepted != 0u) {
        give_float(ctx, result);
        return;
    }
    give(ctx, amount);
    give_float(ctx, result + static_cast<float>(amount) * float_of(0x3EAAD65Cu));
}

// A float from `object` (+0x12 direction, +0x18/+0x20 tilt, +0x20 bound), `record` (+0x2C blend), `holder` (table object and
// +4 inner), `scaling` (+0x1AC) and `term_argument`: blends the 0x0894268C(…, 0 or 2, direction) lookups with the record's
// blend (halved when the inner +0x578 or table +0x13E2 byte is set), tilts it with 0x08B498AC, and with a positive +0x1AC
// blends in 0x088BB4B8(direction, scaling, term_argument, f12 = sqrt).
void func_088BD6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 scaling = argument(ctx, 3);
    const u32 term_argument = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 inner = word(rt, holder + 4u);
    float weight = float_at(rt, record + 0x2Cu);
    const bool halve = inner != 0u && s8_at(rt, inner + 0x578u) != 0;
    const u32 table_object = word(rt, holder);
    if (s8_at(rt, table_object + 0x13E2u) != 0 || halve) weight = psp_mul(weight + 0.5f, 0.5f);
    const u32 direction = static_cast<u32>(s8_at(rt, object + 0x12u));
    const u32 mode0 = call(rt, ctx, 0x0894268Cu, {table_object, 0u, direction});
    const float mode0_head = float_at(rt, mode0);
    const float mode0_element = float_at(rt, mode0 + 4u * direction + 8u);
    const u32 mode2 = call(rt, ctx, 0x0894268Cu, {table_object, 2u, direction});
    const float mode2_head = float_at(rt, mode2);
    const float mode2_element = float_at(rt, mode2 + 4u * direction + 8u);
    const float first = psp_mul(mode0_element, mode0_head);
    const float second = psp_mul(mode2_element, mode2_head);
    const float inverse = 1.0f - weight;
    const float blended = psp_mul(weight, first);
    const float other = psp_mul(inverse, second);
    const float scale = float_at(rt, word(rt, holder) + 0x1350u);
    float result = psp_mul(blended, scale) + psp_mul(other, scale);
    if (halve) result = psp_mul(result, float_of(0x3F666666u));
    const float tilt = float_at(rt, object + 0x18u);
    const float bound = float_at(rt, object + 0x20u);
    if (0.0f <= tilt) {
        if (bound < 0.0f) {
            call(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {bound});
            const float low = float_at(rt, frame.at(0u));
            const float high = float_at(rt, frame.at(4u));
            result = psp_mul(result, low) + psp_mul(high, float_of(0xC11CCCCDu));
        }
        result = psp_mul(result, tilt);
    } else {
        if (0.0f < bound) {
            call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {bound});
            const float low = float_at(rt, frame.at(4u));
            const float high = float_at(rt, frame.at(0u));
            result = psp_mul(result, low) + psp_mul(high, float_of(0x411CCCCDu));
        }
        result = psp_mul(result, -tilt);
    }
    const float object_scale = float_at(rt, scaling + 0x1ACu);
    if (0.0f < object_scale) {
        const float root = result < 0.0f ? 0.0f : std::sqrt(result);
        const float term = call_float(rt, ctx, 0x088BB4B8u, {direction, scaling, term_argument}, {root});
        float factor = (1.0f - object_scale) + psp_mul(object_scale, term);
        if (factor < float_of(0x3DCCCCCDu)) factor = float_of(0x3DCCCCCDu);
        result = psp_mul(result, factor);
    }
    give_float(ctx, result);
}

} // namespace st_088BB178
} // namespace gt::game

GT_DECOMP(0x088BB178u, gt::game::st_088BB178::func_088BB178, gt::ReturnKind::Word);
GT_DECOMP(0x088BB44Cu, gt::game::st_088BB178::func_088BB44C, gt::ReturnKind::Word);
GT_DECOMP(0x088BBCF8u, gt::game::st_088BB178::func_088BBCF8, gt::ReturnKind::Float);
GT_DECOMP(0x088BBE0Cu, gt::game::st_088BB178::func_088BBE0C, gt::ReturnKind::Float);
GT_DECOMP(0x088BC31Cu, gt::game::st_088BB178::func_088BC31C, gt::ReturnKind::Float);
GT_DECOMP(0x088BD6BCu, gt::game::st_088BB178::func_088BD6BC, gt::ReturnKind::Float);
