// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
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
        const u32 references = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) call_address(game, release, {body, frame.at(0u)});
    }
    result = vtable_after;
    put(game, self, vtable_after);
    return result;
}

// Destructor body: set the first vtable, call the pointer-to-member at self + 8 / + 0xC / + 0x10 (low bit = virtual: the
// function comes from the vtable of the adjusted object), set the final vtable.
void call_member_then_reset(Game &game, u32 self, u32 vtable_before, u32 vtable_after) {
    u32 vtable_offset = 0u;
    {
        GT_FRAME(0x10u);
        const u32 packed = word(game, self + 0x10u);
        put(game, self, vtable_before);
        const u32 adjust = static_cast<u32>(static_cast<s32>(packed) >> 1);
        const u32 base = word(game, self + 8u);
        const u32 object = base + adjust;
        u32 target;
        if ((packed & 1u) != 0u) {
            vtable_offset = word(game, self + 0xCu);
            target = word(game, word(game, object) + vtable_offset);
        } else {
            target = word(game, self + 0xCu);
        }
        call_pointer(game, target, {object});
        put(game, self, vtable_after);
    }
    operator_delete(game, self);
}

void copy_record(Game &game, u32 base, u32 record) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, base + offset, word(game, record + offset));
}

} // namespace

// Stores the record that 0x08921AF0 fills (two vectors) at this + 0x220 (helper fill_record_at).
GT_FUNCTION(0x08921CA0u, update_second_view_record, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08921AF0, record, 0u);
    fill_view_record(game, &record, self, source);
    copy_record(game, self + 0x220u, address_of(record));
}

// Stores the record that 0x08921AF0 fills (two vectors) at this + 0x200 (helper fill_record_at).
GT_FUNCTION(0x08921DACu, update_first_view_record, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08921AF0, record, 0u);
    fill_view_record(game, &record, self, source);
    copy_record(game, self + 0x200u, address_of(record));
}

GT_FUNCTION(0x08A66604u, Class_08CD2D18_destroy, Word, (Game &game, Ptr<Object_08A61740> self)) {
    return release_counted_buffer(game, self, methods_08CD2D18, 8u, &g_empty_string_sentinel, 0x08B8542Cu, methods_08CD3638);
}

GT_FUNCTION(0x08A6732Cu, Class_08CD2EA8_destroy, Word, (Game &game, Ptr<Object_08A61800> self)) {
    return release_counted_buffer(game, self, methods_08CD2EA8, 8u, &g_empty_string_sentinel, 0x08B8542Cu, methods_08CD3638);
}

GT_FUNCTION(0x08BBD66Cu, Class_08CC52D0_destroy_and_free, Void, (Game &game, Ptr<Object_08BBD5F8> self)) {
    call_member_then_reset(game, self, methods_08CC52D0, methods_08CC52E0);
}

GT_FUNCTION(0x08BC39C8u, Class_08CC4F50_destroy, Word, (Game &game, Ptr<Object_08BBE3D0> self)) {
    return release_counted_buffer(game, self, methods_08CC4F50, 4u, &g_empty_string_rep, 0x08C74884u, methods_08CBFF70);
}

GT_FUNCTION(0x08BC3B48u, Class_08CC4F08_destroy, Word, (Game &game, Ptr<Object_08BBDC2C> self)) {
    return release_counted_buffer(game, self, methods_08CC4F08, 4u, data_shared_empty_cell, 0x08B93554u, methods_08CBFF70);
}

GT_FUNCTION(0x08BCF8E0u, Class_08CC53F8_destroy_and_free, Void, (Game &game, u32 self)) {
    call_member_then_reset(game, self, methods_08CC53F8, methods_08CC52E0);
}

GT_FUNCTION(0x08BD60C8u, Class_08CC55F8_destroy_and_free, Void, (Game &game, Ptr<Object_08BD6054> self)) {
    call_member_then_reset(game, self, methods_08CC55F8, methods_08CC52E0);
}

} // namespace gt::game
