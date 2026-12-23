// Structured rewrites of functions from 089C5FE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C5FE0 {

using namespace gt::game::structured;

// Draws the object `self` when `count` (a1) is not negative: a rich path when `flags` (t0) is set, `self[0x118]` is non-zero
// and `self[0x152]` is 1, a table-driven path when the scale at +0x170/+0x174 is positive, else the plain draw with the
// second argument (t1) passed along. a2/a3 are forwarded to the draw helpers. v0 is the last call's.
void func_089C5FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra = argument(ctx, 5);
    GuestFrame frame(ctx, 0x100u);
    if (signed_of(count) < 0) return;
    if (flags == 0u || u8_at(rt, self + 0x118u) == 0u) {
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B59838u);
        call(rt, ctx, 0x089A8B20u, {self});
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        call(rt, ctx, 0x08B53978u, {count, given(ctx), arg2, arg3, flags, extra}, {value});
        return;
    }
    if (s8_at(rt, self + 0x152u) == 1) {
        const u32 record = 0x08C8CC54u;
        put(rt, frame.at(0xCu), word(rt, record + 0xCu));
        put(rt, frame.at(8u), word(rt, record + 8u));
        put(rt, frame.at(4u), word(rt, record + 4u));
        put(rt, frame.at(0u), word(rt, record));
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        const u32 handle = call(rt, ctx, 0x08964254u, {self + 0x160u}, {value});
        call(rt, ctx, 0x08B58874u, {0x64u});
        call(rt, ctx, 0x08B57744u, {0u, 0xFF000000u});
        call(rt, ctx, 0x08B57750u, {3u, 1u});
        call(rt, ctx, 0x08B58874u, {0x65u});
        call(rt, ctx, 0x08B57820u, {0x65u, 0u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 1u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 4u, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B57AB8u, {0x65u, 0xDu, frame.at(0u)});
        call(rt, ctx, 0x08B5730Cu, {1u, 1u, handle & 0xFF000000u});
        call(rt, ctx, 0x08B5730Cu, {1u, 4u, handle});
        call(rt, ctx, 0x08B572C8u, {1u, 0xBu}, {0.0f});
        call(rt, ctx, 0x08B58874u, {2u});
        call(rt, ctx, 0x089A8C40u, {self, 0u});
        call(rt, ctx, 0x089C5148u, {self, count, arg2, arg3, flags});
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B57750u, {3u, 0u});
        call(rt, ctx, 0x08B54FB8u, {0x65u});
        call(rt, ctx, 0x08B54FB8u, {0x64u});
        return;
    }
    call(rt, ctx, 0x08B58874u, {2u});
    call(rt, ctx, 0x089A8C40u, {self, 0u});
    if (0.0f < float_at(rt, self + 0x170u) || 0.0f < float_at(rt, self + 0x174u)) {
        const u32 sink = call(rt, ctx, 0x08AFAA04u);
        call(rt, ctx, 0x08AFB4B4u, {frame.at(0u)});
        call(rt, ctx, 0x08AFAD8Cu, {frame.at(0u), 0x40u, 1u, 2u, 0u, 0u});
        call(rt, ctx, 0x08AFA5C0u, {frame.at(0u)});
        const u32 entry = call(rt, ctx, 0x08AFAA78u, {frame.at(0u), 0u});
        put_float(rt, entry + 0xCu, 1.0f);
        put_float(rt, entry + 8u, 1.0f);
        call(rt, ctx, 0x08B52578u, {entry});
        const u32 table = call_virtual(rt, ctx, frame.at(0u), 0x48u, {frame.at(0u), 0u, 0u, 0u, 0u});
        for (u32 i = 0u; i != 0x40u; ++i) put16(rt, table + 2u * i, 0xFFFFFFFFu);
        call(rt, ctx, 0x08B55B90u, {table + 2u * 0x40u, 0x40u, 0x40u, 0xFFFFFFFFu});
        call_virtual(rt, ctx, sink, 0x18u, {sink});
        call(rt, ctx, 0x08B57DE8u, {0xFFFFFFFFu});
        call(rt, ctx, 0x089C4810u, {self, word(rt, self + 0x184u)});
        call(rt, ctx, 0x08B55AACu, {2u, 0x8000u});
        call(rt, ctx, 0x089C5394u, {}, {0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 0.0f, 64.0f, 1.0f});
        call(rt, ctx, 0x08AFB0F8u, {frame.at(0u)});
        call(rt, ctx, 0x08B54FB8u, {2u});
        return;
    }
    call(rt, ctx, 0x08B59838u);
    call(rt, ctx, 0x089A8B20u, {self});
    const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
    call(rt, ctx, 0x08B53978u, {count, given(ctx), arg2, arg3, flags, extra}, {value});
    call(rt, ctx, 0x08B54FB8u, {2u});
}

// Calls 0x089C6610(first, second, &out, &out + 4); on a zero answer reports the error 0x08CF6ED8 through 0x08A44960(this, ...),
// otherwise hands the answer and the two output words to 0x08A44D9C(this, answer, word, byte). Returns `this`.
void func_089C66F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 answer = call(rt, ctx, 0x089C6610u, {first, second, frame.at(0u), frame.at(4u)});
    if (answer == 0u) {
        call(rt, ctx, 0x08A44960u, {self, 0x08CF6ED8u});
    } else {
        call(rt, ctx, 0x08A44D9Cu, {self, answer, word(rt, frame.at(4u)), u8_at(rt, frame.at(0u))});
    }
    give(ctx, self);
}

// Destructor part: stores the vtable 0x08CCD338, releases the member at this+0x240 through its first virtual unless it is
// the inline object at this+0x4D0, destroys this+0x208, then tail-calls 0x08978B04(this).
void func_089C69FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != self + 0x4D0u) {
            const u32 object = word(rt, member);
            call_virtual(rt, ctx, object, 0u, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
    }
    tail_call(ctx, 0x08978B04u, {self});
}

// Destructor part like 0x089C69FC: stores the vtable 0x08CCD338, releases the member at this+0x240 through its first virtual
// unless it is the inline object at this+0x4D0, destroys this+0x208, calls 0x08978B04(this), then tail-calls
// 0x08A5BC54(this, 0x4D0, 4).
void func_089C6AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inline_member = self + 0x4D0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != inline_member) {
            const u32 object = word(rt, member);
            call_virtual(rt, ctx, object, 0u, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
        call(rt, ctx, 0x08978B04u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x4D0u, 4u});
}

// Copies a 0xEC-byte record filled by 0x08B32FDC from the frame into a second stack buffer, then formats it with the
// virtual +0x10 of the global 0x08D691B4 and the returned formatter, and hands the text (or the empty string 0x08C8CC2C)
// to 0x08B85EB8(object, text, buf). Returns `object`.
void func_089C6BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x210u);
    u32 from = frame.at(0x110u);
    const u32 source_end = frame.at(0x1F8u);
    call(rt, ctx, 0x08B32FDCu, {from, 0x08D691B4u});
    u32 to = frame.at(0x22u);
    do {
        const u32 first = u16_at(rt, from), second = u16_at(rt, from + 0x2u);
        const u32 third = u16_at(rt, from + 0x4u);
        const u32 last = u16_at(rt, from + 0x6u);
        put16(rt, to, first);
        put16(rt, to + 0x2u, second);
        put16(rt, to + 0x4u, third);
        put16(rt, to + 0x6u, last);
        from += 0x8u;
        to += 0x8u;
    } while (from != source_end);
    put16(rt, to, u16_at(rt, from));
    put16(rt, to + 0x2u, u16_at(rt, from + 0x2u));
    put8(rt, to + 0x4u, u8_at(rt, from + 0x4u));
    const u32 half = u16_at(rt, frame.at(0x24u));
    call_virtual(rt, ctx, 0x08D691B4u, 0x10u, {0x08D691B4u, half});
    const u32 text = call_pointer(rt, ctx, given(ctx), {half, frame.at(0x1u), 0x20u});
    call(rt, ctx, 0x08B85EB8u, {object, text != 0u ? text : 0x08C8CC2Cu, frame.at(0u)});
    give(ctx, object);
}

// Serializes the object word at *argument into a string, feeds it to the formatter at object+0x40 and to the virtual +0x108
// of the slot sp+0x10, then reports through 0x089C79F0(object, 0x21, word, tail) and frees the temporary strings.
void func_089C7CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 argument_ptr = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 head = frame.at(0xCu);
    const u32 word_slot = frame.at(0x10u);
    const u32 line = frame.at(0x14u);
    u32 value = word(rt, argument_ptr);
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA65F4u});
    call(rt, ctx, 0x08A923F4u, {head, value});
    call(rt, ctx, 0x089BB3A8u, {word_slot, head});
    call(rt, ctx, 0x08A5B9ECu, {head});
    if (word(rt, word_slot) != 0u) {
        value = word(rt, argument_ptr);
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA65F4u});
        const u32 printed = call(rt, ctx, 0x08A7BDB0u, {value});
        call(rt, ctx, 0x08B85EB8u, {line, printed, frame.at(0x3u)});
        const u32 owner = word(rt, word_slot);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6444u});
        call_virtual(rt, ctx, owner, 0x108u, {owner, line});
        const u32 entry = word(rt, object + 0x40u);
        if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6384u});
        value = word(rt, argument_ptr);
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA65F4u});
        const u32 serialized = call(rt, ctx, 0x08A7BCC0u, {value});
        const u32 output = frame.at(0x8u);
        call(rt, ctx, 0x089BAC2Cu, {output, word_slot});
        call(rt, ctx, 0x08C00A44u, {entry, serialized, output});
        call(rt, ctx, 0x08A5B9ECu, {output});
        const u32 keep = word(rt, word_slot);
        const u32 tail = frame.at(0x4u);
        call(rt, ctx, 0x08B85EB8u, {tail, 0x08C8CC2Cu, frame.at(0x2u)});
        call(rt, ctx, 0x089C79F0u, {object, 0x21u, keep, tail});
        const u32 tail_data = word(rt, tail);
        const u32 tail_header = tail_data - 0xCu;
        if (tail_header != 0x08D74FD0u) {
            const u32 left = call(rt, ctx, 0x08B60804u, {tail_data - 0x4u, 0xFFFFFFFFu});
            if (signed_of(left) <= 0) call(rt, ctx, 0x08B8542Cu, {tail_header, frame.at(0x1u)});
        }
        const u32 line_data = word(rt, line);
        const u32 line_header = line_data - 0xCu;
        if (line_header != 0x08D74FD0u) {
            const u32 left = call(rt, ctx, 0x08B60804u, {line_data - 0x4u, 0xFFFFFFFFu});
            if (signed_of(left) <= 0) call(rt, ctx, 0x08B8542Cu, {line_header, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {word_slot});
}

// Builds a 0x80-byte path string into a stack buffer from the two words at a2 and a3 (with the heap mutex held), links it
// into the global list at 0x08D69524 through 0x08C00EB8(self+0x48, &string), hands the node at +0x14 to the holder a1
// when the node differs from self+0x4C, and returns 1 in that case, 0 otherwise.
void func_089C970C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0xB0u);
    const u32 buffer = frame.at(8u);
    call(rt, ctx, 0x08B344E0u, {0x08CF4E98u});
    const u32 index = call(rt, ctx, 0x08B49634u, {word(rt, 0x08D69524u)});
    call(rt, ctx, 0x08B3767Cu, {buffer, 0x80u, 0x08CA6664u, word(rt, first), index, word(rt, second)});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), buffer, frame.at(1u)});
    const u32 node = call(rt, ctx, 0x08C00EB8u, {self + 0x48u, frame.at(4u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 owned = text - 0xCu;
    if (owned != 0x08D74FD0u) {
        const s32 verdict = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (verdict <= 0) call(rt, ctx, 0x08B8542Cu, {owned, frame.at(0u)});
    }
    u32 flag = 0u;
    if (node != self + 0x4Cu) {
        flag = 1u;
        if (node + 0x14u != holder) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, node + 0x14u)});
    }
    call(rt, ctx, 0x08B3457Cu, {0x08CF4E98u});
    give(ctx, flag);
}

// Constructor: runs the base 0x08A0D658(self), stores the vtable 0x08CC9FD8 and the table 0x08CCA230 at +0x38, sets the
// count at +0x120 to 2 and clears four sub-objects at +0x12C..+0x160. Leaves v0 = 2.
void func_089CBA20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0D658u, {self});
    put(rt, self, 0x08CC9FD8u);
    put(rt, self + 0x38u, 0x08CCA230u);
    put(rt, self + 0x120u, 2u);
    put(rt, self + 0x124u, 0u);
    put(rt, self + 0x128u, 0u);
    put(rt, self + 0x12Cu, 0u);
    put(rt, self + 0x134u, 0u);
    put(rt, self + 0x130u, 0u);
    put(rt, self + 0x140u, 0u);
    put(rt, self + 0x13Cu, 0u);
    put(rt, self + 0x138u, 0u);
    put(rt, self + 0x144u, 0u);
    put(rt, self + 0x14Cu, 0u);
    put(rt, self + 0x148u, 0u);
    put(rt, self + 0x158u, 0u);
    put(rt, self + 0x154u, 0u);
    put(rt, self + 0x150u, 0u);
    put(rt, self + 0x160u, 0u);
    put(rt, self + 0x15Cu, 0u);
    give(ctx, 2u);
}

// Calls 0x089CC040(&out, self) and 0x08B1ABB0(out), then drops the counted string at `out` (unless it is the empty block
// 0x08D74FD0: count 0x08B60804(out-4, -1), free with 0x08B8542C(header, sp) when it reaches zero). Returns the 0x08B1ABB0 result.
void func_089CC068(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089CC040u, {frame.at(0x4u), self});
    const u32 result = call(rt, ctx, 0x08B1ABB0u, {word(rt, frame.at(0x4u))});
    const u32 pointer = word(rt, frame.at(0x4u));
    const u32 block = pointer - 0xCu;
    if (block != 0x08D74FD0u) {
        const s32 left = signed_of(call(rt, ctx, 0x08B60804u, {pointer - 0x4u, 0xFFFFFFFFu}));
        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {block, frame.at(0x0u)});
    }
    give(ctx, result);
}

// Destructor part: stores the vtable 0x08CCF240, releases the counted strings at +0x14, +0x10 and +0x0C (each unless its
// header is the empty block 0x08D74FD0, with the count call and free as in 0x089CC068), then calls 0x08A5BB5C(self).
void func_089CC4C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCF240u);
    const auto drop_string = [&](u32 address, u32 pad) {
        const u32 data = word(rt, address);
        const u32 header = data - 0xCu;
        if (header == 0x08D74FD0u) return;
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, pad});
    };
    drop_string(self + 0x14u, frame.at(0x2u));
    drop_string(self + 0x10u, frame.at(0x1u));
    drop_string(self + 0xCu, frame.at(0u));
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

// Constructor: runs the base 0x08A5B828(self), stores the vtable 0x08CCF240 at +0 and the empty string 0x08D74FDC at
// +0x14, +0x0C and +0x10. Leaves v0 = 0x08CCF240 and v1 = 0x08D74FDC.
void func_089CC760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A5B828u, {self});
    const u32 empty = 0x08D74FD0u + 0xCu;
    put(rt, self + 0x14u, empty);
    put(rt, self, 0x08CCF240u);
    put(rt, self + 0x0Cu, empty);
    put(rt, self + 0x10u, empty);
    give(ctx, 0x08CCF240u);
}

// Picks an output float at sp+0 for a4 (t0) when self[0x120] is zero, else for a3; asserts self[0x188] is non-null
// (0x08CA6984) and calls 0x0896A35C(object, 0, 0, a3, a4). v0 is the call's result and f0 the float written to sp+0.
void func_089CD6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = word(rt, self + 0x120u);
    const u32 object = word(rt, self + 0x188u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6984u});
    if (flag == 0u) {
        call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, 0u, frame.at(0u)});
    } else {
        call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, frame.at(0u), 0u});
    }
    give_float(ctx, float_at(rt, frame.at(0u)));
}

} // namespace st_089C5FE0
} // namespace gt::game

GT_DECOMP(0x089C5FE0u, gt::game::st_089C5FE0::func_089C5FE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C66F4u, gt::game::st_089C5FE0::func_089C66F4, gt::ReturnKind::Word);
GT_DECOMP(0x089C69FCu, gt::game::st_089C5FE0::func_089C69FC, gt::ReturnKind::Word);
GT_DECOMP(0x089C6AB4u, gt::game::st_089C5FE0::func_089C6AB4, gt::ReturnKind::Word);
GT_DECOMP(0x089C6BD8u, gt::game::st_089C5FE0::func_089C6BD8, gt::ReturnKind::Word);
GT_DECOMP(0x089C7CD4u, gt::game::st_089C5FE0::func_089C7CD4, gt::ReturnKind::Word);
GT_DECOMP(0x089C970Cu, gt::game::st_089C5FE0::func_089C970C, gt::ReturnKind::Word);
GT_DECOMP(0x089CBA20u, gt::game::st_089C5FE0::func_089CBA20, gt::ReturnKind::Word);
GT_DECOMP(0x089CC068u, gt::game::st_089C5FE0::func_089CC068, gt::ReturnKind::Word);
GT_DECOMP(0x089CC4C0u, gt::game::st_089C5FE0::func_089CC4C0, gt::ReturnKind::Word);
GT_DECOMP(0x089CC760u, gt::game::st_089C5FE0::func_089CC760, gt::ReturnKind::Word);
GT_DECOMP(0x089CD6ACu, gt::game::st_089C5FE0::func_089CD6AC, gt::ReturnKind::Float);
