// Structured rewrites of functions from 08A17710 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Constructs the object with vtable 0x08CD0A28: a new 0x60C-byte member at +0x14 and the once-only static descriptor at +0x18.
static void construct_with_member_085(Runtime &rt, AllegrexContext &ctx, u32 object) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, methods_of_mSaveDataUtilPSP);
    const u32 member = call(rt, ctx, 0x08B62344u, {0x60Cu});
    call(rt, ctx, 0x08ACB6A0u, {member});
    put(rt, member + 0x608u, 0u);
    put(rt, object + 0x14u, member);
    const u32 guard = table_save_data_is_ready;
    const u32 descriptor = &g_save_data_psp_instance;
    const s32 initialised = s8_at(rt, guard);
    give(ctx, static_cast<u32>(initialised));
    if (initialised == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, descriptor, methods_08CD0DB8);
        give(ctx, methods_08CD0DB8);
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
GT_FUNCTION(0x08A17710u, queue_named_target, Void, (Game &game, Ptr<u32> name, Ptr<Object_08A1256C> target)) {
    const u32 lock = &g_pending_request_mutex;
    GT_FRAME(0x30u);
    const u32 scratch = frame.at(0u);
    GT_LOCAL(u32[2], text, 4u);
    const u32 holder = frame.at(8u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_089613A8> queue = get_static_ring(game);
    String_copy(game, pointer_cast<Object_08B88F44>(&text[0]), name);
    text[1] = target;
    if (target != 0u) gt_core_object_retain_weak(game, target);
    const Ptr<Object_08A17710_record> record = allocate_memory(game, 0x10u, 4u);
    const u32 payload = record + 8u;
    if (payload != 0u) {
        String_copy(game, payload, &text[0]);
        const u32 held = text[1];
        record->fC = held;
        if (held != 0u) gt_core_object_retain_weak(game, held);
    }
    ListNode_hook(game, pointer_cast<Object_089613A8>(record), queue);
    const u32 held = text[1];
    if (held != 0u) gt_core_object_release_weak(game, held);
    release_string_085(game.rt, game.ctx, text[0], scratch);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Compares the 64-bit value of 0x08B2E05C with the one saved at +0x280; when it is smaller, remembers +0x260 at +0x6C and
// copies the halves at +0x288 / +0x28C into +0x262 / +0x264. Ends in 0x08B21A4C.
GT_FUNCTION(0x08A18874u, Class_08CD05F0_update_earliest_time_and_flush, Void, (Game &game, Ptr<Object_08A18764> object)) {
    u32 low;
    u32 high;
    {
        GT_FRAME(0x10u);
        const u64 current = func_08B2E05C(game);
        low = static_cast<u32>(current);
        high = static_cast<u32>(current >> 32);
        const s32 saved_high = signed_of(object->high);
        bool earlier = signed_of(high) < saved_high;
        if (!earlier && saved_high == signed_of(high)) earlier = low < object->low;
        if (earlier) {
            const u32 first = object->f288;
            const u32 second = object->f28C;
            object->header_pointer = object + 0x260u;
            object->f262 = first;
            object->f264 = second;
        }
    }
    flush_pending_item(game, pointer_cast<Object_08B21A4C>(object));
}

// Builds a description of `object` in a text stream (name from 0x08A5D454, then the member at +0x14 or a fallback) and
// copies the text into the string `result`, which is returned.
GT_FUNCTION(0x08A1917Cu, Class_08CD0618_describe_object, Word, (Game &game, Ptr<Object_08A18E28> result, Ptr<Object_08A1917C_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 8u);
    GT_LOCAL(u32, member_text, 4u);
    func_08AAB5DC(game, &text);
    append_c_string_3(game, address_of(text), text_08CA9CB0);
    const u32 name = func_08A5D454(game, pointer_cast<Object_08A5D454>(object));
    const u32 stream = append_c_string_3(game, address_of(text), name);
    append_c_string_3(game, stream, table_describe_object_stream_text);
    const u32 member = object->member;
    if (member == 0u) {
        append_c_string_3(game, address_of(text), text_08CA9CC0);
    } else {
        call_virtual(game, member, 0xCu, {address_of(member_text), member});
        append_text_3(game, address_of(text), address_of(member_text));
        release_string_085(game.rt, game.ctx, member_text, frame.at(1u));
    }
    append_c_string_3(game, address_of(text), table_describe_object_local_text);
    const Ptr<u32> characters = func_08AAB540(game, &text);
    String_copy(game, pointer_cast<Object_08B88F44>(result), characters);
    release_string_085(game.rt, game.ctx, text, frame.at(0u));
    return result;
}

// Formats a path into the buffer at 0x08CF634C the first time and caches its address at 0x08CF63CC; returns it.
GT_FUNCTION(0x08A19698u, get_cached_path, Word, (Game &game)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u8, local_6, 6u);
    const Ptr<Object_08A19698_cache> cache = &g_cached_path;
    const u32 cached = cache->cached_path;
    if (cached != 0u) return cached;
    const Ptr<Object_08A19698_initial> initial = pointer_cast<Object_08A19698_initial>(text_08C8E350);
    const u32 directory = frame.at(0u);
    const u32 tail = initial->f4;
    const u32 head = initial->head;
    put16(game, frame.at(4u), tail);
    put(game, directory, head);
    gt_libc_memset(game, &local_6, 0u, 0x7Au);
    copy_string_global_by_name(game, directory, 0x80u, text_08CA9CF8);
    const u32 path = data_cached_path;
    gt_libc_snprintf(game, path, 0x80u, text_08CA9D0C, directory);
    cache->cached_path = path;
    return path;
}

// Returns the word at +0x64, read while holding the lock at +0x68.
GT_FUNCTION(0x08A1AA6Cu, get_value_locked, Word, (Game &game, Ptr<Object_08A1A8C0> object)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(object->mutex);
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 value = object->f64;
    gt_libc_page_heap_heap_unlock(game, lock);
    return value;
}

// Registers a script object: calls its virtual +0x108 with its name, replaces the weak reference at +0x38 with the value of
// 0x08A76A94, then registers nine callbacks.
GT_FUNCTION(0x08A1BCC4u, mVoucher_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 scratch = frame.at(0u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CAA104, frame.at(1u));
    call_pointer(game, method, {object, text});
    release_string_085(game.rt, game.ctx, word(game, text), scratch);
    const Ptr<Object_08808D54> context = hObject_the_class(game);
    if (context != 0u) gt_core_object_retain_weak(game, context);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, context);
    u32 result = register_method_by_symbol(game, object, &g_method_symbol, 0x08A1C020u);
    static constexpr u32 methods[][2] = {
        {text_08CAA134, 0x08A1B720u}, {text_08CAA144, 0x08A1B7B4u}, {text_08CAA154, 0x08A1B848u}, {text_08CAA160, 0x08A1B8DCu},
        {text_08CAA16C, 0x08A1B970u}, {text_08CAA178, 0x08A1BA04u}, {text_08CAA184, 0x08A1BA98u}, {text_08CAA194, 0x08A1BC30u},
    };
    for (const auto &entry : methods) result = register_native_method(game, object, entry[0], entry[1]);
    return result;
}

// Constructs the object with vtable 0x08CD0B38: a new member from 0x08B62344(1) at +0x14 and the once-only static
// descriptor at +0x18.
GT_FUNCTION(0x08A1C94Cu, mUsbPspCommPSP_construct, Void, (Game &game, Ptr<mUsbPspCommPSP> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_mUsbPspCommPSP;
    const u32 member = static_cast<u32>(operator_new(game, 1u));
    object->f14 = member;
    const Ptr<s8> guard = &g_usb_psp_is_ready;
    const Ptr<Object_08C1919C> descriptor = &g_usb_psp_comm_instance;
    const s32 initialised = *guard;
    if (initialised == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        descriptor->method_table = pointer_cast<Object_08C1919C_0>(methods_08CD0D88);
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    object->listener = descriptor;
}

// Registers a script object: calls its virtual +0x108 with its name, replaces the weak reference at +0x38 with the value of
// 0x08A76A94, then registers twelve callbacks.
GT_FUNCTION(0x08A1D728u, mSaveDataUtilPSP_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 scratch = frame.at(0u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CAA370, frame.at(1u));
    call_pointer(game, method, {object, text});
    release_string_085(game.rt, game.ctx, word(game, text), scratch);
    const Ptr<Object_08808D54> context = hObject_the_class(game);
    if (context != 0u) gt_core_object_retain_weak(game, context);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, context);
    u32 result = register_method_by_symbol(game, object, &g_method_symbol, 0x08A1EB54u);
    static constexpr u32 methods[][2] = {
        {text_08CAA384, 0x08A1E09Cu}, {text_08CAA390, 0x08A1E97Cu}, {text_08CAA39C, 0x08A1E07Cu}, {text_08CAA3A8, 0x08A1E95Cu},
        {text_08CAA3B4, 0x08A1E05Cu}, {text_08CAA3C0, 0x08A1E93Cu}, {text_08CAA3CC, 0x08A1E430u}, {text_08CAA3D8, 0x08A1E410u},
        {text_08CAA3E4, 0x08A1E3F0u}, {text_08CAA3F4, 0x08A1E3D0u}, {text_08CAA400, 0x08A1E03Cu},
    };
    for (const auto &entry : methods) result = register_native_method(game, object, entry[0], entry[1]);
    return result;
}

// Constructor of the object with vtable 0x08CD0A28: a 0x60C-byte member at +0x14 and the static descriptor at +0x18.
GT_FUNCTION(0x08A1EA50u, mSaveDataUtilPSP_construct, Void, (Game &game, u32 object)) {
    construct_with_member_085(game.rt, game.ctx, object);
}

} // namespace gt::game

