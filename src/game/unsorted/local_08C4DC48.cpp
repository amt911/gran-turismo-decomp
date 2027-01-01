// Functions that share the helpers of this file.
#include "gt/types/08B1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 store_converted(Game &game, u32 out, float converted) {
    put_float(game, out, converted);
    return 1u;
}
float unsigned_to_float(u32 value) {
    if (static_cast<s32>(value) >= 0) return static_cast<float>(static_cast<s32>(value));
    const float half = static_cast<float>(static_cast<s32>((value >> 1) | (value & 1u)));
    return half + half;
}

} // namespace

// Writes the tagged value of `object` (type tag at +0, data pointer at +4) as a float to `out`; 1 if converted, 0 otherwise.
GT_FUNCTION(0x08C4DC48u, get_as_float, Word, (Game &game, Ptr<Object_08B19EA0> object, Ptr<float> out)) {
    GT_FRAME(0x10u);
    u32 tag = object->tag;
    if (tag == static_cast<u32>(get_holding_thread_record(game))) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, value->low_word);
    }
    tag = object->tag;
    if (tag == get_64_bit_value_type_tag(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) {
            const u32 low = bits(value->low_word);
            const u32 high = value->high_word;
            return store_converted(game, out, double_to_float(game, low, high));
        }
    }
    tag = object->tag;
    if (tag == get_signed_char_type(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(s8_at(game, value)));
    }
    tag = object->tag;
    if (tag == get_unsigned_char_type(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(u8_at(game, value)));
    }
    tag = object->tag;
    if (tag == get_signed_short_type(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(s16_at(game, value)));
    }
    tag = object->tag;
    if (tag == func_08BC444C(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(u16_at(game, value)));
    }
    tag = object->tag;
    if (tag == get_signed_int_type(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(signed_of(bits(value->low_word))));
    }
    tag = object->tag;
    if (tag == static_cast<u32>(func_08B9E8D4(game))) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, unsigned_to_float(bits(value->low_word)));
    }
    tag = object->tag;
    if (tag == func_08BC415C(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) {
            const u32 low = bits(value->low_word);
            const u32 high = value->high_word;
            return store_converted(game, out, convert_int64_to_float(game, low, high));
        }
    }
    tag = object->tag;
    if (tag == func_08BC3FE4(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) {
            const u32 low = bits(value->low_word);
            const u32 high = value->high_word;
            if (static_cast<s32>(compare_signed_int64(game, low, high, 0u, 0u)) > 0) {
                return store_converted(game, out, convert_int64_to_float(game, low, high));
            }
            // Halved with the low bit kept, converted, then doubled back.
            const u32 halved_low = (low >> 1) | (high << 31);
            const float half = convert_int64_to_float(game, (low & 1u) | halved_low, high >> 1);
            return store_converted(game, out, half + half);
        }
    }
    tag = object->tag;
    if (tag == static_cast<u32>(get_current_thread_record(game))) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(u8_at(game, value)));
    }
    tag = object->tag;
    if (tag == func_08BC4A2C(game)) {
        const Ptr<Object_08C4DC48_value> value = object->f4;
        if (value != 0u) return store_converted(game, out, static_cast<float>(s8_at(game, value)));
    }
    return 0u;
}

} // namespace gt::game
