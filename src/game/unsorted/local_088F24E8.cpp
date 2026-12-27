// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088F24E8u, func_088F24E8, Void, (Game &game, Ptr<Object_088F1C40> self, Ptr<Object_088F24E8_1> settings)) {
    const Ptr<Object_088F24E8_renderer> renderer = address_of(self->f8);
    {
        Frame frame(game, 0x30u);
        const u32 lock = renderer->f0 + 4u;
        gt_libc_page_heap_heap_lock(game, lock);
        Ptr<Object_088F1AC4> owner = renderer->f0;
        owner->f30[owner->f2C].f404 = 0u;
        owner = renderer->f0;
        owner->f2C = 1u - owner->f2C;
        gt_libc_page_heap_heap_unlock(game, lock);
        owner = renderer->f0;
        const Ptr<Object_088F24E8_list> list = address_of(owner->f30[owner->f2C]);
        walk_commands(game, list, [&](u32 kind, u32 index) {
            if (kind == 1u) {
                const Ptr<float> entry = call_virtual(game, list, 0x14u, {list, index}).v0;
                func_088F1AC4(game, renderer->f0, *entry);
            } else if (kind == 0u) {
                const Ptr<Object_088F20E4_1> entry = call_virtual(game, list, 0x14u, {list, index}).v0;
                func_088F20E4(game, renderer->f0, entry, settings->f1C);
            } else if (kind == 2u) {
                func_088F5BD8(game, address_of(renderer->f0->f844));
            }
        });
    }
    func_088F1AE8(game, renderer->f0, settings->f20);
}

// With a ready source (virtuals +0x68 / +0x6C), the renderer (+0x8) takes the settings' +0xC and runs the source's
// command list (virtual +0x30): kind 0 an entry with its length, 2 a break. Then func_088F2D98 if settings +0x1C > 0.
GT_FUNCTION(0x088F2824u, func_088F2824, Void, (Game &game, Ptr<Object_088F27F0> self, Ptr<Object_088F2824_1> settings, u32 source)) {
    const Ptr<Object_088F2824_renderer> renderer = address_of(self->f8);
    if (source == 0u) return;
    {
        Frame frame(game, 0x20u);
        if (call_virtual(game, source, 0x68u, {source}).v0 == 0u) return;
        if (call_virtual(game, source, 0x6Cu, {source}).v0 == 0u) return;
        func_088F469C(game, renderer->f0, settings->fC);
        if (call_virtual(game, source, 0x30u, {source}).v0 != 0u) {
            const u32 list = call_virtual(game, source, 0x30u, {source}).v0;
            walk_commands(game, list, [&](u32 kind, u32 index) {
                if (kind == 0u) {
                    const Ptr<Object_088F4160_1> entry = call_virtual(game, list, 0x14u, {list, index}).v0;
                    func_088F4160(game, renderer->f0, entry, entry->f0);
                } else if (kind == 2u) {
                    func_088F2BE8(game, renderer->f0);
                }
            });
        }
        if (!(0.0f < settings->f1C)) return;
    }
    func_088F2D98(game, renderer->f0, settings->f1C);
}

} // namespace gt::game
