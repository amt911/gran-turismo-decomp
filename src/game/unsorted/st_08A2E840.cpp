// Structured rewrites of functions from 08A2E840 on, in address order (each was a register-style body before; same address, same behaviour).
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
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The value of the integer object at arguments[index] (its virtual +0x3C), after the null check.
static u32 integer_argument_362(Runtime &rt, AllegrexContext &ctx, u32 arguments, u32 index) {
    const u32 object = word(rt, arguments + index * 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC378u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

// Stores into the holder `self` a new boolean object with the answer of 0x08B09818 for the global service.
void func_08A2F858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CF0000u);
    const u32 value = call(rt, ctx, 0x08B09818u, {word(rt, 0x08CF6648u)});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), value});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

// Stores into the holder `self` a new integer object with the field +0x12A8 of the service's job data.
void func_08A30418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CF0000u);
    const u32 jobs = call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, jobs + 0x12A8u)});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

// Stores into the holder `self` a new boolean object with the flag byte +5 of the service's job data.
void func_08A30870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CF0000u);
    const u32 jobs = call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), u8_at(rt, jobs + 5u)});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

// Stores into the holder `self` an integer object: the byte read by 0x08B31950 when it succeeds, else 0.
void func_08A30DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08B31950u, {0x08D69170u, frame.at(0u)}) != 0u) {
        call(rt, ctx, guest::new_integer_object, {frame.at(8u), u8_at(rt, frame.at(0u))});
        assign_and_destroy_362(rt, ctx, self, frame.at(8u));
    } else {
        call(rt, ctx, guest::new_integer_object, {frame.at(4u), 0u});
        assign_and_destroy_362(rt, ctx, self, frame.at(4u));
    }
}

// Stores into the holder `self` the object that 0x08A76AAC makes from 0x08CF6ED8.
void func_08A30E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

// Stores into the holder `self` the object that 0x08A6D2D4 makes from the string at 0x08CFF348.
void func_08A31B0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A6D2D4u, {frame.at(0u), 0x08CFF348u});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

} // namespace st_08A2E840
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A2E840;

// Destructor of the object: shuts down the global at 0x08CF6648 when its flag at 0x08CF664C is set, then runs the base
// destructor and frees the 0x14 bytes.
GT_FUNCTION(0x08A2E840u, func_08A2E840, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        put(game, self, 0x08CBE590u);
        const u32 owner = word(game, 0x08CF6648u);
        if (owner != 0u) {
            const u32 owned = u8_at(game, 0x08CF664Cu);
            if (owned != 0u) {
                func_08B097AC(game, owner);
                func_08B64654(game, owner);
                put(game, 0x08CF6648u, 0u);
                put8(game, 0x08CF664Cu, 0u);
            }
        }
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Script call (result holder, -, argument count, argument objects): builds a request from up to five integers and starts it
// on the global service. The result is a boolean: the start's answer when the mode is not 0, else whether the job succeeded.
GT_FUNCTION(0x08A2F8A8u, MPDINetwork_startAdHocMatching, Void, (Game &game, u32 result, u32, s32 count, u32 arguments)) {
    Frame frame(game, 0x80u);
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

    const u32 jobs = func_08B09A04(game, word(game, 0x08CF6648u));
    const u32 service = word(game, 0x08CF6648u);
    put(game, jobs + 0x14u, 0x08B0A1F0u);
    put(game, jobs + 0x18u, service);
    const u32 job = func_08B09A04(game, service);
    const u32 started = func_08B30284(game, job, request);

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
        const s32 state = s32_at(game, job + 0xCu);
        if (state < 0) break;
        const s32 progress = s32_at(game, job + 0x12A8u);
        if (progress > 0) {
            succeeded = 1u;
            break;
        }
        func_08B2E2B8(game, 500u);
    }
    adhoc_new_bool_object(game, frame.at(4u), succeeded);
    assign_and_destroy_362(game.rt, game.ctx, result, frame.at(4u));
}

// Passes the singleton at 0x08D77154 (built on the first call) to 0x08A76AB4 together with the output argument.
GT_FUNCTION(0x08A30A18u, func_08A30A18, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    if (word(game, 0x08D77154u) == 0u) {
        const u32 created = func_08A5BC20(game, 0x14u, 4u);
        func_08A2DED0(game, created);
        put(game, 0x08D77154u, created);
        gt_core_object_retain(game, created);
        func_08A9DD14(game, frame.at(0u));
        const u32 pointer = word(game, frame.at(0u));
        if (pointer == 0u) gt_core_null_object_check(game);
        func_08A9BACC(game, pointer, 0x08C1A988u);
        gt_core_holder_destroy(game, frame.at(0u));
    }
    const u32 singleton = word(game, 0x08D77154u);
    put(game, frame.at(4u), singleton);
    func_08A76AB4(game, out, frame.at(4u));
}

// Stores into the holder `self` the object made from the text that 0x08B31B3C looks up (formatted from 0x08C8E67C when it
// finds none), then releases the formatted string.
GT_FUNCTION(0x08A314B0u, MNetworkInterface_getIpAddress, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xB0u);
    const u32 buffer = frame.at(0x14u);
    if (func_08B31B3C(game, 0x08D69170u, buffer, 0x80u) != 0u) {
        const u32 text = frame.at(0xCu);
        const u32 holder = frame.at(0x10u);
        func_08B85EB8(game, text, buffer, frame.at(3u));
        func_08A6D2D4(game, holder, text);
        assign_and_destroy_362(game.rt, game.ctx, self, holder);
        release_string_362(game.rt, game.ctx, word(game, text), frame.at(1u));
    } else {
        const u32 text = frame.at(4u);
        const u32 holder = frame.at(8u);
        func_08B85EB8(game, text, 0x08C8E67Cu, frame.at(2u));
        func_08A6D2D4(game, holder, text);
        assign_and_destroy_362(game.rt, game.ctx, self, holder);
        release_string_362(game.rt, game.ctx, word(game, text), frame.at(0u));
    }
}

// Destructor of the object: hands the member at +0x18 its value at +0x14 through its first virtual function, clears both,
// runs the base destructor and frees the 0x1C bytes.
GT_FUNCTION(0x08A31A18u, func_08A31A18, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD14C0u);
        const u32 member = word(game, self + 0x18u);
        if (member != 0u) {
            call_virtual(game, member, 0u, {member, word(game, self + 0x14u)});
            put(game, self + 0x18u, 0u);
            put(game, self + 0x14u, 0u);
        }
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Initialises the object: passes a formatted text to its virtual +0x108, takes a weak reference to the handle of
// 0x08A76A94 into +0x38 and registers its handlers.
GT_FUNCTION(0x08A31B54u, func_08A31B54, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x108u);
    func_08B85EB8(game, text, 0x08CACA44u, frame.at(1u));
    call_address(game, method, {self, text});
    release_string_362(game.rt, game.ctx, word(game, text), frame.at(0u));

    const u32 handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);

    func_08B8850C(game, self, 0x08CF6F14u, 0x08A31A88u);
    func_08B86FB0(game, self, 0x08CACA4Cu, 0x08A31AC8u);
    func_08B86FB0(game, self, 0x08CACA54u, 0x08A31AC8u);
    func_08B86FB0(game, self, 0x08CACA58u, 0x08A31B0Cu);
    func_08B86FB0(game, self, 0x08CACA68u, 0x08A31B0Cu);
    return func_08B86FB0(game, self, 0x08CACA78u, 0x08A31AC8u);
}

} // namespace gt::game

GT_DECOMP(0x08A2F858u, gt::game::st_08A2E840::func_08A2F858, gt::ReturnKind::Word);
GT_DECOMP(0x08A30418u, gt::game::st_08A2E840::func_08A30418, gt::ReturnKind::Word);
GT_DECOMP(0x08A30870u, gt::game::st_08A2E840::func_08A30870, gt::ReturnKind::Word);
GT_DECOMP(0x08A30DACu, gt::game::st_08A2E840::func_08A30DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08A30E98u, gt::game::st_08A2E840::func_08A30E98, gt::ReturnKind::Word);
GT_DECOMP(0x08A31B0Cu, gt::game::st_08A2E840::func_08A31B0C, gt::ReturnKind::Word);
