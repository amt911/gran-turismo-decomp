// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Turns the text into a value (using the object pointed to by `source`) and stores its low bits in a bit field of the word at self + offset.
// Returns the value.
u32 set_field_from_text(Game &game, u32 self, u32 source, u32 text, u32 offset, u32 shift, u32 mask) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, slot, 0u);
    set_entries_and_count_2(game, &slot, text);
    const u32 value = get_value_or_default(game, pointer_cast<Object_08B209C4>(&slot), word(game, source), 0u);
    put(game, self + offset, (word(game, self + offset) & ~(mask << shift)) | ((value & mask) << shift));
    return value;
}

// Calls `target` with a stack copy of the word-and-byte pair; returns its low word, and as high word a stack word whose low byte is that
// of the callee's high word.
template <typename Target>
u64 call_through_pair(Game &game, u32 source, Target target) {
    GT_FRAME(0x30u);
    const u32 local = frame.at(0x8u);
    put8(game, frame.at(0xCu), u8_at(game, source + 4u));
    put(game, local, word(game, source));
    const u64 result = target(local);
    put(game, frame.at(0x14u), static_cast<u32>(result >> 32));
    put8(game, frame.at(0x4u), u8_at(game, frame.at(0x14u)));
    return pair(static_cast<u32>(result), word(game, frame.at(0x4u)));
}

} // namespace

// Sets bit 6 of the word at self + 0x14C from the text at 0x08C8CCC4.
GT_FUNCTION(0x089CD344u, set_magnify_type_from_name, Word, (Game &game, u32 self, u32 source)) {
    return set_field_from_text(game, self, source, data_magnify_type_names, 0x14Cu, 6u, 1u);
}

// Sets bit 8 of the word at self + 0x1B0 from the text at 0x08C8D42C.
GT_FUNCTION(0x089E04F8u, mImageFace_set_tex_wrap_name_y, Word, (Game &game, u32 self, u32 source)) {
    return set_field_from_text(game, self, source, data_tex_wrap_names, 0x1B0u, 8u, 1u);
}

// Sets bit 7 of the word at self + 0x1B0 from the text at 0x08C8D42C.
GT_FUNCTION(0x089E05C8u, mImageFace_set_tex_wrap_name_x, Word, (Game &game, u32 self, u32 source)) {
    return set_field_from_text(game, self, source, data_tex_wrap_names, 0x1B0u, 7u, 1u);
}

// Sets bits 6-7 of the word at self + 0x1A0 from the text at 0x08C8DDAC.
GT_FUNCTION(0x08A07468u, set_blend_func_from_name, Void, (Game &game, u32 self, u32 source)) {
    set_field_from_text(game, self, source, data_blend_func_names, 0x1A0u, 6u, 3u);
}

// put_formatted_signed_integer on a copy of the pair at `source`, with `fill` sign-extended from a byte.
GT_FUNCTION(0x08C670F8u, NumPut_do_put_long, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, u32 source, Ptr<Object_08B659B4> ios, u32 fill, u32 value)) {
    return call_through_pair(game, source, [&](u32 local) {
        return put_formatted_signed_integer(game, self, local, ios, static_cast<u32>(static_cast<s8>(fill)), value);
    });
}

// put_unsigned_long_long on a copy of the pair at `source`, with `fill` sign-extended from a byte.
GT_FUNCTION(0x08C67EE0u, NumPut_do_put_unsigned_long_long, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, u32 source, Ptr<Object_08B659B4> ios, u32 fill, u32 low, u32 high)) {
    return call_through_pair(game, source, [&](u32 local) {
        return put_unsigned_long_long(game, self, local, ios, static_cast<u32>(static_cast<s8>(fill)), low, high);
    });
}

} // namespace gt::game
