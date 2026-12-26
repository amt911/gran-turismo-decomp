// Functions that share the helpers of this file.
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_slot(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    low_word_before(game, table); return call_address(game, function, arguments).v0;
}

} // namespace

// 0x08A43958 (a0 = the output, a1 = the first input object, a2 = the second input object's holder): three cleanup
// paths chosen by the first input: with `word(a2)` set, 0x08A40AD0(output) is asked through 0x08A76F20(word(a2), .)
// and a non-zero answer takes the first path (the first input's virtual slot 0xC fills sp+0x18, 0x08A40E90 fills
// sp+0x14 from a2, 0x08A42F54(output, sp+0x18, sp+0x14) and 0x08A5B9EC drops sp+0x14); a zero answer takes the second
// (both inputs' slot 0xC fill sp+0x10 / sp+0xC, 0x08A436A0(output, sp+0x10, sp+0xC) and both are released); with
// word(a2) clear the third runs (the first input's slot 0xC fills sp+8, 0x08A40C14(sp+4, 0x08CF6ED8),
// 0x08A42F54(output, sp+8, sp+4) and 0x08A5B9EC drops sp+4). Each filled handle is then released inline: a block whose
// header sits 0xC below it and is not the 0x08D74FD0 sentinel has its count at -4 lowered through 0x08B60804 and is
// destroyed by 0x08B8542C when that reaches zero. v0 is the last answer on every exit (0x08D74FD0 on the two paths
// that load it before the first release).
GT_FUNCTION(0x08A43958u, func_08A43958, Void, (Game &game, u32 output, u32 first_input, u32 second_holder)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    // The inline release: v0 is left as the last call left it (or as it was, on the sentinel path).
    const auto release = [&](u32 held, u32 flag) {
        if (held - 0x0Cu == 0x08D74FD0u) return;
        const u32 count = func_08B60804(game, held - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, held - 0x0Cu);
    };
    // `word(a2)` is read once, before the first call (the original keeps it in s0).
    const u32 second_word = word(game, second_holder);
    if (second_word != 0u) {
        const u32 remembered = func_08A40AD0(game);
        const u32 asked = gt_game_isInstanceOf(game, second_word, remembered);
        const u32 source = word(game, first_input);
        if (asked != 0u) {
            if (source == 0u) gt_core_null_object_check(game);
            call_slot(game, source, 0x0Cu, {sp + 0x18u, source});
            func_08A40E90(game, sp + 0x14u, second_holder);
            func_08A42F54(game, output, sp + 0x18u, sp + 0x14u);
            gt_core_holder_destroy(game, sp + 0x14u);
            release(word(game, sp + 0x18u), sp + 3u);
        } else {
            if (source == 0u) gt_core_null_object_check(game);
            call_virtual(game, source, 0x0Cu, {sp + 0x10u, source});
            const u32 second = word(game, second_holder);
            if (second == 0u) gt_core_null_object_check(game);
            call_virtual(game, second, 0x0Cu, {sp + 0x0Cu, second});
            func_08A436A0(game, output, sp + 0x10u, sp + 0x0Cu);
            // 0x08A43AA8 `lui v0, 0xA` sets only the sentinel's high half (0x08D70000); 0x08A43AAC writes the full
            // sentinel into s1, not v0. So v0 is this high half on every exit that no release call overwrites.
            release(word(game, sp + 0x0Cu), sp + 2u);
            release(word(game, sp + 0x10u), sp + 1u);
        }
    } else {
        const u32 source = word(game, first_input);
        if (source == 0u) gt_core_null_object_check(game);
        call_slot(game, source, 0x0Cu, {sp + 8u, source});
        func_08A40C14(game, sp + 4u, 0x08CF6ED8u);
        func_08A42F54(game, output, sp + 8u, sp + 4u);
        gt_core_holder_destroy(game, sp + 4u);
        release(word(game, sp + 8u), sp);
    }
}

} // namespace gt::game
