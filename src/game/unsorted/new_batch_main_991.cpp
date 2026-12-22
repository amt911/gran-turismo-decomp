// Main-session batch 991: functions the earlier drafts mismatched or skipped twice. Structured C from tools.disasm,
// hand-written (no recompiler output). Every body is read against the asm branch by branch; the comments name the
// shape and the calls, and the shapes file carries one line per dereferenced argument.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_991 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    return call_keep(rt, ctx, target, arguments, floats);
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 swap32(u32 value) { return __builtin_bswap32(value); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// `lw v0, slot(vtable); jalr v0`: v1 = the vtable word, v0 = the target, a0 = the object.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, {object}).v0;
}

// The ll/sc reference-count steps: single-threaded here, so the first sc always succeeds. a0 = the old value, v1 = the
// address, v0 = 1 (the successful sc); true when the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old + 1u);
}
// Releases one use: the use count (+4) goes down; when that was the last use the virtual slot 8 runs, then the weak count
// (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual(rt, ctx, object, 8u);
    if (!count_down(rt, ctx, object + 8u)) return;
    call_virtual(rt, ctx, object, 0xCu);
}

// func_08B0B8CC(self, source): func_08B0B630(self); the reader object in the frame (func_08B0CC04(reader, source)) is
// opened. Word frame+0x54 (the reader's status) ends it: on 0, the first 16 bytes (func_08B0C650) must read as
// 0x33627067 after a byte swap; a second 16-byte header follows into frame+0x3C, its byte-swapped size (frame+0x44) is
// allocated by func_08B2B4D8(0x10, size) and the 32 header bytes from frame+0x2C..0x48 are stored there byte-reversed
// (the original's swl/swr pairs). The rest of the block (size - 0x20) is read into block+0x20 (func_08B0C650),
// func_08B0B508(block) runs, then for each of the signed byte-swapped count at block+0xC an (tag, size rounded up to 16)
// pair is read (func_08B0C650). func_08B0B1F8(block, block); self+4 = block, self+0 = 0. Then func_08B0C778(reader) and,
// when self+0 and self+4 are not both zero and self+0x14 (the callback) is set, the callback runs as (self, i) for every i
// below the count (self+0's +0xC when set, else the byte-swapped +0xC of self+4) read again each time. Ends with
// func_08B0C808(reader), whose v0/v1 are the result.
void func_08B0B8CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x190u);
    const u32 reader = frame.at(0x50u);
    call(rt, ctx, 0x08B0B630u, {self});
    call(rt, ctx, 0x08B0CC04u, {reader, source});
    if (byte_at(rt, self + 8u) != 0u) {
        const u32 record = frame.at(0x20u);
        const u32 last = word(rt, self + 0x10u);
        put(rt, record, 1u);
        put(rt, record + 4u, word(rt, self + 0xCu));
        put(rt, record + 8u, last);
        call(rt, ctx, 0x08B0C9ACu, {reader, source, record, last});
    } else {
        call(rt, ctx, 0x08B0C99Cu, {reader, source, 0u, 0u});
    }
    if (word(rt, frame.at(0x54u)) != 0u) {
        call(rt, ctx, 0x08B0C808u, {reader});
        return;
    }
    const u32 header = frame.at(0x2Cu);
    const u32 request = frame.at(0x18u);
    put(rt, request, header);
    put(rt, request + 4u, 0x10u);
    call(rt, ctx, 0x08B0C650u, {reader, request});
    if (swap32(word(rt, header)) == 0x33627067u) {
        const u32 second = frame.at(0x3Cu);
        const u32 request2 = frame.at(0x10u);
        put(rt, request2, second);
        put(rt, request2 + 4u, 0x10u);
        call(rt, ctx, 0x08B0C650u, {reader, request2});
        u32 size = swap32(word(rt, frame.at(0x44u)));
        const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x10u, size});
        const u32 values[8] = {word(rt, frame.at(0x2Cu)), word(rt, frame.at(0x30u)), word(rt, frame.at(0x34u)),
                               word(rt, frame.at(0x38u)), word(rt, frame.at(0x3Cu)), word(rt, frame.at(0x40u)),
                               word(rt, frame.at(0x44u)), word(rt, frame.at(0x48u))};
        // The original's swl/swr pairs at +3 / +0: on the little-endian guest both store the word as-is.
        for (u32 index = 0u; index < 8u; ++index) put(rt, block + 4u * index, values[index]);
        u32 entry = block + 0x20u;
        size -= 0x20u;
        put(rt, frame.at(0xCu), size);
        put(rt, frame.at(8u), entry);
        call(rt, ctx, 0x08B0C650u, {reader, frame.at(8u)});
        call(rt, ctx, 0x08B0B508u, {block});
        for (s32 index = 0; index < signed_of(swap32(word(rt, block + 0xCu))); ++index) {
            const u32 amount = swap32(word(rt, entry + 8u));
            const u32 tag = swap32(word(rt, entry + 4u));
            entry += 0x10u;
            put(rt, frame.at(0u), tag);
            put(rt, frame.at(4u), (amount + 0xFu) & ~0xFu);
            call(rt, ctx, 0x08B0C650u, {reader, frame.at(0u)});
        }
        call(rt, ctx, 0x08B0B1F8u, {block, block});
        put(rt, self + 4u, block);
        put(rt, self, 0u);
    }
    call(rt, ctx, 0x08B0C778u, {reader});
    if (word(rt, self) == 0u && word(rt, self + 4u) == 0u) {
        call(rt, ctx, 0x08B0C808u, {reader});
        return;
    }
    if (word(rt, self + 0x14u) == 0u) {
        call(rt, ctx, 0x08B0C808u, {reader});
        return;
    }
    for (u32 index = 0u;; ++index) {
        const u32 current = word(rt, self);
        const u32 count = current != 0u ? word(rt, current + 0xCu)
                                        : swap32(word(rt, word(rt, self + 4u) + 0xCu));
        if (!(signed_of(index) < signed_of(count))) break;
        const u32 callback = word(rt, self + 0x14u);
        ctx.gpr[2] = callback;
        call(rt, ctx, callback, {self, index});
    }
    call(rt, ctx, 0x08B0C808u, {reader});
}

// func_08B55BC0: an eight-corner test. func_08B56C34() returns a matrix address; its four columns are loaded into
// C100..C130, and E100 is the transposed matrix. The entry vectors are saved (C410 = C010, C400 = C000); each of the
// eight corners selects x/y/z from C400 (the first input) or C410 (the second), runs vhtfm4.q C000, E100, C010, then
// (with vpfxs W,W,W,W) vsub.q C010/C020 = C000 - C000, vadd.q C000 = C000 + C000 and vi2c into S000/S001. The two packed
// words are folded with the 0x00808080 mask (and-ed across the corners, the zero vector kept apart in a0); the result is
// 1 when the folded pair is zero at any corner, else 0. C400/C410 are restored before the return, C000/C010 are left as
// the last corner left them.

// func_08BD5600(self): a destructor. The vtable 0x08CC5488 goes in at +0, the member at +0x13C is released
// (func_08AF75A0), +0x144 destroyed (func_08909D98), +0x140 released as a shared pointer; eight members (+0x110, +0xE4,
// +0xC8, +0x9C, +0x80, +0x64, +0x48, +0x1C) get the vtable 0x08CC1730 and func_08AF20E8; then the shared pointers at
// +0x18, +0x10 and +8 are released; the vtable 0x08CD7118 goes in and it tail-calls func_08B64654(self).
void func_08BD5600(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)frame;
        put(rt, self, 0x08CC5488u);
        const u32 member = word(rt, self + 0x13Cu);
        if (member != 0u) call(rt, ctx, 0x08AF75A0u, {member});
        call(rt, ctx, 0x08909D98u, {self + 0x144u});
        u32 shared = word(rt, self + 0x140u);
        if (shared != 0u) release_shared(rt, ctx, shared);
        static constexpr u32 kOffsets[8] = {0x110u, 0xE4u, 0xC8u, 0x9Cu, 0x80u, 0x64u, 0x48u, 0x1Cu};
        const u32 vtable = 0x08CC1730u;
        for (const u32 offset : kOffsets) {
            put(rt, self + offset, vtable);
            call(rt, ctx, 0x08AF20E8u, {self + offset});
        }
        shared = word(rt, self + 0x18u);
        if (shared != 0u) release_shared(rt, ctx, shared);
        shared = word(rt, self + 0x10u);
        if (shared != 0u) release_shared(rt, ctx, shared);
        shared = word(rt, self + 8u);
        if (shared != 0u) release_shared(rt, ctx, shared);
        put(rt, self, 0x08CD7118u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// func_08BD75B4(out, source, a2, a3): source's word 0 is an object descriptor. When it is null the pair at out is zeroed
// and out is returned. Otherwise func_089625E0(descriptor, a2, a3) makes the object; source's +0 / +4 pair (the value and
// a shared control block) is ref-counted (three uses), a 0x18 record {vtable 0x08CC2FA8, 1, 1, object, value, control} is
// allocated (func_08B62344) and gets one more use; out = object, out+4 = record. The control block then loses one use,
// func_0896264C(value, object) runs when out+4 is null, it loses a second use, func_08B8E380(out+4, object, object) runs,
// and it loses the third; v0 = out.

// func_089E778C(self, index, flag, entry): with the lock 0x08CF575C held, the (negative) index bounds and the current
// entry's +0xC compared with *entry decide the early unlock; otherwise the lock is dropped, a temporary object in the
// frame (func_08969178) is filled from entry (func_089BA6CC with self+0xE8, func_089687D8, func_08968850), its +0x60
// gets bit 3, func_089BAA60(flag) runs, and the temporary is destroyed. A ledger in the frame is built by
// func_08969188(ledger, 0x08CF6ED8); the lock is taken again, the entry's value is assigned through func_08A5BAD8,
// self+0x1D8 is set to 1 when index equals self+0x19C, the lock is dropped, the ledger is adjusted
// (func_089BA4D8(flag), func_089BA6CC(ledger, 0)) and destroyed. v0/v1 are the last call's.
void func_089E778C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    const u32 entry = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = 0x08CF575Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    if (signed_of(index) < 0) {
        call(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    if (!(signed_of(index) < signed_of(call(rt, ctx, 0x089E6B00u, {self})))) {
        call(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    const u32 slot = call(rt, ctx, 0x089E5814u, {self, index});
    if (word(rt, entry) == word(rt, slot + 0xCu)) {
        call(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    if (word(rt, entry) != 0u) {
        call(rt, ctx, 0x08969178u, {frame.at(4u), entry});
        u32 temporary = word(rt, frame.at(4u));
        if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
        call(rt, ctx, 0x089BA6CCu, {temporary, self + 0xE8u});
        temporary = word(rt, frame.at(4u));
        if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
        u32 value = call(rt, ctx, 0x089E6E60u, {self, index});
        call(rt, ctx, 0x089687D8u, {temporary, value});
        temporary = word(rt, frame.at(4u));
        if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
        value = call(rt, ctx, 0x089E6C80u, {self, index});
        call(rt, ctx, 0x08968850u, {temporary, value});
        temporary = word(rt, frame.at(4u));
        if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
        put(rt, temporary + 0x60u, word(rt, temporary + 0x60u) | 8u);
        if (flag != 0u) {
            temporary = word(rt, frame.at(4u));
            if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
            call(rt, ctx, 0x089BAA60u, {temporary, flag});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    }
    call(rt, ctx, 0x08969188u, {frame.at(0u), 0x08CF6ED8u});
    call(rt, ctx, 0x08B344E0u, {lock});
    u32 current = call(rt, ctx, 0x089E5814u, {self, index});
    if (frame.at(0u) != current + 0xCu) call(rt, ctx, 0x08A5BAD8u, {frame.at(0u), word(rt, current + 0xCu)});
    current = call(rt, ctx, 0x089E5814u, {self, index});
    const u32 target = current + 0xCu;
    if (entry != target) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, entry)});
    if (index == word(rt, self + 0x19Cu)) put(rt, self + 0x1D8u, 1u);
    call(rt, ctx, 0x08B3457Cu, {lock});
    u32 ledger = word(rt, frame.at(0u));
    if (ledger != 0u) {
        if (flag != 0u) {
            call(rt, ctx, 0x089BA4D8u, {ledger, flag});
            ledger = word(rt, frame.at(0u));
        }
        if (ledger == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7A08u});
        call(rt, ctx, 0x089BA6CCu, {ledger, 0u});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_088BB178(out, base, record2, record3, block, offset): out gets a generated record. base+offset gives two bytes
// (+0 and +4, both defaulting to 100); a3's +0xC word drives mod-3 / mod-5 adjustments (block+0xE / +0xF gate them);
// a2's +3 byte and the (offset+1)%3 select a letter, both scaled by 0.01 and multiplied into out+0x14. base+9 gives a
// percentage that scales s0/s2 through func_089468C0(block+0x228 / +0x234, f12) when base+9 is set (stored at out+0x97);
// out+4 / out+0xC get s0/s2 * 0.01 unless they are 100; out+0x10 gets (a2->+2 - 100) * 0.277... plus twice the mod-5
// remainder; base->+8 (0 when below 6) goes to out+0x96, base+0xA / +0xB to out+0x98 / +0x99. v0 = base->+0xA,
// v1 = base->+0xB.
void func_088BB178(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 block = ctx.gpr[8];
    const u32 offset = ctx.gpr[9];
    GuestFrame frame(ctx, 0x30u);
    (void)frame;
    const u32 pair = base + offset;
    u32 second = byte_at(rt, pair + 4u);
    u32 first = byte_at(rt, pair);
    const u32 gate = byte_at(rt, block + 0xFu);
    if (second == 0u) second = 100u;
    if (first == 0u) first = 100u;
    const u32 t0 = word(rt, a3 + 0xCu);
    u32 extra = 0u;
    if (gate == 0u) {
        const s32 remainder3 = static_cast<s32>(t0) % 3;
        first -= static_cast<u32>(7 * remainder3);
    }
    if (byte_at(rt, block + 0xEu) == 0u) {
        const s32 seven = static_cast<s32>(7u * t0);
        const s32 divided = seven / 5;
        const u32 remainder5 = 5u * static_cast<u32>(divided) - static_cast<u32>(seven);
        const u32 sign = t0 >> 31u;
        const u32 parity = ((t0 + sign) & 1u) - sign;
        second -= parity << 2u;
        extra = remainder5 << 1u;
    }
    const u32 letter_source = byte_at(rt, a2 + 3u);
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    const s32 remainder3_1 = static_cast<s32>(t0 + 1u) % 3;
    const u32 letter = 3u * static_cast<u32>(remainder3_1) + 0x61u;
    const float letter_a = psp_mul(static_cast<float>(static_cast<s32>(5u * letter_source)), scale);
    const float letter_b = psp_mul(static_cast<float>(static_cast<s32>(letter)), scale);
    put_float(rt, out + 0x14u, psp_mul(letter_a, letter_b));
    const u32 percent = byte_at(rt, base + 9u);
    rt.memory().store8(out + 0x97u, percent);
    if (percent != 0u) {
        const float share = static_cast<float>(static_cast<s32>((percent - 1u) & 0xFFu)) / 100.0f;
        const GuestResult scaled_first = call_float(rt, ctx, 0x089468C0u, {block + 0x228u}, {share});
        first = static_cast<u32>(gt::trunc_word(
            std::trunc(static_cast<float>(static_cast<s32>(first)) * scaled_first.f0)));
        const GuestResult scaled_second = call_float(rt, ctx, 0x089468C0u, {block + 0x234u}, {share});
        second = static_cast<u32>(gt::trunc_word(
            std::trunc(static_cast<float>(static_cast<s32>(second)) * scaled_second.f0)));
    }
    if (first != 100u) put_float(rt, out + 4u, psp_mul(static_cast<float>(static_cast<s32>(first)), scale));
    if (second != 100u) put_float(rt, out + 0xCu, psp_mul(static_cast<float>(static_cast<s32>(second)), scale));
    const u32 level = byte_at(rt, a2 + 2u);
    const float level_scale = std::bit_cast<float>(0x3E8E38E4u);
    float height = psp_mul(static_cast<float>(static_cast<s32>(level) - 100), level_scale);
    put_float(rt, out + 0x10u, height);
    if (extra != 0u) {
        height = height + psp_mul(static_cast<float>(static_cast<s32>(extra)), level_scale);
        put_float(rt, out + 0x10u, height);
    }
    const u32 kind = byte_at(rt, base + 8u);
    rt.memory().store8(out + 0x96u, kind < 6u ? kind : 0u);
    const u32 v0 = byte_at(rt, base + 0xAu);
    rt.memory().store8(out + 0x98u, v0);
    const u32 v1 = byte_at(rt, base + 0xBu);
    rt.memory().store8(out + 0x99u, v1);
    ctx.gpr[2] = v0;
    ctx.gpr[3] = v1;
}

// 0x088928F4: tail-calls func_08892684 with a0 = the word at a0 (the lw sits in the jump's delay slot).

} // namespace

#define NEW991(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_991::name, gt::ReturnKind::kind)
NEW991(0x08B0B8CCu, func_08B0B8CC, Word);
NEW991(0x08BD5600u, func_08BD5600, Word);
NEW991(0x089E778Cu, func_089E778C, Word);
NEW991(0x088BB178u, func_088BB178, Word);

} // namespace new_batch_main_991
} // namespace gt::game
