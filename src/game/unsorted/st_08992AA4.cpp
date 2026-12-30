// Structured rewrites of functions from 08992AA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08992AA4 {

using namespace gt::game::structured;

} // namespace st_08992AA4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08992AA4;

// Fills the holder `out` with the value object for `text` of `owner`: two byte flags are stored at +0x10 / +0x11 of the object,
// and the last argument says whether to look it up first and register it afterwards.
GT_FUNCTION(0x089A50A0u, get_or_create_value_object, Void, (Game &game, Ptr<u32> out, Ptr<Object_089A41A8> owner, Ptr<u32> text, u32 first_word, u32 second_word, u32 cache_word)) {
    const u32 first_flag = first_word & 0xFFu;
    const u32 second_flag = second_word & 0xFFu;
    u32 use_cache = cache_word & 0xFFu;
    GT_FRAME(0x60u);
    func_089E4C14(game, out, &g_empty_holder);
    if (use_cache != 0u) {
        if (get_converted_value_by_key(game, owner, out, text) != 0u || lookup_value_in_container(game, owner, out, text) != 0u) {
            return;
        }
    }
    put(game, frame.at(0x20u), 0u);  // the saved state, stored on both paths
    if ((owner->flags & 2u) != 0u) put(game, frame.at(0x20u), func_08B3544C(game));
    String_from_text(game, frame.at(4u), text_08CA4EF8, frame.at(1u));
    const Ptr<Object_08838DA8_1> chars = *text;
    const Ptr<Object_08838DA8_1> other_chars = word(game, frame.at(4u));
    const u32 length = word(game, chars - 0xCu);
    const u32 other_length = word(game, other_chars - 0xCu);
    put(game, frame.at(0x14u), length);
    put(game, frame.at(0x18u), other_length);
    u32 comparison = length - other_length;  // of the lengths, unless the common part differs
    const u32 order = gt_libc_memcmp(game, chars, other_chars, other_length < length ? other_length : length);
    if (order != 0u) comparison = order;
    const u32 other_header = other_chars - 0xCu;
    if (other_header != &g_empty_string_sentinel && signed_of(exchange_and_add(game, other_chars - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, other_header);
    }
    u32 temporary;
    if (comparison == 0u) {
        temporary = frame.at(0x10u);
        Class_08CCFB80_new_object_for(game, temporary, owner);
    } else {
        temporary = frame.at(0xCu);
        Class_08CD03E0_new_object_for(game, temporary, owner);
    }
    if (out != temporary) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, temporary));
    gt_core_holder_destroy(game, temporary);
    Ptr<Object_0881B068> object = *out;
    if (object == 0u) gt_core_null_object_check(game);
    object->interface_objects[0u].f10 = first_flag;
    object = *out;
    if (object == 0u) gt_core_null_object_check(game);
    object->interface_objects[0u].f11 = second_flag;
    object = *out;
    if (object == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, object, 0x18u, {object, text}).v0 == 0u) {
        GT_LOCAL(u32, fallback, 8u);
        func_089E4C14(game, &fallback, &g_empty_holder);
        if (out != address_of(fallback)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), fallback);
        gt_core_holder_destroy(game, &fallback);
        use_cache = 0u;
    }
    if ((owner->flags & 2u) != 0u) func_08B3544C(game);
    if (use_cache != 0u) insert_weak_ref_if_expired(game, owner, text, out);
}

} // namespace gt::game

