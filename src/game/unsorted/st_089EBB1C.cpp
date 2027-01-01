// Structured rewrites of functions from 089EBB1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089EBB1C {

using namespace gt::game::structured;

namespace {

// The empty string's block: a string holds a pointer to its characters, 0xC bytes into its block (reference count at +8).
static constexpr u32 kEmptyStringBlock_353 = &g_empty_string_sentinel;

// Drops one reference of the string whose characters are at `text` and frees its block when that was the last one.
static void release_string_353(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 block = text - 0xCu;
    if (block == kEmptyStringBlock_353) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, allocator});
}

} // namespace

} // namespace st_089EBB1C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089EBB1C;

// Mode 0: `make` builds a string from the object of a new holder and `destination` takes it. Mode 1: `store` gets that object
// and a string made from `text`. Any other mode does nothing and returns 1.
static u32 access_property_353(Game &game, u32 result_holder, u32 source, u32 access_mode, u32 input_text, u32 make, u32 store) {
    const u32 destination = result_holder;
    const u32 mode = access_mode;
    const u32 text = input_text;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, built, 0u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, value, 8u);
    if (mode == 0u) {
        mIconBox_holder_from_2(game, address_of(holder), source);
        const u32 held = holder;
        if (held == 0u) gt_core_null_object_check(game);
        call_address(game, make, {address_of(built), held});
        if (destination != address_of(built)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &built);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    mIconBox_holder_from_2(game, address_of(holder), source);
    Holder_copy_3(game, address_of(value), text);
    const u32 held = holder;
    if (held == 0u) gt_core_null_object_check(game);
    call_address(game, store, {held, address_of(value)});
    gt_core_holder_destroy(game, &value);
    return gt_core_holder_destroy(game, &holder);
}

// Calls the object's virtual +0x108 with the string `name`, swaps the weak reference at +0x38 for what `create` returns and
// registers the two handlers on the object.
static u32 rebuild_child_353(Game &game, u32 self, u32 name, u32 create, u32 first_handler, u32 second_handler) {
    GT_FRAME(0x20u);
    const u32 label = frame.at(0x4u);
    const u32 method = word(game, word(game, self) + 0x108u);
    String_from_text(game, label, name, frame.at(0x1u));
    call_pointer(game, method, {self, label});
    const u32 text = word(game, label);
    release_string_353(game.rt, game.ctx, text, frame.at(0x0u));
    const u32 child = call_address(game, create, {}).v0;
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, child);
    register_method_by_symbol(game, self, &g_method_symbol, first_handler);
    return register_value_member_with_pair(game, self, table_member_registrations, second_handler);
}

// Property accessor (destination string, source, mode, text): mode 0 reads through 0x089E4D5C, mode 1 writes through 0x089EBB00.
GT_FUNCTION(0x089EBB1Cu, mIconBox_update_notify, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 text)) {
    return access_property_353(game, destination, source, mode, text, 0x089E4D5Cu, 0x089EBB00u);
}

// Property accessor (destination string, source, mode, text): mode 0 reads through 0x089E4D88, mode 1 writes through 0x089EBC08.
GT_FUNCTION(0x089EBC24u, mIconBox_visible_notify, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 text)) {
    return access_property_353(game, destination, source, mode, text, 0x089E4D88u, 0x089EBC08u);
}

// Property accessor (destination string, source, mode, text): mode 0 reads through 0x089E4DB4, mode 1 writes through 0x089EBD10.
GT_FUNCTION(0x089EBD2Cu, mIconBox_focus_notify, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 text)) {
    return access_property_353(game, destination, source, mode, text, 0x089E4DB4u, 0x089EBD10u);
}

// Destructor of `self`: frees the vector at +0x14, releases the holder at +0x10 and the strings at +8 and +4, then the base.
GT_FUNCTION(0x089ECE50u, Class_08CCFA30_destroy_and_free, Void, (Game &game, Ptr<Object_089EC798> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CCFA30;
    call_held_object_callback_before_release(game, self);
    func_08C0A850(game, self->f14, self->f18);
    const u32 begin = self->f14;
    if (begin != 0u) {
        free_memory(game, begin);
        gt_core_holder_destroy(game, address_of(self->holder));
    } else {
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    release_string_353(game.rt, game.ctx, self->string_data, frame.at(0x1u));
    const u32 text = self->text;
    const u32 block = text - 0xCu;
    if (block == kEmptyStringBlock_353) {
        operator_delete(game, self);
    } else if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) {
        operator_delete(game, self);
    } else {
        String_free_block(game, block);
        operator_delete(game, self);
    }
}

// Sets the float at self+0x258 to 1 and copies 0x804 bytes from `source` to self+0x264, between 0x08B34880 and 0x08B34B1C on 0x08CF587C.
GT_FUNCTION(0x089EDA30u, set_point_data, Void, (Game &game, Ptr<mGraphFace> self, Ptr<Object_089EDA30_1> source)) {
    const u32 end = source + 0x800u;
    {
        GT_FRAME(0x10u);
        func_08B34880(game, &g_m_graph_face_point_lock);
        put_float(game, self + 0x258u, 1.0f);
        u32 from = source;
        Ptr<Object_089EDA30_to> to = address_of(self->to_point);
        do {
            const u32 first = word(game, from);
            const u32 second = word(game, from + 4u);
            const u32 third = word(game, from + 8u);
            const u32 last_fourth = word(game, from + 0xCu);
            to->f0 = first;
            to->f4 = second;
            to->f8 = third;
            to->fC = last_fourth;
            from += 0x10u;
            ++to;
        } while (from != end);
        const u32 last_word = word(game, from);
        to->f0 = last_word;
    }
    func_08B34B1C(game, &g_m_graph_face_point_lock);
}

// Refreshes the holder at object+0x240 from a string built by 0x089E4C14 and clears bit 7 of the flags at +0x60.
GT_FUNCTION(0x089EFEB4u, refresh_path_holder_from_string, Void, (Game &game, Ptr<Object_089EFEB4> object, Ptr<u32> a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, built, 0u);
    String_assign(game, address_of(object->f238), a1);
    func_089E4C14(game, &built, &g_empty_holder);
    const u32 holder = object + 0x240u;
    if (holder != address_of(built)) gt_core_holder_reset(game, holder, built);
    gt_core_holder_destroy(game, &built);
    const u32 flags = with_bit_field(object->flags, 0u, 7u, 1u);
    object->flags = flags;
}

// (target, object): lets the object's virtual +8 fill a request on the stack, formats it with 0x089ECF44 and hands the text to 0x089EFEB4.
GT_FUNCTION(0x089F0450u, mGraphFace_load_head_image_path, Void, (Game &game, Ptr<Object_089EFEB4> target, Ptr<Object_089F0450_1> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, value, 8u);
    const u32 request = frame.at(0xCu);
    const Ptr<Object_089F0450_table> table = object->method_table;
    const u32 empty_text = kEmptyStringBlock_353 + 0xCu;
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), empty_text);
    value = empty_text;
    put(game, request, methods_08CCD9D8);
    put(game, frame.at(0x18u), address_of(value));
    call_pointer(game, table->method, {object, request, table});
    const u32 request_text = word(game, frame.at(0x10u));
    put(game, request, methods_08CCD990);
    release_string_353(game.rt, game.ctx, request_text, frame.at(0x2u));
    copy_string_2(game, address_of(text), object, &value);
    refresh_path_holder_from_string(game, target, &text);
    const u32 formatted = text;
    release_string_353(game.rt, game.ctx, formatted, frame.at(0x1u));
    const u32 filled = value;
    release_string_353(game.rt, game.ctx, filled, frame.at(0x0u));
}

// Rebuilds the child of `self` (string 0x08CA8058, factory 0x089FD934, handlers 0x089F1468 and 0x089F15E4).
GT_FUNCTION(0x089F0F5Cu, mFunctionEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return rebuild_child_353(game, self, text_08CA8058, 0x089FD934u, 0x089F1468u, 0x089F15E4u);
}

// Destructor of `self`: destroys the range at +0x20, frees its storage, releases the holder at +0x1C and runs 0x089FDE00.
GT_FUNCTION(0x089F10A0u, mFunctionEvent_destroy, Word, (Game &game, Ptr<mFunctionEvent> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mFunctionEvent;
    destroy_holder_range(game, self->begin, self->end, frame.at(0x0u));
    const u32 begin = self->begin;
    if (begin != 0u) {
        free_memory(game, begin);
        gt_core_holder_destroy(game, address_of(self->holder));
    } else {
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return func_089FDE00(game, pointer_cast<mEvent>(self));
}

// Rebuilds the child of `self` (string 0x08CA82D8, factory 0x089FEDFC, handlers 0x089F59B8 and 0x089F5660).
GT_FUNCTION(0x089F57A8u, mFocusLeaveEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return rebuild_child_353(game, self, text_08CA82D8, 0x089FEDFCu, 0x089F59B8u, 0x089F5660u);
}

// Rebuilds the child of `self` (string 0x08CA8358, factory 0x089FEDFC, handlers 0x089F600C and 0x089F5CB4).
GT_FUNCTION(0x089F5DFCu, mFocusEnterEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    return rebuild_child_353(game, self, text_08CA8358, 0x089FEDFCu, 0x089F600Cu, 0x089F5CB4u);
}

// Runs 0x08A105B8 on `self` and, when bit 9 of its flags at +0x60 is set, clears the word at +0x78.
GT_FUNCTION(0x089F65F0u, mFadeActor_release_references, Word, (Game &game, Ptr<mFadeActor> self)) {
    GT_FRAME(0x10u);
    mActor_release_references(game, pointer_cast<Object_08A105B8>(self));
    const u32 flag = self->flags & 0x200u;
    if (flag != 0u) self->widget = 0u;
    return flag;
}

} // namespace gt::game
