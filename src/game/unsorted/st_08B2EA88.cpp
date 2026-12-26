// Structured rewrites of functions from 08B2EA88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2EA88 {

using namespace gt::game::structured;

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

} // namespace st_08B2EA88
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2EA88;

// Tail call of 0x08B2EA38 with (0, 0xFFFF).
GT_FUNCTION(0x08B2EA88u, func_08B2EA88, Void, (Game &game)) {
    func_08B2EA38(game, 0u, 0xFFFFu);
}

// Tail call of 0x08B2ECF0 with (1, 0xFFFF).
GT_FUNCTION(0x08B2ED60u, func_08B2ED60, Word, (Game &game)) {
    return func_08B2ECF0(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B2F120 with (1, 0xFFFF).
GT_FUNCTION(0x08B2F164u, func_08B2F164, Void, (Game &game)) {
    func_08B2F120(game, 1u, 0xFFFFu);
}

// Tail call of 0x08B2F120 with (0, 0xFFFF).
GT_FUNCTION(0x08B2F170u, func_08B2F170, Void, (Game &game)) {
    func_08B2F120(game, 0u, 0xFFFFu);
}

// Sets the two words at object + 0x9638 and + 0x963C to -1.
GT_FUNCTION(0x08B2F44Cu, func_08B2F44C, Word, (Game &game, u32 a0)) {
    const u32 base = a0 + 0x10000u;
    put(game, base - 0x69C8u, 0xFFFFFFFFu);
    put(game, base - 0x69C4u, 0xFFFFFFFFu);
    return 0x10000u;
}

// Clears every one of the 15 entries (0x98 bytes each, from object + 0x9C0) whose first two words match the 6-byte key
// at the second argument, under the lock at object + 0x8FC.
GT_FUNCTION(0x08B2F5D0u, func_08B2F5D0, Void, (Game &game, u32 object, u32 source)) {
    const u32 lock = object + 0x8FCu;
    Frame frame(game, 0x30u);
    const u32 key = unaligned_word(game, source);
    const u32 key_byte5 = u8_at(game, source + 5u);
    const u32 key_byte4 = u8_at(game, source + 4u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0u), key);
    put8(game, frame.at(4u), key_byte4);
    put8(game, frame.at(5u), key_byte5);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 entry = object + 0x9C0u;
    for (u32 index = 0u; index < 15u; ++index, entry += 0x98u) {
        if (word(game, entry) == word(game, frame.at(0u)) && word(game, entry + 4u) == word(game, frame.at(4u))) {
            gt_libc_memset(game, entry, 0u, 0x98u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// When the arguments are (1, 0xFFFF), calls 0x08B2F17C(0x1800, 1) and keeps the result at 0x08D69164.
GT_FUNCTION(0x08B2F808u, func_08B2F808, Word, (Game &game, u32 kind, u32 priority)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    if (kind != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    put(game, 0x08D69164u, (result = func_08B2F17C(game, 0x1800u, 1u)));
    return result;
}

// Tail call of 0x08B2F808 with (1, 0xFFFF).
GT_FUNCTION(0x08B2F848u, func_08B2F848, Word, (Game &game)) {
    return func_08B2F808(game, 1u, 0xFFFFu);
}

// Address of entry `index` (0x1A8 bytes each, from table + 0xB0) when 0x08B2F5AC(table, index) accepts it, else 0.
GT_FUNCTION(0x08B2F854u, func_08B2F854, Word, (Game &game, u32 table, u32 index)) {
    Frame frame(game, 0x10u);
    u32 entry = 0u;
    if (func_08B2F5AC(game, table, index) != 0u) entry = table + index * 0x1A8u + 0xB0u;
    return entry;
}

// 1 when the id at object + 0xC is not negative and 0x08C7AE80(id) is not negative either, else 0.
GT_FUNCTION(0x08B2FE44u, func_08B2FE44, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 id = word(game, a0 + 0xCu);
    bool valid = false;
    if (signed_of(id) >= 0) valid = signed_of(call_address(game, 0x08C7AE80u, {id}).v0) >= 0;
    return valid ? 1u : 0u;
}

// When 0x08B319FC(object) is 3, makes sure the word at +0x18 is filled (0x08B318E4(0x2C00)) and answers whether it is
// above zero; in any other state answers 1.
GT_FUNCTION(0x08B31A64u, func_08B31A64, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    u32 answer = 1u;
    if (func_08B319FC(game) == 3u) {
        u32 value = word(game, object + 0x18u);
        if (value == 0u) {
            value = func_08B318E4(game, 0x2C00u);
            put(game, object + 0x18u, value);
        }
        answer = signed_of(value) > 0 ? 1u : 0u;
    }
    return answer;
}

} // namespace gt::game

GT_DECOMP(0x08B2EE2Cu, gt::game::st_08B2EA88::func_08B2EE2C, gt::ReturnKind::Word);
