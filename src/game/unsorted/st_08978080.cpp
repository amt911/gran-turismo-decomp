// Structured rewrites of functions from 08978080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08978080 {

using namespace gt::game::structured;

namespace {

// Takes the scoped object that `make_scope` builds, copies its pair of floats at +0x130 / +0x134 to +0x1AC / +0x1B0 (as raw words)
// and destroys the scope. `class_name` is what the null check is given.
static void copy_scoped_float_pair_564(Runtime &rt, AllegrexContext &ctx, u32 make_scope, u32 class_name) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, make_scope, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    const u32 member = object + 0xF0u;
    const u32 first = word(rt, member + 0x40u);
    const u32 second = word(rt, member + 0x44u);
    put(rt, member + 0xBCu, first);
    put(rt, member + 0xC0u, second);
    give(ctx, member);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace

// Tail-calls 0x089C4558 with 1 when `count` (a1) is not positive, else with 60 times the float that virtual +0x54 of the
// object in `slot` (a2) answers, truncated (minutes to seconds or the like).
void func_08978080(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    u32 amount = 1u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (count > 0) {
            const u32 object = word(rt, slot);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
            const u32 method = word(rt, word(rt, object) + 0x54u);
            give(ctx, method);
            amount = static_cast<u32>(gt::trunc_word(call_float(rt, ctx, method, {object}) * 60.0f));
        }
    }
    tail_call(ctx, 0x089C4558u, {amount});
}

// Initialiser of the object in a0: empties its list at +0x18 under the lock at +0x20, sets the default fields, calls
// virtual +0x194 of the object 0x08977260 answers and two more set-up functions. Returns 1.
void func_08979B08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 lock = self + 0x20u;
    const u32 list = self + 0x18u;
    call(rt, ctx, guest::heap_lock, {lock});
    call(rt, ctx, 0x08BEDD64u, {list});
    put(rt, list + 4u, list);
    put(rt, self + 0x18u, list);
    call(rt, ctx, guest::heap_unlock, {lock});

    const u32 field_74 = word(rt, self + 0x74u);
    const u32 field_78 = word(rt, self + 0x78u);
    put(rt, self + 0x80u, field_78);
    put(rt, self + 0x7Cu, field_74);
    put(rt, self + 0x90u, 0x01000000u);
    put8(rt, self + 0x88u, 0u);
    put(rt, self + 0x8Cu, 0u);
    for (u32 i = 0u; i < 22u; ++i) {
        put(rt, self + 0x94u + i * 4u, 0u);
        put(rt, self + 0xECu + i * 4u, 0u);
    }
    put(rt, self + 0x168u, 10u);
    put16(rt, self + 0x174u, 20u);
    put(rt, self + 0x16Cu, 300u);
    put8(rt, self + 0x155u, 0xFFu);
    put_float(rt, self + 0x170u, 1.0f);
    put8(rt, self + 0x149u, 0xFFu);
    put8(rt, self + 0x154u, 0xFFu);
    put16(rt, self + 0x176u, 6u);
    put(rt, self + 0x17Cu, 0x00FFFFFFu);
    put(rt, self + 0x144u, 0u);
    put8(rt, self + 0x148u, 0u);
    put8(rt, self + 0x14Au, 0u);
    put8(rt, self + 0x14Bu, 0u);
    put(rt, self + 0x14Cu, 0u);
    put(rt, self + 0x150u, 0u);
    put16(rt, self + 0x156u, 0u);
    put8(rt, self + 0x158u, 0u);
    put8(rt, self + 0x159u, 0u);
    put8(rt, self + 0x15Au, 0u);
    put8(rt, self + 0x15Bu, 0u);
    put(rt, self + 0x15Cu, 0u);
    put8(rt, self + 0x160u, 0u);
    put(rt, self + 0x164u, 0u);
    put(rt, self + 0x178u, 0u);

    const u32 object = call(rt, ctx, 0x08977260u, {self, 0xFFFFFFFFu});
    call_virtual(rt, ctx, object, 0x194u, {object});
    call(rt, ctx, 0x0897851Cu, {self});
    call(rt, ctx, 0x0897999Cu, {self});
    put8(rt, self + 0x198u, 1u);
    put(rt, self + 0x1ACu, 0u);
    give(ctx, 1u);
}

// Direction input (a3 = x, t0 = y) on the record at a1 + a0, for the object in a2: picks one of 4 or 8 sectors, and once the
// counter at +0x148 reaches 10 creates an object for that sector and hands it to 0x0897783C(a0, holder). Returns 1 then, else 0.
void func_0897C460(Runtime &rt, AllegrexContext &ctx) {
    const u32 origin = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 asked = argument(ctx, 2);
    const s32 input_x = signed_of(argument(ctx, 3));
    const s32 input_y = signed_of(argument(ctx, 4));
    GuestFrame frame(ctx, 0x50u);
    const u32 record_object = call(rt, ctx, 0x089AAC8Cu, {asked});
    if (record_object == 0u) {
        give(ctx, 0u);
        return;
    }
    const float x = static_cast<float>(input_x);
    const float y = static_cast<float>(input_y);
    const float length = std::sqrt(x * x + y * y);
    if (!(0.0f < length)) {
        give(ctx, 0u);
        return;
    }
    const bool eight_way = (word(rt, record_object + 0x138u) & 0x20u) != 0u;
    const float unit_x = x / length;
    const float unit_y = y / length;
    const s32 sectors = eight_way ? 8 : 4;
    const s32 step = eight_way ? 1 : 2;
    const float step_value = static_cast<float>(step);
    const float angle = call_float(rt, ctx, 0x08B66FBCu, {}, {unit_y, unit_x});
    const float degrees = angle * 180.0f / 3.14159274101257324f;
    const s32 sector = gt::trunc_word((degrees + 180.0f + step_value * 22.5f) / (step_value * 45.0f));
    u32 direction = 0u;
    if (sector != sectors) direction = static_cast<u32>(sector) * static_cast<u32>(step);

    const u32 record = offset + origin;
    if (s8_at(rt, record + 0x149u) != signed_of(direction)) put8(rt, record + 0x148u, 5u);
    const u32 advance = static_cast<u32>(gt::trunc_word(length / 10.0f));
    const s32 counter = static_cast<s8>(advance + u8_at(rt, record + 0x148u) + 1u);
    put8(rt, record + 0x148u, static_cast<u32>(counter));
    if (counter < 10) {
        put8(rt, record + 0x149u, direction);
        give(ctx, 0u);
        return;
    }

    call(rt, ctx, 0x089AA95Cu, {asked, frame.at(8u), frame.at(0xCu)});
    const float first = float_at(rt, frame.at(8u));
    const float second = float_at(rt, frame.at(0xCu));
    const u32 entry = word(rt, 0x08CDE768u + direction * 4u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x40u, 4u});
    call(rt, ctx, 0x089D6378u, {block, asked, record_object, entry, offset, 0u}, {first, second});
    put(rt, block, 0x08CC9758u);
    put8(rt, block + 0x3Cu, 0u);
    put(rt, frame.at(0u), block);
    give(ctx, 0x08CC9758u);
    call(rt, ctx, 0x089D5E8Cu, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x0897783Cu, {origin, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    put8(rt, record + 0x148u, 0u);
    put8(rt, record + 0x149u, direction);
    give(ctx, 1u);
}

// Constructor: base constructor on a0, its own vtable, and a copy of the 3x3 block of words in a1 to +0x14.
void func_0897D930(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CB8E48u);
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 3u; ++row) {
            const u32 offset = row * 0xCu + column * 4u;
            put(rt, self + 0x14u + offset, word(rt, source + offset));
        }
    }
    give(ctx, 0x08CB8E48u);
}

// Copies the object's pair of floats +0x130 / +0x134 to +0x1AC / +0x1B0, through the scope 0x0897E844 builds.
void func_0897E884(Runtime &rt, AllegrexContext &ctx) {
    copy_scoped_float_pair_564(rt, ctx, 0x0897E844u, 0x08CA3400u);
}

// Under the lock 0x08CF4100, assigns to a0 the string made from the owner a1 and releases the temporary string. Returns a0.
void func_0897F134(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08CF4100u});
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), word(rt, owner + 0x1E4u) + 8u});
    call(rt, ctx, 0x08B85EB8u, {self, word(rt, frame.at(4u)), frame.at(1u)});
    const u32 data = word(rt, frame.at(4u));
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const s32 previous = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (previous <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
    call(rt, ctx, guest::heap_unlock, {0x08CF4100u});
    give(ctx, self);
}

// Constructor of a0: base constructor 0x089ECAE0, its vtable, an empty string at +0x30 and zero at +0x34.
void func_08985EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089ECAE0u, {self});
    put(rt, self, 0x08CCE1A8u);
    put(rt, self + 0x30u, 0x08D74FDCu);
    put(rt, self + 0x34u, 0u);
    give(ctx, 0x08CCE1A8u);
}

// Destructor of a0: releases the string at +0x30 unless it is the shared empty one, then 0x089ECC78 and 0x08B64654.
void func_08986058(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, self + 0x30u);
    const u32 representation = data - 0xCu;
    put(rt, self, 0x08CCE1A8u);
    if (representation != 0x08D74FD0u) {
        const s32 previous = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (previous <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    } else {
        give(ctx, 0x08D74FD0u);
    }
    call(rt, ctx, 0x089ECC78u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

// Scales the pair of floats at +0x130 / +0x134 of the object in a0 by (f12, f13) after calling 0x0896ABF4, keeps a copy at
// +0x1AC / +0x1B0 and sets the byte +0x1B4. Returns 1.
void func_08989060(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0xF0u;
    const float scale_x = float_argument(ctx, 0);
    const float scale_y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896ABF4u);
    const float height = float_at(rt, member + 0x44u);
    const float width = float_at(rt, member + 0x40u);
    put8(rt, member + 0xC4u, 1u);
    const float scaled_y = psp_mul(scale_y, height);
    const float scaled_x = psp_mul(scale_x, width);
    put_float(rt, member + 0xC0u, scaled_y);
    put_float(rt, member + 0xBCu, scaled_x);
    put_float(rt, member + 0x40u, scaled_x);
    put_float(rt, member + 0x44u, scaled_y);
    give(ctx, 1u);
}

// Hands the member +0x1E0 of a0 (null-checked) to 0x089CC068.
void func_089893A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        member = word(rt, self + 0x1E0u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39B4u});
    }
    tail_call(ctx, 0x089CC068u, {member});
}

// Copies the object's pair of floats +0x130 / +0x134 to +0x1AC / +0x1B0, through the scope 0x089896CC builds.
void func_0898970C(Runtime &rt, AllegrexContext &ctx) {
    copy_scoped_float_pair_564(rt, ctx, 0x089896CCu, 0x08CA39F0u);
}

// Assigns a1 to the member at a0 + 0x100: 0x089641C4 and then the word at +0x10, unless a1 is that member itself.
void func_089899A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x100u;
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (source != member) {
        call(rt, ctx, 0x089641C4u, {member, source});
        put(rt, member + 0x10u, word(rt, source + 0x10u));
    }
}

} // namespace st_08978080
} // namespace gt::game

GT_DECOMP(0x08978080u, gt::game::st_08978080::func_08978080, gt::ReturnKind::Word);
GT_DECOMP(0x08979B08u, gt::game::st_08978080::func_08979B08, gt::ReturnKind::Word);
GT_DECOMP(0x0897C460u, gt::game::st_08978080::func_0897C460, gt::ReturnKind::Word);
GT_DECOMP(0x0897D930u, gt::game::st_08978080::func_0897D930, gt::ReturnKind::Word);
GT_DECOMP(0x0897E884u, gt::game::st_08978080::func_0897E884, gt::ReturnKind::Word);
GT_DECOMP(0x0897F134u, gt::game::st_08978080::func_0897F134, gt::ReturnKind::Word);
GT_DECOMP(0x08985EE8u, gt::game::st_08978080::func_08985EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08986058u, gt::game::st_08978080::func_08986058, gt::ReturnKind::Word);
GT_DECOMP(0x08989060u, gt::game::st_08978080::func_08989060, gt::ReturnKind::Word);
GT_DECOMP(0x089893A4u, gt::game::st_08978080::func_089893A4, gt::ReturnKind::Word);
GT_DECOMP(0x0898970Cu, gt::game::st_08978080::func_0898970C, gt::ReturnKind::Word);
GT_DECOMP(0x089899A8u, gt::game::st_08978080::func_089899A8, gt::ReturnKind::Word);
