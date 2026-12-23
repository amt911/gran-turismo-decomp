// Structured rewrites of functions from 0899A540 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899A540 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `data` (count at data-4); the shared empty string is left alone.
static void release_string_063(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Constructor of the class with vtable 0x08CBCAB0: (self, -, object kept at +0x20, params, source of the member at +0x28).
static void construct_063(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 2);
    const u32 params = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x089B9EA4u, {self, argument(ctx, 1), object, params});
        put(rt, self, 0x08CBCAB0u);
        put(rt, self + 0x20u, object);
        give(ctx, 0x08CBCAB0u);
        if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
        call(rt, ctx, 0x08A76AA0u, {self + 0x24u});
        call(rt, ctx, 0x08A983E8u, {self + 0x28u, source});
    }
    tail_call(ctx, 0x0899C2CCu, {self, params});
}

// Reads a number from the temporary that 0x0899DD60 builds (or from the virtual +0x54 of *objects when count > 0) and
// hands it to `setter`.
static void apply_number_063(Runtime &rt, AllegrexContext &ctx, u32 setter) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x0899DD60u, {frame.at(0u)});
    u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    float value = call_float(rt, ctx, 0x0899D164u, {holder});
    if (count > 0) {
        const u32 object = word(rt, objects);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA485Cu});
        const u32 method = word(rt, word(rt, object) + 0x54u);
        give(ctx, method);
        value = call_float(rt, ctx, method, {object});
    }
    holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    call(rt, ctx, setter, {holder}, {value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Property accessor (out, -, mode, objects): mode 0 boxes the float `getter` returns into *out, mode 1 passes the float
// of the virtual +0x54 of *objects to `setter`.
static void float_property_063(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 setter) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        call(rt, ctx, 0x0899DD60u, {frame.at(4u)});
        const u32 holder = word(rt, frame.at(4u));
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
        const float value = call_float(rt, ctx, getter, {holder});
        call(rt, ctx, guest::new_float_object, {frame.at(0u)}, {value});
        const u32 boxed = word(rt, frame.at(0u));
        if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, boxed});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x0899DD60u, {frame.at(4u)});
    const u32 holder = word(rt, frame.at(4u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    const u32 object = word(rt, objects);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA485Cu});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    const float value = call_float(rt, ctx, method, {object});
    call(rt, ctx, setter, {holder}, {value});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

} // namespace

// Registration step of the object `self`: runs its virtual +0x108 on a temporary string, stores a new weakly held object
// at +0x38 and registers three tables.
void func_0899A540(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA4598u, frame.at(1u)});
    call(rt, ctx, method, {self, frame.at(4u)});
    const u32 name = word(rt, frame.at(4u));
    give(ctx, 0x08D74FD0u);
    release_string_063(rt, ctx, name, frame.at(0u));
    const u32 made = call(rt, ctx, 0x089FB8D4u);
    if (made != 0u) call(rt, ctx, guest::object_retain_weak, {made});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, made);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0899A3B0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CA45D0u, 0x08999FC0u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA45E0u, 0x08999B74u, 0x08999B74u});
}

// Has the virtual +8 of `item` fill a descriptor on the stack and stores the halfword it receives at self+0x126.
void func_0899B7F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, item);
    put(rt, frame.at(0xCu), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD978u);
    call_pointer(rt, ctx, word(rt, table + 8u), {item, frame.at(8u), table});
    const u32 name = word(rt, frame.at(0xCu));
    put(rt, frame.at(8u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    release_string_063(rt, ctx, name, frame.at(0u));
    const u32 result = static_cast<u32>(s16_at(rt, frame.at(4u)));
    put16(rt, self + 0x126u, result);
    give(ctx, result);
}

// (self, source): if the virtual +0x114 returns an object, builds a temporary from `source`, applies it to that object
// with the member at self+0x24, and destroys the temporary.
void func_0899C2CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 target = call_virtual(rt, ctx, self, 0x114u, {self, source});
    if (target != 0u) {
        call(rt, ctx, 0x08A69654u, {frame.at(0u), source});
        call(rt, ctx, 0x08A7BFD0u, {target, self + 0x24u, frame.at(0u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    }
}

// Registration step of the object `self`, like 0x0899A540: new weakly held object at +0x38 and two tables.
void func_0899C558(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA482Cu, frame.at(1u)});
    call(rt, ctx, method, {self, frame.at(4u)});
    const u32 name = word(rt, frame.at(4u));
    give(ctx, 0x08D74FD0u);
    release_string_063(rt, ctx, name, frame.at(0u));
    const u32 made = call(rt, ctx, 0x089B9E60u);
    if (made != 0u) call(rt, ctx, guest::object_retain_weak, {made});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, made);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0899CD50u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x0899CE20u});
}

// Constructor (self, a1, object, params, source), identical to 0x0899C6E0; ends in 0x0899C2CC(self, params).
void func_0899C65C(Runtime &rt, AllegrexContext &ctx) {
    construct_063(rt, ctx);
}

// Constructor (self, a1, object, params, source); ends in 0x0899C2CC(self, params).
void func_0899C6E0(Runtime &rt, AllegrexContext &ctx) {
    construct_063(rt, ctx);
}

// Script method (-, -, argc, argv), needs 3 arguments: sets a unit's value (+0x1C), its weakly held object (+0x20) and the
// setting built from argv[2]; a fourth argument is applied through 0x0899C2B0.
void func_0899CE20(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    if (count < 3) {
        give(ctx, 1u);
        return;
    }
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x0899C4B4u, {frame.at(0xCu)});
    call(rt, ctx, 0x089AB370u, {frame.at(0x10u), values});
    u32 unit = word(rt, frame.at(0xCu));
    u32 number = word(rt, frame.at(0x10u));
    if (unit == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CA482Cu});
        number = word(rt, frame.at(0x10u));
    }
    put(rt, unit + 0x1Cu, number);
    call(rt, ctx, 0x089BB3A8u, {frame.at(0x14u), values + 4u});
    unit = word(rt, frame.at(0xCu));
    u32 held = word(rt, frame.at(0x14u));
    if (unit == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CA482Cu});
        held = word(rt, frame.at(0x14u));
    }
    give(ctx, held);
    if (held != 0u) call(rt, ctx, guest::object_retain_weak, {held});
    const u32 old = word(rt, unit + 0x20u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, unit + 0x20u, held);

    const u32 target = word(rt, frame.at(0xCu));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA482Cu});
    const u32 source = word(rt, values + 8u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA47D4u});
    call_virtual(rt, ctx, source, 0xCu, {frame.at(8u), source});
    call(rt, ctx, 0x0899C2CCu, {target, frame.at(8u)});
    const u32 name = word(rt, frame.at(8u));
    give(ctx, count < 4 ? 1u : 0u);
    release_string_063(rt, ctx, name, frame.at(0u));
    give(ctx, count < 4 ? 1u : 0u);

    const u32 last = word(rt, frame.at(0xCu));
    if (count >= 4) {
        if (last == 0u) call(rt, ctx, guest::null_object_check, {0x08CA482Cu});
        call(rt, ctx, 0x08A98674u, {frame.at(4u), values + 0xCu});
        call(rt, ctx, 0x0899C2B0u, {last, frame.at(4u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0x14u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
}

// (-, -, count, objects): gets a number (argument when count > 0, current one otherwise) and sets it with 0x0899D214.
void func_0899DDA0(Runtime &rt, AllegrexContext &ctx) {
    apply_number_063(rt, ctx, 0x0899D214u);
}

// (-, -, count, objects): as 0x0899DDA0, with the setter 0x0899D174.
void func_0899DE64(Runtime &rt, AllegrexContext &ctx) {
    apply_number_063(rt, ctx, 0x0899D174u);
}

// Property accessor (out, -, mode, objects): mode 0 boxes the integer of 0x0899D044 into *out, mode 1 passes the truth of
// the virtual +0x3C of *objects to 0x0899D050.
void func_0899E6A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        call(rt, ctx, 0x0899DD60u, {frame.at(4u)});
        const u32 holder = word(rt, frame.at(4u));
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
        const u32 number = call(rt, ctx, 0x0899D044u, {holder});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), number});
        const u32 boxed = word(rt, frame.at(0u));
        if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, boxed});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x0899DD60u, {frame.at(4u)});
    const u32 holder = word(rt, frame.at(4u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    const u32 object = word(rt, objects);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA485Cu});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x0899D050u, {holder, answer != 0u ? 1u : 0u});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Float property accessor (out, -, mode, objects) with getter 0x0899D064 and setter 0x0899D06C.
void func_0899E7A8(Runtime &rt, AllegrexContext &ctx) {
    float_property_063(rt, ctx, 0x0899D064u, 0x0899D06Cu);
}

// Float property accessor (out, -, mode, objects) with getter 0x0899D0C8 and setter 0x0899D0D0.
void func_0899E8A8(Runtime &rt, AllegrexContext &ctx) {
    float_property_063(rt, ctx, 0x0899D0C8u, 0x0899D0D0u);
}

} // namespace st_0899A540
} // namespace gt::game

GT_DECOMP(0x0899A540u, gt::game::st_0899A540::func_0899A540, gt::ReturnKind::Word);
GT_DECOMP(0x0899B7F8u, gt::game::st_0899A540::func_0899B7F8, gt::ReturnKind::Word);
GT_DECOMP(0x0899C2CCu, gt::game::st_0899A540::func_0899C2CC, gt::ReturnKind::Word);
GT_DECOMP(0x0899C558u, gt::game::st_0899A540::func_0899C558, gt::ReturnKind::Word);
GT_DECOMP(0x0899C65Cu, gt::game::st_0899A540::func_0899C65C, gt::ReturnKind::Word);
GT_DECOMP(0x0899C6E0u, gt::game::st_0899A540::func_0899C6E0, gt::ReturnKind::Word);
GT_DECOMP(0x0899CE20u, gt::game::st_0899A540::func_0899CE20, gt::ReturnKind::Word);
GT_DECOMP(0x0899DDA0u, gt::game::st_0899A540::func_0899DDA0, gt::ReturnKind::Word);
GT_DECOMP(0x0899DE64u, gt::game::st_0899A540::func_0899DE64, gt::ReturnKind::Word);
GT_DECOMP(0x0899E6A8u, gt::game::st_0899A540::func_0899E6A8, gt::ReturnKind::Word);
GT_DECOMP(0x0899E7A8u, gt::game::st_0899A540::func_0899E7A8, gt::ReturnKind::Word);
GT_DECOMP(0x0899E8A8u, gt::game::st_0899A540::func_0899E8A8, gt::ReturnKind::Word);
