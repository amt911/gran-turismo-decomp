// Structured rewrites of functions from 08A24A2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x08A24584(a1, word at self+0x38) when the flag byte at self+0x41 is set; otherwise returns with v0 = 0.
GT_FUNCTION(0x08A24A2Cu, serialize_records_if_flagged, Void, (Game &game, Ptr<Object_08A24A2C> self, u32 target)) {
    const Ptr<Object_08A24A2C_member> member = address_of(self->serialize_data);
    const u32 flag = member->fD;
    if (flag != 0u) serialize_record_arrays(game, target, member->record_arrays);
}

// Forwards to 0x08A24584(a1, word at self+0x14) when the flag byte at self+0x1D is set; otherwise returns with v0 = 0.
GT_FUNCTION(0x08A24AE4u, serialize_records_if_flagged_2, Void, (Game &game, Ptr<Object_08A24AE4> self, u32 target)) {
    const Ptr<Object_08A24AE4_member> member = address_of(self->f10);
    const u32 flag = member->serialize_flag;
    if (flag != 0u) serialize_record_arrays(game, target, member->record_arrays);
}

// Builds the string of an integer (0x08B2DE38 into a 0x100-byte buffer) at frame+4 via 0x08B85EB8, copies it to
// frame+8 with 0x08A6D2D4, resets the destination `self` to it unless it already is frame+8, destroys the temp,
// then releases the string data (v1 = it) unless it is the static empty string 0x08D74FD0.
GT_FUNCTION(0x08A29BECu, MSystemConfiguration_GetOSDUserName, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x120u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x110u}, {17u, 0x114u}, {18u, 0x118u}, {31u, 0x11Cu}});
    const u32 text = frame.at(4u);
    const u32 copied = frame.at(8u);
    const Ptr<u8> integer = copy_constant_string(game, frame.at(0xCu), 0x100u);
    String_from_text(game, text, integer, frame.at(1u));
    StringObject_make(game, copied, text);
    if (self != copied) gt_core_holder_reset(game, self, word(game, copied));
    gt_core_holder_destroy(game, copied);
    const u32 data = word(game, text);
    const u32 block = data - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

// When the object's flag 0x200 at +0x58 is set, clears +0x28 and passes f12 = (+0x68 + 14) * +0x24 to 0x08A4CF24;
// otherwise returns with v0 = 0.
GT_FUNCTION(0x08A4D764u, start_new_line, Void, (Game &game, Ptr<Object_08A4CDD8> object)) {
    if ((object->flags & 0x200u) == 0u) {
        return;
    }
    const float spacing = object->line_height + 14.0f;
    object->f28 = 0.0f;
    const float scale = psp_mul(spacing, object->y_scale);
    advance_y_position(game, object, scale);
}

} // namespace gt::game
