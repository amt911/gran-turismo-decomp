// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared by the vtable constructors: build the base, set the vtable, then call the member at +0x14.
u32 ctor_member_tail(Game &game, u32 self, u32 first, u32 vtable, void (*base)(Game &, u32, u32),
                     u32 (*tail)(Game &, u32, u32), u32 second) {
    GT_FRAME(0x10u);
    base(game, self, first);
    put(game, self, vtable);
    frame.close();
    return tail(game, self + 0x14u, second);
}

// Same, for the base that takes only the object.
u32 ctor_member_tail(Game &game, u32 self, u32 vtable, void (*base)(Game &, u32),
                     u32 (*tail)(Game &, u32, u32), u32 second) {
    GT_FRAME(0x10u);
    base(game, self);
    put(game, self, vtable);
    frame.close();
    return tail(game, self + 0x14u, second);
}

// Fills a VLA-sized buffer from `self`, then passes it to the consumer; returns what the sizing call left in v0.
u32 vla_fill(Game &game, u32 self, u32 arg, u32 (*fill)(Game &, u32, u32, u32)) {
    auto &[runtime, context] = game;
    Frame frame(game, 0x20u);
    SavedAndReloaded saved(runtime, context, frame, {{16u, 0x10u}, {17u, 0x14u}, {30u, 0x18u}, {31u, 0x1Cu}});
    VisibleRegisters registers(context);
    registers.set(0u, self);
    registers.set(1u, arg);
    call_enter_hook(game);
    const u32 count = g_entry_capacity;
    const u32 size = ((count << 2) + 0xFu) & ~0xFu;
    Frame buffer_frame(game, size);
    const u32 buffer = buffer_frame.at(0);
    const u32 first = fill(game, buffer, self, 0u);
    registers.set(0u, first);
    const u32 left = call_leave_hook(game);
    set_flag_on_all_nodes(game, buffer, first, arg);
    return left;
}

// Calls the holder's object virtual slot and stores the two result words at +0x18 / +0x1C of `self`.
u32 store_pair_from_virtual(Game &game, u32 self, u32 holder, u32 message, u32 slot) {
    GT_FRAME(0x10u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, slot, {object});
    put(game, self + 0x18u, result.v0);
    put(game, self + 0x1Cu, result.v1);
    return result.v0;
}

} // namespace

// Stores the pair from the holder object's vtable slot 0x50 at +0x18 / +0x1C.
GT_FUNCTION(0x08A5DBF0u, hULong_assign_value, Word, (Game &game, Ptr<hULong> self, u32 holder)) {
    return store_pair_from_virtual(game, self, holder, text_08CB0080, 0x50u);
}

// Constructor: builds the base at 0x08A725A0, sets vtable 0x08CD3A18, forwards a2 to the member at +0x14.
GT_FUNCTION(0x08A74468u, Class_08CD3A18_construct, Word, (Game &game, u32 self, u32 first, u32 second)) {
    return ctor_member_tail(game, self, first, methods_08CD3A18, with_words<Class_08CD3990_construct>, with_words<Holder_copy_3>, second);
}

// Constructor: builds the base at 0x08A80214, sets vtable 0x08CD3A58, forwards a2 to the member at +0x14.
GT_FUNCTION(0x08A749C4u, Class_08CD3A58_construct, Word, (Game &game, u32 self, u32 first, u32 second)) {
    return ctor_member_tail(game, self, first, methods_08CD3A58, with_words<Class_08CD4120_construct>, with_words<func_08A90480>, second);
}

// Constructor: builds the base at 0x08A86BDC, sets vtable 0x08CD3AA0, forwards a2 to the member at +0x14.
GT_FUNCTION(0x08A74F70u, Class_08CD3AA0_construct_2, Word, (Game &game, u32 self, u32 first, u32 second)) {
    return ctor_member_tail(game, self, first, methods_08CD3AA0, with_words<Class_08CD42B8_construct>, with_words<func_08A90480>, second);
}

// Constructor: builds the base at 0x08A5D5A0, sets vtable 0x08CD40C8, forwards a2 to the member at +0x14.
GT_FUNCTION(0x08A7B4BCu, Class_08CD40C8_construct, Word, (Game &game, u32 self, u32 first, u32 second)) {
    return ctor_member_tail(game, self, first, methods_08CD40C8, with_words<Class_08CD2578_construct>, with_words<func_08A7C0F0>, second);
}

// Stores the pair from the holder object's vtable slot 0x40 at +0x18 / +0x1C.
GT_FUNCTION(0x08A82E68u, hLong_assign_value, Word, (Game &game, Ptr<hLong> self, u32 holder)) {
    return store_pair_from_virtual(game, self, holder, text_08CB168C, 0x40u);
}

// Constructor: builds the base at 0x08A76ACC, sets vtable 0x08CBEF70, forwards a1 to the member at +0x14.
GT_FUNCTION(0x08A87084u, hFunctionObject_construct_4, Word, (Game &game, u32 self, u32 first)) {
    return ctor_member_tail(game, self, methods_of_hFunctionObject, with_words<SlotObject_construct>, with_words<func_08A86D10>, first);
}

// Constructor: builds the base at 0x08A76ACC, sets vtable 0x08CB7218, forwards a1 to the member at +0x14.
GT_FUNCTION(0x08A89F10u, hException_construct_2, Word, (Game &game, u32 self, u32 first)) {
    return ctor_member_tail(game, self, methods_of_hException, with_words<SlotObject_construct>, with_words<String_copy>, first);
}

// Constructor: builds the base at 0x08A5D5A0, sets vtable 0x08CD43D8, forwards a2 to the member at +0x14.
GT_FUNCTION(0x08A91AA8u, Class_08CD43D8_construct_2, Word, (Game &game, u32 self, u32 first, u32 second)) {
    return ctor_member_tail(game, self, first, methods_08CD43D8, with_words<Class_08CD2578_construct>, with_words<func_08A92500>, second);
}

// The object's vtable slot 0x50 gives two words for +0x18 / +0x1C.
GT_FUNCTION(0x08B877D4u, hULong_assign_value_2, Word, (Game &game, Ptr<hULong> self, u32 holder)) {
    return store_pair_from_virtual(game, self, holder, text_08C97FCC, 0x50u);
}

// The object's vtable slot 0x40 gives two words for +0x18 / +0x1C.
GT_FUNCTION(0x08B8897Cu, hLong_assign_value_2, Word, (Game &game, Ptr<hLong> self, u32 holder)) {
    return store_pair_from_virtual(game, self, holder, text_08C9832C, 0x40u);
}

} // namespace gt::game
