// Structured rewrites of functions from 0886978C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886978C {

using namespace gt::game::structured;

// Under the lock of `self`: looks up the object for key 0x08C9F650 in the table at self+0x1B0 and, if found, passes `value` to 0x0886E008.
void func_0886978C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {self});
        const u32 object = call(rt, ctx, 0x0886A020u, {self + 0x1B0u, 0x08C9F650u, 0u});
        if (object != 0u) call(rt, ctx, 0x0886E008u, {object, value});
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

// Under the lock of `self`: finds an object (key, subkey) in the table at self+0x1B0 and sets `angle` on the part reached through it.
void func_08869B28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 subkey = argument(ctx, 2);
    const float angle = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {self});
        const u32 object = call(rt, ctx, 0x0886A020u, {self + 0x1B0u, key, subkey});
        if (object != 0u) {
            const u32 found = call(rt, ctx, 0x0886A9A0u, {object, 4u});
            const u32 part = call(rt, ctx, 0x08B93734u, {found});
            if (part != 0u) call(rt, ctx, 0x08870870u, {part}, {angle});
        }
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

// Turns state 6 of `self` on (`enable` != 0) or off if needed, then forwards `enable` to 0x088738DC for the member at self[0x70]+0x28.
void func_0886E008(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 enable = argument(ctx, 1);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        if (enable != 0u) {
            if (call(rt, ctx, 0x0886A9A0u, {self, 6u}) == 0u) {
                call(rt, ctx, 0x0886AAA4u, {self, word(rt, self + 0x70u) + 0x28u});
            }
        } else {
            if (call(rt, ctx, 0x0886A9A0u, {self, 6u}) != 0u) call(rt, ctx, 0x0886AA0Cu, {self, 6u});
        }
        target = word(rt, self + 0x70u) + 0x28u;
    }
    tail_call(ctx, 0x088738DCu, {target, enable});
}

// Stores `angle` at +0x94 of the object self[0xC], then writes to its +0x90 the second float of a vector from 0x08A517B4 after 0x08B4A6A0
// (factor 57.2958).
void func_08870870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float angle = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, word(rt, self + 0xCu) + 0x94u, angle);
    call(rt, ctx, 0x08A517B4u, {frame.at(0x10u), word(rt, self + 0xCu), 3u});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame.at(offset), word(rt, frame.at(0x10u + offset)));
    call(rt, ctx, 0x08B4A6A0u, {frame.at(0u)}, {float_of(0x42652EE0u)});
    const u32 object = word(rt, self + 0xCu);
    put(rt, object + 0x90u, word(rt, frame.at(4u)));
    give(ctx, object);
}

// Constructor of `self`: base class, vtable, a new 0xC0-byte member at +0xC and, at +0x10, the address of a lazily initialised static.
void func_088710DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0887E1E0u, {self});
    put(rt, self, 0x08CBF948u);

    const u32 member = call(rt, ctx, 0x08B62344u, {0xC0u});
    const u32 empty_string = 0x08D75298u + 0xCu;
    put(rt, member + 0x80u, 0u);
    put(rt, member + 0x84u, 0u);
    put(rt, member + 0x88u, empty_string);
    put8(rt, member + 0x8Cu, 0u);
    put(rt, member + 0x90u, 0u);
    put(rt, member + 0x94u, 0u);
    for (u32 i = 0u; i < 3u; ++i) put(rt, member + 0xA0u + i * 0xCu, empty_string);
    call(rt, ctx, 0x08B4E648u, {member, 0xFFFFFFFFu});
    call(rt, ctx, 0x08B4E648u, {member + 0x40u});
    for (u32 i = 0u; i < 3u; ++i) put8(rt, member + 0x98u + i * 0xCu, 0u);
    put(rt, self + 0xCu, member);

    const u32 guard = 0x08D75360u;
    const u32 instance = 0x08D75368u;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, instance, 0x08CBF970u);
        give(ctx, 0x08CBF970u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, self + 0x10u, instance);
}

// Constructor of `self`: a new 0x368-byte block for `owner` at +4 (24 + 48 entries of 12 bytes) and, at +8, the address of a lazily
// initialised static.
void func_0887C7A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBFE88u);

    const u32 block = call(rt, ctx, 0x08B62344u, {0x368u});
    put(rt, block, owner);
    u32 entry = block + 4u;
    for (u32 i = 0u; i < 24u; ++i, entry += 0xCu) call(rt, ctx, 0x08AC26A4u, {entry + 8u, 0u});
    entry = block + 0x124u;
    for (u32 i = 0u; i < 48u; ++i, entry += 0xCu) call(rt, ctx, 0x08AC26A4u, {entry + 8u, 0u});
    put16(rt, block + 0x364u, 0u);
    put16(rt, block + 0x366u, 0u);
    put(rt, self + 4u, block);

    const u32 guard = 0x08D753F8u;
    const u32 instance = 0x08D75400u;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, instance, 0x08CBFED8u);
        give(ctx, 0x08CBFED8u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, self + 8u, instance);
}

// Releases the record mapped at `index` (16-bit table at self+0x10, -1 = none); if the byte self+0x18 is set, goes on to
// 0x088A2364(self[0x3C], index).
void func_088A23EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 listener;
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 slot = s16_at(rt, word(rt, self + 0x10u) + index * 2u);
        const u32 record_offset = static_cast<u32>(slot) * 0x430u;
        if (slot < 0) {
            give(ctx, record_offset);
            return;
        }
        call(rt, ctx, 0x088A3978u, {word(rt, self + 8u) + record_offset});
        put16(rt, word(rt, self + 0x10u) + index * 2u, 0xFFFFu);
        put8(rt, word(rt, self + 0xCu) + static_cast<u32>(slot), 0u);
        const u32 used = word(rt, self + 0x1Cu) - 1u;
        const u32 area_offset = static_cast<u32>(slot) * 20u;
        const u32 area = word(rt, self + 0x60u) + area_offset;
        put(rt, self + 0x1Cu, used);
        call(rt, ctx, 0x0892C034u, {area, area_offset});
        const u32 notify = u8_at(rt, self + 0x18u);
        give(ctx, notify);
        if (notify == 0u) return;
        listener = word(rt, self + 0x3Cu);
    }
    tail_call(ctx, 0x088A2364u, {listener, index});
}

// Fills `record` from the state self[0] and submits its parts to record[4] / record[0xC]; returns 0 if 0x08906398(self) fails or record[4]
// is null, else 1.
// Arguments: self, record, (unused), object with a virtual at +0x5C, fields, and a flag byte for the second field.
void func_089064D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 object = argument(ctx, 3);
    const u32 fields = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08906398u, {self}) == 0u || word(rt, record + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08909928u, {record, fields + 8u});
    if (flag != 0u) call(rt, ctx, 0x08909998u, {record, fields + 4u});
    put(rt, record + 0x1Cu, word(rt, word(rt, self) + 0x13Cu));
    put(rt, record + 0x20u, word(rt, word(rt, self) + 0x14Cu));

    const u32 base = word(rt, self);
    const u32 answer = call_virtual(rt, ctx, object, 0x5Cu, {object});
    const u32 table = word(rt, word(rt, word(rt, self) + 0x14u) + 0x48u);
    const u32 inverted = bit_field(answer, 7, 1) ^ 1u;
    const u32 made = call(rt, ctx, 0x08BD2D74u, {inverted, word(rt, table + 0x28u), word(rt, table + 0x38u)});
    call(rt, ctx, 0x089099B8u, {base + 0x28u, made});
    call(rt, ctx, 0x08AF1DC8u, {word(rt, record + 4u), base + 0x1Cu, 0x189u});

    u32 state = word(rt, self);
    if (word(rt, state + 0x68u) != 0u) {
        call(rt, ctx, 0x08AF1DC8u, {word(rt, record + 4u), state + 0x64u, 0x60000u});
        state = word(rt, self);
    }
    if (word(rt, state + 0x84u) != 0u) {
        call(rt, ctx, 0x08AF1DC8u, {word(rt, record + 4u), state + 0x80u, 0x20u});
        state = word(rt, self);
    }
    call(rt, ctx, 0x08905AE4u, {word(rt, state + 0x14u), state});
    state = word(rt, self);
    if (word(rt, state + 0xE8u) != 0u) {
        call(rt, ctx, 0x08AF1DC8u, {word(rt, record + 0xCu), state + 0xE4u, 8u});
        state = word(rt, self);
    }
    if (word(rt, state + 0xCCu) != 0u) {
        call(rt, ctx, 0x08AF1DC8u, {word(rt, record + 0xCu), state + 0xC8u, 0x20u});
    }
    give(ctx, 1u);
}

} // namespace st_0886978C
} // namespace gt::game

GT_DECOMP_NESTED(0x0886978Cu, gt::game::st_0886978C::func_0886978C, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x08869B28u, gt::game::st_0886978C::func_08869B28, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x0886E008u, gt::game::st_0886978C::func_0886E008, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x08870870u, gt::game::st_0886978C::func_08870870, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088710DCu, gt::game::st_0886978C::func_088710DC, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x0887C7A0u, gt::game::st_0886978C::func_0887C7A0, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x088A23ECu, gt::game::st_0886978C::func_088A23EC, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x089064D8u, gt::game::st_0886978C::func_089064D8, gt::ReturnKind::Word);
