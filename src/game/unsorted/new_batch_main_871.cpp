// New batch 871: functions the extra seeds made emittable, or that a first draft mismatched in the gate. Hand-written
// structured C from tools.disasm: every exit leaves v0 as the original does, a likely branch runs its delay slot only when
// it is taken, every argument register a callee reads is passed (a1 as the previous callee left it, which the original's
// next call can read), and the callee-saved registers are restored before returning.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_871 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0 / v1 / f0 back as the callee left them, and a1 too, because the original's next call reads it when the
// asm does not set a1 itself.
GuestResult call_all(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_all(rt, ctx, target, arguments).v0;
}
// `lw v0, slot(vtable); jalr v0` and `lw v1, slot(v0); jalr v1`: v0 keeps what the original has in it before the call (a
// virtual that never writes v0 answers that value).
u32 call_jalr(Runtime &rt, AllegrexContext &ctx, u32 function, u32 v0_before, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0_before;
    return call_all(rt, ctx, function, arguments).v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
float psp_abs(float value) { return std::fabs(value); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range answer 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The callee-saved registers a body keeps state in: the original restores them before it returns.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    u32 saved_fp;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), saved_fp(c.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved_fp;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;
};

// 0x088CD2FC (a0 = object, a1 = element index): builds element `index`'s normal/tangent frame. Its three floats at
// +8/+0xC/+0x10 (elements are 40 bytes from +0x30) and the next element's at +8..+0x1C (index+1, or index-0x23 once 36 is
// reached) go through a cross product and two scales by the object's +0x604; the results land at +0x640 and +0x64C of the
// 36-byte slot, and the element's +0x58 at +0x658. Element 0x46 takes its operands the other way round.
// v0 = object + index * 40 on the only exit.

// The packed alpha 0x088C7948 / 0x088C9918 pack: 255 unless `raw` is below `limit`, where raw*0.125 (or raw/limit) is taken
// when it is above 1 and a negative scaled value answers 0; then the saturating trunc.w.s, packed into bits 24..31 of a
// 0xFFFFFFFF word when it fits a byte.
u32 sprite_colour(float raw, float limit, bool eighth) {
    const float full = std::bit_cast<float>(0x437F0000u);
    float value = full;
    if (raw < limit) {
        const float scaled = eighth ? psp_mul(raw, std::bit_cast<float>(0x3E000000u)) : raw / limit;
        if (scaled < 0.0f) {
            value = 0.0f;
        } else {
            value = full;
            if (std::bit_cast<float>(0x3F800000u) < scaled) value = psp_mul(scaled, full);
        }
    }
    const float two31 = std::bit_cast<float>(0x4F000000u);
    u32 truncated;
    if (two31 <= value) {
        truncated = static_cast<u32>(trunc_w_s(value - two31)) | 0x80000000u;
    } else {
        truncated = static_cast<u32>(trunc_w_s(value));
    }
    return (truncated < 0x100u) ? ((truncated << 24) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

// The submission both sprite functions share: two projection blocks from 08B5A668 into the frame, four vertices from
// 08B5A7F0, then the four 0x18-byte vertices of 08B550E0's block (colour at +8, +0x20, +0x38 and +0x50) and the six
// graphics-library calls. `second` picks the +0/+0x18/+0x30/+0x48 w pattern.
void sprite_submit(Runtime &rt, AllegrexContext &ctx, u32 vertices, bool second, float limit, bool eighth) {
    const u32 base = ctx.gpr[29];
    put_float(rt, vertices + 0xCu, std::bit_cast<float>(0x3F800000u));
    call_all(rt, ctx, 0x08B5A668u, {0u, base, vertices, 0u, 0u});
    call_all(rt, ctx, 0x08B5A668u, {1u, base + 0x10u, base, 0u, 0u});
    const u32 colour = sprite_colour(float_at(rt, base + 0x18u), limit, eighth);
    const u32 out = call(rt, ctx, 0x08B550E0u, {0x60u});
    call_all(rt, ctx, 0x08B56A00u, {0u});
    // The original spins here (`bnez v0, .`); it writes nothing.
    for (u32 i = 0u; i < 4u; ++i) {
        put_float(rt, vertices + i * 16u + 0xCu, std::bit_cast<float>(0x3F800000u));
        call_all(rt, ctx, 0x08B5A7F0u, {base + 0x20u + i * 16u, vertices + i * 16u});
    }
    const u32 one = 0x3F800000u;
    put(rt, out + 0x08u, colour);
    put(rt, out + 0x20u, colour);
    put(rt, out + 0x38u, colour);
    put(rt, out + 0x50u, colour);
    if (second) {
        put(rt, out + 0x00u, 0u);
        put(rt, out + 0x04u, one);
        put(rt, out + 0x18u, one);
        put(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, 0u);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, one);
    } else {
        put(rt, out + 0x00u, one);
        put(rt, out + 0x04u, one);
        put(rt, out + 0x18u, 0u);
        put(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, one);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, 0u);
    }
    put(rt, out + 0x0Cu, word(rt, base + 0x20u));
    put(rt, out + 0x10u, word(rt, base + 0x24u));
    put(rt, out + 0x14u, word(rt, base + 0x28u));
    put(rt, out + 0x24u, word(rt, base + 0x30u));
    put(rt, out + 0x28u, word(rt, base + 0x34u));
    put(rt, out + 0x2Cu, word(rt, base + 0x38u));
    put(rt, out + 0x3Cu, word(rt, base + 0x50u));
    put(rt, out + 0x40u, word(rt, base + 0x54u));
    put(rt, out + 0x44u, word(rt, base + 0x58u));
    put(rt, out + 0x4Cu, 0u);
    put(rt, out + 0x54u, word(rt, base + 0x40u));
    put(rt, out + 0x58u, word(rt, base + 0x44u));
    put(rt, out + 0x5Cu, word(rt, base + 0x48u));
    call_all(rt, ctx, 0x08B569A0u, {out + 0x48u});
    call_all(rt, ctx, 0x08B56510u, {out + 0x48u});
    call_all(rt, ctx, 0x08B555F8u, {out});
    call_all(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    call_all(rt, ctx, 0x08B55588u, {4u, 4u});
    call_all(rt, ctx, 0x08B56940u, {4u});
}

// 0x088C7948 (a0 ignored, a1 = four vertices, a2 = flag): the sprite submission; the alpha comes from the frame's +0x18
// value scaled by 1/8 (limit 8.0) and the flag's low byte picks the second w pattern when it is set.
void func_088C7948(Runtime &rt, AllegrexContext &ctx) {
    const u32 vertices = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    SavedRegs saved(ctx);
    sprite_submit(rt, ctx, vertices, flag != 0u, std::bit_cast<float>(0x41000000u), true);
}

// 0x088C9918 (a0 ignored, a1 = four vertices, a2 = flag): the same submission, with the alpha scaled by 1/12 (limit 12.0)
// and the second w pattern taken when the flag is zero.
void func_088C9918(Runtime &rt, AllegrexContext &ctx) {
    const u32 vertices = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    SavedRegs saved(ctx);
    sprite_submit(rt, ctx, vertices, flag == 0u, std::bit_cast<float>(0x41400000u), false);
}

// 0x08A3013C (a0 = an object the tail destroys): reads a table through the pointer at 0x08CF6648, walks the returned count
// of 0x98-byte entries and, for each, logs four fields through 08A6BBE8/08A5DEE8/08A85B1C/08A97A6C/08A76ABC, then releases
// the temporaries and the entries in reverse. v0 on the early exit is the count.
void func_08A3013C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0xA00u);
    SavedRegs saved(ctx);
    const u32 fp = frame.at(0u);

    const u32 table = call(rt, ctx, 0x08B09A04u, {word(rt, 0x08CF6648u)});
    const u32 count = call(rt, ctx, 0x08B2FC48u, {table, fp + 0x20u, 0x10u, 1u, 1u});
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = count;
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {fp + 0x1Cu, count});

    const u32 last = count - 1u;
    const u32 entries_bytes = (last * 4u + 0x22u) & ~0xFu;
    GuestFrame entries_frame(ctx, entries_bytes);
    const u32 entries = ctx.gpr[29];
    if (last != 0xFFFFFFFFu) {
        u32 at = entries;
        for (u32 i = 0u;;) {
            call(rt, ctx, 0x08A6BA44u, {at});
            if (++i == count) break;
            at += 4u;
        }
    }

    u32 entry = entries;
    const u32 tmp8 = fp + 8u;
    const u32 tmp4 = fp + 4u;
    u32 record = fp + 0x20u;
    u32 block = fp + 0x30u;
    for (u32 i = 0u;;) {
        const u32 slot_bytes = i * 4u;
        const u32 first = call(rt, ctx, 0x08A6BBE8u, {entry, 0x08CAC7BCu});
        call_all(rt, ctx, 0x08A5DEE8u, {fp + 0x18u, ctx.gpr[5], word(rt, record + 0u), word(rt, record + 4u)});
        if (first != fp + 0x18u) {
            call(rt, ctx, 0x08A5BAD8u, {first, word(rt, fp + 0x18u)});
        }
        call(rt, ctx, 0x08A5B9ECu, {fp + 0x18u});

        const u32 second = call(rt, ctx, 0x08A6BBE8u, {entry, 0x08CAC7C4u});
        call(rt, ctx, 0x08B85EB8u, {fp + 0x10u, block, fp + 1u});
        call(rt, ctx, 0x08A6D2D4u, {fp + 0x14u, fp + 0x10u});
        if (second != fp + 0x14u) {
            call(rt, ctx, 0x08A5BAD8u, {second, word(rt, fp + 0x14u)});
        }
        call(rt, ctx, 0x08A5B9ECu, {fp + 0x14u});

        const u32 object = word(rt, fp + 0x10u);
        const u32 hold = object - 0xCu;
        if (hold != 0x08D74FD0u) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {hold, fp});
            }
        }

        const u32 third = call(rt, ctx, 0x08A6BBE8u, {entry, 0x08CAC7D0u});
        call(rt, ctx, 0x08A85B1Cu, {fp + 0x0Cu, word(rt, record + 8u)});
        if (third != fp + 0x0Cu) {
            call(rt, ctx, 0x08A5BAD8u, {third, word(rt, fp + 0x0Cu)});
        }
        call(rt, ctx, 0x08A5B9ECu, {fp + 0x0Cu});

        const u32 fourth = call(rt, ctx, 0x08A6BBE8u, {entry, 0x08CAC7D8u});
        call(rt, ctx, 0x08A97A6Cu, {tmp8, byte_at(rt, record + 0x90u)});
        if (fourth != tmp8) {
            call(rt, ctx, 0x08A5BAD8u, {fourth, word(rt, fp + 8u)});
        }
        call(rt, ctx, 0x08A5B9ECu, {tmp8});

        const u32 holder = word(rt, fp + 0x1Cu);
        const u32 expect = word(rt, holder + 0x14u) + slot_bytes;
        call(rt, ctx, 0x08A76ABCu, {tmp4, entry});
        if (expect != tmp4) {
            call(rt, ctx, 0x08A5BAD8u, {expect, word(rt, fp + 4u)});
        }
        call(rt, ctx, 0x08A5B9ECu, {tmp4});

        ++i;
        record += 0x98u;
        block += 0x98u;
        entry += 4u;
        if (i == count) break;
    }

    if (argument != fp + 0x1Cu) {
        call(rt, ctx, 0x08A5BAD8u, {argument, word(rt, fp + 0x1Cu)});
    }
    const u32 base = entries;
    const u32 end = base + last * 4u + 4u;
    if (base != end) {
        u32 at = end - 4u;
        for (;;) {
            call(rt, ctx, 0x08A5B9ECu, {at});
            if (base == at) break;
            at -= 4u;
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {fp + 0x1Cu});
}

// 0x08B43B3C (a0 = the holder, a2 = key low, a3 = key high): asks the object at +0xB0 through its vtable's +0x3C for the
// value the whole function answers with `a2:a3` as a 64-bit key, then walks the node list at +0x454 looking for the node
// whose +0x20/+0x24 base and +0x10 length hold the key, keeping the first candidate whose range and +0x16 tag match, and
// hands it to 08B42A90 (or walks the +0x8DC table's entries whose +5 flag is set through 08B42618).
void func_08B43B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 key_low = ctx.gpr[6];
    const u32 key_high = ctx.gpr[7];
    GuestFrame frame(ctx, 0x560u);
    SavedRegs saved(ctx);

    const u32 object = word(rt, holder + 0xB0u);
    const u32 vtable = word(rt, object);
    const u32 answered = call_jalr(rt, ctx, word(rt, vtable + 0x3Cu), word(rt, vtable + 0x3Cu), {object});
    const u32 tag = ctx.gpr[3];
    const u32 list = holder + 0x454u;
    const u32 count = word(rt, list + 0x480u);
    if (count == 0u) {
        ctx.gpr[2] = answered;
        return;
    }
    u32 index = 0u;
    if (byte_at(rt, list + 0x400u) == 0u) {
        u32 at = holder + 0x454u;
        for (u32 i = 0u;;) {
            ++i;
            const u32 flag = byte_at(rt, at + 0x401u);
            if (i == count) {
                ctx.gpr[2] = flag;
                return;
            }
            at += 1u;
            if (flag != 0u) {
                if (static_cast<s32>(i) < 0) {
                    ctx.gpr[2] = flag;
                    return;
                }
                index = i;
                break;
            }
        }
    }
    const u32 head_address = list + index * 4u;
    u32 node = word(rt, head_address);
    if (node == 0u) {
        ctx.gpr[2] = head_address;
        return;
    }
    for (;;) {
        const u32 entry = word(rt, node);
        if (entry != 0u && call(rt, ctx, 0x08B3E6E8u, {entry}) != 0u) {
            const u32 length = word(rt, entry + 0x10u);
            ctx.gpr[2] = length;
            if (length != 0u) {
                const u32 base_low = word(rt, entry + 0x20u);
                const u32 base_high = word(rt, entry + 0x24u);
                const u32 low = key_low - base_low;
                const u32 borrow = (key_low < low) ? 1u : 0u;
                const u32 high = key_high - base_high - borrow;
                const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
                const u32 magnitude_low = (low ^ sign) - sign;
                const u32 carry = ((low ^ sign) < magnitude_low) ? 1u : 0u;
                const u32 magnitude_high = ((high ^ sign) - sign) - carry;
                const bool negative_high = static_cast<s32>(magnitude_high) < 0;
                ctx.gpr[2] = negative_high ? 1u : 0u;
                const bool within = magnitude_low < length;
                if (!negative_high) ctx.gpr[2] = within ? 1u : 0u;
                const bool matches = !negative_high && (magnitude_high != 0u || !within);
                if (matches) {
                    const u32 wanted = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(entry + 0x16u))));
                    const u32 own = word(rt, holder);
                    const u32 current = call_jalr(rt, ctx, word(rt, own + 0x90u), word(rt, own + 0x90u), {holder});
                    if (wanted == current) {
                        put(rt, entry + 0x20u, key_low);
                        put(rt, entry + 0x24u, key_high);
                        if (call(rt, ctx, 0x08B3E6BCu, {entry}) != 0u) {
                            call(rt, ctx, 0x08B3E65Cu, {entry});
                            put(rt, entry + 0x18u, key_low);
                            put(rt, entry + 0x1Cu, key_high);
                            call(rt, ctx, 0x08B47AB8u, {frame.at(0u)});
                            put(rt, frame.at(0x14u), 0x4E29u);
                            put(rt, frame.at(0x08u), answered);
                            put(rt, frame.at(0x0Cu), tag);
                            call(rt, ctx, 0x08B47AD4u, {frame.at(0u), word(rt, entry + 0x0Cu) + 0x18u});
                            const u32 record = call(rt, ctx, 0x08B47B40u, {frame.at(0u), 0u});
                            put(rt, record + 0x00u, 0u);
                            put(rt, record + 0x04u, 0u);
                            put(rt, record + 0x08u, 0u);
                            put(rt, record + 0x0Cu, 0u);
                            put(rt, record + 0x10u, 0u);
                            put(rt, record + 0x14u, 0u);
                            rt.memory().store8(record, 0u);
                            rt.memory().store16(record + 0x08u, rt.memory().load16(entry));
                            rt.memory().store16(record + 0x0Au, rt.memory().load16(entry + 0x16u));
                            put(rt, record + 0x0Cu, word(rt, entry + 0x0Cu));
                            put(rt, record + 0x14u, word(rt, entry + 0x1Cu));
                            put(rt, record + 0x10u, word(rt, entry + 0x18u));
                            call(rt, ctx, 0x08B79A88u,
                                 {record + 0x18u, word(rt, entry + 0x58u), word(rt, entry + 0x0Cu)});
                            const u32 marker = rt.memory().load16(frame.at(0u));
                            if (byte_at(rt, entry + 0x14u) != 0u || byte_at(rt, entry + 0x15u) != 0u) {
                                call(rt, ctx, 0x08B42A90u,
                                     {holder, 0x4E29u, record, marker, 0u, 1u, 0u, 0u});
                            } else {
                                const u32 link = call(rt, ctx, 0x08B3F3C8u, {holder + 0x8DCu});
                                for (u32 chain = link; chain != 0u; chain = word(rt, chain + 0x08u)) {
                                    const u32 item = word(rt, chain);
                                    const u32 item_tag = rt.memory().load16(item);
                                    const u32 own2 = word(rt, holder);
                                    const u32 current2 =
                                        call_jalr(rt, ctx, word(rt, own2 + 0x90u), word(rt, own2 + 0x90u), {holder});
                                    if (item_tag != current2 && byte_at(rt, item + 5u) != 0u) {
                                        call(rt, ctx, 0x08B42618u, {holder, item, frame.at(0u), 1u});
                                    }
                                }
                            }
                            call(rt, ctx, 0x08B47ACCu, {frame.at(0u)});
                        }
                    }
                }
            }
        }
        node = word(rt, node + 0x08u);
        if (node == 0u) return;
    }
}

// 0x08C53264 (a0 = a 3x3 matrix in row-major floats, a1 = the three-float answer, a2 = the right-hand side): copies both
// into the frame, pivot-searches each row's columns from i+1 on (swapping whole columns and right-hand entries), returns 0
// when a pivot magnitude is zero, otherwise row-reduces through 08B4D650 and solves backwards. v0 = 1 on success.

// 0x08C78E68 (a0 = the buffer object, a1 = the container holding the lookup index): the buffer's underflow. It probes the
// container twice (the first lookup only gates, the second takes the element), then either grows through the element's
// +0x14 virtual, sets the read area up through +0x18/+0x1C, or resets it when no element is left. The element ends at
// self+0x90. v0 is the last call's answer on every exit.

} // namespace
} // namespace new_batch_main_871
} // namespace gt::game

#define NEW871(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_871::name, gt::ReturnKind::kind)
NEW871(0x088C7948u, func_088C7948, Word);
NEW871(0x088C9918u, func_088C9918, Word);
NEW871(0x08A3013Cu, func_08A3013C, Word);
NEW871(0x08B43B3Cu, func_08B43B3C, Word);
