// Structured rewrites of functions from 08A6A6F0 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Sets up an object from four group sizes: stores their running totals and, when the grand total is positive, points +0 at
// the array of words at +0x20 and zeroes it.
static void init_groups_594(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second_end = first + argument(ctx, 2);
    const u32 third_end = second_end + argument(ctx, 3);
    const u32 total = third_end + argument(ctx, 4);
    put(rt, object + 8u, first);
    put(rt, object + 0xCu, second_end);
    put(rt, object + 0x1Cu, third_end);
    put(rt, object, 0u);
    put(rt, object + 4u, total);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x14u, third_end);
    put(rt, object + 0x18u, 0u);
    give(ctx, first);
    if (signed_of(total) <= 0) return;
    put(rt, object, object + 0x20u);
    tail_call(ctx, guest::memset, {object + 0x20u, 0u, total * 4u});
}

} // namespace

// Appends to the string `out` an escaped copy of the text that `source` (virtual +0xC) hands out: bytes 7..0xD as
// two-character escapes, printable ASCII as is, anything else formatted; returns `out`.
void func_08A6A6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call_virtual(rt, ctx, source, 0xCu, {frame.at(4u), source});
    u32 cursor = word(rt, frame.at(4u));
    call(rt, ctx, 0x08B85EB8u, {out, 0x08CB04CCu, frame.at(1u)});
    for (; u8_at(rt, cursor) != 0u; ++cursor) {
        const s32 character = s8_at(rt, cursor);
        const u32 escape = static_cast<u32>(character - 7);
        if (escape < 7u) {
            call(rt, ctx, 0x08BEED1Cu, {out, 0x08CB04D0u + escape * 4u, 2u});
        } else if (static_cast<u32>(character - 0x20) < 0x5Fu) {
            u32 data = word(rt, out);
            const u32 header = data - 0xCu;
            const u32 length = word(rt, data - 0xCu) + 1u;
            if (word(rt, header + 4u) < length || s32_at(rt, header + 8u) > 0) {
                call(rt, ctx, 0x08B864ECu, {out, length, header, static_cast<u32>(character)});
                data = word(rt, out);
            }
            put8(rt, data + word(rt, data - 0xCu), static_cast<u32>(character));
            data = word(rt, out);
            put(rt, data - 4u, 0u);
            put(rt, data - 0xCu, length);
            put8(rt, data + length, 0u);
        } else {
            call(rt, ctx, guest::snprintf, {frame.at(8u), 0xAu, 0x08CB04ECu, static_cast<u32>(character)});
            const u32 formatted = call(rt, ctx, guest::strlen, {frame.at(8u)});
            call(rt, ctx, 0x08BEED1Cu, {out, frame.at(8u), formatted});
        }
    }
    call(rt, ctx, 0x08BEED1Cu, {out, 0x08CB04CCu, 1u});
    release_string_594(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    give(ctx, out);
}

// Destructor of the object: sets its vtable, releases the string at +0x1C and runs the base destructor 0x08A72308.
void func_08A6B4A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CD2338u);
    give(ctx, 0x08CD2338u);
    call(rt, ctx, 0x08A6AFBCu, {object});
    release_string_594(rt, ctx, word(rt, object + 0x1Cu), frame.at(0u));
    call(rt, ctx, 0x08A72308u, {object});
}

// Destructor of the object: sets its vtable, releases the string at +0x1C and runs the base destructor 0x08A72308.
void func_08A6B518(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CD2338u);
    give(ctx, 0x08CD2338u);
    call(rt, ctx, 0x08A6AFBCu, {object});
    release_string_594(rt, ctx, word(rt, object + 0x1Cu), frame.at(0u));
    call(rt, ctx, 0x08A72308u, {object});
}

// Constructor of the object (a0) from `value` (a1): base constructor, vtable, a string at +0x1C, and +0x14 / +0x20 cleared.
void func_08A6B590(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A719F0u, {object, value});
    put(rt, object, 0x08CD2338u);
    give(ctx, 0x08CD2338u);
    call(rt, ctx, 0x08B88F44u, {object + 0x1Cu, value});
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x20u, 0u);
}

// Writes `count` bytes of `source` into the string at object + 0x1C from the position at +0x20 on, which advances; returns
// `count`.
void func_08A6B920(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count != 0u) {
        u32 position = word(rt, object + 0x20u);
        const u32 string = object + 0x1Cu;
        for (u32 index = 0u; index != count; ++index) {
            u32 data = word(rt, object + 0x1Cu);
            if (position < word(rt, data - 0xCu)) {
                const s32 references = s32_at(rt, data - 4u);
                if (references >= 0) {
                    give(ctx, source + index);
                    call(rt, ctx, 0x08B88FF8u, {string, source, count});
                    data = word(rt, object + 0x1Cu);
                }
                put8(rt, data + position, u8_at(rt, source + index));
            } else {
                give(ctx, 0u);
                call(rt, ctx, 0x08BEED1Cu, {string, source, count});
            }
            position = word(rt, object + 0x20u) + 1u;
            put(rt, object + 0x20u, position);
        }
    }
    give(ctx, count);
}

// Unless 0x08A70424 handles (object, a1, a2) - then returns 0 - forwards them to virtual +0x10C of the object at +0x14.
void func_08A7043C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 owner, method;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x08A70424u, {object, first, second}) != 0u) {
            give(ctx, 0u);
            return;
        }
        owner = word(rt, object + 0x14u);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB08FCu});
        method = word(rt, word(rt, owner) + 0x10Cu);
    }
    give(ctx, method);
    tail_call(ctx, method, {owner, first, second});
}

// Destructor of the object: sets its vtable, releases the string at +0x18, the holder at +0x14 and then the base.
void func_08A70A48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 0x18u);
    put(rt, object, 0x08CCD860u);
    release_string_594(rt, ctx, data, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {object + 0x14u});
    call(rt, ctx, 0x08A780B0u, {object});
}

// Reads up to `count` bytes into `destination`: nothing if 0x08A71064 answers non-zero; otherwise pops them from the end of
// the buffer at +0x18 and asks the node at +0x14 (virtual +0x110) for the rest. Returns the number of bytes written.
void func_08A7111C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08A71064u, {object, destination, count}) != 0u || count == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 buffer = object + 0x18u;
    u32 written = 0u;
    while (word(rt, buffer + 4u) != word(rt, buffer)) {
        const u32 end = word(rt, buffer + 4u);
        const u32 value = u8_at(rt, end - 1u);
        const u32 target = destination + written;
        ++written;
        put(rt, buffer + 4u, end - 1u);
        put8(rt, target, value);
        if (written == count) {
            give(ctx, written);
            return;
        }
    }
    const u32 node = word(rt, object + 0x14u);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CB09F4u});
    written += call_virtual(rt, ctx, node, 0x110u, {node, destination + written, count - written});
    give(ctx, written);
}

// Initialises the object (a0) from four group sizes (a1, a2, a3, t0), see init_groups_594.
void func_08A726B0(Runtime &rt, AllegrexContext &ctx) {
    init_groups_594(rt, ctx);
}

// Initialises the object (a0) from four group sizes (a1, a2, a3, t0), see init_groups_594.
void func_08A727C0(Runtime &rt, AllegrexContext &ctx) {
    init_groups_594(rt, ctx);
}

// Calls 0x08A62DC8 on the object that the handle (a1) points to, with self + 0x14 and the three other arguments.
void func_08A74ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 handle = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    u32 object;
    {
        GuestFrame frame(ctx, 0x20u);
        object = word(rt, handle);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0C8Cu});
    }
    tail_call(ctx, 0x08A62DC8u, {object, self + 0x14u, first, second, third});
}

// Builds a descriptive text of `state` (a1) in a temporary stream and constructs the string `out` (a0) from it; returns `out`.
void func_08A74B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream, state});
    const u32 opened = call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB0C94u});
    const u32 holder = word(rt, state + 0x14u);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0CA4u});
    u32 item = word(rt, holder + 0x14u);
    if (item != 0u) {
        const u32 field_4 = word(rt, item + 4u);
        give(ctx, field_4);
        if (field_4 == 0u) item = 0u;
    }
    const u32 item_text = call(rt, ctx, 0x08A7BDB0u, {item});
    const u32 after_item = call(rt, ctx, 0x08AABA8Cu, {opened, item_text});
    const u32 separated = call(rt, ctx, 0x08AABA8Cu, {after_item, 0x08CB0CACu});
    const u32 state_text = call(rt, ctx, 0x08A5D454u, {state});
    const u32 after_state = call(rt, ctx, 0x08AABA8Cu, {separated, state_text});
    call(rt, ctx, 0x08AABA8Cu, {after_state, 0x08CB0CB0u});
    const u32 result = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {out, result});
    release_string_594(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    give(ctx, out);
}

} // namespace st_08A6A6F0
} // namespace gt::game

GT_DECOMP(0x08A6A6F0u, gt::game::st_08A6A6F0::func_08A6A6F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B4A0u, gt::game::st_08A6A6F0::func_08A6B4A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B518u, gt::game::st_08A6A6F0::func_08A6B518, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B590u, gt::game::st_08A6A6F0::func_08A6B590, gt::ReturnKind::Word);
GT_DECOMP(0x08A6B920u, gt::game::st_08A6A6F0::func_08A6B920, gt::ReturnKind::Word);
GT_DECOMP(0x08A7043Cu, gt::game::st_08A6A6F0::func_08A7043C, gt::ReturnKind::Word);
GT_DECOMP(0x08A70A48u, gt::game::st_08A6A6F0::func_08A70A48, gt::ReturnKind::Word);
GT_DECOMP(0x08A7111Cu, gt::game::st_08A6A6F0::func_08A7111C, gt::ReturnKind::Word);
GT_DECOMP(0x08A726B0u, gt::game::st_08A6A6F0::func_08A726B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A727C0u, gt::game::st_08A6A6F0::func_08A727C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A74ABCu, gt::game::st_08A6A6F0::func_08A74ABC, gt::ReturnKind::Word);
GT_DECOMP(0x08A74B34u, gt::game::st_08A6A6F0::func_08A74B34, gt::ReturnKind::Word);
