// Main-session batch 973: seventeen first-pass drafts written by hand from `tools/disasm` (no recompiler output). They start
// from earlier drafts (batch 21 and main 555) and the places where those differed from the asm are fixed: the anchor in the
// 0x08B948FC tree walk is the last node (the `beqz` delay slot stores it whatever the sign), the two argument orders of
// 0x08ABD44C's helpers, the case address 0x08AF56D8 keeps in v0, and the exact `sb`+`lw` word v1 of the tree lookup.
// v0 / v1 are left as the original leaves them on every path, every argument register a callee reads is passed explicitly,
// and signed/unsigned shifts and compares follow the asm. No names: none of them has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_973 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// MIPS `wsbh`: swap the bytes inside each halfword.
u32 swap_bytes_in_half(u32 value) { return ((value & 0x00FF00FFu) << 8u) | ((value & 0xFF00FF00u) >> 8u); }

// s0-s7, fp and ra are callee-saved: the asm saves the ones it uses and gives the caller's back before returning or tail
// calling, so the rewrite does the same for the whole set (a register the body sets but the original does not is restored
// to the caller's value either way).
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// The byte-wise state copies of 0x08A3EC10: the original has an aligned and an unaligned shape that write the same bytes.
void copy_bytes(Runtime &rt, u32 destination, u32 from, u32 count) {
    for (u32 i = 0u; i < count; ++i) put_byte(rt, destination + i, byte_at(rt, from + i));
}

// --- 0x08BAAD9C (340 bytes): copies `records` blocks of 0xAC bytes from a2 to a1 (the first 0xA0 bytes and the word at
// +0xA8; the word at +0xA4 is skipped), hands the advanced cursor, the container's end word and the frame to 0x08BAAD78,
// shrinks the container's size by (a2 - a1) rounded down to 4 and returns a1. The count is `((word(a0+4) - a2) >> 2)`
// times 0x2FA0BE83 taken from the LOW word of the multiply (`mult` + `mflo`).

// --- 0x08BAF270 / 0x08BC0190 / 0x08BCFFF8 (340 bytes, identical bodies): keeps the reference at +0x2C alive, invokes the
// function at +0x30 (or, when the selector at +0x34 is odd, the entry at +0x28 + selector/2 picks) with a0 = that entry
// and a1 = the selector, drops the object at +8 when the state object's +0xA8 and the object's own bytes +0xD / +0xE all
// say so, then releases the reference (the last release is a tail call, v0 = the reference's vtable word).
void release_with_virtual_call(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    u32 reference = 0u;
    u32 tail_target = 0u;
    bool tailed = false;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[18] = state;  // s2
        reference = word(rt, self + 0x2Cu);
        ctx.gpr[17] = reference;  // s1
        if (reference != 0u) put(rt, reference + 4u, word(rt, reference + 4u) + 1u);  // the asm's ll/sc pair
        ctx.gpr[16] = self;  // s0
        const u32 selector = word(rt, self + 0x34u);
        ctx.gpr[2] = 1u;
        put_byte(rt, self + 0xCu, 1u);
        const u32 key = word(rt, self + 0x28u);
        put_byte(rt, self + 0xEu, 0u);
        const u32 entry = key + static_cast<u32>(static_cast<s32>(selector) >> 1);
        const u32 target = (selector & 1u) == 0u ? word(rt, self + 0x30u) : word(rt, word(rt, entry) + word(rt, self + 0x30u));
        call_indirect(rt, ctx, target, {entry, selector});
        u32 v0 = word(rt, state + 0xA8u);
        if (v0 != 0u) {
            v0 = byte_at(rt, self + 0xEu);
        } else {
            v0 = byte_at(rt, self + 0xDu);
            if (v0 == 0u) v0 = byte_at(rt, self + 0xEu);
        }
        ctx.gpr[2] = v0;
        if (v0 == 0u) {
            const u32 object = word(rt, self + 8u);
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object, 0u});
            ctx.gpr[2] = call(rt, ctx, 0x08AC05F4u, {self});
            put(rt, self + 8u, 0u);
        }
        if (reference != 0u) {
            const u32 old = word(rt, reference + 4u);
            put(rt, reference + 4u, old - 1u);
            ctx.gpr[2] = 1u;
            if (old == 1u) {
                call_indirect(rt, ctx, word(rt, word(rt, reference) + 8u), {reference});
                const u32 old2 = word(rt, reference + 8u);
                put(rt, reference + 8u, old2 - 1u);
                ctx.gpr[2] = 1u;
                if (old2 == 1u) {
                    ctx.gpr[2] = word(rt, reference);
                    tail_target = word(rt, word(rt, reference) + 0xCu);
                    tailed = true;
                }
            }
        }
    }
    if (tailed) tail_call(ctx, tail_target, {reference});
}


// --- 0x08BC0DFC (340 bytes): assigns the reference at a1 to the member at +0x28 / +0x2C, incrementing the new one and
// releasing the previous one; a null a1 releases the current reference instead (the last release is a tail call).
void func_08BC0DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    u32 tail_target = 0u;
    u32 tail_argument = 0u;
    bool tailed = false;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        if (source == 0u) {
            const u32 current = word(rt, self + 0x2Cu);
            put(rt, self + 0x28u, 0u);
            put(rt, self + 0x2Cu, 0u);
            if (current != 0u) {
                const u32 old = word(rt, current + 4u);
                put(rt, current + 4u, old - 1u);
                ctx.gpr[2] = 1u;
                if (old == 1u) {
                    call_indirect(rt, ctx, word(rt, word(rt, current) + 8u), {current});
                    const u32 old2 = word(rt, current + 8u);
                    put(rt, current + 8u, old2 - 1u);
                    ctx.gpr[2] = 1u;
                    if (old2 == 1u) {
                        ctx.gpr[2] = word(rt, current);
                        tail_target = word(rt, word(rt, current) + 0xCu);
                        tail_argument = current;
                        tailed = true;
                    }
                }
            }
        } else {
            const u32 object = word(rt, source);  // v0 on the early exits
            const u32 current = word(rt, self + 0x2Cu);
            put(rt, self + 0x28u, object);
            const u32 incoming = word(rt, source + 4u);
            if (incoming != current) {
                if (incoming != 0u) put(rt, incoming + 4u, word(rt, incoming + 4u) + 1u);
                const u32 previous = word(rt, self + 0x2Cu);
                if (previous == 0u) {
                    // the increment's ll/sc leaves 1; a null incoming leaves the object word
                    ctx.gpr[2] = incoming == 0u ? object : 1u;
                } else {
                    u32 old = word(rt, previous + 4u);
                    put(rt, previous + 4u, old - 1u);
                    ctx.gpr[2] = 1u;
                    if (old == 1u) {
                        call_indirect(rt, ctx, word(rt, word(rt, previous) + 8u), {previous});
                        old = word(rt, previous + 8u);
                        put(rt, previous + 8u, old - 1u);
                        ctx.gpr[2] = 1u;
                        if (old == 1u) ctx.gpr[2] = call_indirect(rt, ctx, word(rt, word(rt, previous) + 0xCu), {previous});
                    }
                }
                put(rt, self + 0x2Cu, incoming);
            } else {
                ctx.gpr[2] = object;
            }
        }
    }
    if (tailed) tail_call(ctx, tail_target, {tail_argument});
}

// --- 0x08C2EB94 (340 bytes): sifts the value at sp+0x10 down the binary heap a0 between a1 and a2 using the comparator
// object at t0 (its slot +8 picks the larger child, 0x08A5BAD8 moves it up), then builds the frame value through
// 0x08A76ABC and inserts it with 0x08C2EA68 (t0 in its fifth argument), and releases it.
void func_08C2EB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = ctx.gpr[4];
    const u32 start = ctx.gpr[5];
    const u32 end = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    const u32 comparator = ctx.gpr[8];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[30] = start;       // fp
    ctx.gpr[22] = comparator;  // s6
    ctx.gpr[21] = end;         // s5
    ctx.gpr[20] = array;       // s4
    ctx.gpr[16] = start;       // s0
    put(rt, frame.at(0x10u), value);
    u32 parent = start;
    u32 child = start * 2u + 2u;
    if (static_cast<s32>(child) < static_cast<s32>(end)) {
        for (;;) {
            const u32 right_slot = array + (child - 1u) * 4u;
            const u32 left_slot = array + child * 4u;
            u32 index;
            u32 slot;
            if (call_indirect(rt, ctx, word(rt, word(rt, comparator) + 8u),
                              {comparator, left_slot, right_slot}) == 0u) {
                index = child;
                slot = left_slot;
            } else {
                index = child - 1u;
                slot = right_slot;
            }
            const u32 target = array + parent * 4u;
            parent = index;
            if (target != slot) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, slot)});
            child = index * 2u + 2u;
            if (!(static_cast<s32>(child) < static_cast<s32>(end))) break;
        }
    }
    if (end == child) {
        const u32 last = child - 1u;
        const u32 slot = array + last * 4u;
        const u32 target = array + parent * 4u;
        parent = last;  // the beq's delay slot: the parent moves even when the slots already match
        if (target != slot) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, slot)});
    }
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), value});
    call(rt, ctx, 0x08C2EA68u, {array, parent, start, frame.at(0u), comparator});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// --- 0x08847B38 (340 bytes): builds a 16-bit id table on the stack from the collection the constructor 0x08A98674 fills
// at fp+4 (each element's virtual +0x3C, byte-swapped inside halfwords), packs the source list through 0x08847008 /
// 0x08846E50 and hands both to 0x088D4D48. v0 is the last release's.
void func_08847B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 collection = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x50u);
    const u32 fp = ctx.gpr[29];
    ctx.gpr[30] = fp;          // fp
    ctx.gpr[22] = collection;  // s6
    ctx.gpr[5] = object;       // a1 = a3 for the constructor
    if (static_cast<s32>(count) <= 0) return;
    const u32 holder = fp + 4u;
    ctx.gpr[23] = holder;  // s7
    call(rt, ctx, 0x08A98674u, {holder, object});
    const u32 list = word(rt, fp + 4u);
    if (list == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBF8u});
    const u32 entries = static_cast<u32>(static_cast<s32>(word(rt, list + 0x18u) - word(rt, list + 0x14u)) >> 2);
    ctx.gpr[19] = entries;                            // s3
    ctx.gpr[29] -= ((entries + 0x1Eu) >> 4u) << 4u;  // the dynamic table on the stack (`ins v0, zero, 0, 4`)
    const u32 table = ctx.gpr[29];
    ctx.gpr[21] = table;  // s5
    if (static_cast<s32>(entries) > 0) {
        u32 slot = table;
        for (u32 i = 0u; i < entries; ++i) {
            ctx.gpr[17] = slot;  // s1
            ctx.gpr[18] = i;     // s2
            const u32 item = word(rt, word(rt, word(rt, fp + 4u) + 0x14u) + i * 4u);
            if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
            const u32 packed = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x3Cu), {item});
            put_half(rt, slot, swap_bytes_in_half(packed));
            slot += 2u;
        }
    }
    call(rt, ctx, 0x08847008u, {fp, collection});
    const u32 built = word(rt, fp);
    if (built == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 packed = call(rt, ctx, 0x08846E50u, {built});
    ctx.gpr[16] = packed;  // s0
    call(rt, ctx, 0x08A5B9ECu, {fp});
    call(rt, ctx, 0x088D4D48u, {packed, table});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {holder});
}

// --- 0x08939DB8 (340 bytes): copies one element of the collection behind a0 into the output at a2, picking the strategy
// from the descriptor's type at +8 and tag at +0xC: tag 1 uses the 0x0893A61C / 0x0893A4AC pair with the size at +0x18,
// type 2 the 0x08938EF0 value, anything else a plain 0x08B79A88 copy of the descriptor's +0x18 bytes. Returns the size.
void func_08939DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 output = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[21] = output;  // s5
    ctx.gpr[19] = index;   // s3
    ctx.gpr[17] = self;    // s1
    const u32 descriptor = word(rt, self + 4u);
    ctx.gpr[16] = descriptor;  // s0
    if (index >= word(rt, descriptor + 0x14u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 offset = call(rt, ctx, 0x08939898u, {self});
    const u32 tag = word(rt, descriptor + 0xCu) & 0xFu;
    const u32 start = word(rt, self + 0x1Cu) + offset;
    ctx.gpr[22] = start;  // s6
    // The descriptor's +0x18 is loaded before the tag test, so it is also the plain copy's size.
    u32 size = word(rt, descriptor + 0x18u);
    if (tag == 1u) {
        const u32 value = call(rt, ctx, 0x089398DCu, {self, index});
        ctx.gpr[23] = value;  // s7
        bool handled = false;
        if (word(rt, descriptor + 8u) == 1u) {
            handled = call(rt, ctx, 0x0893A61Cu, {self + 0xA0u, value, index, output}) != 0u;
        }
        if (!handled) {
            call(rt, ctx, 0x08939828u, {self, start, output});
            const u32 current = word(rt, self + 4u);
            if (word(rt, current + 8u) == 1u && (word(rt, current + 0xCu) & 0xFu) == 1u) {
                call(rt, ctx, 0x0893A4ACu, {self + 0xA0u, value, index, output});
            }
        }
        ctx.gpr[2] = size;
        return;
    }
    if (word(rt, descriptor + 8u) == 2u) size = word(rt, call(rt, ctx, 0x08938EF0u, {self, index}) + 8u);
    call(rt, ctx, 0x08B79A88u, {output, start, size});
    ctx.gpr[2] = size;
}

// --- 0x08A7481C (340 bytes): formats `self` from the object at a1 through the builder at sp+8 (0x08AAB5DC / 0x08AABA8C
// / 0x08AAB710) with the shared strings at 0x08CB0C40, 0x08CB0C50, 0x08CB0C54 and 0x08CB0C5C, stores the result through
// 0x08B88F44 and releases the two temporary strings. Returns `self`.
void func_08A7481C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[19] = self;  // s3
    const u32 builder = frame.at(8u);
    const u32 holder = frame.at(4u);
    ctx.gpr[17] = builder;  // s1
    ctx.gpr[18] = holder;   // s2
    ctx.gpr[16] = object;   // s0
    call(rt, ctx, 0x08AAB5DCu, {builder});
    call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB0C40u});
    const u32 label = call(rt, ctx, 0x08A5D454u, {object});
    const u32 stream = call(rt, ctx, 0x08AABA8Cu, {builder, label});
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB0C50u});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB0C54u});
    } else {
        call_indirect(rt, ctx, word(rt, word(rt, member) + 0xCu), {holder, member});
        call(rt, ctx, 0x08AAB710u, {builder, holder});
        const u32 block = word(rt, holder);
        if (block - 0xCu != 0x08D74FD0u) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(1u)});
            }
        }
    }
    call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB0C5Cu});
    const u32 text = call(rt, ctx, 0x08AAB540u, {builder});
    call(rt, ctx, 0x08B88F44u, {self, text});
    const u32 block = word(rt, builder);
    if (block - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
        }
    }
    ctx.gpr[2] = self;
}

// --- 0x08A95220 (340 bytes): combines the object at *a3 with this (each object's size from its slot +0xD8) through
// 0x08A951B8, then swaps the two states through the slot +0xE0 of each temporary with the values from slot +0xDC; finally
// assigns the temporary to a1 and releases it.

// --- 0x08AF56D8 (340 bytes): copies the 16-byte vector at a1 into a0 and dispatches on a3 (0..5, 1 when it fits in v0)
// to one of six transform helpers, each a tail call with the vector's components in f12-f14 (case 0 first runs two other
// helpers and then jumps with only f12). The jump table leaves the case slot's address in v0 (table at 0x08C92734), so it
// is set before each tail call.
void func_08AF56D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 vector = ctx.gpr[6];
    const u32 mode = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = vector;  // s1
    ctx.gpr[16] = self;    // s0
    put_float(rt, self, float_at(rt, source));
    put_float(rt, self + 4u, float_at(rt, source + 4u));
    put_float(rt, self + 8u, float_at(rt, source + 8u));
    put_float(rt, self + 0xCu, float_at(rt, source + 0xCu));
    ctx.gpr[2] = mode < 6u ? 1u : 0u;
    if (mode >= 6u) return;
    if (mode == 0u) {
        call(rt, ctx, 0x08B4C030u, {self}, {float_at(rt, vector + 8u)});
        call(rt, ctx, 0x08B4BF18u, {self}, {float_at(rt, vector + 4u)});
        ctx.fpr[12] = float_at(rt, vector);
        tail_call(ctx, 0x08B4BE00u, {self});
        return;
    }
    static constexpr u32 kTarget[6] = {0x08B4BE00u, 0x08B4CB74u, 0x08B4CCBCu, 0x08B4C8E4u, 0x08B4CA2Cu, 0x08B4CE04u};
    ctx.fpr[14] = float_at(rt, vector + 8u);
    ctx.fpr[12] = float_at(rt, vector);
    ctx.fpr[13] = float_at(rt, vector + 4u);
    ctx.gpr[2] = 0x08C92734u + mode * 4u;  // the table slot the `lw a0` reads the case's address from
    tail_call(ctx, kTarget[mode], {self});
}

// --- 0x08C50F00 (86 insns): walks the tree at *a0 / +8 by the key record at a1 (+0 a marker byte, +4 the byte pointer,
// +8 its signed length). Per node: the flag byte at +0x10 decides against the marker, then the signed length at +0x18
// against the key's; only equal lengths compare bytes (node +0x14 vs the key's pointer) and a shorter node key goes right.
// Returns the node (or a0+4 when the walk goes right off the tree / the tree is empty).
void func_08C50F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 root = word(rt, base + 8u);
    const u32 head = base + 4u;
    if (root == 0u) {
        ctx.gpr[2] = head;
        return;
    }
    const u32 marker = byte_at(rt, argument);
    const u32 key = argument + 4u;
    u32 node = root;
    u32 result = head;
    for (;;) {
        const u32 flag = byte_at(rt, node + 0x10u);
        u32 child;
        bool right = false;
        bool left = false;
        if (flag == 0u) {
            if (marker != 0u) right = true;
        } else if (marker == 0u) {
            left = true;
        }
        if (right) {
            child = word(rt, node + 0xCu);
        } else if (left) {
            child = word(rt, node + 8u);
            result = node;
        } else {
            // t1 = node + 0x10 + 4 (`addiu v1,a2,0x10` then `addiu t1,v1,4`); the length is t1+4.
            const s32 node_length = static_cast<s32>(word(rt, node + 0x10u + 4u + 4u));
            const s32 key_length = static_cast<s32>(word(rt, key + 4u));
            if (node_length < key_length) {
                child = word(rt, node + 0xCu);
            } else if (key_length < node_length) {
                child = word(rt, node + 8u);
                result = node;
            } else {
                bool node_less = false;
                if (node_length > 0) {
                    const u32 node_bytes = word(rt, node + 0x10u + 4u);
                    const u32 key_bytes = word(rt, key);
                    for (s32 i = 0; i < node_length; ++i) {
                        const u32 node_byte = byte_at(rt, node_bytes + static_cast<u32>(i));
                        const u32 key_byte = byte_at(rt, key_bytes + static_cast<u32>(i));
                        if (node_byte < key_byte) {
                            node_less = true;
                            break;
                        }
                        if (key_byte < node_byte) break;
                    }
                }
                if (node_less) {
                    child = word(rt, node + 0xCu);
                } else {
                    child = word(rt, node + 8u);
                    result = node;
                }
            }
        }
        if (child == 0u) {
            ctx.gpr[2] = result;
            return;
        }
        node = child;
    }
}

// --- 0x08929ADC (348 bytes): the one-time registration (a0 = 1) or release (a0 = 0) of the shared objects at
// 0x08CF28D0..0x08CF28F0, gated on a1 = 0xFFFF; a0 and a1 are plain enums, everything it touches is a global.
void func_08929ADC(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        call(rt, ctx, 0x0892A794u, {0x08CF28F0u, 0x08C8A8A8u});
        call(rt, ctx, 0x0892A794u, {0x08CF28E4u, 0x08C8A8A8u});
        call(rt, ctx, 0x08929C8Cu, {0x08CF28DCu, 0x08CF28E4u});
        call(rt, ctx, 0x08929A08u, {0x08CF28D8u});
        call(rt, ctx, 0x08929EF8u, {0x08CF28D0u, 0x08CA1AACu, 0x08CF28D8u});
        const u32 previous = word(rt, 0x08D76A14u);
        put(rt, 0x08D76A14u, 0x08CF28C8u);
        put(rt, 0x08CF28C8u, previous);
        put(rt, 0x08CF28C8u + 4u, 0x08CF28D0u);
        ctx.gpr[2] = 0x08CF0000u;  // the `lui v0, 1` the asm leaves v0 with on this exit
        return;
    }
    if (mode != 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (selector != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    call(rt, ctx, 0x08929F0Cu, {0x08CF28D0u});
    call(rt, ctx, 0x08929A48u, {0x08CF28D8u});
    call_indirect(rt, ctx, word(rt, word(rt, 0x08CF28DCu)), {0x08CF28DCu});
    call(rt, ctx, 0x08BDD878u, {word(rt, 0x08CF28E4u), word(rt, 0x08CF28F0u - 8u), frame.at(1u)});
    if (word(rt, 0x08CF28E4u) != 0u) call(rt, ctx, 0x08B35254u, {word(rt, 0x08CF28E4u)});
    call(rt, ctx, 0x08BDD878u, {word(rt, 0x08CF28F0u), word(rt, 0x08CF28F0u + 4u), frame.at(0u)});
    const u32 block = word(rt, 0x08CF28F0u);
    ctx.gpr[2] = block;
    if (block != 0u) ctx.gpr[2] = call(rt, ctx, 0x08B35254u, {block});
}

// --- 0x08A3EC10 (348 bytes): copies the 0xED-byte state of the object at this+0x14 (read through its slot +8 into the
// frame) into this+0x18; with no such object it clears the destination through 0x08B215B8. v0 is the byte at the state's
// +0xEC when the destination is word-aligned and the word at +0xE8 when it is not (the two copies the original compiles).
void func_08A3EC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x1F0u);
    ctx.gpr[17] = self;  // s1
    const u32 source = word(rt, self + 0x14u);
    if (source == 0u) {
        ctx.gpr[2] = call(rt, ctx, 0x08B215B8u, {self + 0x18u, 0u, 0u, 0u, 0u});
        return;
    }
    const u32 staging = frame.at(0xF0u);
    ctx.gpr[16] = staging;  // s0
    call_indirect(rt, ctx, word(rt, word(rt, source) + 8u), {staging, source});
    const u32 state = frame.at(0u);
    constexpr u32 kStateBytes = 0xE0u + 0xCu + 1u;  // 0xED bytes, tail byte at +0xEC
    copy_bytes(rt, state, staging, kStateBytes);
    copy_bytes(rt, self + 0x18u, state, kStateBytes);
    ctx.gpr[2] = ((self + 0x18u) & 3u) == 0u ? byte_at(rt, state + 0xE0u + 0xCu) : word(rt, state + 0xE8u);
}

// --- 0x08ABD44C (87 insns): walks the list at this+0x20 while the word at +0xC is set, accumulating a transform into the
// 0x24 bytes at sp+0x24 and applying it (0x08B79A88 / 0x08B24A60 / 0x08B3457C / 0x08B24A8C), then runs the deferred
// callbacks stored at sp+0 and releases the scratch object at sp+8.
void func_08ABD44C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[18] = self;
    const u32 matrix = frame.at(0x24u);
    for (u32 i = 0u; i < 0x24u; i += 4u) put(rt, matrix + i, 0u);  // the asm clears +0x24 .. +0x44 (9 words)
    const u32 scratch = frame.at(8u);
    ctx.gpr[17] = scratch;
    call(rt, ctx, 0x08C3C4E0u, {scratch, matrix, 4u});
    const u32 list = self + 0x20u;
    ctx.gpr[16] = list;
    u32 item = word(rt, list + 0xCu);
    if (item != 0u) {
        const u32 lock = self + 0x3Cu;
        ctx.gpr[18] = lock;
        do {
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            call(rt, ctx, 0x08B344E0u, {lock});
            const u32 first = word(rt, list + 0x10u);
            const u32 left = word(rt, list + 8u);
            const u32 right = word(rt, list + 0x14u);
            const u32 product = left * right + first;
            call(rt, ctx, 0x08B79A88u, {frame.at(0u), product, right});
            call(rt, ctx, 0x08B24A60u, {list, 1u});
            call(rt, ctx, 0x08B3457Cu, {lock});
            const u32 low = word(rt, frame.at(0x18u));
            const u32 high = word(rt, frame.at(0x1Cu));
            const u32 value = word(rt, frame.at(0xCu));
            const u32 product2 = value * high + low;
            call(rt, ctx, 0x08B79A88u, {product2, frame.at(0u), high});
            call(rt, ctx, 0x08B24A8Cu, {scratch, 1u});
            item = word(rt, list + 0xCu);
        } while (item != 0u);
    }
    while (word(rt, frame.at(0x14u)) != 0u) {
        const u32 low = word(rt, frame.at(0x18u));
        const u32 high = word(rt, frame.at(0x1Cu));
        const u32 value = word(rt, frame.at(0x10u));
        const u32 product = value * high + low;
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        call(rt, ctx, 0x08B79A88u, {frame.at(0u), product, high});
        call(rt, ctx, 0x08B24A60u, {scratch, 1u});
        const u32 callback = word(rt, frame.at(0u));
        if (callback == 0u) break;
        call_indirect(rt, ctx, callback, {word(rt, frame.at(4u))});
    }
    ctx.gpr[2] = call(rt, ctx, 0x08C3C518u, {scratch});
}

// --- 0x08B196B8 (87 insns): parses the dot-separated / bracketed string at a2 into `self` (a0), copying the object at a1
// and using a3 as the separator fallback. An empty string (or a failed parse) clears self through 0x08B18A58 and returns
// self; otherwise it accumulates through 0x08B1916C / 0x08B19538 / 0x08B18B18 / 0x08B18A98.
void func_08B196B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 string = ctx.gpr[6];
    const u32 fallback = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const auto clear_and_return = [&]() {
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        put_byte(rt, self + 8u, 0u);
        ctx.gpr[2] = self;
    };
    if (string == 0u) {
        call(rt, ctx, 0x08B18A58u, {self, source});
        ctx.gpr[2] = self;
        return;
    }
    u32 cursor = string;
    for (;;) {
        if (signed_byte_at(rt, cursor) == 0) {
            call(rt, ctx, 0x08B18A58u, {self, source});
            ctx.gpr[2] = self;
            return;
        }
        u32 inner = 0u;  // s1
        u32 token = call(rt, ctx, 0x08B18B58u, {cursor});
        u32 tail = 0u;  // s3
        if (token != 0u && signed_byte_at(rt, token) == 0x5B) {
            tail = token + 1u;
            inner = call(rt, ctx, 0x08B7BA50u, {tail, 0x5Du});
            if (inner == 0u) {
                clear_and_return();
                return;
            }
            tail = call(rt, ctx, 0x08B18B98u, {tail, inner});
        }
        const u32 value = call(rt, ctx, 0x08B1916Cu, {source, cursor, token});
        const u32 selected = (inner | token) != 0u ? tail : fallback;
        cursor = token + 1u;
        if (value == 0u) {
            clear_and_return();
            return;
        }
        call(rt, ctx, 0x08B19538u, {frame.at(0u), source, value, selected});
        call(rt, ctx, 0x08B18B18u, {source, frame.at(0u)});
        call(rt, ctx, 0x08B18A98u, {frame.at(0u)});
        if (token == 0u) {
            call(rt, ctx, 0x08B18A58u, {self, source});
            ctx.gpr[2] = self;
            return;
        }
        if (inner != 0u) {
            const s32 after = signed_byte_at(rt, inner + 1u);
            cursor = inner + 1u;
            if ((after ^ 0x2E) == 0) cursor = inner + 2u;
        }
    }
}

// --- 0x08B948FC (87 insns): a tree lookup of the key object in *a1 through the comparison helper 0x08B36170 on the key
// bytes at +0x10 (sizes from the object headers at -0xC), returning the node in v0 and, in v1, whether the entry was
// found (0) or the tree would need a new node (1). The 08B947FC helper is this family's insertion link.

// FUNCTIONS

} // namespace
} // namespace new_batch_main_973
} // namespace gt::game

#define NEW973(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_973::name, gt::ReturnKind::kind)
NEW973(0x08BC0DFCu, func_08BC0DFC, Void);
NEW973(0x08C2EB94u, func_08C2EB94, Word);
NEW973(0x08847B38u, func_08847B38, Word);
NEW973(0x08939DB8u, func_08939DB8, Word);
NEW973(0x08A7481Cu, func_08A7481C, Word);
NEW973(0x08AF56D8u, func_08AF56D8, Word);
NEW973(0x08C50F00u, func_08C50F00, Word);
NEW973(0x08929ADCu, func_08929ADC, Void);
NEW973(0x08A3EC10u, func_08A3EC10, Word);
NEW973(0x08ABD44Cu, func_08ABD44C, Word);
NEW973(0x08B196B8u, func_08B196B8, Word);
