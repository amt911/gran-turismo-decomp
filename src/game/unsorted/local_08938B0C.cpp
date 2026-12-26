// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_block(Runtime &rt, u32 &source, u32 &destination) {
    const u32 w0 = word(rt, source), w1 = word(rt, source + 4u), w2 = word(rt, source + 8u), w3 = word(rt, source + 0xCu);
    put(rt, destination, w0);
    put(rt, destination + 4u, w1);
    put(rt, destination + 8u, w2);
    put(rt, destination + 0xCu, w3);
    source += 0x10u;
    destination += 0x10u;
}

} // namespace

// 0x08938B0C (a0 = a record, a2 = a pointer, a3 = a value): 0x08B10170 fills frame +0x40 (0x3C bytes, copied to frame +0), then
// record+8 = a3 and record+4 = a2. If the word at a2 is 0x42445447, 0x08938AA4(record, a2) and 0x0893A31C(record+0x28, word of
// word(record+4)+0xC, 3) run and the result is record+8's word; otherwise the result is a3 (-1).
GT_FUNCTION(0x08938B0Cu, func_08938B0C, Word, (Game &game, u32 record, u32 second, u32 pointer, u32 value)) {
    Frame frame(game, 0xA0u);
    func_08B10170(game, frame.at(0x40u), second, pointer, value, 1u);
    u32 source = frame.at(0x40u);
    u32 copy = frame.at(0u);
    for (u32 block = 0u; block < 3u; ++block) copy_block(game, source, copy);
    put(game, record + 8u, value);
    put(game, record + 4u, pointer);
    const u32 tail8 = word(game, source + 8u);
    const u32 tail0 = word(game, source);
    const u32 tail4 = word(game, source + 4u);
    const u32 magic = word(game, pointer);
    put(game, copy + 8u, tail8);
    put(game, copy, tail0);
    put(game, copy + 4u, tail4);
    u32 result = 0xFFFFFFFFu;
    if (magic == 0x42445447u) {
        func_08938AA4(game, record, pointer);
        const u32 header = word(game, record + 4u);
        func_0893A31C(game, record + 0x28u, word(game, header + 0xCu), 3u);
        result = word(game, record + 8u);
    }
    return result;
}

} // namespace gt::game
