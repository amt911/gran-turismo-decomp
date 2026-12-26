// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct NamedEntry {
    u32 source;
    u32 name;
    u32 label;
    u32 slot;
};

} // namespace

GT_FUNCTION(0x089A2C00u, func_089A2C00, Word, (Game &game, u32 phase, u32 key)) {
    u32 result = 0u;
    static const NamedEntry entries[] = {
        {0x08C8C5E8u, 0x08CF4938u, 0x08CA4C08u, 0x68u}, {0x08C8C5E0u, 0x08CF4928u, 0x08CA4C14u, 0x60u},
        {0x08C8C5D8u, 0x08CF4918u, 0x08CA4C28u, 0x58u}, {0x08C8C5D0u, 0x08CF4908u, 0x08CA4C38u, 0x50u},
        {0x08C8C5C8u, 0x08CF48F8u, 0x08CA4C4Cu, 0x48u}, {0x08C8C5C0u, 0x08CF48E8u, 0x08CA4C50u, 0x40u},
        {0x08C8C5B8u, 0x08CF48D8u, 0x08CA4C58u, 0x38u}, {0x08C8C5B0u, 0x08CF48C8u, 0x08CA4C6Cu, 0x30u},
        {0x08C8C5A8u, 0x08CF48B8u, 0x08CA4C74u, 0x28u}, {0x08C8C5A0u, 0x08CF48A8u, 0x08CA4C8Cu, 0x20u},
        {0x08C8C598u, 0x08CF4898u, 0x08CA4CA0u, 0x18u}, {0x08C8C590u, 0x08CF4888u, 0x08CA4CB4u, 0x10u},
        {0x08C8C588u, 0x08CF4878u, 0x08CA4CCCu, 0x08u}, {0x08C8C580u, 0x08CF4868u, 0x08CA4CE0u, 0x00u},
    };
    Frame frame(game, 0x80u);
    if (phase != 1u) {
        // 0x089A2F7C `ori v0, zero, 0xFFFF` is the delay slot of `bnez a0`, so it runs on both paths (phase 0 and the others).
        if (phase != 0u) return 0xFFFFu;
        if (key != 0xFFFFu) return 0xFFFFu;
        frame.close();
        return func_08B28DC4(game, 0x08CF4950u);
    }
    if (key != 0xFFFFu) return 0xFFFFu;
    func_08B28DCC(game, 0x08CF4950u);
    func_08B2095C(game, 0x08CF4948u, 0x08C8C55Cu, 3u);
    func_08A92114(game, 0x08CF484Cu, 0x08CA4BFCu, 0x190u, 0x089A2B64u, 0x089A4AD8u, 0x089A2B88u);
    result = func_0897D534(game, 0x08CF483Cu, 0x08CA4BFCu, 0x089A4C9Cu, 0x089A4C58u);
    for (const NamedEntry &entry : entries) {
        const u32 low = word(game, entry.source);
        const u32 high = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), low);
        put(game, frame.at(entry.slot + 4u), high);
        result = func_08BF5AC0(game, entry.name, entry.label, frame.at(entry.slot));
    }
    return result;
}

} // namespace gt::game
