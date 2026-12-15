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

} // namespace
} // namespace new_batch_main_471_f15
} // namespace gt::game

#define NEW_MAIN471(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_471_f15::name, gt::ReturnKind::kind)
