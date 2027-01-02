// Functions behind imports that block or have side effects (semaphores, thread exit, file access). The synthetic gate answers
// those imports itself and compares the order of the calls and their argument registers, so every call is written as the asm
// makes it. Hand-written from `tools.disasm`.
//
// 0x08AED0AC (a1 = holder of the player pointer): the streaming thread body. While the player's word +0x10 is non-zero it takes
// and releases the semaphore at +0x18 and runs one feeding step, with a 10 ms delay after the steps that had nothing to do.
// v0 = 0.
//
// 0x08B2E620 (a1 = thread parameter record): the entry of a thread. It builds the per-thread block on its own stack, records
// that stack pointer at the thread context + 4, runs the callback at a1 + 4 with a1 + 8 and tears down. Returns 0, or -1
// after the exit path.
//
// 0x08B13388 (a0 = archive object): opens the file whose path the object holds, reads and byte-swaps its header (two magics)
// and loads the table that follows.
//
// 0x08B14188 (a0 = save object): copies the file to storage in 128 KiB chunks and checks the trailing 64-byte key block.
// The result word is at +0x278; v0 = v1 = (that word == 0) on the last path, 0 otherwise.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B2E620u, func_08B2E620, Word, (Game &game, u32 a0, u32 parameters)) {
    Frame frame(game, 0x30u + 0x390u);
    const u32 block = frame.at(0u);
    (void)construct_reent_context(game, block);
    put(game, block + 0x37Cu, call_address(game, platform::stub::get_module_id, {}).v0);
    put(game, thread_block(game) + 4u, block);
    (void)register_thread_stack_range(game);
    game.ctx.fcr31 = 0u;
    const u32 callback = word(game, parameters + 4u);
    (void)call_address(game, callback, {word(game, parameters + 8u)}).v0;
    (void)run_registered_callbacks(game);
    (void)unregister_thread_stack_range(game);
    (void)call_address(game, platform::stub::change_thread_priority, {word(game, parameters), 1u}).v0;
    if (u8_at(game, parameters + 0xCu) != 0u) {
        (void)free_thread_slot(game, parameters);
        (void)call_address(game, platform::stub::exit_delete_thread, {0u}).v0;
        return 0xFFFFFFFFu;
    }
    return 0u;
}

} // namespace gt::game
