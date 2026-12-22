// Functions whose original reaches an import that blocks or has side effects (spec
// docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md). Hand-written from `tools.disasm`; every import call keeps the
// original's order and argument registers. DRAFT: not yet verified by the gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_a1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x08B33D3C (a0 = destination, a1 = source, a2 = length): the 64-byte lines around the source range are written back (the
// partial first and last lines) or invalidated (the whole lines between), then the transfer 0x08C7A830 is issued until it
// succeeds or the device is no longer busy. v0 = the transfer's status (0x80020321 when it was aborted).
void func_08B33D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 length = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 end = source + length;
    const u32 first_line = source & ~63u;
    const u32 inner_start = (source + 63u) & ~63u;
    const u32 inner_end = end & ~63u;
    const u32 outer_end = (end + 63u) & ~63u;
    if (first_line < inner_start) (void)call_full(rt, ctx, 0x08C7AAF0u, {first_line, 0x40u});
    if (inner_start < inner_end) (void)call_full(rt, ctx, 0x08C7AAE8u, {inner_start, inner_end - inner_start});
    if (inner_end < outer_end) (void)call_full(rt, ctx, 0x08C7AAF0u, {inner_end, 0x40u});
    u32 status = 0u;
    for (;;) {
        (void)call_full(rt, ctx, 0x08B33AF4u, {});
        (void)call_full(rt, ctx, 0x08B33ACCu, {destination});
        status = call_full(rt, ctx, 0x08C7A830u, {destination, source, length}).v0;
        const bool busy = call_full(rt, ctx, 0x08B33A7Cu, {destination}).v0 != 0u;
        if (!busy && call_full(rt, ctx, 0x08B2DE00u, {}).v0 != 0u) {
            status = (0x8002u << 16) | 0x321u;  // 0x80020321: lui + ori
            break;
        }
        if (static_cast<s32>(status) >= 0 || !busy) break;
    }
    ctx.gpr[2] = status;
}

// 0x08A4F784 (a0 = descriptor, a1 = command block, a2 = 16-bit selector): 0x08A4F5C0 answers a 48-bit key (v0 and v1), the
// import 0x08C7ACB0 fills the record at frame+0x20, the descriptor's table of `count`-byte entries gets entry `key high` cleared,
// 0x08C7ACA8 is issued, and the record's bytes are stored in the 8-byte slot `key high` of the descriptor's second table.
// v0 = the record's word at +0x30 (frame+0x50), v1 = the slot.
void func_08A4F784(Runtime &rt, AllegrexContext &ctx) {
    const u32 descriptor = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    const u32 selector = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x90u);
    const u32 masked = selector & 0xFFFFu;
    const GuestResult key = call_full(rt, ctx, 0x08A4F5C0u, {selector, block, selector, extra});
    put_half(rt, frame.at(0x64u), key.v1);
    const u32 key_tail = half_at(rt, frame.at(0x64u));
    put(rt, frame.at(0u), key.v0);
    put(rt, frame.at(0x60u), key.v0);
    put_half(rt, frame.at(4u), key_tail);
    (void)call_full(rt, ctx, 0x08C7ACB0u, {block, masked, frame.at(0x20u), key.v0});

    const u32 entries = word(rt, descriptor + 8u);
    const u32 entry_size = half_at(rt, descriptor + 0x12u);
    const u32 index = half_at(rt, frame.at(2u));
    const u32 flags = byte_at(rt, descriptor + 4u);
    const u32 kind = byte_at(rt, descriptor + 5u);
    put_half(rt, frame.at(0x16u), kind);
    const u32 entry = entries + index * entry_size;
    put(rt, frame.at(0x1Cu), entry);
    put_half(rt, frame.at(0x18u), flags >> 1);  // ext 1..7 of a byte
    put_half(rt, frame.at(0x14u), flags);
    put(rt, frame.at(8u), 0u);
    put_half(rt, frame.at(0x1Au), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    (void)call_full(rt, ctx, 0x08B36018u, {entry, 0u, entry_size});
    const u32 flags_after = byte_at(rt, descriptor + 4u);
    const u32 kind_after = byte_at(rt, descriptor + 5u);
    (void)call_full(rt, ctx, 0x08C7ACA8u, {block, masked, frame.at(8u), 0u, 0u, flags_after, kind_after});

    const u32 slot = word(rt, descriptor + 0xCu) + (index << 3);
    put_byte(rt, slot, word(rt, frame.at(0x28u)));
    put_byte(rt, slot + 1u, word(rt, frame.at(0x2Cu)));
    put_byte(rt, slot + 2u, word(rt, frame.at(0x20u)));
    put_byte(rt, slot + 3u, word(rt, frame.at(0x24u)));
    const u32 answer = word(rt, frame.at(0x50u));
    put_half(rt, slot + 6u, masked);
    put_half(rt, slot + 4u, answer);
    ctx.gpr[2] = answer;
    ctx.gpr[3] = slot;
}

// 0x08B4665C (a0 = this, a1 = packet, a2 = byte flag): receives up to 0x2400 bytes at this+0x8D (import 0x08C7AE30) and hands
// each `u16 length` + 0x1C byte message there to the virtual at vtable +0xB0; a message cut at the end is kept in the packet's
// buffer (+0x40, size at +0x34) and prepended next time.
constexpr u32 kWouldBlock = 0x80410709u;
void func_08B4665C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 packet = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 header = frame.at(8u);
    const u32 size_word = frame.at(4u);
    const u32 buffer = self + 0x8Du;
    (void)call_full(rt, ctx, 0x08B3FA98u, {header, packet});
    const u32 socket = word(rt, packet);
    put(rt, size_word, 0x2400u);
    const u32 answer = call_full(rt, ctx, 0x08C7AE30u, {socket, buffer, size_word, 0u, 1u, 0x2400u}).v0;
    if (answer == kWouldBlock || static_cast<s32>(answer) < 0 || flag != 0u) {
        ctx.gpr[2] = kWouldBlock;
        ctx.gpr[3] = answer;
        return;
    }
    (void)call_full(rt, ctx, 0x08B3F7CCu, {header, packet + 0x1Au});
    const u32 listening = word(rt, self + 4u);
    ctx.gpr[2] = listening;
    if (listening == 0u) return;

    const u32 carried = word(rt, packet + 0x34u);
    u32 length = 0u;
    if (carried != 0u) {
        (void)call_full(rt, ctx, 0x08B79BACu, {buffer + carried, buffer, word(rt, size_word)});
        const u32 kept = word(rt, packet + 0x40u);
        (void)call_full(rt, ctx, 0x08B79A88u, {buffer, kept, word(rt, packet + 0x34u)});
        const u32 added = word(rt, packet + 0x34u);
        length = word(rt, size_word);
        put(rt, packet + 0x34u, 0u);
        length += added;
        put(rt, size_word, length);
    } else {
        length = word(rt, size_word);
    }

    u32 position = 0u;
    for (;;) {
        const u32 message = buffer + position;
        const u32 low = byte_at(rt, message);
        const u32 remaining = length - position;
        put_byte(rt, frame.at(0u), low);
        const u32 high = byte_at(rt, message + 1u);
        put_byte(rt, frame.at(1u), high);
        const u32 size = (half_at(rt, frame.at(0u)) + 0x1Cu) & 0xFFFFu;
        position += size;
        if (static_cast<s32>(remaining) < static_cast<s32>(size)) {
            const u32 pending = word(rt, packet + 0x34u);
            ctx.gpr[2] = pending;
            ctx.gpr[3] = high;
            if (pending != 0u) return;
            const u32 kept = word(rt, packet + 0x40u);
            put(rt, packet + 0x34u, remaining);
            (void)call_full(rt, ctx, 0x08B79A88u, {kept, message, remaining});
            return;
        }
        const u32 vtable = word(rt, self);
        const u32 handler = word(rt, vtable + 0xB0u);
        ctx.gpr[2] = vtable;
        ctx.gpr[3] = handler;
        (void)call_full(rt, ctx, handler, {self, header, message, size, message, remaining});
        length = word(rt, size_word);
        if (!(static_cast<s32>(position) < static_cast<s32>(length))) break;
    }
    ctx.gpr[2] = 0u;
}

// 0x08B14A18 (a0 = stream, a1 = request holder, a2 = {destination, size}): reads min(size, left) bytes of the file at
// holder+0x10. While the stream's current id still matches, the 2 KiB-and-up blocks covering the range are loaded through the
// cache (0x08B12D50) and the data copied from it; otherwise the request is restarted (0x08B1297C) and read directly
// (0x08B33E50). v0 = bytes read, or -1 with the error code at holder+4.
void func_08B14A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 file = word(rt, holder + 0x10u);
    u32 wanted = word(rt, request + 4u);
    const u32 destination = word(rt, request);
    const u32 left = word(rt, file + 0xCu);
    if (left < wanted) wanted = left;
    u32 id = call_full(rt, ctx, 0x08B14724u, {stream}).v0;
    if (id != word(rt, file + 0x10u)) {
        (void)call_full(rt, ctx, 0x08B129F4u, {stream, holder, id});
        id = word(rt, file + 0x10u);
    }

    u32 count = 0u;
    bool finished = false;
    if (static_cast<s32>(id) > 0) {
        const u32 offset = word(rt, file + 4u);
        const u32 last_block = ((wanted != 0u ? wanted - 1u : 0u) + offset) >> 16;
        u32 block = offset >> 16;
        bool cached = true;
        if (!(last_block < block)) {
            do {
                const u32 loaded = call_full(rt, ctx, 0x08B12D50u, {stream, block}).v0;
                ++block;
                if (loaded == 0u) {
                    cached = false;
                    break;
                }
            } while (!(last_block < block));
        }
        if (cached) {
            count = call_full(rt, ctx, 0x08B33E50u, {word(rt, file), destination, wanted}).v0;
            if (count == wanted) finished = id == call_full(rt, ctx, 0x08B14724u, {stream}).v0;
        }
        if (!finished) (void)call_full(rt, ctx, 0x08B1297Cu, {stream, holder});
    }
    if (!finished) count = call_full(rt, ctx, 0x08B33E50u, {word(rt, file), destination, wanted}).v0;

    if (static_cast<s32>(count) < 0) {
        const u32 error = call_full(rt, ctx, 0x08B1830Cu, {count}).v0;
        put(rt, holder + 4u, error);
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (count == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 source = word(rt, file + 4u) + word(rt, file + 8u);
    (void)call_full(rt, ctx, 0x08B13DC8u, {source, destination, count});
    (void)call_full(rt, ctx, 0x08C7AAF8u, {destination, count});
    const u32 position = word(rt, file + 8u);
    const u32 remaining = word(rt, file + 0xCu);
    put(rt, file + 0xCu, remaining - count);
    put(rt, file + 8u, count + position);
    ctx.gpr[2] = count;
    ctx.gpr[3] = count + position;
}

// 0x08AB7754 (no arguments): reads the console language (system parameter 8), maps it to the game's language id, keeps it only
// if the disc offers it (the list 0x08ABD5EC fills; else its first entry), stores it at 0x08D69524 and passes the matching
// console language and button assignment (parameter 9) to sceImposeSetLanguageMode (0x08C7AC60).
constexpr u32 kRegionName = 0x08CB42D0u;
constexpr u32 kLanguageSlot = 0x08D69524u;
void func_08AB7754(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 language_slot = frame.at(0u);
    const u32 button_slot = frame.at(4u);
    const u32 offered = frame.at(8u);
    (void)call_full(rt, ctx, 0x08B2ED74u, {8u, language_slot});
    const u32 region = call_full(rt, ctx, 0x08ABD974u, {}).v0;
    const u32 differs = call_full(rt, ctx, 0x08B35FD8u, {region, kRegionName}).v0;
    const u32 console = word(rt, language_slot);

    u32 language = 0u;
    switch (console) {
        case 0u: language = 0u; break;
        case 1u: language = differs != 0u ? 1u : 2u; break;
        case 2u: case 3u: case 4u: case 5u: case 6u: case 7u: case 8u: case 9u: case 10u: language = console + 1u; break;
        case 11u: language = 12u; break;
        default: language = 0u; break;
    }

    const u32 count = call_full(rt, ctx, 0x08ABD5ECu, {offered, 14u}).v0;
    if (static_cast<s32>(count) > 0) {
        const u32 first = word(rt, offered);
        bool found = language == first;
        for (u32 i = 1u; !found && i != count; ++i) found = language == word(rt, offered + 4u * i);
        if (!found) language = first;
    }
    (void)call_full(rt, ctx, 0x08B49858u, {kLanguageSlot, language});
    (void)call_full(rt, ctx, 0x08B2ED74u, {9u, button_slot});

    u32 console_language = 0u;
    switch (language) {
        case 1u: case 2u: console_language = 1u; break;
        case 3u: case 4u: case 5u: case 6u: case 7u: case 8u: case 9u: case 10u: case 11u: console_language = language - 1u; break;
        case 12u: console_language = 11u; break;
        default: console_language = 0u; break;
    }
    (void)call_full(rt, ctx, 0x08C7AC60u, {console_language, word(rt, button_slot)});
}

}  // namespace
}  // namespace walls_a1
}  // namespace gt::game

GT_DECOMP(0x08B33D3Cu, gt::game::walls_a1::func_08B33D3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F784u, gt::game::walls_a1::func_08A4F784, gt::ReturnKind::Word);
GT_DECOMP(0x08B4665Cu, gt::game::walls_a1::func_08B4665C, gt::ReturnKind::Word);
GT_DECOMP(0x08B14A18u, gt::game::walls_a1::func_08B14A18, gt::ReturnKind::Word);
GT_DECOMP(0x08AB7754u, gt::game::walls_a1::func_08AB7754, gt::ReturnKind::Word);
