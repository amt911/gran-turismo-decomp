// Structured rewrites of functions from 08A17710 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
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
    const u32 guard = 0x08D77128u;
    const u32 descriptor = 0x08D77130u;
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

} // namespace st_08A17710
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A17710;

// Under the lock at 0x08CF6250, makes a 0x10-byte record holding a copy of the string `name` and a weak reference to
// `target`, and hands it to 0x08B5C078 with the value of 0x08A17698.
GT_FUNCTION(0x08A17710u, func_08A17710, Void, (Game &game, Ptr<Object_08808608> name, Ptr<Object_08A1256C> target)) {
    const u32 lock = 0x08CF6250u;
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_089613A8> queue = func_08A17698(game);
    func_08B88F44(game, text, name);
    put(game, holder, target);
    if (target != 0u) gt_core_object_retain_weak(game, target);
    const Ptr<Object_08A17710_record> record = func_08A5BC20(game, 0x10u, 4u);
    const u32 payload = record + 8u;
    if (payload != 0u) {
        func_08B88F44(game, payload, text);
        const u32 held = word(game, holder);
        record->fC = held;
        if (held != 0u) gt_core_object_retain_weak(game, held);
    }
    func_08B5C078(game, pointer_cast<Object_089613A8>(record), queue);
    const u32 held = word(game, holder);
    if (held != 0u) gt_core_object_release_weak(game, held);
    release_string_085(game.rt, game.ctx, word(game, text), scratch);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Compares the 64-bit value of 0x08B2E05C with the one saved at +0x280; when it is smaller, remembers +0x260 at +0x6C and
// copies the halves at +0x288 / +0x28C into +0x262 / +0x264. Ends in 0x08B21A4C.
GT_FUNCTION(0x08A18874u, func_08A18874, Void, (Game &game, Ptr<Object_08A18764> object)) {
    u32 low;
    u32 high;
    {
        Frame frame(game, 0x10u);
        const u64 current = func_08B2E05C(game);
        low = static_cast<u32>(current);
        high = static_cast<u32>(current >> 32);
        const s32 saved_high = signed_of(object->f284);
        bool earlier = signed_of(high) < saved_high;
        if (!earlier && saved_high == signed_of(high)) earlier = low < object->f280;
        if (earlier) {
            const u32 first = object->f288;
            const u32 second = object->f28C;
            object->f6C = object + 0x260u;
            object->f262 = first;
            object->f264 = second;
        }
    }
    func_08B21A4C(game, pointer_cast<Object_08B21A4C>(object));
}

// Builds a description of `object` in a text stream (name from 0x08A5D454, then the member at +0x14 or a fallback) and
// copies the text into the string `result`, which is returned.
GT_FUNCTION(0x08A1917Cu, func_08A1917C, Word, (Game &game, Ptr<Object_08A18E28> result, Ptr<Object_08A1917C_1> object)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(8u);
    const u32 member_text = frame.at(4u);
    func_08AAB5DC(game, text);
    func_08AABA8C(game, text, 0x08CA9CB0u);
    const Ptr<u8> name = func_08A5D454(game, pointer_cast<Object_08A5D454>(object));
    const u32 stream = func_08AABA8C(game, text, name);
    func_08AABA8C(game, stream, 0x08CA9CBCu);
    const u32 member = object->f14;
    if (member == 0u) {
        func_08AABA8C(game, text, 0x08CA9CC0u);
    } else {
        call_virtual(game, member, 0xCu, {member_text, member});
        func_08AAB710(game, text, member_text);
        release_string_085(game.rt, game.ctx, word(game, member_text), frame.at(1u));
    }
    func_08AABA8C(game, text, 0x08CA9CC8u);
    const Ptr<Object_08808608> characters = func_08AAB540(game, text);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(result), characters);
    release_string_085(game.rt, game.ctx, word(game, text), frame.at(0u));
    return result;
}

// Formats a path into the buffer at 0x08CF634C the first time and caches its address at 0x08CF63CC; returns it.
GT_FUNCTION(0x08A19698u, func_08A19698, Word, (Game &game)) {
    Frame frame(game, 0x90u);
    const Ptr<Object_08A19698_cache> cache = 0x08CF63CCu;
    const u32 cached = cache->f0;
    if (cached != 0u) return cached;
    const Ptr<Object_08A19698_initial> initial = 0x08C8E350u;
    const u32 directory = frame.at(0u);
    const u32 tail = initial->f4;
    const u32 head = initial->f0;
    put16(game, frame.at(4u), tail);
    put(game, directory, head);
    gt_libc_memset(game, frame.at(6u), 0u, 0x7Au);
    func_08A9FFD0(game, directory, 0x80u, 0x08CA9CF8u);
    const u32 path = 0x08CF634Cu;
    gt_libc_snprintf(game, path, 0x80u, 0x08CA9D0Cu, directory);
    cache->f0 = path;
    return path;
}

// Returns the word at +0x64, read while holding the lock at +0x68.
GT_FUNCTION(0x08A1AA6Cu, func_08A1AA6C, Word, (Game &game, Ptr<Object_08A1A8C0> object)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->f68);
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 value = object->f64;
    gt_libc_page_heap_heap_unlock(game, lock);
    return value;
}

// Registers a script object: calls its virtual +0x108 with its name, replaces the weak reference at +0x38 with the value of
// 0x08A76A94, then registers nine callbacks.
GT_FUNCTION(0x08A1BCC4u, func_08A1BCC4, Word, (Game &game, Ptr<Object_08808D54> object)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CAA104u, frame.at(1u));
    call_pointer(game, method, {object, text});
    release_string_085(game.rt, game.ctx, word(game, text), scratch);
    const Ptr<Object_08808D54> context = func_08A76A94(game);
    if (context != 0u) gt_core_object_retain_weak(game, context);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, context);
    result = func_08B8850C(game, object, 0x08CF6F14u, 0x08A1C020u);
    static constexpr u32 methods[][2] = {
        {0x08CAA134u, 0x08A1B720u}, {0x08CAA144u, 0x08A1B7B4u}, {0x08CAA154u, 0x08A1B848u}, {0x08CAA160u, 0x08A1B8DCu},
        {0x08CAA16Cu, 0x08A1B970u}, {0x08CAA178u, 0x08A1BA04u}, {0x08CAA184u, 0x08A1BA98u}, {0x08CAA194u, 0x08A1BC30u},
    };
    for (const auto &entry : methods) result = func_08B87108(game, object, entry[0], entry[1]);
    return result;
}

// Constructs the object with vtable 0x08CD0B38: a new member from 0x08B62344(1) at +0x14 and the once-only static
// descriptor at +0x18.
GT_FUNCTION(0x08A1C94Cu, func_08A1C94C, Void, (Game &game, Ptr<Object_08A1C49C> object)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(object));
    object->f0 = 0x08CD0B38u;
    const u32 member = static_cast<u32>(func_08B62344(game, 1u));
    object->f14 = member;
    const Ptr<s8> guard = 0x08D77118u;
    const Ptr<Object_08C1919C> descriptor = 0x08D77120u;
    const s32 initialised = *guard;
    if (initialised == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        descriptor->f0 = 0x08CD0D88u;
        func_08B64494(game, pointer_cast<Object_08B64494>(guard));
    }
    object->f18 = descriptor;
}

// Registers a script object: calls its virtual +0x108 with its name, replaces the weak reference at +0x38 with the value of
// 0x08A76A94, then registers twelve callbacks.
GT_FUNCTION(0x08A1D728u, func_08A1D728, Word, (Game &game, Ptr<Object_08808D54> object)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CAA370u, frame.at(1u));
    call_pointer(game, method, {object, text});
    release_string_085(game.rt, game.ctx, word(game, text), scratch);
    const Ptr<Object_08808D54> context = func_08A76A94(game);
    if (context != 0u) gt_core_object_retain_weak(game, context);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, context);
    result = func_08B8850C(game, object, 0x08CF6F14u, 0x08A1EB54u);
    static constexpr u32 methods[][2] = {
        {0x08CAA384u, 0x08A1E09Cu}, {0x08CAA390u, 0x08A1E97Cu}, {0x08CAA39Cu, 0x08A1E07Cu}, {0x08CAA3A8u, 0x08A1E95Cu},
        {0x08CAA3B4u, 0x08A1E05Cu}, {0x08CAA3C0u, 0x08A1E93Cu}, {0x08CAA3CCu, 0x08A1E430u}, {0x08CAA3D8u, 0x08A1E410u},
        {0x08CAA3E4u, 0x08A1E3F0u}, {0x08CAA3F4u, 0x08A1E3D0u}, {0x08CAA400u, 0x08A1E03Cu},
    };
    for (const auto &entry : methods) result = func_08B87108(game, object, entry[0], entry[1]);
    return result;
}

// Constructor of the object with vtable 0x08CD0A28: a 0x60C-byte member at +0x14 and the static descriptor at +0x18.
GT_FUNCTION(0x08A1EA50u, func_08A1EA50, Void, (Game &game, u32 a0)) {
    construct_with_member_085(game.rt, game.ctx, a0);
}

} // namespace gt::game

