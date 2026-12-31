// Who runs the decompressor (inflate_compressed_stream, 0x08B25968) and who ends it from the inside: it has no way of saying that its input is over or that
// the writer failed, so a method that it calls jumps out of it, back to the function that started it (host/jump_out.hpp).
#include "gt/globals/08D51.hpp"
#include "gt/globals/08D61.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "jump_out.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kInputIsOver = 1u, kWriterFailed = 2u;  // why the decompressor was ended
constexpr u32 kDeviceJumpPlace = 0x1878u, kMemoryJumpPlace = 0x2Cu;  // where the two classes keep the registers of the original's setjmp

} // namespace

// Method 3 of the decompressor between two pieces of memory: all its input was there from the start, so asking for more ends it.
GT_FUNCTION(0x08B17104u, Class_08CD9188_end_at_input_end, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    jump_out(game, frame, self + kMemoryJumpPlace, kInputIsOver, 0x08B17118u);
}

// Method 3 of the decompressor of files: asks for the next block of input, waits for it and points the reader at it. A block of no bytes is the end.
GT_FUNCTION(0x08B17374u, Class_08CD91A0_take_next_input, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self + 0x19F4u, word(game, self + 0x1Cu) - word(game, self + 0x14u));
    signal_waiter_locked(game, self + 0x19B0u);
    wait_for_signal_locked(game, self + 0x1984u);
    const u32 block = word(game, self + 0x19ECu);
    const u32 size = word(game, self + 0x19F0u);
    put(game, self + 0x14u, block);
    put(game, self + 0x1Cu, block + size);
    put(game, self + 0x18u, block);
    if (size != 0u) return;
    put8(game, word(game, self + 0x19E0u) + 0x15u, 1u);
    jump_out(game, frame, self + kDeviceJumpPlace, kInputIsOver, 0x08B173DCu);
}

// Method 7: waits until the other thread has written the last block. When that failed it ends the decompressor, unless it is over already.
GT_FUNCTION(0x08B177E4u, Class_08CD91A0_wait_for_writer, Void, (Game &game, u32 self, u32 is_over)) {
    Frame frame(game, 0x10u);
    wait_for_signal_locked(game, self + 0x1958u);
    if ((is_over & 0xFFu) != 0u || static_cast<s32>(word(game, self + 0x19F8u)) >= 0) return;
    signal_waiter_locked(game, self + 0x19B0u);
    put8(game, word(game, self + 0x19E0u) + 0x15u, 1u);
    jump_out(game, frame, self + kDeviceJumpPlace, kWriterFailed, 0x08B17838u);
}

// Decompresses a file until its input is over or its writer fails, and waits for the last block to be written if it did not.
GT_FUNCTION(0x08B181E0u, inflate_file, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    put(game, self + 0x1874u, 0u);
    func_08B24D6C(game, self);
    call_virtual(game, self, 0x18u, {self});
    const u32 ended = until_jump(game, self + kDeviceJumpPlace, 0x08B18218u, [&] { inflate_compressed_stream(game, self); });
    if (ended == kWriterFailed) return;
    call_virtual(game, self, 0x1Cu, {self, 1u});
}

// Decompresses `input` into `output` and returns the room of the output. One at a time: the table of the last bytes is shared.
GT_FUNCTION(0x08B17848u, inflate_memory, Word, (Game &game, u32 self, u32 output, u32 output_size, u32 input, u32 input_size, u32 has_header)) {
    GT_FRAME(0x30u);
    RecursiveLock_acquire(game, &g_recursive_lock);
    put8(game, self + 0x28u, has_header);
    put(game, self + 0x24u, data_08D51100);
    init_halfword_reader(game, self, input, input_size);
    put(game, self + 0x1Cu, output + output_size);
    put(game, self + 0x14u, output);
    put(game, self + 0x18u, output);
    until_jump(game, self + kMemoryJumpPlace, 0x08B178D4u, [&] { inflate_compressed_stream(game, self); },
               {has_header & 0xFFu, output + output_size, output, input, input_size, self});
    RecursiveLock_release(game, &g_recursive_lock);
    return word(game, self + 0x1Cu) - word(game, self + 0x14u);
}

} // namespace gt::game
