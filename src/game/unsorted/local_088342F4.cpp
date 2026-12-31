// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// cast_by_type_key / cast_by_type_key_2 (a family: only the second guarded static differs): the pointer a0 (null: v0 = 0) holds an object o; its virtual slot 8 answers a type key (null o: the key is the holder D_08D75878, a guarded static zeroed on first use
// through cxa_guard_acquire / cxa_guard_release with the guard D_08D75290); a second guarded static `second_object` (guard `second_guard`) is zeroed the same way; v0 = *a0 + 4 when the key equals that second static, else 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null a0 (v0 = 0), a null first object (the guarded static holder D_08D75878, its acquire and zeroing, 0x08BB9C68-0x08BB9CA8), the first-use initialisation of the second guarded static (0x08BB9CC8-0x08BB9CE8) and a key different from the second static (v0 = 0, 0x08BB9CF0) never ran: the key was always the virtual answer and equal to the second static.
u32 type_key_cast(Game &game, u32 self, u32 second_guard, u32 second_object) {
    u32 type_key = 0u;
    GT_FRAME(0x20u);
    if (self == 0u) {
        return 0u;
    }
    const u32 object = word(game, self);
    u32 key;
    if (object != 0u) {
        const u32 vtable = word(game, object);
        const u32 function = word(game, vtable + 8u);
        key = call_pointer(game, function, {object}).v0;
        type_key = key;
    } else {
        const u32 guard = &g_08D75290;
        const u32 holder = &g_08D75878;
        type_key = guard;
        key = holder;
        if (s8_at(game, guard) == 0) {
            if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
                put(game, holder + 4u, 0u);
                put(game, holder + 8u, 0u);
                put(game, holder, 0u);
                type_key = holder;
                cxa_guard_release(game, guard);
            }
        }
        type_key = holder;
    }
    if (s8_at(game, second_guard) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, second_guard)) != 0u) {
            put(game, second_object + 8u, 0u);
            put(game, second_object + 4u, 0u);
            put(game, second_object, 0u);
            cxa_guard_release(game, second_guard);
        }
    }
    if (type_key != second_object) {
        return 0u;
    }
    return word(game, self) + 4u;
}

// MOrganizer_pauseHandleAvailable / MOrganizer_pauseAvailable (a family: the three accessors differ): a boolean script property of the object o that mOrganizer_holder_from(sp+4) fills in (null: gt_core_null_object_check(D_08C9A2F8) first), p = func_088294D0(o). With argc <= 0 a getter: adhoc_new_integer_object(sp, get(p)), copied to
// `out` by gt_core_holder_reset unless it is `out`, destroyed. Otherwise the argument object *args (null: gt_core_null_object_check(D_08C9A2B4) first) answers its virtual slot 0x3C and set_true(p) / set_false(p) runs for a non-zero / zero answer. v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the getter half (argc <= 0, 0x08834354), the null-object assertion and the null-argument assertion never ran: only the setter (a zero or non-zero answer) was compared.
void bool_property_a(Game &game, u32 out, u32 source, u32 argc, u32 args, u32 set_true, u32 set_false, u32 get) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    mOrganizer_holder_from(game, &holder, source);
    const u32 object = holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 store = func_088294D0(game, object);
    gt_core_holder_destroy(game, &holder);
    if (signed_of(argc) > 0) {
        const u32 argument = word(game, args);
        if (argument == 0u) (void)gt_core_null_object_check(game);
        const u32 vtable = word(game, argument);
        const u32 function = word(game, vtable + 0x3Cu);
        const u32 answer = call_pointer(game, function, {argument}).v0;
        call_address(game, answer != 0u ? set_true : set_false, {store});
        return;
    }
    const u32 current = call_address(game, get, {store}).v0;
    adhoc_new_integer_object(game, address_of(local_0), current);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// MRaceParameter_endless / MRaceParameter_with_ghost (a family: the two accessors differ): a boolean script property of o = func_08846E50(the object that mRaceParameter_holder_from fills in; null: gt_core_null_object_check(D_08C9CBBC) first). With argc > 0 a setter: the argument object *args (null: gt_core_null_object_check(D_08C9CB80)
// first) answers its virtual slot 0x3C and set(o, answer != 0) stores it; otherwise a getter: adhoc_new_integer_object(sp, get(o)), copied to `out` by gt_core_holder_reset unless it is `out`, destroyed. v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the setter half (argc > 0, 0x0884A5E8 / 0x0884A6F8), the null-object assertion of the getter and `out` being the holder never ran: only the getter was compared.
u32 bool_property_b(Game &game, u32 out, u32 source, u32 argc, u32 args, u32 set, u32 get) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (signed_of(argc) > 0) {
        GT_LOCAL(u32, holder, 8u);
        mRaceParameter_holder_from(game, &holder, source);
        u32 object = holder;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 target = func_08846E50(game, object);
        gt_core_holder_destroy(game, &holder);
        const u32 argument = word(game, args);
        if (argument == 0u) (void)gt_core_null_object_check(game);
        const u32 vtable = word(game, argument);
        const u32 function = word(game, vtable + 0x3Cu);
        const u32 answer = call_pointer(game, function, {argument}).v0;
        return call_address(game, set, {target, answer != 0u ? 1u : 0u}).v0;
    }
    GT_LOCAL(u32, holder, 4u);
    mRaceParameter_holder_from(game, &holder, source);
    const u32 object = holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 target = func_08846E50(game, object);
    gt_core_holder_destroy(game, &holder);
    const u32 current = call_address(game, get, {target}).v0;
    adhoc_new_integer_object(game, address_of(local_0), current);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x088342F4u, MOrganizer_pauseAvailable, Void, (Game &game, u32 out, u32 source, u32 argc, Ptr<Object_088342F4_3> args)) {
    bool_property_a(game, out, source, argc, args, 0x0885EF50u, 0x0885EF44u, 0x0885EF24u);
}

GT_FUNCTION(0x0884A5CCu, MRaceParameter_endless, Word, (Game &game, u32 out, u32 source, u32 argc, u32 args)) {
    return bool_property_b(game, out, source, argc, args, 0x088D4C60u, 0x088D4C50u);
}

GT_FUNCTION(0x0884A6DCu, MRaceParameter_with_ghost, Word, (Game &game, u32 out, u32 source, u32 argc, u32 args)) {
    return bool_property_b(game, out, source, argc, args, 0x088D4DACu, 0x088D4D9Cu);
}

GT_FUNCTION(0x08BB9C24u, cast_by_type_key, Word, (Game &game, u32 self)) {
    return type_key_cast(game, self, &g_type_key_2_is_ready, &g_type_key_2);
}

GT_FUNCTION(0x08BB9E4Cu, cast_by_type_key_2, Word, (Game &game, u32 self)) {
    return type_key_cast(game, self, &g_type_key_is_ready, &g_type_key);
}

} // namespace gt::game
