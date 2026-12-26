// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x0897AAB4, 0x089AEF20 (a2 = selector, a3 = pair of object pointers): a2 != 2 returns 2; otherwise a holder is made at sp+0xC (0x081C5C34; the
// error call 0x08A5BB7C(holder_error) when it is null), each object of the pair (null: 0x08A5BB7C(object_error)) writes a string temporary through
// its virtual +0xC (sp+8 for the first, sp+4 for the second), 0x081C4C70(holder, sp+8, sp+4) combines them and both temporaries are released
// (reference-counted headers, 0x0835C804 / 0x0838142C), then the holder is (0x08A5B9EC). The two files differ only in the two error strings.
u32 object_pair_to_strings(Game &game, u32 selector, u32 pair_value, u32 holder_error, u32 object_error) {
    Frame frame(game, 0x30u);
    if (selector != 2u) return 2u;
    const u32 holder_slot = frame.at(0xCu);
    const u32 first_text = frame.at(0x8u);
    const u32 second_text = frame.at(0x4u);
    func_089C9C34(game, holder_slot);
    const u32 holder = word(game, holder_slot);
    if (holder == 0u) gt_core_null_object_check(game);
    u32 object = word(game, pair_value);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {first_text, object});
    object = word(game, pair_value + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {second_text, object});
    func_089C8C70(game, holder, first_text, second_text);
    const u32 empty = 0x08D74FD0u;
    u32 text = word(game, second_text);
    u32 header = text - 0xCu;
    bool released = false;
    if (header != empty) {
        const u32 count = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
        released = true;
    }
    (void)released;
    text = word(game, first_text);
    header = text - 0xCu;
    if (empty != header) {
        const u32 count = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    return gt_core_holder_destroy(game, holder_slot);
}

} // namespace

GT_FUNCTION(0x0897AAB4u, MUpdateContext_loadGpb, Word, (Game &game, u32, u32, u32 selector, u32 pair_value)) {
    return object_pair_to_strings(game, selector, pair_value, 0x08CA3268u, 0x08CA2F84u);
}

GT_FUNCTION(0x089AEF20u, MRenderContext_loadGpb, Word, (Game &game, u32, u32, u32 selector, u32 pair_value)) {
    return object_pair_to_strings(game, selector, pair_value, 0x08CA518Cu, 0x08CA50BCu);
}

} // namespace gt::game
