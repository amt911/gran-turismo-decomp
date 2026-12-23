// Structured rewrites of functions from 0881C3E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881C3E8 {

using namespace gt::game::structured;

namespace {

// Hands the shared holder built on the stack to `out` (unless it already is `out`) and destroys the temporary.
static void hand_over_holder_004(Runtime &rt, AllegrexContext &ctx, u32 out, u32 holder) {
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Constructor of an object with a 0x448-byte record at +0x14 and, at +0x18, the table entry built once behind a guard byte.
static void construct_record_owner_004(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 parameter = argument(ctx, 1);
    constexpr u32 vtable = 0x08CBE450u;
    constexpr u32 guard = 0x08D75128u;
    constexpr u32 entry = 0x08D75130u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {object, parameter});
    put(rt, object, vtable);
    give(ctx, vtable);
    const u32 record = call(rt, ctx, 0x08B62344u, {0x448u});
    put(rt, record + 0x30u, 0u);
    u32 slot = record + 0x354u;
    for (s32 count = 30; count != 0; --count) {
        call(rt, ctx, 0x088A79ACu, {slot, 0u});
        slot += 8u;
    }
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(rt, record + offset, 0u);
    put(rt, object + 0x14u, record);
    bool build = false;
    if (s8_at(rt, guard) == 0) {
        give(ctx, 0u);
        build = call(rt, ctx, 0x08B6441Cu, {guard}) != 0u;
    }
    if (build) {
        put(rt, entry, 0x08CBE560u);
        give(ctx, 0x08CBE560u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);  // the upper half of the guard's address
    }
    put(rt, object + 0x18u, entry);
}

} // namespace

// Constructor of the object in argument 0 (argument 1 goes on to the base): vtable, zeroed 0x448-byte record, shared entry.
void func_0881CAEC(Runtime &rt, AllegrexContext &ctx) {
    construct_record_owner_004(rt, ctx);
}

// Constructor of the object in argument 0 (argument 1 goes on to the base): vtable, zeroed 0x448-byte record, shared entry.
void func_0881CBE8(Runtime &rt, AllegrexContext &ctx) {
    construct_record_owner_004(rt, ctx);
}

// For a positive count (argument 2): looks up a 64-bit id with argument 3 and returns in *argument 0 a boolean object,
// false when the id is -1, else what 0x0881B758 answers for it.
void func_0881CDC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 temporary = frame.at(8u);
    call(rt, ctx, 0x0881BD98u, {temporary});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 owner = call(rt, ctx, 0x0881B068u, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});

    const u32 id = frame.at(0x10u);
    const u32 extra = frame.at(0xCu);
    call(rt, ctx, 0x0881BF5Cu, {owner, count, source, id, extra});
    const u32 low = word(rt, id), high = word(rt, id + 4u);
    give(ctx, 0xFFFFFFFFu);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
        hand_over_holder_004(rt, ctx, out, holder);
        return;
    }
    const u32 found = call(rt, ctx, 0x0881B758u, {owner, 0u, low, high, word(rt, extra)});
    call(rt, ctx, 0x0881AC84u, {owner, 0u, word(rt, id), word(rt, id + 4u), word(rt, extra)});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {holder, found});
    hand_over_holder_004(rt, ctx, out, holder);
}

// For a positive count (argument 2): looks up a 64-bit id with argument 3 and returns in *argument 0 a boolean object,
// false when the id is -1, else what 0x0881B9B4 answers for it.
void func_0881CEF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 temporary = frame.at(8u);
    call(rt, ctx, 0x0881BD98u, {temporary});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 owner = call(rt, ctx, 0x0881B068u, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});

    const u32 id = frame.at(0x10u);
    const u32 extra = frame.at(0xCu);
    call(rt, ctx, 0x0881BF5Cu, {owner, count, source, id, extra});
    const u32 low = word(rt, id), high = word(rt, id + 4u);
    give(ctx, 0xFFFFFFFFu);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
        hand_over_holder_004(rt, ctx, out, holder);
        return;
    }
    const u32 found = call(rt, ctx, 0x0881B9B4u, {owner, 0u, low, high, word(rt, extra)});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {holder, found});
    hand_over_holder_004(rt, ctx, out, holder);
}

// For a positive count (argument 2): selects the 64-bit id looked up with argument 3, keeping it at +0x10 and its extra word
// at +0xC of the owner, and returns in *argument 0 a boolean object: true only when 0x0881A8C0 accepts the id.
void func_0881D004(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 temporary = frame.at(0xCu);
    call(rt, ctx, 0x0881BD98u, {temporary});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 owner = call(rt, ctx, 0x0881B068u, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});

    const u32 id = frame.at(0x18u);
    const u32 extra = frame.at(0x10u);
    call(rt, ctx, 0x0881BF5Cu, {owner, count, source, id, extra});
    const u32 low = word(rt, id), high = word(rt, id + 4u);
    give(ctx, 0xFFFFFFFFu);
    u32 holder;
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        put(rt, owner + 0x10u, 0xFFFFFFFFu);
        put(rt, owner + 0x14u, 0xFFFFFFFFu);
        holder = frame.at(8u);
        const u32 value = word(rt, extra);
        put(rt, owner + 0xCu, value);
        give(ctx, value);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
    } else {
        const u32 verdict = call(rt, ctx, 0x0881A8C0u, {owner, 0u, low, high, word(rt, extra)});
        const u32 new_low = word(rt, id);
        if (signed_of(verdict) > 0) {
            const u32 new_high = word(rt, id + 4u);
            put(rt, owner + 0x10u, new_low);
            put(rt, owner + 0x14u, new_high);
            const u32 value = word(rt, extra);
            put(rt, owner + 0xCu, value);
            give(ctx, new_low);
            call(rt, ctx, 0x0881AC68u, {owner, value, word(rt, id), word(rt, id + 4u), word(rt, extra)});
            holder = frame.at(0u);
            call(rt, ctx, guest::new_bool_object, {holder, 1u});
        } else {
            holder = frame.at(4u);
            give(ctx, new_low);
            call(rt, ctx, guest::new_bool_object, {holder, 0u});
        }
    }
    hand_over_holder_004(rt, ctx, out, holder);
}

} // namespace st_0881C3E8
} // namespace gt::game

GT_DECOMP(0x0881CAECu, gt::game::st_0881C3E8::func_0881CAEC, gt::ReturnKind::Word);
GT_DECOMP(0x0881CBE8u, gt::game::st_0881C3E8::func_0881CBE8, gt::ReturnKind::Word);
GT_DECOMP(0x0881CDC4u, gt::game::st_0881C3E8::func_0881CDC4, gt::ReturnKind::Word);
GT_DECOMP(0x0881CEF4u, gt::game::st_0881C3E8::func_0881CEF4, gt::ReturnKind::Word);
GT_DECOMP(0x0881D004u, gt::game::st_0881C3E8::func_0881D004, gt::ReturnKind::Word);
