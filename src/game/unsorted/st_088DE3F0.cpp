// Structured rewrites of functions from 088DE3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DE3F0 {

using namespace gt::game::structured;

// Runs the 0x2F8-byte entry at word(object + 0xC0) + index for object's index, driving the object's handlers and
// callbacks; returns 1 when the entry's body ran (the +4 word was 1), 0 otherwise.
void func_088DE3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 ran = 0u;
    if (call(rt, ctx, 0x088DE24Cu, {object, 0u, 0u}) != 0u) {
        const u32 entry = word(rt, object + 0xC0u) + index * 0x2F8u;
        if (word(rt, entry + 0x4u) == 1u) {
            const u32 flag = word(rt, entry + 0x1Cu) != 0u ? 1u : 0u;
            const u32 extra = word(rt, entry + 0xCu);
            const u32 kept = call(rt, ctx, 0x088F8D58u, {word(rt, object + 0x14Cu), index});
            if (call(rt, ctx, 0x088DA0BCu, {object}) != 0u) {
                const u32 handler = word(rt, object + 0x148u);
                call_virtual(rt, ctx, handler, 0x40u, {handler, index, flag, kept});
            }
            const u32 first_handler = word(rt, object + 0x134u);
            if (first_handler != 0u) call_virtual(rt, ctx, first_handler, 0x14u, {first_handler, index, flag, extra, kept});
            const u32 second_handler = word(rt, object + 0x5CCu);
            if (second_handler != 0u) call_virtual(rt, ctx, second_handler, 0x18u, {second_handler, index});
            if (call(rt, ctx, 0x088E85E8u, {entry}) != 0u) {
                const u32 handler = word(rt, object + 0x148u);
                call_virtual(rt, ctx, handler, 0x38u, {handler, index});
            }
            const u32 handler = word(rt, object + 0x148u);
            call_virtual(rt, ctx, handler, 0x28u, {handler, index});
            const u32 third_handler = word(rt, object + 0x14Cu);
            call_virtual(rt, ctx, third_handler, 0xCu, {third_handler, index});
            call(rt, ctx, 0x088E82ACu, {entry});
            const u32 callback = word(rt, object + 0x11Cu);
            if (callback != 0u) {
                const u32 argument_value = word(rt, object + 0x128u);
                put(rt, frame.at(0x0u), word(rt, entry));
                put(rt, frame.at(0x8u), argument_value);
                put(rt, frame.at(0x4u), word(rt, entry + 0x1Cu));
                put(rt, frame.at(0xCu), word(rt, entry + 0xCu));
                call_pointer(rt, ctx, callback, {index, frame.at(0u), argument_value});
            }
            call(rt, ctx, 0x088DB3CCu, {object, index});
            const u32 gate = word(rt, object + 0x640u);
            if (gate != 0u && word(rt, entry + 0x1Cu) == 0u) call(rt, ctx, 0x088E46BCu, {gate, index});
            call(rt, ctx, 0x088E8A84u, {entry, 0u});
            call(rt, ctx, 0x088E7F1Cu, {entry});
            call(rt, ctx, 0x088DC180u, {word(rt, object + 0x130u), index, 0u, 0xFFFFFFFFu});
            ran = 1u;
        }
        call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
    }
    give(ctx, ran);
}

// When 0x088D9E58(self) answers zero, runs 0x088DC48C(self) if byte +0x20 is set; otherwise runs 0x088DE740(self) if
// byte +0x21 is set. Then calls 0x088D9E58(self) again and returns its answer.
void func_088DE874(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x088D9E58u, {self});
    if (first == 0u) {
        if (u8_at(rt, self + 0x20u) != 0u) call(rt, ctx, 0x088DC48Cu, {self});
    } else {
        if (u8_at(rt, self + 0x21u) != 0u) call(rt, ctx, 0x088DE740u, {self});
    }
    call(rt, ctx, 0x088D9E58u, {self});
}

// When 0x088D9E58(self) is non-zero, returns byte +0x5B8 of self, clearing byte +0x25 when it is zero; returns 0 when
// the gate says no.
void func_088DF394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 gate = call(rt, ctx, 0x088D9E58u, {self});
    if (gate == 0u) return;
    const u32 value = u8_at(rt, self + 0x5B8u);
    if (value == 0u) put8(rt, self + 0x25u, 0u);
    give(ctx, value);
}

} // namespace st_088DE3F0
} // namespace gt::game

GT_DECOMP(0x088DE3F0u, gt::game::st_088DE3F0::func_088DE3F0, gt::ReturnKind::Word);
GT_DECOMP(0x088DE874u, gt::game::st_088DE3F0::func_088DE874, gt::ReturnKind::Word);
GT_DECOMP(0x088DF394u, gt::game::st_088DE3F0::func_088DF394, gt::ReturnKind::Word);
