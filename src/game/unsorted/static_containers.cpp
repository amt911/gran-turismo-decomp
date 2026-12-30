// Ten empty ordered containers that live as long as the game (statics of a function in the original): each accessor builds its container the
// first time it is asked for, and has it destroyed at exit.
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The container: words +4 and +8 are clear, +0xC and +0x10 point at its header (+4), +0x14 is the number of elements. While the byte `guard` is 0,
// cxa_guard_acquire(guard) says whether this caller is the one to build it, and cxa_guard_release(guard) lets the others go on.
u32 empty_container(Game &game, u32 guard, u32 container, u32 destructor) {
    GT_FRAME(0x10u);
    if (u8_at(game, guard) == 0u && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        const u32 header = container + 4u;
        put(game, container + 0x10u, header);
        put(game, container + 0x14u, 0u);
        put(game, header, 0u);
        put(game, container + 8u, 0u);
        put(game, container + 0xCu, header);
        cxa_guard_release(game, guard);
        libc_atexit(game, destructor);
    }
    return container;
}

} // namespace

GT_FUNCTION(0x08BEF7E8u, get_empty_string_tree_list, Word, (Game &game)) { return empty_container(game, data_empty_string_tree_list_is_ready, &g_empty_string_tree_list, 0x089842C4u); }
GT_FUNCTION(0x08BF0630u, func_08BF0630, Word, (Game &game)) { return empty_container(game, data_empty_container_second_is_ready, &g_empty_container_second, 0x0898AA7Cu); }
GT_FUNCTION(0x08BF4B68u, func_08BF4B68, Word, (Game &game)) { return empty_container(game, data_08D76C48, &g_08D76C60, 0x089A1574u); }
GT_FUNCTION(0x08BF4BE8u, func_08BF4BE8, Word, (Game &game)) { return empty_container(game, data_08D76C50, &g_08D76C78, 0x089A1564u); }
GT_FUNCTION(0x08C0919Cu, func_08C0919C, Word, (Game &game)) { return empty_container(game, data_08D76E70, &g_08D76E7C, 0x089E2ED4u); }
GT_FUNCTION(0x08C0B478u, func_08C0B478, Word, (Game &game)) { return empty_container(game, data_08D76EE8, &g_08D76EF4, 0x089F4630u); }
GT_FUNCTION(0x08C0EEA8u, func_08C0EEA8, Word, (Game &game)) { return empty_container(game, data_08D76FA8, &g_08D76FB4, 0x089FEC08u); }
GT_FUNCTION(0x08C0FAF0u, func_08C0FAF0, Word, (Game &game)) { return empty_container(game, data_08D76FF8, &g_08D77004, 0x08A027B8u); }
GT_FUNCTION(0x08C12FF8u, func_08C12FF8, Word, (Game &game)) { return empty_container(game, data_08D77068, &g_08D77074, 0x08A08EE8u); }
GT_FUNCTION(0x08C14764u, func_08C14764, Word, (Game &game)) { return empty_container(game, data_08D77090, &g_08D7709C, 0x08A0E040u); }

} // namespace gt::game
