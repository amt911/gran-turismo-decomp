// Structured rewrites of functions from 08BB9044 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB9044 {

using namespace gt::game::structured;

namespace {

// The function word of the member pointer {function, adjust} on `receiver`: an odd `adjust` means virtual, and `function`
// is then the offset into the table at receiver+0.
static u32 member_target_r268(Runtime &rt, u32 receiver, u32 adjust, u32 function) {
    if ((adjust & 1u) != 0u) return word(rt, word(rt, receiver) + function);
    return function;
}

// The body of 08BFC1A0 and 08C157C4: two chained member calls from self, a string built from the second one's temporary,
// assigned to the output; both temporaries are released.
static void assign_member_string_r268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 object = word(rt, holder);
    const u32 function = word(rt, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(rt, ctx, member_target_r268(rt, receiver, adjust, function), {receiver, function, object});

    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    // v0 when the callee starts: the virtual flag (0), or for a virtual member the receiver's address.
    u32 entry_v0 = 0u;
    u32 second_target;
    if ((second_adjust & 1u) != 0u) {
        entry_v0 = second_receiver;
        const u32 table = word(rt, second_receiver);
        second_target = word(rt, table + word(rt, self + 0x1Cu));
    } else {
        second_target = word(rt, self + 0x1Cu);
    }
    give(ctx, entry_v0);
    call(rt, ctx, second_target, {frame.at(4u), second_receiver, answer});

    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    const u32 built = word(rt, frame.at(8u));
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, built});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});

    // Release of the temporary string; the shared empty one (header 0x08D74FD0) is left alone.
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

} // namespace

// Tail-calls the virtual method at slot 8 of the object in a1, if not null; otherwise returns with v0 untouched.
void func_08BB9044(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 8u), {object});
}

// Calls the member at self+0x14/+0x18 on holder[0], then the member at self+0x1C/+0x20 on its answer to fill a temporary,
// builds a string from it (0x08BE9EEC) and assigns that to `out`. a0 = self, a1 = out, a2 = holder.
void func_08BFC1A0(Runtime &rt, AllegrexContext &ctx) {
    assign_member_string_r268(rt, ctx);
}

// Calls 0x08AA2A30(arg) and 0x08AA2898(arg+4) (float), then the member at binding+0x14/+0x18 on holder[0], and ends with
// the member at binding+0x1C/+0x20 on its answer with (receiver, first_result, float). a0 = binding, a2 = holder, t0 = arg.
void func_08C053E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 arg = argument(ctx, 4);
    float value;
    u32 first_result, second_receiver, second_target;
    {
        GuestFrame frame(ctx, 0x30u);
        first_result = call(rt, ctx, 0x08AA2A30u, {arg});
        value = call_float(rt, ctx, 0x08AA2898u, {arg + 4u});
        const u32 adjust = word(rt, binding + 0x18u);
        const u32 object = word(rt, holder);
        const u32 function = word(rt, binding + 0x14u);
        const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
        u32 target = function;
        if ((adjust & 1u) != 0u) {
            const u32 slot = word(rt, receiver) + function;
            give(ctx, slot);
            target = word(rt, slot);
        }
        const u32 answer = call(rt, ctx, target, {receiver, adjust, function, target});

        const u32 second_adjust = word(rt, binding + 0x20u);
        second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
        second_target = member_target_r268(rt, second_receiver, second_adjust, word(rt, binding + 0x1Cu));
        // v0 at the jump: 0, or the address of the table slot of a virtual member.
        if ((second_adjust & 1u) != 0u) give(ctx, word(rt, second_receiver) + word(rt, binding + 0x1Cu));
        else give(ctx, 0u);
    }
    // A tail jump in the original; a call here, so that the float argument reaches f12.
    call(rt, ctx, second_target, {second_receiver, first_result}, {value});
}

// Same as 08BFC1A0: two chained member calls from self on holder[0], the resulting string assigned to `out`.
// a0 = self, a1 = out, a2 = holder.
void func_08C157C4(Runtime &rt, AllegrexContext &ctx) {
    assign_member_string_r268(rt, ctx);
}

} // namespace st_08BB9044
} // namespace gt::game

GT_DECOMP(0x08BB9044u, gt::game::st_08BB9044::func_08BB9044, gt::ReturnKind::Word);
GT_DECOMP(0x08BFC1A0u, gt::game::st_08BB9044::func_08BFC1A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C053E8u, gt::game::st_08BB9044::func_08C053E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C157C4u, gt::game::st_08BB9044::func_08C157C4, gt::ReturnKind::Word);
