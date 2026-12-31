// Structured rewrites of functions from 08A2E840 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2E840 {

using namespace gt::game::structured;

namespace {

// Stores the object of the temporary holder into `target` (unless it is the temporary) and destroys the temporary.
static void assign_and_destroy_362(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Drops one reference of the string whose characters are at `data` (header at data - 0xC); the empty string is left alone.
static void release_string_362(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The value of the integer object at arguments[index] (its virtual +0x3C), after the null check.
static u32 integer_argument_362(Runtime &rt, AllegrexContext &ctx, u32 arguments, u32 index) {
    const u32 object = word(rt, arguments + index * 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CAC378});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

} // namespace st_08A2E840
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A2E840;

// Destructor of the object: shuts down the global at 0x08CF6648 when its flag at 0x08CF664C is set, then runs the base
// destructor and frees the 0x14 bytes.
GT_FUNCTION(0x08A2E840u, mPDINetwork_destroy_and_free, Void, (Game &game, Ptr<mPDINetwork> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = methods_of_mPDINetwork;
        const u32 owner = g_pdi_network;
        if (owner != 0u) {
            const u32 owned = g_pdi_network_is_constructed;
            if (owned != 0u) {
                release_member_and_clear_current(game, owner);
                operator_delete(game, owner);
                g_pdi_network = 0u;
                g_pdi_network_is_constructed = 0u;
            }
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Script call (result holder, -, argument count, argument objects): builds a request from up to five integers and starts it
// on the global service. The result is a boolean: the start's answer when the mode is not 0, else whether the job succeeded.
GT_FUNCTION(0x08A2F8A8u, MPDINetwork_startAdHocMatching, Void, (Game &game, u32 result, u32, s32 count, u32 arguments)) {
    GT_FRAME(0x80u);
    if (count <= 0) return;
    const u32 request = frame.at(0xCu);
    put(game, frame.at(0x10u), 4u);
    put(game, frame.at(0x1Cu), 0x800u);
    put(game, frame.at(0x20u), 5000000u);
    put(game, frame.at(0x24u), 6000000u);
    put(game, frame.at(0x2Cu), 1000000u);
    put(game, frame.at(0x28u), 6u);
    put(game, frame.at(0x38u), 0x3000u);
    put(game, frame.at(0x3Cu), 0x11u);
    put8(game, frame.at(0x4Cu), 1u);
    put(game, frame.at(0x50u), 0x4E20u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x14u), 0u);
    put16(game, frame.at(0x18u), 1u);
    put(game, frame.at(0x30u), 0u);
    put(game, frame.at(0x34u), 0x11u);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x48u), 0u);

    const u32 mode = integer_argument_362(game.rt, game.ctx, arguments, 0u);
    put(game, frame.at(0xCu), mode);
    if (count >= 2 && mode == 1u) put(game, frame.at(0x10u), integer_argument_362(game.rt, game.ctx, arguments, 1u));
    if (count >= 3) put(game, frame.at(0x14u), integer_argument_362(game.rt, game.ctx, arguments, 2u));
    if (count >= 4) put(game, frame.at(0x1Cu), integer_argument_362(game.rt, game.ctx, arguments, 3u) * 2u);
    if (count >= 5) put(game, frame.at(0x30u), integer_argument_362(game.rt, game.ctx, arguments, 4u));

    const Ptr<Object_08A2F8A8_jobs> jobs = func_08B09A04(game, g_pdi_network);
    const Ptr<Object_08B0980C> service = g_pdi_network;
    jobs->f14 = 0x08B0A1F0u;
    jobs->service = service;
    const Ptr<Object_08B2F44C> job = func_08B09A04(game, service);
    const u32 started = start_adhoc_matching(game, job, request);

    const u32 final_mode = word(game, frame.at(0xCu));
    if (final_mode != 0u) {
        adhoc_new_bool_object(game, frame.at(0u), started);
        assign_and_destroy_362(game.rt, game.ctx, result, frame.at(0u));
        return;
    }
    if (started == 0u) {
        adhoc_new_bool_object(game, frame.at(8u), 0u);
        assign_and_destroy_362(game.rt, game.ctx, result, frame.at(8u));
        return;
    }
    u32 succeeded = 0u;
    for (;;) {
        const s32 state = signed_of(job->matching_id);
        if (state < 0) break;
        const s32 progress = signed_of(job->member_slots[14u].f88);
        if (progress > 0) {
            succeeded = 1u;
            break;
        }
        sleep_microseconds(game, 500u);
    }
    adhoc_new_bool_object(game, frame.at(4u), succeeded);
    assign_and_destroy_362(game.rt, game.ctx, result, frame.at(4u));
}

// Passes the singleton at 0x08D77154 (built on the first call) to 0x08A76AB4 together with the output argument.
GT_FUNCTION(0x08A30A18u, get_pdi_network_instance, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (g_pdi_network_instance == 0u) {
        const Ptr<mPDINetwork> created = allocate_memory(game, 0x14u, 4u);
        mPDINetwork_construct(game, created);
        g_pdi_network_instance = created;
        gt_core_object_retain(game, created);
        acquire_initialized_instance(game, address_of(local_0));
        const Ptr<Object_08A9BACC> pointer = local_0;
        if (pointer == 0u) gt_core_null_object_check(game);
        append_node_locked(game, pointer, 0x08C1A988u);
        gt_core_holder_destroy(game, &local_0);
    }
    const u32 singleton = g_pdi_network_instance;
    put(game, frame.at(4u), singleton);
    Holder_copy(game, out, frame.at(4u));
}

// Stores into the holder `self` the object made from the text that 0x08B31B3C looks up (formatted from 0x08C8E67C when it
// finds none), then releases the formatted string.
GT_FUNCTION(0x08A314B0u, MNetworkInterface_getIpAddress, Void, (Game &game, u32 self)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, buffer, 0x14u);
    if (Class_08CDA730_get_ip_address(game, &g_network_manager, address_of(buffer), 0x80u) != 0u) {
        GT_LOCAL(u32, text, 0xCu);
        GT_LOCAL(u32, holder, 0x10u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), &buffer, frame.at(3u));
        StringObject_make(game, &holder, &text);
        assign_and_destroy_362(game.rt, game.ctx, self, address_of(holder));
        release_string_362(game.rt, game.ctx, text, frame.at(1u));
    } else {
        GT_LOCAL(u32, text, 4u);
        GT_LOCAL(u32, holder, 8u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&text), table_network_interface_default_text, frame.at(2u));
        StringObject_make(game, &holder, &text);
        assign_and_destroy_362(game.rt, game.ctx, self, address_of(holder));
        release_string_362(game.rt, game.ctx, text, frame.at(0u));
    }
}

// Destructor of the object: hands the member at +0x18 its value at +0x14 through its first virtual function, clears both,
// runs the base destructor and frees the 0x1C bytes.
GT_FUNCTION(0x08A31A18u, mHttp3_destroy_and_free, Void, (Game &game, Ptr<mHttp3> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mHttp3;
        const u32 member = self->f18;
        if (member != 0u) {
            call_virtual(game, member, 0u, {member, self->f14});
            self->f18 = 0u;
            self->f14 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Initialises the object: passes a formatted text to its virtual +0x108, takes a weak reference to the handle of
// 0x08A76A94 into +0x38 and registers its handlers.
GT_FUNCTION(0x08A31B54u, mHttp3_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 method = table->registration_method;
    String_from_text(game, text, text_08CACA44, frame.at(1u));
    call_address(game, method, {self, text});
    release_string_362(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);

    register_method_by_symbol(game, self, &g_method_symbol, 0x08A31A88u);
    register_named_method(game, self, text_08CACA4C, 0x08A31AC8u);
    register_named_method(game, self, text_08CACA54, 0x08A31AC8u);
    register_named_method(game, self, text_08CACA58, 0x08A31B0Cu);
    register_named_method(game, self, text_08CACA68, 0x08A31B0Cu);
    return register_named_method(game, self, text_08CACA78, 0x08A31AC8u);
}

} // namespace gt::game

