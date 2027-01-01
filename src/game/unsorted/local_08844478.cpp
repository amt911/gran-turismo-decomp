// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};

constexpr StreamSlots kWordSlots{4u, 8u, 0xCu};

constexpr StreamSlots kByteSlots{1u, 4u, 8u};

// `std::string(begin, end)` for a narrow range: the representation (length, capacity, refcount, then the text) comes from
// `allocate(length, 0)`; the empty range shares `empty_representation`. Returns the text pointer.
u32 construct_string(Game &game, u32 begin, u32 end, u32 empty_representation, u32 null_message, u32 allocate, u32 terminator_address) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    u32 text;
    if (begin == end) {
        text = empty_representation + 0xCu;
    } else {
        const u32 length = end - begin;
        if (begin == 0u && end != 0u) func_08B5AADC(game, null_message);
        const u32 representation = call_address(game, allocate, {length, 0u}).v0;
        text = representation + 0xCu;
        if (length == 1u) {
            answer = u8_at(game, begin);
            put8(game, representation + 0xCu, static_cast<u8>(answer));
        } else {
            gt_libc_memcpy(game, text, begin, length);
        }
        const u32 terminator = u8_at(game, terminator_address);
        put(game, representation, length);
        put(game, representation + 8u, 0u);
        put8(game, text + length, static_cast<u8>(terminator));
    }
    return text;
}

// Drops one reference on each object of the pointer table [begin, end) (pairs of 8 bytes, the object at +4): at the last strong
// reference (+4) the object's virtual +8 runs, then the same for the weak count (+8) with the virtual +0xC.
void release_range(Game &game, u32 node, u32 end, u32 a2) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x20u);
    if (node == end) return;
    do {
        const u32 object = word(game, node + 4u);
        node += 8u;
        if (object == 0u) continue;
        u32 count = word(game, object + 4u);
        put(game, object + 4u, count - 1u);
        if (count != 1u) continue;
        u32 vtable = word(game, object);
        answer = word(game, vtable + 8u);
        call_pointer(game, answer, {object, end, a2});
        count = word(game, object + 8u);
        put(game, object + 8u, count - 1u);
        if (count != 1u) continue;
        vtable = word(game, object);
        answer_2 = word(game, vtable + 0xCu);
        call_pointer(game, answer_2, {object});
    } while (node != end);
}

u32 release_object(Game &game, u32 object) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 count = word(game, object + 4u);
    put(game, object + 4u, count - 1u);
    if (count != 1u) return 1u;
    u32 vtable = word(game, object);
    answer = word(game, vtable + 8u);
    call_pointer(game, answer, {object});
    count = word(game, object + 8u);
    put(game, object + 8u, count - 1u);
    if (count != 1u) return 1u;
    vtable = word(game, object);
    answer_2 = word(game, vtable + 0xCu);
    return call_pointer(game, answer_2, {object}).v0;
}

// A lazily created singleton: destroy_word (low byte) non-zero destroys it, zero creates it when it does not exist yet. `slot` holds the
// pointer, `size` is the allocation, `constructor` builds it; returns the pointer.
u32 manage_singleton(Game &game, u32 destroy_word, u32 slot, u32 size, u32 constructor, u32 message, u32 self_address) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 destroy = destroy_word & 0xFFu;
    const u32 existing = word(game, slot);
    if (destroy != 0u) {
        if (existing != 0u) gt_core_object_release(game, existing);
        put(game, slot, 0u);
    } else if (existing == 0u) {
        const u32 object = allocate_memory(game, size, 4u);
        call_address(game, constructor, {object});
        put(game, slot, object);
        gt_core_object_retain(game, object);
        acquire_initialized_instance(game, address_of(local_0));
        const u32 target = local_0;
        if (target == 0u) gt_core_null_object_check(game);
        append_node_locked(game, target, self_address);
        gt_core_holder_destroy(game, &local_0);
    }
    return word(game, slot);
}

} // namespace

GT_FUNCTION(0x08844478u, mRaceBuildParameter_construct_2, Void, (Game &game, Ptr<mRaceBuildParameter> self, Ptr<Object_08844478_1> argument_value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRaceBuildParameter;
    const Ptr<Object_088D43A8> member = static_cast<u32>(operator_new(game, 0x88u));
    reset_and_copy_record_block(game, member, argument_value);
    self->member.f0 = member;
    {
        const Ptr<u32> object = &g_race_build_parameter_methods;
        const u32 guard_byte = sext(u8_at(game, &g_race_build_parameter_is_ready), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, &g_race_build_parameter_is_ready));
            if (answer != 0u) {
                *object = methods_08CBEC08;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_build_parameter_is_ready));
            }
        }
    }
    self->member.f4 = &g_race_build_parameter_methods;
}

GT_FUNCTION(0x08846374u, mGameCondition_construct_2, Void, (Game &game, Ptr<mGameCondition> self, Ptr<Object_08846374_1> argument_value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mGameCondition;
    const Ptr<Object_08894574> member = static_cast<u32>(operator_new(game, 0x8u));
    copy_condition_handle(game, member, argument_value);
    self->member.f0 = member;
    {
        const Ptr<u32> object = &g_game_condition_methods;
        const u32 guard_byte = sext(u8_at(game, &g_game_condition_is_ready), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, &g_game_condition_is_ready));
            if (answer != 0u) {
                *object = methods_08CBED68;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_game_condition_is_ready));
            }
        }
    }
    self->member.f4 = &g_game_condition_methods;
}

GT_FUNCTION(0x08848D00u, mRaceParameter_construct_2, Void, (Game &game, Ptr<mRaceParameter> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRaceParameter;
    const Ptr<Object_08861CB0_1> member = static_cast<u32>(operator_new(game, 0x8u));
    copy_race_parameter_block(game, member, argument_value);
    self->handle.f0 = member;
    {
        const Ptr<Object_08B8DDF4> object = pointer_cast<Object_08B8DDF4>(&g_race_parameter_methods);
        const u32 guard_byte = sext(u8_at(game, &g_race_parameter_is_ready), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, &g_race_parameter_is_ready));
            if (answer != 0u) {
                object->method_table = methods_08CBED98;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_parameter_is_ready));
            }
        }
    }
    self->handle.f4 = pointer_cast<Object_08B8DDF4>(&g_race_parameter_methods);
}

GT_FUNCTION(0x0884F5BCu, mCarDriverParameter_construct_2, Void, (Game &game, Ptr<mCarDriverParameter> self, Ptr<Object_0884F2C4_1> argument_value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mCarDriverParameter;
    const Ptr<Object_08866510_4> member = static_cast<u32>(operator_new(game, 0x30u));
    copy_mcar_driver_parameter(game, member, argument_value);
    self->handle.member = member;
    {
        const Ptr<u32> object = &g_car_driver_parameter_methods;
        const u32 guard_byte = sext(u8_at(game, &g_car_driver_parameter_is_ready), 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, &g_car_driver_parameter_is_ready));
            if (answer != 0u) {
                *object = methods_08CBEDC8;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_car_driver_parameter_is_ready));
            }
        }
    }
    self->handle.f4 = &g_car_driver_parameter_methods;
}

// Sets self's vtable to 0x08CBD238, makes an 8-byte object of 0x08B62344 with 0x088A79AC (arg byte) and stores it at self+0x14.
// Then a function-local static (guard 0x08D751E0, object 0x08D751E8 with vtable 0x08CBF2D8) is built on first use and
// stored at self+0x18.
GT_FUNCTION(0x08857BECu, mCarParameter_construct_2, Void, (Game &game, Ptr<Object_0881B068> self, u32 arg_word)) {
    const u32 arg = arg_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->interface_objects[0u].begin = methods_of_mCarParameter;
        const Ptr<Object_0881AFA0_1> part = static_cast<u32>(operator_new(game, 8u));
        create_car_parameter(game, part, arg);
        self->interface_objects[1u].begin = pointer_cast<u32>(part);
        const Ptr<u8> guard = pointer_cast<u8>(&g_08D751E0);
        const Ptr<Object_08B859C4_1> object = pointer_cast<Object_08B859C4_1>(&g_car_parameter_methods);
        if (sext(*guard, 8u) == 0u) {
            const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard)));
            if (acquired != 0u) {
                object->method_table = methods_08CBF2D8;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        self->interface_objects[1u].end = object;
    }
}

GT_FUNCTION(0x08970E44u, mWidget_load_cursor_align, Word, (Game &game, Ptr<mWidget> self, Ptr<Object_08970E44_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08970E44_1> stream = input_stream;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08970E44_vtable> vtable = stream->vtable;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, methods_08CCD978);
        call_pointer(game, vtable->callback, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return set_three_floats_by_selector(game, self, value);
}

GT_FUNCTION(0x089711DCu, mWidget_load_pack_type_x, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089711DC_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089711DC_1> stream = input_stream;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_089711DC_vtable> vtable = stream->vtable;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, methods_08CCD978);
        call_pointer(game, vtable->callback, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return apply_horizontal_scale_preset(game, self, value);
}

GT_FUNCTION(0x08971948u, mWidget_load_prelight, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08971948_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08971948_1> stream = input_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08971948_vtable> vtable = stream->vtable;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = u8_at(game, frame.at(1u));
    return set_flag_bit_two(game, self, value);
}

// Reads a byte from the stream input_stream (tag 0x08CCD9C0u) and calls 0x08966050u with self in a0 and that byte in input_stream.
GT_FUNCTION(0x08972650u, mWidget_load_insensitive, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08972650_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08972650_1> stream = input_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08972650_vtable> vtable = stream->vtable;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->callback, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = u8_at(game, frame.at(1u));
    return set_flag_bit_three(game, self, value);
}

GT_FUNCTION(0x089A0558u, mScaleBar_load_adjust_popup_size, Word, (Game &game, Ptr<mScaleBar> self, Ptr<Object_089A0558_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089A0558_1> stream = input_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089A0558_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = u8_at(game, frame.at(1u));
    return func_0899D050(game, self, value);
}

// Reads a word from the stream input_stream (tag 0x08CCD978u) and calls 0x08A0D4D4u with self in a0 and that word in input_stream.
GT_FUNCTION(0x08A0E3F4u, mBox_load_pad_right, Word, (Game &game, Ptr<mVBox> self, Ptr<Object_08A0E3F4_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A0E3F4_1> stream = input_stream;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08A0E3F4_vtable> vtable = stream->method_table;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, methods_08CCD978);
        call_pointer(game, vtable->load_method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return set_y_2(game, self, value);
}

GT_FUNCTION(0x08A0E4ACu, mBox_load_pad_left, Word, (Game &game, Ptr<mVBox> self, Ptr<Object_08A0E4AC_1> input_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A0E4AC_1> stream = input_stream;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08A0E4AC_vtable> vtable = stream->method_table;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, methods_08CCD978);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    return set_x_2(game, self, value);
}

GT_FUNCTION(0x08A2DC28u, mPDINetworkUserId_construct_2, Void, (Game &game, Ptr<mPDINetworkUserId> self, Ptr<Object_088D45D8_1> argument_value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mPDINetworkUserId;
    const Ptr<Object_088D4768_1> member = static_cast<u32>(operator_new(game, 0x28u));
    reset_and_copy_ten_words_2(game, member, argument_value);
    self->member.f0 = member;
    {
        const Ptr<u32> object = table_pdi_network_user_id;
        const u32 guard_byte = sext(g_pdi_user_is_ready->is_initialized, 8u);
        if (guard_byte == 0u) {
            const u32 answer = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_pdi_user_is_ready)));
            if (answer != 0u) {
                *object = methods_08CD1E00;
                cxa_guard_release(game, &g_pdi_user_is_ready);
            }
        }
    }
    self->member.f4 = table_pdi_network_user_id;
}

// `std::string(begin, end)` for a narrow range with allocator 0x08B8543C and the terminator byte at 0x08CB7430 (same shape as
// 0x08B93C20, which has its own allocator).
GT_FUNCTION(0x08B8D8B4u, construct_narrow_string_from_range, Word, (Game &game, Ptr<u8> begin, Ptr<Object_08B8D8B4_1> end)) {
    return construct_string(game, begin, end, &g_empty_string_sentinel, text_08C9C3A0, 0x08B8543Cu, &g_narrow_string_terminator);
}

GT_FUNCTION(0x08B93C20u, func_08B93C20, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    return construct_string(game, begin, end, data_shared_empty_cell, text_08C9F688, 0x08B93B20u, &g_counted_string_terminator);
}

GT_FUNCTION(0x08B946E4u, func_08B946E4, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    return construct_string(game, begin, end, data_shared_empty_cell, text_08C9F688, 0x08B93B20u, &g_counted_string_terminator);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
GT_FUNCTION(0x08BA76B8u, release_shared_handle_range, Void, (Game &game, Ptr<Object_08BA76B8> node, Ptr<Object_08BA76B8_1> end, u32 a2)) {
    release_range(game, node, end, a2);
}

GT_FUNCTION(0x08BA7C74u, release_erased_pair_range, Void, (Game &game, Ptr<Object_08BA7C74> node, Ptr<Object_08BA76B8_1> end, u32 a2)) {
    release_range(game, node, end, a2);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BA8D90u, release_shared_handle_range_2, Void, (Game &game, Ptr<Object_08BA8D90> node, Ptr<Object_08BA8D90_1> end, u32 a2)) {
    release_range(game, node, end, a2);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BC0750u, release_handle_range, Void, (Game &game, u32 node, u32 end, u32 a2)) {
    release_range(game, node, end, a2);
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BC08E4u, release_handle_range_2, Void, (Game &game, Ptr<Object_08BC08E4> node, Ptr<Object_08BC08E4_1> end, u32)) {
    GT_FRAME(0x20u);
    while (node != end) {
        const Ptr<Object_08BC08E4_object> object = node->f4;
        if (object != 0u) release_object(game, object);
        ++node;
    }
}

// Releases the handles of the 8-byte table from a0 up to a1 (each entry's handle pointer at +4). A handle's first count
// (+4) drops by one; at 1 its vtable +8 runs on it, then its second count (+8) drops; at 1 its vtable +0xC runs.
// Counts are decremented with ll/sc in the original; the emulated memory does one thread, so a plain store is the same.
GT_FUNCTION(0x08BDC0D0u, release_handle_range_3, Void, (Game &game, Ptr<Object_08BDC0D0> node, u32 end, u32)) {
    GT_FRAME(0x20u);
    while (node != end) {
        const Ptr<Object_08BC08E4_object> object = node->f4;
        if (object != 0u) release_object(game, object);
        ++node;
    }
}

GT_FUNCTION(0x08C01CE4u, manage_singleton_instance, Word, (Game &game, u32 destroy_word)) {
    return manage_singleton(game, destroy_word, table_manager_singleton, 0x80u, 0x089C99DCu, text_08CA6398, 0x08C01CE4u);
}

GT_FUNCTION(0x08C1AA80u, manage_singleton_2, Word, (Game &game, u32 destroy_word)) {
    return manage_singleton(game, destroy_word, &g_network_platform_instance, 0x14u, 0x08A31D30u, text_08CACB38, 0x08C1AA80u);
}

GT_FUNCTION(0x08C1B2BCu, manage_singleton_instance_2, Word, (Game &game, u32 destroy_word)) {
    return manage_singleton(game, destroy_word, table_shared_instance_singleton, 0x28u, 0x08A35594u, text_08CACEFC, 0x08C1B2BCu);
}

} // namespace gt::game
