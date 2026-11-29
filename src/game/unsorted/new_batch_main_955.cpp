// New batch, main session 955: functions an earlier draft mismatched (or that were skipped twice), written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate is run by the verifier, not here.
//
// Conventions: every call passes the argument registers the original sets before the `jal` (a0-a3, t0-t3); the delay slot
// of a `jal` runs before the call; a `bnel` / `beql` delay slot only runs when the branch is taken; v0 is left as the
// original leaves it on every exit path; guest frames are the original's `addiu sp, sp, -N`; a tail call restores sp first
// (the original's `addiu sp` sits in the `j` delay slot) and then uses gt::tail_call.
// The s-registers are never written here, so they already hold the caller's values the original restores.
//
// Not drafted, with the gate's own reason: 0x08C576B4, 0x08C5792C, 0x08C57A68, 0x08C57BA4, 0x08C57CE0, 0x08C58094,
// 0x08C58314 and 0x08C585C4 all reach 0x08B5A9FC (a guest throw) when the buffer at vbase+0x84 is null. The original
// unwinds through a guest catch handler the harness does not model, so its import replay differs on that path and no
// change to the C fixes it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_955 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return ctx.gpr[2];
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ---- 0x08A394CC ----
// a0 = destination smart pointer, a1 = unused, a2 = a signed selector, a3 = pointer to the object slot. With a positive
// selector the scratch record is built on the stack, its word is the target (asserted non-null) and the object's vtable
// slot 0x54 result (f0) is stored at target+0x1C; otherwise the record's object's float at +0x1C becomes f12, a temporary
// smart pointer is built from it and moved into a0. v0 = the last call's result on both paths.

// ---- 0x08A41554 / 0x08A416BC ----
// a0 = destination object (its word 0 owns the node array at +0x14), a1 = container. Every node of the list hanging off
// container+0x38 (0x08A416BC: +0x20) is copied into that array, growing it when it is full; v0 = a0.
void copy_nodes(Runtime &rt, AllegrexContext &ctx, u32 list_offset) {
    const u32 destination = ctx.gpr[4];
    const u32 container = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 sentinel = container + list_offset;
    const u32 scratch = frame.at(0u);
    call(rt, ctx, 0x08A98A70u, {destination, container});
    u32 node = word(rt, container + list_offset + 8u);
    while (node != sentinel) {
        const u32 owner = word(rt, destination);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADBF4u});
        const u32 array = owner + 0x14u;
        call(rt, ctx, 0x08A6D2D4u, {scratch, node + 0x10u});
        u32 first = word(rt, array + 4u);
        const u32 last = word(rt, array + 8u);
        if (first != last) {
            if (first != 0u) {
                call(rt, ctx, 0x08A76ABCu, {first, scratch});
                first = word(rt, array + 4u);
            }
            put(rt, array + 4u, first + 4u);
        } else {
            call(rt, ctx, 0x08B8A03Cu, {array, first, scratch});
        }
        call(rt, ctx, 0x08A5B9ECu, {scratch});
        node = call(rt, ctx, 0x08B5F16Cu, {node});
    }
    ctx.gpr[2] = destination;
}

// ---- 0x08A7FBE8 ----
// a0 = destination smart pointer. Builds a temporary smart pointer on the stack (0x08A7C3A4), wraps the object it holds
// with the deleter 0x08CB14B4 (0x08A7F8E8), moves it into a0 and then releases the object through the header at sp+8
// (0x08B60804, then 0x08B8542C when the reference count is not positive) unless the header is the sentinel 0x08D74FD0.
// v0 = the final release's result.

// ---- 0x08AC79B0 ----
// a0 = two-word source, a1 = the third word. Takes the first of six global slots (table 0x08CFFD90, byte +0xD = in use)
// whose flag is clear, under its lock at +8, and fills it with the two source words and a1; when none is free it asks
// 0x08B1B92C for one. v0 = the slot's word 0 when a free one was taken, else that call's result.

// ---- 0x08AE740C ----
// a0 = a sound record: tears the voice array at +0x30 (a negative half ends it) down through 0x08AEF874 /
// 0x08AEF1A8, frees the id at +0x34 (0x08ADC230 when it is not negative) and relinks the record into the free list
// 0x08D409A4. v0 = word(self+4), which the relink always leaves at the list head.

// ---- 0x08B043D8 ----
// a0 = an owner whose word 0 is a block of four list headers (0x08C, 0x1C, 0x38, 0x44, 0x50, 0x60, 0x6C, 0x7C): every
// header is reset to "empty" (half 0xFFFF, following word 0) and the 0x38 one is re-pointed at 0x08D409A4; the tail call
// runs 0x08C49D08 on the 0x7C header with its two words.

// ---- 0x08B2BB74 ----
// a0 = an allocator: rebuilds the free list from its bucket array (+0x44, count at +0x48, eight bytes per bucket),
// coalescing adjacent blocks whose payload word has bit 0 set, and leaves the tail at +0x38 and the break at +0x3C.
// v0 keeps the last (block size & ~3) the walk computed, or (count << 3) when no bucket had an entry.
void func_08B2BB74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B2BB10u, {self});
    const u32 count = word(rt, self + 0x48u);
    u32 bucket = word(rt, self + 0x44u);
    u32 cursor = word(rt, self + 0x2Cu);
    const u32 end = bucket + (count << 3);
    u32 previous = 0u;
    u32 result = count << 3;
    put(rt, self + 0x38u, 0u);
    u32 entry = word(rt, bucket + 4u);
    for (;;) {
        if (entry != 0u) {
            if (cursor != entry) {
                const u32 payload = word(rt, entry);
                if ((payload & 1u) != 0u) {
                    put(rt, cursor, entry - cursor - 4u);
                    put(rt, cursor + 4u, 0u);
                    if (previous == 0u) put(rt, self + 0x38u, cursor);
                    else put(rt, previous + 4u, cursor);
                    previous = cursor;
                    cursor = entry;
                } else {
                    call(rt, ctx, 0x08B79BACu, {cursor, entry, payload + 4u, entry - cursor - 4u});
                    put(rt, bucket + 4u, cursor);
                }
            }
            result = word(rt, cursor) & ~3u;
            cursor = cursor + 4u + result;
        }
        bucket += 8u;
        if (bucket == end) break;
        entry = word(rt, bucket + 4u);
    }
    put(rt, self + 0x3Cu, cursor);
    ctx.gpr[2] = result;
}

// ---- 0x08B4211C ----
// a0 = object: releases the key at +0x12C (0x08B344E0), whatever lives at +0x154 (0x08B3EAE4), the flag at vtable
// slot 0xA4 (and slot 0x40 when it answers non-zero), the child at +0xB0 through its own vtable and the container at
// +0xCC, then 0x08B41AF4(self, -1), the +0x8DC member, the +0x930 member and 0x08B404C8 / 0x08B3FF98; tail calls
// 0x08B3457C with the key.

// ---- 0x08BAAAE0 ----
// (a0, a1, a2) = source begin / source end / destination: copies 0xAC-byte records (0xA4 payload bytes, 0x08CC3528 at
// +0xA4, the source's +0xA8 word at +0xA8) until the source reaches its end; a null destination only advances. The
// original's lwl/lwr half copies blocks, which is the same bytes as the word copy below. v0 = the final destination.
void func_08BAAAE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source_begin = ctx.gpr[4];
    const u32 source_end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    u32 source = source_begin;
    if (source_begin != source_end) {
        do {
            if (destination != 0u) {
                for (u32 offset = 0u; offset <= 0xA0u; offset += 4u)
                    put(rt, destination + offset, word(rt, source + offset));
                const u32 carried = word(rt, source + 0xA8u);
                put(rt, destination + 0xA4u, 0x08CC3528u);
                put(rt, destination + 0xA8u, carried);
            }
            source += 0xACu;
            destination += 0xACu;
        } while (source != source_end);
    }
    ctx.gpr[2] = destination;
}

// ---- 0x08BBF46C / 0x08BDEE7C ----
// a0 = vector (its +4 word is the end), a1 = destination begin, a2 = source begin: moves the elements of 0x14 (0x1C)
// bytes from a2 up to the vector's end into a1, leaving a default element at the destination (0x08BBF3A8 / 0x08BDDCC8)
// and shrinking the vector by the moved bytes. v0 = a1.
void move_elements(Runtime &rt, AllegrexContext &ctx, u32 element_size, s32 divisor, u32 remove_call) {
    const u32 vector = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 end = word(rt, vector + 4u);
    const s32 steps = static_cast<s32>(end - source) >> 2;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s64>(steps) * divisor));
    u32 out = destination;
    if (count > 0) {
        u32 in = source;
        s32 index = 0;
        do {
            if (element_size == 0x14u) {
                call(rt, ctx, 0x08B957D8u, {out, in});
                call(rt, ctx, 0x08BBECF0u, {out + 4u, in + 4u});
                put(rt, out + 0x10u, word(rt, in + 0x10u));
            } else {
                put(rt, out, word(rt, in));
                call(rt, ctx, 0x08BDDFDCu, {out + 4u, in + 4u});
                call(rt, ctx, 0x08BDEC3Cu, {out + 0x10u, in + 0x10u});
            }
            ++index;
            in += element_size;
            out += element_size;
        } while (index != count);
    }
    call(rt, ctx, remove_call, {out, word(rt, vector + 4u), frame.at(0u)});
    put(rt, vector + 4u, word(rt, vector + 4u) - ((source - destination) & ~3u));
    ctx.gpr[2] = destination;
}
void func_08BDEE7C(Runtime &rt, AllegrexContext &ctx) {
    move_elements(rt, ctx, 0x1Cu, -1227133513, 0x08BDDCC8u);
}

// ---- 0x08C19A58 ----
// a0 = destination smart pointer, t0 = a {base, half index} pair. A two-word result is built on the stack
// (0x08A23C8C), the virtual function at base or at word(base + index) (index = word(t0+4) >> 1, doubled word pick when
// its bit 0 is set) is called with sp+8, that result is moved into a0 and the temporary's block is released when its
// header is not the sentinel. v0 = the final release's result.

// ---- 0x08C286C4 ----
// a0 = a list, a1 = first element, a2 = last element: erases [a1, a2) from the list at a0+4 (nodes 0x18 bytes, 0x08B5F444
// relinks, 0x08B5F100 steps, 0x08A5BC54 frees), or empties the list in one step when it holds exactly that range
// (0x08C28648). v0 = the list's new count (the load at +0xC when nothing was erased).

// ---- 0x0880D478 ----
// a0 = object, a1 = argument: 0x0896B0E4(self, argument), a 0x210-byte block built from 0x089BD4DC(self)
// (0x08B62344 / 0x0880BF70), which replaces the smart pointer at self+0xE8 (releasing the old object); then the guarded
// holder 0x08D750F8 / 0x08D75100 is installed at self+0xEC. Tail calls 0x0880B5E8 with the new pointer and argument.

// ---- 0x0882F97C ----
// (a0, a1, a2, a3) = destination smart pointer, argument, kind, pointer to an object slot. With kind == 1 the object's
// vtable slot 0x3C gives a handle; a record is built from a1 (0x088297A8), its value goes through 0x088294D0 /
// 0x0885EDF8 / 0x088D7794(handle) and 0x08A97A6C stores the result into a0. v0 = the final release's result.

// ---- 0x088EB868 ----
// a0 = object, a1 = state word: the byte at +0x522 becomes (the +0x538 object's vtable slot 0x90 answer == state),
// 0x088EF438 drives the +0xAC object, and when vtable slot 0xA0 answers non-zero the +0x558 / +0x55C halves and the
// +0xA8 word are pushed through slot 0x84 / 0x58. The vtable slot 0x50 answer's +0x38 becomes the second argument of
// the tail call 0x08B09FA0(0x08B0979C(), that).

} // namespace
} // namespace new_batch_main_955
} // namespace gt::game

#define MAIN955(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_955::name, gt::ReturnKind::kind)
MAIN955(0x08B2BB74u, func_08B2BB74, Word);
MAIN955(0x08BAAAE0u, func_08BAAAE0, Word);
MAIN955(0x08BDEE7Cu, func_08BDEE7C, Word);
