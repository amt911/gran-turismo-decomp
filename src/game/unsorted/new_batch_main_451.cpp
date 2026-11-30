// New batch, main session 451: functions the recompiler emitted that no file had decompiled (or that an earlier draft
// mismatched), written by hand as structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage)
// and the synthetic cases are run by the verifier, not here.
//
// Conventions as in new_batch_3 and hot_batch_102: `call_set` writes the argument registers the original sets before the
// `jal` (a0-a3, t0-t3 in order); a delay slot runs BEFORE the call it belongs to; the delay slot of a `beql` / `bnel`
// only runs when the branch is taken, a plain branch's on both paths. v0 is left as the original leaves it on every exit
// path (including a branch's delay-slot constant). The dead stack is not reproduced; the frames callees read or write
// are (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_451 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees, and a callee that sets no v0 hands the previous one on (call_guest starts it with the caller's v0).
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result.v0;
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
inline u32 sext16(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A `sw` copy of `bytes` bytes (the original copies them in 0x10-byte groups).
void copy_block(Runtime &rt, u32 source, u32 destination, u32 bytes) {
    for (u32 i = 0u; i != bytes; i += 4u) put(rt, destination + i, word(rt, source + i));
}

// --- 0x08995F54 -------------------------------------------------------------------------------------------------------
// (a0 = request, a1 = id): request 1 with id 0xFFFF runs the module's registration chain (0x08B28DCC, 0x08A92114 with
// six arguments, 0x08B2095C, 0x0897D534 and seven 0x08BF0BD4 entries whose two-word payloads come from the table at
// 0x08C8C220 going down by 8 into the frame at +0x30 going down by 8). Request 0 with id 0xFFFF tail-calls
// 0x08B28DC4(0x08CF4598). Every other combination returns v0 = 0xFFFF (the `ori` in the delay slot of the test runs on
// both paths); after the chain v0 is the last call's result.

// --- 0x08936A00 -------------------------------------------------------------------------------------------------------
// (self, name): index = the first of the nine names at 0x08CDDE0C that 0x08B35FD8(name, name[i]) matches (0 when none
// does); when it differs from self[8] the entry is stored and the list is rebuilt through the string builder in the
// frame: 0x08B7BB6C(sp, self + 0xC), then the entry's two names (0x08CDDE40 + 4 * i and 0x08CDDE0C + 4 * self[8]) and a
// label word, then 0x08938B0C(self + 0x13C + 4 * i, sp, its +4, its +8) for the 0x2C table entries whose 0x08936498(self,
// i) is not zero. When the byte at 0x08CDDEF0 is not ',' the same runs for that byte and then for the characters of the
// string at 0x08CDDEF1 up to the first ',', with the object at self + 0x8C + 4 * index and 0x08937F60. The last entry is
// always self[0x1F0] with 0x08937CA0; v0 = that call's result, or 0 when the index did not change.

// --- 0x0896108C -------------------------------------------------------------------------------------------------------
// (self, element): inserts the 0x30-byte element into the pointer list self (the array pointer at +0, the used count at
// +4, the size at +8) ordered by the float at +0xC of every element. The element's content is copied into an element
// slot the insertion frees, the pointers between the slot and the end move one place; with no free slot (the array full)
// the pointers from the front rotate instead, so the first slot takes the element. v0 is the new size (+1 path) or the
// last word the copy loaded (the rotating paths), and 0 for a front insert into a full array (which writes nothing).

// --- 0x08959C9C -------------------------------------------------------------------------------------------------------
// (a0 = the two words 0x08959180 takes, a1 = the packet whose first word is its id, a2 = the new id): an id of 0 or -1
// is ignored (v0 = 1). 0x08959180(a0[0], byte of a0[8]) gives the record; when the record's id at +4 already is the
// packet's, nothing else happens (v0 = that id). Otherwise the record's blobs move (its +0x38 to +0x70, its +4 block to
// +0x3C with its +0x34 after it), the packet's 0x30-byte block lands at +4 with its +0x30 word at +0x34, +0x38 = the new
// id and a -1 id at +0 is replaced. The state at +0xA0 then selects: 0 returns -1, 3 returns 1, 1 stores 2 and returns
// 2; anything else accumulates the deltas at +0xA4..+0xD0 (the counters past 0x258 / 0x5DC / 0x708 included), stores the
// count + 1 at +0xA4 and the delta at +0xCC, and returns the count + 1.

// --- 0x08860890 -------------------------------------------------------------------------------------------------------
// (self): walks the four slots k = 0..3 of the records at self + 0x4120 (0x50 bytes each, `slot`); nothing happens and
// v0 = 0 when self[0x3F50] is null, v0 = 4 at the end. A slot whose byte at +0x18 is set: `a` = 0x088F8A14(self[0x5B4], k)
// and, unless it is -1 or already the slot's +0x24, 0x08860664(self, k, a). A slot whose byte is clear: the entry
// `entry` = self[0x3F50][0] + 392 * (signed halfword at +0x1E); with its byte +0x1A set, two rounds j = 0, 1 over the
// words entry[0x44 + 4j] — a word that is -1 or k, or whose 0x088DC90C(self[0x5AC], word) is not 3, is skipped; else
// 0x08860740(self, k, 0) for the round the slot's +0x24 names, 0x0885D9C8(entry, j), then the frame's two 0x30-byte
// buffers are built (0x088A79AC(sp, 0), 0x08897B8C on +0x40 and +0x70), 0x08866510(slot[0x44], slot[0x48], sp+8, sp,
// sp+0x40), the byte sp[8 + j + 0x20] = 0xFF, 0x088661B8(..., signed byte sp[0x12], sp+0x40), the buffers are released
// (0x088978B4 on +0x70 and +0x40) and 0x088A7548(sp). Then the halfword self[0x3E84 + 2k] != -1 gives
// 0x088D69D0(self[0x5AC], k, halfword, 1) and the halfword becomes -1, and the byte self[0x3E8C + k] != 0 gives
// 0x088DA550(self[0x5AC], k, word(entry + 4 * slot[0x24] + 0x44), slot[0x24]) and the byte becomes 0.
} // namespace
} // namespace new_batch_main_451
} // namespace gt::game

#define MAIN451(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_451::name, gt::ReturnKind::kind)
