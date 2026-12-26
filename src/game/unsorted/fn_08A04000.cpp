// Functions from 08A04000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A04204u, func_08A04204, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x40u, 0x4u);
    func_08A03B64(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// assign rows
GT_FUNCTION(0x08A04254u, func_08A04254, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    (void)func_08A04204(game, local);
    if (out != local) (void)gt_core_holder_reset(game, out, word(game, local));
    return gt_core_holder_destroy(game, local);
}

GT_FUNCTION(0x08A044D4u, func_08A044D4, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A042F4(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A04514u, func_08A04514, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBBE10u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A04524u, func_08A04524, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBBE10u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A04534u, func_08A04534, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBBE10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// Registers the script callbacks, tables and text on the object at a0: builds strings, retains/releases weak handles,
// sets up the paired tables and calls the registration helpers.
GT_FUNCTION(0x08A04860u, func_08A04860, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x90u);
    const u32 vtable = word(game, self);
    const u32 target = word(game, vtable + 0x108u);
    func_08B85EB8(game, frame.at(4u), 0x08CA8D40u, frame.at(1u));
    low_word_before(game, vtable);
    call_address(game, target, {self, frame.at(4u)});
    const u32 data = word(game, frame.at(4u));
    if (data - 0xCu != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, data - 0xCu);
    }
    const u32 handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A04254u);
    func_08B8A004(game, self, 0x08CF6F24u, 0x08A03FFCu);
    func_08B86FB0(game, self, 0x08CA8DC0u, 0x08A04354u);
    put(game, frame.at(0x78u), word(game, 0x08C8DD10u));
    put(game, frame.at(0x7Cu), word(game, 0x08C8DD14u));
    put(game, frame.at(0x70u), word(game, 0x08C8DD08u));
    put(game, frame.at(0x74u), word(game, 0x08C8DD0Cu));
    func_08C103C8(game, self, 0x08CA8DCCu, frame.at(0x78u), frame.at(0x70u));
    put(game, frame.at(0x68u), word(game, 0x08C8DD00u));
    put(game, frame.at(0x6Cu), word(game, 0x08C8DD04u));
    put(game, frame.at(0x60u), word(game, 0x08C8DCF8u));
    put(game, frame.at(0x64u), word(game, 0x08C8DCFCu));
    func_08C103C8(game, self, 0x08CA8DD0u, frame.at(0x68u), frame.at(0x60u));
    put(game, frame.at(0x58u), word(game, 0x08C8DCF0u));
    put(game, frame.at(0x5Cu), word(game, 0x08C8DCF4u));
    put(game, frame.at(0x50u), word(game, 0x08C8DCE8u));
    put(game, frame.at(0x54u), word(game, 0x08C8DCECu));
    func_08C103C8(game, self, 0x08CA8DD4u, frame.at(0x58u), frame.at(0x50u));
    put(game, frame.at(0x48u), word(game, 0x08C8DCE0u));
    put(game, frame.at(0x4Cu), word(game, 0x08C8DCE4u));
    put(game, frame.at(0x40u), word(game, 0x08C8DCD8u));
    put(game, frame.at(0x44u), word(game, 0x08C8DCDCu));
    func_08C103C8(game, self, 0x08CA8DD8u, frame.at(0x48u), frame.at(0x40u));
    put(game, frame.at(0x38u), word(game, 0x08C8DCD0u));
    put(game, frame.at(0x3Cu), word(game, 0x08C8DCD4u));
    put(game, frame.at(0x30u), word(game, 0x08C8DCC8u));
    put(game, frame.at(0x34u), word(game, 0x08C8DCCCu));
    func_08C103C8(game, self, 0x08CA8DDCu, frame.at(0x38u), frame.at(0x30u));
    put(game, frame.at(0x28u), word(game, 0x08C8DCC0u));
    put(game, frame.at(0x2Cu), word(game, 0x08C8DCC4u));
    put(game, frame.at(0x20u), word(game, 0x08C8DCB8u));
    put(game, frame.at(0x24u), word(game, 0x08C8DCBCu));
    func_08C103C8(game, self, 0x08CA8DE0u, frame.at(0x28u), frame.at(0x20u));
    put(game, frame.at(0x18u), word(game, 0x08C8DCB0u));
    put(game, frame.at(0x1Cu), word(game, 0x08C8DCB4u));
    put(game, frame.at(0x10u), word(game, 0x08C8DCA8u));
    put(game, frame.at(0x14u), word(game, 0x08C8DCACu));
    func_08C103C8(game, self, 0x08CA8DE4u, frame.at(0x18u), frame.at(0x10u));
    func_08B878E8(game, self, 0x08CA8DE8u, 0x08A04704u, 0x08A04704u);
    func_08B878E8(game, self, 0x08CA8DF4u, 0x08A04570u, 0x08A04570u);
    put(game, frame.at(8u), word(game, 0x08C8DCA0u));
    put(game, frame.at(0xCu), word(game, 0x08C8DCA4u));
    return func_08C108DC(game, self, 0x08CA8E00u, frame.at(8u), 0u);
}

GT_FUNCTION(0x08A04BD0u, func_08A04BD0, Word, (Game &game)) {
    return word(game, 0x08CF5DC8u);
}

GT_FUNCTION(0x08A04BDCu, func_08A04BDC, Word, (Game &game)) {
    return func_08A04BD0(game);
}

GT_FUNCTION(0x08A04BE4u, func_08A04BE4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5DC8u, answer);
    return result;
}

GT_FUNCTION(0x08A04C08u, func_08A04C08, Word, (Game &game)) {
    put(game, 0x08CF5DC8u, 0u);
    return ((0x08CF5DC8u + 0x8000u) & 0xFFFF0000u);
}

// func_08A04C14(this) -> func_08A105B8(this), then this->+0xB4 = 0.
GT_FUNCTION(0x08A04C14u, func_08A04C14, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08A105B8(game, self);
    put(game, self + 0xB4u, 0u);
    return result;
}

GT_FUNCTION(0x08A04C3Cu, func_08A04C3C, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A04C78u, func_08A04C78, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A04CB4u, func_08A04CB4, Word, (Game &game, u32 initialise, u32 priority)) {
    const Frame frame(game, 0x50u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF5DB4u, 0x08CA8E18u, 0xB8u, 0x08A04BE4u, 0x08A0640Cu, 0x08A04C08u);
    func_0897D534(game, 0x08CF5DA4u, 0x08CA8E18u, 0x08A05D1Cu, 0x08A05CD8u);
    u32 first = word(game, 0x08C8DD44u);
    u32 second = word(game, 0x08C8DD44u + 0x4u);
    put(game, frame.at(0x20u), first);
    put(game, frame.at(0x24u), second);
    func_08C10998(game, 0x08CF5E10u, 0x08CA8E2Cu, frame.at(0x20u));
    first = word(game, 0x08C8DD3Cu);
    second = word(game, 0x08C8DD3Cu + 0x4u);
    put(game, frame.at(0x18u), first);
    put(game, frame.at(0x1Cu), second);
    func_08C10998(game, 0x08CF5E00u, 0x08CA8E38u, frame.at(0x18u));
    first = word(game, 0x08C8DD34u);
    second = word(game, 0x08C8DD34u + 0x4u);
    put(game, frame.at(0x10u), first);
    put(game, frame.at(0x14u), second);
    func_08C10998(game, 0x08CF5DF0u, 0x08CA8E44u, frame.at(0x10u));
    func_0897D534(game, 0x08CF5D94u, 0x08CA8E4Cu, 0x08A05C78u, 0x08A05C34u);
    first = word(game, 0x08C8DD2Cu);
    second = word(game, 0x08C8DD2Cu + 0x4u);
    put(game, frame.at(0x8u), first);
    put(game, frame.at(0xCu), second);
    func_08C109D0(game, 0x08CF5DE0u, 0x08CA8E2Cu, frame.at(0x8u));
    first = word(game, 0x08C8DD24u);
    second = word(game, 0x08C8DD24u + 0x4u);
    put(game, frame.at(0u), first);
    put(game, frame.at(0x4u), second);
    return func_08C109D0(game, 0x08CF5DD0u, 0x08CA8E38u, frame.at(0u));
}

GT_FUNCTION(0x08A04E84u, func_08A04E84, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    func_08A0FEC8(game, self, a1);
    func_08A5D438(game, frame.at(0x4u));
    const u32 object = func_08A0F8C8(game, self);
    const u32 table = word(game, object);
    const u32 made = call_pointer(game, word(game, table + 0x24u), {object}).v0;
    func_08A76724(game, frame.at(0x8u), self + 0x78u);
    func_08A7DA34(game, frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u));
    gt_core_holder_destroy(game, frame.at(0x0u));
    func_08A75A88(game, frame.at(0x8u));
    const u32 result = word(game, frame.at(0x4u));
    if (result != 0u) {
        const u32 resultTable = word(game, result);
        put(game, self + 0xB4u, call_pointer(game, word(game, resultTable + 0x24u), {result}).v0);
    }
    gt_core_holder_destroy(game, frame.at(0x4u));
}

GT_FUNCTION(0x08A04FB4u, func_08A04FB4, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xA8u) + a1 * 96u + 0x20u;
}

GT_FUNCTION(0x08A04FD0u, func_08A04FD0, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xA8u) + a1 * 96u + 0x40u;
}

GT_FUNCTION(0x08A04FECu, func_08A04FEC, Word, (Game &game, u32 self, u32 slot)) {
    u32 result = 0u;
    result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = word(game, slot);
    if (obj != 0u) {
        const u32 r = func_08A04BDC(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, word(game, slot));
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A05058u, func_08A05058, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A04BDC(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A05144u, func_08A05144, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089D8A60(game, self, 0x08CF6ED8u);
    }
    return func_08A05058(game, self, argument_value);
}

GT_FUNCTION(0x08A05184u, func_08A05184, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A70(game, a0, a1);
}

GT_FUNCTION(0x08A0518Cu, func_08A0518C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A70(game, a0, a1);
}

GT_FUNCTION(0x08A05194u, func_08A05194, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A60(game, a0, a1);
}

GT_FUNCTION(0x08A0519Cu, func_08A0519C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A60(game, a0, a1);
}

// 0x08A05214 (a0 = object): nothing when the +0xB4 member is null. Otherwise 0x089DA5C0(a0, sp) must answer, and the
// 0x08A051A4 and 0x08A04F44 float blocks are blended by the float 0x089DA5C0 left at sp(+0): scaled = (1 - t) * first +
// t * second, stored at sp+0x90..0x9C with -1 at sp+0xA0. The +0x7C mode then picks the path: 0 calls the +0xB4 object's
// vtable slot 0x3C with the 0x08A0F8C8 answer and sp+0x90; 1 and 2 first run two more vtable calls (slot 0x38 into
// sp+0x50 / sp+0x10, slot 0x3C last) with the blended floats added (1) or multiplied (2) into sp+0x70 / sp+0x30 and -1
// after them; any other mode answers 2. v0 is the last call's.
GT_FUNCTION(0x08A05214u, func_08A05214, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xE0u);
    if (word(game, self + 0xB4u) == 0u) {
        return 0u;
    }
    if (func_089DA5C0(game, self, frame.at(0u)) == 0u) {
        return 0u;
    }
    const u32 first_block = func_08A051A4(game, self);
    const float blend = 1.0f - float_at(game, frame.at(0u));
    float alpha = hot::psp_mul(blend, float_at(game, first_block + 0xCu));
    float x = hot::psp_mul(blend, float_at(game, first_block));
    float y = hot::psp_mul(blend, float_at(game, first_block + 4u));
    float z = hot::psp_mul(blend, float_at(game, first_block + 8u));

    const u32 second_block = func_08A04F44(game, self);
    const float weight = float_at(game, frame.at(0u));
    alpha = alpha + hot::psp_mul(weight, float_at(game, second_block + 0xCu));
    x = x + hot::psp_mul(weight, float_at(game, second_block));
    y = y + hot::psp_mul(weight, float_at(game, second_block + 4u));
    z = z + hot::psp_mul(weight, float_at(game, second_block + 8u));

    put_float(game, frame.at(0x90u), x);
    put_float(game, frame.at(0x94u), y);
    put_float(game, frame.at(0x98u), z);
    put_float(game, frame.at(0x9Cu), alpha);
    put(game, frame.at(0xA0u), 0xFFFFFFFFu);

    const u32 mode = word(game, self + 0x7Cu);
    if (mode == 1u) {
        const u32 object = word(game, self + 0xB4u);
        const u32 last_target = word(game, word(game, object) + 0x3Cu);
        const u32 first_answer = func_08A0F8C8(game, self);
        const u32 second_object = word(game, self + 0xB4u);
        const u32 filler_target = word(game, word(game, second_object) + 0x38u);
        const u32 second_answer = func_08A0F8C8(game, self);
        call_pointer(game, filler_target, {frame.at(0x50u), second_object, second_answer});
        put_float(game, frame.at(0x70u), float_at(game, frame.at(0x50u)) + float_at(game, frame.at(0x90u)));
        put_float(game, frame.at(0x74u), float_at(game, frame.at(0x54u)) + float_at(game, frame.at(0x94u)));
        put_float(game, frame.at(0x78u), float_at(game, frame.at(0x58u)) + float_at(game, frame.at(0x98u)));
        put_float(game, frame.at(0x7Cu), float_at(game, frame.at(0x5Cu)) + float_at(game, frame.at(0x9Cu)));
        put(game, frame.at(0x80u), 0xFFFFFFFFu);
        return call_pointer(game, last_target, {second_object, first_answer, frame.at(0x70u)}).v0;
    }
    if (mode == 2u) {
        const u32 object = word(game, self + 0xB4u);
        const u32 last_target = word(game, word(game, object) + 0x3Cu);
        const u32 first_answer = func_08A0F8C8(game, self);
        const u32 second_object = word(game, self + 0xB4u);
        const u32 filler_target = word(game, word(game, second_object) + 0x38u);
        const u32 second_answer = func_08A0F8C8(game, self);
        call_pointer(game, filler_target, {frame.at(0x10u), second_object, second_answer});
        put_float(game, frame.at(0x30u), hot::psp_mul(float_at(game, frame.at(0x10u)), float_at(game, frame.at(0x90u))));
        put_float(game, frame.at(0x34u), hot::psp_mul(float_at(game, frame.at(0x14u)), float_at(game, frame.at(0x94u))));
        put_float(game, frame.at(0x38u), hot::psp_mul(float_at(game, frame.at(0x18u)), float_at(game, frame.at(0x98u))));
        put_float(game, frame.at(0x3Cu), hot::psp_mul(float_at(game, frame.at(0x1Cu)), float_at(game, frame.at(0x9Cu))));
        put(game, frame.at(0x40u), 0xFFFFFFFFu);
        return call_pointer(game, last_target, {second_object, first_answer, frame.at(0x30u)}).v0;
    }
    if (mode == 0u) {
        const u32 object = word(game, self + 0xB4u);
        const u32 target = word(game, word(game, object) + 0x3Cu);
        const u32 answer = func_08A0F8C8(game, self);
        return call_pointer(game, target, {object, answer, frame.at(0x90u)}).v0;
    }
    return 2u;
}

// func_08A057F0(this): vtables 0x08CC7188 / +0x38 0x08CC738C, func_08BE5C58(the array +0xA8, its end +0xAC, &local), the array's 32-byte records freed
// (func_08A5BC54(array, bytes, 4)) when set, func_089D8D30(this), then func_08A5BC54(this, 184, 4).
GT_FUNCTION(0x08A057F0u, func_08A057F0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC71A0u);
    put(game, self + 56u, 0x08CC738Cu);
    Frame frame(game, 0x20u);
    (void)func_08BE5C58(game, word(game, self + 168u), word(game, self + 172u), frame.at(0u));
    const u32 array = word(game, self + 168u);
    if (array != 0u) (void)func_08A5BC54(game, array);
    (void)func_089D8D30(game, self);
    (void)func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A05884u, func_08A05884, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC71A0u);
    put(game, self + 0x38u, 0x08CC738Cu);
    func_08BE5C58(game, word(game, self + 0xA8u), word(game, self + 0xA8u + 4u), frame.at(0));
    const u32 begin = word(game, self + 0xA8u);
    if (begin != 0u) func_08A5BC54(game, begin);
    return func_089D8D30(game, self);
}

// 0x08A05908 (a0 = the object, a destructor): vtable 0x08CC71A0 at +0 and 0x08CC738C at +0x38; the 0x20-byte-element
// range at +0xA8 (end +0xAC, limit +0xB0) destroyed through func_08BE5C58(begin, end, sp) and its storage released by
// func_08A5BC54(begin, (limit - begin) rounded down to 0x20, 4) when begin is non-null; func_089D8D30(self) ends it.
GT_FUNCTION(0x08A05908u, func_08A05908, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC71A0u);
    put(game, self + 0x38u, 0x08CC738Cu);
    const u32 range = self + 0xA8u;  // s0 in the asm: begin at +0, end at +4, limit at +8
    const u32 begin = word(game, range);
    const u32 end = word(game, range + 4u);
    func_08BE5C58(game, begin, end, frame.at(0u));
    if (begin != 0u) {
        func_08A5BC54(game, begin);
    }
    return func_089D8D30(game, self);
}

GT_FUNCTION(0x08A05BD4u, func_08A05BD4, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D77038u + 0x8u);
    func_08BE9B60(game, 0x08D77038u, argument_value);
}

GT_FUNCTION(0x08A05BE4u, func_08A05BE4, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D77050u + 0x8u);
    func_08BE9B60(game, 0x08D77050u, argument_value);
}

GT_FUNCTION(0x08A05C34u, func_08A05C34, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C10DE0(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x08A05C78u, func_08A05C78, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C10DE0(game);
    }
    func_08A05AB0(game, object);
}

GT_FUNCTION(0x08A05C98u, func_08A05C98, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08C10E60(game);
    }
    result = record;
    if (word(game, record + 0x14u) == 0u) return func_089D8EB8(game, self);
    return result;
}

GT_FUNCTION(0x08A05CD8u, func_08A05CD8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C10E60(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x08A05D1Cu, func_08A05D1C, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C10E60(game);
    }
    func_08A0598C(game, object);
}

// Propagates a source payload into the slot at index (and adjacent slots in its group).
// self is the owning object, index selects the slot, source is the payload to copy.
GT_FUNCTION(0x08A060F4u, func_08A060F4, Word, (Game &game, u32 self, u32 index, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 table = self + 0xA8u;
    const u32 stride = index * 0x60u;
    u32 base = word(game, table);
    u32 payload = base + stride + 0x40u;
    if (source != payload) {
        func_089641C4(game, payload, source);
        put(game, payload + 0x10u, word(game, source + 0x10u));
        base = word(game, table);
    }
    if (word(game, stride + base + 8u) == 1u) {
        const s32 previous = static_cast<s32>(index - 1u);
        if (previous >= 0) {
            const u32 element = base + static_cast<u32>(previous) * 0x60u;
            if (word(game, element + 8u) == 0u) {
                payload = element + 0x40u;
                if (source != payload) {
                    func_089641C4(game, payload, source);
                    put(game, payload + 0x10u, word(game, source + 0x10u));
                }
            }
        }
    }
    base = word(game, table);
    if (word(game, stride + base + 8u) != 0u) return 0xAAAA0000u;
    const u32 count = static_cast<u32>(static_cast<s32>(word(game, table + 4u) - base) >> 5) * 0xAAAAAAABu;
    const s32 next = static_cast<s32>(index + 1u);
    if (!(next < static_cast<s32>(count))) return 0xAAAAAAABu;
    const u32 next_element = base + static_cast<u32>(next) * 0x60u;
    if (word(game, next_element + 8u) != 1u) return 1u;
    payload = next_element + 0x40u;
    if (source == payload) return 1u;
    const u32 copied = func_089641C4(game, payload, source);
    put(game, payload + 0x10u, word(game, source + 0x10u));
    return copied;
}

// Passes element a1 (96 bytes) of the array at +0xA8 to 08C111CC; nothing for a negative index.
GT_FUNCTION(0x08A06418u, func_08A06418, Word, (Game &game, u32 self, u32 index)) {
    const u32 offset = index * 96u;
    if (static_cast<s32>(index) < 0) return self;
    return func_08C111CC(game, self + 0xA8u, word(game, self + 0xA8u) + offset);
}

// func_08A06444(this, const source *other): func_089D8974(this, other), then the list +0xA8 copied from the
// other's (func_08C11318).
GT_FUNCTION(0x08A06444u, func_08A06444, Void, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089D8974(game, self, other);
    }
    if (other == 0u || self + 168u == other + 168u) return;
    func_08C11318(game, self + 168u, other + 168u);
}

// 0x08A064A0: constructor — a vtable, an 8-byte allocation stored three times, a stack object built by two callees and then
// handed on; v0 ends as the field at +0xA8.
GT_FUNCTION(0x08A064A0u, func_08A064A0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x90u);
    const u32 temp = frame.at(0x10u);
    func_089D8E2C(game, self);
    put(game, self, 0x08CC71A0u);
    put(game, self + 0x38u, 0x08CC738Cu);
    put(game, self + 0xA8u, 0u);
    put(game, self + 0xA8u + 0x4u, 0u);
    put(game, self + 0xA8u + 0x8u, 0u);
    const u32 block = func_08A5BC20(game, 0u, 4u);
    put(game, self + 0xA8u, block);
    put(game, self + 0xA8u + 0x4u, block);
    put(game, self + 0xA8u + 0x8u, block);
    func_089D76A8(game, temp);
    put(game, frame.at(0x60u), 0xFFFFFFFFu);
    put(game, frame.at(0x40u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x50u), 1.0f);
    put(game, frame.at(0x10u), 0x08CCFF88u);
    put_float(game, frame.at(0x3Cu), 1.0f);
    put_float(game, frame.at(0x38u), 1.0f);
    put_float(game, frame.at(0x34u), 1.0f);
    put_float(game, frame.at(0x30u), 1.0f);
    put_float(game, frame.at(0x5Cu), 1.0f);
    put_float(game, frame.at(0x58u), 1.0f);
    put_float(game, frame.at(0x54u), 1.0f);
    func_08BE78E8(game, block, 0u, temp);
    put(game, frame.at(0x10u), 0x08CCFF88u);
    func_089D6684(game, temp);
    put(game, self + 0xA8u + 0x4u, word(game, self + 0xA8u));
    put(game, self + 0xB4u, 0u);
    return word(game, self + 0xA8u);
}

GT_FUNCTION(0x08A066A0u, func_08A066A0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0xB8u, 0x4u);
    func_08A065A0(game, object);
    put(game, frame.at(0u), object);
    func_089D8A60(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A066F0u, func_08A066F0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A066A0(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// 0x08A06BF8 (a0 = object, a1 = pointer to a source): a 0x34-byte record at sp+4 (vtable 0x08CCE190, a static head,
// -1, four 1.0 floats and a pointer to sp+0x20) goes to the source's virtual +8; the head is released and 0x08A05490
// runs on the object with the record. v0 = that call's.
GT_FUNCTION(0x08A06BF8u, func_08A06BF8, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x60u);
    const u32 record = frame.at(0x20u);
    put(game, frame.at(4u), 0x08CCE190u);
    put(game, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), record);
    put_float(game, frame.at(0x20u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    call_pointer(game, word(game, word(game, source) + 8u), {source, frame.at(4u)});
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    put(game, frame.at(4u), 0x08CCD990u);
    if (head != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, head);
    }
    return func_08A05490(game, self, record);
}

GT_FUNCTION(0x08A06E14u, func_08A06E14, Word, (Game &game)) {
    return word(game, 0x08CF5E44u);
}

GT_FUNCTION(0x08A06E20u, func_08A06E20, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5E44u, answer);
    return result;
}

GT_FUNCTION(0x08A06E44u, func_08A06E44, Word, (Game &game)) {
    put(game, 0x08CF5E44u, 0u);
    return ((0x08CF5E44u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A06E50u, func_08A06E50, Word, (Game &game)) {
    return func_08A06E14(game);
}

GT_FUNCTION(0x08A06E58u, func_08A06E58, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// func_08A06E94 / func_08A06EC8(this): the item accessor / the count of the vector at +0x10C.
GT_FUNCTION(0x08A06E94u, func_08A06E94, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089F9B54(game, a0 + 0x10Cu, a1);
}

// Virtual call through slot +0x1B0 with a zero argument.
GT_FUNCTION(0x08A06EACu, func_08A06EAC, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x1B0u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0, 0u}).v0;
}

GT_FUNCTION(0x08A06EC0u, func_08A06EC0, Word, (Game &, u32 self)) {
    return self + 268u;
}

GT_FUNCTION(0x08A06EC8u, func_08A06EC8, Word, (Game &game, u32 a0)) {
    return func_089FA8A0(game, a0 + 0x10Cu);
}

GT_FUNCTION(0x08A06ED0u, func_08A06ED0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FB168(game, a0 + 0x10Cu, a1);
}

GT_FUNCTION(0x08A06F7Cu, func_08A06F7C, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089FB570(game, self + 0x10Cu, a1);
    }
    return func_08A06ED8(game, self);
}

GT_FUNCTION(0x08A06FA8u, func_08A06FA8, Word, (Game &, u32 a0)) {
    return a0 + 0xE8u;
}

GT_FUNCTION(0x08A06FB0u, func_08A06FB0, Word, (Game &, u32 a0)) {
    return a0 + 0xF4u;
}

// Member addresses: func_08A06FB8 / func_08A06FB0 / func_08A06FA8(this) -> this + 0x100 / 0xF4 / 0xE8;
GT_FUNCTION(0x08A06FB8u, func_08A06FB8, Word, (Game &, u32 a0)) {
    return a0 + 0x100u;
}

// With command == 1 and value == 0xFFFF: registers seventeen name/constant table entries (a word pair copied out of each
// source pair into a stack slot, then one four-argument call per entry). On the two early exits the result is the constant
// the guard compared, else the last call's result.
GT_FUNCTION(0x08A06FC0u, func_08A06FC0, Word, (Game &game, u32 command, u32 value)) {
    if (command != 1u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;

    Frame frame(game, 0xA0u);
    func_08B2095C(game, 0x08CF5F5Cu, 0x08C8DDACu, 3u);
    func_08A92114(game, 0x08CF5E30u, 0x08CA8F54u, 0x1B0u, 0x08A06E20u, 0x08A09268u, 0x08A06E44u);
    func_0897D534(game, 0x08CF5E20u, 0x08CA8F54u, 0x08A09510u, 0x08A08F38u);

    struct Entry {
        u32 source;  // the word pair copied to the stack slot
        u32 slot;    // frame offset of that slot (two words)
        u32 name;    // first argument of the registration call
        u32 key;     // second argument of the registration call
    };
    static constexpr Entry kEntries[] = {
        {0x08C8DE50u, 0x80u, 0x08CF5F4Cu, 0x08CA8F60u}, {0x08C8DE48u, 0x78u, 0x08CF5F3Cu, 0x08CA8F70u},
        {0x08C8DE40u, 0x70u, 0x08CF5F2Cu, 0x08CA8F7Cu}, {0x08C8DE38u, 0x68u, 0x08CF5F1Cu, 0x08CA8F88u},
        {0x08C8DE30u, 0x60u, 0x08CF5F0Cu, 0x08CA8F98u}, {0x08C8DE28u, 0x58u, 0x08CF5EFCu, 0x08CA8FA0u},
        {0x08C8DE20u, 0x50u, 0x08CF5EECu, 0x08CA8FA8u}, {0x08C8DE18u, 0x48u, 0x08CF5EDCu, 0x08CA8FB0u},
        {0x08C8DE10u, 0x40u, 0x08CF5ECCu, 0x08CA8FC0u}, {0x08C8DE08u, 0x38u, 0x08CF5EBCu, 0x08CA8FD0u},
        {0x08C8DE00u, 0x30u, 0x08CF5EACu, 0x08CA8FE8u}, {0x08C8DDF8u, 0x28u, 0x08CF5E9Cu, 0x08CA9004u},
        {0x08C8DDF0u, 0x20u, 0x08CF5E8Cu, 0x08CA9014u}, {0x08C8DDE8u, 0x18u, 0x08CF5E7Cu, 0x08CA902Cu},
        {0x08C8DDE0u, 0x10u, 0x08CF5E6Cu, 0x08CA9044u}, {0x08C8DDD8u, 0x08u, 0x08CF5E5Cu, 0x08CA9060u},
        {0x08C8DDD0u, 0x00u, 0x08CF5E4Cu, 0x08CA9078u},
    };
    u32 result = 0u;
    for (const Entry &entry : kEntries) {
        put(game, frame.at(entry.slot), word(game, entry.source));
        put(game, frame.at(entry.slot + 4u), word(game, entry.source + 4u));
        result = func_08C12044(game, entry.name, entry.key, frame.at(entry.slot));
    }
    return result;
}

// The float at +0xC of element a1 (clamped to the list) of the list at +0x10C.
GT_FUNCTION(0x08A0758Cu, func_08A0758C, Float, (Game &game, u32 a0, s32 requested)) {
    const u32 list = a0 + 0x10Cu;
    Frame frame(game, 0x10u);
    const s32 count = static_cast<s32>(func_089FA8A0(game, list));
    s32 index = requested > 0 ? requested : 0;
    if (!(index < count)) index = count - 1;
    const u32 element = func_089F9B54(game, list, static_cast<u32>(index));
    return float_at(game, element + 0xCu);
}

GT_FUNCTION(0x08A07660u, func_08A07660, Word, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        const u32 target = self + 0x180u;
        if (target != source) {
            func_089641C4(game, target, source);
            put(game, target + 0x10u, word(game, source + 0x10u));
        }
    }
    return func_08A0761C(game, self);
}

// func_08A07E28(self, obj): func_08A07B70(self), func_089A8C24(obj), the virtual slot 0x110 of obj (obj, (self[0x1A0] >> 6) & 3), x = func_089A8B68(obj) (f20) and y = func_089A8B80(obj) (f21). With bit 4 of the flags self[0x1A0] and func_089A8BF4(obj) not below 1.0f the virtual slot 0x150 of obj runs. With bit 0x20: func_089ACCA0(obj, self + 0xE8, self + 0xF4, self + 0x100, 0; f12 = x, f13 = y).
// Otherwise m = func_08A06EC8(self): m == 1 runs the slot 0x108 of obj with (obj, func_08A06E94(self, 0)) and then func_089A9654(obj, 0, 0; x, y, self[0x11C]) when bit 0x20 is set, or |self[0x11C]| is not below 0x34000000, or |func_089A8B20(obj)[4]| / [0xC] is not below it (with the self[0x11C] re-read), otherwise func_08A073E0(self, obj); any other m runs func_08A06EC8(self) again and, when that answers 4, copies func_08A06E94(self, k) into the four records sp + 0x10 * k (func_0896418C) and runs func_089A9654(obj, 0, sp; x, y, self[0x11C]).
// At the end (self[0x1A0] re-read): bit 4 with func_089A8BF4(obj) not below 1.0f runs the slot 0x154 of obj, the slot 0x114 runs and func_08A07CE0(self, obj) ends: v0 = its result.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `bool draw = bit20 || epsilon <= std::fabs(f14);`; `if (!draw) {`; `if (epsilon <= std::fabs(float_at(rt, entry + 4u)) || epsilon <= std::fabs(float_at(rt, entry + 0xCu))) {`; `if (draw) (void)call_setf(rt, ctx, 0x089A9654u, {obj, 0u, 0u}, {x, y, f14_draw});`; `if (call_set(rt, ctx, 0x08A06EC8u, {self}) == 4u) {`
GT_FUNCTION(0x08A07E28u, func_08A07E28, Word, (Game &game, u32 self, u32 obj)) {
    Frame frame(game, 0x60u);
    func_08A07B70(game, self, obj);
    func_089A8C24(game, obj);
    const u32 slot110 = word(game, word(game, obj) + 0x110u);
    const u32 mode = word(game, self + 0x1A0u);
    call_address(game, slot110, {obj, (mode >> 6u) & 3u});
    const float x = func_089A8B68(game, obj);
    const float y = func_089A8B80(game, obj);
    u32 flags = word(game, self + 0x1A0u);
    const float one = 1.0f;
    if ((flags & 4u) != 0u) {
        if (!(func_089A8BF4(game, obj) < one)) (void)call_address(game, word(game, word(game, obj) + 0x150u), {obj});
        flags = word(game, self + 0x1A0u);
    }
    u32 after;
    if ((flags & 0x20u) != 0u) {
        func_089ACCA0(game, obj, self + 0xE8u, self + 0xF4u, self + 0x100u, 0u, x, y);
        after = word(game, self + 0x1A0u);
    } else if (func_08A06EC8(game, self) == 1u) {
        const u32 slot108 = word(game, word(game, obj) + 0x108u);  // the delay slot of the next jal
        const u32 record = func_08A06E94(game, self, 0u);
        call_address(game, slot108, {obj, record});
        const bool bit20 = (word(game, self + 0x1A0u) & 0x20u) != 0u;
        const float f14 = float_at(game, self + 0x11Cu);
        const float epsilon = std::bit_cast<float>(0x34000000u);
        bool draw = bit20 || epsilon <= std::fabs(f14);
        float f14_draw = f14;
        if (!draw) {
            const u32 entry = func_089A8B20(game, obj);
            if (epsilon <= std::fabs(float_at(game, entry + 4u)) || epsilon <= std::fabs(float_at(game, entry + 0xCu))) {
                draw = true;
                f14_draw = float_at(game, self + 0x11Cu);
            } else {
                func_08A073E0(game, self, obj);
            }
        }
        if (draw) (void)func_089A9654(game, obj, 0u, 0u, x, y, f14_draw);
        after = word(game, self + 0x1A0u);
    } else {
        if (func_08A06EC8(game, self) == 4u) {
            for (u32 k = 0u; k != 4u; ++k) {
                const u32 record = func_08A06E94(game, self, k);
                func_0896418C(game, frame.at(0x10u * k), record);
            }
            func_089A9654(game, obj, 0u, frame.at(0u), x, y, float_at(game, self + 0x11Cu));
        }
        after = word(game, self + 0x1A0u);
    }
    if ((after & 4u) != 0u) {
        if (!(func_089A8BF4(game, obj) < one)) (void)call_address(game, word(game, word(game, obj) + 0x154u), {obj});
    }
    call_address(game, word(game, word(game, obj) + 0x114u), {obj});
    return func_08A07CE0(game, self, obj);
}

} // namespace gt::game
