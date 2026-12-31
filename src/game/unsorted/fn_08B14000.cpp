// Functions from 08B14000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD8.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/globals/08D4F.hpp"
#include "gt/globals/08D50.hpp"
#include "gt/globals/08D59.hpp"
#include "gt/globals/08D61.hpp"
#include "gt/globals/08D62.hpp"
#include "gt/globals/08D63.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/memory.hpp"
#include "gt/render/lists.hpp"

namespace gt::game {

using namespace structured;

// 0x08B14708: 0x08B144F0(object) with the caller's own object; v0 = its result.
GT_FUNCTION(0x08B14708u, Class_08CD7D60_check_key_block, Word, (Game &game, Ptr<Object_08B0CE24> object)) {
    GT_FRAME(0x10u);
    return is_key_block_valid(game, object);
}

// 0x08B14A18 (a0 = stream, a1 = request holder, a2 = {destination, size}): reads min(size, left) bytes of the file at
// holder+0x10. While the stream's current id still matches, the 2 KiB-and-up blocks covering the range are loaded through the
// cache (0x08B12D50) and the data copied from it; otherwise the request is restarted (0x08B1297C) and read directly
// (0x08B33E50). v0 = bytes read, or -1 with the error code at holder+4.
GT_FUNCTION(0x08B14A18u, Class_08CD7D60_read_stream_file, Word, (Game &game, Ptr<Object_08B0CE24> stream, Ptr<Object_08B1297C_1> holder, Ptr<Object_08B14A18_2> request)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B1297C_state> file = holder->state;
    u32 wanted = request->wanted;
    const u32 destination = request->destination;
    const u32 left = file->length;
    if (left < wanted) wanted = left;
    u32 id = refresh_verified_slot(game, stream);
    if (id != file->f10) {
        reopen_stream_file(game, stream, holder, id);
        id = file->f10;
    }

    u32 count = 0u;
    bool finished = false;
    if (static_cast<s32>(id) > 0) {
        const u32 offset = file->offset;
        const u32 last_block = ((wanted != 0u ? wanted - 1u : 0u) + offset) >> 16;
        u32 block = offset >> 16;
        bool cached = true;
        if (!(last_block < block)) {
            do {
                const u32 loaded = verify_block_checksum(game, stream, block);
                ++block;
                if (loaded == 0u) {
                    cached = false;
                    break;
                }
            } while (!(last_block < block));
        }
        if (cached) {
            count = read_file_with_retry(game, file->handle, destination, wanted);
            if (count == wanted) finished = id == refresh_verified_slot(game, stream);
        }
        if (!finished) (void)reopen_file_at_next_offset(game, stream, holder);
    }
    if (!finished) count = read_file_with_retry(game, file->handle, destination, wanted);

    if (static_cast<s32>(count) < 0) {
        const u32 error = classify_status_code(game, count);
        holder->f4 = error;
        return 0xFFFFFFFFu;
    }
    if (count == 0u) {
        return 0u;
    }
    const u32 source = file->offset + file->current_offset;
    xor_with_keystream(game, source, destination, count);
    platform::dcache_writeback_range(game, destination, count);
    const u32 position = file->current_offset;
    const u32 remaining = file->length;
    file->length = remaining - count;
    file->current_offset = count + position;
    return count;
}

// base constructor, then the vtable 0x08CD8ED0 at +0; returns the vtable
GT_FUNCTION(0x08B14BBCu, Class_08CD8ED0_construct, Word, (Game &game, Ptr<u32> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD8FA0_construct(game, self, first, second, third);
    *self = methods_08CD8ED0;
    return methods_08CD8ED0;
}

// base constructor, then the vtable 0x08CD8ED0 at +0
GT_FUNCTION(0x08B14BECu, Class_08CD8ED0_construct_2, Void, (Game &game, Ptr<u32> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD8FA0_construct(game, self, first, second, third);
    *self = methods_08CD8ED0;
}

GT_FUNCTION(0x08B14C1Cu, func_08B14C1C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD8ED0;
    func_08B14D58(game, self);
}

GT_FUNCTION(0x08B14C2Cu, Class_08CD8ED0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD8ED0;
    func_08B14D58(game, self);
}

GT_FUNCTION(0x08B14C3Cu, Class_08CD8ED0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD8ED0;
    {
        GT_FRAME(0x10u);
        func_08B14D58(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B14C70u, func_08B14C70, Void, (Game &)) {
}

GT_FUNCTION(0x08B14C78u, func_08B14C78, Void, (Game &)) {
}

// constructor, then the node at +0xA8 goes to the head of the list g_global_list_head
GT_FUNCTION(0x08B14CBCu, func_08B14CBC, Word, (Game &game, Ptr<Object_08B14CBC> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD8ED0_construct_2(game, address_of(self->f0), first, second, third);
    const u32 old_head = g_global_list_head;
    const Ptr<Object_08B14CBC_result> node = address_of(self->node);
    node->owner = self;
    node->f0 = old_head;
    g_global_list_head = node;
    return node;
}

// base constructor, then the vtable 0x08CD8FA0 at +0
GT_FUNCTION(0x08B14CF8u, Class_08CD8FA0_construct, Void, (Game &game, Ptr<u32> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD90B8_construct(game, pointer_cast<Object_08B165AC>(self), first, second, third);
    *self = methods_08CD8FA0;
}

// base constructor, then the vtable 0x08CD8FA0 at +0
GT_FUNCTION(0x08B14D28u, Class_08CD8FA0_construct_2, Void, (Game &game, Ptr<u32> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD90B8_construct(game, pointer_cast<Object_08B165AC>(self), first, second, third);
    *self = methods_08CD8FA0;
}

GT_FUNCTION(0x08B14D58u, func_08B14D58, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD8FA0;
    func_08B1666C(game, pointer_cast<Object_08B165AC>(self));
}

GT_FUNCTION(0x08B14D68u, Class_08CD8FA0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD8FA0;
    func_08B1666C(game, pointer_cast<Object_08B165AC>(self));
}

GT_FUNCTION(0x08B14D78u, Class_08CD8FA0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD8FA0;
    {
        GT_FRAME(0x10u);
        func_08B1666C(game, pointer_cast<Object_08B165AC>(self));
    }
    operator_delete(game, self);
}

// uppercase_after_prefix(_, char *name, n): when name starts with the 6 characters at 0x08CB4C04 (compare_string_prefix
// gives 0), characters 6..n-1 are upper-cased.
GT_FUNCTION(0x08B14DACu, uppercase_after_prefix, Void, (Game &game, u32, Ptr<u8> name, u32 n)) {
    u32 differs;
    {
        GT_FRAME(0x10u);
        differs = compare_string_prefix(game, name, text_08CB4C04, 6u);
    }
    if (differs != 0u || n < 7u) return;
    for (u32 i = 6u; i != n; ++i) {
        const auto c = s8(name[i]);
        const u32 answer = static_cast<u32>(c - 97) < 26u ? 1u : 0u;
        if (answer != 0u) name[i] = static_cast<u8>(c - 32);
    }
}

GT_FUNCTION(0x08B14EC0u, remove_file_2, Word, (Game &game, u32, u32 argument_value)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = platform::remove(game, argument_value);
    }
    if (static_cast<s32>(answer) < 0) {
        return classify_status_code(game, answer);
    }
    return 0u;
}

// Runs the step and reports its error; 0 on success.
GT_FUNCTION(0x08B14EF4u, rename_file_2, Word, (Game &game, u32, u32 old_path, u32 new_path)) {
    u32 status = 0u;
    {
        GT_FRAME(0x10u);
        status = platform::rename(game, old_path, new_path);
    }
    if (static_cast<s32>(status) < 0) {
        return classify_status_code(game, status);
    }
    return 0u;
}

// Runs the call with 0x1ED and reports its error; 0 on success.
GT_FUNCTION(0x08B14F2Cu, make_directory_2, Word, (Game &game, u32, u32 path)) {
    u32 status = 0u;
    {
        GT_FRAME(0x10u);
        status = platform::mkdir(game, path, 0x1ED);
    }
    if (static_cast<s32>(status) < 0) {
        return classify_status_code(game, status);
    }
    return 0u;
}

GT_FUNCTION(0x08B14F64u, remove_directory_2, Word, (Game &game, u32, u32 argument_value)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = platform::rmdir(game, argument_value);
    }
    if (static_cast<s32>(answer) < 0) {
        return classify_status_code(game, answer);
    }
    return 0u;
}

GT_FUNCTION(0x08B14F98u, func_08B14F98, Word, (Game &game, u32, Ptr<Object_08B14F98_1> object)) {
    object->f4 = 2u;
    return 0u;
}

// constructor, then the node at +0xA8 goes to the head of the list g_global_list_head
GT_FUNCTION(0x08B14FE4u, func_08B14FE4, Word, (Game &game, Ptr<Object_08B14FE4> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD8FA0_construct_2(game, address_of(self->f0), first, second, third);
    const u32 old_head = g_global_list_head;
    const Ptr<Object_08B14FE4_result> node = address_of(self->node);
    node->owner = self;
    node->old_head = old_head;
    g_global_list_head = node;
    return node;
}

// Object a1: when word(+0xC) is set, stores 2 at +4 and returns -1. Otherwise calls platform::write(word(+0x10), word(a2 + 4),
// word(a1)); a negative result goes through 0x08B1830C and is stored at +4. Returns the call's result (-1 on the first branch).
GT_FUNCTION(0x08B15020u, write_file_3, Word, (Game &game, u32, Ptr<Object_08B15020_1> self, Ptr<Object_08B15020_2> request)) {
    GT_FRAME(0x10u);
    u32 result = 0xFFFFFFFFu;
    if (self->fC != 0u) {
        self->f4 = 2u;
    } else {
        result = platform::write(game, self->handle, request->f0, request->size);
        if (static_cast<s32>(result) < 0) {
            const u32 status = classify_status_code(game, result);
            self->f4 = status;
        }
    }
    return result;
}

// 0x08B15360 (a0 = an argument of the first call, a1 = a holder): 0x08B104F8(a0, a1), then the status
// 0x08B33A24(a1[4]); a negative status is turned into a value by 0x08B1830C that goes to a1[1]. v0 = the status.
GT_FUNCTION(0x08B15360u, detach_and_close_handle, Word, (Game &game, u32 self, Ptr<Object_08B104F8_1> holder)) {
    GT_FRAME(0x10u);
    detach_and_release_object_2(game, self, holder);
    const u32 status = close_handle_with_retry(game, holder->handle);
    if (static_cast<s32>(status) < 0) {
        const u32 converted = classify_status_code(game, status);
        holder->f4 = converted;
    }
    return status;
}

// 0x08B153B0(a0?, a1 = a record, a2 = a pointer pair): calls 0x08B33E50(a0 = [a1+0x10], a1 = [a2], a2 = [a2+4]); the result is kept, and when it is
// negative 0x08B1830C(result) runs and its result is stored at [a1+4]. Returns the first result.
GT_FUNCTION(0x08B153B0u, read_file_and_record_error, Word, (Game &game, u32, Ptr<Object_08B153B0_1> record, Ptr<Object_08B153B0_2> pair_value)) {
    GT_FRAME(0x10u);
    const u32 target = record->target;
    const u32 size = pair_value->size;
    const u32 data = pair_value->f0;
    const u32 result = read_file_with_retry(game, target, data, size);
    if (static_cast<s32>(result) < 0) {
        record->status_code = classify_status_code(game, result);
    }
    return result;
}

GT_FUNCTION(0x08B154C0u, func_08B154C0, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08B154C8u, func_08B154C8, Word, (Game &)) {
    return &g_aligned_read_mutex;
}

// Constructor: points at the static buffer, capacity 0x8000.
GT_FUNCTION(0x08B15530u, construct_static_buffer, Word, (Game &game, Ptr<Object_08B15530> self)) {
    self->f0 = data_static_buffer;
    self->size = 0x8000u;
    return self;
}

// 0x08B1554C (a0 = handle, a1 = destination, a2 = length): reads `length` bytes for the handle through 0x08B0C650 into the destination:
// a first chunk up to the next 16-byte boundary, then blocks of up to 0x8000 bytes through the staging buffer 0x08D47880 (copied out in
// 128- and 16-byte pieces), then the sub-16-byte tail. v0 = the length, or the first negative answer. The lock 0x08D47840 brackets it.
GT_FUNCTION(0x08B1554Cu, read_in_aligned_chunks, Word, (Game &game, u32 handle, u32 destination, u32 length)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    put(game, frame.at(0x58u), handle);
    put(game, frame.at(0x5Cu), length);
    gt_libc_page_heap_heap_lock(game, &g_aligned_read_mutex);
    u32 result = 0u; // s2
    u32 pending = length;
    put(game, frame.at(0x20u), pending);
    [&]() {
        const u32 misalignment = destination & 0xFu;
        if (misalignment != 0u) {
            u32 chunk = 0x10u - misalignment;
            if (length < chunk) chunk = length;
            put(game, frame.at(0x10u), destination);
            put(game, frame.at(0x14u), chunk);
            pending = length - chunk;
            put(game, frame.at(0x20u), pending);
            destination += chunk;
            result = forward_value_with_flag(game, handle, frame.at(0x10u));
            if (static_cast<s32>(result) < 0) return;
        }
        auto tail = [&]() {
            local_0[0] = destination;
            local_0[1] = pending;
            result = forward_value_with_flag(game, handle, address_of(local_0[0]));
            if (static_cast<s32>(result) < 0) return;
            result = length;
        };
        if (pending < 0x10u) {
            if (pending == 0u) {
                result = length;
                return;
            }
            tail();
            return;
        }
        for (;;) {
            u32 bulk = pending & ~0xFu;
            if (bulk == 0u) {
                tail();
                return;
            }
            if (bulk > 0x7FFFu) bulk = 0x8000u;
            pending -= bulk;
            put(game, frame.at(0x20u), pending);
            local_8[0] = data_static_buffer;
            local_8[1] = bulk;
            result = forward_value_with_flag(game, handle, address_of(local_8[0]));
            if (static_cast<s32>(result) < 0) return;
            u32 source = data_static_buffer;
            const u32 blocks = bulk >> 7;
            const u32 units = (bulk >> 4) & 7u;
            for (u32 b = 0; b < blocks; ++b) {
                u32 words[32];
                for (u32 k = 0; k < 32u; ++k) words[k] = word(game, source + 4u * k);
                for (u32 k = 0; k < 32u; ++k) put(game, destination + 4u * k, words[k]);
                source += 0x80u;
                destination += 0x80u;
            }
            for (u32 u = 0; u < units; ++u) {
                u32 words[4];
                for (u32 k = 0; k < 4u; ++k) words[k] = word(game, source + 4u * k);
                for (u32 k = 0; k < 4u; ++k) put(game, destination + 4u * k, words[k]);
                source += 0x10u;
                destination += 0x10u;
            }
            if (pending >= 0x10u) continue;
            if (pending == 0u) {
                result = length;
                return;
            }
            tail();
            return;
        }
    }();
    gt_libc_page_heap_heap_unlock(game, &g_aligned_read_mutex);
    return result;
}

GT_FUNCTION(0x08B1587Cu, func_08B1587C, Word, (Game &game)) {
    return gt_libc_page_heap_heap_lock(game, &g_light_mutex);
}

GT_FUNCTION(0x08B15888u, func_08B15888, Word, (Game &game)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_light_mutex));
}

// Sets a pair in the 512-entry table.
GT_FUNCTION(0x08B15894u, set_table_pair, Void, (Game &game, u32 index, u32 low_value, u32 high_value)) {
    if (index < 0x200u) {
        put(game, &g_pair_table + (index << 3), low_value);
        put(game, &g_pair_table + (index << 3) + 0x4u, high_value);
    }
}

GT_FUNCTION(0x08B15934u, func_08B15934, Word, (Game &game, Ptr<Object_08B15934> self)) {
    self->method_table = methods_08CD9070;
    return func_08B0C23C(game, pointer_cast<Object_08B0C23C>(self));
}

GT_FUNCTION(0x08B15944u, Class_08CD9070_destroy, Word, (Game &game, Ptr<Object_08B15934> self)) {
    self->method_table = methods_08CD9070;
    return func_08B0C23C(game, pointer_cast<Object_08B0C23C>(self));
}

GT_FUNCTION(0x08B15954u, Class_08CD9070_destroy_and_free, Void, (Game &game, Ptr<Object_08B15934> self)) {
    self->method_table = methods_08CD9070;
    {
        GT_FRAME(0x10u);
        func_08B0C23C(game, pointer_cast<Object_08B0C23C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B159BCu, destroy_08cd9070_member, Void, (Game &game, Ptr<Object_08B159BC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08B159BC_0>(methods_08CD9088);
        Class_08CD9070_destroy(game, address_of(self->fF8));
    }
    func_08B0DDDC(game, self + 0x0u);
}

GT_FUNCTION(0x08B159F4u, Class_08CD9088_destroy, Void, (Game &game, Ptr<Object_08B159BC> self)) {
    self->method_table = pointer_cast<Object_08B159BC_0>(methods_08CD9088);
    {
        GT_FRAME(0x10u);
        Class_08CD9070_destroy(game, address_of(self->fF8));
    }
    func_08B0DDDC(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08B15A2Cu, Class_08CD9088_destroy_and_free, Void, (Game &game, Ptr<Object_08B159BC> self)) {
    self->method_table = pointer_cast<Object_08B159BC_0>(methods_08CD9088);
    {
        GT_FRAME(0x10u);
        Class_08CD9070_destroy(game, address_of(self->fF8));
        func_08B0DDDC(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

// call_helper_then_virtual_4(_, object): func_08B0EA58(object), then the virtual +0x4 of the object when set (tail call).
GT_FUNCTION(0x08B15AC8u, call_helper_then_virtual_4, Void, (Game &game, u32, Ptr<Object_08AC0248_1> object)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B0EA58(game, object);
    }
    if (object == 0u) return;
    call_slot(game, object, 4u, {object});
}

// stores `first` at +0x34 and `second` at +0x38 of the object that self->f54 points to
GT_FUNCTION(0x08B15B10u, func_08B15B10, Void, (Game &game, Ptr<Object_08B159BC> self, u32 first, u32 second)) {
    const Ptr<Object_08B15934> object = self->f54;
    object->f38 = second;
    object->f34 = first;
}

// Static constructor/destructor: clears the table and registers, or unregisters.
GT_FUNCTION(0x08B15B20u, init_or_destroy_table, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) return 0x08D50000u;
        for (Ptr<Object_08B15B20_entry> entry = &g_pair_table; entry != data_pair_table_end; ++entry) {
            entry->f0 = 0u;
            entry->f4 = 0u;
        }
        return LightMutex_create(game, &g_light_mutex);
    } else if (initialize == 0u && priority == 0xFFFFu) {
        return LightMutex_delete_mutex(game, &g_light_mutex);
    }
    return 0xFFFFu;
}

// Clears a byte of the object at +0x54 and copies a pair into it.
GT_FUNCTION(0x08B15B98u, set_child_pair_and_clear_flag, Word, (Game &game, Ptr<Object_08B15B98> self, Ptr<Object_08B15B98_1> source_pair)) {
    const Ptr<Object_08B15B98_result> object = self->child;
    object->f30 = 0u;
    const u32 second = source_pair->f4;
    const u32 first = source_pair->f0;
    object->f2C = second;
    object->f28 = first;
    return object;
}

// Clears a pair in the 512-entry table.
GT_FUNCTION(0x08B15BB4u, clear_table_pair, Void, (Game &game, u32 index)) {
    if (index < 0x200u) {
        put(game, &g_pair_table + (index << 3), 0u);
        put(game, &g_pair_table + (index << 3) + 0x4u, 0u);
    }
}

// 0x08B15BDC (a0 = object): 0x08B0CDC8 then five fields stored (vtable +0, +0x18, +0x34, +0x38 = 0x200, +0x1C = 0).
// v0 ends as the last stored constant, v1 as 0x200.
GT_FUNCTION(0x08B15BDCu, Class_08CD9070_construct_2, Word, (Game &game, Ptr<Object_08B15934> self)) {
    GT_FRAME(0x10u);
    Class_08CD7B68_construct_3(game, pointer_cast<Object_08B0C23C>(self));
    self->f18 = 0x08B15FC0u;
    self->method_table = methods_08CD9070;
    self->f34 = &g_pair_table;
    self->f38 = 0x200u;
    self->f1C = 0u;
    return &g_pair_table;
}

// create_record_with_pair(_, key{a, b}) -> the record r = create_and_init_object(...) (0 when none): its +0x14 byte = 1, +0x30 byte = 0,
// +0x28 / +0x2C of its +0xF8 block = the pair, +0x7C = 0.
GT_FUNCTION(0x08B15F40u, create_record_with_pair, Word, (Game &game, u32 self, Ptr<Object_08B15F40_1> key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B159BC> record = create_and_init_object(game, self);
    if (record == 0u) return record;
    const Ptr<Object_08B15934> block = address_of(record->fF8);
    block->f30 = 0u;
    const u32 second = key->f4;
    const u32 first = key->f0;
    block->f14 = 1u;
    block->f28 = first;
    block->f2C = second;
    record->f7C = 0u;
    return record;
}

// 0x08B15F8C: base constructor, vtable 0x08CD9088 at +0, tail Class_08CD9070_construct_3(this + 0xF8).
GT_FUNCTION(0x08B15F8Cu, Class_08CD9088_construct_2, Word, (Game &game, Ptr<Object_08B159BC> self)) {
    GT_FRAME(0x10u);
    Class_08CD7C38_construct(game, pointer_cast<Object_08B0DC34>(self));
    self->method_table = pointer_cast<Object_08B159BC_0>(methods_08CD9088);
    frame.close();
    return Class_08CD9070_construct_3(game, address_of(self->fF8));
}

// Reads a PAC archive through the open file of `loader` and hands each entry to its handler or places it in the buffer. Returns the
// bytes used, or a negative result with the error code at loader +4 (0xF busy, 3 memory, 5 reading, 2 magic, 0x15 a handler).
// Loader: +8 file (+0xB8 size), +0x20 busy, +0x28 buffer, +0x2C size limit, +0x30 buffer owned, +0x34 handlers, +0x38 typed handlers.
GT_FUNCTION(0x08B15FC0u, load_pac_archive, Word, (Game &game, u32, Ptr<Object_08AC0290_1> loader)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    const auto fail = [&](u32 code) -> u32 {
        close_open_file_through_device(game, loader);
        loader->f4 = code;
        return 0xFFFFFFFFu;
    };
    const auto fail_read = [&](u32 result) -> u32 {
        close_open_file_through_device(game, loader);
        loader->f4 = 5u;
        return result;
    };
    // A byte-reversed word at `address`, any alignment.
    const auto reverse = [&](Ptr<Object_08B15FC0_address_reverse> address) {
        const u32 byte0 = u8_at(game, address);
        const u32 byte1 = u8_at(game, address + 1u);
        const u32 byte2 = u8_at(game, address + 2u);
        const u32 byte3 = u8_at(game, address + 3u);
        put8(game, address, byte3);
        put8(game, address + 1u, byte2);
        put8(game, address + 2u, byte1);
        put8(game, address + 3u, byte0);
    };
    // The handler record of an entry: its first halfword indexes a table of 8-byte records when loader +0x38 is not negative,
    // else every entry shares the record at +0x34.
    const auto handler_of = [&](Ptr<u16> entry) -> u32 {
        if (s32_at(game, loader + 0x38u) >= 0) return loader->archive_data.recursive_lock.first_node + *entry * 8u;
        return loader->archive_data.recursive_lock.first_node;
    };

    const u32 file_size = word(game, loader->stream + 0xB8u);
    u32 limit = loader->archive_data.recursive_lock.head;
    Ptr<Object_08B0C9B8_buffer> buffer = pointer_cast<Object_08B0C9B8_buffer>(loader->archive_data.recursive_lock.f4);
    if (loader->archive_data.method_table != 0u) {
        loader->f4 = 0xFu;
        return 0xFFFFFFFFu;
    }
    if (file_size < limit) limit = file_size;
    const u32 opened = open_file_through_device(game, loader);
    if (signed_of(opened) < 0) return opened;
    u32 size = limit;
    if (buffer == 0u) {
        size = limit != 0u ? limit : 0x800u;
        buffer = allocate_rounded_to_64(game, size, 1u);
        if (buffer == 0u) return fail(3u);
        put8(game, loader + 0x30u, 1u);
    }
    loader->archive_data.recursive_lock.f4 = pointer_cast<Object_08B34748_answer>(buffer);
    if (size < 0x40u) return fail(3u);

    // {buffer, size} pairs for the reads.
    local_10[1] = 0x40u;
    local_10[0] = buffer;
    const u32 header_read = forward_value_with_flag(game, loader, address_of(local_10[0]));
    if (signed_of(header_read) < 0) return fail_read(header_read);

    u32 native = 0u;
    const u32 magic = word(game, buffer);
    if (magic == 0x4C434150u || magic == 0x50414342u) {
        native = 1u;
    } else if (magic == 0x42434150u || magic == 0x5041434Cu) {
        for (u32 offset = 4u; offset < 0x40u; offset += 4u) reverse(buffer + offset);
    } else {
        return fail(2u);
    }
    Ptr<Object_08B0C9B8_buffer> header = buffer;  // where the entry count is read: the buffer, or its grown copy
    const u32 table_size = buffer->table_count * 16u;
    const u32 start = table_size + 0x40u;
    if (size < start) {
        if (u8_at(game, loader + 0x30u) == 0u) return fail(3u);
        buffer = gt_libc_realloc(game, address_of(buffer->f0), start);
        header = buffer;
        if (buffer == 0u) return fail(3u);
        size = start;
    }
    local_8[0] = buffer + 0x40u;
    local_8[1] = table_size;
    const u32 table_read = forward_value_with_flag(game, loader, address_of(local_8[0]));
    if (signed_of(table_read) < 0) return fail_read(table_read);

    const auto count = [&] { return u32(header->table_count); };
    // A foreign-endian archive: each entry's two halfwords and three words are byte-reversed.
    if (native == 0u) {
        for (u32 index = 0u; index < count(); ++index) {
            const Ptr<Object_08B15FC0_entry> entry = address_of(buffer->entries[index]);
            const u32 byte0 = u8_at(game, entry);
            const u32 byte1 = u8_at(game, entry + 1u);
            const u32 byte2 = entry->f2;
            const u32 byte3 = entry->f3;
            put8(game, entry, byte1);
            put8(game, entry + 1u, byte0);
            entry->f2 = byte3;
            entry->f3 = byte2;
            reverse(address_of(entry->f4));
            reverse(address_of(entry->f8));
            reverse(address_of(entry->fC));
        }
    }
    // The handlers' state, at frame +0x18: loader, size, buffer, native, index, entry, cursor, room, file position.
    const u32 state = frame.at(0x18u);
    if (u8_at(game, loader + 0x30u) != 0u) {
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x34u), 0u);
        put(game, frame.at(0x1Cu), size);
        put(game, frame.at(0x18u), loader);
        put(game, frame.at(0x20u), buffer);
        put8(game, frame.at(0x24u), native);
        put(game, frame.at(0x38u), size);
        for (u32 index = 0u; index < count(); ++index) {
            const Ptr<Object_08B15FC0_entry> entry = address_of(buffer->entries[index]);
            put(game, frame.at(0x28u), index);
            put(game, frame.at(0x2Cu), entry);
            const Ptr<Object_08B15FC0_handler> handler = handler_of(address_of(entry->f0));
            if (handler != 0u && handler->f0 != 0u) {
                if (signed_of(call_address(game, handler->f0, {handler->f4, state, 1u}).v0) < 0) return fail(0x15u);
                continue;
            }
            put(game, frame.at(0x1Cu), word(game, frame.at(0x1Cu)) + entry->f4.f0 + entry->fC.f0);
        }
        const u32 needed = word(game, frame.at(0x1Cu));
        if (size != needed) {
            buffer = gt_libc_realloc(game, address_of(buffer->f0), needed);
            header = buffer;
            size = needed;
            if (buffer == 0u) return fail(3u);
        }
    }
    put8(game, frame.at(0x24u), native);
    put(game, frame.at(0x34u), size - start);
    put(game, frame.at(0x30u), buffer + start);
    put(game, frame.at(0x1Cu), size);
    put(game, frame.at(0x18u), loader);
    put(game, frame.at(0x20u), buffer);
    put(game, frame.at(0x38u), start);
    for (u32 index = 0u; index < count(); ++index) {
        const Ptr<Object_08B15FC0_entry> entry = address_of(buffer->entries[index]);
        const u32 gap = entry->f8.f0 - word(game, frame.at(0x38u));
        const u32 bytes = entry->fC.f0;
        if (signed_of(feed_data_in_chunks(game, loader, gap)) < 0) return fail(5u);
        put(game, frame.at(0x28u), index);
        const u32 position = gap + word(game, frame.at(0x38u));
        put(game, frame.at(0x38u), position);
        put(game, frame.at(0x2Cu), entry);
        const Ptr<Object_08B15FC0_handler_v2> handler = handler_of(address_of(entry->f0));
        if (handler != 0u && handler->f0 != 0u) {
            if (signed_of(call_address(game, handler->f0, {handler->f4, state, 0u}).v0) < 0) return fail(0x15u);
        } else {
            const u32 mask = entry->f4.f0 - 1u;
            const u32 cursor = word(game, frame.at(0x30u));
            const u32 placed = (mask + cursor) & ~mask;
            entry->f8.f0 = placed;
            const u32 room = word(game, frame.at(0x34u)) - (placed - cursor);
            put(game, frame.at(0x30u), placed);
            put(game, frame.at(0x34u), room);
            if (room < bytes) return fail(3u);
            local_0[0] = placed;
            local_0[1] = bytes;
            if (signed_of(forward_value_with_flag(game, loader, address_of(local_0[0]))) < 0) return fail(0x15u);
        }
        put(game, frame.at(0x38u), bytes + word(game, frame.at(0x38u)));
    }
    const u32 used = word(game, frame.at(0x30u)) - buffer;
    const u32 closed = close_open_file_through_device(game, loader);
    if (signed_of(closed) >= 0) return used;
    return signed_of(used) >= 0 ? closed : used;
}

// base constructor 0x08B11830, then +0x10, the vtable 0x08CD90B8, +0xA0 and +0xA4; returns the vtable
GT_FUNCTION(0x08B1660Cu, Class_08CD90B8_construct_2, Word, (Game &game, Ptr<Object_08B165AC> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    Class_08CD7CA8_construct(game, pointer_cast<Object_08B11830>(self));
    self->f10 = third;
    self->method_table = methods_08CD90B8;
    self->fA0 = first;
    self->fA4 = second;
    return methods_08CD90B8;
}

GT_FUNCTION(0x08B1666Cu, func_08B1666C, Void, (Game &game, Ptr<Object_08B165AC> self)) {
    self->method_table = methods_08CD90B8;
    destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(self));
}

GT_FUNCTION(0x08B1667Cu, Class_08CD90B8_destroy, Void, (Game &game, Ptr<Object_08B165AC> self)) {
    self->method_table = methods_08CD90B8;
    destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(self));
}

GT_FUNCTION(0x08B1668Cu, Class_08CD90B8_destroy_and_free, Void, (Game &game, Ptr<Object_08B165AC> self)) {
    self->method_table = methods_08CD90B8;
    {
        GT_FRAME(0x10u);
        destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B166C0u, is_under_base_path, Word, (Game &game, Ptr<Object_08B166C0> self, u32 path)) {
    const u32 object = self->fA4;
    GT_FRAME(0x10u);
    return is_path_prefix(game, object, path);
}

GT_FUNCTION(0x08B166DCu, has_newer_path_match_2, Word, (Game &game, Ptr<Object_08B166DC> self)) {
    const u32 object = self->fA4;
    GT_FRAME(0x10u);
    return has_newer_path_match(game, object);
}

GT_FUNCTION(0x08B16814u, func_08B16814, Void, (Game &)) {
}

// func_08B1284C with other constants:
GT_FUNCTION(0x08B1681Cu, func_08B1681C, Word, (Game &game, u32, Ptr<Object_08B1681C_1> object)) {
    return object->f50;
}

GT_FUNCTION(0x08B169CCu, reset_records_and_set_two, Word, (Game &game, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<u32> self = value;
        reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(self));
        *self = 2u;
        return self;
    }
}

// copy_name_if_fits(this, _, char *out, n) -> whether this's name (virtual +0xA0, func_08B17A98) fits in n: then
// it is copied to out (libc_strcpy); the name is released (func_08B17AA8).
GT_FUNCTION(0x08B169FCu, copy_name_if_fits, Word, (Game &game, Ptr<Object_08B169FC> self, u32 a1, u32 out, u32 n)) {
    GT_FRAME(0x20u);
    const u32 name = call_pointer(game, self->f0->fA0, {self, a1, out, n}).v0;
    const u32 text = func_08B17A98(game, name);
    u32 fits = 0u;
    if (gt_libc_strlen(game, text) < n) {
        fits = 1u;
        (void)libc_strcpy(game, out, text);
    }
    (void)func_08B17AA8(game, name);
    return fits;
}

GT_FUNCTION(0x08B16A8Cu, Class_08CD90B8_reset_records_and_set_two, Word, (Game &game, Ptr<Object_08B165AC> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B165AC> self = value;
        reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(self));
        self->method_table = 2u;
        return self;
    }
}

GT_FUNCTION(0x08B16ABCu, Class_08CD90B8_reset_records_and_set_two_2, Word, (Game &game, Ptr<Object_08B165AC> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B165AC> self = value;
        reset_fields_and_records(game, pointer_cast<Object_08B0CE58>(self));
        self->method_table = 2u;
        return self;
    }
}

GT_FUNCTION(0x08B16AECu, func_08B16AEC, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16AF4u, func_08B16AF4, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16AFCu, func_08B16AFC, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16B04u, func_08B16B04, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16B0Cu, func_08B16B0C, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16B14u, func_08B16B14, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B17044u, func_08B17044, Word, (Game &game)) {
    return update_counter_and_wake_waiters(game, pointer_cast<Object_08B18088>(&g_global_waiters));
}

GT_FUNCTION(0x08B17050u, Class_08CD9188_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9630_construct(game, pointer_cast<Object_08B24D3C>(self));
    *self = methods_08CD9188;
    return methods_08CD9188;
}

GT_FUNCTION(0x08B17080u, Class_08CD9188_construct_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9630_construct(game, pointer_cast<Object_08B24D3C>(self));
    *self = methods_08CD9188;
    return methods_08CD9188;
}

GT_FUNCTION(0x08B170B0u, func_08B170B0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9188;
    return func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
}

GT_FUNCTION(0x08B170C0u, Class_08CD9188_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9188;
    return func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
}

GT_FUNCTION(0x08B170D0u, Class_08CD9188_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9188;
    {
        GT_FRAME(0x10u);
        func_08B24D3C(game, pointer_cast<Object_08B24D3C>(self));
    }
    operator_delete(game, self);
}

// 0x08B1728C (a0 = object): 0x08B0CC04 primes the 0x130-byte block at sp, the object's state words are set (-1 at
// +0x19F8, the block's address at +0x19E0, the byte at +0x19DC and the words at +0x19EC, +0x19F0, +0x19FC zero, the
// last one in the call's delay slot), the six members from +0x18D4 to +0x19B0 are primed with 0x08B28C74 and
// 0x08B0C808(sp) finishes.
GT_FUNCTION(0x08B1728Cu, signal_all_waiters, Void, (Game &game, Ptr<Object_08B1728C> self)) {
    GT_FRAME(0x130u);
    Class_08CD7B80_construct(game, frame.at(0u));
    put(game, self + 0x19F8u, 0xFFFFFFFFu);
    put(game, self + 0x19E0u, frame.at(0u));
    put8(game, self + 0x19DCu, 0u);
    put(game, self + 0x19FCu, 0u);
    put(game, self + 0x19F0u, 0u);
    put(game, self + 0x19ECu, 0u);
    signal_waiter_locked(game, address_of(self->f18D4));
    signal_waiter_locked(game, self + 0x1900u);
    signal_waiter_locked(game, self + 0x192Cu);
    signal_waiter_locked(game, self + 0x1958u);
    signal_waiter_locked(game, self + 0x1984u);
    signal_waiter_locked(game, self + 0x19B0u);
    Class_08CD7B80_destroy(game, frame.at(0u));
}

// ---- 0x08B17308: when this->+0x19DD is set, clear +0x19F0 and +0x19EC, 0x08B28C74(this + 0x1984),
// 0x08B28C44(this + 0x1900), then the flag. v0 = the last callee's. ----
GT_FUNCTION(0x08B17308u, Class_08CD91A0_stop_active_request, Word, (Game &game, Ptr<Object_08B17118> self)) {
    GT_FRAME(0x10u);
    const u32 flag = u8_at(game, self + 0x19DDu);
    if (flag == 0u) {
        return 0u;
    }
    put(game, self + 0x19F0u, 0u);
    put(game, self + 0x19ECu, 0u);
    signal_waiter_locked(game, self + 0x1984u);
    const u32 result = wait_for_signal_locked(game, self + 0x1900u);
    put8(game, self + 0x19DDu, 0u);
    return result;
}

// Takes the current pair of the table and hands it to signal_waiter_locked.
GT_FUNCTION(0x08B1734Cu, Class_08CD91A0_publish_current_pair_and_signal, Word, (Game &game, Ptr<Object_08B17118> self)) {
    const u32 entry = (self->f1874 << 3u) + self;
    const u32 first = word(game, entry + 0x1868u);
    const u32 second = word(game, entry + 0x1864u);
    put(game, self + 0x19E8u, first);
    put(game, self + 0x19E4u, second);
    return signal_waiter_locked(game, self + 0x192Cu);
}

// 0x08B173EC (a0 = an object): 0x08B28C44(object + 0x18D4) and, while the byte at +0x19DC stays non-zero,
// 0x08B17240(object) and 0x08B28C74(object + 0x1900); v0 is the byte that ended the loop (0).
GT_FUNCTION(0x08B173ECu, run_worker_loop, Word, (Game &game, Ptr<Object_08B17240> self)) {
    GT_FRAME(0x10u);
    for (;;) {
        wait_for_signal_locked(game, address_of(self->signal));
        const u32 flag = u8_at(game, self + 0x19DCu);
        if (flag == 0u) return flag;
        set_field_and_run_locked(game, self);
        signal_waiter_locked(game, self + 0x1900u);
    }
}

// Raises the flag at +0x19DC and passes on.
GT_FUNCTION(0x08B17444u, func_08B17444, Word, (Game &game, Ptr<Object_08B17240> self)) {
    put8(game, self + 0x19DCu, 0x1u);
    return run_worker_loop(game, self);
}

GT_FUNCTION(0x08B17450u, run_device_service_loop, Word, (Game &game, Ptr<Object_08B17450> self)) {
    u32 result = 0u;
    // Service loop: while the active flag is set, poll the stream and publish an error code.
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x10);
    for (;;) {
        wait_for_signal_locked(game, lock);
        const u32 active = u8_at(game, self + 0x19DC);
        result = active;
        if (active == 0) break;
        const u32 status = forward_value_to_device_2(game, word(game, self + 0x19E0), self + 0x19E4);
        if (static_cast<s32>(status) < 0) {
            const u32 handler = word(game, self + 0x19FC);
            put(game, self + 0x19F8, status);
            if (handler != 0) {
                const Ptr<Object_08B0C6B8> stream = word(game, self + 0x19E0);
                stream->f8->fEC = handler;
            }
            signal_waiter_locked(game, self + 0x1958);
        } else {
            signal_waiter_locked(game, self + 0x1958);
        }
    }
    return result;
}

// func_08B17444 with other constants:
GT_FUNCTION(0x08B174C8u, func_08B174C8, Word, (Game &game, Ptr<Object_08B17450> self)) {
    put8(game, self + 0x19DCu, 0x1u);
    return run_device_service_loop(game, self);
}

// 0x08B174D4: the table 0x08D6112C is prepared (0x08B1728C) and the two globals 0x08D62B40 and 0x08D62B3C are released
// (0x08B1B99C) and cleared when present. v0 ends as the last value loaded (0) or as the second release's result.
GT_FUNCTION(0x08B174D4u, shutdown_global_waiters, Void, (Game &game)) {
    GT_FRAME(0x10u);
    signal_all_waiters(game, pointer_cast<Object_08B1728C>(&g_global_waiters));
    u32 result = g_tagged_thread_record;
    if (result != 0u) {
        destroy_and_delete_global_thread(game, result);
        g_tagged_thread_record = 0u;
    }
    result = g_empty_thread_record;
    if (result != 0u) {
        destroy_and_delete_global_thread(game, result);
        g_empty_thread_record = 0u;
    }
}

// get_singleton_if_ready() -> the object at 0x08D6112C when wait_unless_first_user accepts it, else 0.
GT_FUNCTION(0x08B1753Cu, get_singleton_if_ready, Word, (Game &game)) {
    constexpr u32 kSingleton112C = &g_global_waiters;
    GT_FRAME(0x10u);
    return wait_unless_first_user(game, kSingleton112C) != 0u ? kSingleton112C : 0u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B17570 (a0 = the object): construct the base with 0x08B18264(a0, sp) over a frame pair (0x08D59100, 0x8000),
// store the vtable 0x08CD91A0 at +0, initialise the six 0x2C-byte sub-objects at +0x18D4..+0x19B0 through
// 0x08B28D34, and clear +0x19FC (word), +0x19DC / +0x19DD (bytes) and +0x19E4..+0x19F0 (four words).
// v0 = the last 0x08B28D34 result (nothing after the calls writes v0).
GT_FUNCTION(0x08B17570u, Class_08CD91A0_construct, Word, (Game &game, Ptr<Object_08B17118> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B18264_1, local_0, 0u);
    local_0.f0 = data_08D59100;
    local_0.f4 = 0x8000u;
    Class_08CD9270_construct_2(game, pointer_cast<Object_08B17F30>(self), &local_0);
    self->method_table = methods_08CD91A0;
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    RecursiveLock_reset(game, self + 0x1900u);
    RecursiveLock_reset(game, self + 0x192Cu);
    RecursiveLock_reset(game, self + 0x1958u);
    RecursiveLock_reset(game, self + 0x1984u);
    const u32 result = RecursiveLock_reset(game, self + 0x19B0u);
    put(game, self + 0x19FCu, 0u);
    put8(game, self + 0x19DCu, 0u);
    put8(game, self + 0x19DDu, 0u);
    put(game, self + 0x19E4u, 0u);
    put(game, self + 0x19E8u, 0u);
    put(game, self + 0x19ECu, 0u);
    put(game, self + 0x19F0u, 0u);
    return result;
}

// Initialises the object at a0: a 2-word descriptor {0x08D59100, 0x8000} is passed to 08B18264 with a0, the vtable is set
// to 0x08CD91A0, six sub-objects (+0x18D4, +0x1900, +0x192C, +0x1958, +0x1984, +0x19B0) are set up by 08B28D34, then the
// flags and words +0x19DC..+0x19F0 are cleared. v0 is the last callee's.
GT_FUNCTION(0x08B17604u, Class_08CD91A0_construct_2, Void, (Game &game, Ptr<Object_08B17118> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B18264_1, descriptor, 0u);
    descriptor.f0 = data_08D59100;
    descriptor.f4 = 0x8000u;
    Class_08CD9270_construct_2(game, pointer_cast<Object_08B17F30>(self), &descriptor);
    self->method_table = methods_08CD91A0;
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    RecursiveLock_reset(game, self + 0x1900u);
    RecursiveLock_reset(game, self + 0x192Cu);
    RecursiveLock_reset(game, self + 0x1958u);
    RecursiveLock_reset(game, self + 0x1984u);
    RecursiveLock_reset(game, self + 0x19B0u);
    put(game, self + 0x19FCu, 0u);
    put8(game, self + 0x19DCu, 0u);
    put8(game, self + 0x19DDu, 0u);
    put(game, self + 0x19E4u, 0u);
    put(game, self + 0x19E8u, 0u);
    put(game, self + 0x19ECu, 0u);
    put(game, self + 0x19F0u, 0u);
}

GT_FUNCTION(0x08B17744u, Class_08CD91A0_submit_buffer_request, Word, (Game &game, Ptr<Object_08B17118> self, Ptr<Object_08B17744_1> request, Ptr<Object_08B17744_2> range)) {
    // Takes a new buffer request (a2 = start, size) at +0x19DD, or queues it as pending.
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (request->f15 == 0u) {
        if (u8_at(game, self + 0x19DDu) == 0u) {
            put(game, self + 0x19E0u, request);
            put(game, self + 0x19F8u, 0u);
            put(game, self + 0x19FCu, 0u);
            const u32 start = range->start;
            const u32 size = range->size;
            put8(game, self + 0x19DDu, 1u);
            self->end = start + size;
            self->f14 = start;
            self->f18 = start;
            signal_waiter_locked(game, address_of(self->recursive_lock));
        } else {
            const u32 size = range->size;
            const u32 start = range->start;
            put(game, self + 0x19F0u, size);
            put(game, self + 0x19ECu, start);
            signal_waiter_locked(game, self + 0x1984u);
        }
        wait_for_signal_locked(game, self + 0x19B0u);
        result = word(game, self + 0x19F8u);
        if (result == 0u) result = word(game, self + 0x19F4u);
    }
    return result;
}

// 0x08B17924: creates two global handles once. 0x08D62B40 from the record {0x08B17444, 0x08D6112C, 0, 0x2800} through
// 0x08B2E314(3, 2) / 0x08B2E134 / 0x08B1B92C, then 0x08D62B3C from {0x08B174C8, 0x08D6112C} through 0x08B2E314(3, -1) / 0x08B2E134 /
// 0x08B1B96C. v0 is the second handle.
GT_FUNCTION(0x08B17924u, create_global_threads, Void, (Game &game)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    if (g_tagged_thread_record == 0u) {
        local_0[0] = 0x08B17444u;
        local_0[1] = &g_global_waiters;
        put(game, frame.at(0xC), 0x2800u);
        put(game, frame.at(8), 0u);
        const u32 token = get_ranged_priority(game, 3u, 2u);
        const u32 thread = func_08B2E134(game, token);
        g_tagged_thread_record = create_tagged_thread_record(game, address_of(local_0[0]), frame.at(8), thread, 0u);
    }
    if (g_empty_thread_record == 0u) {
        put(game, frame.at(0xC), &g_global_waiters);
        put(game, frame.at(8), 0x08B174C8u);
        const u32 token = get_ranged_priority(game, 3u, 0xFFFFFFFFu);
        const u32 thread = func_08B2E134(game, token);
        g_empty_thread_record = create_thread_record_with_empty_callback(game, frame.at(8), thread, 0u);
    }
}

GT_FUNCTION(0x08B179F0u, func_08B179F0, Void, (Game &)) {
}

GT_FUNCTION(0x08B179F8u, func_08B179F8, Void, (Game &)) {
}

GT_FUNCTION(0x08B17A00u, func_08B17A00, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B17A08u, func_08B17A08, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B17A10u, func_08B17A10, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B17A18u, func_08B17A18, Void, (Game &)) {
}

// func_08B17A20(this) -> the virtual +0x18.
GT_FUNCTION(0x08B17A20u, func_08B17A20, Void, (Game &game, Ptr<Object_08B10BB4_1> self)) {
    const Ptr<Object_08B17A20_answer> answer = self->f0;
    call_address(game, answer->method, {self});
}

GT_FUNCTION(0x08B17A30u, func_08B17A30, Void, (Game &)) {
}

// 0x08B34888(0x08D62BEC), then 0x08B1FBEC(0x08D62C78, self + 0x3C), then 0x08D62BEC is tail-called through
// 0x08B34B24.
GT_FUNCTION(0x08B17A38u, return_request_to_pool, Word, (Game &game, Ptr<Object_08B17A38> self)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, &g_request_pool_lock);
        append_node_to_doubly_linked_list(game, &g_request_free_list, address_of(self->f3C));
    }
    return static_cast<u32>(RecursiveLock_release(game, &g_request_pool_lock));
}

GT_FUNCTION(0x08B17A80u, func_08B17A80, Word, (Game &game, u32, Ptr<Object_08B17A38> a1)) {
    return return_request_to_pool(game, a1);
}

// func_08B17A88(x) -> allocate_block_with_id(the pool at 0x08D62B80, x).
GT_FUNCTION(0x08B17A88u, func_08B17A88, Word, (Game &game, u32 request)) {
    constexpr u32 kPool2B80 = &g_block_pool; return allocate_block_with_id(game, kPool2B80, request); }

GT_FUNCTION(0x08B17A98u, func_08B17A98, Word, (Game &game, u32 key)) {
    constexpr u32 kPool2B80 = &g_block_pool; return acquire_entry_by_key(game, kPool2B80, key); }

// Forwarders: func_08B17AA8 / func_08B17A98(x) -> release_entry_by_key / acquire_entry_by_key(the pool at 0x08D62B80, x);
// func_089BAC14(key) -> Holder_copy_5(key, the table at 0x08CF6ED8); func_08A16E88(-, x) ->
// set_second_float_pair(x); func_089C4558 -> render::wait_vblanks; func_089F0B04(this) -> load_entry_data_by_key(this + 0xC).
GT_FUNCTION(0x08B17AA8u, func_08B17AA8, Word, (Game &game, u32 key)) {
    constexpr u32 kPool2B80 = &g_block_pool; return release_entry_by_key(game, kPool2B80, key); }

// func_08B17A88 with other constants:
GT_FUNCTION(0x08B17AB8u, func_08B17AB8, Word, (Game &game, u32 key)) {
    constexpr u32 kPool2B80 = &g_block_pool; return remove_cached_entry_by_key(game, kPool2B80, key); }

// func_08B17AE4(this, x): +0x50 = x, +0x48 = forward_to_child_if_present_2, +0x4C = 0.
GT_FUNCTION(0x08B17AE4u, func_08B17AE4, Void, (Game &game, Ptr<Object_08B10BB4_1> self, u32 callback_context)) {
    constexpr u32 kCallback7AC8 = 0x08B17AC8u;
    put(game, self + 0x50u, callback_context);
    put(game, self + 0x48u, kCallback7AC8);
    put(game, self + 0x4Cu, 0u);
}

// Class_08CD91C8_link_records_to_owner(this): func_08B1038C(this); for each of the 0x08CE0A30 records (304 bytes from 0x08D63C88): +0x38 = this and
// append_node_to_doubly_linked_list(this + 0xA0, record + 0x3C).
GT_FUNCTION(0x08B17AFCu, Class_08CD91C8_link_records_to_owner, Void, (Game &game, Ptr<Object_08B179F0> self)) {
    GT_FRAME(0x20u);
    (void)func_08B1038C(game);
    if (static_cast<s32>(g_08CE0A30) <= 0) return;
    s32 i = 0;
    Ptr<Object_08B17AFC_record> record = pointer_cast<Object_08B17AFC_record>(&g_record_array);
    do {
        record->owner = self;
        (void)append_node_to_doubly_linked_list(game, address_of(self->fA0), address_of(record->f3C));
        ++i;
        ++record;
    } while (i < static_cast<s32>(g_08CE0A30));
}

// allocate_request() -> a request taken from the free pool (0x08D62C78, under the lock at 0x08D62BEC) and reset
// (func_08B17A20, its handler +0x30 = func_08B17A80, +0x34 cleared); 0 when the pool is empty.
GT_FUNCTION(0x08B17B84u, allocate_request, Word, (Game &game)) {
    GT_FRAME(0x10u);
    (void)RecursiveLock_acquire(game, &g_request_pool_lock);
    Ptr<Object_08B10BB4_1> request = 0u;
    if (const Ptr<Object_08B17B84_node> node = g_request_node_head; node != 0u) {
        (void)remove_node(game, pointer_cast<Object_08B1FC48>(&g_request_free_list), pointer_cast<Object_08B1FC48_1>(node));
        request = node->request;
    }
    (void)RecursiveLock_release(game, &g_request_pool_lock);
    if (request != 0u) {
        (void)func_08B17A20(game, request);
        request->request.node.f0 = 0x08B17A80u;
        request->request.node.f4 = 0u;
    }
    return request;
}

// 0x08B17C10: base constructor, vtable 0x08CD91C8 at +0, tail Class_08CD7C98_construct(this + 0xA0).
GT_FUNCTION(0x08B17C10u, Class_08CD91C8_construct, Word, (Game &game, Ptr<Object_08B179F0> self)) {
    GT_FRAME(0x10u);
    Class_08CD7CA8_construct(game, pointer_cast<Object_08B11830>(self));
    self->method_table = methods_08CD91C8;
    frame.close();
    return Class_08CD7C98_construct(game, address_of(self->fA0.method_table));
}

// Class_08CD64B8_destroy_and_free with other constants:
GT_FUNCTION(0x08B17DCCu, Class_08CD91C8_destroy_and_free, Void, (Game &game, Ptr<Object_08B179F0> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CD91C8;
        object->fA0.method_table = methods_08CD7C98;
        func_08B1FD74(game, address_of(object->fA0));
        destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(object));
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08B17EF0u, func_08B17EF0, Void, (Game &)) {
}

GT_FUNCTION(0x08B17EF8u, func_08B17EF8, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F00u, func_08B17F00, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F08u, func_08B17F08, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F10u, func_08B17F10, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F18u, func_08B17F18, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F20u, func_08B17F20, Void, (Game &game)) {
    call_listed_handlers(game);
}

GT_FUNCTION(0x08B17F28u, func_08B17F28, Void, (Game &game)) {
    call_listed_handlers_2(game);
}

GT_FUNCTION(0x08B17FD8u, destroy_08cd9270_subobject, Word, (Game &game, Ptr<Object_08B17F30> self)) {
    self->method_table = methods_08CD9270;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    return func_08B24DA4(game, pointer_cast<Object_08B24DA4>(self));
}

} // namespace gt::game
