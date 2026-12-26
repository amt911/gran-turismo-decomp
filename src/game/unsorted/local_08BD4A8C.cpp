// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helpers of the task step: reference-counted pointer assignment and the value left in v0 by a release.
static u32 release_block_value(Game &game, u32 block, u32 value) {
    if (block == 0u) return value;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

static u32 assign_block_881(Game &game, u32 slot, u32 block, u32 value) {
    if (block == word(game, slot)) return value;
    retain_block(game, block);
    const u32 retained = block != 0u ? 1u : value;
    const u32 left = release_block_value(game, word(game, slot), retained);
    put(game, slot, block);
    return left;
}

} // namespace

// One step of the task object in `object`, chosen by the state at +4: 0 starts it, 0xFA builds the shared holder at
// +0x80 / +0x84 once the worker at +8 is idle, 0x107 hands that pair to the owner at +0x38. A scoped reference built
// in the frame is released at the end.
GT_FUNCTION(0x08BD4A8Cu, func_08BD4A8C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 reference = frame.at(8u);
    func_08BD3C3C(game, reference, object);
    call_virtual(game, object, 0xCu, {object, 0u});

    const u32 state = word(game, object + 4u);
    u32 result;
    if (state == 0xFAu) {
        const u32 worker = word(game, object + 8u);
        const u32 busy = word(game, worker + 0xA8u);
        result = worker + 0xA8u;
        if (busy == 0u) {
            const u32 request = word(game, worker + 0xB8u);
            const u32 manager = word(game, object + 0x38u);
            put(game, object + 0x7Cu, request);
            const u32 found = func_089624EC(game, manager + 4u);
            const u32 record = word(game, found);
            u32 data = word(game, object + 0x7Cu);
            if (record != 0u) {
                const u32 lock = record + 0x6Cu;
                func_08B34888(game, lock);
                data = func_08B2CB18(game, record + 8u, data, 0x80u);
                func_08B34B24(game, lock);

                const u32 member = word(game, found + 4u);
                const u32 source = word(game, found);
                retain_block(game, member);
                put(game, frame.at(0u), data);
                retain_block(game, member);
                retain_block(game, member);

                const u32 created = static_cast<u32>(func_08B62344(game, 0x18u));
                put(game, created + 4u, 1u);
                put(game, created, 0x08CC2F90u);
                put(game, created + 8u, 1u);
                put(game, created + 0xCu, data);
                put(game, created + 0x10u, source);
                put(game, created + 0x14u, member);
                retain_block(game, member);
                put(game, frame.at(4u), created);
                release_block(game, member);

                const u32 allocated = word(game, frame.at(4u));
                if (allocated == 0u) {
                    const u32 source_lock = source + 0x6Cu;
                    const u32 queue = source + 8u;
                    func_08B34888(game, source_lock);
                    func_08B2CE7C(game, queue, data);
                    const u32 amount = func_08B2D1A8(game, queue);
                    if (amount == word(game, source + 0x68u)) func_08B34CA0(game, source_lock);
                    func_08B34B24(game, source_lock);
                }
                release_block(game, member);
                func_08B8E380(game, frame.at(4u), data, data);
                release_block(game, member);
            } else {
                put(game, frame.at(0u), 0u);
                put(game, frame.at(4u), 0u);
            }

            const u32 holder = word(game, frame.at(4u));
            const u32 value = word(game, frame.at(0u));
            retain_block(game, holder);
            put(game, object + 0x80u, value);
            assign_block_881(game, object + 0x84u, holder, 0u);
            release_block(game, holder);
            release_block(game, word(game, frame.at(4u)));
            put(game, object + 4u, 0x107u);
            result = func_08AC0448(game, object, word(game, object + 0x80u), word(game, object + 0x7Cu), reference);
        }
    } else if (state == 0x107u) {
        const u32 worker = word(game, object + 8u);
        const u32 busy = word(game, worker + 0xA8u);
        result = worker;
        if (busy == 0u) {
            func_08AF771C(game, word(game, object + 0x80u), 0u);
            func_08AF7B0C(game, word(game, object + 0x80u), 0xFFFFFFFFu);
            const u32 owner = word(game, object + 0x38u);
            put(game, owner + 0x13Cu, word(game, object + 0x80u));
            result = assign_block_881(game, owner + 0x140u, word(game, object + 0x84u), owner);
        }
    } else if (state == 0u) {
        func_08AC04B4(game, object, 0u, object + 0x3Cu, 1u, 0u);
        put(game, object + 4u, 0xFAu);
        call_virtual(game, object, 0xCu, {object, reference});
        const u32 worker = word(game, object + 8u);
        result = call_virtual(game, worker, 8u, {worker}).v0;
    } else {
        result = 0x107u;
    }
    return release_block_value(game, word(game, frame.at(0xCu)), result);
}

} // namespace gt::game
