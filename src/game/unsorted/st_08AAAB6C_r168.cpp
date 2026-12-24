// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C_r168 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters are at `data` (header 0xC bytes before it, shared
// empty string 0x08D74FD0 never counted): the count at data-4 goes down and at zero the header is destroyed with `allocator`.
static void release_string_168(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// Calls the member function at slot `slot` of `object` (table at +0): v0/v1 start as the function and its table, a1 is
// passed on as given.
static GuestResult call_slot_168(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second_argument) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    give_pair(ctx, target, table);
    return call_full(rt, ctx, target, {object, second_argument});
}

} // namespace

// Builds the chain `dest` (a0) from the source (a1): writes dest's header (0x08D74FD0 + 0xC), then when a temporary of
// the source is not null, takes the next element, recurses on it, adds it to dest (0x08B89054), releases it unless its
// block is the empty one (0x08B60804 down, 0x08B8542C at zero), releases the temporary and adds the tail (0x08BEED1C);
// finally takes the last element (0x08AAE224), adds and releases it the same way. Returns dest.
void func_08AAECB0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 dest = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first_slot = frame.at(0x10u);
    const u32 tail_slot = frame.at(0x8u);
    const u32 element_slot = frame.at(0xCu);
    const u32 last_slot = frame.at(0x4u);

    put(rt, dest, kEmpty + 0xCu);
    call(rt, ctx, 0x08AAE358u, {first_slot, source});
    call(rt, ctx, guest::holder_destroy, {first_slot});
    if (word(rt, first_slot) != 0u) {
        call(rt, ctx, 0x08AAE358u, {tail_slot, source});
        const u32 tail = word(rt, tail_slot);
        if (tail == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39A4u});
        call(rt, ctx, 0x08AAECB0u, {element_slot, tail});
        call(rt, ctx, 0x08B89054u, {dest, element_slot});
        release_string_168(rt, ctx, word(rt, element_slot), frame.at(1u));
        call(rt, ctx, guest::holder_destroy, {tail_slot});
        call(rt, ctx, 0x08BEED1Cu, {dest, 0x08CB39C8u, 2u});
    }
    call(rt, ctx, 0x08AAE224u, {last_slot, source});
    call(rt, ctx, 0x08B89054u, {dest, last_slot});
    release_string_168(rt, ctx, word(rt, last_slot), frame.at(0u));
    give(ctx, dest);
}

// Sets the holder `target` (a1) to an integer object holding the value that 0x08B67720 gives for the float of the
// unsigned halfword at holder+0x14 and the signed virtual +0x48 of the object at *a3 (null fails through 0x08A5BB7C
// with 0x08CB3A78). Returns the holder's last v0 (the release count).
void func_08AB0788(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(0x0u);
    const float number = static_cast<float>(u16_at(rt, holder + 0x14u));
    const u32 object = word(rt, other);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3A78u});
    const GuestResult method = call_slot_168(rt, ctx, object, 0x48u, object);
    const GuestResult answer = call_full(rt, ctx, 0x08B67720u, {}, {number, static_cast<float>(signed_of(method.v0))});
    call(rt, ctx, guest::new_integer_object, {slot, static_cast<u32>(gt::trunc_word(answer.f0))});
    if (target != slot) call(rt, ctx, guest::holder_reset, {target, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Initialiser for the object at `object`: formats 0x08CB3DA8 into a text, passes it to the object's virtual +0x108,
// releases the text, stores a fresh handle at +0x38 and registers the six callbacks.
void func_08AB4248(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3DA8u, frame.at(1u)});
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x108u), {object, text});
    release_string_168(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08AB4910u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08AB45B4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB3DB0u, 0x08AB44C0u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F34u, 0x08AB44C0u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB3DB8u, 0x08AB43B4u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB3DC0u, 0x08AB4000u, 0u});
}

// Initialiser for the object at `self`: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108,
// releases the text, stores a fresh handle at +0x38 and registers the two callbacks.
void func_08AB4EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
    call_pointer(rt, ctx, word(rt, word(rt, self) + 0x108u), {self, text});
    release_string_168(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E78u, 0x08AB4E18u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E80u, 0x08AB4CECu});
}

} // namespace st_08AAAB6C_r168
} // namespace gt::game

GT_DECOMP(0x08AAECB0u, gt::game::st_08AAAB6C_r168::func_08AAECB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB0788u, gt::game::st_08AAAB6C_r168::func_08AB0788, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4248u, gt::game::st_08AAAB6C_r168::func_08AB4248, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4EE8u, gt::game::st_08AAAB6C_r168::func_08AB4EE8, gt::ReturnKind::Word);
