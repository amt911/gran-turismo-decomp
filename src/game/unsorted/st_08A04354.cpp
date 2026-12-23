// Structured rewrites of functions from 08A04354 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A04354 {

using namespace gt::game::structured;

namespace {

// Releases the reference-counted string whose characters start at `data` (header of 0xC bytes before them); the shared empty
// one is left alone and v0 keeps its address.
static void release_string_082(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 empty_string = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    give(ctx, empty_string);
    if (header != empty_string) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// The script accessor shared by two properties: mode 0 reads the property (through `getter`) into `result`, mode 1 builds a
// value from `value` and stores it (through `setter`). `source` holds the object the property belongs to.
static void access_property_082(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 setter) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    if (mode == 0u) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x08A05104u, {holder, source});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8EB0u});
        const u32 property = call(rt, ctx, getter, {object, 0u});
        const u32 copy = frame.at(0x10u);
        call(rt, ctx, 0x0896418Cu, {copy, property});
        const u32 field_10 = word(rt, property + 0x10u);
        const u32 made = frame.at(8u);
        put(rt, frame.at(0x20u), field_10);
        give(ctx, field_10);
        call(rt, ctx, 0x08BEFE64u, {made, copy});
        if (result != made) call(rt, ctx, guest::holder_reset, {result, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 converted = frame.at(0x30u);
    call(rt, ctx, 0x08BEFE08u, {converted, value});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A05104u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8EB0u});
    call(rt, ctx, setter, {object, converted});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

// Script function: blends the colours of arguments[0] and arguments[1] by the weight that arguments[2] gives (virtual +0x54)
// and assigns the new colour to `result`. Needs at least 3 arguments (`count`).
void func_08A04354(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    if (count < 3) return;
    const u32 first_holder = frame.at(4u);
    const u32 second_holder = frame.at(8u);
    call(rt, ctx, 0x08A03E58u, {first_holder, arguments});
    call(rt, ctx, 0x08A03E58u, {second_holder, arguments + 4u});
    const u32 weight_object = word(rt, arguments + 8u);
    if (weight_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D38u});
    const u32 weight_method = word(rt, word(rt, weight_object) + 0x54u);
    give(ctx, weight_method);
    const float weight = call_float(rt, ctx, weight_method, {weight_object});
    const u32 first = word(rt, first_holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D40u});
    const u32 second = word(rt, second_holder);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D40u});
    const float rest = 1.0f - weight;
    float blended[4];
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 channel = 0x20u + i * 4u;
        blended[i] = psp_mul(weight, float_at(rt, first + channel)) + psp_mul(rest, float_at(rt, second + channel));
    }
    const u32 colour = frame.at(0x10u);
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, colour + i * 4u, blended[i]);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    const u32 made = frame.at(0u);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x08A042F4u, {made, colour});
    if (result != made) call(rt, ctx, guest::holder_reset, {result, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
}

// Script accessor: mode 0 assigns to `result` an integer object with the field +0x30 of the object behind `source`; mode 1
// turns the value that (*value_holder) answers (virtual +0x3C) into an object and copies it to that field's block at +0x20.
void func_08A04704(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x08A03E58u, {holder, source});
    give(ctx, 1u);
    if (mode == 0u) {
        const u32 owner = word(rt, holder);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D40u});
        const u32 number = word(rt, owner + 0x30u);
        const u32 made = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {made, number});
        if (result != made) call(rt, ctx, guest::holder_reset, {result, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
    } else if (mode == 1u) {
        const u32 owner = word(rt, holder);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D40u});
        const u32 object = word(rt, value_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8D38u});
        const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
        const u32 text = frame.at(4u);
        call(rt, ctx, 0x089F9ED4u, {text, answer});
        const u32 produced = frame.at(0x10u);
        call(rt, ctx, 0x08A0B0CCu, {produced, text});
        const u32 target = owner + 0x20u;
        if (target != produced) {
            call(rt, ctx, 0x089641C4u, {target, produced});
            put(rt, target + 0x10u, word(rt, frame.at(0x20u)));
        }
        release_string_082(rt, ctx, word(rt, text), frame.at(0u));
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Script accessor (result, source, mode, value): mode 0 reads through 0x08A04FB4, mode 1 writes through 0x08A05490.
void func_08A05528(Runtime &rt, AllegrexContext &ctx) {
    access_property_082(rt, ctx, 0x08A04FB4u, 0x08A05490u);
}

// Script accessor (result, source, mode, value): mode 0 reads through 0x08A04FD0, mode 1 writes through 0x08A05640.
void func_08A056D8(Runtime &rt, AllegrexContext &ctx) {
    access_property_082(rt, ctx, 0x08A04FD0u, 0x08A05640u);
}

// Registers a component class on `self`: names it, replaces the weak reference at +0x38 and declares its script members.
void func_08A06244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(4u);
    const u32 set_name = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA8EB0u, frame.at(1u)});
    call(rt, ctx, set_name, {self, name});
    release_string_082(rt, ctx, word(rt, name), frame.at(0u));
    const u32 parent = call(rt, ctx, 0x089D8374u);
    if (parent != 0u) call(rt, ctx, guest::object_retain_weak, {parent});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, parent);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A066F0u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA8E2Cu, 0x08A05528u, 0x08A05528u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA8E38u, 0x08A056D8u, 0x08A056D8u});
    struct Member {
        u32 declare, label, default_value, slot;
    };
    const Member members[] = {{0x08C10D98u, 0x08CA8EDCu, 0x08C8DD94u, 0x20u},
                              {0x08C11138u, 0x08CA8EECu, 0x08C8DD8Cu, 0x18u},
                              {0x08C10D98u, 0x08CA8EFCu, 0x08C8DD84u, 0x10u},
                              {0x08C11138u, 0x08CA8F08u, 0x08C8DD7Cu, 0x8u}};
    for (const Member &member : members) {
        const u32 second = word(rt, member.default_value + 4u);
        const u32 first = word(rt, member.default_value);
        const u32 pair = frame.at(member.slot);
        put(rt, pair, first);
        put(rt, pair + 4u, second);
        give(ctx, member.default_value);
        call(rt, ctx, member.declare, {self, member.label, pair, first, second});
    }
}

// Constructor of `self`: sets its vtables, allocates the block at +0xA8 (begin, end, capacity) and initialises its 4 bytes
// with 0x08BE78E8 from a temporary of -1 and 1.0 parameters.
void func_08A065A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 block = self + 0xA8u;
    GuestFrame frame(ctx, 0x90u);
    const u32 temporary = frame.at(0x10u);
    constexpr u32 temporary_table = 0x08CCFF88u;
    call(rt, ctx, 0x089D8E2Cu, {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    put(rt, self, 0x08CC71A0u);
    put(rt, self + 0x38u, 0x08CC738Cu);
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {0u, 4u});
    put(rt, block, buffer);
    put(rt, block + 4u, buffer);
    put(rt, block + 8u, buffer);
    call(rt, ctx, 0x089D76A8u, {temporary});
    put(rt, frame.at(0x60u), 0xFFFFFFFFu);
    put(rt, frame.at(0x40u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x50u), 1.0f);
    put(rt, temporary, temporary_table);
    for (const u32 offset : {0x3Cu, 0x38u, 0x34u, 0x30u, 0x5Cu, 0x58u, 0x54u}) put_float(rt, frame.at(offset), 1.0f);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x08BE78E8u, {buffer, 0u, temporary, frame.at(0u)});
    put(rt, temporary, temporary_table);
    call(rt, ctx, 0x089D6684u, {temporary});
    const u32 begin = word(rt, block);
    put(rt, block + 4u, begin);
    put(rt, self + 0xB4u, 0u);
    give(ctx, begin);
}

// Sets flag 4 of self +0x1A0, and clears it again if any entry of the list at +0x10C has a level (+0xC) below 1.
void func_08A06ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = self + 0x10Cu;
    GuestFrame frame(ctx, 0x30u);
    const u32 flags = word(rt, self + 0x1A0u) | 4u;
    put(rt, self + 0x1A0u, flags);
    give(ctx, flags);
    const s32 count = signed_of(call(rt, ctx, 0x089FA8A0u, {list}));
    if (count <= 0) return;
    for (s32 index = 0; index != count; ++index) {
        const u32 entry = call(rt, ctx, 0x089F9B34u, {list, static_cast<u32>(index)});
        if (float_at(rt, entry + 0xCu) < 1.0f) {
            const u32 cleared = word(rt, self + 0x1A0u) & ~4u;
            put(rt, self + 0x1A0u, cleared);
            give(ctx, cleared);
            break;
        }
    }
}

// Sets the level f12 (+0xC, with -1 at +0x10) of entry `index` (clamped to the last) of the list at self +0x10C, or of every
// entry when `index` is negative; then updates the flag (0x08A06ED8).
void func_08A074C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 index = signed_of(argument(ctx, 1));
    const float level = float_argument(ctx, 0);
    {
        const u32 list = self + 0x10Cu;
        GuestFrame frame(ctx, 0x30u);
        const s32 count = signed_of(call(rt, ctx, 0x089FA8A0u, {list}));
        if (index >= 0) {
            if (index >= count) index = count - 1;
            const u32 entry = call(rt, ctx, 0x089F9B34u, {list, static_cast<u32>(index)});
            put(rt, entry + 0x10u, 0xFFFFFFFFu);
            put_float(rt, entry + 0xCu, level);
        } else if (count > 0) {
            for (s32 i = 0; i != count; ++i) {
                const u32 entry = call(rt, ctx, 0x089F9B34u, {list, static_cast<u32>(i)});
                put(rt, entry + 0x10u, 0xFFFFFFFFu);
                put_float(rt, entry + 0xCu, level);
            }
        }
    }
    tail_call(ctx, 0x08A06ED8u, {self});
}

// Script call (-, source, count, arguments): calls virtual +0x1B8 of the object behind `source` with the integer of
// arguments[1] (-1 if count < 2) and the float of arguments[0].
void func_08A082A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A08228u, {holder, source});
    give(ctx, count < 2 ? 1u : 0u);
    u32 number = 0xFFFFFFFFu;
    if (count >= 2) {
        const u32 second = word(rt, arguments + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA90B8u});
        number = call_virtual(rt, ctx, second, 0x3Cu, {second});
    }
    const u32 target = word(rt, holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA90C0u});
    const u32 first = word(rt, arguments);
    const u32 method = word(rt, word(rt, target) + 0x1B8u);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA90B8u});
    const u32 float_method = word(rt, word(rt, first) + 0x54u);
    give(ctx, float_method);
    const float amount = call_float(rt, ctx, float_method, {first});
    call(rt, ctx, method, {target, number}, {amount});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Script accessor (result, source, mode, value) of the 2-bit field at bits 6-7 of +0x1A0: mode 0 reads it as an integer
// object, mode 1 writes it from (*value).
void func_08A085B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x08A08228u, {holder, source});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA90C0u});
        const u32 flags = word(rt, object + 0x1A0u);
        const u32 made = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {made, bit_field(flags, 6u, 2u)});
        if (result != made) call(rt, ctx, guest::holder_reset, {result, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A08228u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA90C0u});
    const u32 number_object = word(rt, value);
    if (number_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA90B8u});
    const u32 number = call_virtual(rt, ctx, number_object, 0x3Cu, {number_object});
    put(rt, object + 0x1A0u, with_bit_field(word(rt, object + 0x1A0u), number, 6u, 2u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Copies the 0x14-byte value at `value` into entry `index` (clamped to the last) of the list at self +0x10C, or into every
// entry when `index` is negative; then updates the flag (0x08A06ED8).
void func_08A086B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    s32 index = signed_of(argument(ctx, 2));
    {
        const u32 list = self + 0x10Cu;
        GuestFrame frame(ctx, 0x20u);
        const s32 count = signed_of(call(rt, ctx, 0x089FA8A0u, {list}));
        if (index >= 0) {
            if (index >= count) index = count - 1;
            const u32 entry = call(rt, ctx, 0x089F9B34u, {list, static_cast<u32>(index)});
            if (entry != value) {
                call(rt, ctx, 0x089641C4u, {entry, value});
                put(rt, entry + 0x10u, word(rt, value + 0x10u));
            }
        } else if (count > 0) {
            for (s32 i = 0; i != count; ++i) {
                const u32 entry = call(rt, ctx, 0x089F9B34u, {list, static_cast<u32>(i)});
                if (entry != value) {
                    call(rt, ctx, 0x089641C4u, {entry, value});
                    put(rt, entry + 0x10u, word(rt, value + 0x10u));
                }
            }
        }
    }
    tail_call(ctx, 0x08A06ED8u, {self});
}

} // namespace st_08A04354
} // namespace gt::game

GT_DECOMP(0x08A04354u, gt::game::st_08A04354::func_08A04354, gt::ReturnKind::Word);
GT_DECOMP(0x08A04704u, gt::game::st_08A04354::func_08A04704, gt::ReturnKind::Word);
GT_DECOMP(0x08A05528u, gt::game::st_08A04354::func_08A05528, gt::ReturnKind::Word);
GT_DECOMP(0x08A056D8u, gt::game::st_08A04354::func_08A056D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A06244u, gt::game::st_08A04354::func_08A06244, gt::ReturnKind::Word);
GT_DECOMP(0x08A065A0u, gt::game::st_08A04354::func_08A065A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A06ED8u, gt::game::st_08A04354::func_08A06ED8, gt::ReturnKind::Word);
GT_DECOMP(0x08A074C0u, gt::game::st_08A04354::func_08A074C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A082A8u, gt::game::st_08A04354::func_08A082A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A085B0u, gt::game::st_08A04354::func_08A085B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A086B0u, gt::game::st_08A04354::func_08A086B0, gt::ReturnKind::Word);
