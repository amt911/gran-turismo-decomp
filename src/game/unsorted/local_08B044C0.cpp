// Functions that share the helpers of this file.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 entry_at(Runtime &rt, u32 container, s32 index) {
    if (index < 0) return 0u;
    return word(rt, container) + (static_cast<u32>(index) << 8) - (static_cast<u32>(index) << 4);
}

} // namespace

GT_FUNCTION(0x08B044C0u, func_08B044C0, Void, (Game &game, u32 self, float dt)) {
    const u32 view = self + 0x1Cu;
    Frame frame(game, 0x80u);
    (void)frame;

    // The original also loads the second chain's first entry address (a dead value) and so reads through +0x24.
    if (s16_at(game, view + 2u) >= 0) (void)word(game, word(game, self + 0x24u));
    u32 container = word(game, view + 8u);
    u32 entry = entry_at(game, container, s16_at(game, view));
    while (entry != 0u) {
        const u32 flags = u16_at(game, entry + 0xE2u);
        if ((flags & 0x4u) == 0u && (flags & 0x80u) == 0u && (flags & 0x100u) == 0u)
            func_08AFF62C(game, entry, self + 0xB4u, dt);
        entry = entry_at(game, container, s16_at(game, entry + 0xE8u));
    }

    func_08B04000(game, self);
    func_08B03F10(game, self, dt);

    container = word(game, view + 8u);
    entry = entry_at(game, container, s16_at(game, view));
    while (entry != 0u) {
        const u32 flags = u16_at(game, entry + 0xE2u);
        if ((flags & 0x4u) == 0u && (flags & 0x80u) == 0u) {
            func_08B00220(game, entry, dt);
            const u32 first = word(game, self + 0x38u);
            if (first != word(game, self + 0x3Cu)) (void)func_08AFD748(game, entry, word(game, first));
        }
        entry = entry_at(game, container, s16_at(game, entry + 0xE8u));
    }
}

} // namespace gt::game
