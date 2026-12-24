// Structured rewrites of functions from 0898F54C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898F54C {

using namespace gt::game::structured;

namespace {

// The float-property accessor shared by the slot writers: mode 0 wraps the resolved object's float field in a new float
// object and stores it in `out`; mode 1 sets the field from the argument object's virtual +0x54; other modes do nothing.
static void float_property_344(Runtime &rt, AllegrexContext &ctx, u32 resolver, u32 holder_name, u32 source_name, u32 field) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 handle = frame.at(4u);
        call(rt, ctx, resolver, {handle});
        const u32 holder = word(rt, handle);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {holder_name});
        const float value = float_at(rt, holder + field);
        const u32 result = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {result}, {value});
        const u32 created = word(rt, result);
        if (out != result) call(rt, ctx, guest::holder_reset, {out, created});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {handle});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 handle = frame.at(0u);
    call(rt, ctx, resolver, {handle});
    const u32 holder = word(rt, handle);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {holder_name});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {source_name});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object});
    put_float(rt, holder + field, value);
    call(rt, ctx, guest::holder_destroy, {handle});
}

// Builds a temporary string from `name` in the caller's frame, passes it to the object's virtual +0x108 and releases it.
static void apply_string_344(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 object, u32 name) {
    const u32 text = frame.at(4u);
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0x108u);
    give(ctx, vtable);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    constexpr u32 empty_header = 0x08D74FD0u;
    give(ctx, empty_header);
    if (header != empty_header) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Takes a weak reference on `created` and puts it in the object's field +0x38, dropping the one held there.
static void replace_weak_member_344(Runtime &rt, AllegrexContext &ctx, u32 object, u32 created) {
    if (created != 0u) call(rt, ctx, guest::object_retain_weak, {created});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, created);
}

} // namespace

// Float property at holder +0x1F0: with count (a2) <= 0 returns it as a new float object in *a0; otherwise sets it (and its
// copy at +0x174, flag +0x1F4) from the virtual +0x54 of the object at *a3.
void func_0898F54C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 handle = frame.at(0u);
        call(rt, ctx, 0x0898E170u, {handle});
        const u32 holder = word(rt, handle);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3C7Cu});
        const u32 method = word(rt, word(rt, object) + 0x54u);
        give(ctx, method);
        const float value = call_float(rt, ctx, method, {object});
        put8(rt, holder + 0x1F4u, 1u);
        put_float(rt, holder + 0x1F0u, value);
        put_float(rt, holder + 0x174u, value);
        give(ctx, 1u);
        call(rt, ctx, guest::holder_destroy, {handle});
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x0898E170u, {handle});
    const u32 holder = word(rt, handle);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
    const float value = float_at(rt, holder + 0x1F0u);
    const u32 result = frame.at(8u);
    call(rt, ctx, guest::new_float_object, {result}, {value});
    const u32 created = word(rt, result);
    if (out != result) call(rt, ctx, guest::holder_reset, {out, created});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {handle});
}

// Get (a2 == 0, result in *a0) or set (a2 == 1, from the object at *a3) the float property at +0x178.
void func_0898F644(Runtime &rt, AllegrexContext &ctx) {
    float_property_344(rt, ctx, 0x0898E170u, 0x08CA3CB8u, 0x08CA3C7Cu, 0x178u);
}

// Get (a2 == 0, result in *a0) or set (a2 == 1, from the object at *a3) the float property at +0x1A0.
void func_0898F95C(Runtime &rt, AllegrexContext &ctx) {
    float_property_344(rt, ctx, 0x0898E170u, 0x08CA3CB8u, 0x08CA3C7Cu, 0x1A0u);
}

// Calls virtual +0x1A0 on each node of the object's list (+0x84, next at +0x54), then virtual +0x1A4 on the object picks
// the head (+0x84) or the other end (+0x88) for +0x9C; copies +0x94 to +0xA0.
void func_08992008(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = word(rt, object + 0x84u); node != 0u; node = word(rt, node + 0x54u)) {
        call_virtual(rt, ctx, node, 0x1A0u, {node});
    }
    const bool use_head = call_virtual(rt, ctx, object, 0x1A4u, {object}) != 0u;
    const u32 chosen = use_head ? word(rt, object + 0x84u) : word(rt, object + 0x88u);
    put(rt, object + 0x9Cu, chosen);
    const u32 value = word(rt, object + 0x94u);
    put(rt, object + 0xA0u, value);
    give(ctx, value);
}

// Destructor: restores the class vtables, drops the weak reference at +0x144, runs the base destructor and tail-calls
// 0x08A5BC54(object, 0x150, 4).
void func_08993F6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x144u);
        put(rt, object, 0x08CC89D0u);
        put(rt, object + 0x38u, 0x08CC8C28u);
        give(ctx, member);
        if (member != 0u) call(rt, ctx, guest::object_release_weak, {member});
        call(rt, ctx, 0x08A0DD40u, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0x150u, 4u});
}

// Sets up the object: passes the string at 0x08CA4160 to its virtual +0x108, replaces the weak member +0x38 with a new
// object from 0x08A0CF80 and registers the handler 0x08993CAC.
void func_08993FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    apply_string_344(rt, ctx, frame, object, 0x08CA4160u);
    const u32 created = call(rt, ctx, 0x08A0CF80u);
    replace_weak_member_344(rt, ctx, object, created);
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA416Cu, 0x08993CACu, 0x08993CACu});
}

// Destructor: restores the class vtables, destroys the smart pointers at +0x11C and +0x118 and tail-calls the base
// destructor 0x08A0298C.
void func_08994D78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC8EC0u);
        put(rt, object + 0x38u, 0x08CC9118u);
        give(ctx, 0x08CC9118u);
        call(rt, ctx, guest::holder_destroy, {object + 0x11Cu});
        call(rt, ctx, guest::holder_destroy, {object + 0x118u});
    }
    tail_call(ctx, 0x08A0298Cu, {object});
}

// Sets up the object: passes the string at 0x08CA41DC to its virtual +0x108, replaces the weak member +0x38 with a new
// object from 0x08A003B4 and registers three handlers.
void func_08994E6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    apply_string_344(rt, ctx, frame, object, 0x08CA41DCu);
    const u32 created = call(rt, ctx, 0x08A003B4u);
    replace_weak_member_344(rt, ctx, object, created);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08994B2Cu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA41E8u, 0x08994C80u, 0x08994C80u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA41F8u, 0x08994994u, 0x08994994u});
}

// Get (a2 == 0, result in *a0) or set (a2 == 1, from the object at *a3) the float property at +0x128.
void func_089954A0(Runtime &rt, AllegrexContext &ctx) {
    float_property_344(rt, ctx, 0x08995460u, 0x08CA4294u, 0x08CA4208u, 0x128u);
}

// Returns the float at +0x178 of the object, read while holding the lock at 0x08CF4598.
void func_08996308(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08CF4598u});
    const float value = float_at(rt, object + 0x178u);
    call(rt, ctx, guest::heap_unlock, {0x08CF4598u});
    give_float(ctx, value);
}

} // namespace st_0898F54C
} // namespace gt::game

GT_DECOMP(0x0898F54Cu, gt::game::st_0898F54C::func_0898F54C, gt::ReturnKind::Word);
GT_DECOMP(0x0898F644u, gt::game::st_0898F54C::func_0898F644, gt::ReturnKind::Word);
GT_DECOMP(0x0898F95Cu, gt::game::st_0898F54C::func_0898F95C, gt::ReturnKind::Word);
GT_DECOMP(0x08992008u, gt::game::st_0898F54C::func_08992008, gt::ReturnKind::Word);
GT_DECOMP(0x08993F6Cu, gt::game::st_0898F54C::func_08993F6C, gt::ReturnKind::Word);
GT_DECOMP(0x08993FCCu, gt::game::st_0898F54C::func_08993FCC, gt::ReturnKind::Word);
GT_DECOMP(0x08994D78u, gt::game::st_0898F54C::func_08994D78, gt::ReturnKind::Word);
GT_DECOMP(0x08994E6Cu, gt::game::st_0898F54C::func_08994E6C, gt::ReturnKind::Word);
GT_DECOMP(0x089954A0u, gt::game::st_0898F54C::func_089954A0, gt::ReturnKind::Word);
GT_DECOMP(0x08996308u, gt::game::st_0898F54C::func_08996308, gt::ReturnKind::Float);
