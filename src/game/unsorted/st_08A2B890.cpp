// Structured rewrites of functions from 08A2B890 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2B890 {

using namespace gt::game::structured;

namespace {

// The value of a script object: virtual +0x3C, after the release build's null check (class name at 0x08CAC378).
static u32 value_of_361(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CAC378});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

} // namespace st_08A2B890
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A2B890;

// Stores in the holder a new integer object made from the global at 0x08D69174. a0 = the holder.
GT_FUNCTION(0x08A2B890u, MSystemUtility_getAdHocScanState, Word, (Game &game, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_integer_object(game, address_of(temporary), g_adhoc_scan_state);
    if (holder != address_of(temporary)) gt_core_holder_reset(game, holder, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Builds a 0x38-byte block and hands it to 0x08A76AB4 for the object at a0, then registers what that holds with 0x08B86FB0.
// Returns a0.
GT_FUNCTION(0x08A2D068u, register_script_method_2, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, name, 0u);
    Symbol_from_text(game, &name, text_08CAC248);
    const Ptr<hModule> block = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, block, &name.symbol);
    put(game, frame.at(4u), block);
    Holder_copy(game, self, frame.at(4u));
    Symbol_release(game, &name.symbol);
    // The pointer read here is passed on even when it is null, as the original does.
    const Ptr<Object_08A8220C> object = *self;
    if (object == 0u) gt_core_null_object_check(game);
    register_named_method(game, pointer_cast<Object_08808D54>(object), text_08CAC260, 0x08A4C9A4u);
}

// Destructor of the object at a0: releases its member (+0x14, owner at +0x18), runs 0x08A780B0 and frees the 0x1C bytes.
GT_FUNCTION(0x08A2D5A0u, mPDINetworkUserId_destroy_and_free, Void, (Game &game, Ptr<mPDINetworkUserId> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mPDINetworkUserId;
        const u32 owner = self->member.f4;
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, self->member.f0});
            self->member.f4 = 0u;
            self->member.f0 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Set-up of the object at a0: passes a formatted text to its virtual +0x108, keeps a weak reference to what 0x08A76A94
// returns at +0x38 and registers its script members and methods.
GT_FUNCTION(0x08A2D610u, mPDINetworkUserId_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CAC2A8, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A2DAE8u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A2D154u);
    register_native_method(game, object, text_08CAC2E8, 0x08A2D378u);
    register_native_method(game, object, text_08CAC2F4, 0x08A2D434u);
    return register_attribute(game, object, text_08CAC2FC, 0x08A2D840u, 0x08A2D764u);
}

// With at least 2 arguments (a2 = count, a3 = array of objects), passes the values of the first two to 0x08B0997C.
GT_FUNCTION(0x08A2E264u, MPDINetwork_setTimeoutSecond, Void, (Game &game, u32, u32, s32 count, Ptr<Object_08A2E264_3> arguments)) {
    if (count < 2) return;
    Ptr<Object_08B0997C> receiver = 0u;
    u32 first = 0u;
    u32 second = 0u;
    {
        GT_FRAME(0x20u);
        const u32 object = arguments->f0;
        receiver = g_pdi_network;
        first = value_of_361(game.rt, game.ctx, object);
        second = value_of_361(game.rt, game.ctx, arguments->timeout_second);
    }
    set_timeout(game, receiver, first, second);
}

// Calls 0x08B093C8 with the value of the object at *a3 when the count in a2 is exactly 1, else with 0.
GT_FUNCTION(0x08A2E328u, MPDINetwork_setDefaultCommunicatorType, Word, (Game &game, u32, u32, u32 count, Ptr<u32> arguments)) {
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        if (count == 1u) {
            value = value_of_361(game.rt, game.ctx, *arguments);
        }
    }
    return func_08B093C8(game, g_pdi_network, value);
}

// Calls 0x08B0A79C with the value of the object at *a3 when the count in a2 is exactly 1, else with 0.
GT_FUNCTION(0x08A2E39Cu, MPDINetwork_finalizeCommunicator, Word, (Game &game, u32, u32, u32 count, Ptr<u32> arguments)) {
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        if (count == 1u) {
            value = value_of_361(game.rt, game.ctx, *arguments);
        }
    }
    return finalize_communicator(game, g_pdi_network, value);
}

// With arguments (a2 = count, a3 = array of objects), passes the first value to 0x08B092E4; with exactly 2, also the second
// value to 0x08B092FC.
GT_FUNCTION(0x08A2E410u, MPDINetwork_setNetworkSystem, Void, (Game &game, u32, u32, s32 count, Ptr<Object_08A2E410_3> arguments)) {
    if (count <= 0) return;
    u32 second = 0u;
    {
        GT_FRAME(0x10u);
        const u32 first = value_of_361(game.rt, game.ctx, arguments->f0);
        func_08B092E4(game, first);
        if (count != 2) return;
        second = value_of_361(game.rt, game.ctx, arguments->f4);
    }
    func_08B092FC(game, second);
}

// With a2 > 0, converts the argument list at a3 into a temporary holder and passes its object's field +0x14 to 0x08B08D30.
GT_FUNCTION(0x08A2E660u, MPDINetwork_setGameInfo, Void, (Game &game, u32, u32, s32 count, u32 arguments)) {
    if (count <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    mBlob_holder_from_2(game, &temporary, arguments);
    const Ptr<Object_08B08D30> receiver = func_08B0980C(game, g_pdi_network);
    const Ptr<Object_08A2E660_object> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    func_08B08D30(game, receiver, object->f14);
    gt_core_holder_destroy(game, &temporary);
}

// With a2 > 0, converts the argument list at a3 into a temporary holder and passes its object's field +0x14 to 0x08B089BC.
GT_FUNCTION(0x08A2E6D4u, MPDINetwork_setGameInfoApplicationWork, Void, (Game &game, u32, u32, s32 count, u32 arguments)) {
    if (count <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    mBlob_holder_from_2(game, &temporary, arguments);
    const Ptr<Object_08B089BC> receiver = func_08B0980C(game, g_pdi_network);
    const Ptr<Object_08A2E6D4_object> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    func_08B089BC(game, receiver, object->f14);
    gt_core_holder_destroy(game, &temporary);
}

} // namespace gt::game
