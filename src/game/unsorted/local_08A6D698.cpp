// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 chars, u32 allocator) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    const s32 old = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
    if (old > 0) return;
    String_free_block(game, rep);
}

} // namespace

GT_FUNCTION(0x08A6D698u, remove_substring, Void, (Game &game, Ptr<Object_08A6D698> self, u32 holder, u32, Ptr<Object_08A6D698_3> argument_value)) {
    constexpr u32 kRangeText = text_08CB0740;
    GT_FRAME(0x30u);
    const Ptr<Object_08B8D750> text = address_of(self->text);
    Ptr<Object_08A6D698_object> object = argument_value->f0;
    if (object == 0u) gt_core_null_object_check(game);
    {
        u32 out = frame.at(0xCu);
        const Ptr<Object_08A6D698_table> table = object->f0;
        const u32 slot = table->method_slot;
        call_address(game, slot, {out, object});
    }
    u32 needle = word(game, frame.at(0xCu));
    const s32 position = static_cast<s32>(find_substring_2(game, text, needle, 0u, word(game, needle - 0xCu)));
    release(game, word(game, frame.at(0xCu)), frame.at(1u));  // read again after the search
    bool erased = false;
    if (position != -1) {
        object = argument_value->f0;
        if (object == 0u) gt_core_null_object_check(game);
        {
            u32 out = frame.at(4u);
            const Ptr<Object_08A6D698_table> table = object->f0;
            const u32 slot = table->method_slot;
            call_address(game, slot, {out, object});
        }
        const u32 size = word(game, text->f0 - 0xCu);
        const u32 needle_size = word(game, word(game, frame.at(4u)) - 0xCu);
        if (size < static_cast<u32>(position)) {
            func_08B5AEDC(game, kRangeText);
            return;
        }
        const u32 rest = size - static_cast<u32>(position);
        mutate_string_gap(game, pointer_cast<Object_08B8634C>(text), static_cast<u32>(position), needle_size < rest ? needle_size : rest, 0u);
        erased = true;
    }
    GT_LOCAL(u32, local, 8u);
    StringObject_make(game, &local, pointer_cast<u32>(text));
    if (holder != address_of(local)) gt_core_holder_reset(game, holder, local);
    gt_core_holder_destroy(game, &local);
    if (erased) release(game, word(game, frame.at(4u)), frame.at(0u));
}

} // namespace gt::game
