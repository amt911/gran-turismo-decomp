// Functions that share the helpers of this file.
#include "gt/render/state.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Frame 0x10: s0 = *a1; 0 gives 0. t = finder(a0..a3); check(s0, t) == 0 gives 0. Else apply(a0, *a1, a2, a3) and the answer is 1.
u32 finder_check_apply(Game &game, u32 a0, u32 a1, u32 finder) {
    GT_FRAME(0x10u);
    const u32 s0 = word(game, a1);
    if (s0 == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 t = call_address(game, finder, {a0, a1}).v0;
    if (gt_game_isInstanceOf(game, s0, t) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, a0, word(game, a1));
    return 1u;
}

// Frame 0x10: index = worker(a0..a3); the entry is a0 + index * 16. Index 0xFF gives 0. Otherwise the entry's +0xC word is a2,
// the worker runs on (a0, a0 + 0x204, 3, index) and v0 is the entry's +8 word.
u32 indexed_entry(Game &game, u32 a0, u32 a1, u32 a2, u32 worker) {
    GT_FRAME(0x10u);
    const u32 index = call_address(game, worker, {a0, a1, a2}).v0;
    const u32 entry = a0 + (index << 4);
    u32 result = 0u;
    if (index != 0xFFu) {
        put(game, entry + 0xCu, a2);
        func_08B59B7C(game, a0, a0 + 0x204u, 3u, index);
        result = word(game, entry + 8u);
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08841934u, func_08841934, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08841774u);
}

GT_FUNCTION(0x08845A0Cu, func_08845A0C, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08845790u);
}

GT_FUNCTION(0x089C2120u, func_089C2120, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x089C16F4u);
}

GT_FUNCTION(0x089D89E8u, func_089D89E8, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x089D8380u);
}

GT_FUNCTION(0x089E5A44u, func_089E5A44, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x089E4D54u);
}

GT_FUNCTION(0x089F6A7Cu, func_089F6A7C, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x089F60F0u);
}

GT_FUNCTION(0x08A1C1F8u, func_08A1C1F8, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A1C0BCu);
}

GT_FUNCTION(0x08A221A4u, func_08A221A4, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A21E34u);
}

GT_FUNCTION(0x08A2A364u, func_08A2A364, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A2A14Cu);
}

GT_FUNCTION(0x08A56ABCu, func_08A56ABC, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A561A0u);
}

GT_FUNCTION(0x08A5F9C0u, func_08A5F9C0, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A5F380u);
}

GT_FUNCTION(0x08A699A0u, func_08A699A0, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A69590u);
}

GT_FUNCTION(0x08A80A34u, func_08A80A34, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A803D4u);
}

GT_FUNCTION(0x08A87208u, func_08A87208, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A86D8Cu);
}

GT_FUNCTION(0x08A8A34Cu, func_08A8A34C, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A8A178u);
}

GT_FUNCTION(0x08A9BA28u, func_08A9BA28, Word, (Game &game, u32 a0, u32 a1)) {
    return finder_check_apply(game, a0, a1, 0x08A9B7A4u);
}

GT_FUNCTION(0x08B5A204u, func_08B5A204, Word, (Game &game, Ptr<render::VideoMemory> a0, u32 a1, u32 a2)) {
    return indexed_entry(game, a0, a1, a2, 0x08B5A018u);
}

} // namespace gt::game
