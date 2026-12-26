// Structured rewrites of functions from 089B139C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B139C {

using namespace gt::game::structured;

namespace {

// Takes the vector {begin, end, capacity} at `vector` (leaving it empty), runs 0x08BF8B48 on its elements and frees its block.
// The three words are kept at `copy` on the stack across the call; `scratch` is the stack byte 0x08BF8B48 is given.
static void empty_vector_569(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 copy, u32 scratch) {
    const u32 begin = word(rt, vector), end = word(rt, vector + 4u), capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put(rt, copy, begin);
    put(rt, copy + 8u, capacity);
    put(rt, copy + 4u, end);
    give(ctx, begin);
    call(rt, ctx, 0x08BF8B48u, {begin, end, scratch, capacity});
    const u32 block = word(rt, copy);
    const s32 size = signed_of(word(rt, copy + 8u) - block);
    give(ctx, block);
    if (block != 0u) call(rt, ctx, 0x08A5BC54u, {block, static_cast<u32>(size >> 2) * 4u, 4u});
}

} // namespace

} // namespace st_089B139C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B139C;

// Teardown of `self`: tells the object at +0xBC (virtual +0x164), then empties and frees the vectors at +0x18, +0x24 and +0x30.
GT_FUNCTION(0x089B139Cu, func_089B139C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 object = word(game, self + 0xBCu);
    if (object != 0u) call_virtual(game, object, 0x164u, {object, self});
    empty_vector_569(game.rt, game.ctx, self + 0x18u, frame.at(0x1Cu), frame.at(2u));
    empty_vector_569(game.rt, game.ctx, self + 0x24u, frame.at(0x10u), frame.at(1u));
    empty_vector_569(game.rt, game.ctx, self + 0x30u, frame.at(4u), frame.at(0u));
}

// Resets `self`: runs 0x089B17AC on it, then six member resets, each with a zero argument (the last one as a tail call).
GT_FUNCTION(0x089B17B8u, func_089B17B8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_089B17AC(game, self);
        func_089B0044(game, self, 0u);
        func_089AB008(game, self, 0u);
        func_089B05F8(game, self, 0u);
        func_089B08E4(game, self, 0u);
        func_089AFF3C(game, self, 0u);
    }
    func_089B0284(game, self, 0u);
}

// Refreshes the float at object+0x234 from the handle at +0x22C (0 without one; +0x230 picks the getter), then passes it on
// with 1.0 to 0x08968F20 and, as two rows, to 0x089E0550; finishes with 0x089E0620(object, a1).
GT_FUNCTION(0x089B48E0u, func_089B48E0, Word, (Game &game, u32 object, u32 option)) {
    Frame frame(game, 0x40u);
    const u32 handle = word(game, object + 0x22Cu);
    if (handle == 0u) {
        put(game, object + 0x234u, 0u);
    } else {
        const u32 flag = u8_at(game, object + 0x230u);
        low_word_before(game, flag);
        const float fetched = call_address(game, flag != 0u ? 0x08A38BE0u : 0x08A38C1Cu, {handle}).f0;
        put_float(game, object + 0x234u, fetched);
    }
    put_float(game, frame.at(0u), float_at(game, object + 0x234u));
    put_float(game, frame.at(4u), 1.0f);
    func_08968F20(game, object, frame.at(0u));
    const float value = float_at(game, object + 0x234u);
    put_float(game, frame.at(0x10u), value);
    put_float(game, frame.at(8u), value);
    put_float(game, frame.at(0x14u), 1.0f);
    put(game, frame.at(0xCu), 0u);
    func_089E0550(game, object, 1u, frame.at(8u));
    func_089E0550(game, object, 2u, frame.at(0x10u));
    return func_089E0620(game, object, option);
}

// Sets the smart pointer at self+0x22C from `record` (a1): builds a temporary one (from 0x08CF6ED8 when the record's first
// word is 0), stores it in the member and destroys the temporary.
GT_FUNCTION(0x089B49ACu, func_089B49AC, Word, (Game &game, u32 self, u32 record)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 member = self + 0x22Cu;
    const u32 first_word = word(game, record);
    if (first_word == 0u) func_08A39198(game, temporary, 0x08CF6ED8u);
    else func_08A391F0(game, temporary, record);
    if (member != temporary) gt_core_holder_reset(game, member, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Forwards to the virtual function at slot +0x19C of the object.
GT_FUNCTION(0x089B5088u, func_089B5088, Word, (Game &game, u32 object)) {
    const u32 vtable = word(game, object);
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + 0x19Cu), {object}).v0;
}

// Walks the object chain of `self` (+0x124, then +0xF4, then 0x08968A38), numbering the objects without flag 0x1000 at +0xE0.
// Returns the first number that reaches `limit` (a1), or -1 when the chain ends first.
GT_FUNCTION(0x089B5BD8u, func_089B5BD8, Word, (Game &game, u32 self, s32 limit)) {
    Frame frame(game, 0x10u);
    const u32 head = word(game, self + 0x124u);
    if (head != 0u) {
        u32 object = word(game, head + 0xF4u);
        s32 index = 0;
        while (object != 0u) {
            const u32 flag = word(game, object + 0xE0u) & 0x1000u;
            if (flag == 0u) {
                if (index >= limit) {
                    return static_cast<u32>(index);
                }
                ++index;
            }
            object = func_08968A38(game, object);
        }
    }
    return 0xFFFFFFFFu;
}

// The position of `target` (a1) among the objects of `self`'s chain without flag 0x1000 at +0xE0 (the walk of 0x089B5BD8).
// If it is not found, the position of the last counted one; -1 when the chain is empty.
GT_FUNCTION(0x089B5CD4u, func_089B5CD4, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x10u);
    s32 index = -1;
    const u32 head = word(game, self + 0x124u);
    if (head != 0u) {
        u32 object = word(game, head + 0xF4u);
        while (object != 0u) {
            const u32 flag = word(game, object + 0xE0u) & 0x1000u;
            if (flag == 0u) {
                ++index;
                if (object == target) break;
            }
            object = func_08968A38(game, object);
        }
    }
    return static_cast<u32>(index);
}

// Asks 0x089B5D48(a1, a2) for a value and hands it, by address, to 0x08969188(object, ...); 0x08CF6ED8 stands in when it is 0.
// Returns the object (a0).
GT_FUNCTION(0x089B5DB4u, func_089B5DB4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 found = func_089B5D48(game, a1, a2);
    if (found != 0u) {
        put(game, frame.at(0u), found);
        func_08969188(game, object, frame.at(0u));
    } else {
        func_08969188(game, object, 0x08CF6ED8u);
    }
}

// Destructor: sets the vtables at +0 and +0x38, destroys the smart pointers at +0x134, +0x130 and +0x12C, then the base
// destructor 0x089A29E4.
GT_FUNCTION(0x089B7124u, func_089B7124, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCAC10u);
        put(game, self + 0x38u, 0x08CCAE6Cu);
        gt_core_holder_destroy(game, self + 0x134u);
        gt_core_holder_destroy(game, self + 0x130u);
        gt_core_holder_destroy(game, self + 0x12Cu);
    }
    return func_089A29E4(game, self);
}

// Constructor: the base 0x089BB804, the vtables at +0 and +0x38, then 0x089B883C(self + 0x64, self).
GT_FUNCTION(0x089B92E8u, func_089B92E8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_089BB804(game, self);
        put(game, self, 0x08CCA7C8u);
        put(game, self + 0x38u, 0x08CCA978u);
    }
    return func_089B883C(game, self + 0x64u, self);
}

// Constructor (same code as 0x089B92E8): the base 0x089BB804, the vtables at +0 and +0x38, then 0x089B883C(self + 0x64, self).
GT_FUNCTION(0x089B932Cu, func_089B932C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_089BB804(game, self);
        put(game, self, 0x08CCA7C8u);
        put(game, self + 0x38u, 0x08CCA978u);
    }
    func_089B883C(game, self + 0x64u, self);
}

} // namespace gt::game
