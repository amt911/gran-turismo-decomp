// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Initialises an object from a source range: base constructor, vtable, buffer sized from the source range, then copies the
// range through 0x08C2DC4C and stores its end, clearing the byte at +0x20.
GT_FUNCTION(0x08A9A5F8u, func_08A9A5F8, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    func_08A782D8(game, self, source);
    put(game, self, 0x08CB7108u);
    const u32 size = (word(game, source + 0x18u) - word(game, source + 0x14u)) & ~3u;
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 buffer = func_08A5BC20(game, size, 4u);
    const u32 end = buffer + size;
    put(game, self + 0x14u, buffer);
    put(game, self + 0x18u, buffer);
    const u32 begin = word(game, source + 0x14u);
    const u32 finish = word(game, source + 0x18u);
    put(game, self + 0x1Cu, end);
    const u32 result = func_08C2DC4C(game, begin, finish, buffer);
    put(game, self + 0x18u, result);
    put8(game, self + 0x20u, 0u);
    return result;
}

// Drains queue number `index` (+0 entries of 0x10 bytes, +4 count, +0xC head): sends each entry's four words through 0x08AD98F0,
// then, under the lock, drops it and advances the head modulo the capacity; returns the last head (or the count if empty).
GT_FUNCTION(0x08AD9958u, func_08AD9958, Word, (Game &game, u32 index)) {
    constexpr u32 manager = 0x08D405D0u;
    Frame frame(game, 0x10u);
    const u32 queue = word(game, manager + 0x18u) + index * 16u;
    s32 count = s32_at(game, queue + 4u);
    u32 result = static_cast<u32>(count);
    while (count > 0) {
        const u32 head = word(game, queue + 0xCu);
        const u32 entry = word(game, queue) + head * 16u;
        func_08AD98F0(game, word(game, entry), word(game, entry + 4u), word(game, entry + 8u), word(game, entry + 0xCu));
        func_08AEB808(game);
        const s32 next = signed_of(word(game, queue + 0xCu) + 1u);
        const s32 capacity = s32_at(game, manager + 0x1Cu);
        if (capacity == 0) {
            game.rt.unsupported(0x08AD99C8u, 0x000001CDu, "break 0, 7: queue capacity is zero");
            return static_cast<u32>(next);
        }
        put(game, queue + 4u, word(game, queue + 4u) - 1u);
        const u32 new_head = static_cast<u32>(remainder(next, capacity));
        put(game, queue + 0xCu, new_head);
        result = new_head;
        func_08AEB82C(game);
        count = s32_at(game, queue + 4u);
    }
    return result;
}

// (pool, ...description arguments incl. three on the stack): builds the description at frame+0x10 with 0x08B0029C, adds an
// item for it to the pool's list with 0x08B02938 (taking the list's first entry with 0x08AFD748 when non-empty), and returns
// the item's index among the 240-byte items, or -1 when none was added.
GT_FUNCTION(0x08B03BD0u, func_08B03BD0, Word, (Game &game, u32 pool, u32 rec, u32 pair, u32 quad, u32 trip, u32 trip_b, u32 six, u32 seven)) {
    Frame frame(game, 0x110u);
    const u32 list = word(game, pool);
    const u32 extra0 = u8_at(game, frame.at(0x110u));
    const u32 extra1 = word(game, frame.at(0x114u));
    const u32 extra2 = u8_at(game, frame.at(0x118u));
    put(game, frame.at(0u), extra0);
    put(game, frame.at(4u), extra1);
    put(game, frame.at(8u), extra2);
    func_08B0029C(game, frame.at(0x10u), rec, pair, quad, trip, trip_b, six & 0xFFu, seven & 0xFFu);
    const u32 item = func_08B02938(game, list, frame.at(0x10u));
    if (item == 0u) return 0xFFFFFFFFu;
    u32 owner = word(game, pool);
    const u32 first = word(game, owner + 0x38u);
    if (first != word(game, owner + 0x3Cu)) {
        func_08AFD748(game, item, word(game, first));
        owner = word(game, pool);
    }
    const u32 base = word(game, owner);
    return static_cast<u32>(signed_of(item - base) >> 4) * 0xEEEEEEEFu;
}

} // namespace gt::game
