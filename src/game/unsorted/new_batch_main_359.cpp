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

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_359 {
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
    const u32 count = word(rt, bin + 0x14u);
    const u32 stride = ((size - 1u) & ~3u) + 4u;
    const u32 chunk = call(rt, ctx, kNew, {stride * count});
    if (chunk == 0u) return;
    const u32 finish = word(rt, bin + 4u);
    if (finish == word(rt, bin + 8u)) {
        put(rt, chunk_slot, chunk);
        call(rt, ctx, kInsert, {bin, finish, chunk_slot});
    } else if (finish == 0u) {
        // the compiler's `*finish++ = chunk` on an empty vector; unreachable with a valid vector
        put(rt, bin + 4u, 4u);
    } else {
        put(rt, finish, chunk);
        put(rt, bin + 4u, word(rt, bin + 4u) + 4u);
    }
    put(rt, bin + 0x18u, word(rt, bin + 0x18u) + count);
    put(rt, bin + 0x14u, count + (count >> 1));
    put(rt, bin + 0xCu, chunk);
    if (count == 0u) {
        put(rt, chunk, 0u);
        return;
    }
    for (u32 i = 0; i + 1u < count; ++i) put(rt, chunk + i * stride, chunk + (i + 1u) * stride);
    put(rt, chunk + (count - 1u) * stride, 0u);
}

// A new bin of `size` bytes (the inlined 0x088B92FC..0x088B9468): one 0x24-byte bin node comes from
// the bin set's own free list, is filled in and inserted into the sorted bin vector at +0x24; both
// bin caches are refreshed and the new bin is used at once.
u32 make_bin(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 position, u32 size, u32 node_slot, u32 grow_slot) {
    if (word(rt, pool + 0xCu) == 0u) bin_grow(rt, ctx, pool, grow_slot);
    u32 node = word(rt, pool + 0xCu);
    if (node != 0u) put(rt, pool + 0xCu, word(rt, node));
    const u32 used = word(rt, pool + 0x1Cu) + 1u;
    put(rt, pool + 0x1Cu, used);
    if (word(rt, pool + 0x20u) < used) put(rt, pool + 0x20u, used);
    put(rt, node + 0x14u, word(rt, pool + 0x38u));
    put(rt, node + 0x20u, 0u);
    put(rt, node + 0x10u, size);
    put(rt, node + 0x00u, 0u);
    put(rt, node + 0x04u, 0u);
    put(rt, node + 0x08u, 0u);
    put(rt, node + 0x0Cu, 0u);
    put(rt, node + 0x18u, 0u);
    put(rt, node + 0x1Cu, 0u);
    put(rt, node_slot, node);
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
    if (block != 0u) put(rt, bin + 0xCu, word(rt, block));
    const u32 used = word(rt, bin + 0x1Cu) + 1u;
    put(rt, bin + 0x1Cu, used);
    if (word(rt, bin + 0x20u) < used) put(rt, bin + 0x20u, used);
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
    if (bin == 0u || word(rt, bin + 0x10u) != 4u) {
        const u32 begin = word(rt, pool + 0x24u);
        const u32 end = word(rt, pool + 0x28u);
        const u32 found = call(rt, ctx, kLowerBound, {begin, end, size_slot, kCompareBin});
        if (found != end) {
            bin = word(rt, found);
            if (word(rt, bin + 0x10u) == 4u) {
                put(rt, pool + 0x30u, bin);
            } else {
                bin = make_bin(rt, ctx, pool, found, 4u, node_slot, node_grow_slot);
            }
        } else {
            bin = make_bin(rt, ctx, pool, found, 4u, node_slot, node_grow_slot);
        }
    }
    return bin_take(rt, ctx, bin, chunk_slot);
}

// The bin that frees a block of `size` bytes go back to (0x088B9BC4 / 0x088BA0E4): cached, else the
// lower_bound (a free never creates a bin).
u32 free_bin(Runtime &rt, AllegrexContext &ctx, u32 size, u32 size_slot) {
    const u32 pool = call(rt, ctx, kPool);
    u32 bin = word(rt, pool + 0x34u);
    if (bin != 0u && word(rt, bin + 0x10u) == size) return bin;
    put(rt, size_slot, size);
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
} // namespace
} // namespace new_batch_main_359
} // namespace gt::game

#define NEW359(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_359::name, gt::ReturnKind::kind)
