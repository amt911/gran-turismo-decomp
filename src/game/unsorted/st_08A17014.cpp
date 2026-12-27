// Structured rewrites of functions from 08A17014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08A17014u, func_08A17014, Void, (Game &game, Ptr<Vector4>, Ptr<Object_08808D54> object, float f0, float f1, float f2, float f3)) {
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
GT_FUNCTION(0x08A17428u, func_08A17428, Void, (Game &game, u32, Ptr<Object_08A17428_1> request)) {
    if (request == 0u) return;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08CF6250u);
        const bool busy = request->fE9 != 0u;
        const u32 buffer = request->fC8;
        if (!busy && request->fA8 == 0u) {
            const u32 listener = word(game, 0x08CF6248u);
            const u32 size = request->fB8;
            call_virtual(game, listener, 0x1Cu, {listener, buffer, size, 1u, listener});
        } else if (buffer != 0u) {
            gt_libc_free(game, buffer);
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF6250u);
}

// Constructs the base of the object (a0), then clears its five words at +4..+0x14; returns what the base call returned.
GT_FUNCTION(0x08A17C10u, func_08A17C10, Void, (Game &game, Ptr<Object_08A17C10> object, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A17B28(game, pointer_cast<Object_08A17B28>(object), a1);
    object->f14 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    object->fC = 0u;
    object->f10 = 0u;
}

// Forwards five words (a1-t1) to 0x08966B20; the flag behind the holder (a0) swaps the second pair with the first.
GT_FUNCTION(0x08A17CD8u, func_08A17CD8, Void, (Game &game, Ptr<Object_08A17CD8> holder, Ptr<Object_08808D54> subject, Ptr<u32> a2, Ptr<u32> a3, Ptr<u32> a4, Ptr<u32> a5)) {
    const Ptr<u32> first_low = a2;
    const Ptr<u32> first_high = a3;
    const Ptr<u32> second_low = a4;
    const Ptr<u32> second_high = a5;
    const u32 swapped = holder->f0->f0;
    if (swapped == 0u) {
        func_08966B20(game, subject, first_low, first_high, second_low, second_high);
    } else {
        func_08966B20(game, subject, second_low, second_high, first_low, first_high);
    }
}

// Forwards five words (a1-t1) to 0x0896A35C; the flag behind the object (a0) swaps them in pairs: (a1, a3, a2, t1, t0).
GT_FUNCTION(0x08A18010u, func_08A18010, Void, (Game &game, Ptr<Object_08A18010> object, Ptr<float> target, Ptr<float> a2, Ptr<float> a3, Ptr<float> a4, Ptr<float> a5)) {
    const Ptr<float> first = a2;
    const Ptr<float> second = a3;
    const Ptr<float> third = a4;
    const Ptr<float> fourth = a5;
    const Ptr<u32> table = object->f0;
    if (*table != 0u) {
        func_0896A35C(game, pointer_cast<Object_08965BE0>(target), second, first, fourth, third);
    } else {
        func_0896A35C(game, pointer_cast<Object_08965BE0>(target), first, second, third, fourth);
    }
}

// Applies up to four optional float cells (a2, a3, t0, t1) to the target (a1), each behind its own test; the flag
// behind the object (a0) swaps the cells in pairs.
GT_FUNCTION(0x08A18270u, func_08A18270, Void, (Game &game, Ptr<Object_08A17B38> object, u32 target, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 first = a2;
    const u32 second = a3;
    const u32 third = a4;
    const u32 fourth = a5;
    Frame frame(game, 0x30u);
    const Ptr<Object_08A17D24_answer> table = object->f0;
    const bool swapped = table->f0 != 0u;
    apply_cell_579(game.rt, game.ctx, 0x08966FB0u, target, swapped ? second : first, 0u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08966FECu, target, swapped ? first : second, 1u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08967028u, target, swapped ? fourth : third, 2u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08967064u, target, swapped ? third : fourth, 3u, frame.at(0u));
}

// 0x08A18270 with four float values (f12-f15) instead of cells: they are stored on the stack and passed by address.
GT_FUNCTION(0x08A1845Cu, func_08A1845C, Void, (Game &game, Ptr<Object_08A17B38> object, Ptr<Object_08808D54> target, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0u), f0);
    put_float(game, frame.at(4u), f1);
    put_float(game, frame.at(8u), f2);
    put_float(game, frame.at(0xCu), f3);
    func_08A18270(game, object, target, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
}

// Joins the string from 0x08A19698(a0), a3 and t0 (a default when null) into the buffer a1 if their lengths sum to
// less than a2. Returns 1 when it did, else 0.
GT_FUNCTION(0x08A19728u, func_08A19728, Word, (Game &game, Ptr<Object_08A19728> source, Ptr<u8> out, u32 limit, Ptr<u8> middle, Ptr<u8> suffix)) {
    if (suffix == 0u) suffix = 0x08CA9D14u;
    Frame frame(game, 0x20u);
    const Ptr<u8> prefix = func_08A19698(game);
    u32 length = gt_libc_strlen(game, prefix);
    length += gt_libc_strlen(game, middle);
    length += gt_libc_strlen(game, suffix);
    if (length >= limit) return 0u;
    *out = 0u;
    func_08B7B9AC(game, out, prefix);
    func_08B7B9AC(game, out, middle);
    func_08B7B9AC(game, out, suffix);
    return 1u;
}

// Constructor of the object (a0): base, vtable 0x08CD0698, two cleared words and the members at +0x68, +0x44 and +0x30.
GT_FUNCTION(0x08A1A8C0u, func_08A1A8C0, Word, (Game &game, Ptr<Object_08A1A8C0> object)) {
    {
        Frame frame(game, 0x10u);
        func_08AD023C(game, pointer_cast<Object_08ACFF80>(object));
        object->f0 = 0x08CD0698u;
        object->f64 = 0u;
        func_08B28DCC(game, address_of(object->f68));
        object->f68.f28.f0 = 0u;
        func_08ABFF0C(game, address_of(object->f44), 1u);
    }
    return func_08ABFF0C(game, address_of(object->f30), 1u);
}

// Status of the object (a0) after 0x08ACB4F8: translates the code at +0x24 into a small number, 0xD when unknown.
GT_FUNCTION(0x08A1CB1Cu, func_08A1CB1C, Word, (Game &game, Ptr<Object_08A1CB1C> object)) {
    Frame frame(game, 0x10u);
    func_08ACB4F8(game, object);
    u32 status;
    switch (object->f8.f1C) {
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
