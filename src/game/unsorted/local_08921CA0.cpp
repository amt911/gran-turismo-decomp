// Functions that share the helpers of this file.
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A destructor of an object that owns a reference-counted buffer at `self + buffer_slot` (the body starts 0xC in front of the
// pointer, the shared empty body is `empty`): set the first vtable, drop one reference (`0x08B60804(buffer - 4, -1)`), release
// the body through `release(body, frame)` when the count was not positive, then set the second vtable.
u32 release_counted_buffer(Game &game, u32 self, u32 vtable_before, u32 buffer_slot, u32 empty, u32 release, u32 vtable_after) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const u32 buffer = word(game, self + buffer_slot);
    const u32 body = buffer - 0xCu;
    put(game, self, vtable_before);
    if (body != empty) {
        const u32 references = func_08B60804(game, buffer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) call_address(game, release, {body, frame.at(0u)});
    }
    result = vtable_after;
    put(game, self, vtable_after);
    return result;
}

// Destructor body: set the first vtable, call the pointer-to-member at self + 8 / + 0xC / + 0x10 (low bit = virtual: the
// function comes from the vtable of the adjusted object), set the final vtable.
void call_member_then_reset(Game &game, u32 self, u32 vtable_before, u32 vtable_after) {
    u32 kept_v1 = 0u;
    {
        GT_FRAME(0x10u);
        const u32 packed = word(game, self + 0x10u);
        put(game, self, vtable_before);
        const u32 adjust = static_cast<u32>(static_cast<s32>(packed) >> 1);
        const u32 base = word(game, self + 8u);
        const u32 object = base + adjust;
        u32 target;
        if ((packed & 1u) != 0u) {
            kept_v1 = word(game, self + 0xCu);
            target = word(game, word(game, object) + kept_v1);
        } else {
            target = word(game, self + 0xCu);
        }
        call_pointer(game, target, {object});
        put(game, self, vtable_after);
    }
    func_08B64654(game, self);
}

void copy_record(Runtime &rt, u32 base, u32 record) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(rt, base + offset, word(rt, record + offset));
}

} // namespace

// Stores the record that 0x08921AF0 fills (two vectors) at this + 0x220 (helper fill_record_at).
GT_FUNCTION(0x08921CA0u, func_08921CA0, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08921AF0, record, 0u);
    func_08921AF0(game, &record, self, source);
    copy_record(game, self + 0x220u, address_of(record));
}

// Stores the record that 0x08921AF0 fills (two vectors) at this + 0x200 (helper fill_record_at).
GT_FUNCTION(0x08921DACu, func_08921DAC, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08921AF0, record, 0u);
    func_08921AF0(game, &record, self, source);
    copy_record(game, self + 0x200u, address_of(record));
}

GT_FUNCTION(0x08A66604u, func_08A66604, Word, (Game &game, Ptr<Object_08A61740> self)) {
    return release_counted_buffer(game, self, 0x08CD2D18u, 8u, 0x08D74FD0u, 0x08B8542Cu, 0x08CD3638u);
}

GT_FUNCTION(0x08A6732Cu, func_08A6732C, Word, (Game &game, Ptr<Object_08A61800> self)) {
    return release_counted_buffer(game, self, 0x08CD2EA8u, 8u, 0x08D74FD0u, 0x08B8542Cu, 0x08CD3638u);
}

GT_FUNCTION(0x08BBD66Cu, func_08BBD66C, Void, (Game &game, Ptr<Object_08BBD5F8> self)) {
    call_member_then_reset(game, self, 0x08CC52D0u, 0x08CC52E0u);
}

GT_FUNCTION(0x08BC39C8u, func_08BC39C8, Word, (Game &game, Ptr<Object_08BBE3D0> self)) {
    return release_counted_buffer(game, self, 0x08CC4F50u, 4u, 0x08D77498u, 0x08C74884u, 0x08CBFF70u);
}

GT_FUNCTION(0x08BC3B48u, func_08BC3B48, Word, (Game &game, Ptr<Object_08BBDC2C> self)) {
    return release_counted_buffer(game, self, 0x08CC4F08u, 4u, 0x08D75298u, 0x08B93554u, 0x08CBFF70u);
}

GT_FUNCTION(0x08BCF8E0u, func_08BCF8E0, Void, (Game &game, u32 self)) {
    call_member_then_reset(game, self, 0x08CC53F8u, 0x08CC52E0u);
}

GT_FUNCTION(0x08BD60C8u, func_08BD60C8, Void, (Game &game, Ptr<Object_08BD6054> self)) {
    call_member_then_reset(game, self, 0x08CC55F8u, 0x08CC52E0u);
}

} // namespace gt::game
