// Functions that share the helpers of this file.
#include "gt/types/08A1.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helper: copy a constant pair into the frame slot and register it through the selected class.
static u32 register_constant_080(Game &game, u32 function, u32 object, u32 name, u32 copy, u32 parent, u32 constant) {
    const u32 low = word(game, constant);
    const u32 high = word(game, constant + 4u);
    put(game, copy, low);
    put(game, copy + 4u, high);
    low_word_before(game, constant);
    if (function == 0x08C0ECD0u) return func_08C0ECD0(game, object, name, copy);
    if (function == 0x08C0EE7Cu) return func_08C0EE7C(game, object, name, copy);
    return func_08C0EF64(game, object, name, copy);
}

} // namespace

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and one entry under it.
GT_FUNCTION(0x089FC944u, func_089FC944, Word, (Game &game, u32 initialize, u32 priority)) {
    Frame frame(game, 0x20u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF5B74u, 0x08CA8720u, 0x6Cu, 0x089FC8D0u, 0x089FD2B4u, 0x089FC8F4u);
    func_0897D534(game, 0x08CF5B64u, 0x08CA8720u, 0x089FD478u, 0x089FD434u);
    return register_constant_080(game, 0x08C0ECD0u, 0x08CF5B90u, 0x08CA8730u, frame.at(0u), 0x08CF5B64u, 0x08C8DAFCu);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and two entries under it.
GT_FUNCTION(0x089FE61Cu, func_089FE61C, Word, (Game &game, u32 initialize, u32 priority)) {
    Frame frame(game, 0x20u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF5BF4u, 0x08CA88BCu, 0x140u, 0x089FE428u, 0x089FEAD8u, 0x089FE44Cu);
    func_0897D534(game, 0x08CF5BE4u, 0x08CA88BCu, 0x089FEC9Cu, 0x089FEC58u);
    register_constant_080(game, 0x08C0EE7Cu, 0x08CF5C20u, 0x08CA88C4u, frame.at(8u), 0x08CF5BE4u, 0x08C8DB44u);
    return register_constant_080(game, 0x08C0EE7Cu, 0x08CF5C10u, 0x08CA88D0u, frame.at(0u), 0x08CF5BE4u, 0x08C8DB3Cu);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and three entries under it.
GT_FUNCTION(0x089FF260u, func_089FF260, Word, (Game &game, u32 initialize, u32 priority)) {
    Frame frame(game, 0x30u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF5C5Cu, 0x08CA89B0u, 0x9Cu, 0x089FF13Cu, 0x08A001C8u, 0x089FF160u);
    func_0897D534(game, 0x08CF5C4Cu, 0x08CA89B0u, 0x089FFFF0u, 0x089FFFACu);
    register_constant_080(game, 0x08C0EF64u, 0x08CF5C98u, 0x08CA89C0u, frame.at(0x10u), 0x08CF5C4Cu, 0x08C8DB6Cu);
    register_constant_080(game, 0x08C0EF64u, 0x08CF5C88u, 0x08CA89CCu, frame.at(8u), 0x08CF5C4Cu, 0x08C8DB64u);
    return register_constant_080(game, 0x08C0EF64u, 0x08CF5C78u, 0x08CA89D8u, frame.at(0u), 0x08CF5C4Cu, 0x08C8DB5Cu);
}

// out = holder to assign, which = selector 1 or 2, source = array of object pointers. Selector 1 builds one value from
// source[0], selector 2 from source[0] and source[1] (virtual slot 0xC into temporaries, 0x08A4D2D4, 0x08A97A6C,
// assigned to out), then releases the temporaries; v0 = last release answer (2 for other selectors).
GT_FUNCTION(0x08A1F5D4u, MAX_LAPTIME1000_LoadLatinFont, Void, (Game &game, u32 out, u32 which, Ptr<Object_08A1F5D4_2> source)) {
    Frame frame(game, 0x30u);
    const auto fetch = [&](u32 pointer, u32 slot) {
        if (pointer == 0u) {
            gt_core_null_object_check(game);
            return false;
        }
        call_virtual(game, pointer, 0xCu, {slot, pointer});
        return true;
    };
    if (which == 1u) {
        if (!fetch(source->f0, frame.at(0xCu))) return;
        const u32 built = func_08A4D2D4(game, word(game, 0x08CF68E8u), word(game, frame.at(0xCu)), 0u);
        adhoc_new_bool_object(game, frame.at(8u), built);
        const u32 held = word(game, frame.at(8u));
        if (out != frame.at(8u)) gt_core_holder_reset(game, out, held);
        gt_core_holder_destroy(game, frame.at(8u));
        const u32 pointer = word(game, frame.at(0xCu));
        const u32 block = pointer - 0xCu;
        if (block == 0x08D74FD0u) return;
        const u32 freed = func_08B60804(game, pointer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(freed) > 0) return;
        func_08B8542C(game, block);
        return;
    }
    if (which != 2u) return;
    if (!fetch(source->f0, frame.at(0xCu))) return;
    if (!fetch(source->f4, frame.at(0x10u))) return;
    const u32 built = func_08A4D2D4(game, word(game, 0x08CF68E8u), word(game, frame.at(0xCu)), word(game, frame.at(0x10u)));
    adhoc_new_bool_object(game, frame.at(4u), built);
    const u32 held = word(game, frame.at(4u));
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, held);
    gt_core_holder_destroy(game, frame.at(4u));
    u32 pointer = word(game, frame.at(0x10u));
    u32 last = 0x08D74FD0u;
    if (pointer - 0xCu != 0x08D74FD0u) {
        last = func_08B60804(game, pointer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(last) <= 0) func_08B8542C(game, pointer - 0xCu);
    }
    pointer = word(game, frame.at(0xCu));
    const u32 block = pointer - 0xCu;
    if (block == 0x08D74FD0u) return;
    const u32 freed = func_08B60804(game, pointer - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(freed) > 0) return;
    func_08B8542C(game, block);
}

} // namespace gt::game
