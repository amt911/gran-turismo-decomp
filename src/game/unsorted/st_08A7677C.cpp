// Structured rewrites of functions from 08A7677C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises `object`: formats a text (0x08B85EB8) into the frame, calls the object's virtual +0x108(object, text), drops
// the text (release string 0x08D74FD0 skipped), creates a handle (0x08A76A94), retains it, releases the old +0x38 and stores
// it, registers a handler (0x08B878E8) and two 8-byte pairs from 0x08C8F1B8 / 0x08C8F1B0 via 0x08C28510.
GT_FUNCTION(0x08A80D88u, hMethodObject_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C28510_2, local_8, 8u);
    GT_LOCAL(Object_08C28510_2, local_10, 0x10u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB1574, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 data = word(game, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_attribute(game, object, text_08CB1584, 0x08A80BECu, 0x08A80BECu);
    const u32 pair_hi = g_08C8F1BC;
    const u32 pair_lo = method_08C8F1B8[0u];
    local_10.low = pair_lo;
    local_10.high = pair_hi;
    register_method_object_member_pair(game, object, table_08CF6FC0, &local_10);
    const u32 second_hi = g_08C8F1B4;
    const u32 second_lo = method_08C8F1B0[0u];
    local_8.low = second_lo;
    local_8.high = second_hi;
    return register_method_object_member_pair(game, object, table_08CF6F9C, &local_8);
}

} // namespace gt::game
