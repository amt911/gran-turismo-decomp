// Structured rewrites of functions from 08A724A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-jumps to 0x08A72364 with the global object at 0x08CFF3B4 (v0 left as 0x08D00000, the base of that global).
GT_FUNCTION(0x08A724A8u, hStream_fill_class, Word, (Game &game)) {
    return hStream_register_members(game, g_hstream_class);
}

// Tail-jumps to 0x08A72FF0 with the two arguments (1, 0xFFFF).
GT_FUNCTION(0x08A73040u, hShort_enlist_at_start, Word, (Game &game)) {
    return hShort_enlist_class(game, 0x1u, 0xFFFFu);
}

// Stores into the smart pointer `target` a new integer object made from the holder's (a0) halfword at +0x14 scaled by
// the object at *a3 (virtual slot 0x38) through 0x08B67720; f20 (the number) is spilled at sp+0x20 and restored into f0 at the end.
GT_FUNCTION(0x08A738A8u, raise_short_to_power, Word, (Game &game, Ptr<Object_08A738A8> holder, u32 target, u32, Ptr<Object_08A738A8_3> other)) {
    GT_FRAME(0x30u);
    const float number = static_cast<float>(holder->f14);
    put_float(game, frame.at(0x20u), number);
    const u32 object = other->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = call_virtual(game, object, 0x38u, {object}).v0;
    const float scaled = static_cast<float>(signed_of(method));
    const float answer = raise_to_power_checked(game, number, scaled);
    adhoc_new_integer_object(game, frame.at(0u), static_cast<u32>(gt::trunc_word(answer)));
    if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
    const u32 result = gt_core_holder_destroy(game, frame.at(0u));
    return result;
}

// Tail-jumps to 0x08A7414C with the global object at 0x08CFF3D8 (v0 left as 0x08D00000).
GT_FUNCTION(0x08A742ECu, hShort_fill_class, Word, (Game &game)) {
    return hShort_register_members(game, g_hshort_class);
}

// Tail-jumps to 0x08A76F94 with the two arguments (1, 0xFFFF).
GT_FUNCTION(0x08A76FE4u, hObject_enlist_at_start, Word, (Game &game)) {
    return hObject_enlist_class(game, 0x1u, 0xFFFFu);
}

// Tail-jumps to 0x08A7A614 with the global object at 0x08CFF40C (v0 left as 0x08D00000).
GT_FUNCTION(0x08A7AD80u, hObject_fill_class, Word, (Game &game)) {
    return hObject_register_members(game, g_hobject_class);
}

// Tail-jumps to 0x08A7ADEC with the two arguments (1, 0xFFFF).
GT_FUNCTION(0x08A7AE3Cu, hModuleVariable_enlist_at_start, Word, (Game &game)) {
    return hModuleVariable_enlist_class(game, 0x1u, 0xFFFFu);
}

// Tail-jumps to 0x08A7B358 with the global object at 0x08CFF428 (v0 left as 0x08D00000).
GT_FUNCTION(0x08A7B420u, hModuleVariable_fill_class, Word, (Game &game)) {
    return hModuleVariable_register_members(game, g_hmodulevariable_class);
}

} // namespace gt::game
