// Structured rewrites of functions from 08A17014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A17014
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A17014;

// Four tests on the object (a1); each that answers non-zero sends the matching float (f12-f15) to 0x0896A9C4 through
// its own pointer argument.
GT_FUNCTION(0x08A17014u, func_08A17014, Void, (Game &game, u32, u32 object, float f0, float f1, float f2, float f3)) {
    const float first = f0, second = f1;
    const float third = f2, fourth = f3;
    Frame frame(game, 0x30u);
    if (func_08966FB0(game, object) != 0u) {
        put_float(game, frame.at(0u), first);
        func_0896A9C4(game, object, frame.at(0u), 0u, 0u, 0u);
    }
    if (func_08966FEC(game, object) != 0u) {
        put_float(game, frame.at(0u), second);
        func_0896A9C4(game, object, 0u, frame.at(0u), 0u, 0u);
    }
    if (func_08967028(game, object) != 0u) {
        put_float(game, frame.at(0u), third);
        func_0896A9C4(game, object, 0u, 0u, frame.at(0u), 0u);
    }
    if (func_08967064(game, object) != 0u) {
        put_float(game, frame.at(0u), fourth);
        func_0896A9C4(game, object, 0u, 0u, 0u, frame.at(0u));
    }
}

// Under the heap lock, disposes of the request (a1): an idle one with nothing at +0xA8 is handed to the listener's
// virtual +0x1C, otherwise its buffer is freed.
GT_FUNCTION(0x08A17428u, func_08A17428, Void, (Game &game, u32, u32 request)) {
    if (request == 0u) return;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08CF6250u);
        const bool busy = u8_at(game, request + 0xE9u) != 0u;
        const u32 buffer = word(game, request + 0xC8u);
        if (!busy && word(game, request + 0xA8u) == 0u) {
            const u32 listener = word(game, 0x08CF6248u);
            const u32 size = word(game, request + 0xB8u);
            call_virtual(game, listener, 0x1Cu, {listener, buffer, size, 1u, listener});
        } else if (buffer != 0u) {
            gt_libc_free(game, buffer);
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF6250u);
}

// Constructs the base of the object (a0), then clears its five words at +4..+0x14; returns what the base call returned.
GT_FUNCTION(0x08A17C10u, func_08A17C10, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A17B28(game, object, a1);
    put(game, object + 0x14u, 0u);
    put(game, object + 0x4u, 0u);
    put(game, object + 0x8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
}

// Forwards five words (a1-t1) to 0x08966B20; the flag behind the holder (a0) swaps the second pair with the first.
GT_FUNCTION(0x08A17CD8u, func_08A17CD8, Void, (Game &game, u32 holder, u32 subject, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 first_low = a2, first_high = a3;
    const u32 second_low = a4, second_high = a5;
    const u32 swapped = word(game, word(game, holder));
    if (swapped == 0u) {
        func_08966B20(game, subject, first_low, first_high, second_low, second_high);
    } else {
        func_08966B20(game, subject, second_low, second_high, first_low, first_high);
    }
}

// Forwards five words (a1-t1) to 0x0896A35C; the flag behind the object (a0) swaps them in pairs: (a1, a3, a2, t1, t0).
GT_FUNCTION(0x08A18010u, func_08A18010, Void, (Game &game, u32 object, u32 target, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 first = a2, second = a3;
    const u32 third = a4, fourth = a5;
    const u32 table = word(game, object);
    if (word(game, table) != 0u) {
        func_0896A35C(game, target, second, first, fourth, third);
    } else {
        func_0896A35C(game, target, first, second, third, fourth);
    }
}

// Applies up to four optional float cells (a2, a3, t0, t1) to the target (a1), each behind its own test; the flag
// behind the object (a0) swaps the cells in pairs.
GT_FUNCTION(0x08A18270u, func_08A18270, Void, (Game &game, u32 object, u32 target, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 first = a2, second = a3;
    const u32 third = a4, fourth = a5;
    Frame frame(game, 0x30u);
    const u32 table = word(game, object);
    const bool swapped = word(game, table) != 0u;
    apply_cell_579(game.rt, game.ctx, 0x08966FB0u, target, swapped ? second : first, 0u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08966FECu, target, swapped ? first : second, 1u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08967028u, target, swapped ? fourth : third, 2u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08967064u, target, swapped ? third : fourth, 3u, frame.at(0u));
}

// 0x08A18270 with four float values (f12-f15) instead of cells: they are stored on the stack and passed by address.
GT_FUNCTION(0x08A1845Cu, func_08A1845C, Void, (Game &game, u32 object, u32 target, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0u), f0);
    put_float(game, frame.at(4u), f1);
    put_float(game, frame.at(8u), f2);
    put_float(game, frame.at(0xCu), f3);
    func_08A18270(game, object, target, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
}

// Joins the string from 0x08A19698(a0), a3 and t0 (a default when null) into the buffer a1 if their lengths sum to
// less than a2. Returns 1 when it did, else 0.
GT_FUNCTION(0x08A19728u, func_08A19728, Word, (Game &game, u32 source, u32 out, u32 limit, u32 middle, u32 suffix)) {
    if (suffix == 0u) suffix = 0x08CA9D14u;
    Frame frame(game, 0x20u);
    const u32 prefix = func_08A19698(game);
    u32 length = gt_libc_strlen(game, prefix);
    length += gt_libc_strlen(game, middle);
    length += gt_libc_strlen(game, suffix);
    if (length >= limit) return 0u;
    put8(game, out, 0u);
    func_08B7B9AC(game, out, prefix);
    func_08B7B9AC(game, out, middle);
    func_08B7B9AC(game, out, suffix);
    return 1u;
}

// Constructor of the object (a0): base, vtable 0x08CD0698, two cleared words and the members at +0x68, +0x44 and +0x30.
GT_FUNCTION(0x08A1A8C0u, func_08A1A8C0, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08AD023C(game, object);
        put(game, object, 0x08CD0698u);
        put(game, object + 0x64u, 0u);
        func_08B28DCC(game, object + 0x68u);
        put(game, object + 0x90u, 0u);
        func_08ABFF0C(game, object + 0x44u, 1u);
    }
    return func_08ABFF0C(game, object + 0x30u, 1u);
}

// Status of the object (a0) after 0x08ACB4F8: translates the code at +0x24 into a small number, 0xD when unknown.
GT_FUNCTION(0x08A1CB1Cu, func_08A1CB1C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08ACB4F8(game, object);
    u32 status;
    switch (word(game, object + 0x24u)) {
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
    return status;
}

} // namespace gt::game
