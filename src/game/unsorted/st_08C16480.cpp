// Structured rewrites of functions from 08C16480 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C16480 {

using namespace gt::game::structured;

namespace {

// Assigns one 0x2C-byte heap element (two words, two 16-byte groups, one last word) and returns that last word.
static u32 copy_element_666(Runtime &rt, u32 destination, u32 source) {
    const u32 first_word = word(rt, source);
    const u32 second_word = word(rt, source + 4u);
    put(rt, destination, first_word);
    put(rt, destination + 4u, second_word);
    for (const u32 group : {8u, 0x18u}) {
        if (destination == source) break;
        const u32 x = word(rt, source + group), y = word(rt, source + group + 4u);
        const u32 z = word(rt, source + group + 8u), w = word(rt, source + group + 0xCu);
        put(rt, destination + group, x);
        put(rt, destination + group + 4u, y);
        put(rt, destination + group + 8u, z);
        put(rt, destination + group + 0xCu, w);
    }
    const u32 last_word = word(rt, source + 0x28u);
    put(rt, destination + 0x28u, last_word);
    return last_word;
}

} // namespace

// Heap push of 0x2C-byte elements: moves parents down from `hole` (no higher than `top`) while the comparator object says so,
// then stores *value there. Arguments: first, hole, top, value, comparator.
void func_08C16480(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    s32 hole = signed_of(argument(ctx, 1));
    const s32 top = signed_of(argument(ctx, 2));
    const u32 value = argument(ctx, 3);
    const u32 comparator = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    s32 parent = (hole - 1) / 2;
    while (top < hole) {
        const u32 parent_element = first + static_cast<u32>(parent) * 44u;
        if (call(rt, ctx, 0x08A15D54u, {comparator, parent_element, value}) == 0u) break;
        copy_element_666(rt, first + static_cast<u32>(hole) * 44u, parent_element);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    give(ctx, copy_element_666(rt, first + static_cast<u32>(hole) * 44u, value));
}

// Heap repair: walks the hole down to a leaf through the children the comparator picks, then pushes a stack copy of *value
// back up with a copy of the comparator. Arguments: first, hole, length, value, comparator.
void func_08C174D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 top = argument(ctx, 1);
    const s32 length = signed_of(argument(ctx, 2));
    const u32 value = argument(ctx, 3);
    const u32 comparator = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    u32 hole = top;
    u32 child = top * 2u + 2u;
    while (signed_of(child) < length) {
        const u32 left = child - 1u;
        const u32 chosen =
            call(rt, ctx, 0x08A15D54u, {comparator, first + child * 44u, first + left * 44u}) != 0u ? left : child;
        copy_element_666(rt, first + hole * 44u, first + chosen * 44u);
        hole = chosen;
        child = chosen * 2u + 2u;
    }
    if (child == static_cast<u32>(length)) {
        copy_element_666(rt, first + hole * 44u, first + (child - 1u) * 44u);
        hole = child - 1u;
    }

    const u32 value_copy = frame.at(4u);
    for (u32 offset = 0u; offset <= 0x28u; offset += 4u) put(rt, value_copy + offset, word(rt, value + offset));
    const u32 comparator_copy = frame.at(0x30u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, comparator_copy + offset, word(rt, comparator + offset));
    const u32 comparator_word = word(rt, comparator);
    const u32 flag_10 = u8_at(rt, comparator + 0x10u);
    const u32 flag_11 = u8_at(rt, comparator + 0x11u);
    put8(rt, comparator_copy + 0x10u, flag_10);
    put8(rt, comparator_copy + 0x11u, flag_11);
    for (u32 offset = 0x14u; offset <= 0x38u; offset += 4u) put(rt, comparator_copy + offset, word(rt, comparator + offset));

    // The comparator's vector of 16-byte entries (at +0x3C) is copied into new storage.
    const u32 vector_copy = comparator_copy + 0x3Cu;
    const u32 bytes = (word(rt, comparator + 0x40u) - word(rt, comparator + 0x3Cu)) & ~15u;
    put(rt, vector_copy, 0u);
    put(rt, vector_copy + 4u, 0u);
    put(rt, vector_copy + 8u, 0u);
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u, comparator_word, flag_10, flag_11});
    const u32 source_end = word(rt, comparator + 0x40u);
    const u32 source_begin = word(rt, comparator + 0x3Cu);
    put(rt, vector_copy + 8u, storage + bytes);
    put(rt, vector_copy, storage);
    put(rt, vector_copy + 4u, storage);
    const u32 end = call(rt, ctx, 0x08C15F9Cu, {source_begin, source_end, storage, frame.at(1u)});
    const u32 field_48 = word(rt, comparator + 0x48u);
    put(rt, vector_copy + 4u, end);
    put(rt, comparator_copy + 0x48u, field_48);

    call(rt, ctx, 0x08C16480u, {first, hole, top, value_copy, comparator_copy});
    call(rt, ctx, 0x08BF5B28u, {word(rt, vector_copy), word(rt, vector_copy + 4u), frame.at(0u)});
    const u32 block = word(rt, vector_copy);
    const s32 count = signed_of(word(rt, vector_copy + 8u) - block) >> 4;
    give(ctx, static_cast<u32>(count));
    if (block != 0u) call(rt, ctx, 0x08A5BC54u, {block, static_cast<u32>(count) * 16u, 4u});
}

// When count > 0, calls the member function pointer at *holder on the object 0x08A23C8C answers for a1, passing the float
// that 0x08A87824 derives from the object looked up with a3. Arguments: -, a1, count, key, holder.
void func_08C194B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 key = argument(ctx, 3);
    const u32 holder = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(4u);
    const u32 function = word(rt, holder);
    const u32 adjustment = word(rt, holder + 4u);
    if (count <= 0) return;
    call(rt, ctx, 0x08A23C8Cu, {outer, source});
    const u32 base = word(rt, outer);
    give(ctx, base);
    const u32 self = base + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 target = function;
    if ((adjustment & 1u) != 0u) {
        const u32 entry = word(rt, self) + function;
        give(ctx, entry);
        target = word(rt, entry);
    }
    call(rt, ctx, 0x08A87CD8u, {frame.at(0u), key});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAACD0u});
    const float amount = call_float(rt, ctx, 0x08A87824u, {object});
    call(rt, ctx, target, {self}, {amount});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {outer});
}

// Calls the member function pointer at t0 on the object 0x08A23C8C answers (it fills a string) and assigns the result to
// the holder at `destination`.
void func_08C19A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 member = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 owner = frame.at(4u);
    const u32 built = frame.at(8u);
    const u32 copy = frame.at(0x0Cu);
    const u32 adjustment = word(rt, member + 4u);
    const u32 function = word(rt, member);
    call(rt, ctx, 0x08A23C8Cu, {owner});
    const u32 self = word(rt, owner) + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 target = function;
    if ((adjustment & 1u) != 0u) {
        const u32 entry = word(rt, self) + function;
        give(ctx, entry);
        target = word(rt, entry);
    }
    call(rt, ctx, target, {built, self});
    call(rt, ctx, 0x08A6D2D4u, {copy, built});
    if (destination != copy) call(rt, ctx, guest::holder_reset, {destination, word(rt, copy)});
    call(rt, ctx, guest::holder_destroy, {copy});

    const u32 text = word(rt, built);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the shared empty string, which is never released
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    call(rt, ctx, guest::holder_destroy, {owner});
}

// Forwards to virtual +0xC of the object at +0x14, with the low byte of a1; nothing without an object.
void func_08C1A114(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    give(ctx, object);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {object, flag});
}

// Forwards to virtual +8 of the object at +0x14 for its float; 0.0 without an object.
void func_08C1A13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    give(ctx, object);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 8u), {object});
}

// Forwards to virtual +8 of the object at +0x14; 0 without an object.
void func_08C1A18C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    give(ctx, 0u);
    if (object == 0u) return;
    const u32 method = word(rt, word(rt, object) + 8u);
    give(ctx, method);
    tail_call(ctx, method, {object});
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1D40, +0x14 cleared, then 0x08B1E1C0 on the object.
void func_08C1A1E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E2D4u, {self});
        give(ctx, 0x08CD1D40u);
        put(rt, self, 0x08CD1D40u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, 0x08B1E1C0u, {self});
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1DA0, +0x14 cleared, then 0x08B1E1C0 on the object.
void func_08C1A254(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E2D4u, {self});
        give(ctx, 0x08CD1DA0u);
        put(rt, self, 0x08CD1DA0u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, 0x08B1E1C0u, {self});
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1DB8, +0x14 cleared, then 0x08B1E1C0 on the object.
void func_08C1A28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E2D4u, {self});
        give(ctx, 0x08CD1DB8u);
        put(rt, self, 0x08CD1DB8u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, 0x08B1E1C0u, {self});
}

// Constructor: base 0x08B1E334 (object, a1, low byte of a2), vtable 0x08CD1D40, +0x14 cleared, then 0x08B1E1C0.
void func_08C1A47C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E334u, {self, argument(ctx, 1), argument(ctx, 2) & 0xFFu});
        give(ctx, 0x08CD1D40u);
        put(rt, self, 0x08CD1D40u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, 0x08B1E1C0u, {self});
}

// Constructor: base 0x08B1E334 (object, a1, low byte of a2), vtable 0x08CD0E18, +0x14 cleared, then 0x08B1E1C0.
void func_08C1A4FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E334u, {self, argument(ctx, 1), argument(ctx, 2) & 0xFFu});
        give(ctx, 0x08CD0E18u);
        put(rt, self, 0x08CD0E18u);
        put(rt, self + 0x14u, 0u);
    }
    tail_call(ctx, 0x08B1E1C0u, {self});
}

} // namespace st_08C16480
} // namespace gt::game

GT_DECOMP(0x08C16480u, gt::game::st_08C16480::func_08C16480, gt::ReturnKind::Word);
GT_DECOMP(0x08C174D4u, gt::game::st_08C16480::func_08C174D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C194B8u, gt::game::st_08C16480::func_08C194B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C19A58u, gt::game::st_08C16480::func_08C19A58, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A114u, gt::game::st_08C16480::func_08C1A114, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A13Cu, gt::game::st_08C16480::func_08C1A13C, gt::ReturnKind::Float);
GT_DECOMP(0x08C1A18Cu, gt::game::st_08C16480::func_08C1A18C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A1E4u, gt::game::st_08C16480::func_08C1A1E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A254u, gt::game::st_08C16480::func_08C1A254, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A28Cu, gt::game::st_08C16480::func_08C1A28C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A47Cu, gt::game::st_08C16480::func_08C1A47C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A4FCu, gt::game::st_08C16480::func_08C1A4FC, gt::ReturnKind::Word);
