// Structured rewrites of functions from 088E48E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E48E8 {

using namespace gt::game::structured;

namespace {

// True when word +0x548 of the state is not -1 and word +0x54C holds the same value.
static bool field_548_confirmed_325(Runtime &rt, u32 state) {
    const u32 value = word(rt, state + 0x548u);
    return value != 0xFFFFFFFFu && value == word(rt, state + 0x54Cu);
}

} // namespace

} // namespace st_088E48E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088E48E8;

// Returns the 64-bit value at +0x208 of the state *object, or 0 while its word +0x200 is zero. a0 = object.
GT_FUNCTION(0x088E48E8u, func_088E48E8, DoubleWord, (Game &game, u32 a0)) {
    const u32 state = word(game, a0);
    u32 low = 0u, high = 0u;
    if (word(game, state + 0x200u) != 0u) {
        low = word(game, state + 0x208u);
        high = word(game, state + 0x20Cu);
    }
    return pair(low, high);
}

// Calls 0x08B0979C and hands what it returns, with the second argument, to 0x08B0A3A4. a1 = value. Returns 1.
GT_FUNCTION(0x088E49ECu, func_088E49EC, Word, (Game &game, u32, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 target = func_08B0979C(game);
    func_08B0A3A4(game, target, value);
    return 1u;
}

// Tells whether word +0x548 of the state *object is set (not -1) and equal to word +0x54C. a0 = object.
GT_FUNCTION(0x088E50F4u, func_088E50F4, Word, (Game &game, u32 a0)) {
    return field_548_confirmed_325(game, word(game, a0)) ? 1u : 0u;
}

// Tells whether word +0x548 of the state *object is set (not -1) and equal to word +0x54C. a0 = object.
GT_FUNCTION(0x088E511Cu, func_088E511C, Word, (Game &game, u32 a0)) {
    return field_548_confirmed_325(game, word(game, a0)) ? 1u : 0u;
}

// Clears the records at +0x128 and +0x178 and the four 0x90-byte entries at +0x210 of the state *object. a0 = object, a1 (low byte):
// when set and 0x088E511C(object) answers 0, ends in the state's virtual +0x14.
GT_FUNCTION(0x088E5C88u, func_088E5C88, Void, (Game &game, u32 object, u32 a1)) {
    const u32 notify = a1 & 0xFFu;
    {
        Frame frame(game, 0x30u);
        const u32 first_state = word(game, object);
        const u32 first_record = first_state + 0x128u;
        put(game, first_record + 8u, 0u);
        put(game, first_record + 0xCu, 0u);
        put16(game, first_record + 2u, 0u);
        put(game, first_record + 4u, 0u);
        put16(game, first_record, 0xFFFFFFFFu);
        const u32 second_record = word(game, object) + 0x178u;
        put16(game, second_record, 0xFFFFFFFFu);
        put(game, second_record + 8u, 0u);
        put(game, second_record + 0xCu, 0u);
        put16(game, second_record + 2u, 0u);
        put(game, second_record + 4u, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 base = word(game, object) + 0x210u + index * 0x90u;
            const u32 entry = base + 8u;
            gt_libc_memset(game, entry, 0u, 0x80u);
            put16(game, base + 8u, 0xFFFFFFFFu);
            put(game, entry + 0x84u, 0u);
            put8(game, entry + 0x88u, 0u);
            put8(game, entry + 0x89u, 0u);
            put(game, entry + 0x80u, 0u);
        }
        if (func_088E511C(game, object) != 0u || notify == 0u) return;
    }
    const u32 state = word(game, object);
    const u32 table = word(game, state);
    call_address(game, word(game, table + 0x14u), {state});
}

// When 0x088E511C(object) answers non-zero: runs 0x088E6548(object) and ends in virtual +0x6C of the state *object. a0 = object,
// a2 and a3 are passed on to that virtual.
GT_FUNCTION(0x088E6648u, func_088E6648, Void, (Game &game, u32 object, u32 a1, u32 third, u32 fourth)) {
    {
        Frame frame(game, 0x10u);
        if (func_088E511C(game, object) == 0u) return;
        func_088E6548(game, object);
    }
    const u32 state = word(game, object);
    const u32 table = word(game, state);
    call_address(game, word(game, table + 0x6Cu), {state, a1, third, fourth});
}

// Under the lock at +0xEC of the state *object, asks its virtual +0x50 for item number field_548, then passes the item's word +0x38 and
// a1 to 0x08B09B5C. a0 = object, a1 = value. Returns 1 when that answers non-zero, 0 otherwise or with no item.
GT_FUNCTION(0x088E7004u, func_088E7004, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 state = word(game, object);
    const s32 number = s32_at(game, state + 0x548u);
    if (number < 0) {
        return 0u;
    }
    gt_libc_page_heap_heap_lock(game, state + 0xECu);
    const u32 current = word(game, object);
    const u32 item = call_virtual(game, current, 0x50u, {current, static_cast<u32>(number)}).v0;
    if (item == 0u) {
        gt_libc_page_heap_heap_unlock(game, word(game, object) + 0xECu);
        return 0u;
    }
    const u32 locked = word(game, object);
    const u32 field_38 = word(game, item + 0x38u);
    gt_libc_page_heap_heap_unlock(game, locked + 0xECu);
    const u32 target = func_08B0979C(game);
    return func_08B09B5C(game, target, field_38, value) != 0u ? 1u : 0u;
}

// Returns word +0x7C of what 0x088DF13C finds for (object->field_8, object->field_4), or 0 when field_8 is null. a0 = object.
GT_FUNCTION(0x088E7228u, func_088E7228, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, object + 8u);
    if (owner == 0u) {
        return 0u;
    }
    const u32 found = func_088DF13C(game, owner, word(game, object + 4u));
    return word(game, found + 0x7Cu);
}

// Returns 0x088DD0E4(object->field_8, object->field_4), or 0 when field_8 is null. a0 = object.
GT_FUNCTION(0x088E750Cu, func_088E750C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, object + 8u);
    if (owner == 0u) {
        return 0u;
    }
    return func_088DD0E4(game, owner, word(game, object + 4u));
}

// Sets up through virtual +0x30 and +0x44 of the handle at +0x148 of the state *object, then runs virtuals +0x1C and +0x10 of what
// 0x088F8D58 returns. a0 = object, a1-a3 = values passed on, f12 = a speed (scaled by 1/3.6).
GT_FUNCTION(0x088E7894u, func_088E7894, Void, (Game &game, u32 object, u32 first, u32 second, u32 third, float speed)) {
    u32 made = 0u;
    {
        Frame frame(game, 0x30u);
        const u32 state = word(game, object);
        const u32 field_14C = word(game, state + 0x14Cu);
        const u32 handle = word(game, state + 0x148u);  // read before 0x088F8D58 runs
        made = func_088F8D58(game, field_14C, first);
        const u32 setup = word(game, word(game, handle) + 0x30u);  // read before 0x088DAF88 runs
        const u32 patch = func_088DAF88(game, word(game, object));
        call_address(game, setup, {handle, first, second, third, 0u, 0u, made, patch});
        const u32 handle_table = word(game, handle);
        low_word_before(game, handle_table);
        call_address(game, word(game, handle_table + 0x44u), {handle, first}, {speed * float_of(0x3E8E38E4u)});
        const u32 made_table = word(game, made);
        call_pointer(game, word(game, made_table + 0x1Cu), {made, 1u, made_table});
    }
    call_address(game, word(game, word(game, made) + 0x10u), {made, 0u});
}

// Waits while the byte +0x11 of the object is set, resets all its fields and runs 0x088D1A90 on +0x30; a previous non-null field_C
// then gets its virtual +0xD0 as a tail call. a0 = object.
GT_FUNCTION(0x088E8184u, func_088E8184, Void, (Game &game, u32 object)) {
    u32 holder = 0u;
    {
        Frame frame(game, 0x10u);
        u32 busy = u8_at(game, object + 0x11u);
        holder = word(game, object + 0xCu);
        while (busy != 0u) {
            func_08B2E2B8(game, 0x3E8u);
            busy = u8_at(game, object + 0x11u);
        }
        put(game, object + 0x2D8u, 0xFFFFFFFFu);
        put(game, object + 8u, 9u);
        put(game, object + 0x2DCu, 0xFFFFFFFFu);
        put(game, object + 0x2C4u, 3u);
        put(game, object + 0x2BCu, 0xFFFFFFFFu);
        put8(game, object + 0x2A0u, 0xFFu);
        put8(game, object + 0x17u, 1u);
        put(game, object, 0xFFFFFFFFu);
        put(game, object + 0x2E0u, 0u);
        put8(game, object + 0x13u, 0u);
        put8(game, object + 0x14u, 0u);
        put8(game, object + 0x15u, 1u);
        put(game, object + 0x1FCu, 0xFFFFFFFFu);
        put(game, object + 0xCu, 0u);
        put(game, object + 4u, 3u);
        put8(game, object + 0x10u, 0u);
        put8(game, object + 0x12u, 0u);
        put(game, object + 0x1Cu, 0u);
        put8(game, object + 0x19u, 0u);
        put(game, object + 0x2E4u, 0u);
        put(game, object + 0x24u, 0u);
        put(game, object + 0x28u, 0u);
        put16(game, object + 0x20u, 0xFFFFFFFFu);
        put(game, object + 0x2Cu, 0u);
        put8(game, object + 0x2B7u, 0u);
        put(game, object + 0x2B8u, 0xFFFFFFFFu);
        put(game, object + 0x2C0u, 0u);
        put8(game, object + 0x2A1u, 0u);
        put8(game, object + 0x2A2u, 0u);
        put8(game, object + 0x16u, 0u);
        for (u32 index = 0u; index < 3u; ++index) put(game, object + 0x2A4u + index * 4u, 0u);
        func_088D1A90(game, object + 0x30u);
    }
    if (holder == 0u) return;
    const u32 handler = word(game, word(game, holder) + 0xD0u);
    call_address(game, handler, {holder});
}

// Constructor of the object that 0x088E8184 resets: sets every field and creates the 0x3C-byte block kept at +0x2B0. a0 = object.
// Returns -1.
GT_FUNCTION(0x088E90F0u, func_088E90F0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object + 8u, 9u);
    put(game, object, 0xFFFFFFFFu);
    put(game, object + 4u, 3u);
    put(game, object + 0xCu, 0u);
    put8(game, object + 0x10u, 0u);
    put8(game, object + 0x11u, 0u);
    put8(game, object + 0x12u, 0u);
    put8(game, object + 0x13u, 0u);
    put8(game, object + 0x14u, 0u);
    put8(game, object + 0x15u, 1u);
    put8(game, object + 0x16u, 0u);
    put8(game, object + 0x17u, 1u);
    put8(game, object + 0x18u, 0u);
    put8(game, object + 0x19u, 0u);
    put(game, object + 0x1Cu, 0u);
    put16(game, object + 0x20u, 0xFFFFFFFFu);
    put8(game, object + 0x22u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x2Cu, 0u);
    put(game, object + 0x1FCu, 0xFFFFFFFFu);
    func_088D0578(game, object + 0x200u);
    put8(game, object + 0x2A0u, 0xFFu);
    put8(game, object + 0x2A1u, 0u);
    put8(game, object + 0x2A2u, 0u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x3Cu));
    func_08B28D34(game, block);
    put(game, block + 0x2Cu, 0u);
    put8(game, block + 0x30u, 0u);
    put(game, block + 0x34u, 0u);
    put(game, block + 0x38u, 0u);
    put(game, object + 0x2D0u, 0u);
    put(game, object + 0x2D4u, 0u);
    put8(game, object + 0x2B4u, 1u);
    put(game, object + 0x2B0u, block);
    put(game, object + 0x2BCu, 0xFFFFFFFFu);
    put(game, object + 0x2C8u, 3u);
    put(game, object + 0x2D8u, 0xFFFFFFFFu);
    put(game, object + 0x2DCu, 0xFFFFFFFFu);
    put8(game, object + 0x2B5u, 0u);
    put8(game, object + 0x2B6u, 0u);
    put8(game, object + 0x2B7u, 0u);
    put(game, object + 0x2B8u, 0xFFFFFFFFu);
    put(game, object + 0x2C0u, 0u);
    put(game, object + 0x2C4u, 3u);
    put(game, object + 0x2E0u, 0u);
    put(game, object + 0x2E4u, 0u);
    put(game, object + 0x2E8u, 0x08CC3778u);
    put(game, object + 0x2F4u, 0u);
    put(game, object + 0x2ECu, 0u);
    put(game, object + 0x2F0u, 0u);
    for (u32 index = 0u; index < 3u; ++index) put(game, object + 0x2A4u + index * 4u, 0u);
}

} // namespace gt::game
