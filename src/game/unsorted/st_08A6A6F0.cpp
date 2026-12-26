// Structured rewrites of functions from 08A6A6F0 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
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
static u32 init_groups_594(Game &game, u32 object, u32 first, u32 a2, u32 a3, u32 a4) {
    const u32 second_end = first + a2;
    const u32 third_end = second_end + a3;
    const u32 total = third_end + a4;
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
GT_FUNCTION(0x08A6B4A0u, func_08A6B4A0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CD2338u);
    func_08A6AFBC(game, object);
    release_string_594(game.rt, game.ctx, word(game, object + 0x1Cu), frame.at(0u));
    return func_08A72308(game, object);
}

// Destructor of the object: sets its vtable, releases the string at +0x1C and runs the base destructor 0x08A72308.
GT_FUNCTION(0x08A6B518u, func_08A6B518, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CD2338u);
    func_08A6AFBC(game, object);
    release_string_594(game.rt, game.ctx, word(game, object + 0x1Cu), frame.at(0u));
    return func_08A72308(game, object);
}

// Constructor of the object (a0) from `value` (a1): base constructor, vtable, a string at +0x1C, and +0x14 / +0x20 cleared.
GT_FUNCTION(0x08A6B590u, func_08A6B590, Void, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    func_08A719F0(game, object);
    put(game, object, 0x08CD2338u);
    func_08B88F44(game, object + 0x1Cu, value);
    put(game, object + 0x14u, 0u);
    put(game, object + 0x20u, 0u);
}

// Writes `count` bytes of `source` into the string at object + 0x1C from the position at +0x20 on, which advances; returns
// `count`.
GT_FUNCTION(0x08A6B920u, func_08A6B920, Word, (Game &game, u32 object, u32 source, u32 count)) {
    Frame frame(game, 0x20u);
    if (count != 0u) {
        u32 position = word(game, object + 0x20u);
        const u32 string = object + 0x1Cu;
        for (u32 index = 0u; index != count; ++index) {
            u32 data = word(game, object + 0x1Cu);
            if (position < word(game, data - 0xCu)) {
                const s32 references = s32_at(game, data - 4u);
                if (references >= 0) {
                    func_08B88FF8(game, string);
                    data = word(game, object + 0x1Cu);
                }
                put8(game, data + position, u8_at(game, source + index));
            } else {
                func_08BEED1C(game, string, source, count);
            }
            position = word(game, object + 0x20u) + 1u;
            put(game, object + 0x20u, position);
        }
    }
    return count;
}

// Unless 0x08A70424 handles (object, a1, a2) - then returns 0 - forwards them to virtual +0x10C of the object at +0x14.
GT_FUNCTION(0x08A7043Cu, func_08A7043C, Word, (Game &game, u32 object, u32 first, u32 second)) {
    u32 owner, method;
    {
        Frame frame(game, 0x10u);
        if (func_08A70424(game, object) != 0u) {
            return 0u;
        }
        owner = word(game, object + 0x14u);
        if (owner == 0u) gt_core_null_object_check(game);
        method = word(game, word(game, owner) + 0x10Cu);
    }
    return call_pointer(game, method, {owner, first, second}).v0;
}

// Destructor of the object: sets its vtable, releases the string at +0x18, the holder at +0x14 and then the base.
GT_FUNCTION(0x08A70A48u, func_08A70A48, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 data = word(game, object + 0x18u);
    put(game, object, 0x08CCD860u);
    release_string_594(game.rt, game.ctx, data, frame.at(0u));
    gt_core_holder_destroy(game, object + 0x14u);
    return func_08A780B0(game, object);
}

// Reads up to `count` bytes into `destination`: nothing if 0x08A71064 answers non-zero; otherwise pops them from the end of
// the buffer at +0x18 and asks the node at +0x14 (virtual +0x110) for the rest. Returns the number of bytes written.
GT_FUNCTION(0x08A7111Cu, func_08A7111C, Word, (Game &game, u32 object, u32 destination, u32 count)) {
    Frame frame(game, 0x20u);
    if (func_08A71064(game, object) != 0u || count == 0u) {
        return 0u;
    }
    const u32 buffer = object + 0x18u;
    u32 written = 0u;
    while (word(game, buffer + 4u) != word(game, buffer)) {
        const u32 end = word(game, buffer + 4u);
        const u32 value = u8_at(game, end - 1u);
        const u32 target = destination + written;
        ++written;
        put(game, buffer + 4u, end - 1u);
        put8(game, target, value);
        if (written == count) {
            return written;
        }
    }
    const u32 node = word(game, object + 0x14u);
    if (node == 0u) gt_core_null_object_check(game);
    written += call_virtual(game, node, 0x110u, {node, destination + written, count - written}).v0;
    return written;
}

// Initialises the object (a0) from four group sizes (a1, a2, a3, t0), see init_groups_594.
GT_FUNCTION(0x08A726B0u, func_08A726B0, Void, (Game &game, u32 object, u32 first, u32 a2, u32 a3, u32 a4)) {
    init_groups_594(game, object, first, a2, a3, a4);
}

// Initialises the object (a0) from four group sizes (a1, a2, a3, t0), see init_groups_594.
GT_FUNCTION(0x08A727C0u, func_08A727C0, Word, (Game &game, u32 object, u32 first, u32 a2, u32 a3, u32 a4)) {
    return init_groups_594(game, object, first, a2, a3, a4);
}

// Calls 0x08A62DC8 on the object that the handle (a1) points to, with self + 0x14 and the three other arguments.
GT_FUNCTION(0x08A74ABCu, func_08A74ABC, Word, (Game &game, u32 self, u32 handle, u32 first, u32 second, u32 third)) {
    u32 object;
    {
        Frame frame(game, 0x20u);
        object = word(game, handle);
        if (object == 0u) gt_core_null_object_check(game);
    }
    return func_08A62DC8(game, object, self + 0x14u, first, second, third);
}

// Builds a descriptive text of `state` (a1) in a temporary stream and constructs the string `out` (a0) from it; returns `out`.
GT_FUNCTION(0x08A74B34u, func_08A74B34, Word, (Game &game, u32 out, u32 state)) {
    Frame frame(game, 0x30u);
    const u32 stream = frame.at(4u);
    func_08AAB5DC(game, stream);
    const u32 opened = func_08AABA8C(game, stream, 0x08CB0C94u);
    const u32 holder = word(game, state + 0x14u);
    if (holder == 0u) gt_core_null_object_check(game);
    u32 item = word(game, holder + 0x14u);
    if (item != 0u) {
        const u32 field_4 = word(game, item + 4u);
        if (field_4 == 0u) item = 0u;
    }
    const u32 item_text = func_08A7BDB0(game, item);
    const u32 after_item = func_08AABA8C(game, opened, item_text);
    const u32 separated = func_08AABA8C(game, after_item, 0x08CB0CACu);
    const u32 state_text = func_08A5D454(game, state);
    const u32 after_state = func_08AABA8C(game, separated, state_text);
    func_08AABA8C(game, after_state, 0x08CB0CB0u);
    const u32 result = func_08AAB540(game, stream);
    func_08B88F44(game, out, result);
    release_string_594(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
    return out;
}

} // namespace gt::game
