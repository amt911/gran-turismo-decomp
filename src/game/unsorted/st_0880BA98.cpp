// Structured rewrites of functions from 0880BA98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BA98 {

using namespace gt::game::structured;

namespace {

// The one-time set-up of a static holder: when the guard byte is clear and the guard is acquired, the holder gets its
// vtable and the guard is released. v0 is left as the original leaves it; `refused` is v0 when the guard is not acquired.
static void init_static_holder_301(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 holder, u32 vtable, u32 refused) {
    if (s8_at(rt, guard) != 0) {
        give(ctx, 0x08D70000u);
    } else if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, holder, vtable);
        give(ctx, vtable);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, refused);
    }
}

} // namespace

// Under the lock of `self`: passes `value` to 0x0886978C for the member at +0x30.
void func_0880BA98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {self});
        call(rt, ctx, 0x0886978Cu, {self + 0x30u, value});
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

// Under the lock of `self`: calls 0x08869BB4 on the member at +0x30 with the words at the two slots and the float scale.
void func_0880BAD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_slot = argument(ctx, 1);
    const u32 second_slot = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {self});
        call(rt, ctx, 0x08869BB4u, {self + 0x30u, word(rt, first_slot), word(rt, second_slot)}, {scale});
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

// Under the lock of `self`: calls 0x08869B28 on the member at +0x30 with the words at the two slots and the float angle.
void func_0880BB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_slot = argument(ctx, 1);
    const u32 second_slot = argument(ctx, 2);
    const float angle = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {self});
        call(rt, ctx, 0x08869B28u, {self + 0x30u, word(rt, first_slot), word(rt, second_slot)}, {angle});
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

// Binds `self` to `source`: sets up the members at +0x28 and +0x30, records the source at +0x204 and resets +0x200.
void func_0880BFC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B28DCCu, {self, source});
        const u32 value = call(rt, ctx, 0x089BD4DCu, {source});
        call(rt, ctx, 0x0880BEC4u, {self + 0x28u, value});
        call(rt, ctx, 0x08869988u, {self + 0x30u});
        put(rt, self + 0x204u, source);
        put(rt, self + 0x200u, 0u);
    }
    tail_call(ctx, 0x08A76AA0u, {self + 0x208u});
}

// Looks up `text` (a leading '/' skipped) from the object at self+4, copies the found data to `out`, at most `limit`
// bytes when `limit` is not negative, and returns the number of bytes copied.
void func_0880D054(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 skip = s8_at(rt, text) == '/' ? 1u : 0u;
    const u32 base = word(rt, self + 4u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), text + skip, frame.at(1u)});
    const u32 data = call(rt, ctx, 0x089A3348u, {base, frame.at(4u), frame.at(2u), frame.at(8u)});

    // Releases the temporary string: its header is 0xC below the characters, the use count 4 below; the empty one is static.
    const u32 characters = word(rt, frame.at(4u));
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }

    u32 size = word(rt, frame.at(8u));
    if (signed_of(limit) >= 0 && limit < size) {
        size = limit;
        put(rt, frame.at(8u), size);
    }
    call(rt, ctx, guest::memcpy, {out, data, size});
    if (u8_at(rt, frame.at(2u)) != 0u) call(rt, ctx, guest::free, {data});
    give(ctx, word(rt, frame.at(8u)));
}

// Creates the 0x210-byte object for `self` and makes it the current one (+0xE8, with its holder at +0xEC), dropping the
// old one, then passes the current one and `value` to 0x0880B5E8.
void func_0880D478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0896B0E4u, {self, value});
        const u32 source = call(rt, ctx, 0x089BD4DCu, {self});
        const u32 block = call(rt, ctx, 0x08B62344u, {0x210u});
        call(rt, ctx, 0x0880BF70u, {block, source});
        const u32 current = word(rt, self + 0xE8u);
        if (block != current) {
            const u32 holder = word(rt, self + 0xECu);
            if (holder != 0u) {
                call_virtual(rt, ctx, holder, 0u, {holder, current});
                put(rt, self + 0xECu, 0u);
                put(rt, self + 0xE8u, 0u);
            }
            put(rt, self + 0xE8u, block);
            init_static_holder_301(rt, ctx, 0x08D750F8u, 0x08D75100u, 0x08CBCD90u, 0x08D70000u);
            put(rt, self + 0xECu, 0x08D75100u);
        }
    }
    tail_call(ctx, 0x0880B5E8u, {word(rt, self + 0xE8u), value});
}

// When `count` is positive: gets a temporary owner handle from 0x0880F0C0, asks the object at *slot (virtual +0x3C) for a
// value, stores it at +0x290 of the owner's member at +0xE8 and destroys the handle.
void func_0880F1F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x0880F0C0u, {frame.at(0u), first, static_cast<u32>(count), slot});
    const u32 owner = word(rt, frame.at(0u));
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C986F4u});
    const u32 object = word(rt, slot);
    const u32 target = word(rt, owner + 0xE8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C986DCu});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    put(rt, target + 0x290u, result);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Destructor step of a node: restores its two vtables, destroys the object held at +0xE8/+0xEC and goes on in 0x0896BC0C.
void func_0880F5C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB97A8u);
        put(rt, self + 0x38u, 0x08CB99E0u);
        give(ctx, 0x08CB99E0u);
        const u32 holder = word(rt, self + 0xECu);
        if (holder != 0u) {
            call_virtual(rt, ctx, holder, 0u, {holder, word(rt, self + 0xE8u)});
            put(rt, self + 0xECu, 0u);
            put(rt, self + 0xE8u, 0u);
        }
    }
    tail_call(ctx, 0x0896BC0Cu, {self});
}

// Constructor of the node at `self`: sets its vtables, creates and initialises its 0x2E0-byte state (+0xE8) and points
// +0xEC at the static holder of that state.
void func_0880FCD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CB97A8u);
    put(rt, self + 0x38u, 0x08CB99E0u);
    const u32 state = call(rt, ctx, 0x08B62344u, {0x2E0u});
    put(rt, state, 0u);
    put(rt, state + 4u, 0u);
    put8(rt, state + 8u, 0u);
    put8(rt, state + 9u, 0u);
    put(rt, state + 0x10u, 0u);
    put(rt, state + 0x238u, 0u);
    put(rt, state + 0x234u, 0u);
    put(rt, state + 0x230u, 0u);
    put(rt, state + 0x244u, 0u);
    put(rt, state + 0x240u, 0u);
    put(rt, state + 0x26Cu, 0xFFFFFFFFu);
    put(rt, state + 0x290u, 0x005B8D7Fu);
    put16(rt, state + 0x2CAu, 4u);
    put_float(rt, state + 0x2D4u, 1.0f);
    put(rt, state + 0x23Cu, 0u);
    put(rt, state + 0x270u, 0u);
    put(rt, state + 0x274u, 0u);
    put(rt, state + 0x278u, 0u);
    put(rt, state + 0x294u, 0u);
    put16(rt, state + 0x2C8u, 0u);
    call(rt, ctx, 0x08A76AA0u, {state + 0x2D8u, state + 0x23Cu});
    put(rt, self + 0xE8u, state);
    init_static_holder_301(rt, ctx, 0x08D75108u, 0x08D75110u, 0x08CBCFE8u, 0u);
    put(rt, self + 0xECu, 0x08D75110u);
}

// Packs the arguments (registers and four stack words) into a 0x20-byte record and hands it to 0x08818168.
void func_08818210(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flag = argument(ctx, 4);
    const u32 extra = argument(ctx, 5);
    const u32 last = argument(ctx, 6);
    GuestFrame frame(ctx, 0xB0u);
    const u32 record = frame.at(0u);
    put8(rt, record + 4u, 3u);
    const u32 stack_kind = word(rt, frame.at(0xB0u));
    const u32 stack_value = u8_at(rt, frame.at(0xB4u));
    const u32 stack_flag = u8_at(rt, frame.at(0xB8u));
    put8(rt, record + 5u, stack_kind);
    const u32 stack_word = word(rt, frame.at(0xBCu));
    put(rt, record, first);
    put(rt, record + 8u, stack_value);
    put8(rt, record + 0xCu, stack_flag);
    put(rt, record + 0x10u, second);
    put8(rt, record + 0x14u, flag);
    put(rt, record + 0x18u, last);
    put(rt, record + 0x1Cu, stack_word);
    give(ctx, stack_word);
    call(rt, ctx, 0x08818168u, {self, record, second, stack_flag, flag, extra, last});
}

// When `count` is at least 4: looks up a node for `key`, gets the values of the four objects listed at `parts` (the third
// is optional) and passes them all with the node's record to 0x08818264.
void func_0881829C(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 parts = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 4) return;
    call(rt, ctx, 0x08817FCCu, {frame.at(0u), key, 0u, parts});
    const u32 node = word(rt, frame.at(0u));
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D6Cu});
    const u32 record = call(rt, ctx, 0x08817A54u, {node});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});

    const u32 first_part = word(rt, parts);
    if (first_part == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 first = call_virtual(rt, ctx, first_part, 0x44u, {first_part});

    const u32 second_part = word(rt, parts + 4u);
    if (second_part == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 second = call_virtual(rt, ctx, second_part, 0x44u, {second_part});

    const u32 optional_part = word(rt, parts + 8u);
    u32 optional = 0u;
    if (optional_part != 0u) optional = call_virtual(rt, ctx, optional_part, 0x44u, {optional_part});

    const u32 last_part = word(rt, parts + 0xCu);
    if (last_part == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
    const u32 last = call_virtual(rt, ctx, last_part, 0x3Cu, {last_part});

    call(rt, ctx, 0x08818264u, {record, word(rt, record), first, second, optional, last});
}

} // namespace st_0880BA98
} // namespace gt::game

GT_DECOMP(0x0880BA98u, gt::game::st_0880BA98::func_0880BA98, gt::ReturnKind::Word);
GT_DECOMP(0x0880BAD8u, gt::game::st_0880BA98::func_0880BAD8, gt::ReturnKind::Word);
GT_DECOMP(0x0880BB94u, gt::game::st_0880BA98::func_0880BB94, gt::ReturnKind::Word);
GT_DECOMP(0x0880BFC8u, gt::game::st_0880BA98::func_0880BFC8, gt::ReturnKind::Word);
GT_DECOMP(0x0880D054u, gt::game::st_0880BA98::func_0880D054, gt::ReturnKind::Word);
GT_DECOMP(0x0880D478u, gt::game::st_0880BA98::func_0880D478, gt::ReturnKind::Word);
GT_DECOMP(0x0880F1F4u, gt::game::st_0880BA98::func_0880F1F4, gt::ReturnKind::Word);
GT_DECOMP(0x0880F5C8u, gt::game::st_0880BA98::func_0880F5C8, gt::ReturnKind::Word);
GT_DECOMP(0x0880FCD8u, gt::game::st_0880BA98::func_0880FCD8, gt::ReturnKind::Word);
GT_DECOMP(0x08818210u, gt::game::st_0880BA98::func_08818210, gt::ReturnKind::Word);
GT_DECOMP(0x0881829Cu, gt::game::st_0880BA98::func_0881829C, gt::ReturnKind::Word);
