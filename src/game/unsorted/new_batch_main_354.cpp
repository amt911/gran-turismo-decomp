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

// 0x0890BD30: see the file comment.
void func_0890BD30(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x100u);
    const u32 self = ctx.gpr[4];

    // 0x0890BD3C: this[0] = an 8-byte holder whose record func_08AF2ECC builds.
    const u32 holder = allocate(rt, ctx, 8u);
    call(rt, ctx, 0x08AF2ECCu, {holder, 0u, 0u});
    put(rt, self, holder);

    // 0x0890BD7C: this[4] = the static 0x08D769F0 behind the guard byte 0x08D769E8 (vtable 0x08CC56D8).
    build_static_once(rt, ctx, 0x08D769E8u, 0x08D769F0u, 0x08CC56D8u);
    put(rt, self + 4u, 0x08D769F0u);

    // 0x0890BDC8: this[8] and this[0xC] zero; this[0x10] = a 0xC-byte table holder; this[0x14] = the static
    // 0x08D769F4 behind the same guard byte 0x08D769E0 (vtable 0x08CC5708).
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    const u32 holder10 = allocate(rt, ctx, 0xCu);
    call(rt, ctx, 0x08AF1FC0u, {holder10});
    put(rt, self + 0x10u, holder10);
    build_static_once(rt, ctx, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
    put(rt, self + 0x14u, 0x08D769F4u);

    // 0x0890BE38: this[0x18]/this[0x1C] zero, this[0x20] = a second 0xC-byte holder, then the guard expanded again
    // for this[0x24] = the static 0x08D769F4.
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    const u32 holder20 = allocate(rt, ctx, 0xCu);
    call(rt, ctx, 0x08AF1FC0u, {holder20});
    put(rt, self + 0x20u, holder20);
    build_static_once(rt, ctx, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
    put(rt, self + 0x24u, 0x08D769F4u);

    // 0x0890BE9C: this[0x28] = a third 0xC-byte holder, this[0x2C] = the static again through a third expansion.
    const u32 holder28 = allocate(rt, ctx, 0xCu);
    call(rt, ctx, 0x08AF1FC0u, {holder28});
    put(rt, self + 0x28u, holder28);
    build_static_once(rt, ctx, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
    put(rt, self + 0x2Cu, 0x08D769F4u);

    // 0x0890BEF0: the scalar members, then func_08AF11A0 on the table this[0x10] with handler 0x08CA1744.
    put(rt, self + 0xE8u, 2u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0xE0u, 0u);
    put8(rt, self + 0xE4u, 0u);
    put_float(rt, self + 0xECu, 1.0F);
    put(rt, self + 0xFCu, 0u);
    put(rt, self + 0x100u, 0u);
    call(rt, ctx, 0x08AF11A0u, {word(rt, self + 0x10u), 0x08CA1744u});

    // 0x0890BF40: a 0x24-byte record registered in this[0x10] (mask 0x20, value 0, flags 1/1) through two temporary
    // shared_ptrs: +0xC0 carries the record with box 0x08CC5738 (func_08BDB484) and +0xC8 its counted copy.
    const u32 container10 = word(rt, self + 0x10u);
    const u32 record6 = make_record_24(rt, ctx);
    call(rt, ctx, 0x08BDB484u, {frame.at(0xC0u), record6});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0xC8u), frame.at(0xC0u)});
    call(rt, ctx, 0x08AF188Cu, {container10, frame.at(0xC8u), 0x20u, 0u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0xCCu)));
    release_box(rt, ctx, word(rt, frame.at(0xC4u)));

    // 0x0890C084: a 0x18-byte record (func_08BDB2F4, vtable 0x08CD70E0) registered in this[0x10] (mask 8, value 0,
    // flags 1/1); box 0x08CC5780 at +0xB0, copy at +0xB8.
    const u32 record7 = allocate(rt, ctx, 0x18u);
    call(rt, ctx, 0x08BDB2F4u, {record7, 0u, 0u});
    call(rt, ctx, 0x08BDB3C0u, {frame.at(0xB0u), record7});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0xB8u), frame.at(0xB0u)});
    call(rt, ctx, 0x08AF188Cu, {container10, frame.at(0xB8u), 8u, 0u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0xBCu)));
    release_box(rt, ctx, word(rt, frame.at(0xB4u)));
    // 0x0890C1AC: the holder's bytes +0x311..+0x313 cleared, then func_08AF11A0 on this[0x20] with 0x08CA174C.
    call(rt, ctx, 0x08AF12B0u, {container10, 0u});
    call(rt, ctx, 0x08AF11A0u, {word(rt, self + 0x20u), 0x08CA174Cu});

    // 0x0890C1D0: another 0x24-byte record, this time in this[0x20] (mask 0x20, value 0, flags 1/1); box 0x08CC5738
    // at +0xA0, copy at +0xA8.
    const u32 container20 = word(rt, self + 0x20u);
    const u32 record8 = make_record_24(rt, ctx);
    call(rt, ctx, 0x08BDB484u, {frame.at(0xA0u), record8});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0xA8u), frame.at(0xA0u)});
    call(rt, ctx, 0x08AF188Cu, {container20, frame.at(0xA8u), 0x20u, 0u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0xACu)));
    release_box(rt, ctx, word(rt, frame.at(0xA4u)));

    // 0x0890C31C: a 0x28-byte record with vtable 0x08CD7068 (1.0 at +0x1C, 25.0 at +0x20, byte +0x24 = 0) in
    // this[0x20] (mask 0x20000, value 1, flags 1/1). Its box 0x08CC5750 is built by hand: pair +0x90, box +0x94,
    // the varargs hook func_08B8E380, the counted copy at +0x98.
    const u32 record9 = allocate(rt, ctx, 0x28u);
    put(rt, record9 + 0xCu, 0u);
    put(rt, record9 + 8u, 0u);
    put_float(rt, record9 + 0x1Cu, 1.0F);
    put_float(rt, record9 + 0x20u, 25.0F);
    put(rt, record9, 0x08CD7068u);
    put8(rt, record9 + 0x14u, 0u);
    put8(rt, record9 + 0x15u, 0u);
    put(rt, record9 + 0x18u, 0u);
    put8(rt, record9 + 0x24u, 0u);
    put(rt, record9 + 4u, 0u);
    put(rt, frame.at(0x90u), record9);
    put(rt, frame.at(0x94u), make_box(rt, ctx, 0x08CC5750u, record9));
    call(rt, ctx, 0x08B8E380u, {frame.at(0x94u), record9, record9, 1u});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x98u), frame.at(0x90u)});
    call(rt, ctx, 0x08AF188Cu, {container20, frame.at(0x98u), 0x20000u, 1u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0x9Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x94u)));

    // 0x0890C4A8: a second 0x28-byte record, same vtable 0x08CD7068, floats 0xBB160000 / 0x3F7FFF00 / 25.0 and
    // byte +0x24 = 1, in this[0x20] (mask 0x40000, value 2, flags 0/0); pair +0x80, box 0x08CC5750 at +0x84,
    // copy at +0x88.
    const u32 record10 = allocate(rt, ctx, 0x28u);
    put(rt, record10 + 0xCu, 0u);
    put(rt, record10 + 8u, 0u);
    put(rt, record10 + 4u, 0u);
    put_float(rt, record10 + 0x18u, std::bit_cast<float>(0xBB160000u));
    put_float(rt, record10 + 0x1Cu, std::bit_cast<float>(0x3F7FFF00u));
    put_float(rt, record10 + 0x20u, 25.0F);
    put(rt, record10, 0x08CD7068u);
    put8(rt, record10 + 0x24u, 1u);
    put8(rt, record10 + 0x14u, 0u);
    put8(rt, record10 + 0x15u, 0u);
    put(rt, frame.at(0x80u), record10);
    put(rt, frame.at(0x84u), make_box(rt, ctx, 0x08CC5750u, record10));
    call(rt, ctx, 0x08B8E380u, {frame.at(0x84u), record10, record10, 1u});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x88u), frame.at(0x80u)});
    call(rt, ctx, 0x08AF188Cu, {container20, frame.at(0x88u), 0x40000u, 2u, 0u, 0u});
    release_box(rt, ctx, word(rt, frame.at(0x8Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x84u)));

    // 0x0890C63C: a 0x18-byte record (func_08BDB2F4 with both bytes zero) through func_08AF1B78 in this[0x20]
    // (mask 0x800, flags 1/1); box 0x08CC5780 at +0x70, copy at +0x78.
    const u32 record11 = allocate(rt, ctx, 0x18u);
    call(rt, ctx, 0x08BDB2F4u, {record11, 0u, 0u});
    call(rt, ctx, 0x08BDB3C0u, {frame.at(0x70u), record11});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x78u), frame.at(0x70u)});
    call(rt, ctx, 0x08AF1B78u, {container20, frame.at(0x78u), 0x800u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0x7Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x74u)));

    // 0x0890C764: the same 0x18-byte record through func_08AF188C (mask 8, value 1, flags 1/1); box at +0x60,
    // copy at +0x68.
    const u32 record12 = allocate(rt, ctx, 0x18u);
    call(rt, ctx, 0x08BDB2F4u, {record12, 0u, 0u});
    call(rt, ctx, 0x08BDB3C0u, {frame.at(0x60u), record12});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x68u), frame.at(0x60u)});
    call(rt, ctx, 0x08AF188Cu, {container20, frame.at(0x68u), 8u, 1u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0x6Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x64u)));

    // 0x0890C890: a 0x20-byte record with vtable 0x08CD7098 (floats 0xBB160000 / 0x3F7FFF00, bytes +0x14/+0x15
    // zero) in this[0x20] (mask 1, value 2, flags 0/0); pair +0x50, box 0x08CC5768 at +0x54, copy at +0x58.
    const u32 record13 = allocate(rt, ctx, 0x20u);
    put(rt, record13 + 0xCu, 0u);
    put(rt, record13 + 8u, 0u);
    put(rt, record13 + 4u, 0u);
    put_float(rt, record13 + 0x18u, std::bit_cast<float>(0xBB160000u));
    put_float(rt, record13 + 0x1Cu, std::bit_cast<float>(0x3F7FFF00u));
    put(rt, record13, 0x08CD7098u);
    put8(rt, record13 + 0x14u, 0u);
    put8(rt, record13 + 0x15u, 0u);
    put(rt, frame.at(0x50u), record13);
    put(rt, frame.at(0x54u), make_box(rt, ctx, 0x08CC5768u, record13));
    call(rt, ctx, 0x08B8E380u, {frame.at(0x54u), record13, record13, 1u});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x58u), frame.at(0x50u)});
    call(rt, ctx, 0x08AF188Cu, {container20, frame.at(0x58u), 1u, 2u, 0u, 0u});
    release_box(rt, ctx, word(rt, frame.at(0x5Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x54u)));

    // 0x0890CA18: a 0x18-byte record (func_08BDB2F4 with bytes +0x14/+0x15 = 1) through func_08AF1B78 (mask 0x10,
    // flags 0/0); box at +0x40, copy at +0x48.
    const u32 record14 = allocate(rt, ctx, 0x18u);
    call(rt, ctx, 0x08BDB2F4u, {record14, 1u, 1u});
    call(rt, ctx, 0x08BDB3C0u, {frame.at(0x40u), record14});
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x48u), frame.at(0x40u)});
    call(rt, ctx, 0x08AF1B78u, {container20, frame.at(0x48u), 0x10u, 0u, 0u});
    release_box(rt, ctx, word(rt, frame.at(0x4Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x44u)));

    // 0x0890CB40: a 0x14-byte record with vtable 0x08CD70B0 in this[0x20] (mask 0x10000, value 0, flags 1/1);
    // its box 0x08CC5798 (func_08BDB33C) at +0x30, copy at +0x38.
    const u32 record15 = make_record_14(rt, ctx, frame.at(0x30u));
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x38u), frame.at(0x30u)});
    call(rt, ctx, 0x08AF188Cu, {container20, frame.at(0x38u), 0x10000u, 0u, 1u, 1u});
    release_box(rt, ctx, word(rt, frame.at(0x3Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x34u)));

    // 0x0890CC70: the same 0x14-byte record through func_08AF1B78 (mask 0x400, flags 0/0); box at +0x20, copy at
    // +0x28. Then func_08AF12D0(this[0x20], 0, 1, 1).
    const u32 record16 = make_record_14(rt, ctx, frame.at(0x20u));
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x28u), frame.at(0x20u)});
    call(rt, ctx, 0x08AF1B78u, {container20, frame.at(0x28u), 0x400u, 0u, 0u});
    release_box(rt, ctx, word(rt, frame.at(0x2Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x24u)));
    call(rt, ctx, 0x08AF12D0u, {container20, 0u, 1u, 1u});

    // 0x0890CDAC: the same 0x14-byte record through func_08AF1B78 (mask 0x2000, flags 0/0); box at +0x10, copy at
    // +0x18. Then func_08AF11A0 on this[0x28] with 0x08CA1754.
    const u32 record17 = make_record_14(rt, ctx, frame.at(0x10u));
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x18u), frame.at(0x10u)});
    call(rt, ctx, 0x08AF1B78u, {container20, frame.at(0x18u), 0x2000u, 0u, 0u});
    release_box(rt, ctx, word(rt, frame.at(0x1Cu)));
    release_box(rt, ctx, word(rt, frame.at(0x14u)));
    call(rt, ctx, 0x08AF11A0u, {word(rt, self + 0x28u), 0x08CA1754u});

    // 0x0890CEE8: the same 0x14-byte record through func_08AF1B78 (mask 0x2000, flags 0/0) in this[0x28]; box at
    // the frame base +0x0, copy at +0x8. Then the holder's bytes cleared and the final pass func_0890B5A0(this).
    const u32 container28 = word(rt, self + 0x28u);
    const u32 record18 = make_record_14(rt, ctx, frame.at(0x0u));
    call(rt, ctx, 0x08BDB2C0u, {frame.at(0x8u), frame.at(0x0u)});
    call(rt, ctx, 0x08AF1B78u, {container28, frame.at(0x8u), 0x2000u, 0u, 0u});
    release_box(rt, ctx, word(rt, frame.at(0xCu)));
    release_box(rt, ctx, word(rt, frame.at(0x4u)));
    call(rt, ctx, 0x08AF12B0u, {container28, 0u});
    call(rt, ctx, 0x0890B5A0u, {self});
}
} // namespace
} // namespace new_batch_main_354
} // namespace gt::game

#define MAIN354(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_354::name, gt::ReturnKind::kind)
MAIN354(0x0890BD30u, func_0890BD30, Word);
