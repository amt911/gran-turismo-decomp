// New batch main-3446 (draft, for the formal proof tools.equiv). Structured C from tools.disasm of each address.
// Skipped: 0x08B2E030 (reads v1 after the call: the callee's v1 is not returned by call()), 0x0890F838 (sets f12).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3446 {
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

// 0x08B1A890: loop: while (0x08B1A844() == 0) 0x08B2E064(); v0 = the last 0x08B1A844 answer.

// 0x08B193CC (a0 = object): a1 = 0x08B1935C(a0); tail 0x08B18C78(a0, a1).
void func_08B193CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08B1935Cu);
    }
    tail_call(ctx, 0x08B18C78u, {object, value});
}
// func_08B193CC with other constants:
void func_08B49540(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08B48BE4u);
    }
    tail_call(ctx, 0x08B49238u, {object, value});
}
// func_08B193CC with other constants:
void func_08B494D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08B48BE4u);
    }
    tail_call(ctx, 0x08B49238u, {object, value});
}

// 0x08AA5FA8 (a0 = object, a1 = byte): 0x08AA5D90(a0, a1 & 0xFF); v0 = object.
void func_08AA5FA8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 byte = ctx.gpr[5] & 0xFFu;
    call(rt, ctx, 0x08AA5D90u, {object, byte});
    ctx.gpr[2] = object;
}

// 0x08AB4B48 (a0, a1): when a0 != a1, 0x08A781D4(a0, a1); v0 = a0.
void func_08AB4B48(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    if (object != ctx.gpr[5]) call(rt, ctx, 0x08A781D4u);
    ctx.gpr[2] = object;
}

// 0x08B2BCA0 (a0 = object, a1): 0x08B344E0(a0, a1); 0x08B2BC5C(a0, a1); tail 0x08B3457C(a0, a1).
void func_08B2BCA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u);
        call(rt, ctx, 0x08B2BC5Cu, {object, second});
    }
    tail_call(ctx, 0x08B3457Cu, {object, second});
}

// 0x08AC1130 (a0..a2, a3, a4 = byte): 0x08AC1060(a0, a1, a2, &block, a4 & 0xFF) with block = {0, 0, 0, 0} (16 bytes at sp).

// 0x08AC1164 (t0 = source record, a0..a3, t1 = byte): copies the two words of the record into a local block with zeros
// after them and calls 0x08AC0F08(a0, a1, a2, a3, &block, t1 & 0xFF).
void func_08AC1164(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = ctx.gpr[8];
    const u32 flag = ctx.gpr[9] & 0xFFu;
    const u32 w1 = word(rt, source + 4u);
    const u32 w0 = word(rt, source);
    const u32 block = ctx.gpr[29];
    put(rt, block + 4u, w1);
    put(rt, block, w0);
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
    call(rt, ctx, 0x08AC0F08u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], block, flag});
}

// 0x08B0FBC8 (a0..a2, a3 = record, t0 = byte): copies the two words of the record into a local block and calls
// 0x08B0F840(a0, a1, a2, &block, t0 & 0xFF) with two zero words before them.
void func_08B0FBC8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = ctx.gpr[7];
    const u32 mode = ctx.gpr[8] & 0xFFu;
    const u32 w1 = word(rt, source + 4u);
    const u32 w0 = word(rt, source);
    const u32 block = ctx.gpr[29];
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, w0);
    put(rt, block + 0xCu, w1);
    call(rt, ctx, 0x08B0F840u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], block, mode});
}

// 0x08AA646C (a0 = object, a1 = out): 0x08AA643C(a0, a1); the halfword result goes to *a1; v0 = a0.
void func_08AA646C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 value = call(rt, ctx, 0x08AA643Cu);
    rt.memory().store16(out, static_cast<std::uint16_t>(value));
    ctx.gpr[2] = object;
}

// 0x08AA6538 (a0 = object, a1 = out): 0x08AA64DC(a0, a1); the byte result goes to *a1; v0 = a0.
void func_08AA6538(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 value = call(rt, ctx, 0x08AA64DCu);
    rt.memory().store8(out, static_cast<std::uint8_t>(value));
    ctx.gpr[2] = object;
}

// 0x0880BF34 (a0 = object): 0x08A5B9EC(object + 0x208); 0x088697E8(object + 0x30); 0x0880BEE8(object + 0x28); tail 0x08B28DC4(object).
void func_0880BF34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5B9ECu, {object + 0x208u});
        call(rt, ctx, 0x088697E8u, {object + 0x30u});
        call(rt, ctx, 0x0880BEE8u, {object + 0x28u});
    }
    tail_call(ctx, 0x08B28DC4u, {object});
}

// 0x08A31808 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A3171C(a0, a1).
void func_08A31808(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A3171Cu, {object, second});
}

// 0x08A59828 (a0, a1 = object): 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5973C(a0, a1).
void func_08A59828(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A52AB0u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A5973Cu, {object, second});
}

// 0x08AB182C (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08AB173C(a0, a1).
void func_08AB182C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08AB173Cu, {object, second});
}

// 0x08A21858 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A2176C(a0, a1).
void func_08A21858(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A2176Cu, {object, second});
}

// 0x08992860 (a0, a1 = object): 0x08A0D868(a0, 0x08CF6ED8); tail 0x08992754(a0, a1).
void func_08992860(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A0D868u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08992754u, {object, second});
}

// 0x089FF088 (a0, a1 = object): 0x08965854(a0, 0x08CF6ED8); tail 0x089FEFDC(a0, a1).
void func_089FF088(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08965854u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x089FEFDCu, {object, second});
}

// 0x089C5890 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x089C57A4(a0, a1).
void func_089C5890(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x089C57A4u, {object, second});
}

} // namespace
} // namespace new_batch_main_3446
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3446::name, gt::ReturnKind::kind)
NEWM(0x08B193CCu, func_08B193CC, Word);
NEWM(0x08B49540u, func_08B49540, Word);
NEWM(0x08B494D8u, func_08B494D8, Word);
NEWM(0x08AA5FA8u, func_08AA5FA8, Word);
NEWM(0x08AB4B48u, func_08AB4B48, Word);
NEWM(0x08B2BCA0u, func_08B2BCA0, Word);
NEWM(0x08AC1164u, func_08AC1164, Word);
NEWM(0x08B0FBC8u, func_08B0FBC8, Word);
NEWM(0x08AA646Cu, func_08AA646C, Word);
NEWM(0x08AA6538u, func_08AA6538, Word);
NEWM(0x0880BF34u, func_0880BF34, Word);
NEWM(0x08A31808u, func_08A31808, Word);
NEWM(0x08A59828u, func_08A59828, Word);
NEWM(0x08AB182Cu, func_08AB182C, Word);
NEWM(0x08A21858u, func_08A21858, Word);
NEWM(0x08992860u, func_08992860, Word);
NEWM(0x089FF088u, func_089FF088, Word);
NEWM(0x089C5890u, func_089C5890, Word);
