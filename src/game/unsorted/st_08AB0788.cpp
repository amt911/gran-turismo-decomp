// Structured rewrites of functions from 08AB0788 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB0788 {

using namespace gt::game::structured;

namespace {

// The guest stack pointer, for the temporary buffer 0x08AC972C places below its frame.
static u32 stack_pointer_r296(Runtime &rt, AllegrexContext &ctx) { return ctx.gpr[29]; }
static void set_stack_pointer_r296(Runtime &rt, AllegrexContext &ctx, u32 value) { ctx.gpr[29] = value; }

} // namespace

// Sets the holder `target` (a1) to an integer object holding the value that 0x08B67720 gives for the float of the
// unsigned halfword at holder+0x14 and the signed virtual +0x48 of the object at *other (null fails through
// 0x08A5BB7C with 0x08CB3A78). Returns the holder's last v0 (the release count).
void func_08AB0788(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0u);
    const float number = static_cast<float>(u16_at(rt, holder + 0x14u));
    const u32 object = word(rt, other);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3A78u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x48u);
    give_pair(ctx, method, table);
    const u32 scaled = call_pointer(rt, ctx, method, {object});
    const float answer = call_float(rt, ctx, 0x08B67720u, {}, {number, static_cast<float>(signed_of(scaled))});
    call(rt, ctx, guest::new_integer_object, {slot, static_cast<u32>(gt::trunc_word(answer))});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Initialiser for the object at `object`: formats 0x08CB3DA8 into a text, passes it to the object's virtual +0x108,
// releases the text, stores a fresh handle at +0x38 and registers the six callbacks.
void func_08AB4248(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3DA8u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, text});
    const u32 header = word(rt, text) - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 header_hold = header;
        if (signed_of(call(rt, ctx, 0x08B60804u, {word(rt, text) - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header_hold, frame.at(0u)});
        }
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08AB4910u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08AB45B4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB3DB0u, 0x08AB44C0u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F34u, 0x08AB44C0u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB3DB8u, 0x08AB43B4u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB3DC0u, 0x08AB4000u, 0u});
}

// object: if object and *object are set, calls the virtual slot +0x1C of *object with it and returns its answer;
// returns 0 when null. The frame stays open during the call and closes before the return.
void func_08ABBB20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, object);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, inner);
    const u32 target = word(rt, table + 0x1Cu);
    give(ctx, target);
    call_pointer(rt, ctx, target, {inner});
}

} // namespace st_08AB0788
} // namespace gt::game

GT_DECOMP(0x08AB0788u, gt::game::st_08AB0788::func_08AB0788, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4248u, gt::game::st_08AB0788::func_08AB4248, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBB20u, gt::game::st_08AB0788::func_08ABBB20, gt::ReturnKind::Word);
