// New batch main 131: large functions (339-362 instructions) emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools.disasm` as structured C; a DRAFT, not yet verified by the differential gate.
// Conventions: a guest call leaves v0 = its result (`call`); the compiler's shared-count release (atomic decrement of the use count
// at +4, `dispose` = vtable +8, atomic decrement of the weak count at +8, `destroy` = vtable +0xC) is `release`, which leaves v0 as
// the original does (1 after an atomic update that did not reach zero, else the last virtual call's result). The callee-saved
// registers are never touched: their values live in C++ locals. Stack temporaries that no callee reads stay in C++ locals; the
// ones whose address is passed to a callee live in the guest frame at the asm's offsets.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_131 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The compiler's virtual call: v0 = the vtable word, callee = vtable[offset].
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call(rt, ctx, function, arguments);
}
// ll/sc loop: increment the word at `address`; v0 = 1 (the sc result), v1 = address.
void atomic_inc(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = address;
}
// ll/sc loop: decrement the word at `address`; returns the old value (a0); v0 = 1, v1 = address.
u32 atomic_dec(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    return old;
}
// Drop one reference of a counted object (null: nothing happens, v0 untouched).
void release(Runtime &rt, AllegrexContext &ctx, u32 counted) {
    if (counted == 0u) return;
    if (atomic_dec(rt, ctx, counted + 4u) != 1u) return;
    vcall(rt, ctx, counted, 8u, {counted});
    if (atomic_dec(rt, ctx, counted + 8u) != 1u) return;
    vcall(rt, ctx, counted, 0xCu, {counted});
}

// Copies `count` words guest to guest, one lwc1/swc1 (bit-exact) at a time.
void copy_words(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 i = 0; i < count; ++i) put(rt, destination + 4u * i, word(rt, source + 4u * i));
}

// A 0x4C-byte record (words at +0..+0x38 but +0x10, whose two bytes are separate, then a vector {begin, end, capacity} at +0x3C and a
// word at +0x48) whose vector is a fresh allocation holding a copy of the source's range.
struct Record {
    u32 w[15]{};
    u8 b10{}, b11{};
    u32 begin{}, end{}, capacity{}, tail{};
};
void load_record(Runtime &rt, Record &r, u32 at) {
    for (u32 i = 0; i < 15u; ++i)
        if (i != 4u) r.w[i] = word(rt, at + 4u * i);
    r.b10 = rt.memory().load8(at + 0x10u);
    r.b11 = rt.memory().load8(at + 0x11u);
}
void store_record(Runtime &rt, const Record &r, u32 at) {
    for (u32 i = 0; i < 15u; ++i)
        if (i != 4u) put(rt, at + 4u * i, r.w[i]);
    rt.memory().store8(at + 0x10u, r.b10);
    rt.memory().store8(at + 0x11u, r.b11);
}
// The vector clone: 0x08A5BC20(size, 4) allocates the 16-aligned size of [begin, end), 0x08C15F9C(begin, end, block, tag) copies it.
void clone_vector(Runtime &rt, AllegrexContext &ctx, u32 begin, u32 end, u32 tag, u32 &out_begin, u32 &out_end, u32 &out_capacity) {
    const u32 size = (end - begin) & ~0xFu;
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    out_begin = block;
    out_capacity = block + size;
    out_end = block;
    out_end = call(rt, ctx, 0x08C15F9Cu, {begin, end, block, tag});
}
// Frees a vector clone: 0x08BF5B28(begin, end, tag) destroys the elements, 0x08A5BC54(begin, size, 4) frees the block when it exists.
void destroy_vector(Runtime &rt, AllegrexContext &ctx, u32 begin, u32 end, u32 capacity, u32 tag) {
    call(rt, ctx, 0x08BF5B28u, {begin, end, tag});
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, (capacity - begin) & ~0xFu, 4u});
}

// ---- 0x088C41AC: swept overlap of two oriented boxes, projected on x and z ------------------------------------------------------
// The extents of a box from the 3x3 part of its matrix (rows read at +0xC/+0x14/+0x18/+0x20/+0x24/+0x2C/+0x30/+0x38 of `base`): the
// four-term min/max trees of the asm, each `(a < b) ? ... : ...` as the asm's compare-and-move pair (a NaN takes the else side).
struct BoxExtents {
    float hi_x, lo_x, hi_z, lo_z;
};

// ---- 0x0894C460: builds the output record (+0xCC.. timings, +0xC / +0x6C float tables, +0xD0, +0xDC, +0xE0) from the input ---------
float cvt(s32 value) { return static_cast<float>(value); }
float fconst(u32 bits) { return std::bit_cast<float>(bits); }
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// ---- 0x08BC7948: find-or-create an object in a registry by name, returning a shared pointer pair ---------------------------------
// 0x08BC7948 (a0 = result pair {pointer, count}, a1 = the registry handle {registry, count}, a2 = the key (a pointer to a COW string
// pointer), t0 = an argument for the allocator): looks the key up in the registry's list at +0x98 (nodes: next at +0, value string at
// +8, compared by length at -0xC and by 0x08B36170), and when a node matches allocates a 0x124-byte object (0x08B2CB18 under the
// registry's lock at +0x6C), clears it, wraps it in a 0x18-byte counted block and stores {pointer, block} into the node (+0xC, +0x10)
// and the result. Not found, or no memory: the result pair is {0, 0}. The handle is released by 0x08BBCFA0 on every path but the
// empty handle's. v0 = the result.

// ---- 0x088D9588: wait for a deadline, then reset the object's shared members -------------------------------------------------------
// Points a counted member slot at `count`, taking a reference on the new block and releasing the old one (nothing when they are the same).
void assign_count(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 count) {
    if (count == word(rt, slot)) return;
    if (count != 0u) atomic_inc(rt, ctx, count + 4u);
    release(rt, ctx, word(rt, slot));
    put(rt, slot, count);
}

// ---- 0x08B7E8D8: the TZ environment string parser ---------------------------------------------------------------------------------
u32 signed_char_at(Runtime &rt, u32 address) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address)))); }

// 0x08B7E8D8 (a0 = the allocator tag for the cached copy): reads the TZ-like string from 0x08B807B8(a0, 0x08CB6008) under the lock
// 0x08B7E8C8/0x08B7E8D0, caches a copy at 0x08D72E2C when it changed, and parses "NAME[+-]hh[:mm[:ss]]NAME2[+-]hh...,rule,rule": the
// names go to 0x08D72E3C / 0x08D72E30 (pointers at 0x08CE1238 / 0x08CE123C), the offsets to 0x08CE11FC + 0x18 / + 0x34 (seconds; the
// second defaults to the first minus 3600), and two rules (Mm.w.d, Jn or n, each with an optional /time, default 02:00:00) to the 0x1C-byte
// records from 0x08CE11FC (kind byte +0, fields +4/+8/+0xC, seconds +0x10). Without a string the names are 0x08CB600C and the cached
// values 0x08D72E24 / 0x08D72E28 are zero. v0 = the unlock's result.

// ---- 0x08AA4C64: path normaliser (drive letter, "." and ".." removal, duplicate slashes) --------------------------------------------
// The asm's `subu; sra 2` over two pointers.
u32 words_between(u32 end, u32 begin) { return static_cast<u32>(static_cast<s32>(end - begin) >> 2); }

} // namespace
} // namespace new_batch_main_131
} // namespace gt::game

#define NEW131(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_131::name, gt::ReturnKind::kind)
