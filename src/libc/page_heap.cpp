// The helpers of the C library's page heap (layout: src/libc/page_heap.hpp), called by memalign and
// free (src/libc/memalign.cpp, src/libc/free.cpp). Their names describe what those decompiled
// callers use them for; the originals' names are unknown.
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kLockMutex = 0x08C7A8B0u;     // sceKernelLockMutex(id, count, timeout) (import stub)
constexpr u32 kUnlockMutex = 0x08C7A898u;   // sceKernelUnlockMutex(id, count) (import stub)
constexpr u32 kFreeBlock = 0x08C7A938u;     // frees a kernel block by id (import stub)
constexpr u32 kBlockHeadAddr = 0x08C7A950u; // (id, void **out) (import stub)
constexpr u32 kSuspendIntr = 0x08C7A888u;   // () -> state (import stub)
constexpr u32 kResumeIntr = 0x08C7A8A8u;    // (state) (import stub)
constexpr u32 kTableBlockName = 0x08CB550Cu; // "PDI:UBLOCK"

constexpr u32 kHeap = 0x08D692A0u;        // the heap state
constexpr u32 kSlotSizes = 0x08C93B4Cu;   // u16[43]: slot size of each small size class
constexpr u32 kSmallClasses = 43u;

// Heap state.
constexpr u32 kDescriptorBlocks = 0x00u;      // descriptor blocks with spare descriptors
constexpr u32 kFullDescriptorBlocks = 0x04u;  // descriptor blocks with none left
constexpr u32 kPagesWithFree = 0x08u;         // [class]: pages with free slots, by descending address
constexpr u32 kFirstTable = 0x168u;           // page tables, a list sorted by address
constexpr u32 kLastTable = 0x16Cu;
constexpr u32 kPageCount = 0x170u;            // [class]: pages created (sizes the next page)

// Page table.
constexpr u32 kTablePrev = 0x00u;
constexpr u32 kTableNext = 0x04u;
constexpr u32 kTableBlock = 0x08u;
constexpr u32 kTableCount = 0x0Cu;
constexpr u32 kTableEntries = 340u;

// Page table entry (12 bytes, from +0x10 of the table): page descriptor, first slot, end.
constexpr u32 kEntryStride = 12u;
constexpr u32 kEntryPage = 0x10u;
constexpr u32 kEntryBase = 0x14u;
constexpr u32 kEntryEnd = 0x18u;

// Page descriptor (0x1C bytes).
constexpr u32 kPagePrev = 0x04u;
constexpr u32 kPageNext = 0x08u;
constexpr u32 kPageBlock = 0x0Cu;      // its kernel block id
constexpr u32 kPageFreeList = 0x10u;

// Descriptor block (one 0x1000-byte kernel block).
constexpr u32 kBlockPrev = 0x00u;
constexpr u32 kBlockNext = 0x04u;
constexpr u32 kBlockSpare = 0x08u;
constexpr u32 kBlockId = 0x0Cu;
constexpr u32 kBlockSpareCount = 0x10u;
constexpr u32 kDescriptorsPerBlock = 0x91u;

u32 entry_at(u32 table, u32 index) { return table + index * kEntryStride; }

void copy_entry(Game &game, u32 to, u32 from) {
    put(game, to + kEntryBase, word(game, from + kEntryBase));
    put(game, to + kEntryEnd, word(game, from + kEntryEnd));
    put(game, to + kEntryPage, word(game, from + kEntryPage));
}

} // namespace

// heap_lock(mutex): sceKernelLockMutex(mutex, 1, NULL) — a jump to the import.
GT_FUNCTION(0x08B344E0u, gt_libc_page_heap_heap_lock, Word, (Game &game, u32 mutex)) {
    return call_address(game, kLockMutex, {mutex, 1u, 0u}).v0;
}

// heap_unlock(mutex): sceKernelUnlockMutex(mutex, 1).
GT_FUNCTION(0x08B3457Cu, gt_libc_page_heap_heap_unlock, DoubleWord, (Game &game, u32 mutex)) {
    const GuestResult result = call_address(game, kUnlockMutex, {mutex, 1u});
    return pair(result.v0, result.v1);
}

// size_class(size): sizes up to 0x68 in classes of 4 bytes; up to 0x7FF, the first class whose slot
// size (kSlotSizes) holds the request; 43 (a page of its own) beyond.
GT_FUNCTION(0x08B34DE0u, gt_libc_page_heap_size_class, Word, (Game &game, u32 size)) {
    u32 cls = kSmallClasses;
    if (size < 0x800u) {
        cls = (size - 1u) >> 2;
        if (size >= 0x69u) {
            s32 low = 0x19;
            s32 high = static_cast<s32>(kSmallClasses);
            s32 mid = 0x22;
            do {
                if (u16_at(game, kSlotSizes + static_cast<u32>(mid) * 2u) < size) low = mid + 1;
                else high = mid;
                mid = (low + high) >> 1;
            } while (low < high);
            cls = static_cast<u32>(low);
        }
    }
    return cls;
}

// find_page(table **out, heap, ptr) -> the index of the entry whose [base, end) holds ptr, with *out
// its table; otherwise ~(where it would be inserted), or -1 with *out = NULL when that is in no
// table with room.
GT_FUNCTION(0x08B34FD4u, gt_libc_page_heap_find_page, Word, (Game &game, u32 out, u32 heap, u32 ptr)) {
    u32 table = word(game, heap + kFirstTable);
    // The first table whose last entry ends above ptr.
    while (table != 0u) {
        const u32 last = word(game, table + kTableCount) - 1u;
        if (ptr < word(game, entry_at(table, last) + kEntryEnd)) {
            s32 low = 0;
            auto high = static_cast<s32>(last);
            for (;;) {
                const s32 mid = (low + high) >> 1;
                const u32 entry = entry_at(table, static_cast<u32>(mid));
                const u32 base = word(game, entry + kEntryBase);
                const u32 end = word(game, entry + kEntryEnd);
                if (!(ptr < base) && ptr < end) {
                    put(game, out, table);
                    return static_cast<u32>(mid);
                }
                if (low < high) {
                    if (base < ptr) low = mid + 1;
                    else high = mid;
                    continue;
                }
                u32 result = ~static_cast<u32>(mid);
                if (!(ptr < end)) {
                    result = ~static_cast<u32>(mid + 1);
                    if (mid + 1 >= static_cast<s32>(kTableEntries)) {  // past a full table: the next one's start
                        table = word(game, table + kTableNext);
                        result = 0xFFFFFFFFu;
                    }
                }
                put(game, out, table);
                return result;
            }
        }
        table = word(game, table + kTableNext);
    }
    // Beyond every entry: the end of the last table, if it has room.
    table = word(game, heap + kLastTable);
    u32 result = 0xFFFFFFFFu;
    if (table != 0u) {
        const u32 count = word(game, table + kTableCount);
        result = ~count;
        if (count >= kTableEntries) {
            table = 0u;
            result = 0xFFFFFFFFu;
        }
    }
    put(game, out, table);
    return result;
}

// release_page(heap, class, page): frees the page's kernel block, unlinks the page from its class's
// list and returns its descriptor to its descriptor block — which goes back into the heap's list
// (by descending address) if it was full, or is freed too once all 145 descriptors are spare.
GT_FUNCTION(0x08B34E44u, gt_libc_page_heap_release_page, Void, (Game &game, u32 heap, u32 cls, u32 page)) {
    Frame frame(game, 0x20u);
    const u32 block = word(game, page);
    if (static_cast<s32>(cls) < static_cast<s32>(kSmallClasses)) {
        put(game, kHeap + kPageCount + cls * 4u, word(game, kHeap + kPageCount + cls * 4u) - 1u);
    }
    (void)call_address(game, kFreeBlock, {word(game, page + kPageBlock)});
    const u32 prev = word(game, page + kPagePrev);
    put(game, page + kPageBlock, 0u);
    put(game, page + kPageFreeList, 0u);
    const u32 next = word(game, page + kPageNext);
    if (prev != 0u) put(game, prev + kPageNext, next);
    else put(game, heap + kPagesWithFree + cls * 4u, next);
    if (next != 0u) put(game, next + kPagePrev, prev);

    const u32 spare = word(game, block + kBlockSpare);
    put(game, block + kBlockSpare, page);
    put(game, page + kPagePrev, 0u);
    put(game, page + kPageNext, spare);
    if (spare != 0u) put(game, spare + kPagePrev, page);

    const u32 spares = word(game, block + kBlockSpareCount);
    put(game, block + kBlockSpareCount, spares + 1u);
    if (spares == 0u) {
        // From the full list back into the list of blocks with spares, by descending address.
        const u32 full_prev = word(game, block + kBlockPrev);
        const u32 full_next = word(game, block + kBlockNext);
        if (full_prev != 0u) put(game, full_prev + kBlockNext, full_next);
        else put(game, heap + kFullDescriptorBlocks, full_next);
        if (full_next != 0u) put(game, full_next + kBlockPrev, full_prev);
        u32 before = word(game, heap + kDescriptorBlocks);
        u32 after = 0u;
        if (before == 0u || before < block) {
            after = before;
            before = 0u;
            put(game, heap + kDescriptorBlocks, block);
        } else {
            for (after = word(game, before + kBlockNext); after != 0u && !(after < block);
                 after = word(game, before + kBlockNext)) {
                before = after;
            }
            put(game, before + kBlockNext, block);
        }
        put(game, block + kBlockPrev, before);
        put(game, block + kBlockNext, after);
        if (after != 0u) put(game, after + kBlockPrev, block);
    } else if (spares + 1u == kDescriptorsPerBlock) {
        // Every descriptor spare: unlink the block and free it (a jump to the import).
        const u32 block_prev = word(game, block + kBlockPrev);
        const u32 block_next = word(game, block + kBlockNext);
        if (block_prev != 0u) put(game, block_prev + kBlockNext, block_next);
        else put(game, heap + kDescriptorBlocks, block_next);
        if (block_next != 0u) put(game, block_next + kBlockPrev, block_prev);
        frame.close();
        call_address(game, kFreeBlock, {word(game, block + kBlockId)});
    }
}

// remove_page_entry(heap, table, index): removes the entry, pulling every later table's first entry
// back into the table before it (all tables but the last stay full); an emptied last table is
// unlinked and its block freed.
GT_FUNCTION(0x08B350C8u, gt_libc_page_heap_remove_page_entry, Void, (Game &game, u32 heap, u32 table, u32 index)) {
    u32 count = 0u;
    for (;;) {
        count = word(game, table + kTableCount);
        const auto later = static_cast<s32>(count - index - 1u);
        for (s32 i = 0; i < later; ++i) {
            const u32 entry = entry_at(table, index + static_cast<u32>(i));
            copy_entry(game, entry, entry + kEntryStride);
        }
        const u32 next = word(game, table + kTableNext);
        index = 0u;
        if (next == 0u) break;
        copy_entry(game, entry_at(table, kTableEntries - 1u), entry_at(next, 0u));
        table = next;
    }
    put(game, table + kTableCount, count - 1u);
    if (count - 1u != 0u) return;
    const u32 prev = word(game, table + kTablePrev);
    if (prev != 0u) put(game, prev + kTableNext, 0u);
    else put(game, heap + kFirstTable, 0u);
    put(game, heap + kLastTable, prev);
    call_address(game, kFreeBlock, {word(game, table + kTableBlock)});
}

// insert_page(heap, table, position, const entry *) -> 1, or 0 when a kernel block can't be had.
// With no table, a new "PDI:UBLOCK" table is appended; a full table first pushes its last entry into
// the next table.
GT_FUNCTION(0x08B356C8u, gt_libc_page_heap_insert_page, Word, (Game &game, u32 heap, u32 table, u32 position, u32 entry)) {
    Frame frame(game, 0x30u);
    if (table == 0u) {
        const s32 id = static_cast<s32>(gt_libc_page_heap_alloc_block(game, kTableBlockName, 1u, 0x1000u, 0u));
        if (id <= 0) return 0u;
        const u32 head = frame.at(0u);
        put(game, head, 0u);
        (void)call_address(game, kBlockHeadAddr, {static_cast<u32>(id), head});
        (void)gt_libc_memset(game, word(game, head), 0u, 0x1000u);
        put(game, word(game, head) + kTableBlock, static_cast<u32>(id));
        table = word(game, head);
        if (table == 0u) return 0u;
        const u32 last = word(game, heap + kLastTable);
        put(game, table + kTablePrev, last);
        if (last != 0u) put(game, last + kTableNext, table);
        else put(game, heap + kFirstTable, table);
        put(game, heap + kLastTable, table);
    }
    const u32 count = word(game, table + kTableCount);
    auto later = static_cast<s32>(count - position);
    if (count == kTableEntries) {
        const u32 pushed = gt_libc_page_heap_insert_page(game, heap, word(game, table + kTableNext), 0u,
                                                         entry_at(table, kTableEntries - 1u) + kEntryPage);
        --later;
        if (pushed == 0u) return 0u;
    } else {
        put(game, table + kTableCount, count + 1u);
    }
    for (s32 i = later; i > 0; --i) {
        const u32 to = entry_at(table, position + static_cast<u32>(i));
        copy_entry(game, to, to - kEntryStride);
    }
    const u32 slot = entry_at(table, position);
    put(game, slot + kEntryEnd, word(game, entry + 0x8u));
    put(game, slot + kEntryPage, word(game, entry + 0x0u));
    put(game, slot + kEntryBase, word(game, entry + 0x4u));
    return 1u;
}

// alloc_block(name, type, size, addr) -> kernel block id: the four arguments as a struct, passed to
// the allocating call with interrupts suspended.
GT_FUNCTION(0x08B3564Cu, gt_libc_page_heap_alloc_block, Word, (Game &game, u32 name, u32 type, u32 size, u32 addr)) {
    Frame frame(game, 0x30u);
    const u32 state = call_address(game, kSuspendIntr, {}).v0;
    const u32 args = frame.at(0u);
    put(game, args + 0x0u, name);
    put(game, args + 0x4u, type);
    put(game, args + 0x8u, size);
    put(game, args + 0xCu, addr);
    const u32 id = func_08B35598(game, args);
    (void)call_address(game, kResumeIntr, {state});
    return id;
}

} // namespace gt::game
