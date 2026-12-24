// Structured rewrites of functions from 08A18494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A18494 {

using namespace gt::game::structured;

// Initialises a session object from a parameter block and runs it to completion. Writes to *result 0 or the session's
// answer at +0x84; returns 0, the error of 0x08A1CB1C, or 14 when `check` is set and the answer is not accepted.
void func_08A1CECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 parameters = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    const u32 result = argument(ctx, 4);
    const u32 check = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 session = object + 8u;
    const u32 first_text = word(rt, parameters);
    const u32 second_text = word(rt, parameters + 4u);
    const u32 third_text = word(rt, parameters + 8u);
    const u32 field_10 = word(rt, parameters + 0x10u);
    const u32 field_0C = word(rt, parameters + 0xCu);
    put(rt, frame.at(0u), result);
    put(rt, frame.at(4u), check);
    call(rt, ctx, 0x08A1CDBCu, {session});
    put(rt, session + 0x30u, owner);
    call(rt, ctx, 0x08B7C830u, {object + 0x44u, first_text, 0xDu});
    call(rt, ctx, 0x08B7C830u, {object + 0x54u, second_text, 0x14u});
    put(rt, session + 0x60u, option);
    call(rt, ctx, 0x08B7C830u, {object + 0x6Cu, third_text, 0xDu});

    const u32 source = 0x08C8E450u, key = object + 0x5E4u;
    const u32 key_0 = word(rt, source);
    const u32 key_1 = word(rt, source + 4u);
    const u32 key_2 = word(rt, source + 8u);
    const u32 key_3 = word(rt, source + 0xCu);
    put_unaligned(rt, key, key_0);
    put_unaligned(rt, key + 4u, key_1);
    put_unaligned(rt, key + 8u, key_2);
    put(rt, session + 0x74u, field_0C);
    put(rt, session + 0x78u, field_10);
    put(rt, session + 0x5ECu, 0u);
    put_unaligned(rt, key + 0xCu, key_3);
    give(ctx, key);
    call(rt, ctx, 0x08ACB5B4u, {object, session, key_0, key_1, key_3, key_2});

    while (call(rt, ctx, 0x08ACB1BCu, {object}) != 0u) {
    }
    const u32 error = call(rt, ctx, 0x08A1CB1Cu, {object});
    if (error != 0u) {
        put(rt, result, 0u);
        give(ctx, error);
        return;
    }
    const u32 answer = word(rt, session + 0x7Cu);
    if (check != 0u && answer != 0x7530u && (word(rt, session + 0x34u) & 3u) != 1u) {
        put(rt, result, 0u);
        give(ctx, 0xEu);
        return;
    }
    put(rt, result, answer);
    give(ctx, 0u);
}

// Drops one use of the counted string whose characters are at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is never counted. `allocator` is the stack byte handed to the deallocation.
static void release_string_r394(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

// Copies the names of the list object held at `holder` into a new array of 20-byte records closed by a zero byte.
// `handle`, `string` and `allocator` are stack slots of the caller.
static u32 collect_names_r394(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 handle, u32 string, u32 allocator) {
    const u32 list = word(rt, holder);
    const s32 names = signed_of(call_virtual(rt, ctx, list, 0x7Cu, {list}));
    const u32 records = call(rt, ctx, 0x08B6461Cu, {(static_cast<u32>(names) + 1u) * 20u});
    if (names > 0) {
        u32 record = records;
        s32 index = 0;
        do {
            const u32 owner = word(rt, holder);
            if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
            call_virtual(rt, ctx, owner, 0x84u, {handle, owner, static_cast<u32>(index)});
            ++index;
            const u32 item = word(rt, handle);
            if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
            call_virtual(rt, ctx, item, 0xCu, {string, item});
            call(rt, ctx, guest::holder_destroy, {handle});
            call(rt, ctx, 0x08B7C830u, {record, word(rt, string), 0x14u});
            record += 0x14u;
            release_string_r394(rt, ctx, string, allocator);
        } while (index != names);
    }
    put8(rt, records + static_cast<u32>(names) * 20u, 0u);
    return records;
}

// Takes a float in f12; reads the pointer at self+0x1C (the object, in a0), runs the null check
// guest::null_object_check("...") when it is null, then tail-calls 0x08A3A480(object, f12).
void func_08A35040(Runtime &rt, AllegrexContext &ctx) {
    const float arg = float_argument(ctx, 0);
    const u32 object = argument(ctx, 0);
    const u32 member = word(rt, object + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    call_full(rt, ctx, 0x08A3A480u, {member}, {arg});
    give(ctx, member);
    tail_call(ctx, 0x08A3A480u, {member});
}

// (self, holder, count, object): with a positive count 0x08A85940(&entry, object) gives an entry whose virtual +0x3C is
// asked, and 0x08A38038(&element, holder) gives an element that receives the answer at +0x14 (0x08B1ED7C); both
// temporaries are released. Otherwise the element's word at +0x9D8 goes into a new integer object (0x08A85B1C) that
// `self` receives (holder_reset) and that is released. 0x08A38524 closes the frame in both cases.
void func_08A38418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count > 0) {
        call(rt, ctx, 0x08A85940u, {frame.at(0xCu), object});
        const u32 entry = word(rt, frame.at(0xCu));
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD294u});
        const u32 answer = call_virtual(rt, ctx, entry, 0x3Cu, {entry});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
        call(rt, ctx, 0x08A38038u, {frame.at(0x8u), holder});
        const u32 element = word(rt, frame.at(0x8u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        call(rt, ctx, 0x08B1ED7Cu, {element + 0x14u, answer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x8u)});
    } else {
        call(rt, ctx, 0x08A38038u, {frame.at(0x4u), holder});
        const u32 element = word(rt, frame.at(0x4u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        const u32 value = word(rt, element + 0x9D8u);
        put(rt, frame.at(0x10u), value);
        call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, frame.at(0x10u))});
        if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    call(rt, ctx, 0x08A38524u, {frame.at(0u)});
}

} // namespace st_08A18494
} // namespace gt::game

GT_DECOMP(0x08A1CECCu, gt::game::st_08A18494::func_08A1CECC, gt::ReturnKind::Word);
GT_DECOMP(0x08A35040u, gt::game::st_08A18494::func_08A35040, gt::ReturnKind::Word);
GT_DECOMP(0x08A38418u, gt::game::st_08A18494::func_08A38418, gt::ReturnKind::Word);
