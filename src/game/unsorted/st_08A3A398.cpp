// Structured rewrites of functions from 08A3A398 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The body shared by 0x08A3B8C4 and 0x08A3B9E8 (a1 = name, a2 = count, a3 = two object pointers): `apply` receives the
// object 0x08A3A9D0 holds for `name`, the temporary that the first object's +0xC virtual fills, and a float.
static void apply_scaled_value_585(Game &game, u32 name, s32 count, u32 objects, u32 apply) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (count <= 0) return;
    float value = 3.0f;
    if (count >= 2) {
        const u32 second = word(game, objects + 4u);
        if (second == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, second);
        const u32 method = word(game, table + 0x54u);
        low_word_before(game, method);
        value = call_address(game, method, {second}).f0;
    }
    const u32 first = word(game, objects);
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0xCu, {frame.at(0x8u), first});
    mMusic_holder_from(game, &local_4, name);
    const u32 target = local_4;
    if (target == 0u) gt_core_null_object_check(game);
    call_address(game, apply, {target, word(game, frame.at(0x8u))}, {value});
    gt_core_holder_destroy(game, &local_4);

    // Drop the temporary: a counted block whose header starts 0xC bytes before its data; the shared empty one is kept.
    const u32 data = word(game, frame.at(0x8u));
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, header);
}

// When the object at a0+0x14 exists and the handle at +0x18 is empty, creates it with 0x08ABC958 from the float at +0x20
// and the byte at +0x24, and clears the byte at +0x2C.
GT_FUNCTION(0x08A3A398u, start_playback_2, Void, (Game &game, Ptr<Object_08A3A398> self, u32 value)) {
    GT_FRAME(0x10u);
    const u32 owner = self->f14;
    if (owner == 0u) return;
    const u32 handle = self->handle;
    if (handle != 0u) return;
    const float field_20 = self->scale;
    const u32 created = forward_value_and_flag(game, owner, value, self->f24, field_20);
    self->handle = created;
    self->f2C = 0u;
}

// Like 0x08A3A398, but creates the handle with 0x08ABC9D0, which also receives the word at +0x1C; name and f12 pass through.
GT_FUNCTION(0x08A3A3E4u, start_named_playback_with_float, Void, (Game &game, Ptr<Object_08A3A3E4> self, Ptr<u8> name, float amount)) {
    GT_FRAME(0x10u);
    const u32 owner = self->owner;
    if (owner == 0u) return;
    const u32 handle = self->handle;
    if (handle != 0u) return;
    const u32 field_1C = self->f1C;
    const float field_20 = self->scale;
    const u32 created = forward_values_flag_and_floats(game, owner, name, field_1C, self->f24, amount, field_20);
    self->handle = created;
    self->f2C = 0u;
}

// Like 0x08A3A398, but creates the handle with 0x08ABCA10; value and f12 pass through.
GT_FUNCTION(0x08A3A434u, start_playback_with_float, Void, (Game &game, Ptr<Object_08A3A434> self, u32 value, float f0)) {
    GT_FRAME(0x10u);
    const u32 owner = self->f14;
    if (owner == 0u) return;
    const u32 handle = self->handle;
    if (handle != 0u) return;
    const float field_20 = self->scale;
    const u32 created = forward_value_and_flag_2(game, owner, value, self->f24, f0, field_20);
    self->handle = created;
    self->f2C = 0u;
}

// With a2 > 0, hands the object named a1 to 0x08A3A434 with a value: 3.0, or the second object's when a2 is 2 or more.
GT_FUNCTION(0x08A3B8C4u, MMusic_fadeinDirect, Void, (Game &game, u32, u32 name, s32 count, Ptr<Object_08A3B8C4_3> objects)) {
    apply_scaled_value_585(game, name, count, objects, 0x08A3A434u);
}

// With a2 > 0, hands the object named a1 to 0x08A3A3E4 with a value: 3.0, or the second object's when a2 is 2 or more.
GT_FUNCTION(0x08A3B9E8u, MMusic_fadein, Void, (Game &game, u32, u32 name, s32 count, Ptr<Object_08A3B8C4_3> objects)) {
    apply_scaled_value_585(game, name, count, objects, 0x08A3A3E4u);
}

// Looks up (container, key) with 0x08B0B36C and sets the object a0 from what it finds, or from the text at 0x08CF6ED8. Returns a0.
GT_FUNCTION(0x08A3D720u, load_blob_by_key, Void, (Game &game, u32 object, u32 container, u32 key)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_089F0B04_3, local_4, 4u);
    const Ptr<Object_0880D054_2> found = load_entry_data_by_key(game, container, key, &local_0, &local_4);
    if (found != 0u) {
        create_blob_holder_2(game, object, found, local_4.size, local_0);
    } else {
        func_08A44960(game, object, &g_empty_holder);
    }
}

// Initialises the object a0 with 0x08A76AB4 and the text at 0x08CF6ED8, then continues in 0x08A3D804 with the source a1.
GT_FUNCTION(0x08A3D8B0u, mGpb_holder_from, Void, (Game &game, Ptr<u32> object, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    mGpb_take_or_empty(game, object, source);
}

// Destructor of a0: resets its vtable, passes the member at +0x14 to 0x08A3D718, releases it through the helper at +0x18
// and continues in the base destructor 0x08A780B0.
GT_FUNCTION(0x08A3DB74u, mGpb_destroy, Word, (Game &game, Ptr<mGpb> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A3D710> member = self->inner.f0;
        self->method_table = methods_of_mGpb;
        func_08A3D718(game, member);
        const u32 helper = self->inner.method_table;
        if (helper != 0u) {
            call_virtual(game, helper, 0u, {helper, self->inner.f0});
            self->inner.method_table = 0u;
            self->inner.f0 = 0u;
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Deleting destructor of a0: the steps of 0x08A3DB74, then 0x08A5BC54(a0, 0x1C, 4).
GT_FUNCTION(0x08A3DBDCu, mGpb_destroy_and_free, Void, (Game &game, Ptr<mGpb> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A3D710> member = self->inner.f0;
        self->method_table = methods_of_mGpb;
        func_08A3D718(game, member);
        const u32 helper = self->inner.method_table;
        if (helper != 0u) {
            call_virtual(game, helper, 0u, {helper, self->inner.f0});
            self->inner.method_table = 0u;
            self->inner.f0 = 0u;
        }
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Constructor of a0: the base 0x08A76ACC, the vtable, then 0x08B215B8 clears the member at +0x18.
GT_FUNCTION(0x08A3EB50u, mGameInputData_construct_2, Word, (Game &game, Ptr<mGameInputData> self)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mGameInputData;
    }
    return build_packet(game, self + 0x18u, 0u, 0u, 0u, 0u);
}

// Constructor of a0 with the same code as 0x08A3EB50: base, vtable, member at +0x18 cleared.
GT_FUNCTION(0x08A3EB94u, mGameInputData_construct, Word, (Game &game, Ptr<mGameInputData> self)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mGameInputData;
    }
    return build_packet(game, self + 0x18u, 0u, 0u, 0u, 0u);
}

// Copies the 0xED-byte state of the object at a0+0x14 (its +8 virtual writes it) to a0+0x18; without an object,
// 0x08B215B8 clears the state.
GT_FUNCTION(0x08A3EC10u, refresh_input_state, Void, (Game &game, Ptr<Object_08A3EC10> self)) {
    GT_FRAME(0x1F0u);
    const u32 source = self->resource_id;
    const Ptr<Object_08A3EC10_destination> destination = address_of(self->destination);
    if (source == 0u) {
        build_packet(game, pointer_cast<Object_08B215B8>(destination), 0u, 0u, 0u, 0u);
        return;
    }
    const u32 result = frame.at(0xF0u);
    call_virtual(game, source, 8u, {result, source});

    const u32 state = frame.at(0u);
    for (u32 offset = 0u; offset < 0xECu; offset += 4u) put(game, state + offset, word(game, result + offset));
    put8(game, state + 0xECu, u8_at(game, result + 0xECu));

    if ((destination & 3u) != 0u) {
        for (u32 offset = 0u; offset < 0xE8u; offset += 2u) put16(game, destination + offset, u16_at(game, state + offset));
        const u32 last_word = word(game, state + 0xE8u);
        const u32 last_byte = u8_at(game, state + 0xECu);
        put_unaligned(game, destination + 0xE8u, last_word);
        destination->last_byte = last_byte;
    } else {
        for (u32 offset = 0u; offset < 0xECu; offset += 4u) put(game, destination + offset, word(game, state + offset));
        const u32 last_byte = u8_at(game, state + 0xECu);
        destination->last_byte = last_byte;
    }
}

} // namespace gt::game
