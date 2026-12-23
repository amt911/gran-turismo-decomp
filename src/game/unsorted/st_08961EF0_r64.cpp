// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961EF0_r64 {

using namespace gt::game::structured;

// Builds a 0x88-byte job from `source`, `name`, a setting, the owner cell (a3), four fields (t0-t3) and the shared
// pointer at the ninth argument; wraps it in a counted handle, passes it through the owner and drops the local references.
void func_08961EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 setting = argument(ctx, 2);
    const u32 owner_cell = argument(ctx, 3);
    const u32 field_58 = argument(ctx, 4);
    const u32 field_5C = argument(ctx, 5);
    const u32 field_60 = argument(ctx, 6);
    const u32 field_64 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    const u32 shared = word(rt, frame.at(0x50u));
    const u32 counted = word(rt, shared + 4u);
    const u32 first = word(rt, shared);
    retain_block(rt, ctx, counted);
    put(rt, frame.at(0x10u), setting);
    put(rt, frame.at(0x14u), owner_cell);

    const u32 job = call(rt, ctx, 0x08B62344u, {0x88u});
    call(rt, ctx, 0x08AC0640u, {job});
    put(rt, job + 0x30u, 0x08BE2F7Cu);
    put(rt, job, 0x08CC6868u);
    put(rt, job + 0x38u, first);
    put(rt, job + 0x20u, 0u);
    put(rt, job + 0x24u, 0u);
    put(rt, job + 0x28u, 0u);
    put(rt, job + 0x2Cu, 0u);
    put(rt, job + 0x34u, 0u);
    put(rt, job + 0x3Cu, counted);
    retain_block(rt, ctx, counted);

    put(rt, job + 0x40u, word(rt, source));
    const u32 first_block = word(rt, source + 4u);
    put(rt, job + 0x44u, first_block);
    retain_block(rt, ctx, first_block);
    put(rt, job + 0x48u, word(rt, source + 8u));
    const u32 second_block = word(rt, source + 0xCu);
    put(rt, job + 0x4Cu, second_block);
    retain_block(rt, ctx, second_block);

    call(rt, ctx, 0x08B93CD8u, {job + 0x50u, name, frame.at(0u)});
    put(rt, job + 0x58u, field_58);
    put(rt, job + 0x54u, word(rt, frame.at(0x10u)));
    put(rt, job + 0x5Cu, field_5C);
    put(rt, job + 0x60u, field_60);
    put(rt, job + 0x64u, field_64);
    put(rt, job + 0x70u, 0u);
    put(rt, job + 0x74u, 0u);
    put(rt, job + 0x78u, 0u);
    put(rt, job + 0x7Cu, 0u);
    put(rt, job + 0x80u, 0u);
    put(rt, job + 0x84u, 0u);

    const u32 owner = word(rt, word(rt, frame.at(0x14u)));
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, frame.at(4u), job);
    call(rt, ctx, 0x08B34B24u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});

    const u32 handle = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, handle + 4u, 1u);
    put(rt, handle + 8u, 1u);
    put(rt, handle, 0x08CC68A8u);
    put(rt, handle + 0xCu, job);
    put(rt, handle + 0x10u, owner);
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, frame.at(8u), handle);

    if (word(rt, owner + 0x2Cu) != 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
        if (word(rt, owner + 0x2Cu) == 0u) {
            const u32 delegate = word(rt, owner + 0x34u);
            const u32 weak = word(rt, owner + 0x38u);
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
            if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
            call(rt, ctx, 0x08B34B24u, {owner});
            if (delegate != 0u) call_virtual(rt, ctx, delegate, 8u, {delegate});
            if (weak != 0u) call_virtual(rt, ctx, weak, 0u, {weak, delegate});
        }
        if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, job, 4u, {job});
        call(rt, ctx, 0x08B34888u, {owner});
        if (word(rt, owner + 0x2Cu) != 0u) {
            call(rt, ctx, 0x08B34B24u, {owner});
            put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
            if (word(rt, owner + 0x2Cu) == 0u) {
                const u32 delegate = word(rt, owner + 0x34u);
                const u32 weak = word(rt, owner + 0x38u);
                put(rt, owner + 0x34u, 0u);
                put(rt, owner + 0x38u, 0u);
                if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
                call(rt, ctx, 0x08B34B24u, {owner});
                if (delegate != 0u) call_virtual(rt, ctx, delegate, 8u, {delegate});
                if (weak != 0u) call_virtual(rt, ctx, weak, 0u, {weak, delegate, job});
            }
        } else {
            call(rt, ctx, 0x08B34B24u, {owner});
            const u32 cell = owner + 0x34u;
            const u32 delegate = word(rt, cell + 4u);
            if (delegate != 0u) {
                call_virtual(rt, ctx, delegate, 0u, {delegate, word(rt, owner + 0x34u)});
                put(rt, cell + 4u, 0u);
                put(rt, owner + 0x34u, 0u);
            }
            call(rt, ctx, 0x08B28BE0u, {owner});
            call(rt, ctx, 0x08B64654u, {owner});
            give(ctx, word(rt, frame.at(8u)));
            tail_call(ctx, 0x089621F4u, {word(rt, frame.at(8u)), job});
            return;
        }
    } else {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 cell = owner + 0x34u;
        const u32 delegate = word(rt, cell + 4u);
        if (delegate != 0u) {
            call_virtual(rt, ctx, delegate, 0u, {delegate, word(rt, owner + 0x34u)});
            put(rt, cell + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        give(ctx, word(rt, frame.at(8u)));
        tail_call(ctx, 0x089621F4u, {word(rt, frame.at(8u)), job});
        return;
    }

    if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, job, 4u, {job});
    call(rt, ctx, 0x08BE079Cu, {frame.at(8u), job + 0x20u, job});
    call(rt, ctx, 0x08BE2F7Cu, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));

    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
        if (word(rt, owner + 0x2Cu) == 0u) {
            const u32 delegate = word(rt, owner + 0x34u);
            const u32 weak = word(rt, owner + 0x38u);
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
            if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
            call(rt, ctx, 0x08B34B24u, {owner});
            if (delegate != 0u) call_virtual(rt, ctx, delegate, 8u, {delegate});
            if (weak != 0u) call_virtual(rt, ctx, weak, 0u, {weak, delegate});
        }
        release_block(rt, ctx, counted);
        return;
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    const u32 cell = owner + 0x34u;
    const u32 delegate = word(rt, cell + 4u);
    if (delegate != 0u) {
        call_virtual(rt, ctx, delegate, 0u, {delegate, word(rt, owner + 0x34u)});
        put(rt, cell + 4u, 0u);
        put(rt, owner + 0x34u, 0u);
    }
    call(rt, ctx, 0x08B28BE0u, {owner});
    call(rt, ctx, 0x08B64654u, {owner});
    give(ctx, word(rt, frame.at(8u)));
    tail_call(ctx, 0x089621F4u, {word(rt, frame.at(8u)), job});
}

// Script method (a2 = argument count, a3 = arguments): with an argument, hands a value made from 0x089788A8 of the found object
// to virtual +0xC4 of the argument's object; then always runs 0x0897BC08 on the found object.
void func_0897BFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 lookup = frame.at(8u);
    call(rt, ctx, 0x08978000u, {lookup});

    if (signed_of(count) > 0) {
        const u32 argument_lookup = frame.at(4u);
        call(rt, ctx, 0x08A5D2D4u, {argument_lookup, arguments});
        const u32 receiver = word(rt, argument_lookup);
        if (receiver == 0u) call(rt, ctx, guest::null_object_check, {0x08CA32CCu});
        const u32 table = word(rt, receiver);
        const u32 object = word(rt, lookup);
        const u32 method = word(rt, table + 0xC4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});

        const u32 number = call(rt, ctx, 0x089788A8u, {object});
        const u32 holder = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {holder, number});
        call(rt, ctx, method, {receiver, holder});
        call(rt, ctx, guest::holder_destroy, {holder});
        call(rt, ctx, guest::holder_destroy, {argument_lookup});
    }

    const u32 object = word(rt, lookup);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    call(rt, ctx, 0x0897BC08u, {object});
    call(rt, ctx, guest::holder_destroy, {lookup});
}

// Object holder (argument 0): replaces it with a new Adhoc integer holding bit 9 of the word at +0x138 of the object that
// 0x089A354C fetches.
void func_089A3FEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = frame.at(0u);
    const u32 source = frame.at(4u);
    call(rt, ctx, 0x089A354Cu, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D28u});
    const u32 flag = bit_field(word(rt, object + 0x138u), 9u, 1u);
    call(rt, ctx, guest::new_integer_object, {value, flag});
    if (self != value) call(rt, ctx, guest::holder_reset, {self, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Initialises a session object from a parameter block and runs it to completion. Writes to *result 0 or the session's
// answer at +0x84; returns 0, the error of 0x08A1CB1C, or 14 when `check` is set and the answer is not accepted.
void func_08A1CECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 parameters = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    const u32 result = argument(ctx, 4);
    const u32 check = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 session = object + 8u;
    const u32 first_text = word(rt, parameters);
    const u32 second_text = word(rt, parameters + 4u);
    const u32 third_text = word(rt, parameters + 8u);
    const u32 field_10 = word(rt, parameters + 0x10u);
    const u32 field_0C = word(rt, parameters + 0xCu);
    call(rt, ctx, 0x08A1CDBCu, {session});
    put(rt, session + 0x30u, owner);
    call(rt, ctx, 0x08B7C830u, {object + 0x44u, first_text, 0xDu});
    call(rt, ctx, 0x08B7C830u, {object + 0x54u, second_text, 0x14u});
    put(rt, session + 0x60u, option);
    call(rt, ctx, 0x08B7C830u, {object + 0x6Cu, third_text, 0xDu});

    const u32 source = 0x08C8E450u, key = object + 0x5E4u;
    const u32 key_0 = word(rt, source);
    const u32 key_1 = word(rt, source + 4u);
    const u32 key_2 = word(rt, source + 8u);
    const u32 key_3 = word(rt, source + 0xCu);
    put_unaligned(rt, key, key_0);
    put_unaligned(rt, key + 4u, key_1);
    put_unaligned(rt, key + 8u, key_2);
    put(rt, session + 0x74u, field_0C);
    put(rt, session + 0x78u, field_10);
    put(rt, session + 0x5ECu, 0u);
    put_unaligned(rt, key + 0xCu, key_3);
    give(ctx, key);
    call(rt, ctx, 0x08ACB5B4u, {object, session, key_0, key_1, key_3, key_2});

    while (call(rt, ctx, 0x08ACB1BCu, {object}) != 0u) {
    }
    const u32 error = call(rt, ctx, 0x08A1CB1Cu, {object});
    if (error != 0u) {
        put(rt, result, 0u);
        give(ctx, error);
        return;
    }
    const u32 answer = word(rt, session + 0x7Cu);
    if (check != 0u && answer != 0x7530u && (word(rt, session + 0x34u) & 3u) != 1u) {
        put(rt, result, 0u);
        give(ctx, 0xEu);
        return;
    }
    put(rt, result, answer);
    give(ctx, 0u);
}

} // namespace st_08961EF0_r64
} // namespace gt::game

GT_DECOMP(0x08961EF0u, gt::game::st_08961EF0_r64::func_08961EF0, gt::ReturnKind::Word);
GT_DECOMP(0x0897BFECu, gt::game::st_08961EF0_r64::func_0897BFEC, gt::ReturnKind::Word);
GT_DECOMP(0x089A3FECu, gt::game::st_08961EF0_r64::func_089A3FEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CECCu, gt::game::st_08961EF0_r64::func_08A1CECC, gt::ReturnKind::Word);
