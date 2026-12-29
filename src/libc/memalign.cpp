// memalign from the C library statically linked into GT's executable: the allocator core malloc
// calls (src/libc/malloc.cpp).
//
// Runtime 0x08B35840 (ELF vaddr 0x331840). Name evidence: malloc(size) is memalign(4, size); the
// function rounds the alignment up to a power of two (at least 4) and returns an address aligned to
// it, or NULL; ~1.2 million calls on the way to a race. Heap layout: src/libc/page_heap.hpp.
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// memalign from the C library statically linked into GT's executable: the allocator core malloc
// calls (src/libc/malloc.cpp).
//
// Runtime 0x08B35840 (ELF vaddr 0x331840). Name evidence: malloc(size) is memalign(4, size); the
// function rounds the alignment up to a power of two (at least 4) and returns an address aligned to
// it, or NULL; ~1.2 million calls on the way to a race. Heap layout: src/libc/page_heap.hpp.

constexpr u32 kBlockHeadAddr = 0x08C7A950u;  // sceKernelGetBlockHeadAddr(id, void **out) (import stub)
constexpr u32 kDescriptorBlockName = text_08CB5518;  // "PDI:MBLOCK"
constexpr u32 kPageBlockName = text_08CB5524;        // "PDI:ABLOCK"
constexpr u32 kHighBlockLimit = data_08CE0DA4;       // pages up to this size come from the top of memory

constexpr u32 kLockObject = &g_08D69278;  // the heap's mutex object
constexpr u32 kHeap = data_08D692A0;        // the heap state
constexpr u32 kSlotSizes = data_08C93B4C;   // u16[43]: slot size of each small size class
constexpr u32 kSmallClasses = 43u;

constexpr u32 kDescriptorBlocks = 0x00u;      // descriptor blocks with spare descriptors
constexpr u32 kFullDescriptorBlocks = 0x04u;  // descriptor blocks with none left
constexpr u32 kPagesWithFree = 0x08u;         // [class]: pages with free slots, by descending address
constexpr u32 kFullPages = 0xB8u;             // [class]: pages with no free slot
constexpr u32 kPageCount = 0x170u;            // [class]: pages created (sizes the next page)

constexpr u32 kPagePrev = 0x04u;
constexpr u32 kPageNext = 0x08u;
constexpr u32 kPageBlock = 0x0Cu;      // its kernel block id
constexpr u32 kPageFreeList = 0x10u;
constexpr u32 kPageClass = 0x14u;      // u16
constexpr u32 kPageSlotBytes = 0x16u;  // u16: the page's byte size (small classes; 0 otherwise)
constexpr u32 kPageSlots = 0x18u;      // u16: slots in the page
constexpr u32 kPageFreeCount = 0x1Au;  // u16

constexpr u32 kBlockPrev = 0x00u;
constexpr u32 kBlockNext = 0x04u;
constexpr u32 kBlockSpare = 0x08u;
constexpr u32 kBlockId = 0x0Cu;
constexpr u32 kBlockSpareCount = 0x10u;
constexpr u32 kBlockDescriptors = 0x14u;
constexpr u32 kDescriptorsPerBlock = 0x91u;
constexpr u32 kDescriptorBytes = 0x1Cu;

u32 align_up(u32 value, u32 mask) { return (value + mask) & ~mask; }

} // namespace

// Allocates a block aligned to `align` with room for `size` bytes in the page heap; returns its
// address or 0.
GT_FUNCTION(0x08B35840u, gt_libc_memalign, Word, (Game &game, u32 align, u32 size)) {
    auto &memory = game.rt.memory();
    GT_FRAME(0x70u);
    (void)gt_libc_page_heap_heap_lock(game, kLockObject);
    const u32 page_base_out = frame.at(0x0u);
    GT_LOCAL(Object_08B34FD4, table_out, 4u);  // also the descriptor block's address, first
    GT_LOCAL(Object_08B356C8_3, range, 8u);      // {page, first slot, end}

    // The request: alignment a power of two of at least 4 (16 for sizes that are multiples of 16);
    // a size below the alignment becomes the alignment, a larger one is rounded to min(alignment, 16).
    u32 rounded = size + 15u;
    if (size == 0u) {
        size = 1u;
        rounded = 16u;
    }
    u32 mask = align - 1u;
    if (align < 4u) {
        align = 4u;
        mask = 3u;
    }
    if ((align & mask) != 0u) {  // the next power of two (sllv: the shift is taken mod 32)
        const u32 shift = 32u - static_cast<u32>(std::countl_zero(mask));
        align = 1u << (shift & 31u);
    }
    if (size == (rounded & ~0xFu) && align < 16u) align = 16u;
    if (size < align) size = align;
    else if (align < size) size = align_up(size, align < 16u ? align - 1u : 15u);

    // Room to align inside the slot when the slot's own alignment isn't enough.
    u32 cls = gt_libc_page_heap_size_class(game, size);
    u32 extra = 0u;
    if (static_cast<s32>(cls) >= static_cast<s32>(kSmallClasses)) {
        if (align > 0x100u) extra = align - 0x100u;
    } else if (align > 0x100u) {
        extra = align - 0x100u;
    } else {
        const u32 slot_size = memory.load16(kSlotSizes + cls * 2u);
        if (slot_size != align_up(slot_size, align - 1u) && slot_size + 4u < size + align) extra = align - 4u;
    }
    if (extra != 0u) {
        size += extra;
        cls = gt_libc_page_heap_size_class(game, size);
    }
    const bool small = static_cast<s32>(cls) < static_cast<s32>(kSmallClasses);
    const u32 pages_with_free = kHeap + kPagesWithFree + cls * 4u;

    u32 result = 0u;
    Ptr<Object_08B34E44_2> page = memory.load32(pages_with_free);
    bool fresh = false;
    bool failed = false;
    if (page == 0u) {
        // No page with a free slot: make one, and first a descriptor block if none has spares.
        u32 descriptors = memory.load32(kHeap + kDescriptorBlocks);
        if (descriptors == 0u) {
            memory.store32(address_of(table_out), 0u);
            const auto id = static_cast<s32>(gt_libc_page_heap_alloc_block(game, kDescriptorBlockName, 1u, 0x1000u, 0u));
            if (id <= 0) {
                failed = true;
            } else {
                (void)call_address(game, kBlockHeadAddr, {static_cast<u32>(id), address_of(table_out)});
                const Ptr<u8> block = memory.load32(address_of(table_out));
                (void)gt_libc_memset(game, block, 0u, 0xFF0u);
                {
                    const u32 spare_head = memory.load32(address_of(table_out));
                    memory.store32(spare_head + kBlockSpare, spare_head + kBlockDescriptors);
                }
                {
                    const u32 identified = memory.load32(address_of(table_out));
                    memory.store32(identified + kBlockId, static_cast<u32>(id));
                }
                {
                    const u32 counted = memory.load32(address_of(table_out));
                    memory.store32(counted + kBlockSpareCount, kDescriptorsPerBlock);
                }
                for (u32 i = 0u; i < kDescriptorsPerBlock; ++i) {  // owner, prev, next
                    const u32 owner = memory.load32(address_of(table_out));
                    memory.store32(owner + kBlockDescriptors + i * kDescriptorBytes, owner);
                    const u32 previous = memory.load32(address_of(table_out));
                    const u32 descriptor_prev = previous + kBlockDescriptors + i * kDescriptorBytes;
                    memory.store32(descriptor_prev + kPagePrev, descriptor_prev - kDescriptorBytes);
                    const u32 following = memory.load32(address_of(table_out));
                    const u32 descriptor_next = following + kBlockDescriptors + i * kDescriptorBytes;
                    memory.store32(descriptor_next + kPageNext, descriptor_next + kDescriptorBytes);
                }
                {
                    const u32 first = memory.load32(address_of(table_out));
                    memory.store32(first + kBlockDescriptors + kPagePrev, 0u);
                }
                {
                    const u32 last = memory.load32(address_of(table_out));
                    const u32 last_descriptor = last + kBlockDescriptors + (kDescriptorsPerBlock - 1u) * kDescriptorBytes;
                    memory.store32(last_descriptor + kPageNext, 0u);
                }
                const u32 stored = memory.load32(address_of(table_out));
                memory.store32(kHeap + kDescriptorBlocks, stored);
                descriptors = stored;
                if (stored == 0u) failed = true;
            }
        }
        if (!failed) {
            memory.store32(page_base_out, 0u);
            // Page size: small classes get (pages so far + 2) KiB, at most 32 KiB, at least two slots
            // (else one slot of the request's size); a large request gets its own page.
            u32 slot_bytes = size;
            u32 page_bytes = size;
            if (small) {
                const u32 created = memory.load32(kHeap + kPageCount + cls * 4u) + 2u;
                page_bytes = created < 0x21u ? created << 10 : 0x8000u;
                slot_bytes = memory.load16(kSlotSizes + cls * 2u);
                if (page_bytes < slot_bytes * 2u) slot_bytes = size;
                if (page_bytes < slot_bytes) page_bytes = slot_bytes;
            }
            const u32 slots = slot_bytes == 0u ? 0xFFFFFFFFu : page_bytes / slot_bytes;
            memory.store32(frame.at(0x20u), slots);
            const u32 slots_for_block = memory.load32(frame.at(0x20u));
            memory.store32(frame.at(0x30u), descriptors);
            const u32 block_bytes = align_up(slot_bytes * slots_for_block, 0xFFu);
            const u32 high = block_bytes <= memory.load32(kHighBlockLimit) ? 1u : 0u;
            const auto id = static_cast<s32>(gt_libc_page_heap_alloc_block(game, kPageBlockName, high, block_bytes, 0u));
            if (id <= 0) {
                failed = true;
            } else {
                (void)call_address(game, kBlockHeadAddr, {static_cast<u32>(id), page_base_out});
                const u32 slots_after = memory.load32(frame.at(0x20u));
                const u32 base = memory.load32(page_base_out);
                const s32 link_count = static_cast<s32>(slots_after - 1u);
                descriptors = memory.load32(frame.at(0x30u));
                // Chain the slots into the free list.
                u32 slot = base;
                for (s32 i = 0; i < link_count; ++i) {
                    memory.store32(slot, slot + slot_bytes);
                    slot += slot_bytes;
                }
                memory.store32(slot, 0u);

                // Take a spare descriptor.
                page = memory.load32(descriptors + kBlockSpare);
                const u32 spare = memory.load32(page + kPageNext);
                memory.store32(descriptors + kBlockSpare, spare);
                if (spare != 0u) memory.store32(spare + kPagePrev, 0u);
                memory.store32(page + kPagePrev, 0u);
                memory.store32(page + kPageNext, 0u);
                const u32 slots_stored = memory.load32(frame.at(0x20u));
                const u32 free_base = memory.load32(page_base_out);
                memory.store32(page + kPageBlock, static_cast<u32>(id));
                memory.store32(page + kPageFreeList, free_base);
                memory.store16(page + kPageSlotBytes, static_cast<u16>(small ? block_bytes : 0u));
                memory.store16(page + kPageFreeCount, static_cast<u16>(slots_stored));
                memory.store16(page + kPageClass, static_cast<u16>(cls));
                memory.store16(page + kPageSlots, static_cast<u16>(slots_stored));
                memory.store32(pages_with_free, page);

                // A descriptor block with no spares left moves to the full list.
                const u32 left = memory.load32(descriptors + kBlockSpareCount) - 1u;
                memory.store32(descriptors + kBlockSpareCount, left);
                if (left == 0u) {
                    const u32 prev = memory.load32(descriptors + kBlockPrev);
                    const u32 next = memory.load32(descriptors + kBlockNext);
                    if (prev != 0u) memory.store32(prev + kBlockNext, next);
                    else memory.store32(kHeap + kDescriptorBlocks, next);
                    if (next != 0u) memory.store32(next + kBlockPrev, prev);
                    const u32 full = memory.load32(kHeap + kFullDescriptorBlocks);
                    memory.store32(kHeap + kFullDescriptorBlocks, descriptors);
                    memory.store32(descriptors + kBlockPrev, 0u);
                    memory.store32(descriptors + kBlockNext, full);
                    if (full != 0u) memory.store32(full + kBlockPrev, descriptors);
                }
                if (small) memory.store32(kHeap + kPageCount + cls * 4u, memory.load32(kHeap + kPageCount + cls * 4u) + 1u);
                fresh = true;
            }
        }
    }

    if (!failed) {
        // Take the page's first free slot; a new page is entered in the page table first.
        const u32 span = small ? memory.load16(page + kPageSlotBytes) : align_up(size, 0xFFu);
        const u32 slot = memory.load32(page + kPageFreeList);
        memory.store32(page + kPageFreeList, memory.load32(slot));
        if (fresh) {
            memory.store32(address_of(range.f8), slot + span);
            memory.store32(address_of(range), page);
            memory.store32(address_of(range.f4), slot);
            memory.store32(address_of(table_out), 0u);
            const u32 position = ~gt_libc_page_heap_find_page(game, &table_out, kHeap, slot);
            if (gt_libc_page_heap_insert_page(game, kHeap, memory.load32(address_of(table_out)), position, &range) == 0u) {
                gt_libc_page_heap_release_page(game, kHeap, cls, page);
                failed = true;
            }
        }
        if (!failed) {
            const auto free_count = static_cast<u16>(memory.load16(page + kPageFreeCount) - 1u);
            memory.store16(page + kPageFreeCount, free_count);
            if (free_count == 0u) {
                // Last slot taken: the page moves to the class's full list.
                const u32 prev = memory.load32(page + kPagePrev);
                const u32 next = memory.load32(page + kPageNext);
                if (prev != 0u) memory.store32(prev + kPageNext, next);
                else memory.store32(pages_with_free, next);
                if (next != 0u) memory.store32(next + kPagePrev, prev);
                const u32 full = memory.load32(kHeap + kFullPages + cls * 4u);
                memory.store32(kHeap + kFullPages + cls * 4u, page);
                memory.store32(page + kPagePrev, 0u);
                memory.store32(page + kPageNext, full);
                if (full != 0u) memory.store32(full + kPagePrev, page);
            }
            result = align_up(slot, align - 1u);
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, kLockObject);
    return result;
}

} // namespace gt::game
