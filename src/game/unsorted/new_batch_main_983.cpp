// New batch 983 (main session): hand-written structured C from tools.disasm for functions whose earlier drafts
// mismatched the original gate or were skipped. Drafts only: no gate ran here; the shapes of the arguments each
// body dereferences are in gt-ops shapes/shapes_main983.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_983 {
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

// A `jal` whose callee also leaves a second answer in $v1 (the 64-bit getters): v0 - v1 is one value.
struct Wide {
    u32 low;
    u32 high;
};
Wide call_wide(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}

// A `lw v0, slot(v1); jalr v0` call whose callee starts with v0 = `entry` (the vtable word the caller had there,
// not the target) and the slot's address in $v1.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 target,
              std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = entry;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// Arithmetic shift right, as `sra`.
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }
// `mult` + `mflo`: the low 32 bits of the signed product.
u32 mult_low(s32 a, s32 b) { return static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)); }
// The compiler's signed `x / 2` (`srl 31`, add, `sra 1`), which the heap helpers use for the parent index.
s32 divide_by_two(s32 value) {
    const u32 sign = static_cast<u32>(value) >> 31u;
    return static_cast<s32>((static_cast<u32>(value) + sign)) >> 1;
}
// The compiler's `x / 6` over a byte distance: `sra 1`, then the 0xAAAAAAAB reciprocal's low word.
u32 divide_by_six(u32 bytes) { return mult_low(sar(static_cast<s32>(bytes), 1), -1431655765); }
// `min` (signed), as Allegrex's MIN.
s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }

// The callee-saved registers (s0-s7, fp) a function that saves them restores before returning.
struct Saved {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;
};
struct SavedFloat20 {
    AllegrexContext &ctx;
    float saved;
    explicit SavedFloat20(AllegrexContext &c) : ctx(c), saved(c.fpr[20]) {}
    ~SavedFloat20() { ctx.fpr[20] = saved; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;
};

// --- 0x08B43FC8 ---
// a0 = an object (a vtable at +0, the table at +0x454 with a count at +0x8D4), a3 = a two-word clock pair at +8/+0xC,
// t0 = 0x10 (the only mode handled). Looks the slot up by the object's timer (+0x8DC), reads the game clock through
// slot 0x8C as a 64-bit pair, records the pair, the clock and the elapsed 64-bit difference in a 0x28-byte record
// (08B40950), then walks the used slots of the table: each chain node's candidate (08B3E6E8) that answers non-zero
// sends event 0x4E26 with the node's fields (08B42E74), and the object's own fields go out through 08B42A90.
void func_08B43FC8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    Saved saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 times = ctx.gpr[7];
    if (ctx.gpr[8] != 0x10u) {  // the `addiu v0, zero, 0x10` stays in v0 on this exit
        ctx.gpr[2] = 0x10u;
        return;
    }
    const u32 slot = call(rt, ctx, 0x08B3F098u, {self + 0x8DCu, ctx.gpr[5], ctx.gpr[10], ctx.gpr[11]});
    if (slot == 0u) {
        ctx.gpr[2] = slot;
        return;
    }
    put8(rt, slot + 5u, 1u);
    const u32 clock = word(rt, word(rt, self) + 0x8Cu);
    ctx.gpr[2] = clock;  // the callee starts with the slot's address in v0
    const Wide now = call_wide(rt, ctx, clock, {self, 0u});

    const u32 previous_low = word(rt, times + 8u);
    const u32 previous_high = word(rt, times + 0xCu);
    const u32 elapsed_low = now.low - previous_low;
    const u32 borrow = now.low < elapsed_low ? 1u : 0u;  // `sltu v0, v0, t2` reads the borrow backwards
    const u32 elapsed_high = now.high - previous_high - borrow;

    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    put(rt, frame.at(0x30u), previous_low);
    put(rt, frame.at(0x34u), previous_high);
    put(rt, frame.at(0x38u), now.low);
    put(rt, frame.at(0x3Cu), now.high);
    put(rt, frame.at(0x40u), elapsed_low);
    put(rt, frame.at(0x44u), elapsed_high);
    put(rt, frame.at(0x48u), 1u);  // the asm clears the word and then sets its low byte to 1
    put(rt, frame.at(0x4Cu), 0u);
    call(rt, ctx, 0x08B40950u, {self, slot, 0x2713u, frame.at(0x28u), 0x28u, 1u});

    const u32 base = self + 0x454u;
    const u32 count = word(rt, base + 0x480u);
    u32 index = 0u;
    bool have_slot = false;
    if (count != 0u) {
        if (rt.memory().load8(base + 0x400u) != 0u) {
            have_slot = true;
        } else {
            for (u32 next = 1u;; ++next) {
                if (next == count) break;
                if (rt.memory().load8(base + 0x400u + next) != 0u) {
                    index = next;
                    have_slot = true;
                    break;
                }
            }
        }
    }
    if (have_slot) {
        u32 chain = word(rt, base + 4u * index);
        while (chain != 0u) {
            const u32 item = word(rt, chain);
            if (item != 0u && call(rt, ctx, 0x08B3E6E8u, {item}) != 0u) {
                put(rt, frame.at(0x00u), half(rt, slot));  // the ninth argument sits where the caller's sp is
                call_slot(rt, ctx, half(rt, slot), 0x08B42E74u,
                          {self, static_cast<u32>(signed_half(rt, item)),
                           static_cast<u32>(signed_half(rt, item + 0x28u)),
                           static_cast<u32>(signed_half(rt, item + 0x16u)), word(rt, item + 0x18u),
                           word(rt, item + 0x1Cu), word(rt, item + 4u), rt.memory().load8(item + 8u)});
            }
            chain = word(rt, chain + 8u);
        }
    }

    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), word(rt, slot + 0x38u));
    put(rt, frame.at(0x1Cu), word(rt, slot + 0x3Cu));
    put(rt, frame.at(0x20u), half(rt, slot));
    put(rt, frame.at(0x24u), 0u);
    ctx.gpr[2] = call_slot(rt, ctx, word(rt, slot + 0x38u), 0x08B42A90u,
                           {self, 0x4E26u, frame.at(0x10u), 0x18u, 0u, 1u, word(rt, slot + 0x38u),
                            word(rt, slot + 0x3Cu)});
}

// --- 0x08C16480 ---
// __push_heap over 0x2C-byte elements (two words, two float4s at +8 and +0x18, a word at +0x28): a0 = first,
// a1 = hole index, a2 = top index, a3 = the value, t0 = the comparator. The hole moves up while the parent
// compares less than the value; v0 is the value's last word (what the final store leaves behind).
void copy_element_2c(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x2Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}
void func_08C16480(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(ctx);
    const u32 first = ctx.gpr[4];
    u32 hole = ctx.gpr[5];
    const u32 top = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    const u32 compare = ctx.gpr[8];
    u32 parent = static_cast<u32>(divide_by_two(static_cast<s32>(hole - 1u)));
    if (static_cast<s32>(top) < static_cast<s32>(hole)) {  // `slt`, signed
        for (;;) {
            const u32 parent_element = first + 44u * parent;
            // 0x08A15D54 calls the comparator object with the two elements.
            if (call(rt, ctx, 0x08A15D54u, {compare, parent_element, value}) == 0u) break;
            copy_element_2c(rt, first + 44u * hole, parent_element);
            hole = parent;
            parent = static_cast<u32>(divide_by_two(static_cast<s32>(hole - 1u)));
            if (!(static_cast<s32>(top) < static_cast<s32>(hole))) break;
        }
    }
    copy_element_2c(rt, first + 44u * hole, value);
    ctx.gpr[2] = word(rt, value + 0x28u);
}

// --- 0x08C47728 ---
// A vector of 6-byte elements (1.5 words: two halfwords and a halfword, copied with lwl/lwr): a0 = the vector
// (begin/end/capacity at +0/+4/+8), a1 = the insertion position, a2 = the element. With room it copies the last
// element over the end, shifts the tail right and stores the element; without, it reallocates at twice the count
// (or 1) and copies through 08C470B4 / 08C470A4. v0 is the value's first word in place, the new capacity in the
// grow path.
void func_08C47728(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 end = word(rt, self + 4u);
    if (end == word(rt, self + 8u)) {
        const u32 begin = word(rt, self);
        const u32 count = divide_by_six(end - begin);
        if (count == 0x2AAAAAAAu) call(rt, ctx, 0x08B5ADDCu, {0x08CB4AD4u});
        u32 length = 1u;
        u32 bytes = 6u;
        if (count != 0u) {
            length = count * 2u;
            bytes = length < count ? 0xFFFFFFFCu : 6u * length;  // the overflow arm allocates 0xFFFFFFFC
        }
        const u32 buffer = call(rt, ctx, 0x08B35DA0u, {bytes});
        const u32 middle = call(rt, ctx, 0x08C470B4u, {word(rt, self), position, buffer, frame.at(0x02u)});
        if (middle != 0u) {
            put16(rt, middle + 4u, half(rt, value + 4u));
            put16(rt, middle, half(rt, value));
            put16(rt, middle + 2u, half(rt, value + 2u));
        }
        const u32 new_end = call(rt, ctx, 0x08C470B4u, {position, word(rt, self + 4u), middle + 6u, frame.at(0x01u)});
        call(rt, ctx, 0x08C470A4u, {word(rt, self), word(rt, self + 4u), frame.at(0x00u)});
        if (word(rt, self) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, self)});
        put(rt, self + 8u, buffer + bytes);
        put(rt, self + 4u, new_end);
        put(rt, self, buffer);
        ctx.gpr[2] = buffer + bytes;
        return;
    }

    // Room left: the last element is copied over the end, then the tail moves right and the element goes in.
    if (end != 0u) {
        const u32 last = end - 6u;
        put16(rt, end + 4u, half(rt, last + 4u));
        put16(rt, end, half(rt, last));
        put16(rt, end + 2u, half(rt, last + 2u));
    }
    const u32 destination = word(rt, self + 4u) - 6u;
    const u32 shifts = divide_by_six(destination - position);
    put(rt, self + 4u, word(rt, self + 4u) + 6u);  // the asm bumps the end before reading the value
    put(rt, frame.at(0x04u), word(rt, value));
    put16(rt, frame.at(0x08u), half(rt, value + 4u));
    if (static_cast<s32>(shifts) > 0) {
        u32 source = destination;
        u32 target = destination;
        for (u32 moved = 0u; moved != shifts; moved += 1u) {
            source -= 6u;
            put16(rt, target, half(rt, source));
            put16(rt, target + 2u, half(rt, source + 2u));
            put16(rt, target + 4u, half(rt, source + 4u));
            target -= 6u;
        }
    }
    put(rt, position, word(rt, frame.at(0x04u)));
    put16(rt, position + 4u, half(rt, frame.at(0x08u)));
    ctx.gpr[2] = word(rt, value);
}

// --- 0x08911B80 ---
// a0 = an object (the byte at +0x31 and the two 0x10-byte blocks at +0x34 and +0x3C), a1 / a2 = the two arguments
// the block fillers take, a3 = an object whose vtable slots 0x108 and 0x10C answer two parts. Formats the two names
// into a 0x20-byte buffer (08B3767C), fills a block per name (08BC0808) and releases each temporary's references.
void release_reference(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    u32 count = word(rt, object + 4u);
    put(rt, object + 4u, count - 1u);
    if (count != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    count = word(rt, object + 8u);
    put(rt, object + 8u, count - 1u);
    if (count != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

// --- 0x08AE6BCC ---
// a0 = a circular list head (its +0 holds the first node), a1 = the value stored at the node's +0x10, a2 = the kind
// (a 13-entry jump table clamps a3's value per kind into a2), a3 = extra, t0 = the count (a float is derived from
// it), t1 = a selector. Builds / relinks the global node at 0x08D409C0 and answers it (0 when nothing is built).

// --- 0x08BDF848 ---
// Vector assignment over 0x1C-byte elements (begin/end/capacity at +0/+4/+8): a0 = the destination, a1 = the
// source. Not enough capacity: the source is copied into a fresh buffer and the old one destroyed. Otherwise the
// shared head is copy-assigned (08BDDFDC / 08BDEC3C per element) and the source's tail is either constructed
// after it or the destination's tail is destroyed. v0 = a0.
void copy_element_1c(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    // The first word sits in the first call's delay slot, before the two sub-objects are copy-assigned.
    const u32 first = word(rt, source);
    put(rt, destination, first);
    call(rt, ctx, 0x08BDDFDCu, {destination + 4u, source + 4u});
    call(rt, ctx, 0x08BDEC3Cu, {destination + 0x10u, source + 0x10u});
}

// --- 0x08C7125C ---
// a0 = an object (vtable at +0, the sub-object at self + word(vtable - 0xC)), a2 and a3 = two more arguments for the
// handler. Builds a temporary at sp+0x20 (08C70314) and, through the holder at sub+0x80's slot 0x14 (slot 0x18 when
// sub+0x0C masked with 0x4A is 0x40 or 8), hands it the temporary, the sub-object, the selector byte from sub+0x74
// and a2/a3; a non-zero low byte of the answer's v1 sets bit 0 of sub+0x14 (08C54CFC). When the object's +0xC flag
// has 0x2000 set and 08B62318 is 0, the slot's 0x18 answer -1 also sets that bit. v0 = a0.

// --- 0x08A3C930 ---
// a2 = 1, 2 or 3 (which of a3's three objects take part), a3 = three object pointers. Builds a temporary at sp+0xC
// (08A3A9D0), takes a code from 08A3A318 and a float from 08A3A320 (or the slot 0x30 byte / slot 0x54 float of the
// objects for kinds 2 and 3), then calls 08A3A520 with the temporary's object, the word at sp+8, the code and the
// float. Two reference-counted temporaries (sp+4, sp+8) are released and the temporary destroyed; v0 is not set.
float component_float(Runtime &rt, AllegrexContext &ctx, u32 object);
u32 component_code(Runtime &rt, AllegrexContext &ctx, u32 object);
u32 component_code(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
    return call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object});
}
float component_float(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD518u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    return ctx.fpr[0];
}
// The reference-counted temporary: release the block behind `raw` unless it is the static sentinel 0x08D74FD0 or
// the count at raw-4 is still positive (08B60804 / 08B8542C).
void release_temporary(Runtime &rt, AllegrexContext &ctx, u32 raw, u32 flag_address) {
    const u32 control = raw - 0xCu;
    if (control == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {raw - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {control, flag_address});
}

// --- 0x08ACFAF0 ---
// a0 = an object to destroy: stores the vtable 0x08CD6B38, destroys the elements of the two runs at +0x44C..+0x2A4
// and +0x1A8+0xFC..+0xFC (0xD4 bytes each) through their vtable's first slot, calls 08B28DC4 on +0xB8, empties the
// two 0x18-byte containers at +0xAC and +0x94 (each steps its +4 cursor back, releasing the reference-counted
// element it names, then frees the two lists behind its -8 node's +0x80 and +0x84), and tail-calls 0x08ABCF2C.
void release_element(Runtime &rt, AllegrexContext &ctx, u32 element) {
    const u32 first = word(rt, element + 4u);
    put(rt, element + 4u, first - 1u);
    if (first != 1u) return;
    const u32 vtable = word(rt, element);
    call_indirect(rt, ctx, word(rt, vtable + 8u), {element});
    const u32 second = word(rt, element + 8u);
    put(rt, element + 8u, second - 1u);
    if (second != 1u) return;
    call_indirect(rt, ctx, word(rt, vtable + 0xCu), {element});
}
void destroy_container(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 end = word(rt, address - 4u);
    while (word(rt, address + 4u) != end) {
        const u32 current = word(rt, address + 4u);
        if (current == word(rt, address)) {
            const u32 block = word(rt, current + 0x80u);
            put(rt, address + 4u, block + 0x78u);
            put(rt, address, block);
        } else {
            put(rt, address + 4u, current - 8u);
        }
        const u32 element = word(rt, word(rt, address + 4u) + 4u);
        if (element != 0u) release_element(rt, ctx, element);
    }
    const u32 node = word(rt, address - 8u);
    put(rt, address + 8u, 0u);
    if (node == 0u) return;
    u32 link = word(rt, node + 0x80u);
    while (link != 0u) {
        const u32 next = word(rt, link + 0x80u);
        call(rt, ctx, 0x08B35254u, {link});
        link = next;
    }
    u32 entry = node;
    while (entry != 0u) {
        const u32 next = word(rt, entry + 0x84u);
        call(rt, ctx, 0x08B35254u, {entry});
        entry = next;
    }
}

} // namespace
} // namespace new_batch_main_983
} // namespace gt::game

#define NEW983(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_983::name, gt::ReturnKind::kind)
NEW983(0x08B43FC8u, func_08B43FC8, Word);
NEW983(0x08C16480u, func_08C16480, Word);
NEW983(0x08C47728u, func_08C47728, Word);
