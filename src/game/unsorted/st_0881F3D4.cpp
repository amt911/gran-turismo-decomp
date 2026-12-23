// Structured rewrites of functions from 0881F3D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F3D4 {

using namespace gt::game::structured;

namespace {

// The shared body of 0x0881F3D4 / 0x0881F4D0: with a positive count, stores what argument 0 returns from its virtual slot
// 0x3C in the record's field; otherwise builds an integer object from that field into result.
static void member_accessor_r500(Runtime &rt, AllegrexContext &ctx, u32 field) {
    const u32 result = argument(ctx, 0);
    const u32 self = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(count > 0 ? 8u : 4u);
    call(rt, ctx, 0x0881BD98u, {holder, self});
    const u32 owner = word(rt, holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 record = call(rt, ctx, 0x0881B068u, {owner});
    call(rt, ctx, guest::holder_destroy, {holder});
    if (count > 0) {
        const u32 object = word(rt, arguments);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
        put(rt, record + field, value);
        return;
    }
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, record + field)});
    const u32 made = word(rt, frame.at(0u));
    if (result != frame.at(0u)) call(rt, ctx, guest::holder_reset, {result, made});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Drops one reference to a string whose characters are at `text`; the empty string is never counted.
static void release_text_r500(Runtime &rt, AllegrexContext &ctx, u32 text, u32 tag) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, tag});
}

} // namespace

// Accessor of the record field at +0x28: with count (a2) > 0 sets it from the first argument (a3), else returns it in *a0.
void func_0881F3D4(Runtime &rt, AllegrexContext &ctx) {
    member_accessor_r500(rt, ctx, 0x28u);
}

// Accessor of the record field at +0x2C: with count (a2) > 0 sets it from the first argument (a3), else returns it in *a0.
void func_0881F4D0(Runtime &rt, AllegrexContext &ctx) {
    member_accessor_r500(rt, ctx, 0x2Cu);
}

// (result, key, count, arguments): with at least 3 arguments, passes their values and the owner found by key to
// 0x0885C250 and stores its answer in *result as a new bool object.
void func_0882736C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 3) return;

    const u32 record_holder = frame.at(8u);
    call(rt, ctx, 0x088248E4u, {record_holder, key});
    const u32 record = word(rt, record_holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B4Cu});
    const u32 owner = word(rt, record + 0x14u);
    call(rt, ctx, guest::holder_destroy, {record_holder});

    const u32 first_object = word(rt, arguments);
    if (first_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 first = call_virtual(rt, ctx, first_object, 0x3Cu, {first_object});

    const u32 second_object = word(rt, arguments + 4u);
    if (second_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 second = call_virtual(rt, ctx, second_object, 0x3Cu, {second_object});

    const u32 third_holder = frame.at(4u);
    call(rt, ctx, 0x0884D660u, {third_holder, arguments + 8u});
    const u32 third_object = word(rt, third_holder);
    if (third_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A194u});
    const u32 third = call(rt, ctx, 0x0884D3D8u, {third_object});
    call(rt, ctx, guest::holder_destroy, {third_holder});

    const u32 answer = call(rt, ctx, 0x0885C250u, {owner, first, second, third});
    const u32 made = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {made, answer});
    const u32 made_object = word(rt, made);
    if (result != made) call(rt, ctx, guest::holder_reset, {result, made_object});
    call(rt, ctx, guest::holder_destroy, {made});
}

// (result, key, count, arguments): with at least 3 arguments, looks the first one up with 0x0885C2C0; unless that gives
// -1, calls 0x0885C1D0 with it and the other two. *result becomes a bool object: the lookup succeeded.
void func_08827B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 3) return;

    const u32 record_holder = frame.at(8u);
    call(rt, ctx, 0x088248E4u, {record_holder, key});
    const u32 record = word(rt, record_holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B4Cu});
    const u32 owner = word(rt, record + 0x14u);
    call(rt, ctx, guest::holder_destroy, {record_holder});

    const u32 first_object = word(rt, arguments);
    if (first_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 first = call_virtual(rt, ctx, first_object, 0x3Cu, {first_object});
    const u32 found = call(rt, ctx, 0x0885C2C0u, {owner, first});
    give(ctx, 0xFFFFFFFFu);  // the "not found" value it is compared with

    if (found != 0xFFFFFFFFu) {
        const u32 second_object = word(rt, arguments + 4u);
        if (second_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
        const u32 second = call_virtual(rt, ctx, second_object, 0x3Cu, {second_object});

        const u32 third_holder = frame.at(4u);
        call(rt, ctx, 0x0884D660u, {third_holder, arguments + 8u});
        const u32 third_object = word(rt, third_holder);
        if (third_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A194u});
        const u32 third = call(rt, ctx, 0x0884D3D8u, {third_object});
        call(rt, ctx, guest::holder_destroy, {third_holder});
        call(rt, ctx, 0x0885C1D0u, {owner, found, second, third});
    }

    const u32 made = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {made, found != 0xFFFFFFFFu ? 1u : 0u});
    const u32 made_object = word(rt, made);
    if (result != made) call(rt, ctx, guest::holder_reset, {result, made_object});
    call(rt, ctx, guest::holder_destroy, {made});
}

} // namespace st_0881F3D4
} // namespace gt::game

GT_DECOMP(0x0881F3D4u, gt::game::st_0881F3D4::func_0881F3D4, gt::ReturnKind::Word);
GT_DECOMP(0x0881F4D0u, gt::game::st_0881F3D4::func_0881F4D0, gt::ReturnKind::Word);
GT_DECOMP(0x0882736Cu, gt::game::st_0881F3D4::func_0882736C, gt::ReturnKind::Word);
GT_DECOMP(0x08827B98u, gt::game::st_0881F3D4::func_08827B98, gt::ReturnKind::Word);
