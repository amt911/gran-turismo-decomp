// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_record_then(Game &game, u32 owner, u32 argument_value, Frame &frame, u32 final_target) {
    const u32 object = &g_empty_string_sentinel;
    const u32 record = frame.at(0x20u);
    put(game, frame.at(0x8u), object + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x20u), 1.0f);
    put(game, frame.at(0x4u), methods_08CCE190);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    put(game, frame.at(0x10u), record);
    const u32 vtable = word(game, argument_value);
    call_pointer(game, word(game, vtable + 0x8u), {argument_value, frame.at(0x4u), vtable});
    const u32 result = word(game, frame.at(0x8u));
    const u32 self = result - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (self != object) {
        const s32 status = static_cast<s32>(exchange_and_add(game, result - 0x4u, 0xFFFFFFFFu));
        if (status <= 0) String_free_block(game, self);
    }
    return call_address(game, final_target, {owner, record}).v0;
}

} // namespace

// Builds a record and releases the object in released_object through release_record_then, then calls 0x08A05640.
GT_FUNCTION(0x08A06B1Cu, set_second_colors_from_object, Word, (Game &game, u32 owner, Ptr<Object_08A06B1C_1> released_object)) {
    Frame frame(game, 0x60u);
    return release_record_then(game, owner, released_object, frame, 0x08A05640u);
}

} // namespace gt::game
