// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_counted(Game &game, u32 object) {
    if (object == 0u) return;
    if (!own_count_down(game, object + 4u)) return;
    call_pointer(game, word(game, word(game, object) + 8u), {object});
    if (!own_count_down(game, object + 8u)) return;
    call_pointer(game, word(game, word(game, object) + 0xCu), {object});
}

} // namespace

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0890F1C0 (a0 = out, a1 = owner, a2 = key) -> 0 or 1: 0x08B0EC60(frame +0x60, owner) fills a 0x3C-byte record that is copied
// to frame +0x18; a non-zero first word returns 0. 0x089624EC(key) answers its argument, a pair {object +0, counted block +4} (an
// empty one zeroes frame +0x10 / +0x14). Otherwise, under the lock at object +0x6C (0x08B34888 / 0x08B34B24),
// 0x08B2CB18(object + 8, record word +0x10, 0x80) gives a handle, stored at frame +0x10; the block's use count rises four times
// and falls three (releases), a 0x18-byte control block {vtable 0x08CC2F90, counts 1 / 1, handle, object, block} is allocated
// (0x08B62344) at frame +0x14 and 0x08B8E380(frame +0x14, handle, handle) links it. `out` is assigned {frame +0x10, frame
// +0x14} like a shared pointer (a changed block counts up, the old one is released); frame +0x14 is released again. When out's
// first word is non-zero a closure {0x0890EF6C, out, pointer, record word +0x10} is registered with
// 0x08AC0C38(owner, closure pointer, closure, 1), 0x08AC0B50() runs and the answer is 1, else 0.
GT_FUNCTION(0x0890F1C0u, func_0890F1C0, Void, (Game &game, Ptr<Object_0890F1C0> a0, u32 a1, u32 a2)) {
    const Ptr<Object_0890F1C0> out = a0;    // s5
    const u32 owner = a1;  // s6
    const u32 key = a2;    // s1
    Frame frame(game, 0xD0u);
    func_08B0EC60(game, frame.at(0x60u), owner);
    u32 from = frame.at(0x60u);
    u32 to = frame.at(0x18u);
    for (; from != frame.at(0x90u); from += 0x10u, to += 0x10u) {  // the callee's record, four words at a time
        put(game, to, word(game, from));
        put(game, to + 4u, word(game, from + 4u));
        put(game, to + 8u, word(game, from + 8u));
        put(game, to + 0xCu, word(game, from + 0xCu));
    }
    put(game, to + 8u, word(game, from + 8u));
    put(game, to, word(game, from));
    put(game, to + 4u, word(game, from + 4u));
    const u32 record = word(game, frame.at(0x28u));  // s2 / s7
    if (word(game, frame.at(0x18u)) != 0u) {         // the record's first word says "already done"
        return;
    }
    const Ptr<Object_0890F1C0_pair_value> pair_value = func_089624EC(game, key);  // answers its a0: the pair_value is the key itself
    const Ptr<Object_08BBD3B4> shared = pair_value->f0;                   // s1
    if (shared == 0u) {
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
    } else {
        const Ptr<Object_08ACD404_1> lock = address_of(shared->f6C);
        func_08B34888(game, lock);
        const u32 handle = func_08B2CB18(game, address_of(shared->f8), record, 0x80u);  // s2
        func_08B34B24(game, lock);
        const Ptr<Object_088AFBA4_owner_v2> block = pair_value->f4;  // s1
        const Ptr<Object_08BBD3B4> object = pair_value->f0;      // s3
        if (block != 0u) {
                             Ptr<Object_0890F1C0_address> address = address_of(block->f4);
                             address->f0 += 1u;
                         }
        put(game, frame.at(0x10u), handle);
        if (block != 0u) {
            {
                Ptr<Object_0890F1C0_address> address = address_of(block->f4);
                address->f0 += 1u;
            }
            {
                Ptr<Object_0890F1C0_address> address = address_of(block->f4);
                address->f0 += 1u;
            }
        }
        const Ptr<Object_08BAEEBC> control = static_cast<u32>(func_08B62344(game, 0x18u));
        control->f4 = 1u;
        control->f0 = 0x08CC2F90u;
        control->f8 = 1u;
        control->fC = handle;
        control->f10 = object;
        control->f14 = block;
        if (block != 0u) {
                             Ptr<Object_0890F1C0_address> address = address_of(block->f4);
                             address->f0 += 1u;
                         }
        put(game, frame.at(0x14u), control);
        if (block != 0u) release_counted(game, block);
        if (word(game, frame.at(0x14u)) == 0u) {
            // the allocation failed: the object gives the handle back
            const Ptr<Object_08ACD404_1> inner_lock = address_of(object->f6C);  // s4
            func_08B34888(game, inner_lock);
            func_08B2CE7C(game, address_of(object->f8), handle);
            const u32 count = func_08B2D1A8(game, address_of(object->f8));
            if (count == object->f68) (void)func_08B34CA0(game, inner_lock);
            func_08B34B24(game, inner_lock);
        }
        if (block != 0u) release_counted(game, block);
        func_08B8E380(game, frame.at(0x14u), handle, handle);
        if (block != 0u) release_counted(game, block);
    }
    // out = {frame +0x10, frame +0x14}, a shared-pointer assignment
    Ptr<Object_088AFBA4_owner_v2> control = word(game, frame.at(0x14u));  // s0
    const Ptr<Object_088AFBA4_owner_v2> previous = out->f4;
    out->f0 = word(game, frame.at(0x10u));
    if (control != previous) {
        if (control != 0u) {
                               Ptr<Object_0890F1C0_address> address = address_of(control->f4);
                               address->f0 += 1u;
                           }
        const Ptr<Object_088AFBA4_owner_v2> old = out->f4;
        if (old != 0u) release_counted(game, old);
        out->f4 = control;
        control = word(game, frame.at(0x14u));
    }
    if (control != 0u) release_counted(game, control);
    const u32 pointer = out->f0;  // s1's slot: the result
    if (pointer == 0u) {
        return;
    }
    put(game, frame.at(8u), pointer);
    put(game, frame.at(0u), 0x0890EF6Cu);
    put(game, frame.at(0xCu), record);
    put(game, frame.at(4u), out);
    func_08AC0C38(game, owner, frame.at(8u), frame.at(0u), 1u);
    func_08AC0B50(game);
}

} // namespace gt::game
