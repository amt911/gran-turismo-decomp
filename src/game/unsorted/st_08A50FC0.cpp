// Structured rewrites of functions from 08A50FC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x08A50F70 with index 0 and priority 0xFFFF (the static ctor/dtor of one script binding).
GT_FUNCTION(0x08A50FC0u, func_08A50FC0, Word, (Game &game)) {
    return create_or_delete_mutex(game, 0u, 0xFFFFu);
}

// Destroys the object at self: takes the heap mutex, releases the two holders at self+0 and self+4, then unlocks.
GT_FUNCTION(0x08A50FCCu, flush_held_fonts, Word, (Game &game, Ptr<Object_08A50FCC> self)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_font_lock);
        const u32 first = self->first_font;
        if (first != 0u) platform::font_flush(game, first);
        const u32 second = self->f4;
        if (second != 0u) platform::font_flush(game, second);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_font_lock));
}

// Forwards to 0x08A51CCC with index 1 and priority 0xFFFF (the static ctor of one script binding).
GT_FUNCTION(0x08A51D1Cu, stULong_enlist_at_start, Word, (Game &game)) {
    return stULong_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A51FD0 with the global pointer at 0x08CF6D78 (v0 is also loaded with 0x08CF0000 first).
GT_FUNCTION(0x08A520B0u, stULong_fill_class, Word, (Game &game)) {
    return stULong_register_members(game, g_stulong_class);
}

// Forwards to 0x08A5219C with index 1 and priority 0xFFFF (the static ctor of one script binding).
GT_FUNCTION(0x08A521ECu, stUInt_enlist_at_start, Word, (Game &game)) {
    return stUInt_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A52494 with the global pointer at 0x08CF6D94 (v0 is also loaded with 0x08CF0000 first).
GT_FUNCTION(0x08A52574u, stUInt_fill_class, Word, (Game &game)) {
    return stUInt_register_members(game, g_stuint_class);
}

// Forwards to 0x08A52868 with index 1 and priority 0xFFFF (the static ctor of one script binding).
GT_FUNCTION(0x08A528B8u, stType_enlist_at_start, Word, (Game &game)) {
    return stType_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A52C1C with the global pointer at 0x08CF6DB0 (v0 is also loaded with 0x08CF0000 first).
GT_FUNCTION(0x08A52D30u, stType_fill_class, Word, (Game &game)) {
    return stType_register_members(game, g_sttype_class);
}

// Forwards to 0x08A530D8 with index 1 and priority 0xFFFF (the static ctor of one script binding).
GT_FUNCTION(0x08A53128u, stStructure_enlist_at_start, Word, (Game &game)) {
    return stStructure_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A53D4C with the global pointer at 0x08CF6DCC (v0 is also loaded with 0x08CF0000 first).
GT_FUNCTION(0x08A53EA4u, stStructure_fill_class, Word, (Game &game)) {
    return stStructure_register_members(game, g_ststructure_class);
}

// Forwards to 0x08A55184 with index 1 and priority 0xFFFF (the static ctor of one script binding).
GT_FUNCTION(0x08A551D4u, stString_enlist_at_start, Word, (Game &game)) {
    return stString_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
