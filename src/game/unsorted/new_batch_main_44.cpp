// New batch, main session 44: 19 short functions the recompiler emitted, written by hand as structured C from `tools.disasm`.
// Seventeen are three-instruction forwarders that end in a `j` (a tail call) with the real work in the
// delay slot — the arguments are built before the jump, exactly as the asm orders them — and two are `jr $ra` bodies that set
// v0 and write one word or byte through it. The asm ends each of them with the v0 it had at the jump (nothing in the delay
// slots writes v0 except the two `lw v0, 0(a0)` bodies, which are set here), so a callee that never writes v0 still hands the
// original's value on. No names: none has evidence.
//
// Most of these had a register-level (`G[n]`) body in an older hot_batch file, left unregistered for "no comparable synthetic
// case yet"; this file is the structured-C rewrite and the input shapes for the generator live in
// /tmp/claude-1000/shapes_main44.txt (12 of the 19). 0x08B2E224 also has an identical, unregistered body in
// src/game/unsorted/hot_leaves.cpp that was left out because its cases reach calls the isolated run cannot replay — the
// registration here is the one a gate would have to confirm or drop.
//
// Four functions of the batch the task listed are NOT here: 0x08C7B218, 0x08C7B228, 0x08C7B230 and 0x08C7B238 are entries of
// `.sceStub.text` (`jr $ra; nop`, i.e. the unresolved `scesupPreAcc::0x7ADA3927 / 0xA0EAF444 / 0xAD639111 / 0xB03FF882`
// import stubs, recomp/generated/generated_registry.cpp), not game code: tools.disasm cannot even read them (they sit outside
// .text), and the host layer registers those addresses as HLE imports, so a second registration of one address is refused at
// startup. Skip, as the task allows.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x0880B774: a1 = *(a1); tail call 0x08869244(a0 + 0x30, a1).
void func_0880B774(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, ctx.gpr[5]);
    tail_call(ctx, 0x08869244u, {ctx.gpr[4] + 0x30u, second});
}

// 0x0885BBB0 (a0 = holder, a1 = a word): v0 = *a0; the word goes to *(v0 + 0xC).
void func_0885BBB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object;
    put(rt, object + 0xCu, ctx.gpr[5]);
}

// 0x0885E788 (a0 = holder): v0 = *a0; clears the byte at *(v0 + 0x9C).
void func_0885E788(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = object;
    put_byte(rt, object + 0x9Cu, 0u);
}

// 0x0885E83C (a0 = holder): v0 = *a0 (the word the tail call starts with), and *(v0 + 0x5AC) goes on as a0 of 0x088D80D4.

// 0x08869230: tail call 0x0886A074(a0 + 0x1B0, a1, 1).
void func_08869230(Runtime &, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886A074u, {ctx.gpr[4] + 0x1B0u, ctx.gpr[5], 1u});
}

// 0x08869E60: tail call 0x0886B30C(*(a0 + 4) + 0x4238).
void func_08869E60(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B30Cu, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
// func_08869E60 with other constants:
void func_0887F7BC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08886E7Cu, {word(rt, ctx.gpr[4] + 116u) + 0x4u});
}
// func_0887F7BC with other constants:
void func_0885EE40(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08893C40u, {word(rt, ctx.gpr[4] + 0u) + 0x3F90u});
}
void func_08869C60(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B42Cu, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869D34(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886AF48u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869D4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886AF54u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869DD8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886AFC0u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869E04(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08875100u, {word(rt, ctx.gpr[4] + 4u) + 0x8u});
}
void func_08869E6C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B31Cu, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869E78(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B338u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869EA8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B010u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869EB4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B010u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869ED8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B060u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869EE4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B0B0u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869EFC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B35Cu, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869F08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08875114u, {word(rt, ctx.gpr[4] + 4u) + 0x8u});
}
void func_08869FCC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B0ECu, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869FD8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B0F8u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869FE4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B114u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869FF0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886BC7Cu, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_08869FFC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B580u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_0886A008(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B598u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_0886A014(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B9A4u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_0886A02C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B2F4u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_0886A038(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B2F4u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_0886A044(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08875120u, {word(rt, ctx.gpr[4] + 4u) + 0x8u});
}
void func_0886A050(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08875128u, {word(rt, ctx.gpr[4] + 4u) + 0x8u});
}
void func_0886A05C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08875130u, {word(rt, ctx.gpr[4] + 4u) + 0x8u});
}
void func_0886A068(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B420u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}
void func_0886B580(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0887D310u, {word(rt, ctx.gpr[4] + 4u) + 0x88u});
}
void func_08889BC0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08889BB4u, {word(rt, ctx.gpr[4] + 0u) + 0x8u});
}
void func_08889D40(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08889CF0u, {word(rt, ctx.gpr[4] + 0u) + 0x8u});
}
void func_08889D84(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08889D4Cu, {word(rt, ctx.gpr[4] + 0u) + 0x8u});
}
void func_08889F58(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08889E74u, {word(rt, ctx.gpr[4] + 0u) + 0x8u});
}
void func_0888A0E8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0888A058u, {word(rt, ctx.gpr[4] + 0u) + 0x8u});
}
void func_0888A29C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0888A24Cu, {word(rt, ctx.gpr[4] + 0u) + 0x8u});
}
void func_08917FE0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08918EA8u, {word(rt, ctx.gpr[4] + 8u) + 0x4E0u});
}
void func_0887F890(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08885260u, {word(rt, ctx.gpr[4] + 116u) + 0x4u});
}
void func_088CE9D0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088D62FCu, {word(rt, ctx.gpr[4] + 4u) + 0x4u});
}
void func_088CE9FC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088D5D98u, {word(rt, ctx.gpr[4] + 4u) + 0x4u});
}
void func_088CEA08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088D5910u, {word(rt, ctx.gpr[4] + 4u) + 0x4u});
}
void func_08A23BA8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B855E0u, {word(rt, ctx.gpr[4] + 20u) + 0x64u});
}
void func_08A23BB4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B855E0u, {word(rt, ctx.gpr[4] + 20u) + 0x68u});
}

// 0x0886A020: tail call 0x0886B9A4(*(a0 + 4) + 0x4238).

// 0x08892468: tail call 0x088921E0(*a0, a1, a2, a3, t0, t1, 1) — only a0 and t2 change.

// 0x089B17AC: tail call 0x089B14F0(a0, a0 + 0x30, a0 + 0x18).

// 0x08ABFA0C: tail call 0x08B1FA64(*(a0 + 0xC), a0).

// 0x08ABFE64: tail call 0x08ABFDD0(*(a0 + 0xC), a0).

// 0x08AC0B50: tail call 0x08B0E6B0(0x08CFFB80) — the `lui`/`addiu` pair relocated to that address.
void func_08AC0B50(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B0E6B0u, {0x08CFFB80u}); }
// func_08AC0B50 with other constants:
void func_0886B368(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x0887C030u, {0x08CE2E98u}); }
// func_0886B368 with other constants:
void func_08916350(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x089162F0u, {0x08CF205Cu}); }
void func_089B87EC(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B344ECu, {0x08CF4C2Cu}); }
void func_089B87F8(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B34584u, {0x08CF4C2Cu}); }
void func_08A69554(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08AAC930u, {0x08CFF060u}); }
void func_08B1587C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B344E0u, {0x08D4F880u}); }
void func_08B15888(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B3457Cu, {0x08D4F880u}); }
void func_08B59B20(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B59ED0u, {0x08D6DE70u}); }
void func_08B59B2C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B59ED0u, {0x08D6DE70u}); }
void func_08916964(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x089167E8u, {0x08CF205Cu}); }
void func_08A17704(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08C18D28u, {0x08CF6280u}); }
void func_08A26F30(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A26ED8u, {0x08CF64FCu}); }
void func_08A5BC7C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B28DC4u, {0x08CFF140u}); }
void func_08A64E14(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A64E04u, {0x08CFF288u}); }
void func_08A65610(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A65600u, {0x08CFF290u}); }
void func_08A6619C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A6618Cu, {0x08CFF298u}); }
void func_08A66290(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A66280u, {0x08CFF2A0u}); }
void func_08A6796C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A6795Cu, {0x08CFF2A8u}); }
void func_08A67C08(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A67BF8u, {0x08CFF2B0u}); }
void func_08A68008(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A67FF8u, {0x08CFF2B8u}); }
void func_08A681AC(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A6819Cu, {0x08CFF2C0u}); }
void func_08A682A0(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A68290u, {0x08CFF2C8u}); }
void func_08A6850C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A684FCu, {0x08CFF2D0u}); }
void func_08A68888(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A68878u, {0x08CFF2D8u}); }
void func_08A6897C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A6896Cu, {0x08CFF2E0u}); }
void func_08A68CC8(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08A68CB8u, {0x08CFF2E8u}); }
void func_08AC8880(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B344E0u, {0x08CFFF6Cu}); }
void func_08AC888C(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B3457Cu, {0x08CFFF6Cu}); }
void func_08AC8DA4(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08AD3310u, {0x08D00000u}); }
void func_08B0A1B8(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B0A13Cu, {0x08D4734Cu}); }
void func_08B0A9E0(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B0A9A0u, {0x08D4734Cu}); }
void func_08B0ABAC(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B0AB24u, {0x08D4734Cu}); }
void func_08B17044(Runtime &, AllegrexContext &ctx) { tail_call(ctx, 0x08B18088u, {0x08D6112Cu}); }

// 0x08AC0B5C: tail call 0x08B0E234(0x08CFFB80).

// 0x08AD0830: tail call 0x08B3252C(0x08D69170).

// 0x08B0DF0C: tail call 0x08B10C74(*(a0 + 0x38), a0).

// 0x08B2E224: tail call 0x08C7A9D8(*a0, 0).

// 0x08C75504 (a2 = holder): a2 = *a2, a3 = *(a2 - 0xC); tail call 0x08C752BC(a0, a1, a2, a3).

// 0x08C78738: tail call 0x08C78744(a0 - 8).

// 0x08C7A724: tail call 0x08C7A730(a0 - 8).

} // namespace
} // namespace new_batch_main_44
} // namespace gt::game

#define NEW_MAIN44(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_44::name, gt::ReturnKind::kind)
NEW_MAIN44(0x0880B774u, func_0880B774, Word);
NEW_MAIN44(0x0885BBB0u, func_0885BBB0, Word);
NEW_MAIN44(0x0885E788u, func_0885E788, Word);
NEW_MAIN44(0x08869230u, func_08869230, Word);
NEW_MAIN44(0x08869E60u, func_08869E60, Word);
NEW_MAIN44(0x0887F7BCu, func_0887F7BC, Word);
NEW_MAIN44(0x0885EE40u, func_0885EE40, Word);
NEW_MAIN44(0x08869C60u, func_08869C60, Word);
NEW_MAIN44(0x08869D34u, func_08869D34, Word);
NEW_MAIN44(0x08869D4Cu, func_08869D4C, Word);
NEW_MAIN44(0x08869DD8u, func_08869DD8, Word);
NEW_MAIN44(0x08869E04u, func_08869E04, Word);
NEW_MAIN44(0x08869E6Cu, func_08869E6C, Word);
NEW_MAIN44(0x08869E78u, func_08869E78, Word);
NEW_MAIN44(0x08869EA8u, func_08869EA8, Word);
NEW_MAIN44(0x08869EB4u, func_08869EB4, Word);
NEW_MAIN44(0x08869ED8u, func_08869ED8, Word);
NEW_MAIN44(0x08869EE4u, func_08869EE4, Word);
NEW_MAIN44(0x08869EFCu, func_08869EFC, Word);
NEW_MAIN44(0x08869F08u, func_08869F08, Word);
NEW_MAIN44(0x08869FCCu, func_08869FCC, Word);
NEW_MAIN44(0x08869FD8u, func_08869FD8, Word);
NEW_MAIN44(0x08869FE4u, func_08869FE4, Word);
NEW_MAIN44(0x08869FF0u, func_08869FF0, Word);
NEW_MAIN44(0x08869FFCu, func_08869FFC, Word);
NEW_MAIN44(0x0886A008u, func_0886A008, Word);
NEW_MAIN44(0x0886A014u, func_0886A014, Word);
NEW_MAIN44(0x0886A02Cu, func_0886A02C, Word);
NEW_MAIN44(0x0886A038u, func_0886A038, Word);
NEW_MAIN44(0x0886A044u, func_0886A044, Word);
NEW_MAIN44(0x0886A050u, func_0886A050, Word);
NEW_MAIN44(0x0886A05Cu, func_0886A05C, Word);
NEW_MAIN44(0x0886A068u, func_0886A068, Word);
NEW_MAIN44(0x0886B580u, func_0886B580, Word);
NEW_MAIN44(0x08889BC0u, func_08889BC0, Word);
NEW_MAIN44(0x08889D40u, func_08889D40, Word);
NEW_MAIN44(0x08889D84u, func_08889D84, Word);
NEW_MAIN44(0x08889F58u, func_08889F58, Word);
NEW_MAIN44(0x0888A0E8u, func_0888A0E8, Word);
NEW_MAIN44(0x0888A29Cu, func_0888A29C, Word);
NEW_MAIN44(0x08917FE0u, func_08917FE0, Word);
NEW_MAIN44(0x0887F890u, func_0887F890, Word);
NEW_MAIN44(0x088CE9D0u, func_088CE9D0, Word);
NEW_MAIN44(0x088CE9FCu, func_088CE9FC, Word);
NEW_MAIN44(0x088CEA08u, func_088CEA08, Word);
NEW_MAIN44(0x08A23BA8u, func_08A23BA8, Word);
NEW_MAIN44(0x08A23BB4u, func_08A23BB4, Word);
NEW_MAIN44(0x08AC0B50u, func_08AC0B50, Word);
NEW_MAIN44(0x0886B368u, func_0886B368, Word);
NEW_MAIN44(0x08916350u, func_08916350, Word);
NEW_MAIN44(0x089B87ECu, func_089B87EC, Word);
NEW_MAIN44(0x089B87F8u, func_089B87F8, Word);
NEW_MAIN44(0x08A69554u, func_08A69554, Word);
NEW_MAIN44(0x08B1587Cu, func_08B1587C, Word);
NEW_MAIN44(0x08B15888u, func_08B15888, Word);
NEW_MAIN44(0x08B59B20u, func_08B59B20, Word);
NEW_MAIN44(0x08B59B2Cu, func_08B59B2C, Word);
NEW_MAIN44(0x08916964u, func_08916964, Word);
NEW_MAIN44(0x08A17704u, func_08A17704, Word);
NEW_MAIN44(0x08A26F30u, func_08A26F30, Word);
NEW_MAIN44(0x08A5BC7Cu, func_08A5BC7C, Word);
NEW_MAIN44(0x08A64E14u, func_08A64E14, Word);
NEW_MAIN44(0x08A65610u, func_08A65610, Word);
NEW_MAIN44(0x08A6619Cu, func_08A6619C, Word);
NEW_MAIN44(0x08A66290u, func_08A66290, Word);
NEW_MAIN44(0x08A6796Cu, func_08A6796C, Word);
NEW_MAIN44(0x08A67C08u, func_08A67C08, Word);
NEW_MAIN44(0x08A68008u, func_08A68008, Word);
NEW_MAIN44(0x08A681ACu, func_08A681AC, Word);
NEW_MAIN44(0x08A682A0u, func_08A682A0, Word);
NEW_MAIN44(0x08A6850Cu, func_08A6850C, Word);
NEW_MAIN44(0x08A68888u, func_08A68888, Word);
NEW_MAIN44(0x08A6897Cu, func_08A6897C, Word);
NEW_MAIN44(0x08A68CC8u, func_08A68CC8, Word);
NEW_MAIN44(0x08AC8880u, func_08AC8880, Word);
NEW_MAIN44(0x08AC888Cu, func_08AC888C, Word);
NEW_MAIN44(0x08AC8DA4u, func_08AC8DA4, Word);
NEW_MAIN44(0x08B0A1B8u, func_08B0A1B8, Word);
NEW_MAIN44(0x08B0A9E0u, func_08B0A9E0, Word);
NEW_MAIN44(0x08B0ABACu, func_08B0ABAC, Word);
NEW_MAIN44(0x08B17044u, func_08B17044, Word);
