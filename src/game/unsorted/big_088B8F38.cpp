// New batch 359 (main session): 0x088B8F38, the trail/segment update of a race object.
//
// 1269 instructions: the game's own code with a libstdc++-style pool allocator and 0x14-byte
// reference-counted records inlined into it (five releases, two allocations, each release also frees
// through the pool). The helpers below reproduce those two inlined shapes; the body follows
// `tools/disasm` statement by statement. Everything stays a raw guest offset: the pool set at
// 0x08D75F9C (reached through 0x08BB1F48) and the record layouts are not named yet.
//
// What the asm shows: a0 is the object (+0x188 the count of 0x48-byte records at +0xA4, +0x40..0x80 a
// 3x4 matrix, +0x80..0xA0 its position, +0x190/+0x194 the last point of the trail and +0x198 its
// length). a1 is the other object: its word at +0 gates the whole body (bit 0) and its 3x4 matrix at
// +0x14/+0x28 is projected through a0's. A `bin` is one of the allocator's per-size pools:
// +0x04/+0x08 chunk vector, +0x0C free list, +0x10 element size, +0x14 growth count, +0x18 carved
// elements, +0x1C allocated, +0x20 peak; +0x24..+0x30 its sorted vector of bins, +0x34/+0x30 the
// cached free/alloc bin, +0x38 the growth count given to a new bin.
//
// Draft, not verified by the differential gate: the allocator and the record release are
// reconstructed from their inlined copies here (they are what 0x08BB1FF0 and the pool allocator do),
// and the state machine at 0x088B9B38 is transcribed literally.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088B8F38 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s16 = std::int16_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee whose result is in $f0 (0x088B6B48); v0 is still kept as it came back.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    return result.f0;
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// (The recompiled original adds with the plain host `+`: an inf + -inf comes out as the host's NaN 0xFFC00000, so no psp_add here;
// the multiplies keep psp_mul, which the recompiled mul.s mirrors.)
inline float psp_add(float a, float b) { return a + b; }

constexpr u32 kPool = 0x08BB1F48u;   // the allocator's bin set
constexpr u32 kNew = 0x08BB6964u;    // ::operator new, used for a bin's chunk
constexpr u32 kInsert = 0x08BB3B64u; // vector<void*>::insert at the end (a chunk pointer)
constexpr u32 kBinInsert = 0x08BB3AE4u; // insert a bin into the sorted bin vector
constexpr u32 kLowerBound = 0x08BB1D0Cu; // lower_bound over the bin vector
constexpr u32 kCompareBin = 0x08BB1B40u; // bin->size < size
constexpr u32 kReleaseChain = 0x08BB1FF0u; // release a record chain (the out-of-line copy of the code here)

// Grow `bin` by its own growth count (the inlined allocator growth, 0x088B9304/0x088B921C/
// 0x088B9478): allocate a chunk, push it into the chunk vector, carve it into the free list.
void bin_grow(Runtime &rt, AllegrexContext &ctx, u32 bin, u32 chunk_slot) {
    const u32 size = word(rt, bin + 0x10u);
    const u32 count0 = word(rt, bin + 0x14u);
    const u32 stride = ((size - 1u) & ~3u) + 4u;
    const u32 bytes = stride * count0;  // mult s1,v1 / mflo fp
    const u32 chunk = call(rt, ctx, kNew, {bytes});
    put(rt, chunk_slot, chunk);  // sw v0,N(sp) in the delay slot of the null test
    if (chunk == 0u) return;
    u32 finish = word(rt, bin + 4u);
    if (finish == word(rt, bin + 8u)) {
        call(rt, ctx, kInsert, {bin, finish, chunk_slot});
    } else {
        if (finish != 0u) {
            put(rt, finish, chunk);
            finish = word(rt, bin + 4u);
        }
        put(rt, bin + 4u, finish + 4u);
    }
    const u32 count = word(rt, bin + 0x14u);  // read again after the insert
    put(rt, bin + 0x18u, word(rt, bin + 0x18u) + count);
    put(rt, bin + 0xCu, word(rt, chunk_slot));
    put(rt, bin + 0x14u, count + (count >> 1));
    // carve the chunk: the last element is zeroed, each earlier one points at the next
    const u32 quotient = stride == 0u ? 0xFFFFFFFFu : (bytes - stride) / stride;  // divu by zero leaves lo = 0xFFFFFFFF (the Allegrex semantics)
    const u32 last = word(rt, chunk_slot) + quotient * stride;
    put(rt, last, 0u);
    if (last == word(rt, chunk_slot)) return;
    u32 current = last - stride;
    put(rt, current, last);
    if (word(rt, chunk_slot) == current) return;
    for (;;) {
        const u32 next = current - stride;
        put(rt, next, current);
        if (word(rt, chunk_slot) == next) return;
        current = next;
    }
}

// A new bin of `size` bytes (the inlined 0x088B92FC..0x088B9468): one 0x24-byte bin node comes from
// the bin set's own free list, is filled in and inserted into the sorted bin vector at +0x24; both
// bin caches are refreshed and the new bin is used at once.
u32 make_bin(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 position, u32 size_slot, u32 node_slot, u32 grow_slot) {
    ctx.gpr[7] = word(rt, pool + 0xCu);  // lw a3,0xC(s0) (0x088B92F8): still in $a3 when the growth calls new
    if (ctx.gpr[7] == 0u) bin_grow(rt, ctx, pool, grow_slot);
    u32 node = word(rt, pool + 0xCu);
    ctx.gpr[7] = node;  // lw a3,0xC(s0) (0x088B93E0): $a3 keeps the node up to the insert call
    if (node != 0u) put(rt, pool + 0xCu, word(rt, node));
    const u32 used = word(rt, pool + 0x1Cu) + 1u;
    put(rt, pool + 0x1Cu, used);
    if (word(rt, pool + 0x20u) < used) put(rt, pool + 0x20u, used);
    put(rt, node_slot, node);  // sw a3,0x18(sp) (0x088B9410)
    ctx.gpr[6] = 0u;           // addu a2,zero,zero in the branch's delay slot
    if (node == 0u) return 0u;  // beqz a3 -> 0x088B9588: no bin is built, the caller carries on with the block 0
    put(rt, node + 0x14u, word(rt, pool + 0x38u));
    put(rt, node + 0x20u, 0u);
    put(rt, node + 0x10u, word(rt, size_slot));  // lw v0,0x1C(sp) again (0x088B9420)
    put(rt, node + 0x00u, 0u);
    put(rt, node + 0x04u, 0u);
    put(rt, node + 0x08u, 0u);
    put(rt, node + 0x0Cu, 0u);
    put(rt, node + 0x18u, 0u);
    put(rt, node + 0x1Cu, 0u);
    const u32 inserted = call(rt, ctx, kBinInsert, {pool + 0x24u, position, node_slot});
    const u32 bin = word(rt, inserted);
    put(rt, pool + 0x34u, word(rt, word(rt, pool + 0x24u)));
    put(rt, pool + 0x30u, bin);
    return bin;
}

// The free list of `bin`: take its head, count the allocation (the inlined tail of every allocate).
u32 bin_take(Runtime &rt, AllegrexContext &ctx, u32 bin, u32 chunk_slot) {
    if (word(rt, bin + 0xCu) == 0u) bin_grow(rt, ctx, bin, chunk_slot);
    const u32 block = word(rt, bin + 0xCu);
    ctx.gpr[7] = block;  // lw a3,0xC(bin): the head stays in $a3
    if (block != 0u) put(rt, bin + 0xCu, word(rt, block));
    const u32 used = word(rt, bin + 0x1Cu) + 1u;
    put(rt, bin + 0x1Cu, used);
    if (word(rt, bin + 0x20u) < used) put(rt, bin + 0x20u, used);
    ctx.gpr[6] = block;  // addu a2,a0,zero (0x088B9570): the block is also in $a2
    return block;
}

// A 4-byte block for a trail record (0x088B91FC..0x088B9584 / 0x088B95D4..0x088B9930): the cached
// size-4 bin, else the lower_bound over the bin vector, else a new bin. `size_slot` is the sp word
// the original passes as the search key (sp+0x1C / sp+0x14), `chunk_slot` where a new chunk's pointer
// is spilled, `node_slot` where a new bin node is spilled and `node_grow_slot` the chunk slot the
// bin set grows into.
u32 alloc_4(Runtime &rt, AllegrexContext &ctx, u32 size_slot, u32 chunk_slot, u32 node_slot, u32 node_grow_slot) {
    const u32 pool = call(rt, ctx, kPool);
    put(rt, size_slot, 4u);
    u32 bin = word(rt, pool + 0x30u);
    u32 grow_slot = chunk_slot;  // the cached-bin copy of the take spills its new chunk at chunk_slot ...
    if (bin == 0u || word(rt, bin + 0x10u) != 4u) {
        grow_slot = node_grow_slot;  // ... the copy after the lookup (0x088B946C / 0x088B984C) at node_grow_slot
        const u32 begin = word(rt, pool + 0x24u);
        const u32 end = word(rt, pool + 0x28u);
        const u32 found = call(rt, ctx, kLowerBound, {begin, end, size_slot, kCompareBin});
        if (found != word(rt, pool + 0x28u)) {  // lw v0,0x28(s0) again after the call (0x088BA0A0)
            bin = word(rt, found);
            if (word(rt, bin + 0x10u) == word(rt, size_slot)) {  // lw v0,0x1C(sp) (0x088B92E8): the key slot, read again
                put(rt, pool + 0x30u, bin);
            } else {
                bin = make_bin(rt, ctx, pool, found, size_slot, node_slot, node_grow_slot);
            }
        } else {
            bin = make_bin(rt, ctx, pool, found, size_slot, node_slot, node_grow_slot);
        }
    }
    if (bin == 0u) return 0u;  // make_bin found no node: the block is 0
    return bin_take(rt, ctx, bin, grow_slot);
}

// The bin that frees a block of `size` bytes go back to (0x088B9BC4 / 0x088BA0E4): cached, else the
// lower_bound (a free never creates a bin).
u32 free_bin(Runtime &rt, AllegrexContext &ctx, u32 size, u32 size_slot) {
    const u32 pool = call(rt, ctx, kPool);
    put(rt, size_slot, size);  // sw v1,0x1C(sp) sits before the cached-bin test (0x088B9BCC)
    u32 bin = word(rt, pool + 0x34u);
    if (bin != 0u && word(rt, bin + 0x10u) == size) return bin;
    const u32 found = call(rt, ctx, kLowerBound, {word(rt, pool + 0x24u), word(rt, pool + 0x28u), size_slot, kCompareBin});
    bin = word(rt, found);
    put(rt, pool + 0x34u, bin);
    return bin;
}

// Push `block` onto its size's free list and drop the bin's allocation count.
void free_block(Runtime &rt, AllegrexContext &ctx, u32 size, u32 block, u32 size_slot) {
    const u32 bin = free_bin(rt, ctx, size, size_slot);
    if (block == 0u) return;
    put(rt, bin + 0x1Cu, word(rt, bin + 0x1Cu) - 1u);
    put(rt, block, word(rt, bin + 0xCu));
    put(rt, bin + 0xCu, block);
}

// One reference released from a 0x14-byte record: the count at +0x10 drops; at zero the payload at
// +0xC goes back to the 4-byte pool, the payload word is cleared and 0x08BB1FF0 runs the rest of the
// chain, then the record itself returns to the 0x14-byte pool. (The inlined form appears five times.)
void release_record(Runtime &rt, AllegrexContext &ctx, u32 record, u32 size_slot) {
    if (record == 0u) return;
    const u32 remaining = word(rt, record + 0x10u) - 1u;
    put(rt, record + 0x10u, remaining);
    if (remaining != 0u) return;
    const u32 payload = word(rt, record + 0xCu);
    free_block(rt, ctx, 4u, payload, size_slot);
    put(rt, record + 0xCu, 0u);
    call(rt, ctx, kReleaseChain, {record});
    free_block(rt, ctx, 0x14u, record, size_slot);
}

// 0x088B8F38 (a0 = object, a1 = other object): update the object's trail from `other`'s matrix.
void func_088B8F38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x260u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];

    // 0x088B8F88: reset the trail state; the count at +0x188 and `other`'s low flag gate the body.
    put(rt, self + 0x18Cu, 0u);
    put(rt, self + 0x194u, 0u);
    const u32 record_count = word(rt, self + 0x188u);
    put(rt, self + 0x190u, 0u);
    put(rt, self + 0x198u, 0u);
    if (record_count == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if ((word(rt, other) & 1u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }

    // 0x088B8FB0: `other`'s point at +0x14 and +0x28 through `self`'s 3x4 matrix at +0x40.
    // The matrix's columns are 0x10 bytes apart and only their first two floats are read.
    const float b28x = float_at(rt, other + 0x28u);
    const float b28y = float_at(rt, other + 0x2Cu);
    const float b28z = float_at(rt, other + 0x30u);
    const float b14x = float_at(rt, other + 0x14u);
    const float b14y = float_at(rt, other + 0x18u);
    const float b14z = float_at(rt, other + 0x1Cu);
    const float c0x = float_at(rt, self + 0x40u);
    const float c0y = float_at(rt, self + 0x48u);
    const float c1x = float_at(rt, self + 0x50u);
    const float c1y = float_at(rt, self + 0x58u);
    const float c2x = float_at(rt, self + 0x60u);
    const float c2y = float_at(rt, self + 0x68u);
    const float tx = float_at(rt, self + 0x70u);
    const float ty = float_at(rt, self + 0x78u);
    const float f24 = psp_add(psp_add(psp_add(psp_mul(b28x, c0x), psp_mul(b28y, c1x)), psp_mul(b28z, c2x)), tx);
    const float f25 = psp_add(psp_add(psp_add(psp_mul(b28x, c0y), psp_mul(b28y, c1y)), psp_mul(b28z, c2y)), ty);
    const float f20 = psp_add(psp_add(psp_add(psp_mul(b14x, c0x), psp_mul(b14y, c1x)), psp_mul(b14z, c2x)), tx);
    const float f21 = psp_add(psp_add(psp_add(psp_mul(b14x, c0y), psp_mul(b14y, c1y)), psp_mul(b14z, c2y)), ty);
    put_float(rt, frame.at(0x20u), f24);
    put_float(rt, frame.at(0x24u), f25);
    put(rt, frame.at(0x200u), self + 0x88u);
    // 0x088B9068: the segment the point falls in, then the snap onto it; self+0x88/+0x8C.
    u32 segment = call(rt, ctx, 0x088B6AC8u, {self, frame.at(0x20u)});
    segment = call(rt, ctx, 0x088B6F80u, {self, segment, frame.at(0x20u)});
    put_float(rt, self + 0x88u, float_at(rt, frame.at(0x20u)));
    put_float(rt, word(rt, frame.at(0x200u)) + 4u, float_at(rt, frame.at(0x24u)));
    put_float(rt, frame.at(0x28u), f20);
    put_float(rt, frame.at(0x2Cu), f21);
    // 0x088B90A0: the same for the second point, with the direction of self+0x80/+0x84.
    const u32 segment2 = call(rt, ctx, 0x088B6AC8u, {self, frame.at(0x28u)});
    const float low = float_at(rt, self + 0x80u);
    const float high = float_at(rt, self + 0x84u);
    const u32 direction = (low < high) ? 0xFFFFFFFFu : 1u;
    call(rt, ctx, 0x088B70DCu, {self, segment2, direction, frame.at(0x28u)});
    put(rt, frame.at(0x204u), self + 0x90u);
    put_float(rt, self + 0x90u, float_at(rt, frame.at(0x28u)));
    put_float(rt, word(rt, frame.at(0x204u)) + 4u, float_at(rt, frame.at(0x2Cu)));

    // 0x088B90FC: `other`'s three floats at +0x40 through the same matrix, as a 3x3 block at sp+0x30.
    const float d0 = float_at(rt, other + 0x40u);
    const float d1 = float_at(rt, other + 0x44u);
    const float d2 = float_at(rt, other + 0x48u);
    // the matrix words are read again here, after the calls above (0x088B9108..0x088B913C)
    const float m0 = psp_add(psp_add(psp_mul(d0, float_at(rt, self + 0x40u)), psp_mul(d1, float_at(rt, self + 0x50u))),
                              psp_mul(d2, float_at(rt, self + 0x60u)));
    const float m1 = psp_add(psp_add(psp_mul(d0, float_at(rt, self + 0x44u)), psp_mul(d1, float_at(rt, self + 0x54u))),
                              psp_mul(d2, float_at(rt, self + 0x64u)));
    const float m2 = psp_add(psp_add(psp_mul(d0, float_at(rt, self + 0x48u)), psp_mul(d1, float_at(rt, self + 0x58u))),
                              psp_mul(d2, float_at(rt, self + 0x68u)));
    // The 0x2C-byte block at sp+0x40: +8/+0xC point at the block itself, everything else starts at 0.
    put(rt, frame.at(0x4Cu), frame.at(0x40u));
    put(rt, frame.at(0x50u), 0u);
    put_float(rt, frame.at(0x30u), m0);
    put_float(rt, frame.at(0x34u), m1);
    put_float(rt, frame.at(0x38u), m2);
    put(rt, frame.at(0x40u), 0u);
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x48u), frame.at(0x40u));
    put(rt, frame.at(0x54u), 0u);
    put(rt, frame.at(0x58u), 0u);
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x60u), 0u);
    put(rt, frame.at(0x64u), 0u);
    put(rt, frame.at(0x68u), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    // 0x088B91AC: three 0x48-byte records are cleared (word 0); the delay loop the compiler emitted
    // there is a register-only spin and leaves nothing behind.
    for (u32 i = 0; i < 3u; ++i) put(rt, frame.at(0x154u) + i * 0x48u, 0u);
    put(rt, frame.at(0x1F8u), 0u);  // the jal's delay slot: stored before the callee runs
    call(rt, ctx, 0x088B5D24u, {frame.at(0x70u), frame.at(0x22Cu)});  // a1 = sp+0x22C, left by the loop above (0x088B90F0)
    // 0x088B91D4: the angle of the block at sp+0x30, sign-extended; then the container at sp+0x3C.
    u32 angle = call(rt, ctx, 0x088B5DE0u, {frame.at(0x30u)});
    const u32 sangle = static_cast<u32>(static_cast<s16>(angle));
    call(rt, ctx, 0x08BB2FB4u, {frame.at(0x3Cu)});

    // 0x088B91F8: the first trail record (payload [-1, 0, angle]).
    const u32 first = alloc_4(rt, ctx, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x18u), frame.at(0x14u));
    put16(rt, first + 2u, sangle);
    put8(rt, first, 0xFFFFFFFFu);
    put8(rt, first + 1u, 0u);
    call(rt, ctx, 0x08BB515Cu, {frame.at(0xCu), first});
    call(rt, ctx, 0x08BB2660u, {frame.at(0x60u), frame.at(0xCu)});
    call(rt, ctx, 0x08BB1FF0u, {frame.at(0xCu)});
    // 0x088B95C8: the second one (payload [-1, 1, 0]).
    const u32 second = alloc_4(rt, ctx, frame.at(0x14u), frame.at(0x18u), frame.at(0x18u), frame.at(0x1Cu));
    put8(rt, second, 0xFFFFFFFFu);
    put8(rt, second + 1u, 1u);
    put16(rt, second + 2u, 0u);
    call(rt, ctx, 0x08BB515Cu, {frame.at(8u), second});
    call(rt, ctx, 0x08BB2660u, {frame.at(0x64u), frame.at(8u)});
    call(rt, ctx, 0x08BB1FF0u, {frame.at(8u)});

    // 0x088B99A4: copy self's two 0x40-byte halves into sp+0x70 / sp+0xB0 and its position into
    // sp+0xF0; the state machine starts at 1.
    put(rt, frame.at(0x6Cu), 1u);
    for (u32 i = 0; i < 0x40u; i += 4u) put(rt, frame.at(0x70u + i), word(rt, self + i));
    for (u32 i = 0; i < 0x40u; i += 4u) put(rt, frame.at(0xB0u + i), word(rt, self + 0x40u + i));
    put_float(rt, frame.at(0xF0u), float_at(rt, self + 0x80u));
    put_float(rt, frame.at(0xF4u), float_at(rt, self + 0x84u));
    put_float(rt, frame.at(0xF8u), float_at(rt, self + 0x88u));
    put_float(rt, frame.at(0xFCu), float_at(rt, self + 0x8Cu));
    put_float(rt, frame.at(0x100u), float_at(rt, self + 0x90u));
    put_float(rt, frame.at(0x104u), float_at(rt, self + 0x94u));
    put_float(rt, frame.at(0x108u), float_at(rt, self + 0x98u));
    put_float(rt, frame.at(0x10Cu), float_at(rt, self + 0x9Cu));
    put_float(rt, frame.at(0x110u), float_at(rt, self + 0xA0u));
    for (u32 i = 0; i < 3u; ++i) {
        const u32 source = self + 0xA4u + i * 0x48u;
        const u32 destination = frame.at(0x114u) + i * 0x48u;
        for (u32 j = 0; j < 0x40u; j += 4u) put(rt, destination + j, word(rt, source + j));
        put(rt, destination + 0x40u, word(rt, source + 0x40u));
        put_float(rt, destination + 0x44u, float_at(rt, source + 0x44u));
    }
    // 0x088B9AD4: self+0x17C..+0x188 as four words at sp+0x1EC, then the distance of the two records.
    for (u32 i = 0; i < 3u; ++i) put(rt, frame.at(0x1ECu + i * 4u), word(rt, self + 0x17Cu + i * 4u));
    put(rt, frame.at(0x1F8u), word(rt, self + 0x188u));
    const u32 first_record = word(rt, frame.at(0x60u));
    const u32 second_record = word(rt, frame.at(0x64u));
    put_float(rt, first_record + 8u,
              call_float(rt, ctx, 0x088B6B48u,
                         {word(rt, first_record + 0xCu), word(rt, second_record + 0xCu), self}));
    call(rt, ctx, 0x08BB2660u, {frame.at(0x68u), frame.at(0x60u)});
    call(rt, ctx, 0x08BB4368u, {frame.at(0x3Cu), frame.at(0x60u)});

    // 0x088B9B38: the state machine (1 = extend the trail, 2 = walk it, 3 = done).
    for (;;) {
        u32 state = word(rt, frame.at(0x6Cu));
        if (state == 1u) {
            if (word(rt, frame.at(0x50u)) == 0u) {
                put(rt, frame.at(0x6Cu), 3u);
                state = 3u;
            } else {
                const u32 tail = word(rt, word(rt, frame.at(0x48u)) + 0x10u);  // lw s1,0x10(v0), v0 = lw 0x48(sp)
                put(rt, tail + 0x10u, word(rt, tail + 0x10u) + 1u);
                const u32 latest = word(rt, frame.at(0x64u));
                // 0x088B9B80: the two payload halves decide between appending and replacing.
                if (call(rt, ctx, 0x088B5D80u, {word(rt, tail + 0xCu), word(rt, latest + 0xCu)}) != 0u) {
                    put(rt, frame.at(4u), tail);
                    put(rt, tail + 0x10u, word(rt, tail + 0x10u) + 1u);
                    call(rt, ctx, 0x08BB6D50u, {frame.at(0x3Cu), frame.at(4u)});
                    release_record(rt, ctx, word(rt, frame.at(4u)), frame.at(0x1Cu));
                } else {
                    call(rt, ctx, 0x08BB2660u, {latest, tail});  // a0 = s0 (the record pointer, from the beqz delay slot), a1 = s1: links latest -> tail's ref
                    call(rt, ctx, 0x08BB2660u, {frame.at(0x68u), frame.at(0x64u)});
                    put(rt, frame.at(0x6Cu), 2u);
                }
                release_record(rt, ctx, tail, frame.at(0x1Cu));
                state = word(rt, frame.at(0x6Cu));
                if (state == 1u) continue;
            }
        }
        put(rt, self + 0x18Cu, state);  // sw v1,0x18C(s2) in the delay slot of the bne at 0x088B9D30: stored for every state
        if (state != 2u) break;
        // 0x088B9D38: walk the record chain from sp+0x64, moving self's last point to the newest one
        // and pulling it 0.4 back when the trail turned the wrong way.
        {
            const u32 head = word(rt, frame.at(0x64u));
            put(rt, frame.at(0x28u), head);  // sw s0,0x28(sp) sits in the delay slot of the beqz: stored even when 0
            if (head != 0u) put(rt, head + 0x10u, word(rt, head + 0x10u) + 1u);
        }
        float previous_x = 0.0f;
        float previous_y = 0.0f;
        put(rt, self + 0x198u, 0u);
        u32 node = word(rt, frame.at(0x28u));
        while (node != 0u) {
            const u32 payload = word(rt, node + 0xCu);
            put8(rt, frame.at(0x10u), rt.memory().load8(payload));
            put8(rt, frame.at(0x11u), rt.memory().load8(payload + 1u));
            put16(rt, frame.at(0x12u), rt.memory().load16(payload + 2u));
            const u32 point = call(rt, ctx, 0x088B6698u, {self, frame.at(0x10u)});
            const float x = float_at(rt, point);
            const float y = float_at(rt, point + 4u);
            call(rt, ctx, 0x08BB2660u, {frame.at(0x28u), node});
            node = word(rt, frame.at(0x28u));
            if (node == 0u) break;
            previous_y = float_at(rt, self + 0x194u);
            previous_x = float_at(rt, self + 0x190u);
            put_float(rt, self + 0x190u, x);
            put_float(rt, self + 0x194u, y);
            put(rt, self + 0x198u, word(rt, self + 0x198u) + 1u);
        }
        if (word(rt, self + 0x198u) >= 2u) {
            const float last_x = float_at(rt, self + 0x190u);
            const float last_y = float_at(rt, self + 0x194u);
            const float turn = psp_mul(last_y - previous_y, f24 - previous_x) -
                               psp_mul(last_x - previous_x, f25 - previous_y);
            put_float(rt, self + 0x190u, ((0.0f < turn) ? 0.4f : -0.4f) + last_x);
        }
        call(rt, ctx, 0x08BB1FF0u, {frame.at(0x28u)});
        break;
    }

    // 0x088B9E34: tear the container and the three record slots down.
    call(rt, ctx, 0x08BB2FB4u, {frame.at(0x3Cu)});
    release_record(rt, ctx, word(rt, frame.at(0x68u)), frame.at(0x1Cu));
    release_record(rt, ctx, word(rt, frame.at(0x64u)), frame.at(0x1Cu));
    release_record(rt, ctx, word(rt, frame.at(0x60u)), frame.at(0x1Cu));
    call(rt, ctx, 0x08BB2340u, {word(rt, frame.at(0x54u)), word(rt, frame.at(0x58u)), frame.at(0u)});
    if (word(rt, frame.at(0x54u)) != 0u) call(rt, ctx, 0x08BB6BFCu, {word(rt, frame.at(0x54u)), word(rt, frame.at(0x44u))});  // a1 = lw 0x44(sp) in the beqz delay slot
    ctx.gpr[2] = call(rt, ctx, 0x08BB2CFCu, {frame.at(0x3Cu), word(rt, frame.at(0x44u))});
}
} // namespace
} // namespace big_088B8F38
} // namespace gt::game

#define NEW359(address, name, kind) GT_DECOMP(address, gt::game::big_088B8F38::name, gt::ReturnKind::kind)
NEW359(0x088B8F38u, func_088B8F38, Word);
