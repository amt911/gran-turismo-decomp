// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_cell(Game &game, u32 data, u32 flag, u32 empty, u32 dispose) {
      // the delay slot of the compare
    if (data - 0xCu == empty) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the branch
    if (signed_of(references) <= 0) call_address(game, dispose, {data - 0xCu, flag});
}

} // namespace

// 0x08A4064C(target, formatter, argument): the formatter's function at +0x14 runs with (its halfword +0x1A, argument,
// 4), String_from_text makes a string at frame +4 from its answer, StringObject_make gives it to target, and the string is
// released. v0 = target.
GT_FUNCTION(0x08A4064Cu, make_formatted_string_object, Void, (Game &game, u32 target, Ptr<Object_08A4064C_1> formatter, u32 argument_value, u32 a3)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kStringRepDestroy = 0x08B8542Cu;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 text = call_pointer(game, formatter->format_function, {u32(formatter->f1A), argument_value, 4u, a3}).v0;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), text, frame.at(1u));
    StringObject_make(game, target, &local_4);
    release_cell(game, local_4, frame.at(0u), kEmptyStringRep, kStringRepDestroy);
}

} // namespace gt::game
