// Structured rewrites of functions from 08A3A398 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3A398 {

using namespace gt::game::structured;

namespace {

// The body shared by 0x08A3B8C4 and 0x08A3B9E8 (a1 = name, a2 = count, a3 = two object pointers): `apply` receives the
// object 0x08A3A9D0 holds for `name`, the temporary that the first object's +0xC virtual fills, and a float.
static void apply_scaled_value_585(Runtime &rt, AllegrexContext &ctx, u32 apply) {
    const u32 name = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    give(ctx, count < 2 ? 1u : 0u);
    float value = 3.0f;
    if (count >= 2) {
        const u32 second = word(rt, objects + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        const u32 table = word(rt, second);
        const u32 method = word(rt, table + 0x54u);
        give_pair(ctx, method, table);
        value = call_float(rt, ctx, method, {second});
    }
    const u32 first = word(rt, objects);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
    call_virtual(rt, ctx, first, 0xCu, {frame.at(0x8u), first});
    call(rt, ctx, 0x08A3A9D0u, {frame.at(0x4u), name});
    const u32 target = word(rt, frame.at(0x4u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u}, {value});
    call(rt, ctx, apply, {target, word(rt, frame.at(0x8u))}, {value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});

    // Drop the temporary: a counted block whose header starts 0xC bytes before its data; the shared empty one is kept.
    const u32 data = word(rt, frame.at(0x8u));
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
}

} // namespace

// When the object at a0+0x14 exists and the handle at +0x18 is empty, creates it with 0x08ABC958 from the float at +0x20
// and the byte at +0x24, and clears the byte at +0x2C.
void func_08A3A398(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0x14u);
    if (owner == 0u) return;
    const u32 handle = word(rt, self + 0x18u);
    give(ctx, handle);
    if (handle != 0u) return;
    const float field_20 = float_at(rt, self + 0x20u);
    const u32 created = call(rt, ctx, 0x08ABC958u, {owner, argument(ctx, 1), u8_at(rt, self + 0x24u)}, {field_20});
    put(rt, self + 0x18u, created);
    put8(rt, self + 0x2Cu, 0u);
}

// Like 0x08A3A398, but creates the handle with 0x08ABC9D0, which also receives the word at +0x1C; a1 and f12 pass through.
void func_08A3A3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0x14u);
    if (owner == 0u) return;
    const u32 handle = word(rt, self + 0x18u);
    give(ctx, handle);
    if (handle != 0u) return;
    const u32 field_1C = word(rt, self + 0x1Cu);
    const float field_20 = float_at(rt, self + 0x20u);
    const u32 created = call(rt, ctx, 0x08ABC9D0u, {owner, argument(ctx, 1), field_1C, u8_at(rt, self + 0x24u)},
                             {float_argument(ctx, 0), field_20});
    put(rt, self + 0x18u, created);
    put8(rt, self + 0x2Cu, 0u);
}

// Like 0x08A3A398, but creates the handle with 0x08ABCA10; a1 and f12 pass through.
void func_08A3A434(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 0x14u);
    if (owner == 0u) return;
    const u32 handle = word(rt, self + 0x18u);
    give(ctx, handle);
    if (handle != 0u) return;
    const float field_20 = float_at(rt, self + 0x20u);
    const u32 created = call(rt, ctx, 0x08ABCA10u, {owner, argument(ctx, 1), u8_at(rt, self + 0x24u)},
                             {float_argument(ctx, 0), field_20});
    put(rt, self + 0x18u, created);
    put8(rt, self + 0x2Cu, 0u);
}

// With a2 > 0, hands the object named a1 to 0x08A3A434 with a value: 3.0, or the second object's when a2 is 2 or more.
void func_08A3B8C4(Runtime &rt, AllegrexContext &ctx) {
    apply_scaled_value_585(rt, ctx, 0x08A3A434u);
}

// With a2 > 0, hands the object named a1 to 0x08A3A3E4 with a value: 3.0, or the second object's when a2 is 2 or more.
void func_08A3B9E8(Runtime &rt, AllegrexContext &ctx) {
    apply_scaled_value_585(rt, ctx, 0x08A3A3E4u);
}

// Looks up (a1, a2) with 0x08B0B36C and sets the object a0 from what it finds, or from the text at 0x08CF6ED8. Returns a0.
void func_08A3D720(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08B0B36Cu, {argument(ctx, 1), argument(ctx, 2), frame.at(0u), frame.at(4u)});
    if (found != 0u) {
        call(rt, ctx, 0x08A44D9Cu, {object, found, word(rt, frame.at(4u)), u8_at(rt, frame.at(0u))});
    } else {
        call(rt, ctx, 0x08A44960u, {object, 0x08CF6ED8u});
    }
    give(ctx, object);
}

// Initialises the object a0 with 0x08A76AB4 and the text at 0x08CF6ED8, then continues in 0x08A3D804 with the source a1.
void func_08A3D8B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A3D804u, {object, source});
}

// Destructor of a0: resets its vtable, passes the member at +0x14 to 0x08A3D718, releases it through the helper at +0x18
// and continues in the base destructor 0x08A780B0.
void func_08A3DB74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x14u);
        put(rt, self, 0x08CD13B0u);
        give(ctx, 0x08CD13B0u);
        call(rt, ctx, 0x08A3D718u, {member});
        const u32 helper = word(rt, self + 0x18u);
        if (helper != 0u) {
            call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Deleting destructor of a0: the steps of 0x08A3DB74, then 0x08A5BC54(a0, 0x1C, 4).
void func_08A3DBDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x14u);
        put(rt, self, 0x08CD13B0u);
        give(ctx, 0x08CD13B0u);
        call(rt, ctx, 0x08A3D718u, {member});
        const u32 helper = word(rt, self + 0x18u);
        if (helper != 0u) {
            call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Constructor of a0: the base 0x08A76ACC, the vtable, then 0x08B215B8 clears the member at +0x18.
void func_08A3EB50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu, {self});
        put(rt, self, 0x08CD1190u);
        give(ctx, 0x08CD1190u);
    }
    tail_call(ctx, 0x08B215B8u, {self + 0x18u, 0u, 0u, 0u, 0u});
}

// Constructor of a0 with the same code as 0x08A3EB50: base, vtable, member at +0x18 cleared.
void func_08A3EB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu, {self});
        put(rt, self, 0x08CD1190u);
        give(ctx, 0x08CD1190u);
    }
    tail_call(ctx, 0x08B215B8u, {self + 0x18u, 0u, 0u, 0u, 0u});
}

// Copies the 0xED-byte state of the object at a0+0x14 (its +8 virtual writes it) to a0+0x18; without an object,
// 0x08B215B8 clears the state.
void func_08A3EC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x1F0u);
    const u32 source = word(rt, self + 0x14u);
    const u32 destination = self + 0x18u;
    if (source == 0u) {
        call(rt, ctx, 0x08B215B8u, {destination, 0u, 0u, 0u, 0u});
        return;
    }
    const u32 result = frame.at(0xF0u);
    call_virtual(rt, ctx, source, 8u, {result, source});

    const u32 state = frame.at(0u);
    for (u32 offset = 0u; offset < 0xECu; offset += 4u) put(rt, state + offset, word(rt, result + offset));
    put8(rt, state + 0xECu, u8_at(rt, result + 0xECu));

    if ((destination & 3u) != 0u) {
        for (u32 offset = 0u; offset < 0xE8u; offset += 2u) put16(rt, destination + offset, u16_at(rt, state + offset));
        const u32 last_word = word(rt, state + 0xE8u);
        const u32 last_byte = u8_at(rt, state + 0xECu);
        put_unaligned(rt, destination + 0xE8u, last_word);
        put8(rt, destination + 0xECu, last_byte);
        give(ctx, last_word);
    } else {
        for (u32 offset = 0u; offset < 0xECu; offset += 4u) put(rt, destination + offset, word(rt, state + offset));
        const u32 last_byte = u8_at(rt, state + 0xECu);
        put8(rt, destination + 0xECu, last_byte);
        give(ctx, last_byte);
    }
}

} // namespace st_08A3A398
} // namespace gt::game

GT_DECOMP(0x08A3A398u, gt::game::st_08A3A398::func_08A3A398, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A3E4u, gt::game::st_08A3A398::func_08A3A3E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A434u, gt::game::st_08A3A398::func_08A3A434, gt::ReturnKind::Word);
GT_DECOMP(0x08A3B8C4u, gt::game::st_08A3A398::func_08A3B8C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3B9E8u, gt::game::st_08A3A398::func_08A3B9E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D720u, gt::game::st_08A3A398::func_08A3D720, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D8B0u, gt::game::st_08A3A398::func_08A3D8B0, gt::ReturnKind::Void);
GT_DECOMP(0x08A3DB74u, gt::game::st_08A3A398::func_08A3DB74, gt::ReturnKind::Word);
GT_DECOMP(0x08A3DBDCu, gt::game::st_08A3A398::func_08A3DBDC, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EB50u, gt::game::st_08A3A398::func_08A3EB50, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EB94u, gt::game::st_08A3A398::func_08A3EB94, gt::ReturnKind::Word);
GT_DECOMP(0x08A3EC10u, gt::game::st_08A3A398::func_08A3EC10, gt::ReturnKind::Word);
