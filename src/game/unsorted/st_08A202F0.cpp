// Structured rewrites of functions from 08A202F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A202F0 {

using namespace gt::game::structured;

namespace {

// Stores the shared pointer built in `holder` into `target` (unless they are the same one), then destroys `holder`.
static void move_holder_359(Runtime &rt, AllegrexContext &ctx, u32 target, u32 holder) {
    if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Drops one reference of the counted string whose characters start at `data`; the shared empty string is left alone.
static void release_text_359(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The characters of the string in `cell`; 0x08B88FF8 runs on the cell first when its reference count is not negative.
static u32 text_data_359(Runtime &rt, AllegrexContext &ctx, u32 cell) {
    const u32 data = word(rt, cell);
    const s32 references = s32_at(rt, data - 4u);
    give(ctx, static_cast<u32>(references));
    if (references < 0) return data;
    call(rt, ctx, 0x08B88FF8u, {cell});
    return word(rt, cell);
}

// The common start of the two screen setups: calls the object's virtual +0x108 with the formatted text, then puts the
// (weakly retained) handle of 0x08A76A94 at +0x38 in place of the old one.
static void setup_text_and_handle_359(Runtime &rt, AllegrexContext &ctx, u32 object, u32 format, GuestFrame &frame) {
    const u32 text = frame.at(4u);
    const u32 show = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, format, frame.at(1u)});
    call(rt, ctx, show, {object, text});
    release_text_359(rt, ctx, word(rt, text), frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
}

} // namespace

// Looks up an object with 0x08AC32A4, asks it for a flag through 0x08AC3360(object, a3) (0 without an object) and stores a
// new boolean object holding it into the holder at a0.
void func_08A202F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08AC32A4u, {target, argument(ctx, 1), argument(ctx, 2), key});
    u32 flag = 0u;
    if (found != 0u) flag = call(rt, ctx, 0x08AC3360u, {found, key});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), flag});
    move_holder_359(rt, ctx, target, frame.at(0u));
}

// With a count (a1) above 0, hands the float of virtual +0x54 of the object at *a2 to 0x08AC3384; then continues in
// 0x08A202F0 with the same a0-a2 and a3 = 5.
void func_08A20360(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 handle = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x20u);
        if (count > 0) {
            const u32 found = call(rt, ctx, 0x08AC32A4u, {target, static_cast<u32>(count), handle, argument(ctx, 3)});
            const u32 object = word(rt, handle);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA6B4u});
            const u32 method = word(rt, word(rt, object) + 0x54u);
            give(ctx, method);
            const float value = call_float(rt, ctx, method, {object});
            call(rt, ctx, 0x08AC3384u, {found}, {value});
        }
    }
    tail_call(ctx, 0x08A202F0u, {target, static_cast<u32>(count), handle, 5u});
}

// Stores into the holder at a0 a new boolean object made from 0x08AC3308 of the object 0x08AC32A4 finds.
void func_08A2055C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08AC32A4u, {target, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    const u32 flag = call(rt, ctx, 0x08AC3308u, {found});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), flag});
    move_holder_359(rt, ctx, target, frame.at(0u));
}

// With a count (a1) above 0, passes the text made by virtual +0xC of the object at *a2 to 0x08AC4050, and stores a new
// boolean object with its answer (0 when nothing was found) into the holder at a0.
void func_08A205FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 handle = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) <= 0) return;
    const u32 found = call(rt, ctx, 0x08AC32A4u, {target, count, handle, argument(ctx, 3)});
    u32 answer = 0u;
    if (found != 0u) {
        const u32 object = word(rt, handle);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA6B4u});
        call_virtual(rt, ctx, object, 0xCu, {frame.at(8u), object});
        answer = call(rt, ctx, 0x08AC4050u, {found, word(rt, frame.at(8u))});
        release_text_359(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    }
    call(rt, ctx, guest::new_bool_object, {frame.at(4u), answer});
    move_holder_359(rt, ctx, target, frame.at(4u));
}

// Builds a string with 0x08C193EC and lets 0x08AC3554 judge it: stores into the holder at a0 the object 0x08A950D0 makes
// from the string (last argument 0x10) when accepted, else the one 0x08A94CC4 makes from 0x08CF6ED8.
void func_08A206E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08AC32A4u, {target, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    const u32 source = call(rt, ctx, 0x08AC329Cu);
    const u32 cell = frame.at(0xCu);
    call(rt, ctx, 0x08C193ECu, {cell, source, 0u, frame.at(1u)});
    u32 data = text_data_359(rt, ctx, cell);
    if (call(rt, ctx, 0x08AC3554u, {found, data, word(rt, data - 0xCu)}) != 0u) {
        data = text_data_359(rt, ctx, cell);
        call(rt, ctx, 0x08A950D0u, {frame.at(8u), data, word(rt, data - 0xCu), 0x10u});
        move_holder_359(rt, ctx, target, frame.at(8u));
    } else {
        call(rt, ctx, 0x08A94CC4u, {frame.at(4u), 0x08CF6ED8u});
        move_holder_359(rt, ctx, target, frame.at(4u));
    }
    release_text_359(rt, ctx, word(rt, cell), frame.at(0u));
}

// With something pending at +0x18, passes it to virtual +0x34 of the object at +0x14; when the float argument is not
// above 0 it is also passed to virtual +0x38 and the field is cleared.
void func_08A209A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float time = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 pending = word(rt, self + 0x18u);
    if (pending == 0u) return;
    const u32 owner = word(rt, self + 0x14u);
    u32 vtable = word(rt, owner);
    give(ctx, vtable);
    call(rt, ctx, word(rt, vtable + 0x34u), {owner, pending}, {time});
    if (time <= 0.0f) {
        vtable = word(rt, owner);
        give(ctx, vtable);
        call(rt, ctx, word(rt, vtable + 0x38u), {owner, pending});
        put(rt, self + 0x18u, 0u);
    }
}

// With a count (a2) above 0, takes a float from virtual +0x54 of the object at *a3 (else 0); then runs 0x08A209A4 with it
// on the object 0x08A20CC8 gets for a1.
void func_08A20D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    float time = 0.0f;
    if (count > 0) {
        const u32 object = word(rt, arguments);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA7ECu});
        const u32 method = word(rt, word(rt, object) + 0x54u);
        give(ctx, method);
        time = call_float(rt, ctx, method, {object});
    }
    call(rt, ctx, 0x08A20CC8u, {frame.at(0u), key});
    const u32 held = word(rt, frame.at(0u));
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA7F4u});
    call(rt, ctx, 0x08A209A4u, {held}, {time});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Sets up the object at a0: its text (format 0x08CAA7F4), the handle at +0x38 and six callback registrations.
void func_08A21054(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    setup_text_and_handle_359(rt, ctx, object, 0x08CAA7F4u, frame);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A20E80u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAA848u, 0x08A213C0u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAA850u, 0x08A20D48u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAA858u, 0x08A211BCu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAA860u, 0x08A20D94u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CAA868u, 0x08A20EC0u, 0x08A20EC0u});
}

// Stores into the holder at a0 the object 0x08A983D8 makes from 0x08CF6ED8.
void func_08A21A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A983D8u, {frame.at(0u), 0x08CF6ED8u});
    move_holder_359(rt, ctx, target, frame.at(0u));
}

// Destructor-like: restores the vtable 0x08CD0808 of the object at a0, runs 0x08A2159C and 0x08A780B0 on it and continues
// in 0x08A5BC54(object, 0x20, 4).
void func_08A21AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD0808u);
        give(ctx, 0x08CD0808u);
        call(rt, ctx, 0x08A2159Cu, {self});
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x20u, 4u});
}

// Sets up the object at a0: its text (format 0x08CAA91C), the handle at +0x38 and five callback registrations.
void func_08A21AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    setup_text_and_handle_359(rt, ctx, object, 0x08CAA91Cu, frame);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A218E8u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A21D5Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAA944u, 0x08A21C48u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CAA94Cu, 0x08A21928u, 0x08A21928u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAA95Cu, 0x08A21A04u});
}

// With a count (a2) above 0, gets an object through 0x08A21818 and hands it (0x08A215F0) the text made by virtual +0xC of
// the object at *a3.
void func_08A21D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 handle = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) <= 0) return;
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A21818u, {holder, argument(ctx, 1), count, handle});
    const u32 source = word(rt, handle);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA8B4u});
    const u32 vtable = word(rt, source);
    give(ctx, vtable);
    call(rt, ctx, word(rt, vtable + 0xCu), {frame.at(8u), source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA91Cu});
    call(rt, ctx, 0x08A215F0u, {object, word(rt, frame.at(8u))});
    release_text_359(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08A202F0
} // namespace gt::game

GT_DECOMP(0x08A202F0u, gt::game::st_08A202F0::func_08A202F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A20360u, gt::game::st_08A202F0::func_08A20360, gt::ReturnKind::Word);
GT_DECOMP(0x08A2055Cu, gt::game::st_08A202F0::func_08A2055C, gt::ReturnKind::Word);
GT_DECOMP(0x08A205FCu, gt::game::st_08A202F0::func_08A205FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A206E8u, gt::game::st_08A202F0::func_08A206E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A209A4u, gt::game::st_08A202F0::func_08A209A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A20D94u, gt::game::st_08A202F0::func_08A20D94, gt::ReturnKind::Word);
GT_DECOMP(0x08A21054u, gt::game::st_08A202F0::func_08A21054, gt::ReturnKind::Word);
GT_DECOMP(0x08A21A04u, gt::game::st_08A202F0::func_08A21A04, gt::ReturnKind::Word);
GT_DECOMP(0x08A21AB4u, gt::game::st_08A202F0::func_08A21AB4, gt::ReturnKind::Word);
GT_DECOMP(0x08A21AF8u, gt::game::st_08A202F0::func_08A21AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A21D5Cu, gt::game::st_08A202F0::func_08A21D5C, gt::ReturnKind::Word);
