// Functions that share the helpers of this file.
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Reads one byte from the stream (a1) through its vtable slot +8 and hands it with bit 0 flipped to 0x0896A7B0 for the
// object (a0), after releasing the temporary std::string the reader left in the frame.
GT_FUNCTION(0x089727C0u, mWidget_load_detach_parent, Void, (Game &game, Ptr<Object_08808D54> object, Ptr<Object_089727C0_1> stream)) {
    GT_FRAME(0x30u);
    const u32 empty_rep = &g_empty_string_sentinel;
    VisibleRegisters visible(game);
    visible.set(0u, empty_rep);
    visible.set(2u, object);
    put(game, frame.at(8u), empty_rep + 0x0Cu);
    put(game, frame.at(12u), 0xFFFFFFFFu);
    put(game, frame.at(16u), frame.at(1u));
    put(game, frame.at(4u), methods_08CCD9C0);
    const Ptr<Object_089727C0_vtable> vtable = stream->vtable;
    call_pointer(game, vtable->callback, {stream, frame.at(4u), vtable});
    const u32 data = word(game, frame.at(8u));
    put(game, frame.at(4u), methods_08CCD990);
    const u32 owner = data - 0xCu;
    visible.set(1u, owner);
    if (owner != empty_rep) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, owner);
    }
    const u32 value = u8_at(game, frame.at(1u));
    mWidget_set_packable(game, object, value ^ 1u);
}

// After 0x08A02218(object, parameter), creates the children at +0x120 / +0x124 / +0x128 that are still missing; with flag 4 at
// +0x60 binds three named slots (+0x12C..+0x134). Ends in the object's virtual +0x250(object, parameter).
GT_FUNCTION(0x089B684Cu, mOptionMenu_reload_and_bind_menu_children, Word, (Game &game, Ptr<Object_0896F9DC> object, u32 parameter)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_20, 0x20u);
    const Saved saved(game, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {21u, 0x44u}, {31u, 0x48u}});
    VisibleRegisters visible(game);
    visible.set(2u, object);
    visible.set(3u, parameter);
    mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(object), parameter);

    if (object->fader == 0u) {
        GT_LOCAL(Object_0880B184_2, found, 0x18u);
        GT_LOCAL(Object_08A69B3C, name, 0x14u);
        GT_LOCAL(u32, wrapped, 0x1Cu);
        visible.set(4u, address_of(found));
        Holder_make_empty(game, address_of(found));
        visible.set(0u, address_of(name));
        Symbol_from_text(game, &name, text_08CA5978);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(object), address_of(found), address_of(name));
        Symbol_release(game, &name.symbol);
        const u32 value = found.f0;
        if (value != 0u) {
            visible.set(5u, address_of(wrapped));
            mWidget_holder_from(game, address_of(wrapped), &found);
            const Ptr<Object_08808D54> child = wrapped;
            object->fader = child;
            bits(local_20) = 0u;
            set_bounds_2(game, child, 0u, &local_20, 0u, 0u);
            mWidget_set_pack_allocate_y(game, object->fader, 0u);
            gt_core_holder_destroy(game, &wrapped);
        }
        gt_core_holder_destroy(game, &found.f0);
    }
    if (object->fader != 0u && object->child_list == 0u) {
        GT_LOCAL(u32, found, 0x1Cu);
        GT_LOCAL(Object_08A69B3C, name, 0x10u);
        GT_LOCAL(u32, wrapped, 0x18u);
        visible.set(5u, address_of(found));
        Holder_make_empty(game, address_of(found));
        const Ptr<Object_08808D54> owner = object->fader;
        visible.set(1u, owner);
        visible.set(0u, address_of(name));
        Symbol_from_text(game, &name, text_08CA5980);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(owner), address_of(found), address_of(name));
        Symbol_release(game, &name.symbol);
        const u32 value = found;
        if (value != 0u) {
            visible.set(4u, address_of(wrapped));
            mVBox_holder_from_2(game, address_of(wrapped), address_of(found));
            const Ptr<Object_08808D54> child = wrapped;
            object->child_list = child;
            bits(local_20) = 0u;
            set_bounds_2(game, child, 0u, &local_20, 0u, 0u);
            mWidget_set_packing(game, object->child_list, 1u);
            gt_core_holder_destroy(game, &wrapped);
        }
        gt_core_holder_destroy(game, &found);
    }
    if (object->fader != 0u && object->f128 == 0u) {
        GT_LOCAL(Object_0880B184_2, found, 0x18u);
        GT_LOCAL(Object_08A69B3C, name, 0xCu);
        GT_LOCAL(u32, wrapped, 0x1Cu);
        visible.set(4u, address_of(found));
        Holder_make_empty(game, address_of(found));
        const Ptr<Object_08808D54> owner = object->fader;
        visible.set(1u, owner);
        visible.set(0u, address_of(name));
        Symbol_from_text(game, &name, text_08CA5988);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(owner), address_of(found), address_of(name));
        Symbol_release(game, &name.symbol);
        const u32 value = found.f0;
        visible.set(5u, address_of(wrapped));
        if (value != 0u) {
            mWidget_holder_from(game, address_of(wrapped), &found);
            const u32 child = wrapped;
            object->f128 = child;
            bits(local_20) = 0u;
            set_bounds_2(game, child, 0u, &local_20, 0u, 0u);
            gt_core_holder_destroy(game, &wrapped);
        }
        gt_core_holder_destroy(game, &found.f0);
    }

    if ((object->flags & 4u) != 0u) {
        GT_LOCAL(Object_08A69B3C, first_name, 8u);
        GT_LOCAL(Object_08A69B3C, second_name, 4u);
        GT_LOCAL(Object_08A69B3C, third_name, 0u);
        visible.set(0u, address_of(first_name));
        Symbol_from_text(game, &first_name, text_08CA5990);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(object), object + 0x12Cu, address_of(first_name));
        Symbol_release(game, &first_name.symbol);
        visible.set(0u, address_of(second_name));
        Symbol_from_text(game, &second_name, text_08CA599C);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(object), object + 0x130u, address_of(second_name));
        Symbol_release(game, &second_name.symbol);
        Symbol_from_text(game, &third_name, text_08CA59AC);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(object), object + 0x134u, address_of(third_name));
        Symbol_release(game, &third_name.symbol);
    }
    return call_virtual(game, object, 0x250u, {object, parameter}).v0;
}

} // namespace gt::game
