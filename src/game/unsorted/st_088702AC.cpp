// Structured rewrites of functions from 088702AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088702AC {

using namespace gt::game::structured;

namespace {

// Releases the reference to a temporary string (data pointer; its header is 12 bytes below) unless it is the empty one.
static void release_text_r46(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header != data_shared_empty_cell && signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, scratch});
    }
}

// Copies three floats, reading all of them before the first store.
static void copy_vector_r46(Runtime &rt, u32 to, u32 from) {
    const float z = float_at(rt, from + 8u);
    const float y = float_at(rt, from + 4u);
    const float x = float_at(rt, from);
    put_float(rt, to, x);
    put_float(rt, to + 8u, z);
    put_float(rt, to + 4u, y);
}

} // namespace

} // namespace st_088702AC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088702AC;

// With flag (a1) zero, calls virtual slot 0x2C of the child at self[0xC][0x80] and clears it; with a non-null `object`
// (a2), stores the result of its virtual slot 0x18 into that slot, sets the child up and tail-calls its virtual slot 0x28.
GT_FUNCTION(0x088702ACu, Class_08CBF948_replace_child, Void, (Game &game, Ptr<Object_08870210> self, u32 flag, u32 object)) {
    Ptr<Object_08870218_child> last_child = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        if (flag != 0u) return;
        const Ptr<Object_08870218_child> current = self->owner->child;
        if (current != 0u) {
            call_virtual(game, current, 0x2Cu, {current});
            const Ptr<Object_0886CBE8_1> owner = self->owner;
            owner->child = 0u;
        }
        if (object == 0u) return;
        const Ptr<Object_0886CBE8_1> holder = self->owner;
        const Ptr<Object_08870218_child> created = call_virtual(game, object, 0x18u, {object}).v0;
        holder->child = created;
        const Ptr<Object_0886CBE8_1> owner = self->owner;
        const Ptr<Object_08870218_child> child = owner->child;
        if (child == 0u) return;
        const Ptr<Object_088702AC_table> table = child->table;
        const u32 attach = table->attach_method;
        const u32 service = get_offset_table_value(game, 0xDu);
        call_address(game, attach, {child, service});
        const Ptr<Object_08870218_child> attached = self->owner->child;
        call_virtual(game, attached, 0x14u, {attached, self});
        const Ptr<Object_0886CBE8_1> parent = self->owner;
        const Ptr<Object_08870218_child> named = parent->child;
        call_virtual(game, named, 0x18u, {named, 0x08B964C4u, parent});
        last_child = self->owner->child;
    }
    const Ptr<Object_088702AC_table> table = last_child->table;
    call_address(game, table->f28, {last_child});
}

// Sets the name (`handle`, a1) and the byte (byte_word) of the record at object[0xC], rebuilds it (0x08B4E648) and applies the
// 3 floats at `rotation` (t0) and the 3 floats copied to record+0x70 from `position` (a3). With a null handle it copies
// the name at record+0x88 into a temporary and releases it.
GT_FUNCTION(0x088708E8u, set_name_and_transform, Void, (Game &game, Ptr<Object_0886AAA4_1> object, Ptr<u8> handle, u32 byte_word, Ptr<Vector3> position, Ptr<Vector3> rotation)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x30u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x2Cu}, {16u, 0x10u}});
    constexpr u32 kEmptyText = data_shared_empty_cell;
    if (handle != 0u) {
        const Ptr<Object_088737EC> record = pointer_cast<Object_088737EC>(object->target);
        const u32 length = gt_libc_strlen(game, handle);
        assign_chars_2(game, record + 0x88u, handle, length);
        put8(game, object->target + 0x8Cu, byte);
        func_08B4E648(game, object->target + 0x40u);
        if (rotation != 0u) {
            build_rotation_y(game, object->target + 0x40u, rotation->y);
            rotate_about_z(game, object->target + 0x40u, rotation->z);
            rotate_about_x(game, object->target + 0x40u, rotation->x);
        }
        if (position != 0u) {
            const Ptr<Object_088737EC> for_x = pointer_cast<Object_088737EC>(object->target);
            put_float(game, for_x + 0x70u, position->x);
            const float y = position->y;
            const Ptr<Object_088737EC> for_y = pointer_cast<Object_088737EC>(object->target);
            put_float(game, for_y + 0x74u, y);
            const Ptr<Object_088737EC> for_z = pointer_cast<Object_088737EC>(object->target);
            put_float(game, for_z + 0x78u, position->z);
        }
        return;
    }
    const u32 temporary = frame.at(4u);
    put(game, temporary, kEmptyText + 0xCu);
    swap_string_data(game, temporary, object->target + 0x88u);
    const u32 data = word(game, temporary);
    release_text_r46(game.rt, game.ctx, data, frame.at(0u));
}

// Releases the shared blocks at object+0x18 and object+0x10 (a0): each drops its count at +4 (calling virtual slot 8
// when it was 1) and then its count at +8 (calling virtual slot 0xC when it was 1); the last one is tail-called.
GT_FUNCTION(0x08873EA0u, release_two_shared_pointers, Void, (Game &game, Ptr<Object_08873EA0> object)) {
    Ptr<Object_08873EA0_block> block = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        release_block(game, object->block_id);
        block = object->block;
        if (block == 0u) return;
        if (!count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_08873EA0_table> table = block->method_table;
    call_address(game, table->method_pointer, {block});
}

// Object method (a0 = object): formats a temporary string, finds the record for it under 0x08CA0088 when the parsed
// count at frame +0x10 is positive, converts it and passes it on with the parsed value; releases the temporary.
GT_FUNCTION(0x0887894Cu, set_value_by_handle_from_command, Void, (Game &game, Ptr<Object_088756F0> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08AB85F0, text, 8u);
    Tokenizer_start(game, &text, source);
    read_values_from_tokens(game, self, &local_4, pointer_cast<Object_088755E4_2>(&text), 1u);
    const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    if (signed_of(text.count) > 0) {
        const u32 found = find_by_name_and_qualifier(game, self, text_08CA0088, name);
        if (found != 0u) {
            const Ptr<Object_08881C38> converted = get_child(game, found, 2u);
            if (converted != 0u) set_value_by_handle(game, converted, local_4);
        }
    }
    const u32 data = text.f0;
    release_text_r46(game.rt, game.ctx, data, frame.at(0u));
}

// Object method (a0 = object): formats a temporary string with the parsed floats, adds a record when the parsed
// count at frame +0x18 is at least 3 and calls the node's setter; releases the temporary.
GT_FUNCTION(0x08879720u, set_node_rotation_from_text, Void, (Game &game, Ptr<Object_088756F0> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float[3], local_4, 4u);
    GT_LOCAL(Object_08AB85F0, text, 0x10u);
    Tokenizer_start(game, &text, source);
    parse_float_list(game, self, &local_4[0], pointer_cast<Object_088755E4_2>(&text), 3u);
    const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    if (signed_of(text.count) >= 3) {
        const u32 made = find_by_name_and_qualifier(game, self, 0u, name);
        if (made != 0u) {
            const u32 entry = get_child(game, made, 4u);
            const u32 node = cast_to_static_type_2(game, entry);
            if (node != 0u) {
                set_rotation_from_angles(game, node, local_4[0], local_4[1], local_4[2]);
            }
        }
    }
    const u32 data = text.f0;
    release_text_r46(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game

