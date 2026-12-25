// Structured rewrites of functions from 08A6CB30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6CB30 {

using namespace gt::game::structured;

namespace {

// Calls the null-object error 0x08A5BB7C with `message` when `object` is null; the caller goes on either way.
static void require_object_r512(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// Assigns the temporary holder to `out` (unless they are the same one) and then destroys the temporary.
static void move_holder_r512(Runtime &rt, AllegrexContext &ctx, u32 out, u32 temporary) {
    const u32 value = word(rt, temporary);
    if (out != temporary) call(rt, ctx, 0x08A5BAD8u, {out, value});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

} // namespace

// Builds a value into the holder `out` from virtual +0x3C of an object. Mode 0 uses the object in `source`; mode 1 first
// runs 0x08A6C228 on what 0x08A6C410 returns and the value of the object in `operand`. Other modes do nothing.
void func_08A6CB30(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 operand = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object = word(rt, source);
        require_object_r512(rt, ctx, object, 0x08CB06B8u);
        const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
        const u32 temporary = frame.at(8u);
        call(rt, ctx, 0x08A85B1Cu, {temporary, value});
        move_holder_r512(rt, ctx, out, temporary);
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 base_holder = frame.at(0u);
    call(rt, ctx, 0x08A6C410u, {base_holder});
    const u32 base = word(rt, base_holder);
    if (base == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0754u});
    const u32 object = word(rt, operand);
    require_object_r512(rt, ctx, object, 0x08CB06B8u);
    const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 temporary = frame.at(4u);
    const u32 combined = call(rt, ctx, 0x08A6C228u, {base, value});
    call(rt, ctx, 0x08A85B1Cu, {temporary, combined});
    move_holder_r512(rt, ctx, out, temporary);
    call(rt, ctx, 0x08A5B9ECu, {base_holder});
}

// Text substring into the holder `out`. Mode 0 copies the whole text of the object in `source`; mode 1 drops as many
// characters as virtual +0x3C of the object in `skip_source` says (empty text if that is all of them). Else returns 1.
void func_08A797A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 skip_source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 0u) {
        u32 object = word(rt, source);
        require_object_r512(rt, ctx, object, 0x08CB0E38u);
        const u32 characters = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        object = word(rt, source);
        require_object_r512(rt, ctx, object, 0x08CB0E38u);
        const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});
        const u32 temporary = frame.at(8u);
        call(rt, ctx, 0x08A950D0u, {temporary, characters, length, 0x10u});
        move_holder_r512(rt, ctx, out, temporary);
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    u32 object = word(rt, skip_source);
    require_object_r512(rt, ctx, object, 0x08CB0E38u);
    const u32 skip = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = word(rt, source);
    require_object_r512(rt, ctx, object, 0x08CB0E38u);
    if (skip < call_virtual(rt, ctx, object, 0xD8u, {object})) {
        object = word(rt, source);
        require_object_r512(rt, ctx, object, 0x08CB0E38u);
        const u32 characters = call_virtual(rt, ctx, object, 0xDCu, {object, skip});
        object = word(rt, source);
        require_object_r512(rt, ctx, object, 0x08CB0E38u);
        const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});
        const u32 temporary = frame.at(4u);
        call(rt, ctx, 0x08A950D0u, {temporary, characters, length - skip, 0x10u});
        move_holder_r512(rt, ctx, out, temporary);
    } else {
        const u32 temporary = frame.at(0u);
        give(ctx, 0u);  // the failed `skip < length` test
        call(rt, ctx, 0x08A94CE8u, {temporary});
        move_holder_r512(rt, ctx, out, temporary);
    }
}

// Into the holder `out`: the word at self+0x14 plus virtual +0x3C of the object in `operand`.
void func_08A85D78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 operand = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, operand);
    const u32 own = word(rt, self + 0x14u);
    require_object_r512(rt, ctx, object, 0x08CB181Cu);
    const u32 other = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A85B1Cu, {temporary, own + other});
    move_holder_r512(rt, ctx, out, temporary);
}

// Into the holder `out`: 0x08B712B0 applied to the 64-bit value at self+0x18 and the one virtual +0x58 of the object in
// `operand` returns, wrapped by 0x08A8B098.
void func_08A8B2C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 operand = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, operand);
    const u32 own_low = word(rt, self + 0x18u);
    const u32 own_high = word(rt, self + 0x1Cu);
    require_object_r512(rt, ctx, object, 0x08CB1BE8u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x58u);
    give(ctx, table);
    const auto other = call_full(rt, ctx, method, {object, method});
    const auto outcome = call_full(rt, ctx, 0x08B712B0u, {own_low, own_high, other.v0, other.v1});
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A8B098u, {temporary, 0u, outcome.v0, outcome.v1});
    move_holder_r512(rt, ctx, out, temporary);
}

} // namespace st_08A6CB30
} // namespace gt::game

GT_DECOMP(0x08A6CB30u, gt::game::st_08A6CB30::func_08A6CB30, gt::ReturnKind::Void);
GT_DECOMP(0x08A797A0u, gt::game::st_08A6CB30::func_08A797A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A85D78u, gt::game::st_08A6CB30::func_08A85D78, gt::ReturnKind::Void);
GT_DECOMP(0x08A8B2C8u, gt::game::st_08A6CB30::func_08A8B2C8, gt::ReturnKind::Word);
