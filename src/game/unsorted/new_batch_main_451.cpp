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
void func_08995F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    if (request != 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (request == 0u && id == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CF4598u});
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (id != 0xFFFFu) return;
    (void)call_set(rt, ctx, 0x08B28DCCu, {0x08CF4598u});
    (void)call_set(rt, ctx, 0x08A92114u,
                   {0x08CF4504u, 0x08CA42E8u, 0x190u, 0x08995C80u, 0x08999208u, 0x08995CA4u});
    (void)call_set(rt, ctx, 0x08B2095Cu, {0x08CF4590u, 0x08C8C1C4u, 4u});
    (void)call_set(rt, ctx, 0x0897D534u, {0x08CF44F4u, 0x08CA42E8u, 0x0899794Cu, 0x08997908u});
    static constexpr u32 kTargets[7] = {0x08CF4580u, 0x08CF4570u, 0x08CF4560u, 0x08CF4550u,
                                        0x08CF4540u, 0x08CF4530u, 0x08CF4520u};
    static constexpr u32 kNames[7] = {0x08CA42F4u, 0x08CA4300u, 0x08CA4314u, 0x08CA4328u,
                                      0x08CA433Cu, 0x08CA434Cu, 0x08CA435Cu};
    for (u32 i = 0u; i != 7u; ++i) {  // seven 0x08BF0BD4 entries, frame slots +0x30, +0x28, ... +0
        const u32 source = 0x08C8C1F0u + 8u * (6u - i);
        put(rt, frame.at(0x30u - 8u * i), word(rt, source));
        put(rt, frame.at(0x34u - 8u * i), word(rt, source + 4u));
        (void)call_set(rt, ctx, 0x08BF0BD4u, {kTargets[i], kNames[i], frame.at(0x30u - 8u * i), 0x08CF44F4u});
    }
}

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
void func_08959C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 packet = ctx.gpr[5];
    const u32 id = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 packet_id = word(rt, packet);
    if (packet_id + 1u < 2u) {  // 0 or -1
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 record = call_set(rt, ctx, 0x08959180u, {word(rt, owner), byte_u(rt, word(rt, owner + 8u))});
    const u32 current_id = word(rt, packet);  // the original reloads the packet's first word for the compare
    ctx.gpr[2] = current_id;
    if (word(rt, record + 4u) == current_id) return;
    put(rt, record + 0x70u, word(rt, record + 0x38u));
    copy_block(rt, record + 4u, record + 0x3Cu, 0x30u);
    put(rt, record + 0x3Cu + 0x30u, word(rt, record + 0x34u));
    put(rt, record + 0x38u, id);
    copy_block(rt, packet, record + 4u, 0x30u);
    put(rt, record + 0x34u, word(rt, packet + 0x30u));
    if (word(rt, record) == 0xFFFFFFFFu) put(rt, record, id);
    const u32 state = word(rt, record + 0xA0u);
    if (state == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (state == 3u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (state == 1u) {
        put(rt, record + 0xA0u, 2u);
        ctx.gpr[2] = 2u;
        return;
    }
    const u32 first = word(rt, record + 4u);
    const u32 limit = word(rt, record + 0x3Cu);
    u32 left;
    if (signed_of(first) < signed_of(limit)) {
        const u32 available = word(rt, record + 0x38u);
        const u32 earlier = word(rt, record + 0x70u);
        if (signed_of(available) > 0 && signed_of(earlier) > 0 && signed_of(first) > 0 && signed_of(limit) > 0)
            put(rt, record + 0xA8u, word(rt, record + 0xA8u) + 1u);
        left = available - earlier;
    } else {
        left = word(rt, record + 0x38u) - word(rt, record + 0x70u);
    }
    if (signed_of(left) < 0) left = 0u;
    put(rt, record + 0xACu, word(rt, record + 0xACu) + left);
    if (signed_of(word(rt, record + 0xB0u)) < signed_of(left)) put(rt, record + 0xB0u, left);
    if (signed_of(left) >= 0x258) put(rt, record + 0xB4u, word(rt, record + 0xB4u) + 1u);
    u32 delta = id - first;
    if (signed_of(delta) < 0) delta = 0u;
    put(rt, record + 0xB8u, word(rt, record + 0xB8u) + delta);
    if (signed_of(word(rt, record + 0xBCu)) < signed_of(delta)) put(rt, record + 0xBCu, delta);
    if (signed_of(delta) >= 0x5DC) put(rt, record + 0xC0u, word(rt, record + 0xC0u) + 1u);
    const u32 count = word(rt, record + 0xA4u);
    if (count != 0u) {
        const u32 previous = word(rt, record + 0xCCu);
        put(rt, record + 0xC4u, word(rt, record + 0xC4u) + previous);
        if (signed_of(word(rt, record + 0xC8u)) < signed_of(previous)) put(rt, record + 0xC8u, previous);
        if (signed_of(previous) >= 0x708) put(rt, record + 0xD0u, word(rt, record + 0xD0u) + 1u);
    }
    put(rt, record + 0xA4u, count + 1u);
    put(rt, record + 0xCCu, delta);
    ctx.gpr[2] = count + 1u;
}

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
void func_08860890(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xD0u);
    if (word(rt, self + 0x3F50u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (u32 k = 0u; k != 4u; ++k) {
        const u32 slot = self + 0x4120u + 0x50u * k;
        if (byte_u(rt, slot + 0x18u) != 0u) {
            const u32 found = call_set(rt, ctx, 0x088F8A14u, {word(rt, self + 0x5B4u), k});
            if (found != 0xFFFFFFFFu && found != word(rt, slot + 0x24u))
                (void)call_set(rt, ctx, 0x08860664u, {self, k, found});
            continue;
        }
        const s32 step = static_cast<s32>(static_cast<std::int16_t>(half_u(rt, slot + 0x1Eu)));
        const u32 entry = word(rt, word(rt, self + 0x3F50u)) + static_cast<u32>(step * 392);
        if (byte_u(rt, slot + 0x1Au) != 0u) {
            for (u32 round = 0u; round != 2u; ++round) {
                const u32 which = word(rt, entry + 0x44u + 4u * round);
                if (which == 0xFFFFFFFFu || which == k) continue;
                if (call_set(rt, ctx, 0x088DC90Cu, {word(rt, self + 0x5ACu), which}) != 3u) continue;
                if (word(rt, slot + 0x24u) == round) (void)call_set(rt, ctx, 0x08860740u, {self, k, 0u});
                (void)call_set(rt, ctx, 0x0885D9C8u, {entry, round});
                (void)call_set(rt, ctx, 0x088A79ACu, {frame.at(0u), 0u});
                (void)call_set(rt, ctx, 0x08897B8Cu, {frame.at(0x40u)});
                (void)call_set(rt, ctx, 0x08897B8Cu, {frame.at(0xA0u - 0x30u)});
                (void)call_set(rt, ctx, 0x08866510u,
                               {word(rt, slot + 0x44u), word(rt, slot + 0x48u), frame.at(8u), frame.at(0u), frame.at(0x40u)});
                const u32 parameter = sext8(rt, frame.at(0x12u));  // read before the store below, as the original does
                put8(rt, frame.at(8u) + round + 0x20u, 0xFFFFFFFFu);
                (void)call_set(rt, ctx, 0x088661B8u,
                               {word(rt, slot + 0x44u), word(rt, slot + 0x48u), frame.at(8u), frame.at(0u), parameter,
                                frame.at(0x40u)});
                (void)call_set(rt, ctx, 0x088978B4u, {frame.at(0xA0u - 0x30u)});
                (void)call_set(rt, ctx, 0x088978B4u, {frame.at(0x40u)});
                (void)call_set(rt, ctx, 0x088A7548u, {frame.at(0u)});
            }
        }
        const u32 timer = sext16(rt, self + 0x3E84u + 2u * k);
        if (timer != 0xFFFFFFFFu) {
            (void)call_set(rt, ctx, 0x088D69D0u, {word(rt, self + 0x5ACu), k, timer, 1u});
            put16(rt, self + 0x3E84u + 2u * k, 0xFFFFFFFFu);
        }
        if (byte_u(rt, self + 0x3E8Cu + k) != 0u) {
            const u32 index = word(rt, slot + 0x24u);
            (void)call_set(rt, ctx, 0x088DA550u,
                           {word(rt, self + 0x5ACu), k, word(rt, entry + 4u * index + 0x44u), index});
            put8(rt, self + 0x3E8Cu + k, 0u);
        }
    }
    ctx.gpr[2] = 4u;
}
} // namespace
} // namespace new_batch_main_451
} // namespace gt::game

#define MAIN451(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_451::name, gt::ReturnKind::kind)
MAIN451(0x08860890u, func_08860890, Word);
MAIN451(0x08959C9Cu, func_08959C9C, Word);
MAIN451(0x08995F54u, func_08995F54, Word);
