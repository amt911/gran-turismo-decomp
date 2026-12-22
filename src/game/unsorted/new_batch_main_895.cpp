// New batch main-895 (functions the gate could not feed useful inputs before the shape lines below existed).
// Hand-written structured C from tools.disasm; every call passes the argument registers the callee reads, the frame is
// the prologue's `addiu sp`, and v0 is the asm's v0 on the single exit path of each function.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_895 {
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
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// func_08A11E74 / func_08A11EC0 (a0 = object, 0x10 frame): the base constructor func_08A76ACC runs first, then the vtable
// 0x08CCC510 and the clear bytes are stored over it; v0 ends as the vtable, which is what the `lui/addiu` pair left there.
void construct_list_node(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    (void)call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CCC510u);
    put8(rt, self + 0x1Du, 1u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put8(rt, self + 0x1Cu, 0u);
    put8(rt, self + 0x1Eu, 0u);
    ctx.gpr[2] = 0x08CCC510u;
}

// The factory shape these functions share (0x20 frame): func_08A5BC20(size, 4) allocates the block, the constructor
// runs on it, and the block goes into the frame word the final "register" call reads through a1. That pointer is
// stored in the jal's delay slot, so it lands before the call. v0 is the registering call's, as the asm leaves it.
void allocate_construct_register(Runtime &rt, AllegrexContext &ctx, u32 size, u32 construct, u32 register_it) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    (void)call(rt, ctx, construct, {block});
    put(rt, frame.at(0u), block);
    (void)call(rt, ctx, register_it, {self, frame.at(0u)});
}

// func_08A11E74 (a0 = the object built here).
void func_08A11E74(Runtime &rt, AllegrexContext &ctx) { construct_list_node(rt, ctx); }

// func_08A11EC0: byte-identical body to func_08A11E74.
void func_08A11EC0(Runtime &rt, AllegrexContext &ctx) { construct_list_node(rt, ctx); }

// func_08A4FCBC (a0 = object, a1 read by func_08B93CD8): func_08B93CD8(object, a1, &frame[0]) fills object+0 and the
// bytes / words at +4..+0xC are cleared; then func_08A4F580() takes no argument and returns a total that becomes the
// half at +0x10 (the half at +0x12 is zeroed) and stays in v0.
void func_08A4FCBC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 inherited = ctx.gpr[5];
    (void)call(rt, ctx, 0x08B93CD8u, {self, inherited, frame.at(0u)});
    put8(rt, self + 4u, 0u);
    put8(rt, self + 5u, 0u);
    put8(rt, self + 6u, 0u);
    put8(rt, self + 7u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    const u32 total = call(rt, ctx, 0x08A4F580u, {});
    put16(rt, self + 0x10u, total);
    put16(rt, self + 0x12u, 0u);
    ctx.gpr[2] = total;
}

void func_0880A4A4(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x120u, 0x0880A330u, 0x08A013D0u); }
void func_0880B57C(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0xF0u, 0x0880B41Cu, 0x08969190u); }
void func_0880BCC8(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0xF0u, 0x0880BC34u, 0x08969190u); }
void func_0880D8FC(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0xF0u, 0x0880D6ACu, 0x08969190u); }
void func_0880FE94(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0xF0u, 0x0880FCD8u, 0x08969190u); }
void func_0881CD34(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x0881CBE8u, 0x08A76AB4u); }
void func_08824F70(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x18u, 0x088246C0u, 0x08A76AB4u); }
void func_0882D968(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x20u, 0x0882D838u, 0x08A2A218u); }
void func_088356C0(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x88u, 0x08835550u, 0x08A0FD20u); }
void func_08835CE0(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0xC0u, 0x08835978u, 0x08A76AB4u); }
void func_08837930(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x14u, 0x08837468u, 0x08A76AB4u); }
void func_0883A384(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x0883A244u, 0x08A76AB4u); }
void func_08843370(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08843230u, 0x08A76AB4u); }
void func_08844378(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08844238u, 0x08A76AB4u); }
void func_088454D4(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08845394u, 0x08A76AB4u); }
void func_08846274(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08846134u, 0x08A76AB4u); }
void func_08848C00(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08848B00u, 0x08A76AB4u); }
void func_0884CAB8(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x28u, 0x0884C4E4u, 0x08A76AB4u); }
void func_0884F4BC(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x0884F37Cu, 0x08A76AB4u); }
void func_08854CE4(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08854C74u, 0x08A76AB4u); }
void func_08858DD0(Runtime &rt, AllegrexContext &ctx) { allocate_construct_register(rt, ctx, 0x1Cu, 0x08858C90u, 0x08A76AB4u); }

// func_08874FE8 (a0 = out, a1 = value): func_08B62344(0x858) allocates the block, func_088765D4(block, a1) stores the
// value in it, and the block is written to *out afterwards; v0 is the constructor's answer.
void func_08874FE8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 out = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 block = call(rt, ctx, 0x08B62344u, {0x858u});
    (void)call(rt, ctx, 0x088765D4u, {block, value});
    put(rt, out, block);
}

// func_08886AB0 (a0 = object): func_0887E1E0(object) sets the base vtable, 0x08CC16E8 replaces it, func_08B62344(0x320)
// allocates an 0x320-byte sub-object initialised by func_08886814, and it is kept at +0xC; v0 is that call's.
void func_08886AB0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    (void)call(rt, ctx, 0x0887E1E0u, {self});
    put(rt, self, 0x08CC16E8u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x320u});
    (void)call(rt, ctx, 0x08886814u, {block});
    put(rt, self + 0xCu, block);
}
// func_08886AB0 with other constants:
void func_08824670(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    (void)call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBD458u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x30u});
    (void)call(rt, ctx, 0x0885C5C0u, {block});
    put(rt, self + 0x14u, block);
}

// func_088947F8 (a0 = object, a1 -> +0x54, a2 -> +0x58): func_08898EE8(object) builds the base and 0x08CC1EA0 replaces
// the vtable; v0 ends as that vtable.
void func_088947F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 at_54 = ctx.gpr[5];
    const u32 at_58 = ctx.gpr[6];
    (void)call(rt, ctx, 0x08898EE8u, {self});
    put(rt, self + 0x58u, at_58);
    put(rt, self, 0x08CC1EA0u);
    put(rt, self + 0x54u, at_54);
    ctx.gpr[2] = 0x08CC1EA0u;
}

// func_0891C528 (a0 = object): func_08926D60(object) touches the base vtable, 0x08CC5BF0 replaces it, func_08B62344(0xF0)
// allocates the member initialised by func_0891C35C and kept at +0x1F8; v0 is that call's.
void func_0891C528(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    (void)call(rt, ctx, 0x08926D60u, {self});
    put(rt, self, 0x08CC5BF0u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0xF0u});
    (void)call(rt, ctx, 0x0891C35Cu, {block});
    put(rt, self + 0x1F8u, block);
}

// func_08920418 (a0 = object, a2 -> +0xC, a3 -> +8): func_08925FE4(object, a1) stores the vtable and the inherited a1,
// then 0x08CC5FE0 replaces the vtable; v0 ends as that vtable.
void func_08920418(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 inherited = ctx.gpr[5];
    const u32 at_0c = ctx.gpr[6];
    const u32 at_08 = ctx.gpr[7];
    (void)call(rt, ctx, 0x08925FE4u, {self, inherited});
    put(rt, self + 8u, at_08);
    put(rt, self, 0x08CC5FE0u);
    put(rt, self + 0xCu, at_0c);
    ctx.gpr[2] = 0x08CC5FE0u;
}

// func_0892FF50 (a0 = object, a1 = value): the singleton from func_089363FC (it ignores a0) is asked through
// func_089364AC(singleton, a1, 0), which answers a pair in v0 / v1 (and leaves the same high half in a1, every exit of
// that callee copies a1 into v1), handed on to func_0892FCE0(object, a1, pair_lo, pair_hi).
void func_0892FF50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 singleton = call(rt, ctx, 0x089363FCu, {self});
    const GuestResult pair = call_guest(rt, ctx, 0x089364ACu, {singleton, value, 0u}, {});
    ctx.gpr[3] = pair.v1;
    (void)call(rt, ctx, 0x0892FCE0u, {self, pair.v1, pair.v0, pair.v1});
}

} // namespace
} // namespace new_batch_main_895
} // namespace gt::game

#define NEW895(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_895::name, gt::ReturnKind::kind)
NEW895(0x08A11E74u, func_08A11E74, Word);
NEW895(0x08A11EC0u, func_08A11EC0, Word);
NEW895(0x08A4FCBCu, func_08A4FCBC, Word);
NEW895(0x0880A4A4u, func_0880A4A4, Word);
NEW895(0x0880B57Cu, func_0880B57C, Word);
NEW895(0x0880BCC8u, func_0880BCC8, Word);
NEW895(0x0880D8FCu, func_0880D8FC, Word);
NEW895(0x0880FE94u, func_0880FE94, Word);
NEW895(0x0881CD34u, func_0881CD34, Word);
NEW895(0x08824F70u, func_08824F70, Word);
NEW895(0x0882D968u, func_0882D968, Word);
NEW895(0x088356C0u, func_088356C0, Word);
NEW895(0x08835CE0u, func_08835CE0, Word);
NEW895(0x08837930u, func_08837930, Word);
NEW895(0x0883A384u, func_0883A384, Word);
NEW895(0x08843370u, func_08843370, Word);
NEW895(0x08844378u, func_08844378, Word);
NEW895(0x088454D4u, func_088454D4, Word);
NEW895(0x08846274u, func_08846274, Word);
NEW895(0x08848C00u, func_08848C00, Word);
NEW895(0x0884CAB8u, func_0884CAB8, Word);
NEW895(0x0884F4BCu, func_0884F4BC, Word);
NEW895(0x08854CE4u, func_08854CE4, Word);
NEW895(0x08858DD0u, func_08858DD0, Word);
NEW895(0x08874FE8u, func_08874FE8, Word);
NEW895(0x08886AB0u, func_08886AB0, Word);
NEW895(0x08824670u, func_08824670, Word);
NEW895(0x088947F8u, func_088947F8, Word);
NEW895(0x0891C528u, func_0891C528, Word);
NEW895(0x08920418u, func_08920418, Word);
NEW895(0x0892FF50u, func_0892FF50, Word);
