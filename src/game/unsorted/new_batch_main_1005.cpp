// Main-session batch 1005: functions drafted before but never green (stream helpers, pose rows, record builders and the
// key lookup at 0x08B43B3C). Structured C read from tools.disasm; the differential gate is the judge.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1005 {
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
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x0891E2A8 (a0 = the output, a1 = the owner object, a2 = the 0x48-byte row, f12 = the step): lerps the row's first
// three components (and its 3, 4, 5 and 6, 7 ones) from the row's own +0 block toward its +0x20 block by a factor that
// depends on the row's mode (+0x40): 0 lerps by f12, 1 advances the owner's +0x238 swirl and clamps the +0x234 amount,
// 2 sets the amount from f12 (15 / 130 / 100 / 30) and clamps nothing. v0 = the output.


// 0x08A1D07C (a0 = the object, a1 = the mode, a2 = the source words, a3 = the record, t0 = the value): constructs the
// base at a0 + 8 (08A1CDBC), copies the source blocks into a0 + 0x44 / 0x54 / 0x6C / 0x88 / 0x108 / 0x188 and the record's
// words into a0 + 0x58C .. 0x5C4, copies the 16-byte constant at 0x08C8E450 to a0 + 0x5E4 and, in mode 8, registers the
// three stack temporaries at a0 + 0x5D8 .. 0x5E0, runs 08ACB5B4 / 08ACB1BC and stores the measured size at a0 + 0x608
// (answered), otherwise just runs the iteration and answers 08A1CB1C.

// 0x08A1E0BC (a0 = the object, a1 = the output, a2 = the source, a3 = the mode, t0 = the list): builds a formatted
// string out of the list's two entries (their +0xC virtuals fill the frame's +0x10 / +0x14) and, in mode 3, out of the
// 20-byte records the collection at list + 8 hands out (its +0x7C count, each entry's +0x84 producing one), then gives
// the pair and the record array to 0x08A1D398 and moves the answer into the output. v0 = the release at the end.

// 0x08B43B3C (a0 = the holder, a2 = key low, a3 = key high): asks the object at +0xB0 through its vtable's +0x3C for the
// value the whole function answers with (a1..a3 are the caller's), then looks for the first slot of the +0x454 table
// whose presence byte at +0x400 is set, keeps the first node of that bucket list whose range (+0x20 / +0x24, length
// +0x10) holds the key and whose +0x16 tag matches the holder's virtual +0x90, and hands it to 0x08B42A90 (or walks the
// +0x8DC table's entries whose +5 flag is set through 0x08B42618). v0 is the first call's answer on every exit.
void func_08B43B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 key_argument = ctx.gpr[5];
    const u32 key_low = ctx.gpr[6];
    const u32 key_high = ctx.gpr[7];
    GuestFrame frame(ctx, 0x560u);
    const u32 object = word(rt, holder + 0xB0u);
    const u32 vtable = word(rt, object);
    const u32 answered = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {object, key_argument, key_low, key_high});
    const u32 tag = ctx.gpr[3];  // the callee's v1, as the asm reads it after the return
    const u32 list = holder + 0x454u;
    const u32 count = word(rt, list + 0x480u);
    if (count == 0u) {
        ctx.gpr[2] = answered;
        return;
    }
    u32 result = answered;
    u32 index = 0u;
    u32 cursor = list;
    u32 head_address;
    if (rt.memory().load8(list + 0x400u) != 0u) {
        head_address = list;
    } else {
        for (;;) {
            ++index;
            result = rt.memory().load8(cursor + 0x401u);
            if (index == count) {
                ctx.gpr[2] = result;
                return;
            }
            cursor += 1u;
            if (result != 0u) break;
        }
        head_address = list + index * 4u;
    }
    u32 node = word(rt, head_address);
    result = head_address;
    while (node != 0u) {
        const u32 entry = word(rt, node);
        if (entry != 0u) {
            result = call(rt, ctx, 0x08B3E6E8u, {entry});
            if (result != 0u) {
                result = word(rt, entry + 0x10u);
                if (result != 0u) {
                    // |(key_high:key_low) - (entry[0x24]:entry[0x20])| as the asm's 64-bit two's-complement negate.
                    const u32 low = key_low - word(rt, entry + 0x20u);
                    const u32 borrow = key_low < low ? 1u : 0u;
                    const u32 high = key_high - word(rt, entry + 0x24u) - borrow;
                    const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
                    const u32 magnitude_low_a = low ^ sign;
                    const u32 magnitude_high_a = high ^ sign;
                    const u32 magnitude_low = magnitude_low_a - sign;
                    const u32 carry = magnitude_low_a < magnitude_low ? 1u : 0u;
                    const u32 magnitude_high = (magnitude_high_a - sign) - carry;
                    const bool negative = static_cast<s32>(magnitude_high) < 0;
                    const bool within = magnitude_low < word(rt, entry + 0x10u);
                    if (negative || (magnitude_high == 0u && within)) {
                        result = 1u;  // the skip path leaves the range test's answer in v0
                    } else {
                        result = 0u;  // the body is entered with the comparison's zero
                        const u32 wanted = static_cast<u32>(signed_half(rt, entry + 0x16u));
                        const u32 own = word(rt, holder);
                        result = call_indirect(rt, ctx, word(rt, own + 0x90u), {holder});
                        if (wanted == result) {
                            put(rt, entry + 0x20u, key_low);
                            put(rt, entry + 0x24u, key_high);
                            result = call(rt, ctx, 0x08B3E6BCu, {entry});
                            if (result != 0u) {
                                result = call(rt, ctx, 0x08B3E65Cu, {entry});
                                put(rt, entry + 0x18u, key_low);
                                put(rt, entry + 0x1Cu, key_high);
                                result = call(rt, ctx, 0x08B47AB8u, {frame.at(0u)});
                                put(rt, frame.at(0x14u), 0x4E29u);
                                put(rt, frame.at(8u), answered);
                                put(rt, frame.at(0xCu), tag);
                                result = call(rt, ctx, 0x08B47AD4u,
                                              {frame.at(0u), word(rt, entry + 0xCu) + 0x18u});
                                const u32 built = call(rt, ctx, 0x08B47B40u, {frame.at(0u), 0u});
                                result = built;
                                put(rt, built, 0u);
                                put(rt, built + 8u, 0u);
                                put(rt, built + 0xCu, 0u);
                                put(rt, built + 0x10u, 0u);
                                put(rt, built + 0x14u, 0u);
                                put(rt, built + 4u, 0u);
                                rt.memory().store8(built, 0u);
                                rt.memory().store16(built + 8u, rt.memory().load16(entry));
                                rt.memory().store16(built + 0xAu, rt.memory().load16(entry + 0x16u));
                                put(rt, built + 0xCu, word(rt, entry + 0xCu));
                                put(rt, built + 0x14u, word(rt, entry + 0x1Cu));
                                put(rt, built + 0x10u, word(rt, entry + 0x18u));
                                result = call(rt, ctx, 0x08B79A88u,
                                              {built + 0x18u, word(rt, entry + 0x58u), word(rt, entry + 0xCu)});
                                const u32 marker = rt.memory().load16(frame.at(0u));
                                if (rt.memory().load8(entry + 0x14u) != 0u ||
                                    rt.memory().load8(entry + 0x15u) != 0u) {
                                    result = call(rt, ctx, 0x08B42A90u,
                                                  {holder, 0x4E29u, built, marker, 0u, 1u, 0u, 0u});
                                } else {
                                    result = call(rt, ctx, 0x08B3F3C8u, {holder + 0x8DCu});
                                    if (result != 0u) {
                                        u32 link = result;
                                        for (;;) {
                                            const u32 own2 = word(rt, holder);
                                            const u32 item = word(rt, link);
                                            const u32 item_tag = rt.memory().load16(item);
                                            result = call_indirect(rt, ctx, word(rt, own2 + 0x90u), {holder});
                                            if (item_tag != result) {
                                                result = rt.memory().load8(item + 5u);
                                                if (result != 0u)
                                                    result = call(rt, ctx, 0x08B42618u,
                                                                  {holder, item, frame.at(0u), 1u});
                                            }
                                            link = word(rt, link + 8u);
                                            if (link == 0u) break;
                                        }
                                    }
                                }
                                result = call(rt, ctx, 0x08B47ACCu, {frame.at(0u)});
                            }
                        }
                    }
                }
            }
        }
        node = word(rt, node + 8u);
    }
    ctx.gpr[2] = result;
}

} // namespace
} // namespace new_batch_main_1005
} // namespace gt::game

#define NEW1005(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1005::name, gt::ReturnKind::kind)
NEW1005(0x08B43B3Cu, func_08B43B3C, Word);
