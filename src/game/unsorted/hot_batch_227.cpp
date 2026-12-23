// Hot batch 227: sixty-four- to eighty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_227 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

// A `jal` with a0.. loaded from `arguments` first; v0 / v1 / f0 as the callee left them.
std::uint32_t call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                        std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Mode 0: a word from a frame slot goes through 0899DD60 and 0899D064 (value in f12); 08A87EEC gets the frame's sp+0 slot. The old object is released by 08A5BAD8 when it differs from that slot; both slots are then released by 08A5B9EC. Mode 1: the same first call; the object's vtable slot 0x54 runs on it, its f0 goes to 0899D06C, then the slot is released. Other modes return v0 = 1.
void func_0899E7A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (G[6] == 0u) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x0899DD60u);
        const std::uint32_t value = word(rt, frame.at(4u));
        if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x0899D064u);
        ctx.fpr[12] = ctx.fpr[0];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == 1u) {
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x0899DD60u);
            const std::uint32_t value = word(rt, frame.at(4u));
            if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t obj = word(rt, object);
            if (obj == 0u) { G[4] = 0x08CA485Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t vtable = word(rt, obj);
            G[3] = vtable;
            G[2] = word(rt, vtable + 0x54u);
            G[4] = obj;
            call_here(rt, ctx, G[2]);
            ctx.fpr[12] = ctx.fpr[0];
            G[4] = value;
            call_here(rt, ctx, 0x0899D06Cu);
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// Mode 0: 088547C4 fills a frame slot, 08854678 takes its word; 088A62C4 gives a value that 08A85B1C stores into sp+8; sp+8 is released by 08A5BAD8 when the input differs, then both slots by 08A5B9EC. Other modes: 088547C4 on sp+0, 08854678 on that word, then the object's vtable slot 0x3C runs on the object and 088A62E4 gets its result; sp+0 is released.
void func_08856EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[7]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A62C4u); G[16] = frame.at(8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = word(rt, G[17]); G[18] = G[2]; if (G[16] == 0u) { G[4] = 0x08C9E14Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x088A62E4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// Mode > 0 (signed): 088297A8 fills a slot, 088294D0 takes its word, the slot is released (its result kept); the object's vtable slots 0xDC and 0xD8 run in turn; 08864AC8 combines the three results; 08A97A6C stores into sp+0; the input is released by 08A5BAD8 when it differs, then sp+0 by 08A5B9EC. Other modes: nothing.
void func_08833850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (static_cast<std::int32_t>(G[6]) > 0) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x088297A8u);
        const std::uint32_t value = word(rt, slot);
        if (value == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x088294D0u);
        const std::uint32_t r1 = G[2];
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        const std::uint32_t obj1 = word(rt, object);
        if (obj1 == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj1);
        G[4] = obj1;
        G[2] = word(rt, G[3] + 0xDCu);
        G[5] = 0u;
        call_here(rt, ctx, G[2]);
        const std::uint32_t r_dc = G[2];
        const std::uint32_t obj2 = word(rt, object);
        if (obj2 == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj2);
        G[2] = word(rt, G[3] + 0xD8u);
        G[4] = obj2;
        call_here(rt, ctx, G[2]);
        G[6] = G[2];
        G[4] = r1;
        G[5] = r_dc;
        call_here(rt, ctx, 0x08864AC8u);
        G[5] = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Tree walk over the node list at a0+8: each node's text (+0x10, length at -0xC) is compared with the key at [a1] by 08B36170 (its result, if non-zero, replaces the length difference); the walk goes left (+0xC) when the result is negative and right (+8) otherwise, remembering the last node gone right. When no node was passed right the result is the list head (a0+4); otherwise the final comparison picks the remembered node when the difference is not negative. Returns that node in v0.
void func_08B93D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x2Cu), G[31]);
    const std::uint32_t head = G[4] + 4u;
    const std::uint32_t key_ref = G[5];
    std::uint32_t found = head;
    std::uint32_t node = word(rt, G[4] + 8u);
    if (node != 0u) {
        const std::uint32_t key = word(rt, key_ref);
        do {
            const std::uint32_t node_data = word(rt, node + 0x10u);
            G[5] = key;
            const std::uint32_t node_len = word(rt, node_data - 0xCu);
            put(rt, frame.at(4u), node_len);
            const std::uint32_t key_len = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_len);
            std::uint32_t diff = node_len - key_len;
            G[6] = word(rt, key_len < node_len ? frame.at(0u) : frame.at(4u));
            G[4] = node_data;
            call_here(rt, ctx, 0x08B36170u);
            if (G[2] != 0u) diff = G[2];
            std::uint32_t next;
            if (static_cast<std::int32_t>(diff) < 0) {
                next = word(rt, node + 0xCu);
            } else {
                next = word(rt, node + 8u);
                found = node;
            }
            node = next;
        } while (node != 0u);
    }
    if (found != head) {
        const std::uint32_t key = word(rt, key_ref);
        const std::uint32_t key_len = word(rt, key - 0xCu);
        put(rt, frame.at(0u), key_len);
        const std::uint32_t node_data = word(rt, found + 0x10u);
        const std::uint32_t node_len = word(rt, node_data - 0xCu);
        put(rt, frame.at(4u), node_len);
        G[6] = word(rt, node_len < key_len ? frame.at(4u) : frame.at(0u));
        G[4] = key;
        G[5] = node_data;
        call_here(rt, ctx, 0x08B36170u);
        std::uint32_t diff = key_len - node_len;
        if (G[2] != 0u) diff = G[2];
        G[2] = static_cast<std::int32_t>(diff) >= 0 ? found : head;
    } else {
        G[2] = head;
    }
}
// Mode 2: 08969244 on sp+8; 08A0FD80 stores the object's two words into sp+4 and sp+0 (a1 = object, object+4); the object's vtable slot 0x1C0 runs with the three frame words as arguments; the three slots are released. Mode 3: the same with 089AB370 and four words. Other modes: v0 = 3.
void func_08969500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[31]);
    const std::uint32_t slot8 = frame.at(8u);
    const std::uint32_t slot4 = frame.at(4u);
    const std::uint32_t object = G[7];
    const std::uint32_t mode = G[6];
    G[2] = 2u;
    G[4] = slot8;
    if (mode == 2u) {
        call_here(rt, ctx, 0x08969244u);
        G[5] = object;
        G[4] = slot4;
        call_here(rt, ctx, 0x08A0FD80u);
        G[4] = frame.at(0u);
        G[5] = object + 4u;
        call_here(rt, ctx, 0x08A0FD80u);
        const std::uint32_t inner = word(rt, slot8);
        G[4] = 0x08CA2880u;
        if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[2] = word(rt, inner);
        G[6] = word(rt, slot4);
        G[7] = word(rt, frame.at(0u));
        G[3] = word(rt, G[2] + 0x1C0u);
        G[5] = 0u;
        G[4] = inner;
        call_here(rt, ctx, G[3]);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot4;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 3u;
        G[4] = frame.at(0u);
        const std::uint32_t slot12 = frame.at(0xCu);
        if (mode == 3u) {
            call_here(rt, ctx, 0x08969244u);
            G[5] = object;
            G[4] = slot4;
            call_here(rt, ctx, 0x089AB370u);
            G[5] = object + 4u;
            G[4] = slot8;
            call_here(rt, ctx, 0x08A0FD80u);
            G[5] = object + 8u;
            G[4] = slot12;
            call_here(rt, ctx, 0x08A0FD80u);
            const std::uint32_t inner = word(rt, frame.at(0u));
            G[4] = 0x08CA2880u;
            if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[2] = word(rt, inner);
            G[5] = word(rt, slot4);
            G[6] = word(rt, slot8);
            G[3] = word(rt, G[2] + 0x1C0u);
            G[7] = word(rt, slot12);
            G[4] = inner;
            call_here(rt, ctx, G[3]);
            G[4] = slot12;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot8;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot4;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// Mode 0: 088547C4 fills a frame slot, 08854678 takes its word; 088A6304 gives a value that 08A85B1C stores into sp+8; sp+8 is released by 08A5BAD8 when the input differs, then both slots by 08A5B9EC. Other modes: 088547C4 on sp+0, 08854678 on that word, then the object's vtable slot 0x3C runs on the object and 088A6324 gets its result; sp+0 is released.
void func_08856FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[7]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A6304u); G[16] = frame.at(8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = word(rt, G[17]); G[18] = G[2]; if (G[16] == 0u) { G[4] = 0x08C9E14Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x088A6324u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// Mode 0: 088547C4 fills a frame slot, 08854678 takes its word; 088A6344 gives a value that 08A85B1C stores into sp+8; sp+8 is released by 08A5BAD8 when the input differs, then both slots by 08A5B9EC. Other modes: 088547C4 on sp+0, 08854678 on that word, then the object's vtable slot 0x3C runs on the object and 088A6364 gets its result; sp+0 is released.
void func_088570F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[7]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A6344u); G[16] = frame.at(8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = word(rt, G[17]); G[18] = G[2]; if (G[16] == 0u) { G[4] = 0x08C9E14Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x088A6364u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// Mode 0: 088547C4 fills a frame slot, 08854678 takes its word; 088A63D4 gives a value that 08A85B1C stores into sp+8; sp+8 is released by 08A5BAD8 when the input differs, then both slots by 08A5B9EC. Other modes: 088547C4 on sp+0, 08854678 on that word, then the object's vtable slot 0x3C runs on the object and 088A63F4 gets its result; sp+0 is released.
void func_088572F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[7]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A63D4u); G[16] = frame.at(8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9E188u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = word(rt, G[17]); G[18] = G[2]; if (G[16] == 0u) { G[4] = 0x08C9E14Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x088A63F4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0899E8A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (G[6] == 0u) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x0899DD60u);
        const std::uint32_t value = word(rt, frame.at(4u));
        if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x0899D0C8u);
        ctx.fpr[12] = ctx.fpr[0];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == 1u) {
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x0899DD60u);
            const std::uint32_t value = word(rt, frame.at(4u));
            if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t obj = word(rt, object);
            if (obj == 0u) { G[4] = 0x08CA485Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t vtable = word(rt, obj);
            G[3] = vtable;
            G[2] = word(rt, vtable + 0x54u);
            G[4] = obj;
            call_here(rt, ctx, G[2]);
            ctx.fpr[12] = ctx.fpr[0];
            G[4] = value;
            call_here(rt, ctx, 0x0899D0D0u);
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
void func_0899EB14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (G[6] == 0u) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x0899DD60u);
        const std::uint32_t value = word(rt, frame.at(4u));
        if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x0899D100u);
        ctx.fpr[12] = ctx.fpr[0];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == 1u) {
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x0899DD60u);
            const std::uint32_t value = word(rt, frame.at(4u));
            if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t obj = word(rt, object);
            if (obj == 0u) { G[4] = 0x08CA485Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t vtable = word(rt, obj);
            G[3] = vtable;
            G[2] = word(rt, vtable + 0x54u);
            G[4] = obj;
            call_here(rt, ctx, G[2]);
            ctx.fpr[12] = ctx.fpr[0];
            G[4] = value;
            call_here(rt, ctx, 0x0899D108u);
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
void func_0899F2D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (G[6] == 0u) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x0899DD60u);
        const std::uint32_t value = word(rt, frame.at(4u));
        if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x0899D164u);
        ctx.fpr[12] = ctx.fpr[0];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == 1u) {
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x0899DD60u);
            const std::uint32_t value = word(rt, frame.at(4u));
            if (value == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t obj = word(rt, object);
            if (obj == 0u) { G[4] = 0x08CA485Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t vtable = word(rt, obj);
            G[3] = vtable;
            G[2] = word(rt, vtable + 0x54u);
            G[4] = obj;
            call_here(rt, ctx, G[2]);
            ctx.fpr[12] = ctx.fpr[0];
            G[4] = value;
            call_here(rt, ctx, 0x0899D16Cu);
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
void func_088339F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (static_cast<std::int32_t>(G[6]) > 0) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x088297A8u);
        const std::uint32_t value = word(rt, slot);
        if (value == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x088294D0u);
        const std::uint32_t r1 = G[2];
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        const std::uint32_t obj1 = word(rt, object);
        if (obj1 == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj1);
        G[4] = obj1;
        G[2] = word(rt, G[3] + 0xDCu);
        G[5] = 0u;
        call_here(rt, ctx, G[2]);
        const std::uint32_t r_dc = G[2];
        const std::uint32_t obj2 = word(rt, object);
        if (obj2 == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj2);
        G[2] = word(rt, G[3] + 0xD8u);
        G[4] = obj2;
        call_here(rt, ctx, G[2]);
        G[6] = G[2];
        G[4] = r1;
        G[5] = r_dc;
        call_here(rt, ctx, 0x0885EEC0u);
        G[5] = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_08850750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (static_cast<std::int32_t>(G[6]) > 0) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x088547C4u);
        const std::uint32_t value = word(rt, slot);
        if (value == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x08854678u);
        const std::uint32_t r1 = G[2];
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        const std::uint32_t obj1 = word(rt, object);
        if (obj1 == 0u) { G[4] = 0x08C9D394u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj1);
        G[4] = obj1;
        G[2] = word(rt, G[3] + 0xDCu);
        G[5] = 0u;
        call_here(rt, ctx, G[2]);
        const std::uint32_t r_dc = G[2];
        const std::uint32_t obj2 = word(rt, object);
        if (obj2 == 0u) { G[4] = 0x08C9D394u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj2);
        G[2] = word(rt, G[3] + 0xD8u);
        G[4] = obj2;
        call_here(rt, ctx, G[2]);
        G[6] = G[2];
        G[4] = r1;
        G[5] = r_dc;
        call_here(rt, ctx, 0x088A7628u);
        G[5] = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_08850854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[31]);
    const std::uint32_t target = G[4];
    const std::uint32_t object = G[7];
    if (static_cast<std::int32_t>(G[6]) > 0) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x088547C4u);
        const std::uint32_t value = word(rt, slot);
        if (value == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = value;
        call_here(rt, ctx, 0x08854678u);
        const std::uint32_t r1 = G[2];
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        const std::uint32_t obj1 = word(rt, object);
        if (obj1 == 0u) { G[4] = 0x08C9D394u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj1);
        G[4] = obj1;
        G[2] = word(rt, G[3] + 0xDCu);
        G[5] = 0u;
        call_here(rt, ctx, G[2]);
        const std::uint32_t r_dc = G[2];
        const std::uint32_t obj2 = word(rt, object);
        if (obj2 == 0u) { G[4] = 0x08C9D394u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, obj2);
        G[2] = word(rt, G[3] + 0xD8u);
        G[4] = obj2;
        call_here(rt, ctx, G[2]);
        G[6] = G[2];
        G[4] = r1;
        G[5] = r_dc;
        call_here(rt, ctx, 0x088A6ABCu);
        G[5] = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, frame.at(0u));
        if (target != frame.at(0u)) { G[4] = target; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_08BAED18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x2Cu), G[31]);
    const std::uint32_t head = G[4] + 4u;
    const std::uint32_t key_ref = G[5];
    std::uint32_t found = head;
    std::uint32_t node = word(rt, G[4] + 8u);
    if (node != 0u) {
        const std::uint32_t key = word(rt, key_ref);
        do {
            const std::uint32_t node_data = word(rt, node + 0x10u);
            G[5] = key;
            const std::uint32_t node_len = word(rt, node_data - 0xCu);
            put(rt, frame.at(4u), node_len);
            const std::uint32_t key_len = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_len);
            std::uint32_t diff = node_len - key_len;
            G[6] = word(rt, key_len < node_len ? frame.at(0u) : frame.at(4u));
            G[4] = node_data;
            call_here(rt, ctx, 0x08B36170u);
            if (G[2] != 0u) diff = G[2];
            std::uint32_t next;
            if (static_cast<std::int32_t>(diff) < 0) {
                next = word(rt, node + 0xCu);
            } else {
                next = word(rt, node + 8u);
                found = node;
            }
            node = next;
        } while (node != 0u);
    }
    if (found != head) {
        const std::uint32_t key = word(rt, key_ref);
        const std::uint32_t key_len = word(rt, key - 0xCu);
        put(rt, frame.at(0u), key_len);
        const std::uint32_t node_data = word(rt, found + 0x10u);
        const std::uint32_t node_len = word(rt, node_data - 0xCu);
        put(rt, frame.at(4u), node_len);
        G[6] = word(rt, node_len < key_len ? frame.at(4u) : frame.at(0u));
        G[4] = key;
        G[5] = node_data;
        call_here(rt, ctx, 0x08B36170u);
        std::uint32_t diff = key_len - node_len;
        if (G[2] != 0u) diff = G[2];
        G[2] = static_cast<std::int32_t>(diff) >= 0 ? found : head;
    } else {
        G[2] = head;
    }
}
void func_08C316C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x2Cu), G[31]);
    const std::uint32_t head = G[4] + 4u;
    const std::uint32_t key_ref = G[5];
    std::uint32_t found = head;
    std::uint32_t node = word(rt, G[4] + 8u);
    if (node != 0u) {
        const std::uint32_t key = word(rt, key_ref);
        do {
            const std::uint32_t node_data = word(rt, node + 0x10u);
            G[5] = key;
            const std::uint32_t node_len = word(rt, node_data - 0xCu);
            put(rt, frame.at(4u), node_len);
            const std::uint32_t key_len = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_len);
            std::uint32_t diff = node_len - key_len;
            G[6] = word(rt, key_len < node_len ? frame.at(0u) : frame.at(4u));
            G[4] = node_data;
            call_here(rt, ctx, 0x08B36170u);
            if (G[2] != 0u) diff = G[2];
            std::uint32_t next;
            if (static_cast<std::int32_t>(diff) < 0) {
                next = word(rt, node + 0xCu);
            } else {
                next = word(rt, node + 8u);
                found = node;
            }
            node = next;
        } while (node != 0u);
    }
    if (found != head) {
        const std::uint32_t key = word(rt, key_ref);
        const std::uint32_t key_len = word(rt, key - 0xCu);
        put(rt, frame.at(0u), key_len);
        const std::uint32_t node_data = word(rt, found + 0x10u);
        const std::uint32_t node_len = word(rt, node_data - 0xCu);
        put(rt, frame.at(4u), node_len);
        G[6] = word(rt, node_len < key_len ? frame.at(4u) : frame.at(0u));
        G[4] = key;
        G[5] = node_data;
        call_here(rt, ctx, 0x08B36170u);
        std::uint32_t diff = key_len - node_len;
        if (G[2] != 0u) diff = G[2];
        G[2] = static_cast<std::int32_t>(diff) >= 0 ? found : head;
    } else {
        G[2] = head;
    }
}
void func_08C4E950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x2Cu), G[31]);
    const std::uint32_t head = G[4] + 4u;
    const std::uint32_t key_ref = G[5];
    std::uint32_t found = head;
    std::uint32_t node = word(rt, G[4] + 8u);
    if (node != 0u) {
        const std::uint32_t key = word(rt, key_ref);
        do {
            const std::uint32_t node_data = word(rt, node + 0x10u);
            G[5] = key;
            const std::uint32_t node_len = word(rt, node_data - 0xCu);
            put(rt, frame.at(4u), node_len);
            const std::uint32_t key_len = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_len);
            std::uint32_t diff = node_len - key_len;
            G[6] = word(rt, key_len < node_len ? frame.at(0u) : frame.at(4u));
            G[4] = node_data;
            call_here(rt, ctx, 0x08B36170u);
            if (G[2] != 0u) diff = G[2];
            std::uint32_t next;
            if (static_cast<std::int32_t>(diff) < 0) {
                next = word(rt, node + 0xCu);
            } else {
                next = word(rt, node + 8u);
                found = node;
            }
            node = next;
        } while (node != 0u);
    }
    if (found != head) {
        const std::uint32_t key = word(rt, key_ref);
        const std::uint32_t key_len = word(rt, key - 0xCu);
        put(rt, frame.at(0u), key_len);
        const std::uint32_t node_data = word(rt, found + 0x10u);
        const std::uint32_t node_len = word(rt, node_data - 0xCu);
        put(rt, frame.at(4u), node_len);
        G[6] = word(rt, node_len < key_len ? frame.at(4u) : frame.at(0u));
        G[4] = key;
        G[5] = node_data;
        call_here(rt, ctx, 0x08B36170u);
        std::uint32_t diff = key_len - node_len;
        if (G[2] != 0u) diff = G[2];
        G[2] = static_cast<std::int32_t>(diff) >= 0 ? found : head;
    } else {
        G[2] = head;
    }
}
void func_08969880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[31]);
    const std::uint32_t slot8 = frame.at(8u);
    const std::uint32_t slot4 = frame.at(4u);
    const std::uint32_t object = G[7];
    const std::uint32_t mode = G[6];
    G[2] = 2u;
    G[4] = slot8;
    if (mode == 2u) {
        call_here(rt, ctx, 0x08969244u);
        G[5] = object;
        G[4] = slot4;
        call_here(rt, ctx, 0x08A0FD80u);
        G[4] = frame.at(0u);
        G[5] = object + 4u;
        call_here(rt, ctx, 0x08A0FD80u);
        const std::uint32_t inner = word(rt, slot8);
        G[4] = 0x08CA2880u;
        if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[2] = word(rt, inner);
        G[6] = word(rt, slot4);
        G[7] = word(rt, frame.at(0u));
        G[3] = word(rt, G[2] + 0x1CCu);
        G[5] = 0u;
        G[4] = inner;
        call_here(rt, ctx, G[3]);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot4;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 3u;
        G[4] = frame.at(0u);
        const std::uint32_t slot12 = frame.at(0xCu);
        if (mode == 3u) {
            call_here(rt, ctx, 0x08969244u);
            G[5] = object;
            G[4] = slot4;
            call_here(rt, ctx, 0x089AB370u);
            G[5] = object + 4u;
            G[4] = slot8;
            call_here(rt, ctx, 0x08A0FD80u);
            G[5] = object + 8u;
            G[4] = slot12;
            call_here(rt, ctx, 0x08A0FD80u);
            const std::uint32_t inner = word(rt, frame.at(0u));
            G[4] = 0x08CA2880u;
            if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[2] = word(rt, inner);
            G[5] = word(rt, slot4);
            G[6] = word(rt, slot8);
            G[3] = word(rt, G[2] + 0x1CCu);
            G[7] = word(rt, slot12);
            G[4] = inner;
            call_here(rt, ctx, G[3]);
            G[4] = slot12;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot8;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot4;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
void func_089FF69C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[31]);
    const std::uint32_t slot8 = frame.at(8u);
    const std::uint32_t slot4 = frame.at(4u);
    const std::uint32_t object = G[7];
    const std::uint32_t mode = G[6];
    G[2] = 2u;
    G[4] = slot8;
    if (mode == 2u) {
        call_here(rt, ctx, 0x089FF65Cu);
        G[5] = object;
        G[4] = slot4;
        call_here(rt, ctx, 0x08A0FD80u);
        G[4] = frame.at(0u);
        G[5] = object + 4u;
        call_here(rt, ctx, 0x08A0FD80u);
        const std::uint32_t inner = word(rt, slot8);
        G[4] = 0x08CA8A30u;
        if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[2] = word(rt, inner);
        G[6] = word(rt, slot4);
        G[7] = word(rt, frame.at(0u));
        G[3] = word(rt, G[2] + 0x1D0u);
        G[5] = 0u;
        G[4] = inner;
        call_here(rt, ctx, G[3]);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot4;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 3u;
        G[4] = frame.at(0u);
        const std::uint32_t slot12 = frame.at(0xCu);
        if (mode == 3u) {
            call_here(rt, ctx, 0x089FF65Cu);
            G[5] = object;
            G[4] = slot4;
            call_here(rt, ctx, 0x089AB370u);
            G[5] = object + 4u;
            G[4] = slot8;
            call_here(rt, ctx, 0x08A0FD80u);
            G[5] = object + 8u;
            G[4] = slot12;
            call_here(rt, ctx, 0x08A0FD80u);
            const std::uint32_t inner = word(rt, frame.at(0u));
            G[4] = 0x08CA8A30u;
            if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[2] = word(rt, inner);
            G[5] = word(rt, slot4);
            G[6] = word(rt, slot8);
            G[3] = word(rt, G[2] + 0x1D0u);
            G[7] = word(rt, slot12);
            G[4] = inner;
            call_here(rt, ctx, G[3]);
            G[4] = slot12;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot8;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot4;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
void func_089FFA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[31]);
    const std::uint32_t slot8 = frame.at(8u);
    const std::uint32_t slot4 = frame.at(4u);
    const std::uint32_t object = G[7];
    const std::uint32_t mode = G[6];
    G[2] = 2u;
    G[4] = slot8;
    if (mode == 2u) {
        call_here(rt, ctx, 0x089FF65Cu);
        G[5] = object;
        G[4] = slot4;
        call_here(rt, ctx, 0x08A0FD80u);
        G[4] = frame.at(0u);
        G[5] = object + 4u;
        call_here(rt, ctx, 0x08A0FD80u);
        const std::uint32_t inner = word(rt, slot8);
        G[4] = 0x08CA8A30u;
        if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[2] = word(rt, inner);
        G[6] = word(rt, slot4);
        G[7] = word(rt, frame.at(0u));
        G[3] = word(rt, G[2] + 0x1C4u);
        G[5] = 0u;
        G[4] = inner;
        call_here(rt, ctx, G[3]);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot4;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 3u;
        G[4] = frame.at(0u);
        const std::uint32_t slot12 = frame.at(0xCu);
        if (mode == 3u) {
            call_here(rt, ctx, 0x089FF65Cu);
            G[5] = object;
            G[4] = slot4;
            call_here(rt, ctx, 0x089AB370u);
            G[5] = object + 4u;
            G[4] = slot8;
            call_here(rt, ctx, 0x08A0FD80u);
            G[5] = object + 8u;
            G[4] = slot12;
            call_here(rt, ctx, 0x08A0FD80u);
            const std::uint32_t inner = word(rt, frame.at(0u));
            G[4] = 0x08CA8A30u;
            if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[2] = word(rt, inner);
            G[5] = word(rt, slot4);
            G[6] = word(rt, slot8);
            G[3] = word(rt, G[2] + 0x1C4u);
            G[7] = word(rt, slot12);
            G[4] = inner;
            call_here(rt, ctx, G[3]);
            G[4] = slot12;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot8;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = slot4;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// Stores through 08969244 and 089AB370 into frame slots, calls the object at s0 through its vtable slot 0x230, then
// 08A5B9EC on each slot. a2 picks the path: 2 stores two values, 3 stores three; any other a2 only restores the frame.
void func_08A01780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a1 = ctx.gpr[5];
    const std::uint32_t mode = ctx.gpr[6];
    const std::uint32_t source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    const std::uint32_t slot0 = frame.at(0u);
    const std::uint32_t slot4 = frame.at(4u);
    const std::uint32_t slot8 = frame.at(8u);
    const std::uint32_t slotC = frame.at(0xCu);
    constexpr std::uint32_t kNullText = 0x08CA8B14u;  // a0 for 08A5BB7C when the object is null

    ctx.gpr[17] = slot8;  // the callees see s0-s3
    ctx.gpr[19] = slot4;
    ctx.gpr[16] = source;
    ctx.gpr[2] = 2u;
    // The object in `holder`, then `lw v1, 0x230(vtable); jalr v1` once a0.. are set.
    auto object_in = [&](std::uint32_t holder) {
        const std::uint32_t object = word(rt, holder);
        ctx.gpr[16] = object;
        if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {kNullText});
        return object;
    };
    auto method_of = [&](std::uint32_t object) {
        const std::uint32_t table = word(rt, object);
        const std::uint32_t method = word(rt, table + 0x230u);
        ctx.gpr[2] = table;
        ctx.gpr[3] = method;
        return method;
    };
    if (mode == 2u) {
        call_args(rt, ctx, 0x08A01338u, {slot8, a1, mode, source});
        call_args(rt, ctx, 0x08969244u, {slot4, source});
        call_args(rt, ctx, 0x08969244u, {slot0, source + 4u});
        const std::uint32_t object = object_in(slot8);
        const std::uint32_t method = method_of(object);
        call_args(rt, ctx, method, {object, 0u, word(rt, slot4), word(rt, slot0)});
        call_args(rt, ctx, 0x08A5B9ECu, {slot0});
        call_args(rt, ctx, 0x08A5B9ECu, {slot4});
        call_args(rt, ctx, 0x08A5B9ECu, {slot8});
    } else {
        ctx.gpr[2] = 3u;
        ctx.gpr[18] = slotC;
        if (mode == 3u) {
            call_args(rt, ctx, 0x08A01338u, {slot0, a1, mode, source});
            call_args(rt, ctx, 0x089AB370u, {slot4, source});
            call_args(rt, ctx, 0x08969244u, {slot8, source + 4u});
            call_args(rt, ctx, 0x08969244u, {slotC, source + 8u});
            const std::uint32_t object = object_in(slot0);
            const std::uint32_t method = method_of(object);
            call_args(rt, ctx, method, {object, word(rt, slot4), word(rt, slot8), word(rt, slotC)});
            call_args(rt, ctx, 0x08A5B9ECu, {slotC});
            call_args(rt, ctx, 0x08A5B9ECu, {slot8});
            call_args(rt, ctx, 0x08A5B9ECu, {slot4});
            call_args(rt, ctx, 0x08A5B9ECu, {slot0});
        }
    }
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
}
// Mode 0: a word from a frame slot goes through 0899DD60 and 0899D0C8 (value in f12); 08A87EEC gets the frame's sp+0 slot. The old object is released by 08A5BAD8 when it differs from that slot; both slots are then released by 08A5B9EC. Mode 1: the same first call; the object's vtable slot 0x54 runs on it, its f0 goes to 0899D0D0, then the slot is released. Other modes return v0 = 1.
// Mode 0: a word from a frame slot goes through 0899DD60 and 0899D100 (value in f12); 08A87EEC gets the frame's sp+0 slot. The old object is released by 08A5BAD8 when it differs from that slot; both slots are then released by 08A5B9EC. Mode 1: the same first call; the object's vtable slot 0x54 runs on it, its f0 goes to 0899D108, then the slot is released. Other modes return v0 = 1.
// Mode 0: a word from a frame slot goes through 0899DD60 and 0899D164 (value in f12); 08A87EEC gets the frame's sp+0 slot. The old object is released by 08A5BAD8 when it differs from that slot; both slots are then released by 08A5B9EC. Mode 1: the same first call; the object's vtable slot 0x54 runs on it, its f0 goes to 0899D16C, then the slot is released. Other modes return v0 = 1.
// Mode > 0 (signed): 088297A8 fills a slot, 088294D0 takes its word, the slot is released (its result kept); the object's vtable slots 0xDC and 0xD8 run in turn; 0885EEC0 combines the three results; 08A97A6C stores into sp+0; the input is released by 08A5BAD8 when it differs, then sp+0 by 08A5B9EC. Other modes: nothing.
// Mode > 0 (signed): 088547C4 fills a slot, 08854678 takes its word, the slot is released (its result kept); the object's vtable slots 0xDC and 0xD8 run in turn; 088A7628 combines the three results; 08A85B1C stores into sp+0; the input is released by 08A5BAD8 when it differs, then sp+0 by 08A5B9EC. Other modes: nothing.
// Mode > 0 (signed): 088547C4 fills a slot, 08854678 takes its word, the slot is released (its result kept); the object's vtable slots 0xDC and 0xD8 run in turn; 088A6ABC combines the three results; 08A85B1C stores into sp+0; the input is released by 08A5BAD8 when it differs, then sp+0 by 08A5B9EC. Other modes: nothing.
// Tree walk over the node list at a0+8: each node's text (+0x10, length at -0xC) is compared with the key at [a1] by 08B36170 (its result, if non-zero, replaces the length difference); the walk goes left (+0xC) when the result is negative and right (+8) otherwise, remembering the last node gone right. When no node was passed right the result is the list head (a0+4); otherwise the final comparison picks the remembered node when the difference is not negative. Returns that node in v0.
// Mode 2: 08969244 on sp+8; 08A0FD80 stores the object's two words into sp+4 and sp+0 (a1 = object, object+4); the object's vtable slot 0x1CC runs with the three frame words as arguments; the three slots are released. Mode 3: the same with 089AB370 and four words. Other modes: v0 = 3.
// Mode 2: 089FF65C on sp+8; 08A0FD80 stores the object's two words into sp+4 and sp+0 (a1 = object, object+4); the object's vtable slot 0x1D0 runs with the three frame words as arguments; the three slots are released. Mode 3: the same with 089AB370 and four words. Other modes: v0 = 3.
// Mode 2: 089FF65C on sp+8; 08A0FD80 stores the object's two words into sp+4 and sp+0 (a1 = object, object+4); the object's vtable slot 0x1C4 runs with the three frame words as arguments; the three slots are released. Mode 3: the same with 089AB370 and four words. Other modes: v0 = 3.

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_227
} // namespace gt::game

#define HOT227(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_227::name, gt::ReturnKind::kind)
HOT227(0x0899E7A8u, func_0899E7A8, Word);
// HOT227(0x08856EF8u, func_08856EF8, Word);  // no comparable synthetic case yet
HOT227(0x08833850u, func_08833850, Word);
HOT227(0x08B93D94u, func_08B93D94, Word);
HOT227(0x08969500u, func_08969500, Word);
// HOT227(0x08856FF8u, func_08856FF8, Word);  // no comparable synthetic case yet
// HOT227(0x088570F8u, func_088570F8, Word);  // no comparable synthetic case yet
// HOT227(0x088572F8u, func_088572F8, Word);  // no comparable synthetic case yet
HOT227(0x0899E8A8u, func_0899E8A8, Word);
HOT227(0x0899EB14u, func_0899EB14, Word);
HOT227(0x0899F2D4u, func_0899F2D4, Word);
HOT227(0x088339F8u, func_088339F8, Word);
HOT227(0x08850750u, func_08850750, Word);
HOT227(0x08850854u, func_08850854, Word);
HOT227(0x08BAED18u, func_08BAED18, Word);
HOT227(0x08C316C8u, func_08C316C8, Word);
HOT227(0x08C4E950u, func_08C4E950, Word);
HOT227(0x08969880u, func_08969880, Word);
HOT227(0x089FF69Cu, func_089FF69C, Word);
HOT227(0x089FFA1Cu, func_089FFA1C, Word);
HOT227(0x08A01780u, func_08A01780, Word);
