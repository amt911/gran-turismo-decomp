// Structured rewrites of functions from 0896E9F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896E9F4_zr454 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (callees spill them and a later read can find them on
// the dead stack); the caller's values are restored on exit.
struct KeptRegisters_zr454 {
    AllegrexContext &ctx;
    u32 before[7];
    explicit KeptRegisters_zr454(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 7u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_zr454() {
        for (unsigned i = 0u; i < 7u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_zr454(const KeptRegisters_zr454 &) = delete;
    KeptRegisters_zr454 &operator=(const KeptRegisters_zr454 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

// Reads one byte from the stream (a1) through its vtable slot +8 and hands it with bit 0 flipped to 0x0896A7B0 for the
// object (a0), after releasing the temporary std::string the reader left in the frame.
void func_089727C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 empty_rep = 0x08D74FD0u;
    KeptRegisters_zr454 kept(ctx);
    kept.saved(0u, empty_rep);
    kept.saved(2u, object);
    put(rt, frame.at(8u), empty_rep + 0x0Cu);
    put(rt, frame.at(12u), 0xFFFFFFFFu);
    put(rt, frame.at(16u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    const u32 vtable = word(rt, stream);
    call_pointer(rt, ctx, word(rt, vtable + 8u), {stream, frame.at(4u), vtable});
    const u32 data = word(rt, frame.at(8u));
    put(rt, frame.at(4u), 0x08CCD990u);
    const u32 owner = data - 0x0Cu;
    kept.saved(1u, owner);
    if (owner != empty_rep) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
    }
    const u32 value = u8_at(rt, frame.at(1u));
    call(rt, ctx, 0x0896A7B0u, {object, value ^ 1u});
}

// After 0x08A02218(object, parameter), creates the children at +0x120 / +0x124 / +0x128 that are still missing; with flag 4 at
// +0x60 binds three named slots (+0x12C..+0x134). Ends in the object's virtual +0x250(object, parameter).
void func_089B684C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 parameter = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {21u, 0x44u}, {31u, 0x48u}});
    KeptRegisters_zr454 kept(ctx);
    kept.saved(2u, object);
    kept.saved(3u, parameter);
    call(rt, ctx, 0x08A02218u, {object, parameter});

    if (word(rt, object + 0x120u) == 0u) {
        const u32 found = frame.at(0x18u), name = frame.at(0x14u), wrapped = frame.at(0x1Cu);
        kept.saved(4u, found);
        call(rt, ctx, 0x08A76AA0u, {found});
        kept.saved(0u, name);
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5978u});
        call(rt, ctx, 0x08A7BFD0u, {object, found, name});
        call(rt, ctx, 0x08A69D68u, {name});
        const u32 value = word(rt, found);
        if (value != 0u) {
            kept.saved(5u, wrapped);
            call(rt, ctx, 0x08969244u, {wrapped, found});
            const u32 child = word(rt, wrapped);
            put(rt, object + 0x120u, child);
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, frame.at(0x20u), 0u, 0u});
            call(rt, ctx, 0x08966818u, {word(rt, object + 0x120u), 0u});
            call(rt, ctx, 0x08A5B9ECu, {wrapped});
        }
        call(rt, ctx, 0x08A5B9ECu, {found});
    }
    if (word(rt, object + 0x120u) != 0u && word(rt, object + 0x124u) == 0u) {
        const u32 found = frame.at(0x1Cu), name = frame.at(0x10u), wrapped = frame.at(0x18u);
        kept.saved(5u, found);
        call(rt, ctx, 0x08A76AA0u, {found});
        const u32 owner = word(rt, object + 0x120u);
        kept.saved(1u, owner);
        kept.saved(0u, name);
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5980u});
        call(rt, ctx, 0x08A7BFD0u, {owner, found, name});
        call(rt, ctx, 0x08A69D68u, {name});
        const u32 value = word(rt, found);
        if (value != 0u) {
            kept.saved(4u, wrapped);
            call(rt, ctx, 0x08976F68u, {wrapped, found});
            const u32 child = word(rt, wrapped);
            put(rt, object + 0x124u, child);
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, frame.at(0x20u), 0u, 0u});
            call(rt, ctx, 0x0896A824u, {word(rt, object + 0x124u), 1u});
            call(rt, ctx, 0x08A5B9ECu, {wrapped});
        }
        call(rt, ctx, 0x08A5B9ECu, {found});
    }
    if (word(rt, object + 0x120u) != 0u && word(rt, object + 0x128u) == 0u) {
        const u32 found = frame.at(0x18u), name = frame.at(0xCu), wrapped = frame.at(0x1Cu);
        kept.saved(4u, found);
        call(rt, ctx, 0x08A76AA0u, {found});
        const u32 owner = word(rt, object + 0x120u);
        kept.saved(1u, owner);
        kept.saved(0u, name);
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5988u});
        call(rt, ctx, 0x08A7BFD0u, {owner, found, name});
        call(rt, ctx, 0x08A69D68u, {name});
        const u32 value = word(rt, found);
        kept.saved(5u, wrapped);
        if (value != 0u) {
            call(rt, ctx, 0x08969244u, {wrapped, found});
            const u32 child = word(rt, wrapped);
            put(rt, object + 0x128u, child);
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, frame.at(0x20u), 0u, 0u});
            call(rt, ctx, 0x08A5B9ECu, {wrapped});
        }
        call(rt, ctx, 0x08A5B9ECu, {found});
    }

    if ((word(rt, object + 0x60u) & 4u) != 0u) {
        const u32 first_name = frame.at(8u), second_name = frame.at(4u), third_name = frame.at(0u);
        kept.saved(0u, first_name);
        call(rt, ctx, 0x08A69B3Cu, {first_name, 0x08CA5990u});
        call(rt, ctx, 0x08A7BFD0u, {object, object + 0x12Cu, first_name});
        call(rt, ctx, 0x08A69D68u, {first_name});
        kept.saved(0u, second_name);
        call(rt, ctx, 0x08A69B3Cu, {second_name, 0x08CA599Cu});
        call(rt, ctx, 0x08A7BFD0u, {object, object + 0x130u, second_name});
        call(rt, ctx, 0x08A69D68u, {second_name});
        call(rt, ctx, 0x08A69B3Cu, {third_name, 0x08CA59ACu});
        call(rt, ctx, 0x08A7BFD0u, {object, object + 0x134u, third_name});
        call(rt, ctx, 0x08A69D68u, {third_name});
    }
    call_virtual(rt, ctx, object, 0x250u, {object, parameter});
}

} // namespace st_0896E9F4_zr454
} // namespace gt::game

GT_DECOMP(0x089727C0u, gt::game::st_0896E9F4_zr454::func_089727C0, gt::ReturnKind::Word);
GT_DECOMP(0x089B684Cu, gt::game::st_0896E9F4_zr454::func_089B684C, gt::ReturnKind::Word);
