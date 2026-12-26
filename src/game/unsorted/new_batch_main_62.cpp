// New batch, main session 62: 80 mid-size functions (576-640 bytes) the recompiler emitted, none decompiled before, written by
// hand as structured C from `tools.disasm`. v0 / v1 are left as the original leaves them on every path (a callee that never writes
// v0 hands the previous value on). Stack temporaries the callees fill in are modelled in the GuestFrame at the original offsets.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_62 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v0 holds the target and v1 the vtable.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 signed_byte(u32 value) { return static_cast<u32>(static_cast<std::int8_t>(value)); }

// --- 0x088B1F60 (frame 0xC0): a0 = this, a1 = s3, a2 = source block.


// --- 0x088DBC40 (frame 0x40): a0 = this. Two passes over the entries; the first classifies them into a byte array on the frame,
// the second gives each marked entry a slot in the table at this + 0x130. v0 ends as the frame address of the byte past the last entry.
void func_088DBC40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 count_first = call(rt, ctx, 0x088D9F80u, {self});
    const u32 limit = call(rt, ctx, 0x088DAA8Cu, {self});
    if (!(static_cast<s32>(limit) < static_cast<s32>(count_first))) return;
    u32 index = 0u;
    u32 stride = 0u;
    for (;;) {
        const u32 count = call(rt, ctx, 0x088D9F80u, {self});
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) break;
        put_byte(rt, frame.at(index), 0u);
        const u32 kind = call(rt, ctx, 0x088E4754u, {word(rt, self + 0x640u), index});
        if (kind == 2u) {
            call(rt, ctx, 0x088DB3CCu, {self, index});
        } else if (kind == 3u) {
            const GuestResult r = call_full(rt, ctx, 0x088E472Cu, {word(rt, self + 0x640u), index});
            put(rt, self + 8u * index + 0x58u, r.v0);
            put(rt, self + 8u * index + 0x5Cu, r.v1);
            if (r.v0 != 0xFFFFFFFFu || r.v1 != 0xFFFFFFFFu) {
                const u32 entry = word(rt, self + 0xC0u) + stride;
                const u32 value = call(rt, ctx, 0x088E4744u, {word(rt, self + 0x640u), index});
                call(rt, ctx, 0x088E7EBCu, {entry, value});
            }
        } else if (kind == 1u) {
            put_byte(rt, frame.at(index), kind);
        }
        ++index;
        stride += 0x2F8u;
    }
    const u32 slots = call(rt, ctx, 0x088DAA8Cu, {self});
    const GuestResult pair = call_full(rt, ctx, 0x088D9C70u, {self});
    u32 j = 0u;
    stride = 0u;
    for (;;) {
        const u32 count = call(rt, ctx, 0x088D9F80u, {self});
        ctx.gpr[2] = frame.at(j);
        if (!(static_cast<s32>(j) < static_cast<s32>(count))) break;
        if (byte_at(rt, frame.at(j)) != 0u) {
            const u32 found = call(rt, ctx, 0x088E7F14u, {word(rt, self + 0xC0u) + stride});
            u32 s0 = pair.v0;
            u32 s1 = pair.v1;
            u32 slot_arg = found;
            if (found == 0xFFFFFFFFu) {
                s0 = 0xFFFFFFFFu;
                s1 = 0xFFFFFFFFu;
                slot_arg = 0xFFFFFFFFu;
                if (static_cast<s32>(slots) > 0) {
                    const u32 table = word(rt, self + 0x130u);
                    for (u32 k = 0; k != slots; ++k) {
                        if (static_cast<std::int8_t>(byte_at(rt, table + 0x50u + k)) == -1) {
                            put_byte(rt, table + 0x50u + k, j);
                            s0 = pair.v0;
                            s1 = pair.v1;
                            slot_arg = k;
                            break;
                        }
                    }
                }
            }
            call(rt, ctx, 0x088E5234u, {word(rt, self + 0x640u), j, slot_arg, ctx.gpr[7], s0, s1});
            put(rt, self + 8u * j + 0x58u, s0);
            put(rt, self + 8u * j + 0x5Cu, s1);
        }
        ++j;
        stride += 0x2F8u;
    }
    ctx.gpr[2] = frame.at(j);
}


// --- 0x0881B40C (frame 0x10): a0 = destination record, a1 = source record. Header block, a counted table, two 0x190-byte blocks, then 30 chained calls.


// --- 0x08995F54 (frame 0x50): a0 = 1 and a1 = 0xFFFF registers eight tables / callbacks (the last seven through a 8-byte stack pair each);
// a0 = 0 and a1 = 0xFFFF tail-calls the matching teardown. v0 = 1 for any other a0, 0xFFFF for any other a1.


// --- 0x08A6A6F0 / 0x08A6FDF0 (frame 0x40): a0 = the output string (a pointer to its character data, header at -0xC), a1 = an object whose virtual
// getter (slot 0xC) fills a string pointer on the frame. Each character is copied out: 7..13 (the control characters) as a two-byte escape from a
// table, printable ones pushed back one by one, anything else formatted into a 10-byte buffer. v0 = a0.
struct EscapeStrings {
    u32 quote;           // the quote written before and after (and passed to the scan call)
    u32 escapes[7];      // in jump-table order for the characters 7, 8, 9, 10, 11, 12, 13
    u32 hex_format;      // format for any other character
};
void escape_string(Runtime &rt, AllegrexContext &ctx, const EscapeStrings &strings) {
    const u32 out = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    call_virtual(rt, ctx, object, 0xCu, {frame.at(4), object});
    u32 text = word(rt, frame.at(4));
    call(rt, ctx, 0x08B85EB8u, {out, strings.quote, frame.at(1)});
    u32 c = byte_at(rt, text);
    while (c != 0u) {
        const s32 ch = static_cast<s32>(signed_byte(c));
        const u32 control = static_cast<u32>(ch) - 7u;
        if (control < 7u) {
            call(rt, ctx, 0x08BEED1Cu, {out, strings.escapes[control], 2u});
        } else if (static_cast<u32>(ch) - 0x20u < 0x5Fu) {
            const u32 data = word(rt, out);
            const u32 grown = word(rt, data - 0xCu) + 1u;
            if (word(rt, data - 8u) < grown || static_cast<s32>(word(rt, data - 4u)) > 0) call(rt, ctx, 0x08B864ECu, {out, grown});
            const u32 current = word(rt, out);
            put_byte(rt, current + word(rt, current - 0xCu), static_cast<u32>(ch));
            const u32 base = word(rt, out);
            put(rt, base - 4u, 0u);
            put(rt, base - 0xCu, grown);
            put_byte(rt, base + grown, 0u);
        } else {
            call(rt, ctx, 0x08B3767Cu, {frame.at(8), 10u, strings.hex_format, static_cast<u32>(ch)});
            const u32 length = call(rt, ctx, 0x08B35F60u, {frame.at(8)});
            call(rt, ctx, 0x08BEED1Cu, {out, frame.at(8), length});
        }
        ++text;
        c = byte_at(rt, text);
    }
    call(rt, ctx, 0x08BEED1Cu, {out, strings.quote, 1u});
    const u32 data = word(rt, frame.at(4));
    const u32 header = data - 0xCu;
    ctx.gpr[2] = out;
    if (header != 0x08D74FD0u) {
        const u32 refs = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (!(static_cast<s32>(refs) > 0)) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0)});
        ctx.gpr[2] = out;
    }
}
// --- 0x0884B224 (frame 0x60): a0 = a string-like object (kept at sp + 0x20). Opens a scope, looks up an object, reads six values from it (three
// pairs of getters) and assigns each, through a temporary on the frame, to the six slots of the record at +0x14 of a new object built at sp + 0x1C.


// --- 0x08A13BE0 (frame 0xA0): a0 = a worker object. A loop that runs until the byte at +0x41 is set: each round advances the state machine
// 0x08A1369C / 0x08A13604 / 0x08A13654, rebuilds the record at +0x178 and, when the queue at +0x240 reports a request, services it. v0 = the byte at +0x41.


// --- 0x0888BD14 (frame 0xE0): a0 = this, a1 = key, a2 = array of u16 ids, a3 = count, t0 / t1 = flags (low byte). Three passes over the ids: toggle the

// --- 0x08A43958 (frame 0x40): a0 = this, a1 / a2 = holders of two objects (*a1, *a2). Builds the two virtual-getter strings (slot 0xC) and hands them to
// 0x08A42F54 / 0x08A436A0; when *a2 is null the second string is the empty one 0x08CF6ED8, when 0x08A76F20 accepts *a2 the first holder's string is combined with *a2 instead.


// --- 0x08BFA3E0 (frame 0x40): a merge step over 8-byte elements (first a0, middle a1, last a2, lengths a3 / t0, scratch buffer t1 with room for t2 elements, t3 a pass-through).

// --- 0x08B931BC (frame 0x50): a vector of 8-byte elements (start +0, finish +4, end of storage +8) fill-insert: a0 = the vector, a1 = the position,
} // namespace
} // namespace new_batch_main_62
} // namespace gt::game

#define NEW62(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_62::name, gt::ReturnKind::kind)
NEW62(0x088DBC40u, func_088DBC40, Word);
// REGS-END
