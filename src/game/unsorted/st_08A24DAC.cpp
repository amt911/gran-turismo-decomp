// Structured rewrites of functions from 08A24DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A24DAC {

using namespace gt::game::structured;

namespace {

// Wraps `value` in a new boolean object held in the temporary holder `slot`, assigns it to the holder `target` and
// destroys the temporary.
static void assign_bool_582(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 value) {
    call(rt, ctx, guest::new_bool_object, {slot, value});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

} // namespace

} // namespace st_08A24DAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A24DAC;

// Stores the base vtable in the object, releases the singleton at 0x08CF6648 when it exists and its flag byte at
// 0x08CF664C is set, and goes on in 0x08A780B0(object).
static u32 destroy_with_singleton_582(Game &game, u32 object) {
    {
        Frame frame(game, 0x20u);
        put(game, object, 0x08CBE590u);
        const u32 singleton = word(game, 0x08CF6648u);
        if (singleton != 0u) {
            const u32 flag = u8_at(game, 0x08CF664Cu);
            if (flag != 0u) {
                func_08B097AC(game, singleton);
                func_08B64654(game, singleton);
                put(game, 0x08CF6648u, 0u);
                put8(game, 0x08CF664Cu, 0u);
            }
        }
    }
    return func_08A780B0(game, object);
}

// Constructor of the object: builds the members at +0, +0x10 and +0x34, sets the defaults, puts the result of
// 0x08ABB9E8(0) at +0x58 and points both list members back at the object.
GT_FUNCTION(0x08A24DACu, func_08A24DAC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08AB9270(game, object);
    func_08AB9284(game, object + 0x10u);
    func_08AB9284(game, object + 0x34u);
    put(game, object + 0x68u, 0x08D74FDCu);
    put_float(game, object + 0x88u, 1.0f);
    put(game, object + 0x58u, 0u);
    put(game, object + 0x5Cu, 0u);
    put(game, object + 0x60u, 0u);
    put(game, object + 0x64u, 0x08D74FDCu);
    put(game, object + 0x6Cu, 0u);
    put(game, object + 0x70u, 0u);
    put_float(game, object + 0x74u, 1.0f);
    put(game, object + 0x78u, 0u);
    put_float(game, object + 0x7Cu, 1.0f);
    put_float(game, object + 0x80u, 1.0f);
    put(game, object + 0x84u, 0u);
    const u32 member = func_08ABB9E8(game, 0u);
    put(game, object + 0x58u, member);
    put(game, object + 0x20u, object);
    put(game, object + 0x44u, object);
    return member;
}

// Constructor: runs the base 0x08B28DCC(object) and clears the fields from +0x28 to +0x34.
GT_FUNCTION(0x08A26D30u, func_08A26D30, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08B28DCC(game, object);
    put(game, object + 0x34u, 0u);
    put(game, object + 0x28u, 0u);
    put8(game, object + 0x2Cu, 0u);
    put8(game, object + 0x2Du, 0u);
    put(game, object + 0x30u, 0u);
    return result;
}

// Runs the callback at object+0x30 (if any), then under the object's lock records its answer at +0x2D, arms the
// time at +0x34 when the answer is nonzero and marks +0x2C.
GT_FUNCTION(0x08A2703Cu, func_08A2703C, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 callback = word(game, object + 0x30u);
        u32 answer = 0u;
        if (callback != 0u) answer = call_pointer(game, callback, {object}).v0;
        gt_libc_page_heap_heap_lock(game, object);
        put8(game, object + 0x2Du, answer);
        if (answer != 0u) put(game, object + 0x34u, 0x000F4240u);
        put8(game, object + 0x2Cu, 1u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// One-time setup of the static entry at 0x08CF65B0, guarded by the byte at 0x08CF65A8; returns the entry.
GT_FUNCTION(0x08A2C248u, func_08A2C248, Word, (Game &game)) {
    const u32 guard = 0x08CF65A8u;
    const u32 entry = 0x08CF65B0u;
    Frame frame(game, 0x10u);
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        func_08AA3034(game, entry);
        func_08B64494(game, guard);
        func_08B77B1C(game, 0x08A2C240u);
    }
    return entry;
}

// Copies the static data at 0x08CF6ED8 into `out` with 0x08A76AB4, then goes on in 0x08A2D22C(out, source).
GT_FUNCTION(0x08A2D338u, func_08A2D338, Void, (Game &game, u32 out, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, out, 0x08CF6ED8u);
    }
    func_08A2D22C(game, out, source);
}

// Constructor of the object (vtable 0x08CBE590) that also creates the singleton at 0x08CF6648 the first time.
GT_FUNCTION(0x08A2DE64u, func_08A2DE64, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, object);
    put(game, object, 0x08CBE590u);
    const u32 existing = word(game, 0x08CF6648u);
    if (existing == 0u) {
        const u32 singleton = static_cast<u32>(func_08B62344(game, 8u));
        func_08B0ACDC(game, singleton);
        put(game, 0x08CF6648u, singleton);
        put8(game, 0x08CF664Cu, 1u);
        return 0x08CF0000u;
    }
    return existing;
}

// Destructor of the object: drops the singleton if it was created, then 0x08A780B0(object).
GT_FUNCTION(0x08A2E748u, func_08A2E748, Word, (Game &game, u32 object)) {
    return destroy_with_singleton_582(game, object);
}

// Destructor of the object, the same code as 0x08A2E748: drops the singleton, then 0x08A780B0(object).
GT_FUNCTION(0x08A2E7C4u, func_08A2E7C4, Word, (Game &game, u32 object)) {
    return destroy_with_singleton_582(game, object);
}

} // namespace gt::game

