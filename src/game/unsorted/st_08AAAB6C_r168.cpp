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
GT_DECOMP(0x08AB4EE8u, gt::game::st_08AAAB6C_r168::func_08AB4EE8, gt::ReturnKind::Word);
