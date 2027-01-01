// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Looks up `key` (index >= 0: 0x08ADC4E0; index < 0: 0x08ADC764, which also fills the index slot) into three frame slots and
// passes them on to 0x08ADEBA0. On failure reports through 0x08AD83B8 if bit 0 of 0x08CDFB3C is set, and returns -2.
GT_FUNCTION(0x08ADF54Cu, post_request_by_name, Word, (Game &game, u32 index, Ptr<u8> key, u32 flags)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_0 = index;
    u32 status;
    if (static_cast<s32>(index) < 0)
        status = find_name_in_all_banks(game, key, address_of(local_0), &local_4, address_of(local_8), frame.at(0xCu));
    else
        status = lookup_sorted_table_entry(game, index, key, &local_4, address_of(local_8), frame.at(0xCu));
    if (status != 0u) {
        const u32 kind = local_4;
        const u32 id = local_0;
        const u32 found = local_8;
        const u32 extra = word(game, frame.at(0xCu));
        low_word_before(game, status);
        return create_pool_object(game, kind, id, found, extra, flags, key);
    }
    if ((g_log_flags->flags & 1u) != 0u)
        log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x49Du, text_08C91114, key);
    return 0xFFFFFFFEu;
}

// Static constructor (what == 1) and destructor (what == 0) of this unit, both with priority == 0xFFFF.
GT_FUNCTION(0x08B330E0u, func_08B330E0, Word, (Game &game, u32 what, u32 priority)) {
    GT_FRAME(0x10u);
    if (what == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        Class_08CDA840_construct(game, pointer_cast<Object_08B32EC4>(&g_id_request_packet));
        func_08B218D4(game, &g_id_request_object, g_08CE0D9C, &g_id_request_packet);
        const u32 head = g_value_chain_head;
        g_value_chain_head = &g_08D691C8;
        g_08D691C8 = head;
        g_id_request_handle = &g_id_request_object;
        return 0x08D70000u;
    }
    if (what != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B218E8(game);
    frame.close();
    return Class_08CDA840_destroy(game, pointer_cast<Object_08B32EC4>(&g_id_request_packet));
}

// Releases the strings held by the words in [first, last): drops the use count of each one that is not the empty string.
GT_FUNCTION(0x08C2FBF8u, release_string_range_2, Void, (Game &game, Ptr<u32> first, u32 last)) {
    GT_FRAME(0x30u);
    for (Ptr<u32> cursor = first; cursor != last;) {
        const u32 chars = *cursor;
        ++cursor;
        const u32 rep = chars - 0xCu;
        if (rep == &g_empty_string_sentinel) continue;
        if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) continue;
        String_free_block(game, rep);
    }
}

} // namespace gt::game
