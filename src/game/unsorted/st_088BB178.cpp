// Structured rewrites of functions from 088BB178 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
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
GT_FUNCTION(0x088BB178u, build_adjusted_parameters, Void, (Game &game, Ptr<Object_088BB178> out, Ptr<Object_088B2B4C_2> base, Ptr<Object_088BB178_2> record2, Ptr<Object_088B5534_1> record3, Ptr<Object_088BA628> block, u32 offset)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088BB178_pair> pair = base + offset;
    u32 first = pair->f0;
    u32 second = pair->f4;
    const u32 gate = block->gate;
    if (first == 0u) first = 100u;
    if (second == 0u) second = 100u;
    const s32 word_c = signed_of(record3->lookup_index);
    u32 extra = 0u;
    if (gate == 0u) {
        first -= static_cast<u32>(7 * (word_c % 3));
    }
    if (block->fE == 0u) {
        const s32 seven = word_c * 7;
        const s32 divided = seven / 5;
        const u32 remainder5 = static_cast<u32>(divided) * 5u - static_cast<u32>(seven);
        const u32 sign = static_cast<u32>(word_c) >> 31u;
        const u32 parity = ((static_cast<u32>(word_c) + sign) & 1u) - sign;
        second -= parity * 4u;
        extra = remainder5 * 2u;
    }
    const u32 letter_source = record2->letter_source;
    const float scale = float_of(0x3C23D70Au);
    const u32 letter = (static_cast<u32>((word_c + 1) % 3) * 3u) + 0x61u;
    const float letter_a = psp_mul(static_cast<float>(static_cast<s32>(letter_source * 5u)), scale);
    const float letter_b = psp_mul(static_cast<float>(static_cast<s32>(letter)), scale);
    out->f14 = psp_mul(letter_a, letter_b);
    const u32 percent = base->percent;
    out->percent = percent;
    if (percent != 0u) {
        const float share = static_cast<float>(static_cast<s32>((percent - 1u) & 0xFFu)) / 100.0f;
        const float scaled_first = evaluate_curve_by_bisection(game, address_of(block->first_curve), share);
        first = static_cast<u32>(gt::trunc_word(static_cast<float>(static_cast<s32>(first)) * scaled_first));
        const float scaled_second = evaluate_curve_by_bisection(game, address_of(block->second_curve), share);
        second = static_cast<u32>(gt::trunc_word(static_cast<float>(static_cast<s32>(second)) * scaled_second));
    }
    if (first != 100u) out->f4 = psp_mul(static_cast<float>(static_cast<s32>(first)), scale);
    if (second != 100u) out->fC = psp_mul(static_cast<float>(static_cast<s32>(second)), scale);
    const s32 level = static_cast<s32>(record2->level) - 100;
    const float level_scale = float_of(0x3E8E38E4u);
    const float height = psp_mul(static_cast<float>(level), level_scale);
    out->height = height;
    if (extra != 0u) {
        out->height = height + psp_mul(static_cast<float>(static_cast<s32>(extra)), level_scale);
    }
    const u32 kind = base->kind;
    out->kind = kind < 6u ? kind : 0u;
    const u32 low = base->low;
    out->low = low;
    const u32 high = base->high;
    out->high = high;
}

// Runs 0x088BAE08(self, record, aux, mode) and 0x088BB3F8(self, list), then, when 0x08949A08(list->+0) is nonzero, scales the
// float at self+8 by 0.95.
GT_FUNCTION(0x088BB44Cu, decode_and_adjust_parameters, Void, (Game &game, Ptr<Object_088BB178> self, Ptr<u8> record, Ptr<Object_088B5534_1> list, Ptr<Object_088BA628> aux, u32 mode)) {
    GT_FRAME(0x10u);
    decode_record_parameters(game, pointer_cast<Object_088BAE08>(self), record, aux, mode);
    compute_car_record_ratios(game, self, list);
    if (func_08949A08(game, list->car_record) != 0u) {
        self->f8 = psp_mul(self->f8, float_of(0x3F733333u));
    }
}

// Looks up `object` with 0x088BBC40; when found, copies the entry's float at +0x14 (from 0x088BBC70(object, 1)) into
// `out` if non-null, and returns f0 = the float at word(object+0x24)+0x1C with v0 = that word. Otherwise f0 = 0.
GT_FUNCTION(0x088BBCF8u, Class_08CC3288_get_threshold_and_record_value, Float, (Game &game, Ptr<u32>, Ptr<Object_088BBC40> object, Ptr<float> out)) {
    GT_FRAME(0x10u);
    const u32 found = query_object_with_entry_byte(game, object);
    if (found == 0u) {
        return 0.0f;
    }
    if (out != 0u) {
        const Ptr<Object_088BBCF8_entry> entry = skip_records_repeatedly(game, object, 1u);
        *out = entry->f14;
    }
    const Ptr<Object_088BBC70_inner> holder = object->inner;
    return holder->limit;
}

// Looks up `key` with 0x088BBC40; when found, 0x088BBDB8(key) answers an object and f0 = its float at +0x14,
// otherwise f0 = 0.
GT_FUNCTION(0x088BBE0Cu, Class_08CC3288_get_next_record_value, Float, (Game &game, Ptr<u32>, Ptr<Object_088BBC40> key)) {
    GT_FRAME(0x10u);
    const u32 found = query_object_with_entry_byte(game, key);
    if (found == 0u) {
        return 0.0f;
    }
    const Ptr<Object_088BBE0C_object> object = find_next_unmarked_record(game, key);
    return object->next_record_value;
}

} // namespace gt::game
