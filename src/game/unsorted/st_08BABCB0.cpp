// Structured rewrites of functions from 08BABCB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/transforms.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08894CC8 with base = sign-extended 16-bit (a2 - base); a0 and a2 pass through unchanged.
GT_FUNCTION(0x08BABCB0u, func_08BABCB0, Void, (Game &game, Ptr<Object_08894B70> first, u32 base, u32 third)) {
    const u32 delta = third - base;
    write_packed_halfword(game, first, static_cast<u32>(static_cast<s32>(static_cast<s16>(delta))));
}

// Sets the vtable word at self+0 to 0x08CC2020, calls 0x088978B4(self+0x20), stores 0x08CC3E60 at self+0, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08BABEFCu, Class_08CC2020_destroy_and_free, Void, (Game &game, Ptr<Object_08BABEFC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC2020;
        release_held_object_2(game, address_of(self->held_object));
        self->method_table = methods_08CC3E60;
    }
    operator_delete(game, self);
}

// Returns the constant -1.0f.
GT_FUNCTION(0x08BAC038u, func_08BAC038, Float, (Game &)) {
    return float_of(0xBF800000u);
}

// Copies three floats from a1 (f0, f1, f2 = at +0, +4, +8) and 1.0f into a 16-byte stack block, then calls 0x08B5A7F0 with a1 = that block.
GT_FUNCTION(0x08BAC1E8u, transform_point_2, Void, (Game &game, u32 vector, Ptr<Object_08BAC1E8_1> source)) {
    GT_FRAME(0x20u);
    put_float(game, frame.at(0x0u), source->x);
    put_float(game, frame.at(0x4u), source->y);
    put_float(game, frame.at(0x8u), source->z);
    put_float(game, frame.at(0xCu), 1.0f);
    render::transform_vector(game, vector, frame.at(0x0u));
}

// Copies the words of [a0, a1) that differ from *a3 into a2, advancing a2 for each; returns the final a2 (or the initial a2 when a0 == a1).
GT_FUNCTION(0x08BB0DF4u, copy_words_except_value, Word, (Game &game, Ptr<u32> source, Ptr<Object_08BB0C98_1> end, u32 dest, Ptr<Object_08BB0DF4_3> filter)) {
    if (source == end) {
        return dest;
    }
    for (;;) {
        const u32 value = *source;
        const u32 expected = filter->expected_value;
        ++source;
        if (value != expected) {
            put(game, dest, value);
            dest += 4u;
        }
        if (source == end) {
            return dest;
        }
    }
}

// One-time setup of the static object at 0x08D75F9C guarded by byte 0x08D75F90: initialises its fields,
// calls 0x08B64494(guard, 0x20), then 0x08B77B1C(0x088B82DC); returns the object address.
GT_FUNCTION(0x08BB1F48u, get_size_class_pools, Word, (Game &game)) {
    constexpr Ptr<u8> guard = table_size_class_pools_guard;
    constexpr Ptr<Object_08BB3B64> object = pointer_cast<Object_08BB3B64>(&g_size_class_pools);
    GT_FRAME(0x10u);
    if (*guard == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
            object->default_element_size = 0x20u;
            object->f10 = 0x24u;
            object->end = 0u;
            object->capacity = 0u;
            object->record_copy = 0u;
            object->element_size = 0x20u;
            object->f18 = 0u;
            object->f1C = 0u;
            object->f20 = 0u;
            object->map.begin = 0u;
            object->map.end = 0u;
            object->map.capacity = 0u;
            object->pool = 0u;
            object->entry = 0u;
            object->begin = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            libc_atexit(game, 0x088B82DCu);
        }
    }
    return object;
}

// If a1 (the object) is non-null, calls 0x088D1E0C(a1) and then tail-calls 0x08B64654(a1).
GT_FUNCTION(0x08BB85E0u, Class_08CC3748_destroy, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_088D1E0C(game);
    }
    operator_delete(game, object);
}

// Copies the 16-bit words of [a0, a1) that differ from *a3 (loaded as a word) into a2, advancing a2 for each; returns the final a2.
GT_FUNCTION(0x08BB8A38u, copy_halfwords_except_value, Word, (Game &game, Ptr<s16> source, Ptr<u16> end, u32 dest, Ptr<Object_08BB8A38_3> filter)) {
    if (source == end) {
        return dest;
    }
    for (;;) {
        const s32 value = *source;
        const u32 expected = filter->index;
        ++source;
        if (static_cast<u32>(value) != expected) {
            put16(game, dest, static_cast<u32>(value));
            dest += 2u;
        }
        if (source == end) {
            return dest;
        }
    }
}

// Linearly interpolates between f12 (start) and f13 (end): calls 0x08B1ED60(start, end), passes its v0 to
// 0x08B1EFF8 as self, returns start + factor * (end - start).
GT_FUNCTION(0x08BB9130u, get_random_float_in_range, Float, (Game &game, u32 self, float start, float end)) {
    GT_FRAME(0x20u);
    const u32 factor_index = step_random_state(game, self);
    const float factor = convert_bits_to_unit_float(game, factor_index);
    return start + psp_mul(factor, end - start);
}

// If a1 (the object) is non-null, calls 0x088F40CC(a1) and then tail-calls 0x08B64654(a1).
GT_FUNCTION(0x08BB9298u, Class_08CC3C28_destroy_and_delete, Void, (Game &game, u32, Ptr<Object_088F2BA8> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        Class_08CC3C58_destroy_2(game, object);
    }
    operator_delete(game, object);
}

// Decrements the reference count at a1+4; when it becomes -1, tail-calls 0x08B64654(a1). v0 is the new count otherwise.
GT_FUNCTION(0x08BB941Cu, Class_08CC3C98_release_reference, Void, (Game &game, u32, Ptr<Object_08BB941C_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

} // namespace gt::game
