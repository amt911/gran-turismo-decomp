// New batch main 243 (main session): functions called by code already in src/ but never written by hand,
// so no route could compare them with useful inputs. Written as structured C from `tools/disasm`; this is
// a draft batch, unverified until the differential gate runs it.
//
// Skipped: 0x08C677D4 (the printf-style formatter: it lowers `sp` by a run-time amount for the argument
// buffer and its return path hands the stack pointer back through $fp, so its frame cannot be written as
// a plain GuestFrame without modelling that alloca; left for a dedicated pass).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_243_f19 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0 / v1 / f0 as the callee left them (a callee that never sets v0 hands the
// previous one on to the code after it).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments ($f12-f$f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original (a0-a3, t0-t3) and the float registers
// $f12-$f15; v0 / v1 / f0 stay as the callee left them.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keepf(rt, ctx, target, arguments, float_arguments);
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The compiler's virtual calls; the register that holds the function pointer differs between them and a
// callee that never writes v0 hands the caller whatever the original left there.
GuestResult call_slot_fn(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
GuestResult call_slot_table(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;  // `lw v0, 0(object); lw v1, off(v0); jalr v1`
    ctx.gpr[3] = function;
    return call_keep(rt, ctx, function, arguments);
}

// --- 0x08B7394C ---
// A command parser: memset the 0x9C8-byte output, take the record 08B7721C(index - 1, self + 0x4D8), walk
// its text with the varint reader 08B727A4 / 08B727D8, run the L / R / P command loop (08B72704 resolves a
// command byte, 08B72830 applies it), then the final 08B73410 pass with a mode-dependent cursor from
// self (+4, +8, +0x10) or record + 8. Returns 0, or 3 / 5 on the early outs.

// --- 0x08BED390 ---
// vector<T>::insert at a position; T is 0x30 bytes (word 0 = vtable, words +4 / +8, floats +0xC..+0x2C).
// When the vector is full it grows (0x08B35840 allocates, 0x08BE64BC moves the two ranges, 0x08BE58F0
// destroys the old ones); otherwise the last element is copied into the free slot, the tail is shifted up
// one slot (fields +4..+0x2C, the destination's vtable word left alone), the stack temporary built from
// a2 is copied into *position and destroyed by 0x089D6684.

// --- 0x089AC2A8 ---
// Draws a quad or a six-vertex fan: the strip kind comes from 089FA8A0(object); with 4 the six points
// (midpoint + the four corners and the closing corner) go through 089A900C / 089A9064 and the virtual at
// slot 0x10C gets a1 = 5, a2 = 6; otherwise the four corners are built, the virtual at 0x108 runs and the
// virtual at 0x10C gets a1 = 4, a2 = 4. Only points normalized by (f12, f13), which must both be > 0.

// --- 0x08AC8110 ---
// The stream driver's run loop: set the reader up (08B0C99C / 08B0C650), start the two callbacks
// (08AC79B0 over 08B2E314/08B2E134), then pump 08AC7508 / 08AC7488 / 08AC7384 until 0x566 clears or the
// 0x564 flag ends it. The teardown releases 0x570, 0x5BC and the stream; the final block releases 0x574
// and 0x598 and sets 0x569.
void func_08AC8110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const u32 reader = self + 0x438u;
    const u32 request = self + 0x34u;
    const u32 stream = self + 0x640u;
    const u32 lock = self + 8u;
    const u32 buffer = self + 0x5BCu;
    u32 s4 = 0u;
    u32 s0 = 0u;
    u32 a1 = 0u;  // the a1 the asm still holds at each later call that does not set it
    for (;;) {
        a1 = request;
        if (static_cast<s32>(call(rt, ctx, 0x08B0C99Cu, {reader, request, 0u, 0u})) < 0) break;
        a1 = frame.at(0x14u);
        put(rt, frame.at(0x14u), stream);
        put(rt, frame.at(0x18u), 0x20000u);
        s4 = call(rt, ctx, 0x08B0C650u, {reader, frame.at(0x14u)});
        if (static_cast<s32>(s4) < 0) put8(rt, self + 0x566u, 0u);
        s0 = 0u;
        if (byte_u(rt, self + 0x566u) != 0u) {
            a1 = stream;
            if (call(rt, ctx, 0x08AC6FE0u, {buffer, stream, 0x20000u}) != 0u) {
                s0 = word(rt, buffer + 0x30u);
                put(rt, self + 0x5ACu, word(rt, buffer + 0x3Cu));
                put(rt, self + 0x5B0u, word(rt, buffer + 0x40u));
                put(rt, self + 0x5B4u, word(rt, buffer + 0x44u));
                put(rt, self + 0x5A8u, 0u);
                put(rt, self + 0x5B8u, 0u);
            } else {
                put8(rt, self + 0x566u, 0u);
                s0 = 0u;
            }
        }
        if (static_cast<s32>(word(rt, self + 0x598u)) < 0 && byte_u(rt, self + 0x566u) != 0u) {
            call(rt, ctx, 0x08B34888u, {lock});
            a1 = s0;
            put(rt, self + 0x5A0u, s0 << 11);
            put(rt, self + 0x598u,
                call(rt, ctx, 0x08AF0508u, {0xFFFFFFFFu, s0, self + 0x26680u, s0 << 11}));
            put8(rt, self + 0x568u, 1u);
            put(rt, frame.at(0x24u), 0x08AC7E54u);
            put(rt, frame.at(0x28u), self);
            const u32 made = call(rt, ctx, 0x08B2E314u, {6u, 0u});
            const u32 argument = call(rt, ctx, 0x08B2E134u, {made});
            a1 = argument;
            put(rt, self + 0x574u, call(rt, ctx, 0x08AC79B0u, {frame.at(0x24u), argument}));
            call(rt, ctx, 0x08B34B24u, {lock});
        }
        if (byte_u(rt, self + 0x566u) != 0u) {
            put8(rt, self + 0x567u, 1u);
            put(rt, frame.at(0x1Cu), 0x08AC7D2Cu);
            put(rt, frame.at(0x20u), self);
            const u32 made = call(rt, ctx, 0x08B2E314u, {6u, 0u});
            const u32 argument = call(rt, ctx, 0x08B2E134u, {made});
            a1 = argument;
            put(rt, self + 0x570u, call(rt, ctx, 0x08AC79B0u, {frame.at(0x1Cu), argument}));
        }
        u32 s3 = 0u;
        // 08AC8380: 08AC7488 answers whether a piece is ready; when it is, one 08AC7384 / 08B0C650
        // read step runs and the next 08AC8380 sees s3 non-zero, which tears the piece down.
        for (;;) {
            if (byte_u(rt, self + 0x566u) == 0u || s3 != 0u) break;
            s3 = call(rt, ctx, 0x08AC7508u, {buffer});  // the `jal` delay slot takes the previous call's v0 into s3
            const u32 ready = call(rt, ctx, 0x08AC7488u, {buffer});
            if (ready == 0u) {
                call(rt, ctx, 0x08B2E2B8u, {0x4E20u});
                continue;
            }
            // 08AC82CC: one read step.
            a1 = frame.at(0u);
            const u32 result = call(rt, ctx, 0x08AC7384u, {buffer, frame.at(0u), frame.at(4u), frame.at(8u)});
            u32 v1 = word(rt, frame.at(4u));
            if (result == 0u) {
                put8(rt, self + 0x566u, 0u);
                break;
            }
            const u32 amount = word(rt, frame.at(8u));
            if (v1 == 0u) continue;  // back to 08AC8380, which tears down (s3 is set)
            const u32 step_a3 = s4 != amount ? 0u : frame.at(8u);  // a3 at 0x08AC831C: 0 after the seek path, else sp+8
            if (s4 != amount) {
                ctx.gpr[3] = v1;
                a1 = 0u;
                const GuestResult advanced = call_keep(rt, ctx, 0x08B0C5C0u, {reader, 0u, amount, 0u});
                if (static_cast<s32>(advanced.v1) < 0) put8(rt, self + 0x566u, 0u);
                if (byte_u(rt, self + 0x566u) == 0u) break;  // only this path tests the flag (0x08AC830C)
                v1 = word(rt, frame.at(4u));  // the `beqz` delay slot at 0x08AC8314 reloads it on this path
            }
            s4 = amount;
            a1 = frame.at(0xCu);
            put(rt, frame.at(0xCu), word(rt, frame.at(0u)));
            put(rt, frame.at(0x10u), v1);
            const u32 consumed = call(rt, ctx, 0x08B0C650u, {reader, frame.at(0xCu), amount, step_a3});
            s4 += consumed;
            a1 = consumed;
            if (consumed != word(rt, frame.at(4u))) put8(rt, self + 0x566u, 0u);
            if (byte_u(rt, self + 0x566u) == 0u) break;
            if (call(rt, ctx, 0x08AC7428u, {buffer, consumed, amount, step_a3}) == 0u) put8(rt, self + 0x566u, 0u);
            if (byte_u(rt, self + 0x566u) == 0u) break;
            continue;  // back to 08AC8380, which tears down (s3 is set)
        }
        // Teardown at 08AC83BC; a0 is always self+0x570.
        const u32 callback = word(rt, self + 0x570u);
        put8(rt, self + 0x567u, 0u);
        if (callback != 0u) {
            call(rt, ctx, 0x08AC69C0u, {callback, a1});
            put(rt, self + 0x570u, 0u);
        }
        call(rt, ctx, 0x08AC7140u, {buffer, a1});
        call(rt, ctx, 0x08B0C778u, {reader, a1});
        call(rt, ctx, 0x08B34888u, {lock, a1});
        u32 flag = 0u;
        if (byte_u(rt, self + 0x566u) != 0u) flag = byte_u(rt, self + 0x564u);
        call(rt, ctx, 0x08B34B24u, {lock, a1});
        if (flag == 0u) break;
    }
    // Final block (08AC840C): release the last callback and the stream, mark the driver finished.
    call(rt, ctx, 0x08AC7E5Cu, {self, a1});
    call(rt, ctx, 0x08B34888u, {lock, a1});
    const u32 callback = word(rt, self + 0x574u);
    put8(rt, self + 0x568u, 0u);
    put(rt, self + 0x574u, 0u);  // the `jal` delay slot: written before the callee runs
    call(rt, ctx, 0x08B34B24u, {lock, a1});
    u32 stream_handle = word(rt, self + 0x598u);
    if (callback != 0u) {
        call(rt, ctx, 0x08AC69C0u, {callback, a1});
        stream_handle = word(rt, self + 0x598u);
    }
    call(rt, ctx, 0x08AF07C8u, {stream_handle, 1u});
    put8(rt, self + 0x569u, 1u);
    ctx.gpr[2] = 1u;
}

// --- 0x088C2A9C ---
// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.

} // namespace
} // namespace new_batch_main_243_f19
} // namespace gt::game

#define MAIN243(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_243_f19::name, gt::ReturnKind::kind)
MAIN243(0x08AC8110u, func_08AC8110, Word);
