// free from the C library statically linked into GT's executable.
//
// Runtime 0x08B35254 (ELF vaddr 0x331254). Name evidence: behaviour — free(ptr): ignores NULL, and
// otherwise returns the block to the allocator that memalign (0x08B35840, malloc's core) carves it
// from, under the same heap mutex, and gives a page back once none of its slots is in use; ~1.1
// million calls on the way to a race. Heap layout: src/libc/page_heap.hpp.
#include "gt/globals/08C93.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// free from the C library statically linked into GT's executable.
//
// Runtime 0x08B35254 (ELF vaddr 0x331254). Name evidence: behaviour — free(ptr): ignores NULL, and
// otherwise returns the block to the allocator that memalign (0x08B35840, malloc's core) carves it
// from, under the same heap mutex, and gives a page back once none of its slots is in use; ~1.1
// million calls on the way to a race. Heap layout: src/libc/page_heap.hpp.

// From src/libc/page_heap.hpp.
constexpr u32 kLockObject = &g_08D69278;  // the heap's mutex object
constexpr u32 kHeap = data_08D692A0;        // the heap state
constexpr u32 kSlotSizes = data_08C93B4C;   // u16[43]: slot size of each small size class
constexpr u32 kSmallClasses = 43u;
constexpr u32 kPagesWithFree = 0x08u;         // [class]: pages with free slots, by descending address
constexpr u32 kFullPages = 0xB8u;             // [class]: pages with no free slot
constexpr u32 kEntryStride = 12u;
constexpr u32 kEntryPage = 0x10u;
constexpr u32 kEntryBase = 0x14u;
constexpr u32 kPagePrev = 0x04u;
constexpr u32 kPageNext = 0x08u;
constexpr u32 kPageFreeList = 0x10u;
constexpr u32 kPageClass = 0x14u;      // u16
constexpr u32 kPageSlots = 0x18u;      // u16: slots in the page
constexpr u32 kPageFreeCount = 0x1Au;  // u16

} // namespace

// free(ptr): returns the block to its page under the heap mutex; releases the page when all its slots are free.
GT_FUNCTION(0x08B35254u, gt_libc_free, Void, (Game &game, u32 ptr)) {
    if (ptr == 0u) return;
    GT_FRAME(0x30u);
    gt_libc_page_heap_heap_lock(game, kLockObject);
    const u32 table_out = frame.at(0u);
    put(game, table_out, 0u);
    const s32 index = static_cast<s32>(gt_libc_page_heap_find_page(game, table_out, kHeap, ptr));
    if (index >= 0) {
        const u32 table = word(game, table_out);
        const Ptr<Object_08B35254_entry> entry = table + static_cast<u32>(index) * kEntryStride;
        const Ptr<Object_08B34E44_2> page = entry->page;
        const Ptr<Object_08B35254_base> base = entry->base;
        const u32 size_class = page->size_class;

        // The slot the pointer falls in (large classes hold one block per page).
        Ptr<Object_08B35254_base> slot = base;
        if (size_class < kSmallClasses) {
            const u32 size = u16_at(game, kSlotSizes + size_class * 2u);
            const s32 number = quotient(static_cast<s32>(ptr - base), static_cast<s32>(size));
            slot = base + size * static_cast<u32>(number);
        }
        slot->f0 = page->base;
        page->base = slot;
        const u32 free_count = (page->free_count + 1u) & 0xFFFFu;
        page->free_count = free_count;

        if (free_count == 1u) {
            // First free slot: unlink the page from the full list ...
            const Ptr<Object_08B34E44_2> prev = page->prev;
            const Ptr<Object_08B34E44_2> next = page->next;
            if (prev != 0u) prev->next = next;
            else put(game, kHeap + kFullPages + size_class * 4u, next);
            if (next != 0u) next->prev = prev;

            // ... and insert it into the class's pages with free slots, by descending address.
            const Ptr<Object_08B35254_head_slot> head_slot = kHeap + kPagesWithFree + size_class * 4u;
            Ptr<Object_08B34E44_2> before = head_slot->f0;
            Ptr<Object_08B34E44_2> after = 0u;
            if (before == 0u || before < page) {
                after = before;
                before = 0u;
                head_slot->f0 = page;
            } else {
                for (after = before->next; after != 0u && !(after < page); after = before->next) {
                    before = after;
                }
                before->next = page;
            }
            page->prev = before;
            page->next = after;
            if (after != 0u) after->prev = page;
        }

        if (page->free_count == page->capacity) {
            gt_libc_page_heap_release_page(game, kHeap, size_class, page);
            gt_libc_page_heap_remove_page_entry(game, kHeap, word(game, table_out), static_cast<u32>(index));
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLockObject);
}

} // namespace gt::game
