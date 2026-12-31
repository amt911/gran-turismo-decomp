// Structured rewrites of functions from 08A6A6F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6A6F0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (header 0xC bytes below, count at data - 4); the shared
// empty string 0x08D74FD0 is left alone. `scratch` is a stack byte handed to the deallocator.
static void release_string_594(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) {
        give(ctx, &g_empty_string_sentinel);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A6A6F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6A6F0;

// Sets up an object from four group sizes: stores their running totals and, when the grand total is positive, points +0 at
// the array of words at +0x20 and zeroes it.
static u32 init_groups_594(Game &game, u32 object, u32 first, u32 second_group_size, u32 third_group_size, u32 fourth_group_size) {
    const u32 second_end = first + second_group_size;
    const u32 third_end = second_end + third_group_size;
    const u32 total = third_end + fourth_group_size;
    put(game, object + 8u, first);
    put(game, object + 0xCu, second_end);
    put(game, object + 0x1Cu, third_end);
    put(game, object, 0u);
    put(game, object + 4u, total);
    put(game, object + 0x10u, 0u);
    put(game, object + 0x14u, third_end);
    put(game, object + 0x18u, 0u);
    if (signed_of(total) <= 0) return first;
    put(game, object, object + 0x20u);
    return gt_libc_memset(game, object + 0x20u, 0u, total * 4u);
}

// Destructor of the object: sets its vtable, releases the string at +0x1C and runs the base destructor 0x08A72308.
GT_FUNCTION(0x08A6B4A0u, hStringStream_destroy, Word, (Game &game, Ptr<hStringStream> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_of_hStringStream;
    clear_buffer(game, object);
    release_string_594(game.rt, game.ctx, object->buffer, frame.at(0u));
    return func_08A72308(game, pointer_cast<hStream>(object));
}

// Destructor of the object: sets its vtable, releases the string at +0x1C and runs the base destructor 0x08A72308.
GT_FUNCTION(0x08A6B518u, hStringStream_destroy_2, Word, (Game &game, Ptr<hStringStream> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_of_hStringStream;
    clear_buffer(game, object);
    release_string_594(game.rt, game.ctx, object->buffer, frame.at(0u));
    return func_08A72308(game, pointer_cast<hStream>(object));
}

// Constructor of the object (a0) from `value` (a1): base constructor, vtable, a string at +0x1C, and +0x14 / +0x20 cleared.
GT_FUNCTION(0x08A6B590u, hStringStream_construct, Void, (Game &game, Ptr<hStringStream> object, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    hStream_construct(game, pointer_cast<Object_08A719F0>(object));
    object->method_table = methods_of_hStringStream;
    String_copy(game, object + 0x1Cu, value);
    object->is_reading = 0u;
    object->position = 0u;
}

// Writes `count` bytes of `source` into the string at object + 0x1C from the position at +0x20 on, which advances; returns
// `count`.
GT_FUNCTION(0x08A6B920u, hStringStream_write_bytes, Word, (Game &game, Ptr<hStringStream> object, Ptr<u8> source, u32 count)) {
    GT_FRAME(0x20u);
    if (count != 0u) {
        u32 position = object->position;
        const Ptr<u32> string = address_of(object->buffer);
        for (u32 index = 0u; index != count; ++index) {
            u32 data = object->buffer;
            if (position < word(game, data - 0xCu)) {
                const s32 references = s32_at(game, data - 4u);
                if (references >= 0) {
                    String_leak_hard(game, string);
                    data = object->buffer;
                }
                put8(game, data + position, source[index]);
            } else {
                String_append_text(game, pointer_cast<Object_08BEED1C>(string), source, count);
            }
            position = object->position + 1u;
            object->position = position;
        }
    }
    return count;
}

// Unless 0x08A70424 handles (object, a1, a2) - then returns 0 - forwards them to virtual +0x10C of the object at +0x14.
GT_FUNCTION(0x08A7043Cu, hStreamWriter_forward_if_not_handled, Word, (Game &game, Ptr<Object_08A70424> object, u32 first, u32 second)) {
    u32 owner;
    u32 method;
    {
        GT_FRAME(0x10u);
        if (func_08A70424(game, object) != 0u) {
            return 0u;
        }
        owner = object->owner;
        if (owner == 0u) gt_core_null_object_check(game);
        method = Ptr<Object_08A70424_object>(owner)->f0->f10C;
    }
    return call_pointer(game, method, {owner, first, second}).v0;
}

// Destructor of the object: sets its vtable, releases the string at +0x18, the holder at +0x14 and then the base.
GT_FUNCTION(0x08A70A48u, hStreamWriter_destroy_2, Word, (Game &game, Ptr<hStreamWriter> object)) {
    GT_FRAME(0x20u);
    const u32 data = object->f18;
    object->method_table = methods_of_hStreamWriter;
    release_string_594(game.rt, game.ctx, data, frame.at(0u));
    gt_core_holder_destroy(game, address_of(object->f14));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Reads up to `count` bytes into `destination`: nothing if 0x08A71064 answers non-zero; otherwise pops them from the end of
// the buffer at +0x18 and asks the node at +0x14 (virtual +0x110) for the rest. Returns the number of bytes written.
GT_FUNCTION(0x08A7111Cu, hStreamReader_read_bytes, Word, (Game &game, Ptr<Object_08A70D40> object, u32 destination, u32 count)) {
    GT_FRAME(0x20u);
    if (func_08A71064(game, object) != 0u || count == 0u) {
        return 0u;
    }
    const Ptr<Object_08C24AEC> buffer = address_of(object->buffer);
    u32 written = 0u;
    while (buffer->end != buffer->begin) {
        const Ptr<Object_08A70D40_begin> end = buffer->end;
        const u32 value = u8_at(game, end - 1u);
        const Ptr<u8> target = destination + written;
        ++written;
        buffer->end = end - 1u;
        *target = value;
        if (written == count) {
            return written;
        }
    }
    const Ptr<Object_08A71064_object> node = object->node;
    if (node == 0u) gt_core_null_object_check(game);
    written += call_virtual(game, node, 0x110u, {node, destination + written, count - written}).v0;
    return written;
}

// Initialises `object` from four group sizes, see init_groups_594.
GT_FUNCTION(0x08A726B0u, initialize_groups, Void, (Game &game, Ptr<Object_08A726B0> object, u32 first, u32 second, u32 third, u32 fourth)) {
    init_groups_594(game, object, first, second, third, fourth);
}

// Initialises `object` from four group sizes, see init_groups_594.
GT_FUNCTION(0x08A727C0u, initialize_groups_2, Word, (Game &game, Ptr<Object_08A726B0> object, u32 first, u32 second, u32 third, u32 fourth)) {
    return init_groups_594(game, object, first, second, third, fourth);
}

// Calls 0x08A62DC8 on the object that the handle (a1) points to, with self + 0x14 and the three other arguments.
GT_FUNCTION(0x08A74ABCu, Class_08CD3A58_call_stored_function, Word, (Game &game, Ptr<Object_08A74974> self, Ptr<Object_08A74ABC_1> handle, u32 first, u32 second, u32 third)) {
    u32 object;
    {
        GT_FRAME(0x20u);
        object = handle->f0;
        if (object == 0u) gt_core_null_object_check(game);
    }
    return call_script_function(game, object, address_of(self->script_function), first, second, third);
}

// Builds a descriptive text of `state` (a1) in a temporary stream and constructs the string `out` (a0) from it; returns `out`.
GT_FUNCTION(0x08A74B34u, Class_08CD3A58_build_state_description, Word, (Game &game, Ptr<Object_08A74974> out, Ptr<Object_08A74B34_1> state)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    const u32 opened = append_c_string_3(game, address_of(stream), text_08CB0C94);
    const Ptr<Object_08A74B34_holder> holder = state->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A74B34_item> item = holder->item;
    if (item != 0u) {
        const u32 field_4 = item->f4;
        if (field_4 == 0u) item = 0u;
    }
    const u32 item_text = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(item));
    const u32 after_item = append_c_string_3(game, opened, item_text);
    const u32 separated = append_c_string_3(game, after_item, text_08CB0CAC);
    const u32 state_text = func_08A5D454(game, pointer_cast<Object_08A5D454>(state));
    const u32 after_state = append_c_string_3(game, separated, state_text);
    append_c_string_3(game, after_state, table_state_description_text);
    const Ptr<u32> result = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(out), result);
    release_string_594(game.rt, game.ctx, stream, frame.at(0u));
    return out;
}

} // namespace gt::game
