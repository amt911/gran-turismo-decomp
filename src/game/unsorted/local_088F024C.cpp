// Functions that share the helpers of this file.
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Member-function-pointer call shared by the functions below: resolves the member pointer at self + 0x14 / +0x18 against
// the holder's object, calls it, then tail-calls the member pointer at self + adjust_offset / pointer_offset with the
// call's result as receiver and the float argument converted by func_08B8C5D4.
u32 ptmf_call_float(Game &game, u32 self, u32 holder, u32 argument, u32 adjust_offset, u32 pointer_offset) {
    GT_FRAME(0x10u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 object = word(game, holder);
    const u32 function = word(game, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    u32 callee = function;
    if ((adjust & 1u) != 0u) callee = word(game, word(game, receiver) + function);
    const u32 result = call_pointer(game, callee, {receiver, object, function, adjust}).v0;
    const u32 second = word(game, self + adjust_offset);
    const u32 base = result + static_cast<u32>(static_cast<s32>(second) >> 1);
    u32 target;
    if ((second & 1u) != 0u) {
        const u32 slot = word(game, self + pointer_offset);
        target = word(game, word(game, base) + slot);
    } else {
        target = word(game, self + pointer_offset);
    }
    const float scale = func_08B8C5D4(game, argument);
    frame.close();
    return call_address(game, target, {base}, {scale}).v0;  // the original jumps with the pointer in t9: v0 is what the call before left
}

} // namespace

// Table row flag check: the words at self+4..+0x1C, the byte at self+0x24 and the word at self+0xE8 must be set, then
// is_busy must answer 0 and func_088DAA84 non-zero; the (row, column) key selects entries at table+row*84+4.
// A valid key returns early; otherwise clear_elements counts 8-byte entries and update_element_by_threshold receives each one.
GT_FUNCTION(0x088F024Cu, Class_08CC3A50_clear_row_entries_by_key, Void, (Game &game, Ptr<Object_088DB5CC_1> self, Ptr<Object_088F024C_1> key)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08865F04_2> handle = self->record_list.vehicle;
    if (handle == 0u) return;
    const Ptr<Object_088F024C_1> fields = address_of(self->record_list);
    if (fields->watcher == 0u) return;
    if (fields->f8 == 0u) return;
    if (fields->fC == 0u) return;
    if (fields->table == 0u) return;
    if (fields->part == 0u) return;
    if (fields->f18 == 0u) return;
    if (self->list.f0 == 0u) return;
    if (self->flags == 0u) return;
    if (is_busy(game, handle) != 0u) return;
    if (func_088DAA84(game, handle) == 0u) return;
    const Ptr<Object_088EFA1C_pairs> table = word(game, self + 0xCCu);
    const s32 row = static_cast<s32>(key->vehicle);
    const s32 column = static_cast<s32>(key->watcher);
    const s32 rows = static_cast<s32>(table->count);
    if (row < 0) return;
    if (row >= rows) return;
    if (column >= 0 && column < rows) return;
    const Ptr<s8> flag_address = word(game, self + 0xD4u) + static_cast<u32>(row);
    const s32 flag = *flag_address;
    if (flag == 0) return;
    const u32 row_bytes = static_cast<u32>(row) * 12u;
    const u32 row_offset = (row_bytes << 3) - row_bytes;
    const Ptr<Object_088F1268> table_base = table->records;
    const u32 count = clear_elements(game, table_base + row_offset, static_cast<u32>(row), static_cast<u32>(flag), address_of(self->record_list), key);
    if (count == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        const Ptr<Object_088F1268> base = word(game, word(game, self + 0xCCu));
        const Ptr<Object_088F024C_element> element = base + row_offset + 4u + index * 8u;
        update_element_by_threshold(game, self, element->f4, element->f0, static_cast<u32>(row));
    }
}

// Member-function-pointer call on self with holder and argument, then a float tail call (see ptmf_call_float).
GT_FUNCTION(0x08BEB08Cu, Class_08CCDCD8_call_member_returning_float, Word, (Game &game, Ptr<Object_08BEB08C> self, u32 holder, u32 argument)) {
    return ptmf_call_float(game, self, holder, argument, 0x28u, 0x24u);
}

// Member-function-pointer call on self with holder and argument, then a float tail call (see ptmf_call_float).
GT_FUNCTION(0x08C03BF4u, Class_08CCF3B0_call_member_then_float, Word, (Game &game, Ptr<Object_08BEB08C> self, u32 holder, u32 argument)) {
    return ptmf_call_float(game, self, holder, argument, 0x28u, 0x24u);
}

// Member-function-pointer call on self with holder and argument, then a float tail call (see ptmf_call_float).
GT_FUNCTION(0x08C0BA00u, Class_08CCFC48_call_member_then_float, Word, (Game &game, Ptr<Object_08BEB08C> self, u32 holder, u32 argument)) {
    return ptmf_call_float(game, self, holder, argument, 0x20u, 0x1Cu);
}

} // namespace gt::game
