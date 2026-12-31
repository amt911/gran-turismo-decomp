// Pilots of the synthetic gate's stop at a throw (docs/superpowers/specs/2026-12-21-synth-exceptions-design.md): functions that
// end in a C++ throw. Structured C written from `tools.disasm`, every line checked against the asm.
//
// Each body lays its frame out as the original does (the guest unwinder reads the saved slots) and ends in gt::throw_call: the
// throw is a tail call with the original's `ra` and the frame left in place. The earlier calls are ordinary ones, so an
// exception out of one of them does not get past the body (the limit every decompiled frame has, tools.eh_audit).
//  - 0x08B5A960, 0x08B5A994, 0x08B5A9C8, 0x08B5A9FC: allocate an exception object, store its vtable, throw it.
//  - 0x08B5AA30: builds a string from a0 (a text), constructs the exception from it, releases the string, throws.
//  - 0x08B5AADC ... 0x08B5B2DC (nine of them): the same for other exception classes; they also
//    save s2 (ra at +0x1C).
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08D77.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace synth_throw {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kThrow = 0x08B62498u;              // __cxa_throw: (exception, type_info, destructor), does not return
constexpr u32 kAllocateException = 0x08B61E98u;  // (size) -> the exception object
constexpr u32 kStringFromText = 0x08C74A68u;     // (string, text, allocator)
constexpr u32 kErrorFromString = 0x08B5B4F4u;    // (exception, string)
constexpr u32 kAtomicAdd = 0x08B60804u;          // (address, delta) -> the value before
constexpr u32 kFreeStringRep = 0x08C74884u;      // (rep, allocator)
constexpr u32 kEmptyStringRep = &g_empty_string_rep;     // the shared empty string's header: never released

void func_08B5A960(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), ctx.gpr[31]);
    const u32 exception = call_guest(rt, ctx, kAllocateException, {4u});
    put(rt, exception, methods_08CDBF90);  // vtable
    throw_call(frame, ctx, kThrow, 0x08B5A994u, {exception, data_08CDBE98, 0x08B62630u});
}

void func_08B5A994(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), ctx.gpr[31]);
    const u32 exception = call_guest(rt, ctx, kAllocateException, {4u});
    put(rt, exception, methods_08CDC088);
    throw_call(frame, ctx, kThrow, 0x08B5A9C8u, {exception, data_08CDC048, 0x08B64134u});
}

void func_08B5A9C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), ctx.gpr[31]);
    const u32 exception = call_guest(rt, ctx, kAllocateException, {4u});
    put(rt, exception, methods_08CDBE58);
    throw_call(frame, ctx, kThrow, 0x08B5A9FCu, {exception, data_08CDBE34, 0x08B6240Cu});
}

void func_08B5A9FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), ctx.gpr[31]);
    const u32 exception = call_guest(rt, ctx, kAllocateException, {4u});
    put(rt, exception, methods_08CDBF78);
    throw_call(frame, ctx, kThrow, 0x08B5AA30u, {exception, data_08CDBE80, 0x08B625DCu});
}

void func_08B5AA30(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, kErrorFromString, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5AA9Cu, {exception, data_08CDAE10, 0x08B5B5FCu});
}

void func_08B5AADC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EA48u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5AB4Cu, {exception, data_08CDAE80, 0x08B5ECB8u});
}

void func_08B5ABDC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EC58u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5AC4Cu, {exception, data_08CDADD8, 0x08C53CF4u});
}

void func_08B5ACDC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EBF8u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5AD4Cu, {exception, data_08CDAD98, 0x08C53D38u});
}

void throw_length_error(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EB98u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5AE4Cu, {exception, data_08CDAD60, 0x08C53D7Cu});
}

void func_08B5AEDC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EB38u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5AF4Cu, {exception, data_08CDAD28, 0x08C53DC0u});
}

void func_08B5AFDC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EE50u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5B04Cu, {exception, data_08CDAE9C, 0x08B5F060u});
}

void func_08B5B0DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5F000u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5B14Cu, {exception, data_08CDACF0, 0x08C53E04u});
}

void func_08B5B1DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EFA0u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5B24Cu, {exception, data_08CDACB8, 0x08C53E48u});
}

void func_08B5B2DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 text = ctx.gpr[4];
    const u32 string = frame.at(0x4u);
    (void)call_guest(rt, ctx, kStringFromText, {string, text, frame.at(0x1u)});
    const u32 exception = call_guest(rt, ctx, kAllocateException, {8u});
    ctx.gpr[16] = string;
    ctx.gpr[17] = exception;
    (void)call_guest(rt, ctx, 0x08B5EF40u, {exception, string});
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != kEmptyStringRep) {
        const s32 owners = static_cast<s32>(call_guest(rt, ctx, kAtomicAdd, {data - 4u, 0xFFFFFFFFu}));
        if (owners <= 0) (void)call_guest(rt, ctx, kFreeStringRep, {rep, frame.at(0x0u)});
    }
    throw_call(frame, ctx, kThrow, 0x08B5B34Cu, {exception, data_08CDAC80, 0x08C53E8Cu});
}

}  // namespace
}  // namespace synth_throw
}  // namespace gt::game

GT_DECOMP(0x08B5A960u, gt::game::synth_throw::func_08B5A960, gt::ReturnKind::Void);
GT_DECOMP(0x08B5A994u, gt::game::synth_throw::func_08B5A994, gt::ReturnKind::Void);
GT_DECOMP(0x08B5A9C8u, gt::game::synth_throw::func_08B5A9C8, gt::ReturnKind::Void);
GT_DECOMP(0x08B5A9FCu, gt::game::synth_throw::func_08B5A9FC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5AA30u, gt::game::synth_throw::func_08B5AA30, gt::ReturnKind::Void);
GT_DECOMP(0x08B5AADCu, gt::game::synth_throw::func_08B5AADC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5ABDCu, gt::game::synth_throw::func_08B5ABDC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5ACDCu, gt::game::synth_throw::func_08B5ACDC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5ADDCu, gt::game::synth_throw::throw_length_error, gt::ReturnKind::Void);
GT_DECOMP(0x08B5AEDCu, gt::game::synth_throw::func_08B5AEDC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5AFDCu, gt::game::synth_throw::func_08B5AFDC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5B0DCu, gt::game::synth_throw::func_08B5B0DC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5B1DCu, gt::game::synth_throw::func_08B5B1DC, gt::ReturnKind::Void);
GT_DECOMP(0x08B5B2DCu, gt::game::synth_throw::func_08B5B2DC, gt::ReturnKind::Void);
