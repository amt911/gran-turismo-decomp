// Structured rewrites of functions from 088FB274 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FB274 {

using namespace gt::game::structured;

namespace {

// Reverses the four bytes of a word: the records these two lookups read are stored big-endian (`wsbw`).
static u32 byte_swapped_743(u32 value) {
    return __builtin_bswap32(value);
}

} // namespace

} // namespace st_088FB274
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088FB274;

// Gets the object from virtual slot +0x34 of `self` with a and b, then forwards (a, b) to 0x0890640C on its member at
// +0x34 unless the object is null or its owner's +0x2C is set. v0 is the owner's +0x2C test result on the early exits.
GT_FUNCTION(0x088FBDC0u, update_found_engine_playback, Void, (Game &game, Ptr<Object_088FBC1C> self, Ptr<Object_088FBDC0_1> a, u32 b)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = call_virtual(game, self, 0x34u, {self, a, b}).v0;
    }
    if (object == 0u) return;
    const Ptr<Object_088FBDC0_owner> owner = Ptr<Object_088FBDC0_object>(object)->f4;
    const u32 flag = owner->f2C;
    if (flag != 0u) return;
    update_engine_playback(game, address_of(Ptr<Object_088FBDC0_object>(object)->f34), a);
}

// Tail call to 0x088FBE8C with (1, 0xFFFF).
GT_FUNCTION(0x088FBF4Cu, func_088FBF4C, Word, (Game &game)) {
    return register_five_factories(game, 1u, 0xFFFFu);
}

// Reads a big-endian word from the table at global 0x08CE9EF8 indexed by the member at object+0x14.
GT_FUNCTION(0x088FD9ACu, get_current_table_word, Word, (Game &game, Ptr<Object_088FD9AC> self)) {
    const u32 index = g_current_table_index;
    const Ptr<u32> base = byte_swapped_743(self->table_offset) + (index << 2);
    return byte_swapped_743(*base);
}

// Calls 0x088FDB9C(self, n - 1) when 0x088FDA84(self, n - 1) is non-zero (n = 0x088FDA60()), else returns 0.0f.
GT_FUNCTION(0x088FDC18u, get_last_tagged_float, Float, (Game &game, Ptr<Object_088FD9AC> self)) {
    {
        GT_FRAME(0x10u);
        const u32 last = get_current_entry_first_word(game, self) - 1u;
        if (get_table_word_by_index_2(game, self, last) != 0u) {
            frame.close();
            return get_second_tagged_float(game, self, last);
        }
    }
    return 0.0f;
}

// Same lookup as 0x088FD9AC: a big-endian word from the table at 0x08CE9EF8 indexed by object+0x14.
GT_FUNCTION(0x088FDDD4u, get_current_table_word_2, Word, (Game &game, Ptr<Object_088FDDD4> self)) {
    const u32 index = g_current_table_index;
    const Ptr<u32> base = byte_swapped_743(self->table_base) + (index << 2);
    return byte_swapped_743(*base);
}

// Tail call to 0x089004E4 with (1, 0xFFFF).
GT_FUNCTION(0x089005A4u, func_089005A4, Word, (Game &game)) {
    return register_five_factories_2(game, 1u, 0xFFFFu);
}

// Builds a message (name at frame+0xC, body at frame+0x18) from self+0xC, sends it through the handler at target (or
// the static default 0x08D75878, initialised under the guard 0x08D75290), applies the reply, then calls 0x089000CC(self)
// and destroys the message.
GT_FUNCTION(0x089005B0u, Class_08CC5408_send_query_and_apply_reply, Word, (Game &game, Ptr<Object_089000CC> self, Ptr<Object_089005B0_1> target, Ptr<s8> payload, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B18A58, name, 0xCu);
    GT_LOCAL(Object_08B18A58, message, 0x18u);
    construct_from_source_3(game, pointer_cast<Object_08B9BD70>(&name), address_of(self->fog_control));
    resolve_dotted_path(game, &message, &name, payload, 0u);
    release_active_handle(game, &name);
    const u32 handler = target->handler;
    u32 receiver;
    if (handler != 0u) {
        receiver = call_virtual(game, handler, 8u, {handler}).v0;
    } else {
        if (u8_at(game, &g_08D75290) == 0u) {
            if (static_cast<u32>(cxa_guard_acquire(game, &g_08D75290)) != 0u) {
                g_08D7587C = 0u;
                g_08D75880 = 0u;
                g_08D75878 = 0u;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75290));
            }
        }
        receiver = &g_08D75878;
    }
    const Ptr<Object_08B19244_1> reply = find_node_by_id(game, receiver);
    if (reply != 0u) {
        GT_LOCAL(Object_08B18A58, result, 0u);
        assign_from_reply(game, &result, reply, target);
        invoke_if_same_object(game, pointer_cast<Object_08B18BF0>(&message), pointer_cast<Object_08B18BF0_1>(&result));
        release_active_handle(game, &result);
    }
    cache_queried_value(game, self);
    return release_active_handle(game, &message);
}

} // namespace gt::game
