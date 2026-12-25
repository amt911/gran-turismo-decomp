// Structured rewrites of functions from 08A17014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A17014 {

using namespace gt::game::structured;

namespace {

// When the cell is given and the test says so for the target, hands a staged copy of the cell to 0x0896A9C4 as its
// output pointer number `channel` (0-3), the other three null.
static void apply_cell_579(Runtime &rt, AllegrexContext &ctx, u32 test, u32 target, u32 cell, u32 channel, u32 staging) {
    if (cell == 0u || call(rt, ctx, test, {target}) == 0u) return;
    put(rt, staging, word(rt, cell));
    u32 values[4] = {0u, 0u, 0u, 0u};
    values[channel] = staging;
    call(rt, ctx, 0x0896A9C4u, {target, values[0], values[1], values[2], values[3]});
}

} // namespace

// Four tests on the object (a1); each that answers non-zero sends the matching float (f12-f15) to 0x0896A9C4 through
// its own pointer argument.
void func_08A17014(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const float first = float_argument(ctx, 0), second = float_argument(ctx, 1);
    const float third = float_argument(ctx, 2), fourth = float_argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08966FB0u, {object}) != 0u) {
        put_float(rt, frame.at(0u), first);
        call(rt, ctx, 0x0896A9C4u, {object, frame.at(0u), 0u, 0u, 0u});
    }
    if (call(rt, ctx, 0x08966FECu, {object}) != 0u) {
        put_float(rt, frame.at(0u), second);
        call(rt, ctx, 0x0896A9C4u, {object, 0u, frame.at(0u), 0u, 0u});
    }
    if (call(rt, ctx, 0x08967028u, {object}) != 0u) {
        put_float(rt, frame.at(0u), third);
        call(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, frame.at(0u), 0u});
    }
    if (call(rt, ctx, 0x08967064u, {object}) != 0u) {
        put_float(rt, frame.at(0u), fourth);
        call(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, 0u, frame.at(0u)});
    }
}

// Under the heap lock, disposes of the request (a1): an idle one with nothing at +0xA8 is handed to the listener's
// virtual +0x1C, otherwise its buffer is freed.
void func_08A17428(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = argument(ctx, 1);
    if (request == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {0x08CF6250u});
        const bool busy = u8_at(rt, request + 0xE9u) != 0u;
        const u32 buffer = word(rt, request + 0xC8u);
        if (!busy && word(rt, request + 0xA8u) == 0u) {
            const u32 listener = word(rt, 0x08CF6248u);
            const u32 size = word(rt, request + 0xB8u);
            call_virtual(rt, ctx, listener, 0x1Cu, {listener, buffer, size, 1u, listener});
        } else if (buffer != 0u) {
            call(rt, ctx, guest::free, {buffer});
        }
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF6250u});
}

// Constructs the base of the object (a0), then clears its five words at +4..+0x14; returns what the base call returned.
void func_08A17C10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A17B28u, {object});
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x4u, 0u);
    put(rt, object + 0x8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x10u, 0u);
}

// Forwards five words (a1-t1) to 0x08966B20; the flag behind the holder (a0) swaps the second pair with the first.
void func_08A17CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 subject = argument(ctx, 1);
    const u32 first_low = argument(ctx, 2), first_high = argument(ctx, 3);
    const u32 second_low = argument(ctx, 4), second_high = argument(ctx, 5);
    const u32 swapped = word(rt, word(rt, holder));
    give(ctx, second_low);
    if (swapped == 0u) {
        tail_call(ctx, 0x08966B20u, {subject, first_low, first_high, second_low, second_high});
    } else {
        tail_call(ctx, 0x08966B20u, {subject, second_low, second_high, first_low, first_high});
    }
}

// Forwards five words (a1-t1) to 0x0896A35C; the flag behind the object (a0) swaps them in pairs: (a1, a3, a2, t1, t0).
void func_08A18010(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 first = argument(ctx, 2), second = argument(ctx, 3);
    const u32 third = argument(ctx, 4), fourth = argument(ctx, 5);
    const u32 table = word(rt, object);
    give(ctx, table);
    if (word(rt, table) != 0u) {
        tail_call(ctx, 0x0896A35Cu, {target, second, first, fourth, third});
    } else {
        tail_call(ctx, 0x0896A35Cu, {target, first, second, third, fourth});
    }
}

// Applies up to four optional float cells (a2, a3, t0, t1) to the target (a1), each behind its own test; the flag
// behind the object (a0) swaps the cells in pairs.
void func_08A18270(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 first = argument(ctx, 2), second = argument(ctx, 3);
    const u32 third = argument(ctx, 4), fourth = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const bool swapped = word(rt, table) != 0u;
    give(ctx, table);
    apply_cell_579(rt, ctx, 0x08966FB0u, target, swapped ? second : first, 0u, frame.at(0u));
    apply_cell_579(rt, ctx, 0x08966FECu, target, swapped ? first : second, 1u, frame.at(0u));
    apply_cell_579(rt, ctx, 0x08967028u, target, swapped ? fourth : third, 2u, frame.at(0u));
    apply_cell_579(rt, ctx, 0x08967064u, target, swapped ? third : fourth, 3u, frame.at(0u));
}

// 0x08A18270 with four float values (f12-f15) instead of cells: they are stored on the stack and passed by address.
void func_08A1845C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), float_argument(ctx, 0));
    put_float(rt, frame.at(4u), float_argument(ctx, 1));
    put_float(rt, frame.at(8u), float_argument(ctx, 2));
    put_float(rt, frame.at(0xCu), float_argument(ctx, 3));
    call(rt, ctx, 0x08A18270u, {object, target, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
}

// Joins the string from 0x08A19698(a0), a3 and t0 (a default when null) into the buffer a1 if their lengths sum to
// less than a2. Returns 1 when it did, else 0.
void func_08A19728(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    const u32 middle = argument(ctx, 3);
    u32 suffix = argument(ctx, 4);
    if (suffix == 0u) suffix = 0x08CA9D14u;
    GuestFrame frame(ctx, 0x20u);
    const u32 prefix = call(rt, ctx, 0x08A19698u, {source});
    u32 length = call(rt, ctx, guest::strlen, {prefix});
    length += call(rt, ctx, guest::strlen, {middle});
    length += call(rt, ctx, guest::strlen, {suffix});
    give(ctx, 0u);
    if (length >= limit) return;
    put8(rt, out, 0u);
    call(rt, ctx, 0x08B7B9ACu, {out, prefix});
    call(rt, ctx, 0x08B7B9ACu, {out, middle});
    call(rt, ctx, 0x08B7B9ACu, {out, suffix});
    give(ctx, 1u);
}

// Constructor of the object (a0): base, vtable 0x08CD0698, two cleared words and the members at +0x68, +0x44 and +0x30.
void func_08A1A8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AD023Cu, {object});
        put(rt, object, 0x08CD0698u);
        put(rt, object + 0x64u, 0u);
        give(ctx, 0x08CD0698u);
        call(rt, ctx, 0x08B28DCCu, {object + 0x68u});
        put(rt, object + 0x90u, 0u);
        call(rt, ctx, 0x08ABFF0Cu, {object + 0x44u, 1u});
    }
    tail_call(ctx, 0x08ABFF0Cu, {object + 0x30u, 1u});
}

// Status of the object (a0) after 0x08ACB4F8: translates the code at +0x24 into a small number, 0xD when unknown.
void func_08A1CB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ACB4F8u, {object});
    u32 status;
    switch (word(rt, object + 0x24u)) {
    case 0u: status = 0u; break;
    case 1u: status = 1u; break;
    case 2u: status = 2u; break;
    case 0x80110301u:
    case 0x80110341u:
    case 0x80110381u:
    case 0x801103C1u: status = 3u; break;
    case 0x80110302u:
    case 0x80110342u:
    case 0x80110382u:
    case 0x801103C2u: status = 4u; break;
    case 0x80110383u: status = 5u; break;
    case 0x80110344u:
    case 0x80110384u: status = 6u; break;
    case 0x80110305u:
    case 0x80110345u:
    case 0x80110385u:
    case 0x801103C5u: status = 7u; break;
    case 0x80110306u:
    case 0x80110386u:
    case 0x801103C6u: status = 8u; break;
    case 0x80110307u:
    case 0x80110347u:
    case 0x801103C7u: status = 9u; break;
    case 0x80110308u:
    case 0x80110348u:
    case 0x80110388u:
    case 0x801103C8u: status = 0xAu; break;
    case 0x8011030Bu:
    case 0x8011034Bu:
    case 0x8011038Bu:
    case 0x801103CBu: status = 0xBu; break;
    case 0x80110309u: status = 0xCu; break;
    default: status = 0xDu; break;
    }
    give(ctx, status);
}

} // namespace st_08A17014
} // namespace gt::game

GT_DECOMP(0x08A17014u, gt::game::st_08A17014::func_08A17014, gt::ReturnKind::Word);
GT_DECOMP(0x08A17428u, gt::game::st_08A17014::func_08A17428, gt::ReturnKind::Void);
GT_DECOMP(0x08A17C10u, gt::game::st_08A17014::func_08A17C10, gt::ReturnKind::Word);
GT_DECOMP(0x08A17CD8u, gt::game::st_08A17014::func_08A17CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08A18010u, gt::game::st_08A17014::func_08A18010, gt::ReturnKind::Void);
GT_DECOMP(0x08A18270u, gt::game::st_08A17014::func_08A18270, gt::ReturnKind::Word);
GT_DECOMP(0x08A1845Cu, gt::game::st_08A17014::func_08A1845C, gt::ReturnKind::Word);
GT_DECOMP(0x08A19728u, gt::game::st_08A17014::func_08A19728, gt::ReturnKind::Word);
GT_DECOMP(0x08A1A8C0u, gt::game::st_08A17014::func_08A1A8C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CB1Cu, gt::game::st_08A17014::func_08A1CB1C, gt::ReturnKind::Word);
