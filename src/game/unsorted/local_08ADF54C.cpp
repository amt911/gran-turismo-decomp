// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08ADF54Cu, func_08ADF54C, Word, (Game &game, u32 index, Ptr<u8> key, u32 flags)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_0 = index;
    u32 status;
    if (static_cast<s32>(index) < 0)
        status = func_08ADC764(game, key, address_of(local_0), &local_4, address_of(local_8), frame.at(0xCu));
    else
        status = func_08ADC4E0(game, index, key, &local_4, address_of(local_8), frame.at(0xCu));
    if (status != 0u) {
        const u32 kind = local_4;
        const u32 id = local_0;
        const u32 found = local_8;
        const u32 extra = word(game, frame.at(0xCu));
        low_word_before(game, status);
        return func_08ADEBA0(game, kind, id, found, extra, flags, key);
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x49Du, 0x08C91114u, key);
    return 0xFFFFFFFEu;
}

// Static constructor (what == 1) and destructor (what == 0) of this unit, both with priority == 0xFFFF.
GT_FUNCTION(0x08B330E0u, func_08B330E0, Word, (Game &game, u32 what, u32 priority)) {
    GT_FRAME(0x10u);
    if (what == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B32EC4(game, 0x08D691B4u);
        func_08B218D4(game, 0x08D691D0u, word(game, 0x08CE0D9Cu), 0x08D691B4u);
        const u32 head = word(game, 0x08D773F0u);
        put(game, 0x08D773F0u, 0x08D691C8u);
        put(game, 0x08D691C8u, head);
        put(game, 0x08D691C8u + 4u, 0x08D691D0u);
        return 0x08D70000u;
    }
    if (what != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B218E8(game);
    frame.close();
    return func_08B32F64(game, 0x08D691B4u);
}

// Releases the strings held by the words in [first, last): drops the use count of each one that is not the empty string.
GT_FUNCTION(0x08C2FBF8u, func_08C2FBF8, Void, (Game &game, Ptr<u32> first, u32 last)) {
    GT_FRAME(0x30u);
    for (Ptr<u32> cursor = first; cursor != last;) {
        const u32 chars = *cursor;
        ++cursor;
        const u32 rep = chars - 0xCu;
        if (rep == 0x08D74FD0u) continue;
        if (static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu)) > 0) continue;
        func_08B8542C(game, rep);
    }
}

} // namespace gt::game
