// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor of the object at `self`: destroys its members at +0x40 and +8, then releases the shared pointer whose control block is at +4
// (use count at +4, weak count at +8; virtual slot 8 disposes, the tail jump to slot 0xC destroys).
GT_FUNCTION(0x08962A20u, func_08962A20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28BE0(game);
    const u32 left = func_08BE4084(game, self + 8u);
    const u32 block = word(game, self + 4u);
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const u32 table = word(game, block);
    const u32 destroy = word(game, table + 0xCu);
    frame.close();
    low_word_before(game, table);
    high_word_before(game, block + 8u);
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Initialiser: stores 1.0f, `count` and `kind` in the header at `self`, allocates count * 8 bytes (begin/end/limit at +0x34/+0x38/+0x3C),
// then fills six sub-records at +0x40..+0x90.
GT_FUNCTION(0x08AD71F8u, func_08AD71F8, Word, (Game &game, u32 self, u32 count, u32 kind)) {
    Frame frame(game, 0x30u);
    put16(game, self + 0x6u, kind);
    put(game, self, 0x3F800000u);
    put16(game, self + 0x4u, count);
    func_08AD6854(game, self + 0x8u, 0x38u, count);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    if (0x1FFFFFFFu < count) func_08B5A9C8(game);
    const u32 bytes = count << 3;
    const u32 block = static_cast<u32>(func_08B62344(game, bytes));
    put(game, self + 0x3Cu, block + bytes);
    put(game, self + 0x34u, block);
    put(game, self + 0x38u, block);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x8u), 0u);
    func_08C3E1CC(game, block, count, frame.at(0x8u));
    put(game, self + 0x38u, bytes + word(game, self + 0x34u));  // read again: the constructor may write the header
    func_08B2AE10(game, self + 0x40u, count);
    func_08B2AE10(game, self + 0x50u, count);
    func_08B2AE10(game, self + 0x60u, count);
    func_08B2AE10(game, self + 0x70u, count);
    func_08B2AE10(game, self + 0x80u, count);
    return func_08B2AE10(game, self + 0x90u, count);
}

// Pushes a request of seven words (and a zero eighth) into the ring of 32-byte entries of the global at 0x08D41AD0, under two semaphores,
// then advances the write index, counts it and signals.
GT_FUNCTION(0x08AEED10u, func_08AEED10, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    constexpr u32 wait_semaphore = 0x08C7AA20u;
    constexpr u32 signal_semaphore = 0x08C7AA08u;
    constexpr u32 queue = 0x08D41AD0u;
    Frame frame(game, 0x30u);
    call_address(game, wait_semaphore, {word(game, queue + 0x4F4u), 1u, 0u});
    call_address(game, wait_semaphore, {word(game, queue + 0x4F8u), 1u, 0u});
    const u32 entry = word(game, queue + 0x500u) + (word(game, queue + 0x508u) << 5);
    put(game, entry, first);
    put(game, entry + 0x4u, second);
    put(game, entry + 0x8u, third);
    put(game, entry + 0xCu, fourth);
    put(game, entry + 0x10u, fifth);
    put(game, entry + 0x14u, sixth);
    put(game, entry + 0x18u, seventh);
    put(game, entry + 0x1Cu, 0u);
    const s32 next_index = static_cast<s32>(word(game, queue + 0x508u) + 1u);
    const s32 length = s32_at(game, queue + 0x504u);
    if (length == 0) {
        game.rt.unsupported(0x08AEEDC0u, 0x000001CDu, "break 0, 7: divide by zero");
        return;
    }
    const u32 counter = word(game, queue + 0x510u) + 1u;
    const u32 semaphore = word(game, queue + 0x4F8u);
    put(game, queue + 0x510u, counter);
    put(game, queue + 0x508u, static_cast<u32>(remainder(next_index, length)));
    call_address(game, signal_semaphore, {semaphore, 1u});
    call_address(game, signal_semaphore, {word(game, queue + 0x4F0u), 1u});
}

} // namespace gt::game
