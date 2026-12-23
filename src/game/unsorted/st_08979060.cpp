// Structured rewrites of functions from 08979060 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08979060 {

using namespace gt::game::structured;

namespace {

// The object in `*entry` (a null one is reported) is asked for its value through virtual +0x3C.
static u32 entry_value_342(Runtime &rt, AllegrexContext &ctx, u32 entry) {
    const u32 object = word(rt, entry);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F84u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Two-argument native: passes the two entries' values to `combine` and stores its float answer as a new object in *out.
static void combine_entries_342(Runtime &rt, AllegrexContext &ctx, u32 combine) {
    const u32 out = argument(ctx, 0), count = argument(ctx, 2), entries = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 2u);
    if (count != 2u) return;
    const u32 holder = frame.at(4u), created = frame.at(0u);
    call(rt, ctx, 0x08978000u, {holder});
    const u32 self = word(rt, holder);
    if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    const u32 first = entry_value_342(rt, ctx, entries);
    const u32 second = entry_value_342(rt, ctx, entries + 4u);
    const float result = call_float(rt, ctx, combine, {self, first, second});
    call(rt, ctx, guest::new_float_object, {created}, {result});
    if (out != created) call(rt, ctx, guest::holder_reset, {out, word(rt, created)});
    call(rt, ctx, guest::holder_destroy, {created});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Releases the string whose data pointer is in `*text` (the shared empty string is left alone); `scratch` is a stack byte
// slot for the deallocation.
static void release_text_342(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Property accessor for the signed halfword at +0x176: with no arguments (a2 == 0) returns it as a new integer in *a0,
// with one (a2 == 1) sets it from the object in *a3.
void func_08979060(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), count = argument(ctx, 2), entries = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(4u);
    if (count == 0u) {
        const u32 created = frame.at(0u);
        call(rt, ctx, 0x08978000u, {holder});
        const u32 self = word(rt, holder);
        if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
        call(rt, ctx, guest::new_integer_object, {created, static_cast<u32>(s16_at(rt, self + 0x176u))});
        if (out != created) call(rt, ctx, guest::holder_reset, {out, word(rt, created)});
        call(rt, ctx, guest::holder_destroy, {created});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (count != 1u) return;
    call(rt, ctx, 0x08978000u, {holder});
    const u32 self = word(rt, holder);
    if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    const u32 value = entry_value_342(rt, ctx, entries);
    put16(rt, self + 0x176u, value);
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Native of two arguments (a0 = result holder, a2 = argument count, a3 = arguments): the float from 0x089771F4.
void func_0897930C(Runtime &rt, AllegrexContext &ctx) {
    combine_entries_342(rt, ctx, 0x089771F4u);
}

// Native of two arguments (a0 = result holder, a2 = argument count, a3 = arguments): the float from 0x08977290.
void func_08979410(Runtime &rt, AllegrexContext &ctx) {
    combine_entries_342(rt, ctx, 0x08977290u);
}

// With at least one argument (a2 > 0), passes the value of the first one (a3) to 0x089798C0 on the current object.
void func_08979910(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 entries = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08978000u, {holder});
    const u32 self = word(rt, holder);
    if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F94u});
    const u32 value = entry_value_342(rt, ctx, entries);
    call(rt, ctx, 0x089798C0u, {self, value});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Resets the four holders at a0 + 0x19C, each from a temporary built by 0x08A76AAC with 0x08CF6ED8.
void func_0897999C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(0u);
    u32 slot = self + 0x19Cu;
    for (u32 i = 0u; i != 4u; ++i, slot += 4u) {
        call(rt, ctx, 0x08A76AACu, {temporary, 0x08CF6ED8u});
        if (slot != temporary) call(rt, ctx, guest::holder_reset, {slot, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    }
}

// Resets the object a0: clears its flags and holders, updates its view, copies the pair at +0x74 to +0x7C, empties the
// list at +0x18 under the lock at +0x20, and ends in 0x08A5BC6C.
void func_08979A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 list = self + 0x18u, lock = self + 0x20u;
        put(rt, self + 0x1ACu, 0u);
        put8(rt, self + 0x198u, 0u);
        call(rt, ctx, 0x0897999Cu, {self});
        call(rt, ctx, 0x0897851Cu, {self});
        const u32 view = call(rt, ctx, 0x08977260u, {self});
        call_virtual(rt, ctx, view, 0x198u, {view});
        const u32 first = word(rt, self + 0x74u), second = word(rt, self + 0x78u);
        put(rt, self + 0x7Cu, first);
        put(rt, self + 0x80u, second);
        give(ctx, first);
        call(rt, ctx, guest::heap_lock, {lock, second});
        call(rt, ctx, 0x08BEDD64u, {list});
        put(rt, self + 0x18u, list);
        put(rt, list + 4u, list);
        call(rt, ctx, guest::heap_unlock, {lock});
    }
    tail_call(ctx, 0x08A5BC6Cu, {});
}

// When the flag at a0 + 0x198 is set, calls virtual +0xCC of each non-null pointer of the four at +0x19C with two
// temporary holders, after filling one of them from the object's view.
void func_08979C60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 enabled = u8_at(rt, self + 0x198u);
    give(ctx, enabled);
    if (enabled == 0u) return;
    const u32 view_slot = frame.at(0u), converted = frame.at(4u), name = frame.at(8u), value = frame.at(0xCu);
    call(rt, ctx, 0x08A76AACu, {name, 0x08CF6ED8u});
    call(rt, ctx, 0x08A76AA0u, {value});
    put(rt, view_slot, call(rt, ctx, 0x08977260u, {self}));
    call(rt, ctx, 0x089AB244u, {converted, view_slot});
    const u32 contents = word(rt, converted);
    if (value != converted) call(rt, ctx, guest::holder_reset, {value, contents});
    call(rt, ctx, guest::holder_destroy, {converted});
    u32 slot = self + 0x19Cu;
    for (u32 i = 0u; i != 4u; ++i, slot += 4u) {
        const u32 object = word(rt, slot);
        give(ctx, object);
        if (object == 0u) continue;
        const u32 table = word(rt, object);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0xCCu), {object, name, 1u, value});
    }
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {name});
}

// Constructor from a 3x3 float matrix a1: base 0x08A76ACC, vtable 0x08CB8E48, then copies the matrix to +0x14, column by column.
void func_0897D76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self, source});
    put(rt, self, 0x08CB8E48u);
    give(ctx, 0x08CB8E48u);
    const u32 matrix = self + 0x14u;
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 3u; ++row) {
            const u32 offset = row * 0xCu + column * 4u;
            put_float(rt, matrix + offset, float_at(rt, source + offset));
        }
    }
}

// Sets up the object a0: passes a formatted string to its virtual +0x108, stores a weak reference to the handle of
// 0x08A76A94 at +0x38, and registers its handlers by name.
void func_0897E0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, object);
    const u32 set_text = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA334Cu, frame.at(1u)});
    call(rt, ctx, set_text, {object, text});
    release_text_342(rt, ctx, text, frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x0897E00Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA3358u, 0x0897DC1Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA3360u, 0x0897DCECu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA336Cu, 0x0897DDBCu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA3374u, 0x0897DE4Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA337Cu, 0x0897DEDCu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA3384u, 0x0897DB90u});
}

// Asks 0x089BD4DC about a0 and, when it answers non-null, continues in 0x089A2BF8(answer, a0).
void func_0897E404(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        found = call(rt, ctx, 0x089BD4DCu, {self});
    }
    if (found != 0u) tail_call(ctx, 0x089A2BF8u, {found, self});
}

// Stores in the holder a0 the object 0x08A6D2D4 builds from a temporary string made by 0x0897F134.
void func_0897FDE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u), text = frame.at(8u), created = frame.at(0xCu);
    call(rt, ctx, 0x0897E844u, {holder});
    const u32 self = word(rt, holder);
    if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
    call(rt, ctx, 0x0897F134u, {text, self});
    call(rt, ctx, 0x08A6D2D4u, {created, text});
    if (out != created) call(rt, ctx, guest::holder_reset, {out, word(rt, created)});
    call(rt, ctx, guest::holder_destroy, {created});
    release_text_342(rt, ctx, text, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Property accessor for the float at +0x1B0: with no arguments (a2 <= 0) returns it as a new float in *a0, else sets
// the fields at +0x134 / +0x1B0 (and the flag at +0x1B4) from virtual +0x54 of the object in *a3.
void func_08981718(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), entries = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) {
        const u32 holder = frame.at(4u), created = frame.at(8u);
        call(rt, ctx, 0x0897E844u, {holder});
        const u32 self = word(rt, holder);
        if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
        call(rt, ctx, guest::new_float_object, {created}, {float_at(rt, self + 0x1B0u)});
        const u32 contents = word(rt, created);
        if (out != created) {
            call(rt, ctx, guest::holder_reset, {out, contents});
            call(rt, ctx, guest::holder_destroy, {created});
        } else {
            call(rt, ctx, guest::holder_destroy, {created, contents});
        }
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x0897E844u, {holder});
    const u32 self = word(rt, holder);
    if (self == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3400u});
    const u32 object = word(rt, entries);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3390u});
    const u32 get_float = word(rt, word(rt, object) + 0x54u);
    give(ctx, get_float);
    const float value = call_float(rt, ctx, get_float, {object});
    const u32 fields = self + 0xF0u;
    put8(rt, fields + 0xC4u, 1u);
    put_float(rt, fields + 0xC0u, value);
    put_float(rt, fields + 0x44u, value);
    give(ctx, 1u);
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08979060
} // namespace gt::game

GT_DECOMP(0x08979060u, gt::game::st_08979060::func_08979060, gt::ReturnKind::Word);
GT_DECOMP(0x0897930Cu, gt::game::st_08979060::func_0897930C, gt::ReturnKind::Word);
GT_DECOMP(0x08979410u, gt::game::st_08979060::func_08979410, gt::ReturnKind::Word);
GT_DECOMP(0x08979910u, gt::game::st_08979060::func_08979910, gt::ReturnKind::Word);
GT_DECOMP(0x0897999Cu, gt::game::st_08979060::func_0897999C, gt::ReturnKind::Word);
GT_DECOMP(0x08979A6Cu, gt::game::st_08979060::func_08979A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08979C60u, gt::game::st_08979060::func_08979C60, gt::ReturnKind::Word);
GT_DECOMP(0x0897D76Cu, gt::game::st_08979060::func_0897D76C, gt::ReturnKind::Word);
GT_DECOMP(0x0897E0ACu, gt::game::st_08979060::func_0897E0AC, gt::ReturnKind::Word);
GT_DECOMP(0x0897E404u, gt::game::st_08979060::func_0897E404, gt::ReturnKind::Word);
GT_DECOMP(0x0897FDE0u, gt::game::st_08979060::func_0897FDE0, gt::ReturnKind::Word);
GT_DECOMP(0x08981718u, gt::game::st_08979060::func_08981718, gt::ReturnKind::Word);
