// Main-session batch 354 (draft; not yet verified by the differential gate). Written by hand from
// `tools.disasm 0890BD30` (1224 instructions, 0x0890BD30-0x0890D04C) and the decompiled callees it calls.
//
// 0x0890BD30(a0 = object): the constructor of a large owner object (real size ~0x104: this[0]..this[0x100]).
// It builds, in order:
//   - this[0]    an 8-byte holder whose record func_08AF2ECC builds (out = holder, 0, 0);
//   - this[4]    the function-local static at 0x08D769F0 (vtable 0x08CC56D8), guard byte 0x08D769E8;
//   - this[0x10] a 0xC-byte table holder (func_08AF1FC0) and this[0x14] the static 0x08D769F4 (vtable 0x08CC5708,
//                guard byte 0x08D769E0); the same guard is expanded again for this[0x24] and this[0x2C];
//   - this[0x20] and this[0x28] two more 0xC-byte table holders;
//   - the scalar members +0x30, +0x34, +0x5C, +0xE0, +0xE4, +0xEC, +0xFC, +0x100 and +0xE8 = 2;
//   - then the table this[0x10] and this[0x20] receive one record after the other through temporary shared_ptrs on
//     the frame (func_08AF188C / func_08AF1B78), and func_08AF11A0 / func_08AF12B0 / func_08AF12D0 set the
//     handlers and bytes of the holders;
//   - and finally func_0890B5A0(this) runs the pass over everything (v0 is its v0).
// The temporary shared_ptr pairs live at the frame offsets the original uses (the release of their control blocks is
// the compiler's inline `ll/sc` expansion; func_08BDB2C0 makes the counted copy, func_08BDB33C/3C0/484 the boxes).
// Nothing of this is verified yet: it is the draft the gate has to pass.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_354 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// func_08B62344(size = a0): operator new.
u32 allocate(Runtime &rt, AllegrexContext &ctx, u32 size) { return call(rt, ctx, 0x08B62344u, {size}); }

// One `ll/sc` decrement of a count word (single-threaded here, the host never preempts inside one). Leaves a0 = the
// old value, v1 = the address and v0 = 1 as the successful `sc` does; true when the old value was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// The control block of one temporary shared_ptr: the object count (+4) goes down; the last owner runs the box's
// virtual slot 8 (destroy) with a0 = the box, then the weak count (+8) goes down and at zero its slot 0xC (free).
void release_box(Runtime &rt, AllegrexContext &ctx, u32 box) {
    if (box == 0u || !count_down(rt, ctx, box + 4u)) return;
    const u32 table = word(rt, box);
    const u32 destroy = word(rt, table + 8u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = destroy;
    (void)call_guest(rt, ctx, destroy, {box});
    if (!count_down(rt, ctx, box + 8u)) return;
    const u32 weak_table = word(rt, box);
    const u32 free_it = word(rt, weak_table + 0xCu);
    ctx.gpr[3] = weak_table;
    ctx.gpr[2] = free_it;
    (void)call_guest(rt, ctx, free_it, {box});
}

// A function-local static built once: the byte at `guard` is zero until the object exists; func_08B6441C acquires the
// guard (non-zero: this thread builds it) and func_08B64494 releases it.
void build_static_once(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 instance, u32 vtable) {
    if (signed_byte(rt, guard) != 0) return;
    if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    if (instance != 0u) put(rt, instance, vtable);
    call(rt, ctx, 0x08B64494u, {guard});
}

// One 16-byte box for a temporary shared_ptr, built in place like the compiler's inline code: vtable word, the two
// counts at 1 and the pointed-to object at +0xC.
u32 make_box(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 object) {
    const u32 box = allocate(rt, ctx, 0x10u);
    put(rt, box + 4u, 1u);
    put(rt, box + 8u, 1u);
    put(rt, box + 0xCu, object);
    put(rt, box, vtable);
    return box;
}

// The 0x24-byte record with vtable 0x08CD7080: words +4/+8/+0xC/+0x18 zero, bytes +0x14/+0x15 zero, float 1.0 at
// +0x1C and byte +0x20 = 1.
u32 make_record_24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = allocate(rt, ctx, 0x24u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object, 0x08CD7080u);
    put_float(rt, object + 0x1Cu, 1.0F);
    put8(rt, object + 0x20u, 1u);
    put8(rt, object + 0x14u, 0u);
    put8(rt, object + 0x15u, 0u);
    put(rt, object + 0x18u, 0u);
    return object;
}

// The 0x14-byte record with vtable 0x08CD70B0 (words +4/+8/+0xC zero), then its box through func_08BDB33C.
u32 make_record_14(Runtime &rt, AllegrexContext &ctx, u32 pair) {
    const u32 object = allocate(rt, ctx, 0x14u);
    put(rt, object, 0x08CD70B0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    call(rt, ctx, 0x08BDB33Cu, {pair, object});
    return object;
}

} // namespace
} // namespace new_batch_main_354
} // namespace gt::game

#define MAIN354(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_354::name, gt::ReturnKind::kind)
