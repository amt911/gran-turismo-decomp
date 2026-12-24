// Structured rewrites of functions from 088527A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088527A0 {

using namespace gt::game::structured;

// Byte accessor for the field at object + 0x131: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
void func_088527A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
        const u32 container = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, guest::holder_destroy, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {container});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put8(rt, object + 0x131u, value);
        give(ctx, value);
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = u8_at(rt, object + 0x131u);
    const u32 buffer = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {buffer, value});
    const u32 temporary = word(rt, buffer);
    if (text != buffer) call(rt, ctx, guest::holder_reset, {text, temporary});
    call(rt, ctx, guest::holder_destroy, {buffer});
}

// Byte accessor for the field at object + 0x132: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
void func_088528A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
        const u32 container = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, guest::holder_destroy, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {container});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put8(rt, object + 0x132u, value);
        give(ctx, value);
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = u8_at(rt, object + 0x132u);
    const u32 buffer = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {buffer, value});
    const u32 temporary = word(rt, buffer);
    if (text != buffer) call(rt, ctx, guest::holder_reset, {text, temporary});
    call(rt, ctx, guest::holder_destroy, {buffer});
}

// Byte accessor for the field at object + 0x126: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte from the virtual accessor (+0x3C) when writing, else reads it into a new integer object.
void func_088529A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
        const u32 container = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, guest::holder_destroy, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {container});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        const u32 value = call_virtual(rt, ctx, subject, 0x3Cu, {subject});
        put8(rt, object + 0x126u, value);
        give(ctx, value);
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 container = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, guest::holder_destroy, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {container});
    const u32 value = u8_at(rt, object + 0x126u);
    const u32 buffer = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {buffer, value});
    const u32 temporary = word(rt, buffer);
    if (text != buffer) call(rt, ctx, guest::holder_reset, {text, temporary});
    call(rt, ctx, guest::holder_destroy, {buffer});
}

} // namespace st_088527A0
} // namespace gt::game

GT_DECOMP(0x088527A0u, gt::game::st_088527A0::func_088527A0, gt::ReturnKind::Word);
GT_DECOMP(0x088528A4u, gt::game::st_088527A0::func_088528A4, gt::ReturnKind::Word);
GT_DECOMP(0x088529A8u, gt::game::st_088527A0::func_088529A8, gt::ReturnKind::Word);
