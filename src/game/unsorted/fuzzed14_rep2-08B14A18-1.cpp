// New batch main 198: ten functions the gate could never compare because the synthetic inputs never reached their bodies
// (each had an unregistered draft in an earlier batch with a comment saying so: func_089ABDCC / func_08AFF62C in batch 112,
// func_088FEB9C in batch 92, func_08C07E24 / func_08C070FC in batches 90 and 100, func_08B14A18 in batch 121). They are
// written here from `tools.disasm` as structured C, with the synthetic input shapes the batch proposes (one line per
// address with the asm evidence, so the generator builds the records these functions walk).
//
// Skipped, unsure of a faithful structured shape (drafts left to a later batch): func_08B42E74 (a variadic formatter: it
// lowers $sp by a runtime-sized amount with `subu $sp,$sp,v0`, which GuestFrame cannot express), func_08C34ABC (the red-black
// tree insert with rotations inline), func_08C76B7C (a token reader whose loop enters from five places), func_08AD45F4 (VFPU:
// it builds two matrices and leaves C000/C010/C400 for the next call).
//
// The delay slot of a `jal` / `jalr` runs BEFORE the call and a `beql` / `bnel` delay slot only when the branch is taken.
// v0 is set as the original leaves it on every path (the harness compares it), v1 / f0 where the next code reads them.
// The callee-saved registers are never written (the original restores them), so there is no SavedRegs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_198_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees, and a callee that sets no v0 hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (one that never writes v0 returns it).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// The 32-bit wrap-around of the original's arithmetic (a signed overflow is UB in C++, not on the PSP).
u32 wrap_add(s32 a, s32 b) { return static_cast<u32>(a) + static_cast<u32>(b); }
s32 wrap_sub(s32 a, s32 b) { return signed_of(static_cast<u32>(a) - static_cast<u32>(b)); }
// The low word of a signed 32-bit product, as `mult` / `mflo` leave it.
s32 mult_lo(s32 a, s32 b) {
    return signed_of(static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)));
}
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// 0x08AA72CC(kind = a0, holder = a1, destination = a2): writes one value of the type `kind` into `destination` through
// 0x08BEED1C(destination, bytes, size). The value comes from the object at *holder: its virtual slot 0x50 gives the pair
// (low = v0, high = v1); 'i' / 'l' ('s' is not in the table) reuse it, 'B' / 'b' write its low word as one byte,
// 'F' / 'f' take virtual slot 0x54 (the float whose bits go out), 'D' / 'd' take slot 0x58 (a 64-bit pair). The bytes are
// written from the top when the type is lower case ('f', 'l', 'd'; 'B' / 'b' both) and from the bottom otherwise; an
// unknown type writes nothing (size 0) and the object's pair goes nowhere.

// 0x08ADC348(self = a0, selector = a1, second = a2, key = a3): an attribute of the record 0x08ADB278(self, 0x08C90EC4),
// whose offset 0x14 is a table base. Selector 0: 0x08ADBE98(self, second, 0) names a record whose word +4 is an offset into
// base (the table 0x08C90E14 with no offset); selector 1: 0x08ADBF4C(self, second, sp) gives a count in sp and a run of
// records {signed byte low +0x18, signed byte high +0x19, word +4 offset, word +8 stride}, the first record whose
// [low, high] holds `key` and whose +4 is non-zero gives its offset (none gives 0); selector 2: 0x08ADBFE0(self, second,
// key) gives a record whose +4 is the offset. Any other selector returns 0, and with bit 0 of 0x08CDFB3C set it reports the
// bad selector through 0x08AD83B8 first (the string 0x08C90D44, line 0x446).

// 0x088E60B4(self): a frame value of the 0x08CExxxx value library. It locks the two holders self[0] and self[4] (their
// +0xC4), asks 0x088ECA80(self[0]) for the current object and, when that object's byte +8 is not zero, 0x088ECA38(self[0])
// picks the path: without it the object's virtual slot 0x54(self[0], object, sp, sp + 4) makes the second value, else the
// update is taken from self's own word 0 (the frame cursor) and the virtual slot 0xB4 (or 0x088EDD5C when both values
// exist). The record at sp + 8 {+0 word 0, +4 self[0]->+0xC0, +8 the object's +0, +0xC its +4, +0x10 -1, +0x14 the second
// value or 0, +0x18 byte 0} is what those take. 0x088ECAA4(self[0]) closes the update, then both holders unlock. A zero
// object only runs 0x088ECA54(self[0]) and the close.

// 0x089ABDCC(self, args): a script object's update. A frame value object (0x089A6A7C at sp + 4) copies self[0x68] under
// the lock 0x08CF4ACC (0x08B344E0 / 0x08B3457C); when the copy's word 0 is set, self[0x6C] (byte) is 0x089A7120(that word);
// an empty object (0x089A7644 at sp) replaces self[0x68] and is destroyed. After 0x08B1C47C, the copy's object (when set)
// gets 0x089A81C4(object, self), then 0x089A6C20(object, args[0] ? 0x089A70D4(args[0]) : 0) (a null object is reported
// through 0x08A5BB7C(0x08CA50AC)) and 0x089A71C8(object, self); under the lock it goes back to self[0x68] and the copy is
// destroyed. (tools.sp_loads lists the two `lw $s1, 4($sp)`: that word is the frame object's own first word, written by
// 0x089A6A7C and read back as word(frame.at(4)) here — not a spilled s1.)

// The counted-pointer pieces of 0x088FEB9C (the intrusive pair strong count +4 / weak count +8): the counters are ll / sc
// loops in the original (one thread here, so a load and a store), and a release runs the object's virtual slots 8 and, for
// the last weak count, 0xC — both with the incoming pointer in a1, as the original leaves it there.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 object, u32 incoming) {
    (void)call_virtual(rt, ctx, slot_of(rt, object, 8u), {object, incoming});
    const u32 weak = word(rt, object + 8u);
    put(rt, object + 8u, weak - 1u);
    if (weak == 1u) (void)call_virtual(rt, ctx, slot_of(rt, object, 0xCu), {object, incoming});
}
void assign_counted(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 incoming) {
    if (incoming != 0u) put(rt, incoming + 4u, word(rt, incoming + 4u) + 1u);
    const u32 old = word(rt, slot);
    if (old != 0u) {
        const u32 strong = word(rt, old + 4u);
        put(rt, old + 4u, strong - 1u);
        if (strong == 1u) release_counted(rt, ctx, old, incoming);
    }
    put(rt, slot, incoming);
}

// 0x088FEB9C(self, source): w = self[0]; w[0x10] = source[0]; when it differs from w[0x14], that member becomes
// source[4] through the counted assignment; w[0x18] = source[8]; when it differs from w[0x1C], that member becomes
// source[0xC] the same way; self[0xB] (byte) = 1, v0 = 1.

// 0x08C07E24 / 0x08C070FC: the assignment of a vector whose elements are 8 / 16 bytes {begin +0, end +4, capacity end
// +8}; `other == self` returns this. With n = the element count of `other`:
//   - n above this's capacity: a new block of element * n bytes comes from 0x08B35840(0x10, bytes), UninitCopy(other.begin,
//     other.end, block, sp) fills it, DestroyRange(this.begin, this.end, sp + 3) destroys the old elements, a non-null old
//     block is released with 0x08B35254, this[8] = block + bytes, this[0] = block;
//   - n not above this's size: the n elements are assigned (8-byte: two word copies; 16-byte: 0x089641C4) and DestroyTail
//     (the end of them, this.end, sp + 2) destroys the rest;
//   - otherwise the first `size` elements are assigned and UninitCopy(other.begin + (this.end - this.begin & ~(element-1)),
//     other.end, this.end, sp + 1) copies the rest.
// Then this[4] = this[0] + element * n; v0 = this.
template <u32 Element, u32 UninitCopy, u32 DestroyRange, u32 DestroyTail, bool AssignByCall>
void vector_assign(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kShift = Element == 8u ? 3u : 4u;
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    u32 source = word(rt, other);
    u32 source_end = word(rt, other + 4u);
    const u32 begin = word(rt, self);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, self + 8u) - begin) >> kShift);
    u32 count = static_cast<u32>(signed_of(source_end - source) >> kShift);
    const auto assign = [&](u32 destination, u32 from) {
        if (AssignByCall) {
            (void)call(rt, ctx, 0x089641C4u, {destination, from});
        } else {
            put(rt, destination, word(rt, from));
            put(rt, destination + 4u, word(rt, from + 4u));
        }
    };
    u32 bytes;
    if (capacity < count) {
        count <<= kShift;
        const u32 block = call(rt, ctx, 0x08B35840u, {0x10u, count});
        (void)call(rt, ctx, UninitCopy, {source, source_end, block, frame.at(0u)});
        (void)call(rt, ctx, DestroyRange, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        const u32 old = word(rt, self);
        if (old != 0u) (void)call(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 8u, block + count);
        put(rt, self, block);
        bytes = count;
    } else {
        u32 end = word(rt, self + 4u);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> kShift);
        u32 destination = begin;
        if (!(size < count)) {
            if (signed_of(count) > 0) {
                for (u32 index = 0u; index != count; ++index) {
                    assign(destination, source);
                    source += Element;
                    destination += Element;
                }
                end = word(rt, self + 4u);
            }
            (void)call(rt, ctx, DestroyTail, {destination, end, frame.at(2u)});
        } else {
            if (signed_of(size) > 0) {
                for (u32 index = 0u; index != size; ++index) {
                    assign(destination, source);
                    source += Element;
                    destination += Element;
                }
                source = word(rt, other);
                source_end = word(rt, other + 4u);
                end = word(rt, self + 4u);
            }
            const u32 used = (end - begin) & ~(Element - 1u);
            (void)call(rt, ctx, UninitCopy, {source + used, source_end, end, frame.at(1u)});
        }
        bytes = count << kShift;
    }
    put(rt, self + 4u, word(rt, self) + bytes);
    ctx.gpr[2] = self;
}

// 0x08B14A18(owner, file, request) -> bytes read, 0 or -1: one read of a buffered stream. request = {buffer +0, length
// +4}; the stream state file[0x10] holds {handle +0, base +4, offset +8, left +0xC, generation +0x10}. The length is
// capped to what is left; a generation 0x08B14724 reports that differs from the stream's is resynced by 0x08B129F4.
// With a positive generation the 64 KiB pages the read touches (base >> 16 .. (base + length - 1) >> 16) are checked with
// 0x08B12D50 (a page that answers 0 abandons the loop); when all are ready, 0x08B33E50 reads them and a full read whose
// generation is unchanged is kept. Otherwise — a page not ready, a short read, the generation changed — 0x08B1297C runs
// first and the read is retried. A generation <= 0 skips both the page check and that retry: the original reads at once
// (`blez s5, 0x08B14AF4` lands on the read, not on the 0x08B1297C call at 0x08B14AE8). A negative result stores
// 0x08B1830C's code at file + 4 and returns -1; a positive one is copied (0x08B13DC8 from base + offset, then
// 0x08C7AAF8 over the buffer) and advances offset / left.
void func_08B14A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 file = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    // `addiu sp, sp, -0x30`: the original's frame is its register-save area, and every callee below runs with it
    // lowered (the harness compares sp at each call), even though no local of this body lives in it.
    GuestFrame frame(ctx, 0x30u);
    const u32 stream = word(rt, file + 0x10u);
    const u32 buffer = word(rt, request);
    u32 length = word(rt, request + 4u);
    const u32 left = word(rt, stream + 0xCu);  // `sltu v0, v1, s1; movn s1, v1, v0`
    if (left < length) length = left;
    u32 generation = call(rt, ctx, 0x08B14724u, {owner, file, request});
    if (generation != word(rt, stream + 0x10u)) {
        (void)call(rt, ctx, 0x08B129F4u, {owner, file, generation});
        generation = word(rt, stream + 0x10u);
    }
    const auto read = [&] { return call(rt, ctx, 0x08B33E50u, {word(rt, stream), buffer, length}); };
    // 0x08B14AE8: 0x08B1297C(owner, file), then the read at 0x08B14AF4.
    const auto reset_and_read = [&] {
        (void)call(rt, ctx, 0x08B1297Cu, {owner, file});
        return read();
    };
    u32 got;
    if (signed_of(generation) <= 0) {  // `blez s5` lands on the read itself: no page check, no retry
        got = read();
    } else {
        const u32 base = word(rt, stream + 4u);
        const u32 last_page = ((length != 0u ? length - 1u : 0u) + base) >> 16;  // `movz v1, zero, s1`
        bool ready = true;
        for (u32 page = base >> 16; page <= last_page; ++page) {
            if (call(rt, ctx, 0x08B12D50u, {owner, page}) == 0u) {
                ready = false;  // 0x08B14AC0: straight to the reset at 0x08B14AE8
                break;
            }
        }
        if (!ready) {
            got = reset_and_read();
        } else {
            got = read();
            const bool kept = got == length && call(rt, ctx, 0x08B14724u, {owner, buffer, length}) == generation;
            if (!kept) got = reset_and_read();
        }
    }
    if (signed_of(got) < 0) {
        put(rt, file + 4u, call(rt, ctx, 0x08B1830Cu, {got}));
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (got != 0u) {
        (void)call(rt, ctx, 0x08B13DC8u, {word(rt, stream + 4u) + word(rt, stream + 8u), buffer, got});
        (void)call(rt, ctx, 0x08C7AAF8u, {buffer, got});
        // 0x08B14B50: both words are loaded before either store, and the original leaves the new offset in v1.
        const u32 offset = word(rt, stream + 8u);
        const u32 remaining = word(rt, stream + 0xCu);
        put(rt, stream + 0xCu, remaining - got);
        put(rt, stream + 8u, got + offset);
        ctx.gpr[3] = got + offset;
    }
    ctx.gpr[2] = got;
}

// 0x08AE8874(self = a0, records = a1 (four 12-byte records), values = a2 (four floats)): for each of the four records
// whose signed halfword +0x20 is not zero, the value at values[i] times the scale 0x08CB6148 is truncated and added to
// the signed halfword +0x1E; the entry of the 129-column table 0x08CE02A0 at row +0x1C, column (that sum) >> 5 is
// interpolated by (sum & 0x1F) / 32 and the result scaled by the halfword +0x20 (>> 12); that is 0x08AE69A0(self, +0x1A)
// times a per-kind factor: kind 2/3/4/6/7/16/22/28/34 take ((amount + 0x1000) >> 1 - weight + 0x1000) >> 12, kinds 5/8/11
// add 0x08AE69A0's answer, kinds 9/10/17/23/29/35 run 0x08AD986C((amount * 3 << 10) >> 12) first. The result goes to
// 0x08AE6920(self, +0x1A, result); the other kinds call nothing. v0 = 0.

// 0x08AFF62C(self, a1, f12 = dt): one integration step; nothing when the scale self[0xD8][0x60] is zero (v0 = self[0xD8]).
// The 64-bit values 0x08C45E40(self + 0x80; scale), 0x08C45FB8(&that, a1) and 0x08C45DC0(&that; dt) build a step through
// 0x08C46718 / 0x08BAE2FC into frame vectors that 0x08C46508 adds to self + 0x38; then 0x08C45E40(self + 0x8C; dt)
// through 0x08C46718 is added to self + 0x44, and 0x08C468E4(self + 0x50, 0x08C45E2C(self + 0x5C, self + 0x44)); the
// accumulators self + 0x80 .. + 0x94 are cleared.
} // namespace
} // namespace new_batch_main_198_f14
} // namespace gt::game

#define NEWMAIN198(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_198_f14::name, gt::ReturnKind::kind)
NEWMAIN198(0x08B14A18u, func_08B14A18, Word);
