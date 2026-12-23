// Structured rewrites of functions from 08A17710 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A17710 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference counted string whose characters are at `data` and frees it after the last one. The shared
// empty string is left alone; v0 is not written here.
static void release_string_085(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Constructs the object with vtable 0x08CD0A28: a new 0x60C-byte member at +0x14 and the once-only static descriptor at +0x18.
static void construct_with_member_085(Runtime &rt, AllegrexContext &ctx, u32 object) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CD0A28u);
    const u32 member = call(rt, ctx, 0x08B62344u, {0x60Cu});
    call(rt, ctx, 0x08ACB6A0u, {member});
    put(rt, member + 0x608u, 0u);
    put(rt, object + 0x14u, member);
    const u32 guard = 0x08D77128u, descriptor = 0x08D77130u;
    const s32 initialised = s8_at(rt, guard);
    give(ctx, static_cast<u32>(initialised));
    if (initialised == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, descriptor, 0x08CD0DB8u);
        give(ctx, 0x08CD0DB8u);
        call(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
    }
    put(rt, object + 0x18u, descriptor);
}

} // namespace

// Under the lock at 0x08CF6250, makes a 0x10-byte record holding a copy of the string `name` and a weak reference to
// `target`, and hands it to 0x08B5C078 with the value of 0x08A17698.
void func_08A17710(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 lock = 0x08CF6250u;
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u), text = frame.at(4u), holder = frame.at(8u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 queue = call(rt, ctx, 0x08A17698u);
    call(rt, ctx, 0x08B88F44u, {text, name});
    put(rt, holder, target);
    if (target != 0u) call(rt, ctx, guest::object_retain_weak, {target});
    const u32 record = call(rt, ctx, 0x08A5BC20u, {0x10u, 4u});
    const u32 payload = record + 8u;
    if (payload != 0u) {
        call(rt, ctx, 0x08B88F44u, {payload, text});
        const u32 held = word(rt, holder);
        put(rt, record + 0xCu, held);
        if (held != 0u) call(rt, ctx, guest::object_retain_weak, {held});
    }
    call(rt, ctx, 0x08B5C078u, {record, queue});
    const u32 held = word(rt, holder);
    if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    release_string_085(rt, ctx, word(rt, text), scratch);
    call(rt, ctx, guest::heap_unlock, {lock});
}

// Compares the 64-bit value of 0x08B2E05C with the one saved at +0x280; when it is smaller, remembers +0x260 at +0x6C and
// copies the halves at +0x288 / +0x28C into +0x262 / +0x264. Ends in 0x08B21A4C.
void func_08A18874(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 low, high;
    {
        GuestFrame frame(ctx, 0x10u);
        const u64 current = call_wide(rt, ctx, 0x08B2E05Cu, {object});
        low = static_cast<u32>(current);
        high = static_cast<u32>(current >> 32);
        const s32 saved_high = s32_at(rt, object + 0x284u);
        bool earlier = signed_of(high) < saved_high;
        if (!earlier && saved_high == signed_of(high)) earlier = low < word(rt, object + 0x280u);
        give(ctx, 0u);
        if (earlier) {
            const u32 first = word(rt, object + 0x288u);
            const u32 second = word(rt, object + 0x28Cu);
            put(rt, object + 0x6Cu, object + 0x260u);
            put16(rt, object + 0x262u, first);
            put16(rt, object + 0x264u, second);
            give(ctx, first);
        }
    }
    tail_call(ctx, 0x08B21A4Cu, {object, object + 0x260u, low, high});
}

// Builds a description of `object` in a text stream (name from 0x08A5D454, then the member at +0x14 or a fallback) and
// copies the text into the string `result`, which is returned.
void func_08A1917C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(8u), member_text = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {text});
    call(rt, ctx, 0x08AABA8Cu, {text, 0x08CA9CB0u});
    const u32 name = call(rt, ctx, 0x08A5D454u, {object});
    const u32 stream = call(rt, ctx, 0x08AABA8Cu, {text, name});
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CA9CBCu});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call(rt, ctx, 0x08AABA8Cu, {text, 0x08CA9CC0u});
    } else {
        call_virtual(rt, ctx, member, 0xCu, {member_text, member});
        call(rt, ctx, 0x08AAB710u, {text, member_text});
        release_string_085(rt, ctx, word(rt, member_text), frame.at(1u));
    }
    call(rt, ctx, 0x08AABA8Cu, {text, 0x08CA9CC8u});
    const u32 characters = call(rt, ctx, 0x08AAB540u, {text});
    call(rt, ctx, 0x08B88F44u, {result, characters});
    release_string_085(rt, ctx, word(rt, text), frame.at(0u));
    give(ctx, result);
}

// Formats a path into the buffer at 0x08CF634C the first time and caches its address at 0x08CF63CC; returns it.
void func_08A19698(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 cache = 0x08CF63CCu;
    const u32 cached = word(rt, cache);
    give(ctx, cached);
    if (cached != 0u) return;
    const u32 initial = 0x08C8E350u;
    const u32 directory = frame.at(0u);
    const u32 tail = u16_at(rt, initial + 4u);
    const u32 head = word(rt, initial);
    put16(rt, frame.at(4u), tail);
    put(rt, directory, head);
    call(rt, ctx, guest::memset, {frame.at(6u), 0u, 0x7Au, initial});
    call(rt, ctx, 0x08A9FFD0u, {directory, 0x80u, 0x08CA9CF8u});
    const u32 path = 0x08CF634Cu;
    call(rt, ctx, guest::snprintf, {path, 0x80u, 0x08CA9D0Cu, directory});
    put(rt, cache, path);
    give(ctx, path);
}

// Returns the word at +0x64, read while holding the lock at +0x68.
void func_08A1AA6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 lock = object + 0x68u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 value = word(rt, object + 0x64u);
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, value);
}

// Registers a script object: calls its virtual +0x108 with its name, replaces the weak reference at +0x38 with the value of
// 0x08A76A94, then registers nine callbacks.
void func_08A1BCC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u), text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAA104u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, text});
    give(ctx, 0x08D74FD0u);
    release_string_085(rt, ctx, word(rt, text), scratch);
    const u32 context = call(rt, ctx, 0x08A76A94u);
    if (context != 0u) call(rt, ctx, guest::object_retain_weak, {context});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, context);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A1C020u});
    static constexpr u32 methods[][2] = {
        {0x08CAA134u, 0x08A1B720u}, {0x08CAA144u, 0x08A1B7B4u}, {0x08CAA154u, 0x08A1B848u}, {0x08CAA160u, 0x08A1B8DCu},
        {0x08CAA16Cu, 0x08A1B970u}, {0x08CAA178u, 0x08A1BA04u}, {0x08CAA184u, 0x08A1BA98u}, {0x08CAA194u, 0x08A1BC30u},
    };
    for (const auto &entry : methods) call(rt, ctx, 0x08B87108u, {object, entry[0], entry[1]});
}

// Constructs the object with vtable 0x08CD0B38: a new member from 0x08B62344(1) at +0x14 and the once-only static
// descriptor at +0x18.
void func_08A1C94C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CD0B38u);
    const u32 member = call(rt, ctx, 0x08B62344u, {1u});
    put(rt, object + 0x14u, member);
    const u32 guard = 0x08D77118u, descriptor = 0x08D77120u;
    const s32 initialised = s8_at(rt, guard);
    give(ctx, 0x08D70000u);
    if (initialised == 0 && call(rt, ctx, 0x08B6441Cu, {guard, 0u}) != 0u) {
        put(rt, descriptor, 0x08CD0D88u);
        give(ctx, 0x08CD0D88u);
        call(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
    }
    put(rt, object + 0x18u, descriptor);
}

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

// Registers a script object: calls its virtual +0x108 with its name, replaces the weak reference at +0x38 with the value of
// 0x08A76A94, then registers twelve callbacks.
void func_08A1D728(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u), text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAA370u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, text});
    give(ctx, 0x08D74FD0u);
    release_string_085(rt, ctx, word(rt, text), scratch);
    const u32 context = call(rt, ctx, 0x08A76A94u);
    if (context != 0u) call(rt, ctx, guest::object_retain_weak, {context});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, context);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A1EB54u});
    static constexpr u32 methods[][2] = {
        {0x08CAA384u, 0x08A1E09Cu}, {0x08CAA390u, 0x08A1E97Cu}, {0x08CAA39Cu, 0x08A1E07Cu}, {0x08CAA3A8u, 0x08A1E95Cu},
        {0x08CAA3B4u, 0x08A1E05Cu}, {0x08CAA3C0u, 0x08A1E93Cu}, {0x08CAA3CCu, 0x08A1E430u}, {0x08CAA3D8u, 0x08A1E410u},
        {0x08CAA3E4u, 0x08A1E3F0u}, {0x08CAA3F4u, 0x08A1E3D0u}, {0x08CAA400u, 0x08A1E03Cu},
    };
    for (const auto &entry : methods) call(rt, ctx, 0x08B87108u, {object, entry[0], entry[1]});
}

// Constructor of the object with vtable 0x08CD0A28 (same code as 0x08A1EA50).
void func_08A1E99C(Runtime &rt, AllegrexContext &ctx) {
    construct_with_member_085(rt, ctx, argument(ctx, 0));
}

// Constructor of the object with vtable 0x08CD0A28: a 0x60C-byte member at +0x14 and the static descriptor at +0x18.
void func_08A1EA50(Runtime &rt, AllegrexContext &ctx) {
    construct_with_member_085(rt, ctx, argument(ctx, 0));
}

} // namespace st_08A17710
} // namespace gt::game

GT_DECOMP(0x08A17710u, gt::game::st_08A17710::func_08A17710, gt::ReturnKind::Word);
GT_DECOMP(0x08A18874u, gt::game::st_08A17710::func_08A18874, gt::ReturnKind::Word);
GT_DECOMP(0x08A1917Cu, gt::game::st_08A17710::func_08A1917C, gt::ReturnKind::Word);
GT_DECOMP(0x08A19698u, gt::game::st_08A17710::func_08A19698, gt::ReturnKind::Word);
GT_DECOMP(0x08A1AA6Cu, gt::game::st_08A17710::func_08A1AA6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1BCC4u, gt::game::st_08A17710::func_08A1BCC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1C94Cu, gt::game::st_08A17710::func_08A1C94C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CECCu, gt::game::st_08A17710::func_08A1CECC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1D728u, gt::game::st_08A17710::func_08A1D728, gt::ReturnKind::Word);
GT_DECOMP(0x08A1E99Cu, gt::game::st_08A17710::func_08A1E99C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1EA50u, gt::game::st_08A17710::func_08A1EA50, gt::ReturnKind::Word);
