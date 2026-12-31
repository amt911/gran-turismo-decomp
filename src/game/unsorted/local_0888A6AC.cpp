// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x0888A6AC / 0x0888A78C (a0 = out): a 0x120-byte block, vtable 0x08CC1A10 at +0, +4 = 0, 0x0888A600(block+8), three
// 0x50-byte records from +0x10 with their +0x40 / +0x44 / +0x48 zeroed, 0x08B1C2BC(block+0x100), +0x110..+0x11C zero,
// *out = block; the guarded global at 0x08D75E70 / 0x08D75E80 (vtable 0x08CC1B18) goes to out+4.
u32 make_block_120(Game &game, u32 out) {
    GT_FRAME(0x10u);
    const u32 block = static_cast<u32>(operator_new(game, 0x120u));
    put(game, block, methods_08CC1A10);
    put(game, block + 4u, 0u);
    create_default_object_pair_2(game, block + 8u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 record = block + 0x10u + i * 0x50u;
        put(game, record + 0x40u, 0u);
        put(game, record + 0x44u, 0u);
        put(game, record + 0x48u, 0u);
    }
    func_08B1C2BC(game, block + 0x100u);
    put(game, block + 0x110u, 0u);
    put(game, block + 0x114u, 0u);
    put(game, block + 0x118u, 0u);
    put(game, block + 0x11Cu, 0u);
    put(game, out, block);
    u32 answer = ((0x08D75E80u + 0x8000u) & 0xFFFF0000u);
    if (g_methods_table_is_ready == 0) {
        answer = static_cast<u32>(cxa_guard_acquire(game, &g_methods_table_is_ready));
        if (answer != 0u) {
            g_methods_table = methods_08CC1B18;
            answer = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_methods_table_is_ready)));
        }
    }
    put(game, out + 4u, &g_methods_table);
    return answer;
}

} // namespace

GT_FUNCTION(0x0888A6ACu, make_block, Word, (Game &game, Ptr<Object_0888A6AC> out)) {
    return make_block_120(game, out);
}

GT_FUNCTION(0x0888A78Cu, make_block_2, Word, (Game &game, Ptr<Object_0888A6AC> out)) {
    return make_block_120(game, out);
}

} // namespace gt::game
