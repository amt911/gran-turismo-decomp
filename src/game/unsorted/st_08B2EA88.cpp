// Structured rewrites of functions from 08B2EA88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2EA88 {

using namespace gt::game::structured;

// Tail call of 0x08B2EA38 with (0, 0xFFFF).
void func_08B2EA88(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B2EA38u, {0u, 0xFFFFu});
}

// Tail call of 0x08B2ECF0 with (1, 0xFFFF).
void func_08B2ED60(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B2ECF0u, {1u, 0xFFFFu});
}

// Shuts down the object by the state at +0. 1: 0x08C7A8D0 then 0x08C7A8C8 on the handle at +0x10, if any.
// 2: 0x08C7B1E0 on the word at +0xC when the byte at +4 is set, and that byte is cleared. Other states do nothing.
void func_08B2EE2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 handle = 0u;
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = word(rt, object);
        if (state == 1u) {
            const u32 current = word(rt, object + 0x10u);
            give(ctx, current);
            if (current == 0u) return;
            second = call_full(rt, ctx, 0x08C7A8D0u, {current, 0u, 0u, 0u, 0u}).a1;  // passed on as the callee left it
            handle = word(rt, object + 0x10u);
        } else {
            if (state == 2u) {
                const u32 active = u8_at(rt, object + 4u);
                give(ctx, active);
                if (active != 0u) call(rt, ctx, 0x08C7B1E0u, {word(rt, object + 0xCu)});
                put8(rt, object + 4u, 0u);
            } else {
                give(ctx, 2u);
            }
            return;
        }
    }
    tail_call(ctx, 0x08C7A8C8u, {handle, second});
}

// Tail call of 0x08B2F120 with (1, 0xFFFF).
void func_08B2F164(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B2F120u, {1u, 0xFFFFu});
}

// Tail call of 0x08B2F120 with (0, 0xFFFF).
void func_08B2F170(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B2F120u, {0u, 0xFFFFu});
}

// Sets the two words at object + 0x9638 and + 0x963C to -1.
void func_08B2F44C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0) + 0x10000u;
    put(rt, base - 0x69C8u, 0xFFFFFFFFu);
    put(rt, base - 0x69C4u, 0xFFFFFFFFu);
    give(ctx, 0x10000u);
}

// Clears every one of the 15 entries (0x98 bytes each, from object + 0x9C0) whose first two words match the 6-byte key
// at the second argument, under the lock at object + 0x8FC.
void func_08B2F5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 lock = object + 0x8FCu;
    GuestFrame frame(ctx, 0x30u);
    const u32 key = unaligned_word(rt, source);
    const u32 key_byte5 = u8_at(rt, source + 5u);
    const u32 key_byte4 = u8_at(rt, source + 4u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), key);
    put8(rt, frame.at(4u), key_byte4);
    put8(rt, frame.at(5u), key_byte5);
    call(rt, ctx, guest::heap_lock, {lock, source, key_byte5});
    u32 entry = object + 0x9C0u;
    for (u32 index = 0u; index < 15u; ++index, entry += 0x98u) {
        if (word(rt, entry) == word(rt, frame.at(0u)) && word(rt, entry + 4u) == word(rt, frame.at(4u))) {
            call(rt, ctx, guest::memset, {entry, 0u, 0x98u});
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
}

// When the arguments are (1, 0xFFFF), calls 0x08B2F17C(0x1800, 1) and keeps the result at 0x08D69164.
void func_08B2F808(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 1u);
    if (kind != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    put(rt, 0x08D69164u, call(rt, ctx, 0x08B2F17Cu, {0x1800u, 1u}));
}

// Tail call of 0x08B2F808 with (1, 0xFFFF).
void func_08B2F848(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B2F808u, {1u, 0xFFFFu});
}

// Address of entry `index` (0x1A8 bytes each, from table + 0xB0) when 0x08B2F5AC(table, index) accepts it, else 0.
void func_08B2F854(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 entry = 0u;
    if (call(rt, ctx, 0x08B2F5ACu, {table, index}) != 0u) entry = table + index * 0x1A8u + 0xB0u;
    give(ctx, entry);
}

// 1 when the id at object + 0xC is not negative and 0x08C7AE80(id) is not negative either, else 0.
void func_08B2FE44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 id = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, id);
    bool valid = false;
    if (signed_of(id) >= 0) valid = signed_of(call(rt, ctx, 0x08C7AE80u, {id})) >= 0;
    give(ctx, valid ? 1u : 0u);
}

// When 0x08B319FC(object) is 3, makes sure the word at +0x18 is filled (0x08B318E4(0x2C00)) and answers whether it is
// above zero; in any other state answers 1.
void func_08B31A64(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 answer = 1u;
    if (call(rt, ctx, 0x08B319FCu, {object}) == 3u) {
        u32 value = word(rt, object + 0x18u);
        if (value == 0u) {
            value = call(rt, ctx, 0x08B318E4u, {0x2C00u});
            put(rt, object + 0x18u, value);
        }
        answer = signed_of(value) > 0 ? 1u : 0u;
    }
    give(ctx, answer);
}

} // namespace st_08B2EA88
} // namespace gt::game

GT_DECOMP(0x08B2EA88u, gt::game::st_08B2EA88::func_08B2EA88, gt::ReturnKind::Word);
GT_DECOMP(0x08B2ED60u, gt::game::st_08B2EA88::func_08B2ED60, gt::ReturnKind::Word);
GT_DECOMP(0x08B2EE2Cu, gt::game::st_08B2EA88::func_08B2EE2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F164u, gt::game::st_08B2EA88::func_08B2F164, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F170u, gt::game::st_08B2EA88::func_08B2F170, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F44Cu, gt::game::st_08B2EA88::func_08B2F44C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F5D0u, gt::game::st_08B2EA88::func_08B2F5D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F808u, gt::game::st_08B2EA88::func_08B2F808, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F848u, gt::game::st_08B2EA88::func_08B2F848, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F854u, gt::game::st_08B2EA88::func_08B2F854, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FE44u, gt::game::st_08B2EA88::func_08B2FE44, gt::ReturnKind::Word);
GT_DECOMP(0x08B31A64u, gt::game::st_08B2EA88::func_08B31A64, gt::ReturnKind::Word);
