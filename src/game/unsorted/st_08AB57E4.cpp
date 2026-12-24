// Structured rewrites of functions from 08AB57E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB57E4 {

using namespace gt::game::structured;

// (destination, -, mode, object): copies the text carried by the holder in mode 0 (through the 0x1C field) or, in mode 1,
// stores the result of the object's virtual +0x3C (word at object+0) into the holder's +0x1C; any other mode returns 1.
void func_08AB57E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 source = frame.at(4u);
        const u32 text = frame.at(8u);
        call(rt, ctx, 0x08AB57A4u, {source, argument(ctx, 1)});
        const u32 held = word(rt, source);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3ECCu});
        const u32 value = word(rt, held + 0x1Cu);
        call(rt, ctx, guest::new_integer_object, {text, value});
        if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
        call(rt, ctx, guest::holder_destroy, {text});
        call(rt, ctx, guest::holder_destroy, {source});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08AB57A4u, {frame.at(0u), argument(ctx, 1)});
    const u32 held = word(rt, frame.at(0u));
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3ECCu});
    const u32 inner = word(rt, object);
    if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3EC4u});
    const u32 result = call_virtual(rt, ctx, inner, 0x3Cu, {inner});
    put(rt, held + 0x1Cu, result);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// (destination, -, mode, object): the twin of 0x08AB57E4 for the 0x24 field: mode 0 copies the text from the holder's
// +0x24, mode 1 stores the object's virtual +0x3C into +0x24; any other mode returns 1.
void func_08AB6414(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 source = frame.at(4u);
        const u32 text = frame.at(8u);
        call(rt, ctx, 0x08AB61DCu, {source, argument(ctx, 1)});
        const u32 held = word(rt, source);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB4034u});
        const u32 value = word(rt, held + 0x24u);
        call(rt, ctx, guest::new_integer_object, {text, value});
        if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
        call(rt, ctx, guest::holder_destroy, {text});
        call(rt, ctx, guest::holder_destroy, {source});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08AB61DCu, {frame.at(0u), argument(ctx, 1)});
    const u32 held = word(rt, frame.at(0u));
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB4034u});
    const u32 inner = word(rt, object);
    if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB3FF8u});
    const u32 result = call_virtual(rt, ctx, inner, 0x3Cu, {inner});
    put(rt, held + 0x24u, result);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// (output): looks up the text 0x08AB61DC, builds a one-byte record from its character (0x08AB5EFC) and formats it into
// `output` (0x08A6D2D4, copied via 0x08A5BAD8); the record's text is released at the end (v0 = that release's answer).
void func_08AB6564(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(0xCu);
    const u32 record = frame.at(4u);
    const u32 text = frame.at(8u);
    call(rt, ctx, 0x08AB61DCu, {local});
    const u32 holder = word(rt, local);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CB4034u});
    const u32 value = call(rt, ctx, 0x08AB5EFCu, {holder});
    put8(rt, frame.at(2u), value);
    call(rt, ctx, guest::holder_destroy, {local});
    call(rt, ctx, 0x08C00AD4u, {record, frame.at(2u), 1u, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {text, record});
    if (output != text) call(rt, ctx, guest::holder_reset, {output, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
    const u32 block = word(rt, record);
    const u32 inner = block - 0xCu;
    if (inner == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {inner, frame.at(0u)});
}

// (self): 0x08B93CD8(self, a1, frame) runs, self+8 is cleared, 0x08BAFF30(self) runs unless the count at word(self)-4 is
// negative; self+4 takes the (reloaded) word at self and 0x08AB836C(self) ends it (v0 = its answer).
void func_08AB85F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B93CD8u, {self, argument(ctx, 1), frame.at(0u)});
    u32 head = word(rt, self);
    put(rt, self + 8u, 0u);
    const s32 count = s32_at(rt, head - 4u);
    give(ctx, static_cast<u32>(count));
    if (count >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        head = word(rt, self);
    }
    put(rt, self + 4u, head);
    call(rt, ctx, 0x08AB836Cu, {self});
}

// (a0, a1): 0x08AD3C38(a0) gives a value that is handed to the tail-called 0x08AD3CB0(value, a1).
void func_08ABA410(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument_1 = argument(ctx, 1);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08AD3C38u, {argument(ctx, 0)});
    }
    tail_call(ctx, 0x08AD3CB0u, {value, argument_1});
}

// (self, record, value, flag; f12/f13 = floats): when word(record+4) is zero, 0x08AD3BA4(value, f12, f13) gives a value
// that is tail-called into 0x08ABADE0(self, value, flag & 0xFF, f12, f13); otherwise v0 = 0.
void func_08ABAF40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const float first_float = float_argument(ctx, 0);
    const float second_float = float_argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        if (word(rt, record + 4u) != 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x08AD3BA4u, {value}, {first_float, second_float});
    }
    tail_call(ctx, 0x08ABADE0u, {self, given(ctx), flag, 0u});
}

// (self, a1, a2, index, flags; f12/f13 = floats): 0x08AD3C5C(a2, a1, f12, f13) gives a table with a count at +0x10; a
// negative index is taken modulo the count (unsigned), the element's +0x14 word goes through 0x08AD3B5C and the result
// is tail-called into 0x08ABADE0(self, converted, flags & 0xFF, index). Returns 0 when the table, count or index is bad.
void func_08ABAFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument_1 = argument(ctx, 1);
    const u32 argument_2 = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    const float first_float = float_argument(ctx, 0);
    const float second_float = float_argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 found = call(rt, ctx, 0x08AD3C5Cu, {argument_2, argument_1}, {first_float, second_float});
        if (found == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 count = word(rt, found + 0x10u);
        if (count == 0u) {
            give(ctx, 0u);
            return;
        }
        u32 position;
        if (static_cast<s32>(index) >= 0) {
            position = index;
        } else {
            position = call(rt, ctx, 0x08B1ECC8u, {argument_2}) % count;
        }
        if (position >= count) {
            give(ctx, 0u);
            return;
        }
        const u32 inner = word(rt, found + 0x14u + position * 4u);
        call(rt, ctx, 0x08AD3B5Cu, {inner}, {first_float, second_float});
    }
    tail_call(ctx, 0x08ABADE0u, {self, given(ctx), flags, index});
}

} // namespace st_08AB57E4
} // namespace gt::game

GT_DECOMP(0x08AB57E4u, gt::game::st_08AB57E4::func_08AB57E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AB6414u, gt::game::st_08AB57E4::func_08AB6414, gt::ReturnKind::Word);
GT_DECOMP(0x08AB6564u, gt::game::st_08AB57E4::func_08AB6564, gt::ReturnKind::Word);
GT_DECOMP(0x08AB85F0u, gt::game::st_08AB57E4::func_08AB85F0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA410u, gt::game::st_08AB57E4::func_08ABA410, gt::ReturnKind::Word);
GT_DECOMP(0x08ABAF40u, gt::game::st_08AB57E4::func_08ABAF40, gt::ReturnKind::Word);
GT_DECOMP(0x08ABAFCCu, gt::game::st_08AB57E4::func_08ABAFCC, gt::ReturnKind::Word);
