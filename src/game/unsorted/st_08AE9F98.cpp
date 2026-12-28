// Structured rewrites of functions from 08AE9F98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE9F98 {

using namespace gt::game::structured;

} // namespace st_08AE9F98
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE9F98;

// No arguments. Builds a sorted copy of the (key, value) table at 0x08CE08AC (zero key ends it) into 0x08D41AC4:
// {1, block, n}, allocated with 0x08AD84B4 and sorted by 0x08B7A3BC. Returns 1, or 0 if the allocation fails.
GT_FUNCTION(0x08AE9F98u, func_08AE9F98, Word, (Game &game)) {
    constexpr u32 kHead = &g_08D41AC4;
    constexpr u32 kTable = &g_08CE08AC;
    GT_FRAME(0x10u);
    put(game, kHead, 1u);
    put(game, kHead + 4u, 0u);
    put(game, kHead + 8u, 0u);
    u32 count = 0u;
    if (word(game, kTable) != 0u) {
        Ptr<Object_08AE9F98_entry> entry = kTable;
        do {
            ++entry;
            const u32 key = entry->f0;
            put(game, kHead + 8u, word(game, kHead + 8u) + 1u);
            ++count;
            if (key == 0u) break;
        } while (true);
    }
    const u32 bytes = count * 8u;
    const u32 block = func_08AD84B4(game, bytes, 1u);
    put(game, kHead + 4u, block);
    if (block == 0u) {
        func_08AEA0A4(game);
        return 0u;
    }
    if (word(game, kTable) != 0u) {
        u32 offset = 0u;
        for (;;) {
            const Ptr<Object_08AE9F98_destination> destination = word(game, kHead + 4u) + offset;
            destination->f0 = word(game, kTable + offset);
            destination->f4 = word(game, kTable + offset + 4u);
            offset += 8u;
            if (word(game, kTable + offset) == 0u) break;
        }
    }
    func_08B7A3BC(game, word(game, kHead + 4u), word(game, kHead + 8u), 8u, 0x08AE9F78u);
    return 1u;
}

// Calls 0x08AEAB24 with the fixed test addresses 0x08C91D18 / 0x08C91D14 and handle 0x08C91D10; if a1 is non-null
// and its first byte is zero, calls 0x08AD89EC(a1, a3, a2) first. Returns the 0x08AEAB24 result.
GT_FUNCTION(0x08AEA178u, func_08AEA178, Word, (Game &game, Ptr<s8> text, Ptr<s8> pointer, u32 size, Ptr<u8> test_a)) {
    GT_FRAME(0x20u);
    const u32 result = func_08AEAB24(game, text, pointer, size, table_08C91D18, text_08C91D10, text_08C91D14);
    if (pointer != 0u) {
        const s32 first = *pointer;
        if (first == 0) func_08AD89EC(game, pointer_cast<u8>(pointer), test_a, size);
    }
    return result;
}

// Looks up an entry by id (a0 >= 0, via 0x08ADC4E0) or by name (a0 < 0, via 0x08ADC764 with a1), dispatches
// type 0x12 to 0x08AEA91C, otherwise logs and returns 0.
GT_FUNCTION(0x08AEAA00u, func_08AEAA00, Word, (Game &game, u32 id, Ptr<u8> name)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_0 = id;
    u32 found;
    if (static_cast<s32>(id) >= 0) {
        found = func_08ADC4E0(game, id, name, &local_4, address_of(local_8), frame.at(0xCu));
    } else {
        found = func_08ADC764(game, name, address_of(local_0), &local_4, address_of(local_8), frame.at(0xCu));
    }
    if (found != 0u && local_4 == 0x12u) {
        return func_08AEA91C(game, local_0, local_8);
    }
    if ((g_08CDFB3C->f0 & 1u) != 0u) {
        func_08AD83B8(game, g_08CDFB40->f0, text_08C91D20, 0x2E6u, text_08C91DCC, name);
    }
    return 0u;
}

// Allocates a one-word block (0x08AD84B4(4, 1)), stores platform::create_semaphore(handle, 0, 1, 1, 0) in it; on a negative
// result or a failed allocation releases the block and returns null. Returns the block.
GT_FUNCTION(0x08AEB850u, func_08AEB850, Word, (Game &game, u32 handle)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AEB850_result> block = func_08AD84B4(game, 4u, 1u);
    if (block != 0u) {
        const u32 answer = platform::create_semaphore(game, handle, 0u, 1, 1, 0u);
        block->f0 = answer;
        if (static_cast<s32>(answer) >= 0) {
            return block;
        }
    }
    func_08AEB8C8(game, pointer_cast<Object_08AEB8C8>(block));
    return 0u;
}

} // namespace gt::game

