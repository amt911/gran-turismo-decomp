// Structured rewrites of functions from 08959C9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08959C9C_zr453 {

using namespace gt::game::structured;

namespace {

// s0-s4 as the original holds them across its calls, put back on exit: callees save them, and those words reach guest memory.
struct HeldRegisters_zr453 {
    AllegrexContext &ctx;
    u32 before[5];
    explicit HeldRegisters_zr453(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 5u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~HeldRegisters_zr453() {
        for (unsigned i = 0u; i < 5u; ++i) ctx.gpr[16u + i] = before[i];
    }
    void hold(unsigned s_register, u32 value) { ctx.gpr[16u + s_register] = value; }
};

} // namespace

// Script property of four floats: with no arguments returns them to `out` (a0) as a new array, with one sets them from it.
// a1 is the receiver, a2 the argument count and a3 the arguments. Returns 1 for a bad argument count.
void func_0896E0EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 self_ref = argument(ctx, 1);
    const u32 argc = argument(ctx, 2);
    const u32 argv = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {31u, 0x44u}});
    HeldRegisters_zr453 held(ctx);
    const u32 object_ref = frame.at(0x10u);
    const u32 array_ref = frame.at(0x14u);
    const u32 values = frame.at(0x18u);
    held.hold(0u, argc);
    held.hold(1u, argv);
    held.hold(2u, out);
    held.hold(3u, object_ref);
    call(rt, ctx, 0x08969244u, {object_ref, self_ref, argc, argv});
    if (argc == 0u) {
        const u32 object = word(rt, object_ref);
        held.hold(0u, object);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u, object});
        held.hold(4u, array_ref);
        call(rt, ctx, 0x0896B260u, {values, object});
        call(rt, ctx, 0x08A98C1Cu, {array_ref, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = word(rt, array_ref);
            const float value = float_at(rt, values + i * 4u);
            const u32 slot = word(rt, array + 0x14u) + i * 4u;
            const u32 boxed = frame.at(0xCu - i * 4u);
            // The first element keeps its box in s0 and its slot in s1; the later ones the other way round, and the last leaves s1.
            if (i == 0u) {
                held.hold(0u, boxed);
                held.hold(1u, slot);
            } else {
                held.hold(0u, slot);
                if (i < 3u) held.hold(1u, boxed);
            }
            call(rt, ctx, 0x08A87EECu, {boxed}, {value});
            if (slot != boxed) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, boxed)});
            call(rt, ctx, 0x08A5B9ECu, {boxed});
        }
        if (out != array_ref) {
            call(rt, ctx, 0x08A5BAD8u, {out, word(rt, array_ref)});
        }
        // both the store and the equal case release the array, then fall to the common release of the object
        call(rt, ctx, 0x08A5B9ECu, {array_ref});
    } else if (argc == 1u) {
        held.hold(4u, array_ref);
        call(rt, ctx, 0x08A98674u, {array_ref, argv});
        put(rt, values, 0u);
        put(rt, values + 4u, 0u);
        put(rt, values + 8u, 0u);
        put(rt, values + 0x0Cu, 0u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = word(rt, array_ref);
            const u32 element = word(rt, word(rt, array + 0x14u) + i * 4u);
            held.hold(0u, element);
            if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u, element});
            const u32 to_float = word(rt, word(rt, element) + 0x54u);
            give(ctx, to_float);
            put_float(rt, values + i * 4u, call_float(rt, ctx, to_float, {element}));
        }
        const u32 object = word(rt, object_ref);
        held.hold(0u, object);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u, object});
        call(rt, ctx, 0x0896B324u, {object, values});
        call(rt, ctx, 0x08A5B9ECu, {array_ref});
    } else {
        held.hold(4u, array_ref);
        give(ctx, 1u);
    }
    call(rt, ctx, 0x08A5B9ECu, {object_ref});
}

// Script property of four floats: a0 is the result holder, a1 the receiver tag, a2 the mode and a3 the source array.
// Mode 0 returns the receiver's four floats as a new array of Float objects, mode 1 stores four floats read from the
// source array into the receiver; any other mode does nothing more. v0 is the last release's answer.
void func_0896E380(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 receiver = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {31u, 0x44u}});
    HeldRegisters_zr453 held(ctx);
    const u32 object_ref = frame.at(0x10u);
    const u32 array_ref = frame.at(0x14u);
    const u32 values = frame.at(0x18u);
    held.hold(0u, mode);
    held.hold(1u, source);
    held.hold(2u, out);
    held.hold(3u, object_ref);
    call(rt, ctx, 0x08969244u, {object_ref, receiver, mode, source});
    if (mode == 0u) {
        const u32 object = word(rt, object_ref);
        held.hold(0u, object);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u, object});
        held.hold(4u, array_ref);
        call(rt, ctx, 0x0896B410u, {values, object});
        call(rt, ctx, 0x08A98C1Cu, {array_ref, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = word(rt, array_ref);
            const float value = float_at(rt, values + i * 4u);
            const u32 slot = word(rt, array + 0x14u) + i * 4u;
            const u32 boxed = frame.at(0xCu - i * 4u);
            // The first element keeps its box in s0 and its slot in s1; the later ones the other way round, and the last leaves s1.
            if (i == 0u) {
                held.hold(0u, boxed);
                held.hold(1u, slot);
            } else {
                held.hold(0u, slot);
                if (i < 3u) held.hold(1u, boxed);
            }
            call(rt, ctx, 0x08A87EECu, {boxed}, {value});
            if (slot != boxed) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, boxed)});
            call(rt, ctx, 0x08A5B9ECu, {boxed});
        }
        if (out != array_ref) {
            call(rt, ctx, 0x08A5BAD8u, {out, word(rt, array_ref)});
        }
        call(rt, ctx, 0x08A5B9ECu, {array_ref});
    } else if (mode == 1u) {
        held.hold(4u, array_ref);
        call(rt, ctx, 0x08A98674u, {array_ref, source});
        put(rt, values, 0u);
        put(rt, values + 4u, 0u);
        put(rt, values + 8u, 0u);
        put(rt, values + 0x0Cu, 0u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = word(rt, array_ref);
            const u32 element = word(rt, word(rt, array + 0x14u) + i * 4u);
            held.hold(0u, element);
            if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u, element});
            const u32 to_float = word(rt, word(rt, element) + 0x54u);
            give(ctx, to_float);
            put_float(rt, values + i * 4u, call_float(rt, ctx, to_float, {element}));
        }
        const u32 object = word(rt, object_ref);
        held.hold(0u, object);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u, object});
        call(rt, ctx, 0x0896B4D4u, {object, values});
        call(rt, ctx, 0x08A5B9ECu, {array_ref});
    } else {
        held.hold(4u, array_ref);
        give(ctx, 1u);
    }
    call(rt, ctx, 0x08A5B9ECu, {object_ref});
}

} // namespace st_08959C9C_zr453
} // namespace gt::game

GT_DECOMP(0x0896E0ECu, gt::game::st_08959C9C_zr453::func_0896E0EC, gt::ReturnKind::Word);
GT_DECOMP(0x0896E380u, gt::game::st_08959C9C_zr453::func_0896E380, gt::ReturnKind::Word);
