// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 selected_record(Game &game, u32 self) {
    const u32 base = word(game, self);
    const s32 index = static_cast<s8>(u8_at(game, base + 8u));
    return static_cast<u32>(index) * 384u + base + 0x38u;
}

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

GT_FUNCTION(0x088A6088u, get_selected_model_code_2, Word, (Game &game, u32 object)) {
    return get_selected_model_code(game, selected_record(game, object));
}

GT_FUNCTION(0x088A60A8u, get_engine_sound_id_2, Word, (Game &game, u32 member)) {
    return get_engine_sound_id(game, selected_record(game, member));
}

GT_FUNCTION(0x088A60C8u, get_sound_id, Word, (Game &game, u32 member)) {
    return get_record_byte_with_flag(game, selected_record(game, member));
}

GT_FUNCTION(0x088A6184u, get_selected_color_name_2, Word, (Game &game, u32 converted)) {
    return get_selected_color_name(game, selected_record(game, converted));
}

GT_FUNCTION(0x08AB2BCCu, read_signed_char, Word, (Game &game, Ptr<Object_08A70D40> object)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = read_char_counting_lines(game, object);
    }
    return sext(answer, 8u);
}

} // namespace gt::game
