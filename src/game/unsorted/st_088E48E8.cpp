// Structured rewrites of functions from 088E48E8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Returns the 64-bit value at +0x208 of the state *object, or 0 while its word +0x200 is zero. a0 = object.
void func_088E48E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = word(rt, argument(ctx, 0));
    u32 low = 0u, high = 0u;
    if (word(rt, state + 0x200u) != 0u) {
        low = word(rt, state + 0x208u);
        high = word(rt, state + 0x20Cu);
    }
    give_pair(ctx, low, high);
}

// Calls 0x08B0979C and hands what it returns, with the second argument, to 0x08B0A3A4. a1 = value. Returns 1.
void func_088E49EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 target = call(rt, ctx, 0x08B0979Cu);
    call(rt, ctx, 0x08B0A3A4u, {target, value});
    give(ctx, 1u);
}

// Tells whether word +0x548 of the state *object is set (not -1) and equal to word +0x54C. a0 = object.
void func_088E50F4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, field_548_confirmed_325(rt, word(rt, argument(ctx, 0))) ? 1u : 0u);
}

// Tells whether word +0x548 of the state *object is set (not -1) and equal to word +0x54C. a0 = object.
void func_088E511C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, field_548_confirmed_325(rt, word(rt, argument(ctx, 0))) ? 1u : 0u);
}

// Clears the records at +0x128 and +0x178 and the four 0x90-byte entries at +0x210 of the state *object. a0 = object, a1 (low byte):
// when set and 0x088E511C(object) answers 0, ends in the state's virtual +0x14.
void func_088E5C88(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 notify = argument(ctx, 1) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 first_state = word(rt, object);
        const u32 first_record = first_state + 0x128u;
        put(rt, first_record + 8u, 0u);
        put(rt, first_record + 0xCu, 0u);
        put16(rt, first_record + 2u, 0u);
        put(rt, first_record + 4u, 0u);
        put16(rt, first_record, 0xFFFFFFFFu);
        const u32 second_record = word(rt, object) + 0x178u;
        put16(rt, second_record, 0xFFFFFFFFu);
        put(rt, second_record + 8u, 0u);
        put(rt, second_record + 0xCu, 0u);
        put16(rt, second_record + 2u, 0u);
        put(rt, second_record + 4u, 0u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 base = word(rt, object) + 0x210u + index * 0x90u;
            const u32 entry = base + 8u;
            call(rt, ctx, guest::memset, {entry, 0u, 0x80u});
            put16(rt, base + 8u, 0xFFFFFFFFu);
            put(rt, entry + 0x84u, 0u);
            put8(rt, entry + 0x88u, 0u);
            put8(rt, entry + 0x89u, 0u);
            put(rt, entry + 0x80u, 0u);
        }
        if (call(rt, ctx, 0x088E511Cu, {object}) != 0u || notify == 0u) return;
    }
    const u32 state = word(rt, object);
    const u32 table = word(rt, state);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x14u), {state});
}

// When 0x088E511C(object) answers non-zero: runs 0x088E6548(object) and ends in virtual +0x6C of the state *object. a0 = object,
// a2 and a3 are passed on to that virtual.
void func_088E6648(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x088E511Cu, {object}) == 0u) return;
        call(rt, ctx, 0x088E6548u, {object});
    }
    const u32 state = word(rt, object);
    const u32 table = word(rt, state);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x6Cu), {state, argument(ctx, 1), third, fourth});
}

// Under the lock at +0xEC of the state *object, asks its virtual +0x50 for item number field_548, then passes the item's word +0x38 and
// a1 to 0x08B09B5C. a0 = object, a1 = value. Returns 1 when that answers non-zero, 0 otherwise or with no item.
void func_088E7004(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, object);
    const s32 number = s32_at(rt, state + 0x548u);
    if (number < 0) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::heap_lock, {state + 0xECu});
    const u32 current = word(rt, object);
    const u32 item = call_virtual(rt, ctx, current, 0x50u, {current, static_cast<u32>(number)});
    if (item == 0u) {
        call(rt, ctx, guest::heap_unlock, {word(rt, object) + 0xECu});
        give(ctx, 0u);
        return;
    }
    const u32 locked = word(rt, object);
    const u32 field_38 = word(rt, item + 0x38u);
    call(rt, ctx, guest::heap_unlock, {locked + 0xECu});
    const u32 target = call(rt, ctx, 0x08B0979Cu);
    give(ctx, call(rt, ctx, 0x08B09B5Cu, {target, field_38, value}) != 0u ? 1u : 0u);
}

// Returns word +0x7C of what 0x088DF13C finds for (object->field_8, object->field_4), or 0 when field_8 is null. a0 = object.
void func_088E7228(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, object + 8u);
    if (owner == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 found = call(rt, ctx, 0x088DF13Cu, {owner, word(rt, object + 4u)});
    give(ctx, word(rt, found + 0x7Cu));
}

// Returns 0x088DD0E4(object->field_8, object->field_4), or 0 when field_8 is null. a0 = object.
void func_088E750C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, object + 8u);
    if (owner == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x088DD0E4u, {owner, word(rt, object + 4u)});
}

// Sets up through virtual +0x30 and +0x44 of the handle at +0x148 of the state *object, then runs virtuals +0x1C and +0x10 of what
// 0x088F8D58 returns. a0 = object, a1-a3 = values passed on, f12 = a speed (scaled by 1/3.6).
void func_088E7894(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const float speed = float_argument(ctx, 0);
    u32 made = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 state = word(rt, object);
        const u32 field_14C = word(rt, state + 0x14Cu);
        const u32 handle = word(rt, state + 0x148u);  // read before 0x088F8D58 runs
        made = call(rt, ctx, 0x088F8D58u, {field_14C});
        const u32 setup = word(rt, word(rt, handle) + 0x30u);  // read before 0x088DAF88 runs
        const u32 patch = call(rt, ctx, 0x088DAF88u, {word(rt, object)});
        call(rt, ctx, setup, {handle, first, second, third, 0u, 0u, made, patch});
        const u32 handle_table = word(rt, handle);
        give(ctx, handle_table);
        call(rt, ctx, word(rt, handle_table + 0x44u), {handle, first}, {speed * float_of(0x3E8E38E4u)});
        const u32 made_table = word(rt, made);
        call_pointer(rt, ctx, word(rt, made_table + 0x1Cu), {made, 1u, made_table});
    }
    tail_call(ctx, word(rt, word(rt, made) + 0x10u), {made, 0u});
}

// Waits while the byte +0x11 of the object is set, resets all its fields and runs 0x088D1A90 on +0x30; a previous non-null field_C
// then gets its virtual +0xD0 as a tail call. a0 = object.
void func_088E8184(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 holder = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 busy = u8_at(rt, object + 0x11u);
        holder = word(rt, object + 0xCu);
        while (busy != 0u) {
            call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
            busy = u8_at(rt, object + 0x11u);
        }
        put(rt, object + 0x2D8u, 0xFFFFFFFFu);
        put(rt, object + 8u, 9u);
        put(rt, object + 0x2DCu, 0xFFFFFFFFu);
        put(rt, object + 0x2C4u, 3u);
        put(rt, object + 0x2BCu, 0xFFFFFFFFu);
        put8(rt, object + 0x2A0u, 0xFFu);
        put8(rt, object + 0x17u, 1u);
        put(rt, object, 0xFFFFFFFFu);
        put(rt, object + 0x2E0u, 0u);
        put8(rt, object + 0x13u, 0u);
        put8(rt, object + 0x14u, 0u);
        put8(rt, object + 0x15u, 1u);
        put(rt, object + 0x1FCu, 0xFFFFFFFFu);
        put(rt, object + 0xCu, 0u);
        put(rt, object + 4u, 3u);
        put8(rt, object + 0x10u, 0u);
        put8(rt, object + 0x12u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put8(rt, object + 0x19u, 0u);
        put(rt, object + 0x2E4u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put16(rt, object + 0x20u, 0xFFFFFFFFu);
        put(rt, object + 0x2Cu, 0u);
        put8(rt, object + 0x2B7u, 0u);
        put(rt, object + 0x2B8u, 0xFFFFFFFFu);
        put(rt, object + 0x2C0u, 0u);
        put8(rt, object + 0x2A1u, 0u);
        put8(rt, object + 0x2A2u, 0u);
        put8(rt, object + 0x16u, 0u);
        for (u32 index = 0u; index < 3u; ++index) put(rt, object + 0x2A4u + index * 4u, 0u);
        give(ctx, 0xFFFFFFFFu);
        call(rt, ctx, 0x088D1A90u, {object + 0x30u, 1u, 3u, 3u, 3u});
    }
    if (holder == 0u) return;
    const u32 handler = word(rt, word(rt, holder) + 0xD0u);
    give(ctx, handler);
    tail_call(ctx, handler, {holder});
}

// Constructor of the object that 0x088E8184 resets: sets every field and creates the 0x3C-byte block kept at +0x2B0. a0 = object.
// Returns -1.
void func_088E90F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object + 8u, 9u);
    put(rt, object, 0xFFFFFFFFu);
    put(rt, object + 4u, 3u);
    put(rt, object + 0xCu, 0u);
    put8(rt, object + 0x10u, 0u);
    put8(rt, object + 0x11u, 0u);
    put8(rt, object + 0x12u, 0u);
    put8(rt, object + 0x13u, 0u);
    put8(rt, object + 0x14u, 0u);
    put8(rt, object + 0x15u, 1u);
    put8(rt, object + 0x16u, 0u);
    put8(rt, object + 0x17u, 1u);
    put8(rt, object + 0x18u, 0u);
    put8(rt, object + 0x19u, 0u);
    put(rt, object + 0x1Cu, 0u);
    put16(rt, object + 0x20u, 0xFFFFFFFFu);
    put8(rt, object + 0x22u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x1FCu, 0xFFFFFFFFu);
    give(ctx, 9u);
    call(rt, ctx, 0x088D0578u, {object + 0x200u});
    put8(rt, object + 0x2A0u, 0xFFu);
    put8(rt, object + 0x2A1u, 0u);
    put8(rt, object + 0x2A2u, 0u);
    give(ctx, 0xFFFFFFFFu);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x3Cu});
    call(rt, ctx, 0x08B28D34u, {block});
    put(rt, block + 0x2Cu, 0u);
    put8(rt, block + 0x30u, 0u);
    put(rt, block + 0x34u, 0u);
    put(rt, block + 0x38u, 0u);
    put(rt, object + 0x2D0u, 0u);
    put(rt, object + 0x2D4u, 0u);
    put8(rt, object + 0x2B4u, 1u);
    put(rt, object + 0x2B0u, block);
    put(rt, object + 0x2BCu, 0xFFFFFFFFu);
    put(rt, object + 0x2C8u, 3u);
    put(rt, object + 0x2D8u, 0xFFFFFFFFu);
    put(rt, object + 0x2DCu, 0xFFFFFFFFu);
    put8(rt, object + 0x2B5u, 0u);
    put8(rt, object + 0x2B6u, 0u);
    put8(rt, object + 0x2B7u, 0u);
    put(rt, object + 0x2B8u, 0xFFFFFFFFu);
    put(rt, object + 0x2C0u, 0u);
    put(rt, object + 0x2C4u, 3u);
    put(rt, object + 0x2E0u, 0u);
    put(rt, object + 0x2E4u, 0u);
    put(rt, object + 0x2E8u, 0x08CC3778u);
    put(rt, object + 0x2F4u, 0u);
    put(rt, object + 0x2ECu, 0u);
    put(rt, object + 0x2F0u, 0u);
    for (u32 index = 0u; index < 3u; ++index) put(rt, object + 0x2A4u + index * 4u, 0u);
    give(ctx, 0xFFFFFFFFu);
}

} // namespace st_088E48E8
} // namespace gt::game

GT_DECOMP(0x088E48E8u, gt::game::st_088E48E8::func_088E48E8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x088E49ECu, gt::game::st_088E48E8::func_088E49EC, gt::ReturnKind::Word);
GT_DECOMP(0x088E50F4u, gt::game::st_088E48E8::func_088E50F4, gt::ReturnKind::Word);
GT_DECOMP(0x088E511Cu, gt::game::st_088E48E8::func_088E511C, gt::ReturnKind::Word);
GT_DECOMP(0x088E5C88u, gt::game::st_088E48E8::func_088E5C88, gt::ReturnKind::Word);
GT_DECOMP(0x088E6648u, gt::game::st_088E48E8::func_088E6648, gt::ReturnKind::Word);
GT_DECOMP(0x088E7004u, gt::game::st_088E48E8::func_088E7004, gt::ReturnKind::Word);
GT_DECOMP(0x088E7228u, gt::game::st_088E48E8::func_088E7228, gt::ReturnKind::Word);
GT_DECOMP(0x088E750Cu, gt::game::st_088E48E8::func_088E750C, gt::ReturnKind::Word);
GT_DECOMP(0x088E7894u, gt::game::st_088E48E8::func_088E7894, gt::ReturnKind::Word);
GT_DECOMP(0x088E8184u, gt::game::st_088E48E8::func_088E8184, gt::ReturnKind::Word);
GT_DECOMP(0x088E90F0u, gt::game::st_088E48E8::func_088E90F0, gt::ReturnKind::Word);
