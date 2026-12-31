// Structured rewrites of functions from 08AC4F98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC4F98 {

using namespace gt::game::structured;

namespace {

// The guest stack pointer, for the temporary buffer 0x08AC972C places below its frame.
static u32 stack_pointer_610(Runtime &rt, AllegrexContext &ctx) { return ctx.gpr[29]; }
static void set_stack_pointer_610(Runtime &rt, AllegrexContext &ctx, u32 value) { ctx.gpr[29] = value; }

} // namespace

} // namespace st_08AC4F98
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AC4F98;

// Sets the low byte of flag into object + 0x25B1 when the float at +0x25AC is zero, then unlocks object + 8.
GT_FUNCTION(0x08AC4F98u, set_flag_unless_fading_out, Word, (Game &game, Ptr<Object_08AC4F98> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 record = object + 8u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, record);
        if (object->fade_alpha == 0.0f) object->f25B1 = flag;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, record));
}

// Stream status: reports ended, position / 44100 and +0x5B8 under the lock; without a stream defers to 0x08AB9ED0.
GT_FUNCTION(0x08AC6E78u, Class_08CD6740_get_stream_status, Void, (Game &game, Ptr<Object_08AC6A10> self, Ptr<Object_08AB9E30> stream, Ptr<u8> done, Ptr<float> seconds, Ptr<Object_08AC6E78_4> extra)) {
    GT_FRAME(0x20u);
    if (stream == 0u) {
        frame.close();
        Class_08CD5FB8_clear_optional_outputs(game, pointer_cast<Object_08AB9E30>(self), stream, done, pointer_cast<u32>(seconds), address_of(extra->f0));
        return;
    }
    const Ptr<Object_08ACD404_1> lock = stream + 8u;
    RecursiveLock_acquire(game, lock);
    if (done != 0u) *done = stream->f569 ^ 1u;
    if (seconds != 0u) *seconds = static_cast<float>(stream->sample_count) / 44100.0f;
    if (extra != 0u) extra->f0 = stream->f5B8;
    frame.close();
    RecursiveLock_release(game, lock);
}

// Initialises the object: sets up its sub-objects and counters and clears the 0x400-byte buffer at +0x34.
GT_FUNCTION(0x08AC71B4u, reset_stream_playback_object, Void, (Game &game, Ptr<Object_08AC69F4> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_reset(game, address_of(self->lock));
    Class_08CD7B80_construct(game, address_of(self->f438));
    self->f438.archive_data.file_request.f4 = std::bit_cast<u32>(1.0f);
    put8(game, self + 0x565u, 0u);
    put8(game, self + 0x566u, 0u);
    self->f438.archive_data.file_request.method_table = 0u;
    put8(game, self + 0x567u, 0u);
    put(game, self + 0x558u, 0u);
    put(game, self + 0x55Cu, 0u);
    put(game, self + 0x560u, 0u);
    self->f438.archive_data.file_request.f14 = 0u;
    put8(game, self + 0x568u, 0u);
    put8(game, self + 0x569u, 0u);
    self->f438.archive_data.file_request.f1C = 0u;
    self->f438.archive_data.file_request.f20 = 0u;
    self->f438.archive_data.file_request.f24 = 0u;
    Class_08CD6790_construct(game, address_of(self->f438.archive_data.file_request.f28), self + 0x22680u, 2u);
    self->f59C = 0xFFFFFFFFu;
    self->f598 = 0xFFFFFFFFu;
    self->f594 = 0u;
    self->f5A0 = 0u;
    self->scaled_value = 0u;
    self->f5A8 = 0u;
    self->f5AC = 0u;
    self->f5B0 = 0u;
    self->f5B4 = 0u;
    self->f5B8 = 0u;
    reset_mutex_holder_fields(game, address_of(self->f5BC));
    gt_libc_memset(game, self + 0x34u, 0u, 0x400u);
    self->f4 = 0u;
    self->f0 = 0u;
}

// Under the object's lock, asks platform::atrac_add_stream_data(object + 0x2C value, argument); a negative answer sets byte +0x28 and returns 0, else returns 1.
GT_FUNCTION(0x08AC7428u, add_stream_data, Word, (Game &game, Ptr<Object_08AC6FE0> self, u32 value)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const s32 answer = platform::atrac_add_stream_data(game, self->stream_handle, value);
    u32 result = 1u;
    if (answer < 0) {
        self->f28 = 1u;
        result = 0u;
    }
    gt_libc_page_heap_heap_unlock(game, self);
    return result;
}

// Under the lock at +8, clears byte +0x566 when the float at +0x560 is zero, then hands the pending
// pointer at +0x56C to 0x08AC69C0 and clears +0x5A4.
GT_FUNCTION(0x08AC77B0u, wait_for_pending_worker, Void, (Game &game, Ptr<Object_08AC766C> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->mutex);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, lock);
    if (float_at(game, self + 0x560u) == 0.0f) put8(game, self + 0x566u, 0u);
    const u32 pending = self->worker.archive_data.file_request.f1C;
    self->worker.archive_data.file_request.f1C = 0u;
    RecursiveLock_release(game, lock);
    if (pending != 0u) wait_for_matching_entry_signal(game, pending);
    self->f5A4 = 0u;
}

// Under the lock at +8, sets byte +0x566 and builds the callback record {0x08AC8484, this} into 0x08AC79B0, storing the answer at +0x56C.
GT_FUNCTION(0x08AC7F94u, dispatch_callback_to_worker, Void, (Game &game, Ptr<Object_08AC69F4> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, lock);
    put8(game, self + 0x566u, 1u);
    put(game, frame.at(0u), 0x08AC8484u);
    put(game, frame.at(4u), self);
    const u32 first = get_ranged_priority(game, 6u, 1u);
    const u32 second = func_08B2E134(game, first);
    const u32 result = dispatch_to_free_worker(game, frame.at(0u), second);
    self->f438.archive_data.file_request.f1C = result;
    RecursiveLock_release(game, lock);
}

// Dispatches on the signed byte at object(+0x35): zero calls the virtual at vtable +0x70 of self's table, else tail-calls 0x08AD57F8(object).
GT_FUNCTION(0x08AC960Cu, Class_08CD6890_dispatch_request_by_flag, Void, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC960C_1> request, u32 word0, u32 word1, u32 word2, u32 word3, u32 word4, u32 word5)) {
    const Ptr<Object_08AD57F8> object = request->f4;
    const s32 flag = object->f35;
    if (flag == 0) {
        const Ptr<Object_08AC960C_table> table = self->method_table;
        call_address(game, table->function_pointer, {self, request, word0, word1, word2, word3, word4, word5});
    } else {
        dispatch_by_counter_and_float(game, object, request, word0, word1, word2, word3, word4, word5);
    }
}

// With both pointers non-zero, runs 0x08ABDD54 and passes its answer to 0x08B3767C(first, second, 0x08CB49A4,
// 0x08CB49AC, answer) and returns 0; else returns 0x80001000.
GT_FUNCTION(0x08ACA30Cu, format_value_string, Word, (Game &game, Ptr<Object_08ACA300>, u32 value, u32 buffer_size)) {
    const u32 first = value;
    const u32 second = buffer_size;
    GT_SHARED_FRAME(0x10u);
    if (first == 0u || second == 0u) {
        return 0x80001000u;
    }
    const u32 extra = initialize_value_once(game);
    gt_libc_snprintf(game, first, second, text_08CB49A4, text_08CB49AC.address, extra, 0u, 0u, 0u);
    return 0u;
}

// Stores the tag 0x43554F56 at self, clears +4, initialises self + 8 with 0x08ACA300 and tail-calls 0x08ACA3B8(self + 0x22C).
GT_FUNCTION(0x08ACA460u, construct_tagged_object_with_subsystems, Word, (Game &game, Ptr<Object_08ACA460> self)) {
    {
        GT_FRAME(0x10u);
        self->tag = 0x43554F56u;
        self->f4 = 0u;
        func_08ACA300(game, address_of(self->f8));
    }
    return func_08ACA3B8(game, address_of(self->f22C));
}

// Moves up to remaining bytes from source through platform::read (handle, at most 0x4000 per call) and stores the total
// at *moved_slot; a negative result goes through 0x08ACA144. Returns 0x80001000 for bad arguments.
GT_FUNCTION(0x08ACA880u, read_in_chunks, Word, (Game &game, u32, u32 handle, u32 source, u32 remaining, Ptr<Object_08ACA880_4> moved_slot)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(handle) < 0 || source == 0u || remaining == 0u || moved_slot == 0u) {
        return 0x80001000u;
    }
    u32 moved = 0u;
    for (;;) {
        const u32 chunk = remaining < 0x4001u ? remaining : 0x4000u;
        const u32 done = platform::read(game, handle, source, chunk);
        remaining -= done;
        if (done == 0u) break;
        source += done;
        if (static_cast<s32>(done) < 0) {
            const u32 result = translate_error_code(game, done);
            moved_slot->f0 = moved;
            return result;
        }
        moved += done;
        if (remaining == 0u) break;
    }
    moved_slot->f0 = moved;
    return 0u;
}

} // namespace gt::game

