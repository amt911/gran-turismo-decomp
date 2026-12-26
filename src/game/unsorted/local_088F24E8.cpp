// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Walks a command list through its virtuals: +0x10 gives the kind of command `index` (0xFFFF ends the list),
// `step` handles it, and +0x18 gives the next index.
template <typename Step>
void walk_commands(Game &game, u32 list, Step step) {
    for (u32 index = 0u;;) {
        const u32 kind = call_virtual(game, list, 0x10u, {list, index}).v0;
        if (kind == 0xFFFFu) return;
        step(kind, index);
        index = call_virtual(game, list, 0x18u, {list, index}).v0;
    }
}

} // namespace

// Flips the renderer's (+0x8) double-buffered command list (1032-byte lists at +0x30, current index +0x2C) under its
// lock (+0x4) and runs the new current one with `settings`: kind 1 a value, 0 an entry scaled by +0x1C, 2 a flush.
// Ends with func_088F1AE8 and the settings' +0x20.
GT_FUNCTION(0x088F24E8u, func_088F24E8, Void, (Game &game, u32 self, u32 settings)) {
    const u32 renderer = self + 8u;
    {
        Frame frame(game, 0x30u);
        const u32 lock = word(game, renderer) + 4u;
        gt_libc_page_heap_heap_lock(game, lock);
        u32 owner = word(game, renderer);
        put(game, owner + word(game, owner + 0x2Cu) * 1032u + 0x434u, 0u);
        owner = word(game, renderer);
        put(game, owner + 0x2Cu, 1u - word(game, owner + 0x2Cu));
        gt_libc_page_heap_heap_unlock(game, lock);
        owner = word(game, renderer);
        const u32 list = owner + word(game, owner + 0x2Cu) * 1032u + 0x30u;
        walk_commands(game, list, [&](u32 kind, u32 index) {
            if (kind == 1u) {
                const u32 entry = call_virtual(game, list, 0x14u, {list, index}).v0;
                func_088F1AC4(game, word(game, renderer), float_at(game, entry));
            } else if (kind == 0u) {
                const u32 entry = call_virtual(game, list, 0x14u, {list, index}).v0;
                func_088F20E4(game, word(game, renderer), entry, float_at(game, settings + 0x1Cu));
            } else if (kind == 2u) {
                func_088F5BD8(game, word(game, renderer) + 0x844u);
            }
        });
    }
    func_088F1AE8(game, word(game, renderer), float_at(game, settings + 0x20u));
}

// With a ready source (virtuals +0x68 / +0x6C), the renderer (+0x8) takes the settings' +0xC and runs the source's
// command list (virtual +0x30): kind 0 an entry with its length, 2 a break. Then func_088F2D98 if settings +0x1C > 0.
GT_FUNCTION(0x088F2824u, func_088F2824, Void, (Game &game, u32 self, u32 settings, u32 source)) {
    const u32 renderer = self + 8u;
    if (source == 0u) return;
    {
        Frame frame(game, 0x20u);
        if (call_virtual(game, source, 0x68u, {source}).v0 == 0u) return;
        if (call_virtual(game, source, 0x6Cu, {source}).v0 == 0u) return;
        func_088F469C(game, word(game, renderer), word(game, settings + 0xCu));
        if (call_virtual(game, source, 0x30u, {source}).v0 != 0u) {
            const u32 list = call_virtual(game, source, 0x30u, {source}).v0;
            walk_commands(game, list, [&](u32 kind, u32 index) {
                if (kind == 0u) {
                    const u32 entry = call_virtual(game, list, 0x14u, {list, index}).v0;
                    func_088F4160(game, word(game, renderer), entry, u16_at(game, entry));
                } else if (kind == 2u) {
                    func_088F2BE8(game, word(game, renderer));
                }
            });
        }
        if (!(0.0f < float_at(game, settings + 0x1Cu))) return;
    }
    func_088F2D98(game, word(game, renderer), float_at(game, settings + 0x1Cu));
}

} // namespace gt::game
