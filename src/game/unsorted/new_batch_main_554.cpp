// New batch 554: functions whose earlier drafts could not be verified because the gate lacked usable inputs, written as
// structured C from `tools.disasm`. Each body follows the original's order (a delay slot runs before its branch or call),
// keeps v0 as the asm leaves it on every exit path, passes every register the callee reads, and puts the callee-saved
// registers back. No names: none has evidence. Synthetic input shapes: /tmp/claude-1000/shapes_main554.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_554 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The callee-saved general registers: the originals save and restore them, the bodies set them because callees may read
// them (the harness compares them at return).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[10];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[28];
        saved[9] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[28] = saved[8];
        ctx.gpr[30] = saved[9];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

// $f20 is callee-saved too, and the basis builder keeps 1.0f in it across its calls.
struct SavedFloat20 {
    AllegrexContext &ctx;
    float saved;
    explicit SavedFloat20(AllegrexContext &c) : ctx(c), saved(c.fpr[20]) {}
    ~SavedFloat20() { ctx.fpr[20] = saved; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;
};

// A stack pointer the body lowers itself (`subu sp, sp, v0`, an alloca the prologue's size does not cover).
struct ScopedStackPointer {
    AllegrexContext &ctx;
    u32 saved;
    explicit ScopedStackPointer(AllegrexContext &c) : ctx(c), saved(c.gpr[29]) {}
    ~ScopedStackPointer() { ctx.gpr[29] = saved; }
    ScopedStackPointer(const ScopedStackPointer &) = delete;
    ScopedStackPointer &operator=(const ScopedStackPointer &) = delete;
};

// --- 08BC1CB4: a container teardown that searches a list for the entry whose key matches the one in *a1, unlinks it,
// releases the sub-list it owns, then releases the container itself.
void func_08BC1CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key_holder = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[22] = self;
    ctx.gpr[16] = key_holder;
    const u32 object = word(rt, self);
    if (object == 0u) return;
    call(rt, ctx, 0x08B34888u, {object + 0x6Cu});
    const u32 owner = word(rt, self);
    ctx.gpr[21] = owner;
    const u32 head = owner + 0x98u;
    ctx.gpr[19] = head;
    const u32 first = word(rt, head);
    if (first == head) {
        call(rt, ctx, 0x08BBCFA0u, {self});
        return;
    }
    const u32 key = word(rt, key_holder);
    ctx.gpr[20] = key;
    u32 target = head;
    for (u32 node = first;;) {
        ctx.gpr[18] = node;
        const u32 item = word(rt, node + 8u);
        const u32 item_key = word(rt, item - 0xCu);
        const u32 key_value = word(rt, key - 0xCu);
        ctx.gpr[17] = item_key;
        ctx.gpr[16] = key_value;
        const u32 result = call(rt, ctx, 0x08B36170u, {item, key, key_value < item_key ? key_value : item_key});
        if (result == 0u && item_key == key_value) {
            target = node;
            break;
        }
        const u32 following = word(rt, node);
        if (following == head) break;
        node = following;
    }
    if (target != head) {
        const u32 list = target + 0x18u;
        u32 child = word(rt, list);
        u32 previous = 0u;
        ctx.gpr[18] = list;
        put(rt, target + 0x14u, 0u);
        while (child != 0u) {
            const u32 following = word(rt, child + 4u);
            put(rt, frame.at(8u), child);
            put(rt, frame.at(0xCu), previous);
            const GuestResult erased = call_guest(rt, ctx, 0x08BBD1B8u, {list, frame.at(8u)}, {});
            ctx.gpr[2] = erased.v0;
            ctx.gpr[3] = erased.v1;
            put(rt, frame.at(0x10u), erased.v0);
            put(rt, frame.at(0x14u), erased.v1);
            put(rt, frame.at(0x20u), erased.v0);
            put(rt, frame.at(0x24u), erased.v1);
            call_indirect(rt, ctx, word(rt, word(rt, child) + 4u), {child});
            ctx.gpr[2] = child;
            previous = child;
            child = following;
        }
    }
    call(rt, ctx, 0x08BBCFA0u, {self});
}

// --- 0883F508: reserves `count` entries (a non-positive count is measured first), fills two alloca arrays through
// 0x089304D0, then for each entry builds a temporary at the frame base, assigns it to the container's element and
// releases it. Returns `this`.
void func_0883F508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 input = ctx.gpr[5];
    u32 count = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ScopedStackPointer stack(ctx);
    ctx.gpr[21] = self;
    ctx.gpr[19] = input;
    if (static_cast<s32>(count) <= 0) count = call(rt, ctx, 0x08931784u, {input});
    ctx.gpr[18] = count;
    call(rt, ctx, 0x08A98C1Cu, {self, count});
    if (count == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    ctx.gpr[29] -= ((count * 8u + 0x1Eu) >> 4u) << 4u;  // the asm's ins clears the low 4 bits
    const u32 array8 = ctx.gpr[29];
    ctx.gpr[29] -= ((count * 4u + 0x1Eu) >> 4u) << 4u;
    const u32 array4 = ctx.gpr[29];
    if (call(rt, ctx, 0x089304D0u, {input, array8, array4, count, 0u}) == 0u ||
        static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = self;
        return;
    }
    ctx.gpr[20] = array8;
    ctx.gpr[19] = array4;
    ctx.gpr[22] = frame.at(0u);
    u32 index = 0u;
    u32 entries8 = array8;
    u32 entries4 = array4;
    for (;;) {
        ctx.gpr[17] = index;
        const u32 first = word(rt, entries8);
        const u32 second = word(rt, entries8 + 4u);
        const u32 base = word(rt, word(rt, self) + 0x14u) + index * 4u;
        call(rt, ctx, 0x0884CC18u, {frame.at(0u), entries8, first, second, word(rt, entries4)});
        index += 1u;
        if (base != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {base, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        entries8 += 8u;
        entries4 += 4u;
        if (count == index) break;
    }
    ctx.gpr[2] = self;
}

// --- 0889B0B0: builds an orthonormal basis: the first axis is (a2 - a1) normalized into this[0..2], the second is
// (a3 - a1) kept at the frame, the third is their cross product into this[0x20..0x28] (0x088996D8) normalized, then
// this[0x10..0x18] = cross(third, first); the translation is a1 and w = 1.0f.
void func_0889B0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 origin = ctx.gpr[5];
    const u32 first_axis = ctx.gpr[6];
    const u32 second_axis = ctx.gpr[7];
    SavedRegisters saved(ctx);
    SavedFloat20 saved_float(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 third = self + 0x20u;
    ctx.gpr[18] = third;
    ctx.gpr[17] = origin;
    ctx.gpr[16] = self;
    const float one = 1.0f;
    ctx.fpr[20] = one;
    const float ox = float_at(rt, origin);
    const float oy = float_at(rt, origin + 4u);
    const float oz = float_at(rt, origin + 8u);
    const float ax = float_at(rt, first_axis) - ox;
    const float ay = float_at(rt, first_axis + 4u) - oy;
    const float az = float_at(rt, first_axis + 8u) - oz;
    const float bx = float_at(rt, second_axis) - ox;
    const float by = float_at(rt, second_axis + 4u) - oy;
    const float bz = float_at(rt, second_axis + 8u) - oz;
    put_float(rt, frame.at(0u), bx);
    put_float(rt, frame.at(4u), by);
    put_float(rt, frame.at(8u), bz);
    const float scale = one / std::sqrt(psp_mul(ax, ax) + psp_mul(ay, ay) + psp_mul(az, az));
    put_float(rt, self, psp_mul(ax, scale));
    put_float(rt, self + 4u, psp_mul(ay, scale));
    put_float(rt, self + 8u, psp_mul(az, scale));
    call(rt, ctx, 0x088996D8u, {third, self, frame.at(0u)});
    const float tx = float_at(rt, third);
    const float ty = float_at(rt, third + 4u);
    const float tz = float_at(rt, third + 8u);
    const float tscale = one / std::sqrt(psp_mul(tx, tx) + psp_mul(ty, ty) + psp_mul(tz, tz));
    put_float(rt, third, psp_mul(tx, tscale));
    put_float(rt, third + 4u, psp_mul(ty, tscale));
    put_float(rt, third + 8u, psp_mul(tz, tscale));
    call(rt, ctx, 0x088996D8u, {self + 0x10u, third, self});
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x2Cu, 0u);
    put_float(rt, self + 0x30u, float_at(rt, origin));
    put_float(rt, self + 0x34u, float_at(rt, origin + 4u));
    put_float(rt, self + 0x38u, float_at(rt, origin + 8u));
    put_float(rt, self + 0x3Cu, one);
}

// --- 08AE22E8: clamps two range bounds to +/-0x1000 for sound category `index` (< 0x20), stores them when they changed,
// then walks the category's active objects and notifies each one (0x08ADDF88). v0 is the asm's: 0 for a rejected index,
// the notification call's result, the stored high word when nothing changed, or the category/of the helper's results.

// --- 088B4178: copies a guest text stream into this's buffer (up to this->length bytes, counting only non-negative
// characters in this->count at +0x10), then moves the collected bit mask into the member at +8 when its bit length
// differs, copying the larger of the two runs.

// --- 0898310C / 0898325C: a destructor: stores two vtable words, releases the members at 0x1F8, 0x1F4 and the object at
// 0x1E4, frees the blocks behind 0x1E0, 0x1D4, 0x1BC and 0x120 (each a reference-counted block with a 0xC-byte header,
// released through 0x08B60804 / 0x08B8542C unless it is the shared empty block), then destroys the sub-objects at 0xF0
// and `this`.
void destroy_with_members(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = self;
    const u32 empty = 0x08D74FD0u;
    ctx.gpr[19] = empty;
    put(rt, self, 0x08CCCAB8u);
    put(rt, self + 0x38u, 0x08CCCCF4u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1F8u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1F4u});
    call(rt, ctx, 0x08BEEE28u, {self + 0x1E4u});
    u32 block = word(rt, self + 0x1E0u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(3u)});
        }
    }
    put(rt, self + 0xF0u, 0x08CCE158u);
    ctx.gpr[18] = self + 0xF0u;
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1D4u), word(rt, self + 0x1D8u), frame.at(2u)});
    u32 count = word(rt, self + 0x1DCu) - word(rt, self + 0x1D4u);
    if (word(rt, self + 0x1D4u) != 0u) {
        call(rt, ctx, 0x08A5BC54u, {word(rt, self + 0x1D4u), (count >> 2u) << 2u, 4u});
    }
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1BCu), word(rt, self + 0x1C0u), frame.at(1u)});
    count = word(rt, self + 0x1C4u) - word(rt, self + 0x1BCu);
    if (word(rt, self + 0x1BCu) != 0u) {
        call(rt, ctx, 0x08A5BC54u, {word(rt, self + 0x1BCu), (count >> 2u) << 2u, 4u});
    }
    block = word(rt, self + 0x120u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x0897D548u, {self + 0xF0u});
    call(rt, ctx, 0x0896BC0Cu, {self});
}

void func_0898325C(Runtime &rt, AllegrexContext &ctx) { destroy_with_members(rt, ctx); }

// --- 08B20330: initializes a state block: -1 at +0 and zeros at +4..+0xC, two 0x100-byte tables copied in at +0x10
// and +0x114 (with a zero word between them), the 0x20-byte table at +0x214 (then zeroed), and the fields at
// +0x234..+0x24C. Returns 5.
void func_08B20330(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(rt, self + 0x10u + i, word(rt, 0x08C9366Cu + i));
    put(rt, self + 0x110u, 0u);
    for (u32 i = 0u; i < 0x100u; i += 4u) put(rt, self + 0x114u + i, word(rt, 0x08C9356Cu + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(rt, self + 0x214u + i, word(rt, 0x08C9354Cu + i));
    call(rt, ctx, 0x08B36018u, {self + 0x214u, 0u, 0x20u});
    put(rt, self + 0x234u, 0x14u);
    put(rt, self + 0x238u, 5u);
    put(rt, self + 0x24Cu, 0u);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x240u, 0u);
    put(rt, self + 0x244u, 0u);
    put(rt, self + 0x248u, 0u);
    ctx.gpr[2] = 5u;
}

// --- 08B3265C: starts a subsystem: asks 0x08B321C8 whether it is available, opens 0x08D69110, then copies this's 9-byte
// descriptor at +0xC into a local, allocates a 0x2C00-byte pool (0x08C7AF18) and registers this with 0x08C7AED0.
// Returns 1 on success, 0 otherwise.

// --- 08B57968: a graphics-library command dispatcher on (a1 - 6) with five cases; each forwards to a library helper and
// returns, except the value case, which sets the per-slot flag byte and raises the library's flush bit. v0 is 0 for a
// command outside 0..4 and the new flag word for the value case.
void func_08B57968(Runtime &rt, AllegrexContext &ctx) {
    const u32 command = ctx.gpr[5] - 6u;
    const u32 index = ctx.gpr[4] - 0x65u;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = index;
    const u32 state = 0x08D6CE00u;
    switch (command) {
    case 0u:
        tail_call(ctx, 0x08B577F8u, {state, 0x87u, index});
        return;
    case 1u: {
        const u32 slot = state + (index << 3u) + (index << 5u) + 0x1C1u;  // index * 0x28, as the asm shifts it
        if (float_at(rt, 0x08CB61C4u) == ctx.fpr[12]) {
            put_byte(rt, slot, 0u);
        } else {
            put_byte(rt, slot, 1u);
            const GuestResult scaled = call_guest(rt, ctx, 0x08B58178u, {ctx.gpr[4]}, {});
            ctx.gpr[2] = scaled.v0;
            ctx.fpr[0] = scaled.f0;
            const GuestResult forwarded = call_guest(rt, ctx, 0x08B577F8u, {state, 0x8Bu, index}, {scaled.f0});
            ctx.gpr[2] = forwarded.v0;
        }
        const u32 flags = word(rt, state + 0x6Cu) | 0x400u;
        put(rt, state + 0x6Cu, flags);
        ctx.gpr[2] = flags;
        return;
    }
    case 2u:
        tail_call(ctx, 0x08B57938u, {state, 0x7Bu, index});
        return;
    case 3u:
        tail_call(ctx, 0x08B57938u, {state, 0x7Cu, index});
        return;
    case 4u:
        tail_call(ctx, 0x08B57938u, {state, 0x7Du, index});
        return;
    default:
        ctx.gpr[2] = 0u;
        return;
    }
}

// --- 08BBEA18: walks the intrusive list starting at this and releases every node that is not marked busy and whose
// holder is empty: destroys its sub-list (0x08BBD1B8 + the virtual at +4), drops the reference at +0x10 (atomic
// decrement, virtual at +0xC at zero) and frees the block at +8 (0x08B60804 / 0x08B93554), then frees the node itself.

// --- 0880B184: fills a text table: four words at +0xC..+0x18, three entries built from the strings at 0x08C98400,
// 0x08C98408 and 0x08C98410 through 0x08A69B3C/0x08969160/0x08A7BFD0, each released afterwards, then the ready byte.
// The first entry's holder also takes the caller's a2 (the asm copies it to a1 before the first call).

// --- 0896275C: releases the two reference-counted members at +0 and +8 (each with the sub-object at +0x6C / +0x40 and a
// pair of counters at +4 / +8 whose last release runs the virtual at +8 / +0xC); the last release is a tail call.

// --- 08ADD8D8: looks `name` (a1) up in the table behind a0 (guarding a negative a0 and an empty a1), optionally
// switching to the entry's alternative text when the first match is not usable; writes the found text to *a2.
// v0 is the guard value for a rejected call, the table for a missing one, and otherwise 0 or the text that got copied.
void func_08ADD8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table_id = ctx.gpr[4];
    u32 name = ctx.gpr[5];
    const u32 output = ctx.gpr[6];
    const u32 guard = (table_id >> 31u) | (name < 1u ? 1u : 0u);
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[20] = output;
    ctx.gpr[18] = name;
    put(rt, output, 0u);
    ctx.gpr[2] = guard;
    if (guard != 0u) return;
    const u32 table = call(rt, ctx, 0x08ADB278u, {table_id, 0u});
    ctx.gpr[17] = table;
    if (table == 0u) return;
    const u32 entries = word(rt, table + 0x3Cu);
    if (entries == 0u) return;
    ctx.gpr[19] = 0u;
    u32 index = 0u;
    const u32 count = word(rt, table + 0x40u);
    const bool alternative_table = !(static_cast<s32>(name) < static_cast<s32>(entries)) &&
                                   static_cast<s32>(name) < static_cast<s32>(word(rt, table + 0x4Cu));
    if (!alternative_table) {
        if (static_cast<s32>(count) <= 0) {
            ctx.gpr[2] = 0u;
            return;
        }
        u32 candidate = 0u;
        for (;;) {
            const u32 text = word(rt, entries + index * 8u + 0xCu);
            candidate = text != 0u ? word(rt, table + 0x14u) + text : 0x08C90E14u;
            if (call(rt, ctx, 0x08B35FD8u, {candidate, name}) == 0u) break;
            index += 1u;
            ctx.gpr[19] = index;
            if (!(static_cast<s32>(index) < static_cast<s32>(word(rt, table + 0x40u)))) {
                ctx.gpr[2] = 0u;
                return;
            }
        }
        name = candidate;
        if (!(static_cast<s32>(index) < static_cast<s32>(word(rt, table + 0x40u)))) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    const u32 alternative_text = word(rt, table + 0x44u);
    ctx.gpr[2] = alternative_text;
    if (alternative_text != 0u) {
        u32 end = name;
        while (byte_u(rt, end) != 0u) end += 1u;
        call(rt, ctx, 0x08ADDBE8u, {output, end + 1u});
    }
    const u32 alternative = word(rt, table + 0x48u);
    if (alternative == 0u) return;
    call(rt, ctx, 0x08ADDBE8u, {output, alternative});
}

// --- 08B666E8: resolves a 64-bit key (a0, a1) through 0x08B67E04 and the global at 0x08C96698; on the slow path it fills
// a request record on the frame, runs 0x08B6E524 and returns the pair it produced. Returns (v0, v1).
void func_08B666E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_key = ctx.gpr[4];
    const u32 second_key = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[17] = second_key;
    ctx.gpr[16] = first_key;
    const GuestResult resolved = call_guest(rt, ctx, 0x08B67E04u, {first_key}, {});
    ctx.gpr[2] = resolved.v0;
    ctx.gpr[3] = resolved.v1;
    ctx.gpr[18] = resolved.v0;
    ctx.gpr[19] = resolved.v1;
    const u32 mode = word(rt, 0x08C96698u);
    ctx.gpr[20] = mode;
    if (mode != 0xFFFFFFFFu && call(rt, ctx, 0x08B6E4FCu, {first_key, second_key}) == 0u) {
        const GuestResult next = call_guest(rt, ctx, 0x08B6E268u, {first_key, second_key}, {});
        ctx.gpr[2] = next.v0;
        ctx.gpr[3] = next.v1;
        if (static_cast<s32>(call(rt, ctx, 0x08B71A90u,
                                  {next.v0, next.v1, word(rt, 0x08CB65D8u), word(rt, 0x08CB65DCu)})) > 0) {
            put(rt, frame.at(0u), 1u);
            put(rt, frame.at(4u), 0x08CB5E30u);
            put(rt, frame.at(8u), first_key);
            put(rt, frame.at(0xCu), second_key);
            put(rt, frame.at(0x10u), first_key);
            put(rt, frame.at(0x14u), second_key);
            put(rt, frame.at(0x18u), 0u);
            put(rt, frame.at(0x1Cu), 0u);
            put(rt, frame.at(0x20u), 0u);
            // mode 2 skips the probe and goes straight to the failure code; a probe answering 0 does the same.
            const bool failed = mode == 2u || call(rt, ctx, 0x08B6E524u, {frame.at(0u)}) == 0u;
            if (failed) put(rt, call(rt, ctx, 0x08B77D40u, {}), 0x21u);
            if (word(rt, frame.at(0x20u)) != 0u) {
                put(rt, call(rt, ctx, 0x08B77D40u, {}), word(rt, frame.at(0x20u)));
            }
            ctx.gpr[18] = word(rt, frame.at(0x18u));
            ctx.gpr[19] = word(rt, frame.at(0x1Cu));
        }
    }
    ctx.gpr[2] = ctx.gpr[18];
    ctx.gpr[3] = ctx.gpr[19];
}

// --- 08B78850: copies a0 into a0 (a0 = destination, a1 = block size, a2 = count, a3 = source cursor) block by block,
// refilling the cursor through 0x08B7B0CC while there is room; returns the whole-block count on a full copy and the
// number of blocks copied so far when the cursor runs dry.
void func_08B78850(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 block = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 cursor = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 total = block * count;
    ctx.gpr[20] = total;
    ctx.gpr[22] = count;
    ctx.gpr[21] = block;
    ctx.gpr[17] = cursor;
    if (total == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 available = word(rt, cursor + 4u);
    if (static_cast<s32>(available) < 0) {
        put(rt, cursor + 4u, 0u);
        available = 0u;
    }
    u32 source = destination;
    u32 remaining = total;
    for (;;) {
        if (available < remaining) {
            call(rt, ctx, 0x08B79A88u, {source, word(rt, cursor), available});
            put(rt, cursor, word(rt, cursor) + available);
            remaining -= available;
            source += available;
            if (call(rt, ctx, 0x08B7B0CCu, {cursor}) != 0u) {
                ctx.gpr[2] = (total - remaining) / block;
                return;
            }
            available = word(rt, cursor + 4u);
            continue;
        }
        call(rt, ctx, 0x08B79A88u, {source, word(rt, cursor), remaining});
        put(rt, cursor, word(rt, cursor) + remaining);
        put(rt, cursor + 4u, word(rt, cursor + 4u) - remaining);
        ctx.gpr[2] = count;
        return;
    }
}

// --- 08B93734: registers this object's type once: builds the two shared descriptors at 0x08D750F0 and 0x08D75060 when
// they are not built yet, then tail-calls 0x08B93430 with the object, its type id and the descriptor. Returns 0 for a
// null object.
void func_08B93734(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[16] = self;
    if (self == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 type = call_indirect(rt, ctx, word(rt, word(rt, self) + 8u), {self});
    ctx.gpr[18] = type;
    if (byte_s(rt, 0x08D75068u) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {0x08D75068u}) != 0u) {
            if (byte_s(rt, 0x08D750F0u) == 0) {
                if (call(rt, ctx, 0x08B6441Cu, {0x08D750F0u}) != 0u) {
                    put(rt, 0x08D752A8u + 8u, 0x08CBF670u);
                    put(rt, 0x08D752A8u + 4u, 0x08D752B4u);
                    put(rt, 0x08D752A8u, 0u);
                    call(rt, ctx, 0x08B64494u, {0x08D750F0u});
                }
            }
            put(rt, 0x08D752C4u, 0x08D752A8u);
            call(rt, ctx, 0x08B64494u, {0x08D75068u});
        }
    }
    if (byte_s(rt, 0x08D75060u) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {0x08D75060u}) != 0u) {
            put(rt, 0x08D752B8u + 8u, 0x08CBF670u);
            put(rt, 0x08D752B8u + 4u, 0x08D752C4u);
            put(rt, 0x08D752B8u, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D75060u});
        }
    }
    tail_call(ctx, 0x08B93430u, {self, type, 0x08D752B8u, 0u});
}

} // namespace
} // namespace new_batch_main_554
} // namespace gt::game

#define NEW554(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_554::name, gt::ReturnKind::kind)
NEW554(0x08BC1CB4u, func_08BC1CB4, Word);
NEW554(0x0883F508u, func_0883F508, Word);
NEW554(0x0889B0B0u, func_0889B0B0, Word);
NEW554(0x0898325Cu, func_0898325C, Void);
NEW554(0x08B20330u, func_08B20330, Word);
NEW554(0x08B57968u, func_08B57968, Word);
NEW554(0x08ADD8D8u, func_08ADD8D8, Word);
NEW554(0x08B666E8u, func_08B666E8, DoubleWord);
NEW554(0x08B78850u, func_08B78850, Word);
NEW554(0x08B93734u, func_08B93734, Word);
