// 0x088EFA1C (a0 = this, a2 = a pointer to a 0x92-byte block, or 0): sets the bytes +0xC8 = 8 and +0xC9 / +0xCA /
// +0xCB = 0; copies the block (the table at 0x08CDD650 for a null a2) to this + 0x24; runs 0x088EF8B0 on this + 0xB6
// and 0x088EF814 when the word +0x20 is set; the byte +0xC9 takes the byte +0xB7; then the two arrays of the
// vector at word +0xCC (0x54-byte records from word +0, count +4; eight-byte ones from word +8, count +0xC) go
// through 0x08BB8784 / 0x08BB8838 with two frame functor blocks (vtable words 0x088F12E0 and 0x088F0F08).
// v0 = 0x08BB8838's result.
// The block copy of the asm reads four words (four halfwords when either address is not word aligned) and then
// writes them, per round, 0x90 bytes in all, then one last halfword: the object can overlap its source.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088EFA1C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kDefaultBlock = 0x08CDD650u;
constexpr u32 kResetState = 0x088EF8B0u;
constexpr u32 kApplyState = 0x088EF814u;
constexpr u32 kRecordWalk = 0x08BB8784u;
constexpr u32 kPairWalk = 0x08BB8838u;
constexpr u32 kRecordFunctor = 0x088F12E0u;
constexpr u32 kPairFunctor = 0x088F0F08u;

u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

void copy_block(Runtime &rt, u32 source, u32 target) {
    const u32 end = source + 0x90u;
    if (((source | target) & 3u) == 0u) {
        do {
            u32 words[4];
            for (u32 index = 0u; index < 4u; ++index) words[index] = word(rt, source + index * 4u);
            for (u32 index = 0u; index < 4u; ++index) put(rt, target + index * 4u, words[index]);
            source += 0x10u;
            target += 0x10u;
        } while (source != end);
    } else {
        do {
            u32 halves[4];
            for (u32 index = 0u; index < 4u; ++index) halves[index] = half_at(rt, source + index * 2u);
            for (u32 index = 0u; index < 4u; ++index) put_half(rt, target + index * 2u, halves[index]);
            source += 8u;
            target += 8u;
        } while (source != end);
    }
    put_half(rt, target, half_at(rt, source));
}

void func_088EFA1C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 block = ctx.gpr[6];
    put_byte(rt, self + 0xC8u, 8u);
    put_byte(rt, self + 0xC9u, 0u);
    put_byte(rt, self + 0xCAu, 0u);
    put_byte(rt, self + 0xCBu, 0u);
    copy_block(rt, block != 0u ? block : kDefaultBlock, self + 0x24u);
    const u32 state = self + 0xB6u;
    ctx.gpr[2] = call_guest(rt, ctx, kResetState, {state});
    const u32 flag = word(rt, self + 0x20u);
    if (flag != 0u) ctx.gpr[2] = call_guest(rt, ctx, kApplyState, {state, flag});
    put_byte(rt, self + 0xC9u, rt.memory().load8(self + 0xB7u));
    const u32 records = word(rt, self + 0xCCu);
    const u32 record_count = word(rt, records + 4u);
    const u32 record_begin = word(rt, records);
    put(rt, frame.at(0x10u), kRecordFunctor);
    put(rt, frame.at(0x14u), 0u);
    const GuestResult first = call_guest(rt, ctx, kRecordWalk, {record_begin, record_begin + record_count * 0x54u, frame.at(0x10u)}, {});
    ctx.gpr[2] = first.v0;
    ctx.gpr[3] = first.v1;
    const u32 pairs = word(rt, self + 0xCCu);
    put(rt, frame.at(0x18u), first.v0);
    put(rt, frame.at(0x20u), first.v0);
    put(rt, frame.at(0x1Cu), first.v1);
    put(rt, frame.at(0x24u), first.v1);
    const u32 pair_count = word(rt, pairs + 0xCu);
    const u32 pair_begin = word(rt, pairs + 8u);
    put(rt, frame.at(0u), kPairFunctor);
    put(rt, frame.at(4u), 0u);
    ctx.gpr[2] = call_guest(rt, ctx, kPairWalk, {pair_begin, pair_begin + (pair_count << 3), frame.at(0u)});
}

} // namespace
} // namespace big_088EFA1C
} // namespace gt::game

GT_DECOMP(0x088EFA1Cu, gt::game::big_088EFA1C::func_088EFA1C, gt::ReturnKind::Word);
