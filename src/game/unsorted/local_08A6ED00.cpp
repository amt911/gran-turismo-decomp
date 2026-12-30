// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared body of adhoc find / rfind: takes the strings of the first argument and of the first element of `arguments` (and, with two or more
// arguments, a position from the second one), searches, and leaves the position (-1 without arguments) as an integer object in `result`.
static u32 scan_pair(Game &game, u32 result, u32 subject, u32 count, u32 arguments) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, number, 4u);
    GT_LOCAL(Object_08B8D750, subject_text, 8u);
    const u32 pattern_text = frame.at(0xCu);
    u32 found = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        const u32 first = word(game, subject);
        if (first == 0u) gt_core_null_object_check(game);
        call_virtual(game, first, 0xCu, {address_of(subject_text), first});

        const u32 second = word(game, arguments);
        if (second == 0u) gt_core_null_object_check(game);
        call_virtual(game, second, 0xCu, {pattern_text, second});

        u32 position = 0u;
        if (static_cast<s32>(count) >= 2) {
            const u32 third = word(game, arguments + 4u);
            if (third == 0u) gt_core_null_object_check(game);
            position = call_virtual(game, third, 0x3Cu, {third}).v0;
        }
        const u32 pattern = word(game, pattern_text);
        found = find_substring_2(game, &subject_text, pattern, position, word(game, pattern - 0xCu));

        // Both strings are released; the shared empty one is left alone.
        for (const u32 text : {pattern_text, address_of(subject_text).address}) {
            const u32 characters = word(game, text);
            const u32 header = characters - 0xCu;
            if (header == &g_empty_string_sentinel) continue;
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
        }
    }
    adhoc_new_integer_object(game, address_of(number), found);
    const u32 object = number;
    if (result != address_of(number)) gt_core_holder_reset(game, result, object);
    return gt_core_holder_destroy(game, &number);
}

} // namespace

// Adhoc "find": `result` receives the integer object, `subject` points to the searched object, `arguments` holds `count` objects.
GT_FUNCTION(0x08A6ED00u, adhoc_init_26B010_find, Word, (Game &game, u32 result, u32 subject, u32 count, u32 arguments)) {
    return scan_pair(game, result, subject, count, arguments);
}

// Adhoc "rfind": the same body as 0x08A6ED00.
GT_FUNCTION(0x08A6EE88u, adhoc_init_26B010_rfind, Word, (Game &game, u32 result, u32 subject, u32 count, u32 arguments)) {
    return scan_pair(game, result, subject, count, arguments);
}

} // namespace gt::game
