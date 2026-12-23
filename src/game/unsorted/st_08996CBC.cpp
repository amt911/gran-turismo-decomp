// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996CBC {

using namespace gt::game::structured;

namespace {

// The FPU's square root: a negative operand gives the PSP's default NaN.
static float psp_sqrt_345(float value) {
    if (value < 0.0f) return float_of(0x7FC00000u);
    return std::sqrt(value);
}

// Releases a string of the frame: unless it is the shared empty one, its count drops and the last use frees it (scratch is for the free).
static void release_string_345(Runtime &rt, AllegrexContext &ctx, u32 string, u32 scratch) {
    const u32 data = word(rt, string);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Length of the curve 0x08996A18 evaluates for `self`, summed over 8 chords at t = 0.125 .. 1.0.
// The total is stored at self + 0x20 and returned.
void func_08996CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 end_point = frame.at(0u);
    const u32 end_delta = frame.at(8u);
    const u32 delta = frame.at(0x10u);
    const u32 previous = frame.at(0x18u);
    const u32 point = frame.at(0x20u);
    put_float(rt, self + 0x20u, 0.0f);
    call(rt, ctx, 0x08996A18u, {previous, self}, {0.0f});
    float t = 0.0f;
    float total = 0.0f;
    for (u32 segment = 0u; segment < 7u; ++segment) {
        t += 0.125f;
        call(rt, ctx, 0x08996A18u, {point, self}, {t});
        const u32 y = word(rt, point + 4u);
        const u32 x = word(rt, point);
        put(rt, delta + 4u, y);
        put(rt, delta, x);
        const float accumulated = float_at(rt, self + 0x20u);
        call(rt, ctx, 0x08B4AC30u, {delta, delta, previous});
        const float squared = call_float(rt, ctx, 0x08B4A708u, {delta});
        const float length = psp_sqrt_345(squared);
        const u32 next_x = word(rt, point);
        const u32 next_y = word(rt, point + 4u);
        put(rt, previous, next_x);
        put(rt, previous + 4u, next_y);
        total = accumulated + length;
        put_float(rt, self + 0x20u, total);
    }
    call(rt, ctx, 0x08996A18u, {end_point, self}, {1.0f});
    const u32 end_x = word(rt, end_point);
    const u32 end_y = word(rt, end_point + 4u);
    put(rt, end_delta, end_x);
    put(rt, end_delta + 4u, end_y);
    call(rt, ctx, 0x08B4AC30u, {end_delta, end_delta, previous});
    const float squared = call_float(rt, ctx, 0x08B4A708u, {end_delta});
    const float length = total + psp_sqrt_345(squared);
    put_float(rt, self + 0x20u, length);
    give_float(ctx, length);
}

// Script setup of `object`: hands its virtual +0x108 a formatted name, replaces the handle at +0x38 with the one of 0x08994488
// and registers six pairs of 8-byte constants with 0x08BF3968.
void func_0899B224(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA46ACu, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    release_string_345(rt, ctx, text, frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08994488u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});

    struct Registration {
        u32 first, second, first_slot, second_slot, name;
    };
    static constexpr Registration registrations[] = {
        {0x08C8C418u, 0x08C8C410u, 0x60u, 0x58u, 0x08CA4600u}, {0x08C8C408u, 0x08C8C400u, 0x50u, 0x48u, 0x08CA4610u},
        {0x08C8C3F8u, 0x08C8C3F0u, 0x40u, 0x38u, 0x08CA4620u}, {0x08C8C3E8u, 0x08C8C3E0u, 0x30u, 0x28u, 0x08CA4630u},
        {0x08C8C3D8u, 0x08C8C3D0u, 0x20u, 0x18u, 0x08CA46B8u}, {0x08C8C3C8u, 0x08C8C3C0u, 0x10u, 0x8u, 0x08CA46C4u},
    };
    put(rt, object + 0x38u, handle);
    for (const Registration &entry : registrations) {
        const u32 first_high = word(rt, entry.first + 4u);
        const u32 second_high = word(rt, entry.second + 4u);
        const u32 first_low = word(rt, entry.first);
        const u32 second_low = word(rt, entry.second);
        const u32 first_slot = frame.at(entry.first_slot);
        const u32 second_slot = frame.at(entry.second_slot);
        put(rt, first_slot, first_low);
        put(rt, first_slot + 4u, first_high);
        put(rt, second_slot, second_low);
        put(rt, second_slot + 4u, second_high);
        give(ctx, first_low);
        call(rt, ctx, 0x08BF3968u, {object, entry.name, first_slot, second_slot, first_high, second_high});
    }
}

// Script setup of `object`: hands its virtual +0x108 a formatted name, replaces the handle at +0x38 with the one of 0x08973B48,
// installs two handlers and registers one pair of 8-byte constants.
void func_0899C0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA4750u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    release_string_345(rt, ctx, text, frame.at(0u));
    const u32 handle = call(rt, ctx, 0x08973B48u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x0899BCDCu});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x0899BD6Cu});
    const u32 first_high = word(rt, 0x08C8C450u);
    const u32 second_high = word(rt, 0x08C8C448u);
    const u32 first_low = word(rt, 0x08C8C44Cu);
    const u32 second_low = word(rt, 0x08C8C444u);
    const u32 first_slot = frame.at(0x10u);
    const u32 second_slot = frame.at(8u);
    put(rt, first_slot, first_low);
    put(rt, first_slot + 4u, first_high);
    put(rt, second_slot, second_low);
    put(rt, second_slot + 4u, second_high);
    give(ctx, first_low);
    call(rt, ctx, 0x08BF3FC4u, {object, 0x08CA4778u, first_slot, second_slot, first_high, second_high});
}

// Unless virtual +0x10C of `self` refuses or there is no target at +0x24, builds a temporary array (self + 0x1C, then the elements of
// the container at +0x28), passes it to the target's virtual +0xCC and frees it. Always returns 1.
void func_0899CB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    if (call_virtual(rt, ctx, self, 0x10Cu, {self}) == 0u || word(rt, self + 0x24u) == 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = self + 0x28u;
    const u32 container = word(rt, source);
    if (container == 0u) call(rt, ctx, guest::null_object_check, {0x08CA483Cu});
    const u32 elements_begin = word(rt, container + 0x14u);
    const u32 elements_end = word(rt, container + 0x18u);
    const s32 elements = signed_of(elements_end - elements_begin) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count * 4u;

    const u32 name = frame.at(4u);
    const u32 begin_slot = frame.at(0x14u);
    const u32 end_slot = frame.at(0x18u);
    const u32 capacity_slot = frame.at(0x1Cu);
    put(rt, begin_slot, 0u);
    put(rt, end_slot, 0u);
    put(rt, capacity_slot, 0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, capacity_slot, block + bytes);
    put(rt, begin_slot, block);
    put(rt, end_slot, block);
    call(rt, ctx, 0x08A76AA0u, {name});
    call(rt, ctx, 0x08B85AF4u, {block, count, name, frame.at(1u)});
    call(rt, ctx, guest::holder_destroy, {name});

    const u32 begin = word(rt, begin_slot);
    const u32 head = frame.at(0xCu);
    const u32 head_source = frame.at(8u);
    const u32 value = word(rt, self + 0x1Cu);
    put(rt, end_slot, bytes + begin);
    put(rt, head_source, value);
    call(rt, ctx, 0x08A76AACu, {head, head_source});
    if (begin != head) call(rt, ctx, guest::holder_reset, {begin, word(rt, head)});
    call(rt, ctx, guest::holder_destroy, {head});

    for (u32 index = 0u; index < static_cast<u32>(elements); ++index) {
        const u32 current = word(rt, source);
        const u32 to = word(rt, begin_slot) + (index + 1u) * 4u;
        const u32 from = index * 4u + word(rt, current + 0x14u);
        if (to != from) call(rt, ctx, guest::holder_reset, {to, word(rt, from)});
    }

    const u32 array = frame.at(0x10u);
    call(rt, ctx, 0x08A76AA0u, {array});
    const u32 target = word(rt, self + 0x24u);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA47D4u});
    const u32 table = word(rt, target);
    const u32 first = word(rt, begin_slot);
    const u32 last = word(rt, end_slot);
    const u32 method = word(rt, table + 0xCCu);
    give(ctx, table);
    call(rt, ctx, method, {target, array, static_cast<u32>(signed_of(last - first) >> 2), first});
    call(rt, ctx, guest::holder_destroy, {array});
    const u32 destroy_begin = word(rt, begin_slot);
    const u32 destroy_end = word(rt, end_slot);
    call(rt, ctx, 0x08B856B0u, {destroy_begin, destroy_end, frame.at(0u)});

    const u32 storage = word(rt, begin_slot);
    const s32 capacity = signed_of(word(rt, capacity_slot) - storage) >> 2;
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, static_cast<u32>(capacity) * 4u, 4u});
    give(ctx, 1u);
}

// Stores into the holder `out` the object 0x0899C764 builds from the text at 0x08C8C454.
void func_0899CD50(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(8u);
    const u32 name = frame.at(4u);
    const u32 result = frame.at(0xCu);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08C8C454u, frame.at(1u)});
    call(rt, ctx, 0x08A98A70u, {name});
    call(rt, ctx, 0x0899C764u, {result, 0u, 0u, text, name});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {name});
    release_string_345(rt, ctx, text, frame.at(0u));
}

// When 0x0899D3D8 or else 0x0899D48C accepts the item at event + 0x28, runs 0x0899D108 with the float at self + 0x120.
// Then always goes on to 0x0896EFAC(self, arg1, event).
void func_0899D540(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 event = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 item = word(rt, event + 0x28u);
        if (call(rt, ctx, 0x0899D3D8u, {self, item}) != 0u || call(rt, ctx, 0x0899D48Cu, {self, item}) != 0u) {
            call(rt, ctx, 0x0899D108u, {self}, {float_at(rt, self + 0x120u)});
        }
    }
    tail_call(ctx, 0x0896EFACu, {self, arg1, event});
}

// Property accessor of bit 3 of the word at +0x13C of the object 0x0899DD60 finds: mode 0 stores it into the holder `out`
// as an integer, mode 1 sets it from virtual +0x3C of the value in `values`. Other modes return 1.
void func_0899F4C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = frame.at(4u);
    if (mode == 0u) {
        call(rt, ctx, 0x0899DD60u, {found});
        const u32 object = word(rt, found);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
        const u32 number = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {number, bit_field(word(rt, object + 0x13Cu), 3, 1)});
        if (out != number) call(rt, ctx, guest::holder_reset, {out, word(rt, number)});
        call(rt, ctx, guest::holder_destroy, {number});
        call(rt, ctx, guest::holder_destroy, {found});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x0899DD60u, {found});
    const u32 object = word(rt, found);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    const u32 value = word(rt, values);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA485Cu});
    const u32 flag = call_virtual(rt, ctx, value, 0x3Cu, {value}) != 0u ? 1u : 0u;
    put(rt, object + 0x13Cu, with_bit_field(word(rt, object + 0x13Cu), flag, 3, 1));
    give(ctx, flag);
    call(rt, ctx, guest::holder_destroy, {found});
}

// Getter of bit 4 of the word at +0x13C of the object 0x0899DD60 finds: with mode (argument 2) 0, stores it into the holder
// `out` as an integer; any other mode does nothing.
void func_0899F5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (mode != 0u) return;
    const u32 found = frame.at(4u);
    call(rt, ctx, 0x0899DD60u, {found});
    const u32 object = word(rt, found);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    const u32 number = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {number, bit_field(word(rt, object + 0x13Cu), 4, 1)});
    if (out != number) call(rt, ctx, guest::holder_reset, {out, word(rt, number)});
    call(rt, ctx, guest::holder_destroy, {number});
    call(rt, ctx, guest::holder_destroy, {found});
}

// Notifies an object, refreshes three values when bit 4 of self + 0x13C is set, clears bit 3 and hands bit 2 to `other`;
// with a listener at +0x164, calls its virtual +0xCC with a one-element list holding `other`.
void func_0899FD68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 found = frame.at(8u);
    call(rt, ctx, 0x08A36C3Cu, {found});
    const u32 object = word(rt, found);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4A0Cu});
    call(rt, ctx, 0x08A34DA8u, {object, 0x08CA4A14u});
    call(rt, ctx, guest::holder_destroy, {found});
    u32 flags = word(rt, self + 0x13Cu);
    if ((flags & 0x10u) != 0u) {
        call(rt, ctx, 0x0899D06Cu, {self}, {float_at(rt, self + 0x150u)});
        call(rt, ctx, 0x0899D0D0u, {self}, {float_at(rt, self + 0x120u)});
        call(rt, ctx, 0x0899D108u, {self}, {float_at(rt, self + 0x120u)});
        flags = word(rt, self + 0x13Cu);
    }
    const u32 cleared = with_bit_field(flags, 0u, 3, 1);
    put(rt, self + 0x13Cu, cleared);
    give(ctx, cleared);
    call(rt, ctx, 0x089AF5E8u, {other, bit_field(cleared, 2, 1)});
    call(rt, ctx, 0x089AB114u, {other, 0u});
    const u32 has_listener = word(rt, self + 0x164u);
    give(ctx, has_listener);
    if (has_listener == 0u) return;

    const u32 name = frame.at(0xCu);
    const u32 list = frame.at(0x10u);
    const u32 element = frame.at(4u);
    const u32 element_source = frame.at(0u);
    call(rt, ctx, 0x08A76AA0u, {name});
    call(rt, ctx, 0x08A76AA0u, {list});
    put(rt, element_source, other);
    call(rt, ctx, 0x08A76AACu, {element, element_source});
    if (list != element) call(rt, ctx, guest::holder_reset, {list, word(rt, element)});
    call(rt, ctx, guest::holder_destroy, {element});
    const u32 listener = word(rt, self + 0x164u);
    if (listener == 0u) call(rt, ctx, guest::null_object_check, {0x08CA485Cu});
    const u32 table = word(rt, listener);
    const u32 method = word(rt, table + 0xCCu);
    give(ctx, table);
    call(rt, ctx, method, {listener, name, 1u, list});
    call(rt, ctx, guest::holder_destroy, {list});
    call(rt, ctx, guest::holder_destroy, {name});
}

// Asks the value `source` (virtual +8) to fill a record on the frame, frees the record's string and calls
// 0x0899D5C0(self, the flag the callee wrote is zero).
void func_089A0610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 flag = frame.at(4u);
    const u32 record = frame.at(8u);
    const u32 empty = 0x08D74FD0u;
    const u32 table = word(rt, source);
    put(rt, record + 4u, empty + 0xCu);
    put(rt, record + 8u, 0xFFFFFFFFu);
    put(rt, record + 0xCu, flag);
    put(rt, record, 0x08CCD978u);
    call_pointer(rt, ctx, word(rt, table + 8u), {source, record, table});
    const u32 data = word(rt, record + 4u);
    const u32 header = data - 0xCu;
    put(rt, record, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header != empty) {
        const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x0899D5C0u, {self, word(rt, flag) == 0u ? 1u : 0u});
}

} // namespace st_08996CBC
} // namespace gt::game

GT_DECOMP(0x08996CBCu, gt::game::st_08996CBC::func_08996CBC, gt::ReturnKind::Float);
GT_DECOMP(0x0899B224u, gt::game::st_08996CBC::func_0899B224, gt::ReturnKind::Word);
GT_DECOMP(0x0899C0C4u, gt::game::st_08996CBC::func_0899C0C4, gt::ReturnKind::Word);
GT_DECOMP(0x0899CB44u, gt::game::st_08996CBC::func_0899CB44, gt::ReturnKind::Word);
GT_DECOMP(0x0899CD50u, gt::game::st_08996CBC::func_0899CD50, gt::ReturnKind::Word);
GT_DECOMP(0x0899D540u, gt::game::st_08996CBC::func_0899D540, gt::ReturnKind::Word);
GT_DECOMP(0x0899F4C8u, gt::game::st_08996CBC::func_0899F4C8, gt::ReturnKind::Word);
GT_DECOMP(0x0899F5CCu, gt::game::st_08996CBC::func_0899F5CC, gt::ReturnKind::Word);
GT_DECOMP(0x0899FD68u, gt::game::st_08996CBC::func_0899FD68, gt::ReturnKind::Word);
GT_DECOMP(0x089A0610u, gt::game::st_08996CBC::func_089A0610, gt::ReturnKind::Word);
