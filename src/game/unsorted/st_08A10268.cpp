// Structured rewrites of functions from 08A10268 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A10268 {

using namespace gt::game::structured;

namespace {

// Drops the temporary string whose data pointer is stored at `text` (the shared empty string is left alone).
static void release_text_357(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Makes `handle` the weakly held object at object+0x38: retains it and releases the one held before.
static void replace_held_357(Runtime &rt, AllegrexContext &ctx, u32 object, u32 handle) {
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
}

// When a2 > 0: reads a string holder, asks *a3 (virtual +0x3C) and stores whether the answer is non-zero at string+offset.
static void store_answer_357(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(argument(ctx, 2));
    if (count <= 0) return;
    call(rt, ctx, 0x08A12150u, {frame.at(0u), argument(ctx, 1), argument(ctx, 2), holder});
    const u32 string = word(rt, frame.at(0u));
    if (string == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9930u});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9904u});
    const u32 flag = call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u ? 1u : 0u;
    put8(rt, string + offset, flag);
    give(ctx, flag);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace

// Destructor of the object in a0: resets its two vtables, releases the weak object at +0x74 and the four holders at
// +0x64..+0x70, then goes on into 0x089BBAC8.
void func_08A10268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 0x74u);
        put(rt, self, 0x08CB9110u);
        put(rt, self + 0x38u, 0x08CB92DCu);
        give(ctx, owner);
        if (owner != 0u) call(rt, ctx, guest::object_release_weak, {owner});
        call(rt, ctx, guest::holder_destroy, {self + 0x70u});
        call(rt, ctx, guest::holder_destroy, {self + 0x6Cu});
        call(rt, ctx, guest::holder_destroy, {self + 0x68u});
        call(rt, ctx, guest::holder_destroy, {self + 0x64u});
    }
    tail_call(ctx, 0x089BBAC8u, {self});
}

// Set-up of the screen object in a0: its virtual +0x108 gets a formatted string, a new handle replaces the one at
// +0x38 and two handlers are registered.
void func_08A11D04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA98D8u, frame.at(1u)});
    call_pointer(rt, ctx, method, {self, text});
    release_text_357(rt, ctx, text, frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08965418u);
    replace_held_357(rt, ctx, self, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A11C60u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A11A98u});
}

// a2 > 0 enables it; a3 is a holder of the object asked. The yes/no answer goes to byte +0x1D of the string.
void func_08A12190(Runtime &rt, AllegrexContext &ctx) {
    store_answer_357(rt, ctx, 0x1Du);
}

// a2 > 0 enables it; a3 is a holder of the object asked. The yes/no answer goes to byte +0x1E of the string.
void func_08A12218(Runtime &rt, AllegrexContext &ctx) {
    store_answer_357(rt, ctx, 0x1Eu);
}

// Refreshes the object in a0: the two scales at +0x1B0/+0x1B4 become the size read by 0x08ACCB50 divided by 512 (1.0
// when unavailable), then the part at +0x240 and the two timers are updated.
void func_08A12B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08ACCB50u, {self + 0x240u, 0u, frame.at(0u), frame.at(4u)});
    const u32 record = word(rt, self + 0x148u);
    const u32 available = call(rt, ctx, 0x08A197F0u, {self + 0x140u});
    if (record != 0u && available != 0u) {
        const float width = static_cast<float>(s32_at(rt, frame.at(0u)));
        const float height = static_cast<float>(s32_at(rt, frame.at(4u)));
        put_float(rt, self + 0x1B0u, width * float_of(0x3B000000u));
        put_float(rt, self + 0x1B4u, height * float_of(0x3B000000u));
    } else {
        put_float(rt, self + 0x1B4u, 1.0f);
        put_float(rt, self + 0x1B0u, 1.0f);
    }
    call(rt, ctx, 0x08ACCB98u, {self + 0x240u, 0u});
    call(rt, ctx, 0x08A128E0u, {self + 0x1E0u, 0x3E9u, 0x7530u});
    call(rt, ctx, 0x08A128E0u, {self + 0x1CCu, 0x3E9u, 0xEA60u});
}

// Update of the object in a0 according to its state at +0xC (1: sets the byte at +0x40; 2: runs the part at +0x200),
// between 0x08B34888 and 0x08B34B24 on the part at +0x10.
void func_08A1371C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {object + 0x10u});
        const u32 state = word(rt, object + 0xCu);
        give(ctx, 2u);
        if (state == 1u) {
            put8(rt, object + 0x40u, state);
        } else if (state == 2u) {
            call(rt, ctx, 0x08B28C74u, {object + 0x200u});
        }
    }
    tail_call(ctx, 0x08B34B24u, {object + 0x10u});
}

// Constructor of the object in a0 (a1-a3 go to the base constructor): vtable, members, sub-objects and default values.
void func_08A13FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 view = self + 0x240u;
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089C1614u, {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    put(rt, self, 0x08CD0418u);
    put(rt, self + 0xCu, 0u);
    call(rt, ctx, 0x08B28D34u, {self + 0x10u});

    put(rt, frame.at(8u), 0x08A13BE0u);
    put(rt, frame.at(0xCu), self);
    put(rt, frame.at(4u), 0x10000u);
    put(rt, frame.at(0u), 0u);
    const u32 first = call(rt, ctx, 0x08B2E314u, {3u, 0u});
    const u32 second = call(rt, ctx, 0x08B2E134u, {first});
    put(rt, self + 0x3Cu, call(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), second, 0u}));

    put8(rt, self + 0x40u, 0u);
    put8(rt, self + 0x41u, 0u);
    for (u32 offset = 0x44u; offset <= 0x58u; offset += 4u) put(rt, self + offset, 0u);
    call(rt, ctx, 0x08C15D40u, {self + 0x5Cu});
    for (u32 offset = 0x78u; offset <= 0x9Cu; offset += 4u) put(rt, self + offset, 0u);
    call(rt, ctx, 0x08B2410Cu, {self + 0xA0u});
    call(rt, ctx, 0x08A19CC0u, {self + 0x140u});
    call(rt, ctx, 0x08A19CC0u, {self + 0x178u});

    put(rt, self + 0x1B8u, 4u);
    put(rt, self + 0x1C0u, 0u);
    put(rt, self + 0x1C4u, 0u);
    put_float(rt, self + 0x1B0u, 1.0f);
    put_float(rt, self + 0x1B4u, 1.0f);
    put(rt, self + 0x1BCu, 0u);
    put(rt, self + 0x1C8u, 0u);
    for (u32 i = 0u; i < 8u; ++i) put8(rt, self + 0x1F4u + i, 0u);
    put(rt, self + 0x1FCu, 0u);
    give(ctx, 0u);
    call(rt, ctx, 0x08B28D34u, {self + 0x200u});
    call(rt, ctx, 0x08ACECFCu, {view});

    put8(rt, self + 0x780u, 0u);
    put8(rt, self + 0x781u, 0u);
    put8(rt, self + 0x782u, 0u);
    put(rt, self + 0x784u, 0u);
    call(rt, ctx, 0x08ACCF00u, {self + 0x78u, 1u, 0u, 0u});
    call(rt, ctx, 0x08ACCF00u, {self + 0x8Cu, 1u, 0u, 0u});
    call(rt, ctx, 0x08A128E0u, {self + 0x1CCu, 0u, 0u});
    call(rt, ctx, 0x08A128E0u, {self + 0x1E0u, 0u, 0u});
    call(rt, ctx, 0x08ACCC38u, {view}, {1.0f});
    call(rt, ctx, 0x08ACCBA0u, {view, 0u});
    give(ctx, 0x08D00000u);
    call(rt, ctx, 0x08ACF184u, {word(rt, 0x08CFFAACu), 1u});
}

// Gives the object at a0+0x18 a value: 0 when the flag in a1 (low byte) is set, otherwise the one 0x089C4FD4 reads
// from the object fetched by 0x089C9C34.
void func_08A14374(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    give(ctx, flag);
    if (flag != 0u) {
        call(rt, ctx, 0x08A1AA24u, {self + 0x18u, 0u});
        return;
    }
    call(rt, ctx, 0x089C9C34u, {frame.at(0u), 0u});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9A60u});
    const u32 value = call(rt, ctx, 0x089C4FD4u, {object});
    call(rt, ctx, 0x08A1AA24u, {self + 0x18u, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Creates the 0x1B0-byte object with its default strings and hands it to the owner in a0 (0x08A2A218).
void func_08A14778(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x1B0u, 4u});
    call(rt, ctx, 0x08A2A154u, {object});
    const u32 member = object + 0x18u;
    put(rt, object, 0x08CD04B0u);
    give(ctx, 0x08CD04B0u);
    call(rt, ctx, 0x08A1A914u, {member});
    call(rt, ctx, 0x08B28D34u, {object + 0xACu});
    call(rt, ctx, 0x08B28D34u, {object + 0xD8u});

    const u32 name = object + 0x10Du;
    const u32 code = object + 0x18Du;
    put(rt, object + 0x104u, 0u);
    put(rt, object + 0x108u, 0u);
    put8(rt, object + 0x10Cu, 0u);
    for (u32 offset = 0u; offset < 0x80u; offset += 4u) put_unaligned(rt, name + offset, word(rt, 0x08C8E2B0u + offset));
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put_unaligned(rt, code + offset, word(rt, 0x08C8E290u + offset));
    call(rt, ctx, guest::memset, {name, 0u, 0x80u});
    call(rt, ctx, guest::memset, {code, 0u, 0x20u});
    call(rt, ctx, 0x08B7C830u, {name, 0x08CA9A84u, 0x80u});
    put(rt, object + 0x14u, member);
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A2A218u, {owner, frame.at(0u)});
}

// Set-up of the screen object in a0: its virtual +0x108 gets a formatted string, a new handle replaces the one at
// +0x38 and the event handlers are registered.
void func_08A14980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA9A6Cu, frame.at(1u)});
    call_pointer(rt, ctx, method, {self, text});
    release_text_357(rt, ctx, text, frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A2A110u);
    replace_held_357(rt, ctx, self, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A14940u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AACu, 0x08A14FF0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AB8u, 0x08A146ECu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AC4u, 0x08A14650u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AD0u, 0x08A1503Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AE0u, 0x08A1511Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AE8u, 0x08A1424Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA9AF0u, 0x08A14254u});
}

// When the level in a2 is positive: builds a string from the object referenced by a3 (virtual +0xC) and passes it to
// 0x08A142B8 on the object that 0x08A14610 returns in a holder.
void func_08A1503C(Runtime &rt, AllegrexContext &ctx) {
    const u32 reference = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(8u);
    const u32 text = frame.at(4u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    call(rt, ctx, 0x08A14610u, {holder, argument(ctx, 1), argument(ctx, 2), reference});
    const u32 target = word(rt, holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9A6Cu});
    const u32 source = word(rt, reference);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9A08u});
    call_virtual(rt, ctx, source, 0xCu, {text, source});
    call(rt, ctx, 0x08A142B8u, {target, text});
    release_text_357(rt, ctx, text, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08A10268
} // namespace gt::game

GT_DECOMP(0x08A10268u, gt::game::st_08A10268::func_08A10268, gt::ReturnKind::Word);
GT_DECOMP(0x08A11D04u, gt::game::st_08A10268::func_08A11D04, gt::ReturnKind::Word);
GT_DECOMP(0x08A12190u, gt::game::st_08A10268::func_08A12190, gt::ReturnKind::Word);
GT_DECOMP(0x08A12218u, gt::game::st_08A10268::func_08A12218, gt::ReturnKind::Word);
GT_DECOMP(0x08A12B60u, gt::game::st_08A10268::func_08A12B60, gt::ReturnKind::Word);
GT_DECOMP(0x08A1371Cu, gt::game::st_08A10268::func_08A1371C, gt::ReturnKind::Word);
GT_DECOMP(0x08A13FC8u, gt::game::st_08A10268::func_08A13FC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A14374u, gt::game::st_08A10268::func_08A14374, gt::ReturnKind::Word);
GT_DECOMP(0x08A14778u, gt::game::st_08A10268::func_08A14778, gt::ReturnKind::Word);
GT_DECOMP(0x08A14980u, gt::game::st_08A10268::func_08A14980, gt::ReturnKind::Word);
GT_DECOMP(0x08A1503Cu, gt::game::st_08A10268::func_08A1503C, gt::ReturnKind::Word);
