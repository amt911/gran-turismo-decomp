// New batch, main session 471: two functions drafted from `tools.disasm`, each replacing an earlier draft that never
// passed the gate.
//
//  - 0x08B7E8D8 (tzset): the TZ string parser. Sketched only in comments by main batch 131, never written. It reads the
//    string through 0x08B807B8, caches a copy, and parses "STD<offset>[DST[<offset>]][,rule[,rule]]" where a rule is
//    "Mm.w.d[/time]", "Jn[/time]" or "n[/time]".
//  - 0x08B907F8 (constructor): re-drafted from the new_batch_main_53_f15.cpp draft the gate rejected (RAM at self+0x8E and
//    +0x4626 differed, 818 bytes in all: the draft's `for (offset = 0x7C; offset <= 0x98; offset += 4)` loop cleared
//    +0x8C after it had been set to 0x00020000, and it wrote 80.0f where the asm's `lui $at, 0x4250` is 52.0f).
//
// Both leave v0 as the original does on every exit, including the exits whose delay-slot load overwrites it (a `blez`
// followed by `lw v0, 0xC($sp)`) and the empty lock/unlock stubs at 0x08B7E8C8 / 0x08B7E8D0, which never write v0.
// Neither is verified: the differential gate runs after this draft.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_471_f15 {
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

u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The TZ state the parser fills: two 0x1C-byte zone records from 0x08CE11FC (kind byte +0, the M rule's month / week /
// day at +4 / +8 / +0xC, the rule's seconds at +0x10), each record's +0x18 word the zone's offset in seconds, and the two
// name pointers at +0x3C / +0x40 of the block.
constexpr u32 kZoneRecords = 0x08CE11FCu;              // `addiu $v1, $s6, 0x4CFC` (also `[$s6 + 0x4CFC]`)
constexpr u32 kZoneRecord1 = kZoneRecords + 0x1Cu;     // the second record
constexpr u32 kZoneFirstText = kZoneRecords + 0x10u;   // `addiu $s2, $v0, 0x4D0C`: record 0 + 0x10
constexpr u32 kZoneStdOffset = kZoneRecords + 0x18u;   // `sw $t0, 0x18($v0)`
constexpr u32 kZoneDstOffset = kZoneRecords + 0x34u;   // `sw $a2, 0x34($v0)`
constexpr u32 kZoneStdName = 0x08CE1238u;              // `addiu $v0, $a1, 0x4D38`
constexpr u32 kZoneDstName = kZoneStdName + 4u;        // `sw $v0, 0x4($a0)`

// ---- 0x08B7E8D8: tzset ----------------------------------------------------------------------------------------------
//
// a0 is the tag 0x08B35DAC allocates the cached string with. The whole parse happens under the (empty) lock
// 0x08B7E8C8 / unlock 0x08B7E8D0 pair, which write nothing — so every path that ends in the unlock returns whatever v0
// held when the unlock was issued: the `lui` at 0x08B7EDB8 (0x08D70000) when there is no string, the `addiu` making
// 0x08CE1238 when the destination name fails to scan, and the comparison result on the normal path.

// ---- 0x08B907F8: constructor of a 0x46A8-byte object ---------------------------------------------------------------
//
// 0x08AD023C builds the base, then the two vtables (+0 and +0x64), the fixed words at +0x68..+0x8C, one member
// construction per sub-object, and the scalars between them. The two 0x1C38-byte units at +0x608 are built in a loop,
// four 8-byte records at +0x3FEC and four slot tables at +0x4260 clear in loops. The GCC 4.0.4 build keeps the
// uninitialised fields of the arithmetic structs at +0x3FEC/+0x4260 cleared with a fixed-step loop (`addiu`, `sw`,
// `bne`, delay `addiu`): four iterations there, and the two no-op `addiu` countdown loops after them touch nothing.
void func_08B907F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AD023Cu, {self});
    put(rt, self, 0x08CBF5E8u);
    put(rt, self + 0x64u, 0x08CBF654u);
    put(rt, self + 0x68u, 0x00996000u);
    put(rt, self + 0x6Cu, 0x00065800u);
    put(rt, self + 0x70u, 0x00010000u);
    put(rt, self + 0x74u, 0x80u);
    put(rt, self + 0x78u, 0x000F0000u);
    put(rt, self + 0x8Cu, 0x00020000u);
    put(rt, self + 0x7Cu, 0u);
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x90u, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x98u, 0u);
    put_byte(rt, self + 0x9Cu, 0u);  // the call's delay slot
    call(rt, ctx, 0x08B22A74u, {self + 0xA0u});
    call(rt, ctx, 0x0892BE4Cu, {self + 0xD8u});
    call(rt, ctx, 0x08B225C8u, {self + 0x340u});
    put(rt, self + 0x5A0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put_byte(rt, self + 0x5A8u, 0u);
    put_byte(rt, self + 0x5A9u, 0u);
    put_byte(rt, self + 0x5AAu, 0u);
    put(rt, self + 0x5ACu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put(rt, self + 0x5B8u, 0u);  // the call's delay slot
    call(rt, ctx, 0x08896CB0u, {self + 0x5BCu});
    call(rt, ctx, 0x089187BCu, {self + 0x5CCu});
    put(rt, self + 0x5F0u, 0u);
    put(rt, self + 0x5F4u, 0u);
    put(rt, self + 0x5F8u, 0u);
    put(rt, self + 0x5FCu, 0u);  // the call's delay slot
    call(rt, ctx, 0x08893A2Cu, {self + 0x600u});
    // Two 0x1C38-byte units, the second 0x1C38 bytes after the first (`s1 = 2`, `s0 += 0x1C38` in the loop's delay slot).
    for (u32 unit = 0u; unit < 2u; ++unit) call(rt, ctx, 0x0888AC24u, {self + 0x608u + unit * 0x1C38u});
    put(rt, self + 0x3E78u, 0u);
    put(rt, self + 0x3F50u, 0u);
    put(rt, self + 0x3F54u, 0u);  // the call's delay slot
    call(rt, ctx, 0x08865E94u, {self + 0x3F58u});
    call(rt, ctx, 0x08892A7Cu, {self + 0x3F80u});
    call(rt, ctx, 0x08894444u, {self + 0x3F88u});
    call(rt, ctx, 0x08893F7Cu, {self + 0x3F90u});
    put_byte(rt, self + 0x3FB9u, 1u);
    put(rt, self + 0x3FC8u, 1u);
    put_float(rt, self + 0x3FC4u, 1.0f);  // $f0 = 0x3F800000
    put_float(rt, self + 0x3FACu, 1.0f);
    put_float(rt, self + 0x3FB0u, 1.0f);
    put_float(rt, self + 0x3FBCu, 1.0f);
    put_float(rt, self + 0x3FC0u, 1.0f);
    put(rt, self + 0x3F98u, 0u);
    put(rt, self + 0x3F9Cu, 0u);
    put(rt, self + 0x3FA0u, 0u);
    put(rt, self + 0x3FA4u, 0u);
    put_byte(rt, self + 0x3FA8u, 0u);
    put(rt, self + 0x3FB4u, 0u);
    put_byte(rt, self + 0x3FB8u, 0u);
    put_byte(rt, self + 0x3FCCu, 0u);
    put(rt, self + 0x3FD0u, 0u);
    put_byte(rt, self + 0x3FD8u, 0u);
    put_byte(rt, self + 0x3FD9u, 0u);
    put_byte(rt, self + 0x3FDAu, 0u);
    put_byte(rt, self + 0x3FDBu, 0u);  // the call's delay slot
    call(rt, ctx, 0x08B04D98u, {self + 0x3FDCu, 0u, 0u, 0u});
    call(rt, ctx, 0x088FA158u, {self + 0x3FE4u, self + 0x3FDCu});
    // Four 8-byte records at +0x3FEC: `v1 = 3; v1--; sw 0(v0); sw 4(v0); bne v1, -1; addiu v0, v0, 8`.
    for (u32 record = 0u; record < 4u; ++record) {
        put(rt, self + 0x3FECu + record * 8u, 0u);
        put(rt, self + 0x3FECu + record * 8u + 4u, 0u);
    }
    put(rt, self + 0x400Cu, 0u);
    put(rt, self + 0x4010u, 0u);
    put_byte(rt, frame.at(0u), 0u);  // the call's delay slot
    call(rt, ctx, 0x08B8E4E0u, {self + 0x4014u, self + 0x4018u, frame.at(0u)});
    put_byte(rt, self + 0x4018u, 0u);
    put_byte(rt, self + 0x4019u, 0u);  // the call's delay slot
    call(rt, ctx, 0x08866388u, {self + 0x401Cu});
    // The two 3-word heads at +0x4270 / +0x427C (`$fp` / `$s7` in the asm).
    const u32 head0 = self + 0x4270u;
    const u32 head1 = self + 0x427Cu;
    put(rt, head0, 0u);
    put(rt, head0 + 4u, 0u);
    put(rt, head0 + 8u, 0u);
    put(rt, head1, 0u);
    put(rt, head1 + 4u, 0u);
    put(rt, head1 + 8u, 0u);
    // Two `addiu` countdown loops of three steps each (`v0 = 3`, `v0--` twice per test): they touch no memory.
    call(rt, ctx, 0x08B8ED84u, {self + 0x4490u});
    const u32 block = self + 0x44A0u;  // `v0 = $s6 + 0x44A0`, only the +4 / +8 words are cleared
    put(rt, block + 8u, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block, 0u);  // the call's delay slot
    call(rt, ctx, 0x08B8ED84u, {self + 0x44ACu});
    call(rt, ctx, 0x08B8ED84u, {self + 0x44BCu});
    call(rt, ctx, 0x08B8ED84u, {self + 0x44CCu});
    call(rt, ctx, 0x08B907C4u, {self + 0x44DCu});
    call(rt, ctx, 0x08B8ED84u, {self + 0x4508u});
    call(rt, ctx, 0x0890F1B0u, {self + 0x4518u});
    put(rt, self + 0x4524u, 0x08CD70F8u);
    const u32 holder = self + 0x4528u;  // `v1` / a0 in the asm
    put(rt, holder + 4u, 0u);
    put(rt, holder + 8u, 0u);
    put(rt, holder, 0u);  // the call's delay slot
    call(rt, ctx, 0x08B8EA8Cu, {self + 0x4528u, 8u});
    put(rt, self + 0x4534u, 0x08CBF440u);
    call(rt, ctx, 0x08889A14u, {self + 0x4538u, self + 0x4534u});
    put(rt, self + 0x4554u, 0x08CBF4B8u);
    put(rt, self + 0x4558u, 0x08CBF4E8u);
    call(rt, ctx, 0x08888370u, {self + 0x455Cu, self + 0x4554u, self + 0x4558u, self + 0x4540u});
    call(rt, ctx, 0x0888A600u, {self + 0x4584u});
    const u32 names = self + 0x458Cu;  // `$s1`: +4 / +8 / +0xC are its three words
    put(rt, names + 8u, 0x08CC4250u);
    put(rt, names + 0xCu, 0x08CC4264u);
    put(rt, names + 4u, 0u);
    put(rt, names, 0x08CC4200u);
    put(rt, self + 0x459Cu, 0u);
    put(rt, self + 0x45A0u, 0u);  // the call's delay slot
    call(rt, ctx, 0x088F2AF8u, {self + 0x45A4u});
    call(rt, ctx, 0x088F9970u, {self + 0x45B4u, self + 0x4598u});
    call(rt, ctx, 0x088F2728u, {self + 0x45C4u});
    put(rt, self + 0x45D4u, 0x08CC3660u);
    put(rt, self + 0x45D8u, 0u);  // the call's delay slot
    call(rt, ctx, 0x089170E0u, {self + 0x45DCu, 1u});
    put_byte(rt, self + 0x4620u, 1u);
    put_float(rt, self + 0x4624u, 52.0f);  // `lui $at, 0x4250`: 0x42500000, not 80
    put(rt, self + 0x462Cu, 0x3FE38E39u);  // `lui $at, 0x3FE3; ori $at, 0x8E39`, 1.7777778f
    put(rt, self + 0x4658u, 0x08CC6838u);
    put_byte(rt, self + 0x45F8u, 0u);
    put_byte(rt, self + 0x45F9u, 0u);
    put_byte(rt, self + 0x45FAu, 0u);
    put(rt, self + 0x460Cu, 0u);
    put(rt, self + 0x4610u, 0u);
    put(rt, self + 0x4614u, 0u);
    put_byte(rt, self + 0x4618u, 0u);
    put(rt, self + 0x461Cu, 0u);
    put_byte(rt, self + 0x4628u, 0u);
    put(rt, self + 0x4630u, 0u);
    put(rt, self + 0x4634u, 0u);
    put(rt, self + 0x4638u, 0u);
    put_byte(rt, self + 0x463Cu, 0u);
    put(rt, self + 0x4640u, 0u);
    put(rt, self + 0x4644u, 0u);
    put(rt, self + 0x4648u, 0u);
    put(rt, self + 0x464Cu, 0u);
    put_byte(rt, self + 0x4650u, 0u);
    put_byte(rt, self + 0x4651u, 0u);
    put_byte(rt, self + 0x4652u, 0u);
    put_byte(rt, self + 0x4653u, 0u);
    put_byte(rt, self + 0x4654u, 0u);
    put(rt, self + 0x465Cu, 0u);
    put(rt, self + 0x4660u, 0u);
    put(rt, self + 0x4664u, 0u);
    put(rt, self + 0x4668u, 0u);  // the call's delay slot
    call(rt, ctx, 0x08B28DCCu, {self + 0x4670u});
    put(rt, self + 0x4658u, 0x08CC6850u);
    put(rt, self + 0x4698u, 0u);
    put(rt, self + 0x469Cu, 0u);
    put(rt, self + 0x46A4u, 0u);  // the call's delay slot
    call(rt, ctx, 0x08889BB4u, {self + 0x4584u, self + 0x4594u});
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, self + 0x458Cu});
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, self + 0x4538u});
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, self + 0x45B4u});
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, self + 0x45A4u});
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, self + 0x45C4u});
    // The four scheduler sources: each result is appended to the list at +0x4584 (`a1 = v0` before the call).
    call(rt, ctx, 0x088CBFD4u);
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, ctx.gpr[2]});
    call(rt, ctx, 0x088CA548u);
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, ctx.gpr[2]});
    call(rt, ctx, 0x088C7F64u);
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, ctx.gpr[2]});
    call(rt, ctx, 0x08916474u);
    call(rt, ctx, 0x08889D4Cu, {self + 0x4584u, ctx.gpr[2]});
    call(rt, ctx, 0x08B36018u, {self + 0x4120u, 0u, 0x140u});
    put_byte(rt, self + 0x45FBu, 0u);
    // The four slots at +0x4260 and the parallel halfword / byte tables at +0x3E7C, +0x3E84 (-1) and +0x3E8C:
    // `a1++; sw 0(a0); a0 += 4; sh 0(+0x3E7C); sh -1(+0x3E84); v0 += 2; sb 0(+0x3E8C); bne a1, 4; v1 += 1`.
    for (u32 index = 0u; index < 4u; ++index) {
        put(rt, self + 0x4260u + 4u * index, 0u);
        put_half(rt, self + 0x3E7Cu + 2u * index, 0u);
        put_half(rt, self + 0x3E84u + 2u * index, 0xFFFFFFFFu);  // the asm's `addiu $a3, $zero, -1`
        put_byte(rt, self + 0x3E8Cu + index, 0u);
    }
    // The loop above leaves a1 = 4 (its counter), a2 = 4 and a3 = -1 live into this call (asm: `addu $a0, $s6`, delay slot).
    call(rt, ctx, 0x0885DD70u, {self, 4u, 4u, 0xFFFFFFFFu});
    call(rt, ctx, 0x08B8E998u, {self + 0x4270u, 4u});
    call(rt, ctx, 0x08B8E998u, {self + 0x427Cu, 4u});
}

} // namespace
} // namespace new_batch_main_471_f15
} // namespace gt::game

#define NEW_MAIN471(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_471_f15::name, gt::ReturnKind::kind)
NEW_MAIN471(0x08B907F8u, func_08B907F8, Word);
