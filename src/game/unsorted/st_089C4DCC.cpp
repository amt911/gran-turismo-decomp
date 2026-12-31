// Structured rewrites of functions from 089C4DCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C4DCC {

using namespace gt::game::structured;

// Fills the result string at a0 from the name pointed to by a2 (via 0x08B10204); when the lookup is empty the result is
// the shared empty string, otherwise it is built with 0x08C00AD4 and 0x08B88F44. Returns the result pointer.
static void release_text_778(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}
} // namespace st_089C4DCC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C4DCC;

// Tail-calls 0x089C4CD0 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x089C4DCCu, func_089C4DCC, Word, (Game &game)) {
    return init_static_objects(game, 0u, 0xFFFFu);
}

// Calls 0x089C4FD4, then tail-calls 0x089785BC with its result as self and a1 = -1.
GT_FUNCTION(0x089C4FDCu, clear_all_bits_2, Void, (Game &game, Ptr<Object_089C4FD4> self)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_089C4FD4(game, self);
    }
    clear_bit_2(game, value, 0xFFFFFFFFu);
}

// Calls 0x089C6610 with the caller's a0-a2 and a3 = its own stack pointer; returns the call's result.
GT_FUNCTION(0x089C6760u, query_items_discarding_word, Word, (Game &game, Ptr<Object_089C6610> arg0, u32 arg1, Ptr<u8> arg2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    return query_items_for_key(game, arg0, arg1, arg2, &local_0);
}

// Tail-calls 0x089C7710 with the global pointer at 0x08CF4E90 as a0.
GT_FUNCTION(0x089C79E4u, mManager_fill_class, Word, (Game &game)) {
    return mManager_register_members(game, g_manager_class);
}

// Tail-calls 0x089C84D8 with the global pointer at 0x08CF4E78 as a0.
GT_FUNCTION(0x089C85A0u, mUpdateContextPSP_fill_class, Word, (Game &game)) {
    return mUpdateContextPSP_register_members(game, g_update_context_psp_class);
}

// Tail-calls 0x089C85AC with the global pointer at 0x08CF4E60 as a0.
GT_FUNCTION(0x089C8674u, mRenderContextPSP_fill_class, Word, (Game &game)) {
    return mRenderContextPSP_register_members(game, g_render_context_psp_class);
}

GT_FUNCTION(0x089C8B14u, load_file_as_string, Word, (Game &game, Ptr<Object_089C8B14> result, u32, Ptr<Object_089C8B14_2> name)) {
    const u32 empty_text = &g_empty_string_table;
    GT_FRAME(0xB0u);
    GT_LOCAL(u32, local_4, 4u);
    put(game, frame.at(8u), empty_text);
    request_file_with_zero_pair_2(game, frame.at(0x50u), name->f0, 1u);
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        put(game, frame.at(0x10u) + offset, word(game, frame.at(0x50u) + offset));
        put(game, frame.at(0x14u) + offset, word(game, frame.at(0x54u) + offset));
        put(game, frame.at(0x18u) + offset, word(game, frame.at(0x58u) + offset));
        put(game, frame.at(0x1Cu) + offset, word(game, frame.at(0x5Cu) + offset));
    }
    put(game, frame.at(0x48u), word(game, frame.at(0x88u)));
    put(game, frame.at(0x40u), word(game, frame.at(0x80u)));
    put(game, frame.at(0x44u), word(game, frame.at(0x84u)));
    if (word(game, frame.at(0x10u)) != 0u) {
        result->text = empty_text;
    } else {
        const u32 found = word(game, frame.at(0x30u));
        create_chars_from_bytes(game, pointer_cast<mBlob>(&local_4), found, word(game, frame.at(0x20u)), frame.at(2u));
        String_assign(game, frame.at(8u), &local_4);
        release_text_778(game.rt, game.ctx, local_4, frame.at(1u));
        gt_libc_free(game, found);
        String_copy(game, pointer_cast<Object_08B88F44>(result), frame.at(8u));
    }
    release_text_778(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
    return result;
}

// Tail-calls 0x089CA7B0 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089CA940u, mMBox_enlist_at_start, Word, (Game &game)) {
    return mMBox_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x089CAEA0 with the global pointer at 0x08CF4EE4 as a0.
GT_FUNCTION(0x089CAF80u, mMBox_fill_class, Word, (Game &game)) {
    return mMBox_register_members(game, g_mbox_class);
}

// Calls 0x08C021D0; when the word at result + 0x14 is zero, tail-calls 0x08A0E050 with a0 (self). Otherwise returns.
GT_FUNCTION(0x089CB0C0u, mMBox_property_map, Word, (Game &game, Ptr<Object_08966DA4> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089CB0C0_found> found = get_mbox_property_map(game);
        if (found->f14 != 0u) return found;
    }
    return mBox_property_map(game, self);
}

// Tail-calls 0x089CBF78 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089CBFBCu, func_089CBFBC, Word, (Game &game)) {
    return init_or_destroy_mutex(game, 1u, 0xFFFFu);
}

// Tail-calls 0x089CBF78 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x089CBFC8u, func_089CBFC8, Word, (Game &game)) {
    return init_or_destroy_mutex(game, 0u, 0xFFFFu);
}

} // namespace gt::game
