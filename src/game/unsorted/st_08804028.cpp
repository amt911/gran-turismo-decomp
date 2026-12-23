// Structured rewrites of functions from 08804028 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08804028 {

using namespace gt::game::structured;

namespace {

// The object both factories build: 0x1C bytes, vtable 0x08CB8BD8, members at +0x14 and +0x18, handed to the owner
// through a frame slot.
static void create_object_300(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CB8BD8u);
    call(rt, ctx, 0x08A80FA4u, {object + 0x14u, first});
    call(rt, ctx, 0x08A983E8u, {object + 0x18u, second});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {owner, frame.at(0u)});
}

} // namespace

// Runs the static constructor list (cursor at 0x08CDC504) once, then registers 0x08C7C430 with 0x08B76A84 and sets
// the done flag at 0x08CE1400.
void func_08804028(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 done = u8_at(rt, 0x08CE1400u);
    if (done != 0u) {
        give(ctx, done);
        return;
    }
    u32 cursor = word(rt, 0x08CDC504u);
    u32 constructor = word(rt, cursor);
    while (constructor != 0u) {
        cursor += 4u;
        put(rt, 0x08CDC504u, cursor);
        give(ctx, cursor);
        call(rt, ctx, constructor);
        cursor = word(rt, 0x08CDC504u);
        constructor = word(rt, cursor);
    }
    give(ctx, 1u);
    call(rt, ctx, 0x08B76A84u, {0x08C7C430u});
    put8(rt, 0x08CE1400u, 1u);
    give(ctx, 1u);
}

// Static initialiser dispatch: for priority 0xFFFF, phase 1 goes to 0x08B2AFE0 and phase 0 to 0x08B2B020, both with
// the table at 0x08CE141C.
void func_0880451C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (phase == 1u) {
        tail_call(ctx, 0x08B2AFE0u, {0x08CE141Cu});
    } else if (phase == 0u) {
        tail_call(ctx, 0x08B2B020u, {0x08CE141Cu});
    }
}

// Static initialiser dispatch: for priority 0xFFFF, phase 1 goes to 0x08ACFA08 and phase 0 to 0x08ACFCF8, both with
// the table at 0x08CE1F38.
void func_08805034(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (phase == 1u) {
        tail_call(ctx, 0x08ACFA08u, {0x08CE1F38u});
    } else if (phase == 0u) {
        tail_call(ctx, 0x08ACFCF8u, {0x08CE1F38u});
    }
}

// Static initialiser dispatch (phase, priority 0xFFFF): phase 1 builds the objects around 0x08CE27F4 and registers
// 0x08805238, phase 0 goes to 0x08AD09EC.
void func_08805320(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if (phase == 1u) {
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08AD09ACu, {0x08CE27F4u, priority});
            call(rt, ctx, 0x08AC2B20u, {0x08CE27F0u, 0x08CE27F4u, 0x08CDC5ACu});
        }
        tail_call(ctx, 0x08AC2B64u, {0x08CE27E8u, 0x08805238u, 0u});
    } else if (phase == 0u) {
        give(ctx, 0xFFFFu);
        if (priority == 0xFFFFu) tail_call(ctx, 0x08AD09ECu, {0x08CE27F4u, priority});
    } else {
        give(ctx, 1u);
    }
}

// (unused, a1 = key, a2 = count, a3 = object slot): if count > 0, asks the object for an index (virtual +0x3C) and
// writes it, with its word of the table at 0x08C87CEC, into the record found for the key.
void func_08806558(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const u32 index = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08A57854u, {frame.at(0u), key});
    u32 entry = word(rt, frame.at(0u));
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DD8u});
    u32 record = word(rt, entry + 0x1Cu);
    if (record == 0u) {
        entry = word(rt, entry + 0x18u);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DBCu});
        record = word(rt, entry + 0xCu);
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    const u32 table_entry = 0x08C87CECu + index * 4u;
    const u32 value = word(rt, table_entry);
    put(rt, record, index);
    put(rt, record + 4u, value);
    give(ctx, table_entry);
}

// (result, a1 = pointer to text): builds a 60-byte value from the text; if its copy starts with a nonzero word,
// assigns the string 0x08CF6ED8 to result, else assigns what 0x08A32350 produces. Returns result.
void func_08808690(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 text_slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const u32 built = frame.at(0x50u);
    const u32 copy = frame.at(8u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08B10204u, {built, word(rt, text_slot), 1u});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, copy + offset, word(rt, built + offset));
    if (word(rt, copy) != 0u) {
        call(rt, ctx, 0x08A40C14u, {result, 0x08CF6ED8u});
        give(ctx, result);
        return;
    }
    call(rt, ctx, 0x08A32A94u, {holder});
    const u32 source = word(rt, holder);
    u32 item = word(rt, frame.at(0x28u));
    if (source == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08C98024u});
        item = word(rt, frame.at(0x28u));
    }
    call(rt, ctx, 0x08A32350u, {source, item, word(rt, frame.at(0x18u)), 1u});
    call(rt, ctx, guest::free, {item});
    const u32 published = word(rt, holder);
    if (published == 0u) call(rt, ctx, guest::null_object_check, {0x08C98024u});
    call(rt, ctx, 0x08A40C24u, {result, published + 0x14u});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, result);
}

// (owner, first, second): creates an object with the two members and hands it to the owner.
void func_08808948(Runtime &rt, AllegrexContext &ctx) {
    create_object_300(rt, ctx);
}

// (owner, first, second): creates an object with the two members and hands it to the owner.
void func_08808CC8(Runtime &rt, AllegrexContext &ctx) {
    create_object_300(rt, ctx);
}

// Initialises self: sends it the text 0x08C98334 (virtual +0x108), installs a new weakly retained object at +0x38 and
// registers its handlers.
void func_0880AFAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 handler = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08C98334u, frame.at(1u)});
    call_pointer(rt, ctx, handler, {self, frame.at(4u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 object = call(rt, ctx, 0x08965B18u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, object);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0880B53Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9839Cu, 0x0880AD64u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C983A4u, 0x0880B2D8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C983ACu, 0x0880AE0Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08C983B0u, 0x0880B0F8u});
}

// Constructs self: vtables, a zeroed 28-byte block at +0xE8 and at +0xEC the global at 0x08D75000, which is set up
// when 0x08B6441C answers non-zero for the guard byte at 0x08D74FF8.
void func_0880B41C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBA3A0u);
    put(rt, self + 0x38u, 0x08CBA5D8u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x1Cu});
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put8(rt, block + 8u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put(rt, block + 0xCu + i * 4u, 0u);
    put(rt, self + 0xE8u, block);
    const u32 guard = 0x08D74FF8u;
    const u32 global = 0x08D75000u;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, global, 0x08CBCBD0u);
        give(ctx, 0x08CBCBD0u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, self + 0xECu, global);
}

// (self, value): runs 0x0886923C and 0x088692E8 on the member at +0x30, then stores value at +0x200.
void func_0880B5E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0886923Cu, {self + 0x30u, self + 0x28u});
    call(rt, ctx, 0x088692E8u, {self + 0x30u});
    put(rt, self + 0x200u, value);
}

// Updates the member at self+0x30 under self's lock with a time step: the microseconds at +0xF0 of the object at
// 0x08CFFAAC, in seconds, clamped to [1/60, 0.05].
void func_0880B938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 clock = word(rt, 0x08CFFAACu);
    {
        GuestFrame frame(ctx, 0x20u);
        const float shortest = float_of(0x3C888889u);
        const float longest = float_of(0x3D4CCCCEu);
        const float seconds = static_cast<float>(s32_at(rt, clock + 0xF0u)) * float_of(0x358637BDu);
        float step = shortest;
        if (!(seconds < shortest)) step = seconds < longest ? seconds : longest;
        call(rt, ctx, guest::heap_lock, {self});
        call(rt, ctx, 0x08869444u, {self + 0x30u}, {step});
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

} // namespace st_08804028
} // namespace gt::game

GT_DECOMP(0x08804028u, gt::game::st_08804028::func_08804028, gt::ReturnKind::Word);
GT_DECOMP(0x0880451Cu, gt::game::st_08804028::func_0880451C, gt::ReturnKind::Word);
GT_DECOMP(0x08805034u, gt::game::st_08804028::func_08805034, gt::ReturnKind::Word);
GT_DECOMP(0x08805320u, gt::game::st_08804028::func_08805320, gt::ReturnKind::Word);
GT_DECOMP(0x08806558u, gt::game::st_08804028::func_08806558, gt::ReturnKind::Word);
GT_DECOMP(0x08808690u, gt::game::st_08804028::func_08808690, gt::ReturnKind::Word);
GT_DECOMP(0x08808948u, gt::game::st_08804028::func_08808948, gt::ReturnKind::Word);
GT_DECOMP(0x08808CC8u, gt::game::st_08804028::func_08808CC8, gt::ReturnKind::Word);
GT_DECOMP(0x0880AFACu, gt::game::st_08804028::func_0880AFAC, gt::ReturnKind::Word);
GT_DECOMP(0x0880B41Cu, gt::game::st_08804028::func_0880B41C, gt::ReturnKind::Word);
GT_DECOMP(0x0880B5E8u, gt::game::st_08804028::func_0880B5E8, gt::ReturnKind::Word);
GT_DECOMP(0x0880B938u, gt::game::st_08804028::func_0880B938, gt::ReturnKind::Word);
