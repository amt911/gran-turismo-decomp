// Reference counting of the engine's shared objects and of the smart pointer that holds them.
//
// Every counted object starts with
//     +0 vtable, +4 strong count, +8 weak count
// (the counts are updated with ll/sc loops on the PSP; one core makes them plain read-modify-write).
// The first strong reference also takes a weak one, and the last strong release first disposes of
// the object's contents (vtable slot 2) and then drops that weak reference; the last weak release
// deletes the object (vtable slot 1). Evidence: the code below, and every Adhoc native going
// through it (docs/FACTS.md, Adhoc bridge).
//
// The smart pointer ("holder") is one word, the object pointer. Its copy and destructor exist as
// several identical template instantiations; each address the recompiler knows is registered.
//
// Disposing an object can block in the kernel (seen under --decomp on); the strong release and the
// holder reset call dispose and then carry on, which works because each thread has a C++ stack of its own
// (host/platform/turns.hpp). Where the original ends in a tail call (weak release -> delete, holder destroy ->
// strong release), the decompiled code does the same with gt::tail_call.
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reference counting of the engine's shared objects and of the smart pointer that holds them.
// Every counted object starts with +0 vtable, +4 strong count, +8 weak count; the first strong
// reference also takes a weak one, the last strong release disposes of the contents (vtable slot 2)
// and then drops that weak reference, and the last weak release deletes the object (vtable slot 1).

[[maybe_unused]] constexpr u32 kReleaseWeak = 0x08A5B930u;
[[maybe_unused]] constexpr u32 kRelease = 0x08A5B970u;  // strong release (object_release below)
constexpr u32 kStrong = 4u;
constexpr u32 kWeak = 8u;
constexpr u32 kDeleteSlot = 1u;
constexpr u32 kDisposeSlot = 2u;

u32 virtual_function(Game &game, u32 object, u32 slot) {
    return word(game, word(game, object) + slot * 4u);
}

// Adds `delta` to the count at object + offset and returns the count before.
u32 bump(Game &game, u32 object, u32 offset, u32 delta) {
    const u32 before = word(game, object + offset);
    put(game, object + offset, before + delta);
    return before;
}

void retain_weak(Game &game, u32 object) { (void)bump(game, object, kWeak, 1u); }

u32 retain(Game &game, u32 object) {
    if (bump(game, object, kStrong, 1u) == 0u) return gt_core_object_retain_weak(game, object);
    return 1u;
}

} // namespace

// object_retain_weak(object *): adds one weak reference at +8; returns the ll/sc success flag (1).
GT_FUNCTION(0x08A5BA08u, gt_core_object_retain_weak, Word, (Game &game, u32 object)) {
    retain_weak(game, object);
    return 1u;
}

// object_retain(object *): adds one strong reference; on the first, also takes a weak reference. Returns 1.
GT_FUNCTION(0x08A5BA28u, gt_core_object_retain, Word, (Game &game, u32 object)) {
    return retain(game, object);
}

// Strong release: the last reference disposes of the object (vtable slot 2), then drops the weak reference.
GT_FUNCTION(0x08A5B970u, gt_core_object_release, Word, (Game &game, Ptr<Object_08A5B970> object)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = object;
    if (bump(game, object, kStrong, ~0u) != 1u) return 1u;
    (void)call_pointer(game, virtual_function(game, object, kDisposeSlot), {object});
    frame.close();
    return gt_core_object_release_weak(game, object);
}

// Weak release: the last one deletes the object through vtable slot 1 (tail call); otherwise returns 1.
GT_FUNCTION(0x08A5B930u, gt_core_object_release_weak, Word, (Game &game, u32 object)) {
    const u32 before = bump(game, object, kWeak, ~0u);
    if (before != 1u || object == 0u) return 1u;
    return call_slot(game, object, kDeleteSlot * 4u, {object}).v0;
}

// holder_copy(holder *to, const holder *from): *to = *from, retaining the object.
GT_FUNCTION(0x08A5BA78u, gt_core_holder_copy, Word, (Game &game, Ptr<Object_08A5BA78> target, Ptr<Object_08A5BA78_1> source)) {
    const u32 object = source->f0;
    target->f0 = object;
    if (object == 0u) return 0u;
    return gt_core_object_retain(game, object);
}

// holder_copy_2(holder *to, const holder *from): identical instantiation of holder_copy.
GT_FUNCTION(0x08A5BAB8u, gt_core_holder_copy_2, Word, (Game &game, Ptr<Object_08A5BAB8> target, Ptr<Object_08A5BAB8_1> source)) {
    const u32 object = source->f0;
    target->core_holder = object;
    if (object == 0u) return 0u;
    return gt_core_object_retain(game, object);
}

// holder copy with other constants: *to = *from, retaining the object.
GT_FUNCTION(0x08A5BA58u, copy_and_retain_object, Void, (Game &game, Ptr<Object_08A5BA58> target, Ptr<Object_08A5BA58_1> source)) {
    const u32 object = source->f0;
    target->f0 = object;
    if (object != 0u) (void)gt_core_object_retain(game, object);
}

// holder copy with other constants: *to = *from, retaining the object.
GT_FUNCTION(0x08A5BA98u, copy_and_retain_object_2, Void, (Game &game, Ptr<Object_08A5BA98> target, Ptr<Object_08A5BA98_1> source)) {
    const u32 object = source->f0;
    target->f0 = object;
    if (object != 0u) (void)gt_core_object_retain(game, object);
}

// holder_reset(holder *h, object *p): retains p, releases the previous object, stores p.
GT_FUNCTION(0x08A5BAD8u, gt_core_holder_reset, Word, (Game &game, Ptr<Object_08A5BAD8> holder, u32 object)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_4 = holder;
    local_0 = object;
    if (object != 0u) (void)gt_core_object_retain(game, object);
    const u32 previous = holder->core;
    u32 result = previous;
    if (previous != 0u) result = gt_core_object_release(game, previous);
    holder->core = object;
    return result;
}

// holder_destroy(holder *h): releases the held object, if any (the word itself is left as is).
GT_FUNCTION(0x08A5B9ECu, gt_core_holder_destroy, Word, (Game &game, Ptr<u32> holder)) {
    const Ptr<Object_0881B068> object = *holder;
    if (object != 0u) return gt_core_object_release(game, pointer_cast<Object_08A5B970>(object));
    return object;
}

} // namespace gt::game
