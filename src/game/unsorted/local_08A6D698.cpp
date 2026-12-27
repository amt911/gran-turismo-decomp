// Functions that share the helpers of this file.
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
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    const s32 old = static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu));
    if (old > 0) return;
    func_08B8542C(game, rep);
}

} // namespace

GT_FUNCTION(0x08A6D698u, func_08A6D698, Void, (Game &game, Ptr<Object_08A6D698> self, u32 holder, u32, Ptr<Object_08A6D698_3> argument_value)) {
    constexpr u32 kRangeText = 0x08CB0740u;
    Frame frame(game, 0x30u);
    const Ptr<Object_08B8D750> text = address_of(self->f14);
    Ptr<Object_08A6D698_object> object = argument_value->f0;
    if (object == 0u) gt_core_null_object_check(game);
    {
        u32 out = frame.at(0xCu);
        const Ptr<Object_08A6D698_table> table = object->f0;
        const u32 slot = table->fC;
        call_address(game, slot, {out, object});
    }
    u32 needle = word(game, frame.at(0xCu));
    const s32 position = static_cast<s32>(func_08B8D750(game, text, needle, 0u, word(game, needle - 0xCu)));
    release(game, word(game, frame.at(0xCu)), frame.at(1u));  // read again after the search
    bool erased = false;
    if (position != -1) {
        object = argument_value->f0;
        if (object == 0u) gt_core_null_object_check(game);
        {
            u32 out = frame.at(4u);
            const Ptr<Object_08A6D698_table> table = object->f0;
            const u32 slot = table->fC;
            call_address(game, slot, {out, object});
        }
        const u32 size = word(game, text->f0 - 0xCu);
        const u32 needle_size = word(game, word(game, frame.at(4u)) - 0xCu);
        if (size < static_cast<u32>(position)) {
            func_08B5AEDC(game, kRangeText);
            return;
        }
        const u32 rest = size - static_cast<u32>(position);
        func_08B8634C(game, pointer_cast<Object_08B8634C>(text), static_cast<u32>(position), needle_size < rest ? needle_size : rest, 0u);
        erased = true;
    }
    const u32 local = frame.at(8u);
    func_08A6D2D4(game, local, pointer_cast<Object_08808608>(text));
    if (holder != local) gt_core_holder_reset(game, holder, word(game, local));
    gt_core_holder_destroy(game, local);
    if (erased) release(game, word(game, frame.at(4u)), frame.at(0u));
}

} // namespace gt::game
