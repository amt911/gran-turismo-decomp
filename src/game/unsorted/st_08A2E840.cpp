// Structured rewrites of functions from 08A2E840 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Destructor of the object: shuts down the global at 0x08CF6648 when its flag at 0x08CF664C is set, then runs the base
// destructor and frees the 0x14 bytes.
void func_08A2E840(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CBE590u);
        give(ctx, 0x08CBE590u);
        const u32 owner = word(rt, 0x08CF6648u);
        if (owner != 0u) {
            const u32 owned = u8_at(rt, 0x08CF664Cu);
            give(ctx, owned);
            if (owned != 0u) {
                call(rt, ctx, 0x08B097ACu, {owner});
                call(rt, ctx, 0x08B64654u, {owner});
                put(rt, 0x08CF6648u, 0u);
                put8(rt, 0x08CF664Cu, 0u);
            }
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}

// Stores into the holder `self` a new boolean object with the answer of 0x08B09818 for the global service.
void func_08A2F858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CF0000u);
    const u32 value = call(rt, ctx, 0x08B09818u, {word(rt, 0x08CF6648u)});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), value});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

// Script call (result holder, -, argument count, argument objects): builds a request from up to five integers and starts it
// on the global service. The result is a boolean: the start's answer when the mode is not 0, else whether the job succeeded.
void func_08A2F8A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x80u);
    if (count <= 0) return;
    const u32 request = frame.at(0xCu);
    put(rt, frame.at(0x10u), 4u);
    put(rt, frame.at(0x1Cu), 0x800u);
    put(rt, frame.at(0x20u), 5000000u);
    put(rt, frame.at(0x24u), 6000000u);
    put(rt, frame.at(0x2Cu), 1000000u);
    put(rt, frame.at(0x28u), 6u);
    put(rt, frame.at(0x38u), 0x3000u);
    put(rt, frame.at(0x3Cu), 0x11u);
    put8(rt, frame.at(0x4Cu), 1u);
    put(rt, frame.at(0x50u), 0x4E20u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x14u), 0u);
    put16(rt, frame.at(0x18u), 1u);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x34u), 0x11u);
    put(rt, frame.at(0x40u), 0u);
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x48u), 0u);

    const u32 mode = integer_argument_362(rt, ctx, arguments, 0u);
    put(rt, frame.at(0xCu), mode);
    if (count >= 2 && mode == 1u) put(rt, frame.at(0x10u), integer_argument_362(rt, ctx, arguments, 1u));
    if (count >= 3) put(rt, frame.at(0x14u), integer_argument_362(rt, ctx, arguments, 2u));
    if (count >= 4) put(rt, frame.at(0x1Cu), integer_argument_362(rt, ctx, arguments, 3u) * 2u);
    if (count >= 5) put(rt, frame.at(0x30u), integer_argument_362(rt, ctx, arguments, 4u));

    const u32 jobs = call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});
    const u32 service = word(rt, 0x08CF6648u);
    put(rt, jobs + 0x14u, 0x08B0A1F0u);
    put(rt, jobs + 0x18u, service);
    const u32 job = call(rt, ctx, 0x08B09A04u, {service});
    const u32 started = call(rt, ctx, 0x08B30284u, {job, request});

    const u32 final_mode = word(rt, frame.at(0xCu));
    give(ctx, final_mode);
    if (final_mode != 0u) {
        call(rt, ctx, guest::new_bool_object, {frame.at(0u), started});
        assign_and_destroy_362(rt, ctx, result, frame.at(0u));
        return;
    }
    if (started == 0u) {
        call(rt, ctx, guest::new_bool_object, {frame.at(8u), 0u});
        assign_and_destroy_362(rt, ctx, result, frame.at(8u));
        return;
    }
    u32 succeeded = 0u;
    for (;;) {
        const s32 state = s32_at(rt, job + 0xCu);
        give(ctx, static_cast<u32>(state));
        if (state < 0) break;
        const s32 progress = s32_at(rt, job + 0x12A8u);
        give(ctx, static_cast<u32>(progress));
        if (progress > 0) {
            succeeded = 1u;
            break;
        }
        call(rt, ctx, 0x08B2E2B8u, {500u, 1u});
    }
    call(rt, ctx, guest::new_bool_object, {frame.at(4u), succeeded});
    assign_and_destroy_362(rt, ctx, result, frame.at(4u));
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

// Passes the singleton at 0x08D77154 (built on the first call) to 0x08A76AB4 together with the output argument.
void func_08A30A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D77154u) == 0u) {
        const u32 created = call(rt, ctx, 0x08A5BC20u, {0x14u, 4u});
        call(rt, ctx, 0x08A2DED0u, {created});
        put(rt, 0x08D77154u, created);
        call(rt, ctx, guest::object_retain, {created});
        call(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
        const u32 pointer = word(rt, frame.at(0u));
        if (pointer == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC388u});
        call(rt, ctx, 0x08A9BACCu, {pointer, 0x08C1A988u});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    const u32 singleton = word(rt, 0x08D77154u);
    put(rt, frame.at(4u), singleton);
    give(ctx, singleton);
    call(rt, ctx, 0x08A76AB4u, {out, frame.at(4u)});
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

// Stores into the holder `self` the object made from the text that 0x08B31B3C looks up (formatted from 0x08C8E67C when it
// finds none), then releases the formatted string.
void func_08A314B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    const u32 buffer = frame.at(0x14u);
    if (call(rt, ctx, 0x08B31B3Cu, {0x08D69170u, buffer, 0x80u}) != 0u) {
        const u32 text = frame.at(0xCu);
        const u32 holder = frame.at(0x10u);
        call(rt, ctx, 0x08B85EB8u, {text, buffer, frame.at(3u)});
        call(rt, ctx, 0x08A6D2D4u, {holder, text});
        assign_and_destroy_362(rt, ctx, self, holder);
        release_string_362(rt, ctx, word(rt, text), frame.at(1u));
    } else {
        const u32 text = frame.at(4u);
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x08B85EB8u, {text, 0x08C8E67Cu, frame.at(2u)});
        call(rt, ctx, 0x08A6D2D4u, {holder, text});
        assign_and_destroy_362(rt, ctx, self, holder);
        release_string_362(rt, ctx, word(rt, text), frame.at(0u));
    }
}

// Destructor of the object: hands the member at +0x18 its value at +0x14 through its first virtual function, clears both,
// runs the base destructor and frees the 0x1C bytes.
void func_08A31A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD14C0u);
        give(ctx, 0x08CD14C0u);
        const u32 member = word(rt, self + 0x18u);
        if (member != 0u) {
            call_virtual(rt, ctx, member, 0u, {member, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Stores into the holder `self` the object that 0x08A6D2D4 makes from the string at 0x08CFF348.
void func_08A31B0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A6D2D4u, {frame.at(0u), 0x08CFF348u});
    assign_and_destroy_362(rt, ctx, self, frame.at(0u));
}

// Initialises the object: passes a formatted text to its virtual +0x108, takes a weak reference to the handle of
// 0x08A76A94 into +0x38 and registers its handlers.
void func_08A31B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CACA44u, frame.at(1u)});
    call(rt, ctx, method, {self, text});
    release_string_362(rt, ctx, word(rt, text), frame.at(0u));

    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, handle);

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A31A88u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CACA4Cu, 0x08A31AC8u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CACA54u, 0x08A31AC8u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CACA58u, 0x08A31B0Cu});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CACA68u, 0x08A31B0Cu});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CACA78u, 0x08A31AC8u});
}

} // namespace st_08A2E840
} // namespace gt::game

GT_DECOMP(0x08A2E840u, gt::game::st_08A2E840::func_08A2E840, gt::ReturnKind::Word);
GT_DECOMP(0x08A2F858u, gt::game::st_08A2E840::func_08A2F858, gt::ReturnKind::Word);
GT_DECOMP(0x08A2F8A8u, gt::game::st_08A2E840::func_08A2F8A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A30418u, gt::game::st_08A2E840::func_08A30418, gt::ReturnKind::Word);
GT_DECOMP(0x08A30870u, gt::game::st_08A2E840::func_08A30870, gt::ReturnKind::Word);
GT_DECOMP(0x08A30A18u, gt::game::st_08A2E840::func_08A30A18, gt::ReturnKind::Word);
GT_DECOMP(0x08A30DACu, gt::game::st_08A2E840::func_08A30DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08A30E98u, gt::game::st_08A2E840::func_08A30E98, gt::ReturnKind::Word);
GT_DECOMP(0x08A314B0u, gt::game::st_08A2E840::func_08A314B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A31A18u, gt::game::st_08A2E840::func_08A31A18, gt::ReturnKind::Word);
GT_DECOMP(0x08A31B0Cu, gt::game::st_08A2E840::func_08A31B0C, gt::ReturnKind::Word);
GT_DECOMP(0x08A31B54u, gt::game::st_08A2E840::func_08A31B54, gt::ReturnKind::Word);
