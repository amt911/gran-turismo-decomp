// Functions that share the helpers of this file.
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 text_slot, u32 scratch) {
    const u32 text = word(game, text_slot);
    const u32 rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

} // namespace

// 0x08AAA2C0 (this = a0): func_08AA97D4(this) resets this + 8's map, then the 17 name entries of the table 0x08CDF7C4 ..
// 0x08CDF804 are inserted in ascending address order (each with its own descriptor word 0x08CD53A8 + 0x20 * i, its own
// string temporary at frame + 0x68 - 4 * i and its own scratch byte at frame + 0x23 - i for the constructor, frame + 0x11 - i
// for the release), and finally the index loop over the second table 0x08CFF7D8 (count re-read from 0x08CDF7C0 every round)
// writes the position into each node's second word.
// v0 = 0 on every exit: the count it loads when that is already 0, the `sltu` that ends the loop otherwise.
GT_FUNCTION(0x08AAA2C0u, func_08AAA2C0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xA0u);
    const u32 map = self + 8u;
    func_08AA97D4(game, self);
    {
        u32 text_slot = frame.at(0x68u);
        u32 scratch = frame.at(0x23u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF804u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD53A8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x64u);
        u32 scratch = frame.at(0x22u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF800u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD53C8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x60u);
        u32 scratch = frame.at(0x21u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7FCu), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD53E8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x5Cu);
        u32 scratch = frame.at(0x20u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7F8u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5408u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x58u);
        u32 scratch = frame.at(0x1Fu);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7F4u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5428u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x54u);
        u32 scratch = frame.at(0x1Eu);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7F0u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5448u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x50u);
        u32 scratch = frame.at(0x1Du);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7ECu), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5468u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x4Cu);
        u32 scratch = frame.at(0x1Cu);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7E8u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5488u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x48u);
        u32 scratch = frame.at(0x1Bu);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7E4u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD54A8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x44u);
        u32 scratch = frame.at(0x1Au);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7E0u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD54C8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x40u);
        u32 scratch = frame.at(0x19u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7DCu), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD54E8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x3Cu);
        u32 scratch = frame.at(0x18u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7D8u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5508u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x38u);
        u32 scratch = frame.at(0x17u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7D4u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5528u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x34u);
        u32 scratch = frame.at(0x16u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7D0u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5548u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x30u);
        u32 scratch = frame.at(0x15u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7CCu), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5568u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x2Cu);
        u32 scratch = frame.at(0x14u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7C8u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD5588u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x28u);
        u32 scratch = frame.at(0x13u);
        func_08B85EB8(game, text_slot, word(game, 0x08CDF7C4u), scratch);
        const u32 cell = func_08C338D4(game, map, text_slot);
        const u32 node = static_cast<u32>(func_08B62344(game, 8u));
        put(game, node, 0x08CD55A8u);
        put(game, node + 4u, 0u);
        put(game, cell, node);
        release_string(game, text_slot, scratch - 0x12u);
    }
    u32 index = 0u;
    u32 table = 0x08CFF7D8u;
    if (word(game, 0x08CDF7C0u) != 0u) {
        do {
            func_08B85EB8(game, frame.at(0x24u), word(game, table), frame.at(0x12u));
            const u32 cell = func_08C338D4(game, map, frame.at(0x24u));
            put(game, word(game, cell) + 4u, index);
            release_string(game, frame.at(0x24u), frame.at(0u));
            ++index;
            table += 4u;
        } while (index < word(game, 0x08CDF7C0u));
    }
}

} // namespace gt::game
