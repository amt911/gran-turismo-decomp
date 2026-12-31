// Structured rewrites of functions from 08B11A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs the constructor helper 0x08B0CE24 on the object a0 and clears its word at +0x3C; v0 keeps what the helper returned.
GT_FUNCTION(0x08B11A98u, construct_kind_nine_message_output, Void, (Game &game, Ptr<Object_08B0CE24> self)) {
    GT_FRAME(0x10u);
    clear_fields_and_records(game, self);
    put(game, self + 0x3Cu, 0u);
}

// Calls 0x08B33B30 on the object at self+0x1B4 with (a1, a1, 0, 0), then tail-calls 0x08B33E50 on it with the original a2, a3.
GT_FUNCTION(0x08B11F30u, seek_and_read_file, Void, (Game &game, Ptr<Object_08B0CE24> self, u32 first, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        seek_file_with_retry(game, self->file_handle, first, first, 0u, 0u);
    }
    read_file_with_retry(game, self->file_handle, second, third);
}

// Reads a varint from the byte stream at the word pointed to by a0, stores the new position back, and returns the number.
// Each byte is mapped through the table at 0x08C92BC0; bit 7 of the mapped byte says another digit follows.
GT_FUNCTION(0x08B12268u, read_mapped_varint, Word, (Game &game, Ptr<Object_08B12268> slot)) {
    constexpr u32 kTable = table_08C92BC0;
    Ptr<u8> cursor = slot->cursor;
    u32 mapped = u8_at(game, kTable + *cursor);
    ++cursor;
    u32 number = mapped & 0x7Fu;
    while ((mapped & 0x80u) != 0u) {
        const u32 shifted = (number + 1u) << 7;
        mapped = u8_at(game, kTable + *cursor);
        ++cursor;
        number = shifted + (mapped & 0x7Fu);
    }
    slot->cursor = cursor;
    return number;
}

// Builds a 0x40-byte record on the stack from the two tables at 0x08CB4B88 and 0x08CB4BA0, installs it on the object a0
// with 0x08B23928 (0x08CB4BC0) and 0x08B23A70 (the record's first word). Returns a0.
GT_FUNCTION(0x08B1262Cu, build_default_path, Word, (Game &game, Ptr<Object_08B1262C> self)) {
    GT_FRAME(0x60u);
    put(game, frame.at(4u), 0x40u);
    put(game, frame.at(0u), frame.at(0xCu));
    put(game, frame.at(8u), 0u);
    put8(game, frame.at(0xCu), 0u);
    const Ptr<u8> answer = get_string_or_default(game, text_08CB4B88, 0u);
    assign_bounded_string_and_terminate(game, frame.at(0u), answer);
    const Ptr<u8> answer_2 = get_string_or_default(game, text_08CB4BA0, 0u);
    append_string_to_buffer(game, frame.at(0u), answer_2);
    copy_normalized_path(game, self, text_08CB4BC0);
    append_path_components(game, self, word(game, frame.at(0u)));
    return self;
}

// Takes the handle at owner+0x10 (a1): with none, stores 0x15 at owner+4 and returns -1; otherwise, under the lock at
// 0x08D477F0, releases it through 0x08B2B800 (table 0x08D477D4), hands the object to 0x08B33A24 and, when that answers a
// value, passes it to 0x08B1830C, stores the answer at owner+4 and returns -1; else returns 0.
GT_FUNCTION(0x08B12CA8u, Class_08CD7D60_close_and_free_handle, Word, (Game &game, Ptr<Object_08B0CE24> a0, Ptr<Object_08B104F8_1> owner)) {
    GT_FRAME(0x20u);
    detach_and_release_object_2(game, a0, owner);
    const Ptr<Object_08B12CA8_handle> handle = owner->handle;
    s32 result = -1;
    if (handle == 0u) {
        owner->f4 = 0x15u;
    } else {
        const u32 object = handle->f0;
        gt_libc_page_heap_heap_lock(game, &g_file_request_mutex);
        push_node_onto_pool_free_list(game, &g_08D477D4, pointer_cast<Object_08B2B800_1>(handle));
        gt_libc_page_heap_heap_unlock(game, &g_file_request_mutex);
        owner->handle = 0u;
        const u32 answer = close_handle_with_retry(game, object);
        result = 0;
        if (answer != 0u) {
            const u32 stored = classify_status_code(game, answer);
            owner->f4 = stored;
            result = -1;
        }
    }
    return static_cast<u32>(result);
}

// Builds the code for the link at out+8 (a1 is the output record): 0x08B17A98 on the link's owner gives the aux value;
// link+0x7C == 1 builds a mode from link+0x94 and calls 0x08B33C0C(aux, mode, 0x1A4); 0 fills link+0xA8 from the virtual
// +0xAC of self (a0) and gives 0x08B33C0C(aux, 1, 0) or -1. Then 0x08B17AA8 runs, and a non-negative code goes to
// 0x08B1065C(self, out) and out+0x10, else 0x08B1830C(code) lands at out+4. Returns the code.
GT_FUNCTION(0x08B15090u, open_link_file, Word, (Game &game, u32 self, Ptr<Object_08B1065C_1> out)) {
    GT_FRAME(0xA0u);
    const Ptr<Object_08B1065C_object> link = out->f8;
    const u32 link_owner = link->link_owner;
    const u32 kind = link->kind;
    const Ptr<u8> aux = func_08B17A98(game, link_owner);
    s32 code = -1;
    if (kind == 0u) {
        call_virtual(game, self, 0xACu, {frame.at(0x40u), self, link});
        for (u32 i = 0u; i < 15u; ++i) put(game, frame.at(i * 4u), word(game, frame.at(0x40u + i * 4u)));
        for (u32 i = 0u; i < 15u; ++i) link->args[i] = word(game, frame.at(i * 4u));
        if (link->args[0u] == 0u) code = static_cast<s32>(open_tracked_file(game, aux, 1u, 0u));
    } else if (kind == 1u) {
        const u32 flags = link->flags;
        u32 mode = (flags & 0x2u) != 0u ? 3u : 2u;
        if ((flags & 0x1u) != 0u) mode |= 0x200u;
        if ((flags & 0x4u) != 0u) mode |= 0x400u;
        if ((flags & 0x8u) != 0u) mode |= 0x100u;
        if ((flags & 0x10u) != 0u) mode |= 0x800u;
        code = static_cast<s32>(open_tracked_file(game, aux, mode, 0x1A4u));
    }
    func_08B17AA8(game, link_owner);
    if (code >= 0) {
        set_singleton_if_flagged(game, self, out);
        out->cell = static_cast<u32>(code);
    } else {
        const u32 stored = classify_status_code(game, static_cast<u32>(code));
        out->f4 = stored;
    }
    return static_cast<u32>(code);
}

// Fills the 0x3C-byte block at sp+0x40 with 0x08B1837C(0x08B17A98(holder->+0x50)), copies it to sp and into the output
// a0, and finishes the handle at holder (a2) with 0x08B17AA8. a1 is passed on to 0x08B0CE58; returns the output.
GT_FUNCTION(0x08B15268u, get_file_info, Word, (Game &game, Ptr<Object_08B15268> out, u32 first, Ptr<Object_08B15268_2> holder)) {
    GT_FRAME(0x90u);
    const u32 handle = holder->handle;
    reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(out));
    const Ptr<u8> value = func_08B17A98(game, handle);
    read_file_info(game, frame.at(0x40u), value);
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(game, frame.at(0x30u + offset), word(game, frame.at(0x70u + offset)));
    for (u32 row = 0u; row != 0x30u; row += 0x10u) {
        const u32 word0 = word(game, frame.at(row));
        const u32 word1 = word(game, frame.at(row + 4u));
        const u32 word2 = word(game, frame.at(row + 8u));
        const u32 word3 = word(game, frame.at(row + 0xCu));
        put(game, out + row, word0);
        put(game, out + row + 4u, word1);
        put(game, out + row + 8u, word2);
        put(game, out + row + 0xCu, word3);
    }
    const u32 tail8 = word(game, frame.at(0x38u));
    const u32 tail0 = word(game, frame.at(0x30u));
    const u32 tail4 = word(game, frame.at(0x34u));
    out->f38 = tail8;
    out->f30 = tail0;
    out->tail4 = tail4;
    func_08B17AA8(game, handle);
    return out;
}

// Runs the base constructor 0x08B0C304 on self (a0) and sets its +0x18 vtable word to 0x08B15FC0 and +0x1C to 0.
GT_FUNCTION(0x08B15988u, Class_08CD9070_construct, Word, (Game &game, Ptr<Object_08B15934> self)) {
    GT_FRAME(0x10u);
    Class_08CD7B68_construct(game, pointer_cast<Object_08B0C23C>(self));
    self->f18 = 0x08B15FC0u;
    self->f1C = 0u;
    return 0x08B15FC0u;
}

// Runs 0x08B0DF38 on self (a0), constructs the member at self+0xF8 with 0x08B15988, then tail-calls 0x08B15A6C(self).
GT_FUNCTION(0x08B15A98u, Class_08CD9088_reset_request_and_members, Word, (Game &game, Ptr<Object_08B159BC> self)) {
    {
        GT_FRAME(0x10u);
        reset_request(game, pointer_cast<Object_08B0DF38>(self));
        Class_08CD9070_construct(game, address_of(self->fF8));
    }
    return init_pointer_and_callbacks_2(game, self);
}

// Runs 0x08B0E008 on self (a0), writes the vtable 0x08CD9088 at self+0, then tail-calls 0x08B15C30(self+0xF8).
GT_FUNCTION(0x08B15C84u, Class_08CD9088_construct, Void, (Game &game, Ptr<Object_08B159BC> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD7C38_construct(game, pointer_cast<Object_08B0DC34>(self));
        self->method_table = pointer_cast<Object_08B159BC_0>(methods_08CD9088);
    }
    Class_08CD9070_construct_3(game, address_of(self->fF8));
}

} // namespace gt::game
