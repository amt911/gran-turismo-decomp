// New batch main-session 981: functions the earlier batches skipped or that mismatched the original in the gate.
// Structured C from tools.disasm; every body follows its listing exit by exit (v0 included).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_981 {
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
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
void put16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
s32 signed_max(s32 a, s32 b) { return a > b ? a : b; }

// 0x08B0029C (self = a0, a1 = a record, a2 = three floats, a3 = four floats, t0 = three floats or 0, t1 = three floats or
// 0, t2/t3 = flag bytes, three stack words at the caller's sp +0/+4/+8): stores a3's four floats at self, a2's three at
// self + 0x20, t0's three at self + 0x38 (zeroed when t0 is 0), clears the blocks at self + 0x80 and +0x8C, builds the flags
// halfword at +0xE2 as t2 | (t3 ? 0x10 : 0) | (stack byte +0 ? 0x20 : 0) | (stack byte +8 ? 0 : 0x80), keeps the record at
// +0xD8, the low half of stack word +4 at +0xE0 and -1 at +0xD0 / +0xEA / +0xEC; then the setup calls run and +0xE6 = 0x7FFF.

// 0x088763E8 (self = a0): clears self +0..+0x28, then five times allocates a 0x38-byte object (links at +0xC/+0x10 =
// 0x08D752A4, flag bit 16 of +0x24 cleared, +0x30 = 0x08D752A4 and 0x08CBFCF8 as its final vtable) and a 0x10-byte counter
// for it, moves both into self + 4 + 8 * i and releases what was there (the words at +4 and +8 count down, a count reaching
// one runs the object's virtual slots 0x8 and 0xC). v0 = 5.
void func_088763E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    put(rt, self, 0u);
    for (u32 i = 0u; i < 5u; ++i) {
        put(rt, self + 4u + i * 8u, 0u);
        put(rt, self + 8u + i * 8u, 0u);
    }
    u32 slot = self + 4u;
    for (u32 step = 0u; step != 5u; ++step, slot += 8u) {
        const u32 object = call(rt, ctx, 0x08B62344u, {0x38u});
        put(rt, object, 0x08CBFD38u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0x08D752A4u);
        put(rt, object + 0x10u, 0x08D752A4u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put8(rt, object + 0x24u, 0u);
        put8(rt, object + 0x25u, 0u);
        put(rt, object + 0x24u, word(rt, object + 0x24u) & ~0x10000u);
        put(rt, object, 0x08CBFCF8u);
        put(rt, object + 0x30u, 0x08D752A4u);
        put(rt, frame.at(0u), object);
        const u32 counter = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, counter, 0x08CBFD78u);
        put(rt, counter + 4u, 1u);
        put(rt, counter + 8u, 1u);
        put(rt, counter + 0xCu, object);
        put(rt, frame.at(4u), counter);
        call(rt, ctx, 0x08B8E380u, {frame.at(4u), object, object});
        const u32 held = word(rt, slot + 4u);
        const u32 kept = word(rt, frame.at(0u));
        const u32 here = word(rt, slot);
        const u32 fresh = word(rt, frame.at(4u));
        put(rt, frame.at(0u), here);
        put(rt, slot, kept);
        put(rt, slot + 4u, fresh);
        put(rt, frame.at(4u), held);
        if (held != 0u) {
            const u32 old = word(rt, held + 4u);
            put(rt, held + 4u, old - 1u);
            if (old == 1u) {
                call_indirect(rt, ctx, word(rt, word(rt, held) + 8u), {held});
                const u32 old2 = word(rt, held + 8u);
                put(rt, held + 8u, old2 - 1u);
                if (old2 == 1u) call_indirect(rt, ctx, word(rt, word(rt, held) + 0xCu), {held});
            }
        }
    }
    ctx.gpr[2] = 5u;
}

// 0x088B6C1C (self = a0, a1 = a 4-byte key, a2 = a 4-byte key, a3 = two floats): three lookups by a2's key, their midpoints
// scaled by 0.5 against the third, then the same keyed by a1 and aimed at a3; v0 = 1 when the cross products have the sign
// the original reads as a hit, else 0.
void func_088B6C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key_b = ctx.gpr[5];
    const u32 key_a = ctx.gpr[6];
    const u32 target = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    const u32 a0 = byte_u(rt, key_a);
    const u32 a1 = byte_u(rt, key_a + 1u);
    const u32 a2 = rt.memory().load16(key_a + 2u);
    put8(rt, frame.at(0x14u), a0);
    put8(rt, frame.at(0x15u), a1);
    put16(rt, frame.at(0x16u), a2);
    const u32 first = call(rt, ctx, 0x088B6698u, {self, frame.at(0x14u)});
    put8(rt, frame.at(0x10u), a0);
    put8(rt, frame.at(0x11u), a1);
    put16(rt, frame.at(0x12u), a2);
    const u32 second = call(rt, ctx, 0x088B6600u, {self, frame.at(0x10u)});
    put8(rt, frame.at(0xCu), a0);
    put8(rt, frame.at(0xDu), a1);
    put16(rt, frame.at(0xEu), a2);
    const u32 third = call(rt, ctx, 0x088B66E8u, {self, frame.at(0xCu)});
    const float half = 0.5f;
    const float f3 = float_at(rt, third + 4u);
    const float f4 = float_at(rt, third);
    float f1 = float_at(rt, second + 4u) + f3;
    float f0 = float_at(rt, second) + f4;
    float f23 = float_at(rt, first + 4u);
    float f22 = float_at(rt, first);
    f1 = psp_mul(f1, half);
    f0 = psp_mul(f0, half);
    f23 = f23 - f1;
    f22 = f22 - f0;
    put8(rt, frame.at(8u), a0);
    put8(rt, frame.at(9u), a1);
    put16(rt, frame.at(0xAu), a2);
    const u32 fourth = call(rt, ctx, 0x088B6698u, {self, frame.at(8u)});
    const u32 b0 = byte_u(rt, key_b);
    const u32 b1 = byte_u(rt, key_b + 1u);
    const u32 b2 = rt.memory().load16(key_b + 2u);
    put8(rt, frame.at(4u), b0);
    put8(rt, frame.at(5u), b1);
    put16(rt, frame.at(6u), b2);
    const u32 fifth = call(rt, ctx, 0x088B6698u, {self, frame.at(4u)});
    float f20 = float_at(rt, fourth + 4u) - float_at(rt, fifth + 4u);
    float f21 = float_at(rt, fourth) - float_at(rt, fifth);
    put8(rt, frame.at(0u), a0);
    put8(rt, frame.at(1u), a1);
    put16(rt, frame.at(2u), a2);
    const u32 sixth = call(rt, ctx, 0x088B6698u, {self, frame.at(0u)});
    float f2 = psp_mul(f22, f20);
    const float t1 = float_at(rt, target + 4u) - float_at(rt, sixth + 4u);
    const float t0 = float_at(rt, target) - float_at(rt, sixth);
    const float f3b = psp_mul(f23, f21);
    f21 = psp_mul(f21, t1);
    f20 = psp_mul(f20, t0);
    f2 = f2 - f3b;
    f22 = psp_mul(f22, t1);
    f23 = psp_mul(f23, t0);
    f20 = f20 - f21;
    f22 = f22 - f23;
    f20 = psp_mul(f2, f20);
    f2 = psp_mul(f2, f22);
    const bool hit = !(0.0f <= f20) && !(f2 <= 0.0f);
    ctx.gpr[2] = hit ? 1u : 0u;
}

// 0x08854000 (self = a0, table = a1): walks the 0xC-byte entries from a1 until the type word 2; a type 0 or 1 entry builds a
// string from its +4 word, wraps it in a 0x38-byte object (vtable 0x08CB79B8 for type 0, 0x08CB7CA8 for type 1) and hands it,
// the entry's +8 word and the owner to 0x08A535A4. v0 = 2.
void func_08854000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    u32 type = word(rt, table);
    if (type == 2u) {
        ctx.gpr[2] = 2u;
        return;
    }
    u32 next_type = word(rt, table + 0xCu);
    u32 entry = table;
    for (;;) {
        const u32 field4 = word(rt, entry + 4u);
        const u32 field8 = word(rt, entry + 8u);
        if (type == 1u) {
            const u32 owner = word(rt, self);
            if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D7E0u});
            call(rt, ctx, 0x08A69B3Cu, {frame.at(0x1Cu), field4});
            const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
            call(rt, ctx, 0x08A69B3Cu, {frame.at(8u), 0x08C9D7ECu});
            call(rt, ctx, 0x08A52660u, {object, frame.at(8u)});
            call(rt, ctx, 0x08A69D68u, {frame.at(8u)});
            put(rt, object, 0x08CB7CA8u);
            put(rt, frame.at(0xCu), object);
            call(rt, ctx, 0x08A52AB0u, {frame.at(0x18u), frame.at(0xCu)});
            call(rt, ctx, 0x08A535A4u, {owner, frame.at(0x1Cu), frame.at(0x18u), 0xFFFFFFFFu, field8});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
            call(rt, ctx, 0x08A69D68u, {frame.at(0x1Cu)});
        } else if (type == 0u) {
            const u32 owner = word(rt, self);
            if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D7E0u});
            call(rt, ctx, 0x08A69B3Cu, {frame.at(0x14u), field4});
            const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
            call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08C9D7F4u});
            call(rt, ctx, 0x08A52660u, {object, frame.at(0u)});
            call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
            put(rt, object, 0x08CB79B8u);
            put(rt, frame.at(4u), object);
            call(rt, ctx, 0x08A52AB0u, {frame.at(0x10u), frame.at(4u)});
            call(rt, ctx, 0x08A535A4u, {owner, frame.at(0x14u), frame.at(0x10u), 0xFFFFFFFFu, field8});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
            call(rt, ctx, 0x08A69D68u, {frame.at(0x14u)});
        }
        if (next_type == 2u) break;
        entry += 0xCu;
        type = next_type;
        next_type = word(rt, entry + 0xCu);
    }
    ctx.gpr[2] = 2u;
}

// 0x088855A0 (self = a0): when self +0x40 is set, clears the half at +0x9A and bit 0 of the word at +0x28 of the object at
// +0x44; with the count at +0x7A positive it accumulates an AABB from 0x088854DC's output (upper bounds at +0..+8, lower ones
// at +0xC..+0x14) and fills the eight 3-float blocks from self +0x9C, counting them at +0x9A. v0 = 8 (or the +0x44 word when
// the count is not positive).
void func_088855A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    const u32 guard = word(rt, self + 0x40u);
    put16(rt, self + 0x9Au, 0u);
    if (guard == 0u) {
        ctx.gpr[2] = guard;
        return;
    }
    const u32 config = word(rt, self + 0x44u);
    put(rt, config + 0x28u, word(rt, config + 0x28u) & ~1u);
    const s32 count = static_cast<std::int16_t>(rt.memory().load16(self + 0x7Au));
    if (count <= 0) {
        ctx.gpr[2] = config;
        return;
    }
    const float minus_max = std::bit_cast<float>(0xFF7FFFFFu);
    const float plus_max = std::bit_cast<float>(0x7F7FFFFFu);
    put(rt, config + 0x28u, word(rt, config + 0x28u) | 1u);
    put_float(rt, frame.at(8u), minus_max);
    put_float(rt, frame.at(0x14u), plus_max);
    put_float(rt, frame.at(0u), minus_max);
    put_float(rt, frame.at(4u), minus_max);
    put_float(rt, frame.at(0xCu), plus_max);
    put_float(rt, frame.at(0x10u), plus_max);
    for (u32 index = 0u; static_cast<s32>(index) < count; ++index) {
        const u32 accepted = call(rt, ctx, 0x088854DCu, {self, frame.at(0x18u), index});
        if (accepted == 0u) continue;
        for (u32 i = 0u; i < 3u; ++i) {
            const float source = float_at(rt, frame.at(0x18u) + i * 4u);
            const float above = source + 1.2f;
            const float below = source - 1.2f;
            const float upper = float_at(rt, frame.at(0u) + i * 4u);
            const float lower = float_at(rt, frame.at(0xCu) + i * 4u);
            put_float(rt, frame.at(0u) + i * 4u, above <= upper ? upper : above);
            put_float(rt, frame.at(0xCu) + i * 4u, lower <= below ? lower : below);
        }
    }
    const float upper_x = float_at(rt, frame.at(0u));
    const float upper_y = float_at(rt, frame.at(4u));
    const float upper_z = float_at(rt, frame.at(8u));
    const float lower_x = float_at(rt, frame.at(0xCu));
    const float lower_y = float_at(rt, frame.at(0x10u));
    const float lower_z = float_at(rt, frame.at(0x14u));
    for (u32 outer = 0u; outer < 2u; ++outer) {
        for (u32 inner = 0u; inner < 2u; ++inner) {
            for (u32 pick = 0u; pick < 2u; ++pick) {
                const u32 block = self + 0x9Cu + outer * 0x30u + inner * 0x18u + pick * 0xCu;
                put_float(rt, block, outer != 0u ? lower_x : upper_x);
                put_float(rt, block + 4u, inner != 0u ? lower_y : upper_y);
                put_float(rt, block + 8u, pick != 0u ? lower_z : upper_z);
                put16(rt, self + 0x9Au, rt.memory().load16(self + 0x9Au) + 1u);
            }
        }
    }
    ctx.gpr[2] = 8u;
}

// 0x08C4CD2C (node = a0, out = a1): the chain at node + 8 is followed five nodes deep, the deepest one recursed first; then
// each level appends a separator object (0x08CB5288) when the output's word at -0xC is set, plus its +4 member through
// 0x08B952A8, and the last level ends in a tail call. Nothing to do (the word at +8 is 0) leaves v0 alone.
void func_08C4CD2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 level1 = word(rt, self + 8u);
    if (level1 == 0u) return;
    GuestFrame frame(ctx, 0x20u);
    const auto flag = [&]() { return word(rt, word(rt, out) - 0xCu) != 0u; };
    const auto emit = [&](u32 node) {
        u32 member = word(rt, node + 4u);
        if (flag()) {
            call(rt, ctx, 0x08B952A8u, {out, 0x08CB5288u, 2u});
            member = word(rt, node + 4u);
        }
        const u32 value = call(rt, ctx, 0x08B35F60u, {member});
        call(rt, ctx, 0x08B952A8u, {out, member, value});
    };
    const u32 level2 = word(rt, level1 + 8u);
    if (level2 != 0u) {
        const u32 level3 = word(rt, level2 + 8u);
        if (level3 != 0u) {
            const u32 level4 = word(rt, level3 + 8u);
            if (level4 != 0u) {
                const u32 deeper = word(rt, level4 + 8u);
                if (deeper != 0u) {
                    call(rt, ctx, 0x08C4CD2Cu, {deeper, out});
                    u32 member = word(rt, level4 + 4u);
                    if (flag()) {
                        call(rt, ctx, 0x08B952A8u, {out, 0x08CB5288u, 2u});
                        member = word(rt, member + 4u);
                    }
                    const u32 value = call(rt, ctx, 0x08B35F60u, {member});
                    call(rt, ctx, 0x08B952A8u, {out, member, value});
                }
            }
            emit(level3);
        }
        emit(level2);
    }
    emit(level1);
    emit(self);
    u32 tail = word(rt, self + 4u);
    if (flag()) {
        call(rt, ctx, 0x08B952A8u, {out, 0x08CB5288u, 2u});
        tail = word(rt, self + 4u);
    }
    const u32 value = call(rt, ctx, 0x08B35F60u, {tail});
    tail_call(ctx, 0x08B952A8u, {out, tail, value});
}

// 0x08C55DF0 (out = a0, text = a1, flag = a2): clears the byte at out, resolves the record at text + word(word(text) - 0xC);
// with the flag clear and the record's word +0xC holding 0x1000 it walks the character run of the record's +0x78 state (cursor
// at +8 while below +0xC, else virtual slot 0x24 to peek and 0x28 to consume) and tests bit 8 of each character through the
// table at the record's +0x7C; the flags step then ends in the tail call 0x08C54CFC with the record's +0x14 word, or answers 1.

// 0x08ACAA20 (path = a1, records = a2, limit = a3, count_out = t0): parses up to 0x80 lines of the file at a1 through
// 0x08C7A858; a line that passes the field tests is copied (0x40 bytes plus the word at the record's +8) into the 0x44-byte
// record at records + n and the count is stored through t0. v0 = 0, or 0x80001000 for a bad argument.
void func_08ACAA20(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = ctx.gpr[5];
    const u32 records = ctx.gpr[6];
    const u32 limit = ctx.gpr[7];
    const u32 count_out = ctx.gpr[8];
    const bool bounded = records != 0u;
    GuestFrame frame(ctx, 0x190u);
    if (path == 0u) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    if ((bounded && limit == 0u) || count_out == 0u) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    put(rt, count_out, 0u);
    const u32 handle = call(rt, ctx, 0x08C7A850u, {path});
    if (static_cast<s32>(handle) < 0) {
        ctx.gpr[2] = call(rt, ctx, 0x08ACA144u, {handle});
        return;
    }
    const u32 buffer = frame.at(0x58u);
    u32 stored = 0u;
    u32 lines = 0u;
    for (;;) {
        put(rt, frame.at(0x158u), 0u);
        const u32 status = call(rt, ctx, 0x08C7A858u, {handle, frame.at(0u)});
        if (static_cast<s32>(status) < 0) break;
        if (status == 0u) {
            put(rt, count_out, stored);
            break;
        }
        bool keep = call(rt, ctx, 0x08B35FD8u, {buffer, 0x08CB49C0u}) != 0u;
        if (keep) keep = call(rt, ctx, 0x08B35FD8u, {buffer, 0x08CB49C4u}) != 0u;
        if (keep) keep = (word(rt, frame.at(0u)) & 0xF000u) == 0x2000u;
        u32 value = 0u;
        if (keep) {
            value = call(rt, ctx, 0x08B35F60u, {buffer});
            keep = value >= 8u;
            if (keep) keep = call(rt, ctx, 0x08B7C598u, {buffer, 0x08CB49C8u, 3u}) == 0u;
            if (keep) {
                keep = call(rt, ctx, 0x08B7C598u, {frame.at(0u) + value + 0x53u, 0x08CB49CCu, 5u}) == 0u;
            }
        }
        if (keep && (!bounded || stored < limit)) {
            const u32 target = records + stored * 0x44u;
            call(rt, ctx, 0x08B7C830u, {target, buffer, 0x40u});
            put(rt, target + 0x40u, word(rt, frame.at(8u)));
            ++stored;
        }
        ++lines;
        if (lines >= 0x80u) break;
    }
    call(rt, ctx, 0x08C7A860u, {handle});
    ctx.gpr[2] = 0u;
}

// 0x08B5A018 (self = a0, count = a1): the first-fit block list of self +0x200 / +0x204; when the free bytes at +0x208 are
// enough the found block is split out through 0x08B59BC0 / 0x08B59D6C, otherwise the largest free run is recomputed over the
// list at +0x206 and a block taken from it. v0 = the block index (0xFF when none).

// 0x08A4D0E8 (self = a0, text = a1, holder = a2, lines = a3, flag = t0 & 0xFF, second = t1 & 0xFF, f12): splits the text at
// '\n' / NUL, copies each piece into a stack buffer, runs 0x08A4CFCC on it (twice when `second` is clear), keeps the running
// maxima at +0x28 / +0x34 and the value at +0x28 selected by the flags at +0x58, then 0x08A4CF24. v0 = lines.

// 0x08A1F5D4 (out = a0, which = a1, source = a2): which 1 takes the string at word(source), which 2 the pair at word(source) and
// word(source + 4); a temporary string is built from each through its virtual slot 0xC plus 0x08A4D2D4 / 0x08A97A6C, assigned to
// out, and the sources' data blocks are released (0x08B60804, else 0x08B8542C) unless they are the 0x08D74FD0 sentinel.
// v0 = the last release's answer (2 for any other selector).
void func_08A1F5D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 which = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 global = word(rt, 0x08CF68E8u);
    const auto release = [&](u32 pointer, u32 scratch) {
        const u32 block = pointer - 0xCu;
        if (block == 0x08D74FD0u) return 0x08D74FD0u;
        const u32 freed = call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(freed) > 0) return freed;
        return call(rt, ctx, 0x08B8542Cu, {block, scratch});
    };
    if (which == 1u) {
        const u32 object = word(rt, source);
        if (object == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
            ctx.gpr[2] = 0u;
            return;
        }
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0xCu), object});
        const u32 built = call(rt, ctx, 0x08A4D2D4u, {global, word(rt, frame.at(0xCu)), 0u});
        call(rt, ctx, 0x08A97A6Cu, {frame.at(8u), built});
        const u32 held = word(rt, frame.at(8u));
        if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, held});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        ctx.gpr[2] = release(word(rt, frame.at(0xCu)), frame.at(2u));
        return;
    }
    if (which != 2u) {
        ctx.gpr[2] = 2u;
        return;
    }
    u32 object = word(rt, source);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        ctx.gpr[2] = 0u;
        return;
    }
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0xCu), object});
    object = word(rt, source + 4u);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
        ctx.gpr[2] = 0u;
        return;
    }
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0x10u), object});
    const u32 built = call(rt, ctx, 0x08A4D2D4u, {global, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u))});
    call(rt, ctx, 0x08A97A6Cu, {frame.at(4u), built});
    const u32 held = word(rt, frame.at(4u));
    if (out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, held});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    u32 last = 0x08D74FD0u;
    if (word(rt, frame.at(0x10u)) - 0xCu != 0x08D74FD0u) {
        last = call(rt, ctx, 0x08B60804u, {word(rt, frame.at(0x10u)) - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(last) <= 0) last = call(rt, ctx, 0x08B8542Cu, {word(rt, frame.at(0x10u)) - 0xCu, frame.at(1u)});
    }
    if (word(rt, frame.at(0xCu)) - 0xCu == 0x08D74FD0u) {
        ctx.gpr[2] = last;
        return;
    }
    const u32 freed = call(rt, ctx, 0x08B60804u, {word(rt, frame.at(0xCu)) - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(freed) > 0) {
        ctx.gpr[2] = freed;
        return;
    }
    ctx.gpr[2] = call(rt, ctx, 0x08B8542Cu, {word(rt, frame.at(0xCu)) - 0xCu, frame.at(0u)});
}
} // namespace
} // namespace new_batch_main_981
} // namespace gt::game

#define NEW981(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_981::name, gt::ReturnKind::kind)
NEW981(0x08854000u, func_08854000, Word);
NEW981(0x088763E8u, func_088763E8, Word);
NEW981(0x088855A0u, func_088855A0, Word);
NEW981(0x088B6C1Cu, func_088B6C1C, Word);
NEW981(0x08A1F5D4u, func_08A1F5D4, Word);
NEW981(0x08ACAA20u, func_08ACAA20, Word);
NEW981(0x08C4CD2Cu, func_08C4CD2C, Word);
