// Structured rewrites of functions from 089D4968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D4968 {

using namespace gt::game::structured;

// Registration step for the object at a0: builds the temporary at sp+4 (08B85EB8), calls the vtable method at +0x108 on it, takes
// the value back (releasing the temporary), registers it at +0x38 (08A5BA08/08A5B930) and sets the object's three callbacks.
void func_089D5970(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA6DB0u, frame.at(1u)});
    call(rt, ctx, method, {self, frame.at(4u)});
    const u32 cell = word(rt, frame.at(4u));
    const u32 text = cell - 0xCu;
    if (text != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {cell - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {text, frame.at(0u)});
        }
    }
    const u32 found = call(rt, ctx, 0x089D5B30u);
    if (found != 0u) call(rt, ctx, 0x08A5BA08u, {found});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, found);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089D5A90u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x089D58D0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA6DC0u, 0x089D57ECu, 0u});
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x1C; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
void func_089D8474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vtable = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 entry_at = word(rt, vtable + 0x1D4u);
    if (reversed != 0u) {
        const u32 count = call(rt, ctx, word(rt, vtable + 0x1C8u), {self, 0u});
        index = count - index - 1u;
    }
    const u32 entry = call(rt, ctx, entry_at, {self, index});
    put_float(rt, entry + 0x1Cu, value);
    give(ctx, entry);
}

// Builds the formatter 0x08C8D174 on the frame slot and parses word(a1) into self+0x7C (08B20920 / 08B20A54).
void func_089D86E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B20920u, {frame.at(0u), 0x08C8D174u});
    const u32 parsed = call(rt, ctx, 0x08B20A54u, {frame.at(0u), word(rt, holder), 0u});
    put(rt, self + 0x7Cu, parsed);
    give(ctx, parsed);
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x18; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
void func_089DA210(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vtable = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 entry_at = word(rt, vtable + 0x1D4u);
    if (reversed != 0u) {
        const u32 count = call(rt, ctx, word(rt, vtable + 0x1C8u), {self, index});
        index = count - index - 1u;
    }
    const u32 entry = call(rt, ctx, entry_at, {self, index});
    put_float(rt, entry + 0x18u, value);
    give(ctx, entry);
}

// Sum of the three floats at +0xC of the item self->vtable[0x1D0](self, index); with the byte at self+0x8C set the index
// counts from the end (count is vtable[0x1C8](self)).
void func_089DA838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 item_at = word(rt, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call(rt, ctx, word(rt, table + 0x1C8u), {self});
        index = count - index - 1u;
    }
    const u32 item = call(rt, ctx, item_at, {self, index});
    const float x = float_at(rt, item + 0xCu);
    const float y = float_at(rt, item + 0x10u);
    const float z = float_at(rt, item + 0x14u);
    give_float(ctx, (x + y) + z);
}

// Formats or parses the value at +0xE8 of the object 0x089DB3B4 builds in the frame: a0 result string, a2 mode (0: format the
// number into a0; 1: parse object a3's slot-0xC string into +0xE8). Returns 0x08A5B9EC's result.
void func_089DC10C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 result = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x089DB3B4u, {frame.at(0xCu)});
    if (mode == 0u) {
        call(rt, ctx, 0x08B20920u, {frame.at(0x1Cu), 0x08CDEAB8u});
        const u32 object = word(rt, frame.at(0xCu));
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA752Cu});
        const u32 value = call(rt, ctx, 0x08B20968u, {frame.at(0x1Cu), word(rt, object + 0xE8u)});
        if (value != 0u) {
            call(rt, ctx, 0x08B85EB8u, {frame.at(4u), value, frame.at(2u)});
            call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
            if (result != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, frame.at(8u))});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
            const u32 text = word(rt, frame.at(4u));
            if (text - 0xCu != kEmptyString) {
                if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
                    call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(1u)});
                }
            }
        }
    } else if (mode == 1u) {
        const u32 source = word(rt, holder);
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        call_virtual(rt, ctx, source, 0xCu, {frame.at(0x10u), source});
        const u32 object = word(rt, frame.at(0xCu));
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA752Cu});
        call(rt, ctx, 0x08B20920u, {frame.at(0x14u), 0x08CDEAB8u});
        const u32 parsed = call(rt, ctx, 0x08B20A54u, {frame.at(0x14u), word(rt, frame.at(0x10u)), word(rt, 0x08C8CC04u)});
        put(rt, object + 0xE8u, parsed);
        const u32 text = word(rt, frame.at(0x10u));
        if (text - 0xCu != kEmptyString) {
            if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
            }
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
}

// Resizes the active vector of 16-byte elements (bit 9 of +0x140 picks it) to `want` elements, then copies `want` elements
// from the source array into it.
void func_089DCD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 want = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const float one = 1.0f;
    put_float(rt, frame.at(0u), one);
    put_float(rt, frame.at(4u), one);
    put_float(rt, frame.at(8u), one);
    put_float(rt, frame.at(0xCu), one);
    const u32 active = bit_field(word(rt, self + 0x140u), 9u, 1u);
    const u32 vector = self + 0x110u + 12u * active + 0xCu;
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    if (want < count) {
        call(rt, ctx, 0x08C06570u, {vector, begin + (want << 4), end, begin});
    } else {
        call(rt, ctx, 0x08C0729Cu, {vector, end, want - count, frame.at(0u)});
    }
    for (u32 index = 0u; index < want; ++index) {
        const u32 active_now = bit_field(word(rt, self + 0x140u), 9u, 1u);
        const u32 element_offset = index << 4;
        const u32 data = word(rt, self + 12u * active_now + 0x11Cu);
        call(rt, ctx, 0x089641C4u, {data + element_offset, source + index * 0x10u, element_offset});
    }
}

// Mode a2 0 passes the object 0x089DB3B4 builds in the frame to 0x089DDCC4 with the output slot sp, copies the slot into a0
// (08A5BAD8) when a0 is not the slot and releases it; mode 1 passes the object and a3 to 0x089DEBD4. Releases the object.
void func_089DF050(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 arg = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 object_slot = frame.at(4u);
    call(rt, ctx, 0x089DB3B4u, {object_slot});
    if (mode == 0u) {
        const u32 object = word(rt, frame.at(4u));
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA752Cu});
        call(rt, ctx, 0x089DDCC4u, {frame.at(0u), object});
        if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    } else if (mode == 1u) {
        const u32 object = word(rt, frame.at(4u));
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA752Cu});
        call(rt, ctx, 0x089DEBD4u, {object, arg});
    }
    call(rt, ctx, 0x08A5B9ECu, {object_slot});
}

} // namespace st_089D4968
} // namespace gt::game

GT_DECOMP(0x089D5970u, gt::game::st_089D4968::func_089D5970, gt::ReturnKind::Word);
GT_DECOMP(0x089D8474u, gt::game::st_089D4968::func_089D8474, gt::ReturnKind::Word);
GT_DECOMP(0x089D86E8u, gt::game::st_089D4968::func_089D86E8, gt::ReturnKind::Word);
GT_DECOMP(0x089DA210u, gt::game::st_089D4968::func_089DA210, gt::ReturnKind::Word);
GT_DECOMP(0x089DA838u, gt::game::st_089D4968::func_089DA838, gt::ReturnKind::Float);
GT_DECOMP(0x089DC10Cu, gt::game::st_089D4968::func_089DC10C, gt::ReturnKind::Word);
GT_DECOMP(0x089DCD6Cu, gt::game::st_089D4968::func_089DCD6C, gt::ReturnKind::Word);
GT_DECOMP(0x089DF050u, gt::game::st_089D4968::func_089DF050, gt::ReturnKind::Word);
