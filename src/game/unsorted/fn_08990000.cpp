// Functions from 08990000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0899000Cu, func_0899000C, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    constexpr u32 kEmptyStringChars = 0x08D74FDCu;
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    const u32 flags = word(game, self + 0xE0u);
    const u32 saved_bit = (flags >> 14) & 1u;
    put(game, self + 0xE0u, flags & ~(1u << 14));
    put(game, self + 0x220u, 0u);
    put(game, self + 0x224u, 0u);
    put(game, self + 0x4A8u, 0u);
    put(game, self + 0x4ACu, 0u);
    put(game, self + 0x4B0u, 0u);
    put(game, self + 0x4B4u, 1u);
    put(game, self + 0x4B8u, 0u);
    put(game, self + 0x4BCu, 0u);
    put8(game, self + 0x4C0u, 0u);
    put8(game, self + 0x1F4u, 1u);
    put8(game, self + 0x168u, 0u);
    put(game, self + 0x16Cu, 0u);
    put8(game, self + 0x166u, 1u);
    put(game, self + 0x120u, 1u);
    put(game, self + 0xE0u, word(game, self + 0xE0u) | 0x00040000u);
    u32 slot = self + 0x228u;
    for (u32 index = 0u; index < 0x80u; ++index, slot += 4u) {
        put(game, frame.at(4u), kEmptyStringChars);
        func_08B855E0(game, slot, frame.at(4u));
        const u32 chars = word(game, frame.at(4u));
        if (chars - 0xCu != kEmptyStringRep) {
            answer = func_08B60804(game, chars - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(answer) <= 0) {
                func_08B8542C(game, chars - 0xCu);
            }
        }
    }
    const u32 final_flags = (word(game, self + 0xE0u) & ~(1u << 14)) | (saved_bit << 14);
    put(game, self + 0xE0u, final_flags);
}

GT_FUNCTION(0x08990144u, MTextBoxFace_clear, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_0898E170(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_0899000C(game, object);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Registers the text box face's script callbacks and replaces the object's stored text handle.
GT_FUNCTION(0x08990190u, func_08990190, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(4u);
    const u32 virtual_target = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, slot, 0x08CA3CB8u, frame.at(1u));
    call_address(game, virtual_target, {self, slot});
    const u32 data = word(game, frame.at(4u));
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    const u32 handle = func_08994F90(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x089910CCu);
    func_08B87108(game, self, 0x08CA3D1Cu, 0x08990144u);
    func_08B87108(game, self, 0x08CA3D24u, 0x0898E358u);
    func_08B878E8(game, self, 0x08CA3D2Cu, 0x0898E41Cu, 0x0898E2F4u);
    func_08B878E8(game, self, 0x08CA3D34u, 0x0898E480u, 0x0898E480u);
    func_08B878E8(game, self, 0x08CA3D3Cu, 0x0898E594u, 0x0898E594u);
    func_08B878E8(game, self, 0x08CA3D44u, 0x089905CCu, 0x089905CCu);
    func_08B878E8(game, self, 0x08CA3D4Cu, 0x0898E6A4u, 0x0898E6A4u);
    func_08B878E8(game, self, 0x08CA3D5Cu, 0x0898E7B0u, 0x0898E7B0u);
    func_08B878E8(game, self, 0x08CA3D70u, 0x0898E8B8u, 0x0898E8B8u);
    func_08B878E8(game, self, 0x08CA3D84u, 0x0898E9C0u, 0x0898E9C0u);
    func_08B878E8(game, self, 0x08CA3D90u, 0x0898EAC8u, 0x0898EAC8u);
    func_08B878E8(game, self, 0x08CA3D9Cu, 0x0898EBD0u, 0x0898EBD0u);
    func_08B878E8(game, self, 0x08CA3DA8u, 0x0898ECCCu, 0x0898ECCCu);
    func_08B878E8(game, self, 0x08CA3DB0u, 0x0898EDC8u, 0x0898EDC8u);
    func_08B878E8(game, self, 0x08CA3DB8u, 0x0898EF54u, 0x0898EF54u);
    func_08B878E8(game, self, 0x08CA3DC0u, 0x0898F064u, 0x0898F064u);
    func_08B878E8(game, self, 0x08CA3DD4u, 0x0898F168u, 0x0898F168u);
    func_08B878E8(game, self, 0x08CA3DE8u, 0x0898F26Cu, 0x0898F26Cu);
    func_08B878E8(game, self, 0x08CA3DF8u, 0x0898F360u, 0x0898F360u);
    func_08B878E8(game, self, 0x08CA3E08u, 0x0898F454u, 0x0898F454u);
    func_08B878E8(game, self, 0x08CA3E10u, 0x0898F54Cu, 0x0898F54Cu);
    func_08B878E8(game, self, 0x08CA3E18u, 0x0898F644u, 0x0898F644u);
    func_08B878E8(game, self, 0x08CA3E28u, 0x0898F738u, 0x0898F738u);
    func_08B878E8(game, self, 0x08CA3E38u, 0x0898F85Cu, 0x0898F85Cu);
    func_08B878E8(game, self, 0x08CA3E48u, 0x0898F95Cu, 0x0898F95Cu);
    func_08B878E8(game, self, 0x08CA3E58u, 0x0898FA50u, 0x0898FA50u);
    func_08B878E8(game, self, 0x08CA3E68u, 0x0898FB74u, 0x0898FB74u);
    func_08B878E8(game, self, 0x08CA3E78u, 0x0898FC74u, 0x0898FC74u);
    func_08B878E8(game, self, 0x08CA3E84u, 0x0898FD68u, 0x0898FD68u);
    func_08B878E8(game, self, 0x08CA3E94u, 0x0898FE70u, 0x0898FE70u);
    return func_08B87108(game, self, 0x08CA3EA0u, 0x0898E210u);
}

GT_FUNCTION(0x089909FCu, func_089909FC, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BF08A8(game);
    }
    func_089908D8(game, object);
}

// Takes the reader's count and the object `other`, adds up the signed bytes at self+0x428 along the cursor into self+0x4A8, splits the
// measured value of self into whole steps (+0x4AC) and remainder (+0x4B0), then updates according to the mode at +0x4B4.
GT_FUNCTION(0x08990D6Cu, func_08990D6C, Word, (Game &game, u32 self, u32 other)) {
    constexpr u32 game_global = 0x08CF68E8u;
    Frame frame(game, 0x40u);
    const u32 count = func_08990A1C(game, self);
    func_089AD4B8(game, other);
    func_08983F74(game, self + 0x130u, other);
    u32 cursor = word(game, self + 0x220u);
    u32 total = 0u;
    put(game, frame.at(0u), cursor);
    if (cursor != word(game, self + 0x224u)) {
        do {
            total += static_cast<u32>(s8_at(game, cursor + self + 0x428u));
            func_0898D9E8(game, self, frame.at(0u), 0x80u, 1u);
            cursor = word(game, frame.at(0u));
        } while (cursor != word(game, self + 0x224u));
    }
    put(game, self + 0x4A8u, total);
    func_0896A35C(game, self, 0u, 0u, 0u, frame.at(0u));
    u32 global = word(game, game_global);
    const float divisor = psp_mul(float_at(game, global + 0x68u) + 14.0f, float_at(game, global + 0x24u));
    put(game, self + 0x4ACu, truncated_word(float_at(game, frame.at(0u)) / divisor));
    func_0896A35C(game, self, 0u, 0u, 0u, frame.at(0u));
    global = word(game, game_global);
    const float steps = static_cast<float>(s32_at(game, self + 0x4ACu));
    const u32 mode = word(game, self + 0x4B4u);
    const float factor = psp_mul(float_at(game, global + 0x68u) + 14.0f, float_at(game, global + 0x24u));
    put_float(game, self + 0x4B0u, float_at(game, frame.at(0u)) - psp_mul(steps, factor));
    if (mode == 0u) {
        func_0898DDB8(game, self);
    } else if (mode == 1u) {
        const u32 flag = u8_at(game, self + 0x4C0u);
        put_float(game, self + 0x4B8u, float_at(game, self + 0x4B8u) + static_cast<float>(static_cast<s32>(count)));
        if (flag != 0u) put(game, self + 0x4BCu, count + word(game, self + 0x4BCu));
        func_0896A35C(game, self, 0u, 0u, 0u, frame.at(0u));
        func_0898DC1C(game, self, float_at(game, frame.at(0u)));
    }
    func_08983440(game, self + 0x130u);
    return func_089A8EB0(game, other);
}

// 0x08990F2C (a0 = this): base 0x08994FD4, vtable 0x08CCC840, +0x38 = 0x08CCCA9C, 0x08A399C0(this+0x12C, 0x08CF6ED8),
// 0x08984824(this+0x130), the 0x80-entry table of 0x08D74FDC at +0x228, the flags at +0x4A8..+0x4C0 and +0x130-relative
// ones, and bit 0x40000 set in word(this+0xE0). v0 = 1.
GT_FUNCTION(0x08990F2Cu, func_08990F2C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08994FD4(game, self);
    put(game, self, 0x08CCC840u);
    put(game, self + 0x38u, 0x08CCCA9Cu);
    func_08A399C0(game, self + 0x12Cu, 0x08CF6ED8u);
    const u32 inner = self + 0x130u;
    func_08984824(game, inner);
    put(game, self + 0x220u, 0u);
    put(game, self + 0x224u, 0u);
    for (u32 i = 0u; i < 0x80u; ++i) put(game, self + 0x228u + i * 4u, 0x08D74FD0u + 0xCu);
    put(game, self + 0x4A8u, 0u);
    put(game, self + 0x4ACu, 0u);
    put(game, self + 0x4B0u, 0u);
    put(game, self + 0x4B4u, 1u);
    put(game, self + 0x4B8u, 0u);
    put(game, self + 0x4BCu, 0u);
    put8(game, self + 0x4C0u, 0u);
    put8(game, inner + 0xC4u, 1u);
    put8(game, inner + 0x38u, 0u);
    put(game, inner + 0x3Cu, 0u);
    put8(game, inner + 0x36u, 1u);
    const u32 flags = word(game, self + 0xE0u) | 0x00040000u;
    put(game, self + 0x120u, 1u);
    put(game, self + 0xE0u, flags);
    return 1u;
}

// func_089910CC(this): allocates a 1232-byte object (func_08A5BC20(1232, 4)), constructs it (func_08990FFC), wraps
// it in a local holder (func_0899537C), hands the holder's pointer to this (func_08A5BAD8) unless this is the
// local itself, then releases the local (func_08A5B9EC).
GT_FUNCTION(0x089910CCu, func_089910CC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(4u);
    const u32 object = func_08A5BC20(game, 1232u, 4u);
    (void)func_08990FFC(game, object);
    put(game, frame.at(0u), object);
    (void)func_0899537C(game, holder, frame.at(0u));
    if (self != holder) (void)gt_core_holder_reset(game, self, word(game, holder));
    (void)gt_core_holder_destroy(game, holder);
}

GT_FUNCTION(0x089915F0u, func_089915F0, Word, (Game &game)) {
    return word(game, 0x08CF4390u);
}

GT_FUNCTION(0x089915FCu, func_089915FC, Word, (Game &game)) {
    return func_089915F0(game);
}

GT_FUNCTION(0x08991604u, func_08991604, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4390u, answer);
    return result;
}

GT_FUNCTION(0x08991628u, func_08991628, Word, (Game &game)) {
    put(game, 0x08CF4390u, 0u);
    return ((0x08CF4390u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899166Cu, func_0899166C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, self);
        put(game, self, 0x08CCC620u);
    }
    put8(game, self + 0x18u, 0u);
    put(game, self + 0x14u, 0u);
}

// Adds 1/60 to the timer unless it is stopped.
GT_FUNCTION(0x089916A4u, func_089916A4, Void, (Game &game, u32 self)) {
    const u32 stopped = u8_at(game, self + 0x18u);
    if (stopped == 0u) put_float(game, self + 0x14u, float_at(game, self + 0x14u) + std::bit_cast<float>(0x3C888889u));
}

GT_FUNCTION(0x089916D0u, func_089916D0, Void, (Game &game, u32 self)) {
    put8(game, self + 24u, 0u);
}

// Sets the flag at +0x18 and clears +0x14.
GT_FUNCTION(0x089916D8u, func_089916D8, Word, (Game &game, u32 object)) {
    put8(game, object + 0x18u, 1u);
    put(game, object + 0x14u, 0u);
    return 1u;
}

GT_FUNCTION(0x089916E8u, func_089916E8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF437Cu, 0x08CA3F64u, 0x1Cu, 0x08991604u, 0x0899185Cu, 0x08991628u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08991744u, func_08991744, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_0899166C(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08991868u, func_08991868, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08991870u, func_08991870, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08991878u, func_08991878, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08991880u, func_08991880, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08991888u, func_08991888, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_089915FC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

// 0x089919A0: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x089919A0u, func_089919A0, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_089918F4(game, self, handle);
}

// 0x089919E0: byte-identical body to 0x089919A0.
GT_FUNCTION(0x089919E0u, func_089919E0, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_089918F4(game, self, handle);
}

GT_FUNCTION(0x08991A20u, func_08991A20, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 4u);
    func_0899166C(game, object);
    put(game, block, object);
    return func_08A76AB4(game, out, block);
}

GT_FUNCTION(0x08991A70u, func_08991A70, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCC620u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08991A80u, func_08991A80, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCC620u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08991A90u, func_08991A90, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCC620u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08991ACCu, func_08991ACC, Word, (Game &game)) {
    return word(game, 0x08CF43ACu);
}

GT_FUNCTION(0x08991AD8u, func_08991AD8, Word, (Game &game)) {
    return func_08991ACC(game);
}

GT_FUNCTION(0x08991AE0u, func_08991AE0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF43ACu, answer);
    return result;
}

GT_FUNCTION(0x08991B04u, func_08991B04, Word, (Game &game)) {
    put(game, 0x08CF43ACu, 0u);
    return ((0x08CF43ACu + 0x8000u) & 0xFFFF0000u);
}

// func_08991B98(this): the virtual +0x1B8 of the object at +0x9C when set, then func_08A10C54(this).
GT_FUNCTION(0x08991B98u, func_08991B98, Word, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x9Cu);
    if (object != 0u) {
        Frame frame(game, 0x10u);
        call_address(game, word(game, word(game, object) + 0x1B8u), {object});
    }
    return func_08A10C54(game, self);
}

GT_FUNCTION(0x08991BD8u, func_08991BD8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4398u, 0x08CA3FD4u, 0xA4u, 0x08991AE0u, 0x089922D0u, 0x08991B04u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08991C34u, func_08991C34, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08991AD8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08991D4Cu, func_08991D4C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC94(game, a0, a1);
}

GT_FUNCTION(0x08991D54u, func_08991D54, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC94(game, a0, a1);
}

GT_FUNCTION(0x08991D5Cu, func_08991D5C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC84(game, a0, a1);
}

GT_FUNCTION(0x08991D64u, func_08991D64, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC84(game, a0, a1);
}

GT_FUNCTION(0x08991D6Cu, func_08991D6C, Void, (Game &game, u32 out, u32 source)) {
    func_089FFC94(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08991CA0(game, out, source);
}

// 0x08991DAC: its own selection helper and assign tail.
GT_FUNCTION(0x08991DACu, func_08991DAC, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_089FFC94(game, self, 0x08CF6ED8u);
    }
    return func_08991CA0(game, self, handle);
}

// func_08991DEC(this): virtual +0x198 of each attachment (+0x84, next +0x54), then this's virtual +0x19C.
GT_FUNCTION(0x08991DECu, func_08991DEC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        for (u32 item = word(game, self + 132u); item != 0u; item = word(game, item + 84u))
            call_address(game, word(game, word(game, item) + 0x198u), {item});
    }
    call_address(game, word(game, word(game, self) + 0x19Cu), {self});
}

// 0x08991E44 (a0 = object): releases the chain the object's word at +0x84 heads (each node through the virtual at
// +0x19C of its own vtable, the next one at its +0x54), then asks the object's virtual at +0x1A4 and stores the word at
// +0x10 of the object's +0x78 area when it answered non-zero, the word at (+0x78)+0xC otherwise, into +0x9C.
GT_FUNCTION(0x08991E44u, func_08991E44, Word, (Game &game, u32 self)) {
    const u32 area = self + 0x78u;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, area + 0xCu); node != 0u; node = word(game, node + 0x54u)) {
        const u32 table = word(game, node);
        const u32 release = word(game, table + 0x19Cu);
        low_word_before(game, table); call_address(game, release, {node});
    }
    const u32 asked = call_virtual(game, self, 0x1A4u, {self}).v0;
    const u32 stored = asked != 0u ? word(game, area + 0x10u) : word(game, area + 0xCu);
    put(game, self + 0x9Cu, stored);
    return stored;
}

// func_08991EC4(this, x) -> whether the step is done: with the flag 0x40000 of +0x60, the current child
// (+0x9C) is prepared (virtual +0x1B4 / +0x1B0 by the flag 0x80000, unless its own 0x40000 is set) and
// stepped (virtual +0x1AC); a finished child is closed (+0x1B8) and the next one (+0x50 / +0x54 by this's
// virtual +0x1A4) taken. With no child left, the repeat count +0xA0 against +0x94 restarts it
// (func_08991E44).
GT_FUNCTION(0x08991EC4u, func_08991EC4, Word, (Game &game, u32 self, u32 x)) {
    const u32 flags = word(game, self + 96u);
    if ((flags & 0x40000u) == 0u) return 1u;
    Frame frame(game, 0x10u);
    const auto method = [&](u32 object, u32 offset) { return word(game, word(game, object) + offset); };
    if (u32 child = word(game, self + 156u); child != 0u) {
        if ((word(game, child + 96u) & 0x40000u) == 0u) {
            (void)call_address(game, method(child, (flags & 0x80000u) != 0u ? 436u : 432u), {child});
            child = word(game, self + 156u);
        }
        if (call_address(game, method(child, 428u), {child, x}).v0 != 0u) {
            child = word(game, self + 156u);
            (void)call_address(game, method(child, 440u), {child});
            const u32 forward = call_address(game, method(self, 420u), {self}).v0;
            child = word(game, self + 156u);
            put(game, self + 156u, word(game, child + (forward != 0u ? 80u : 84u)));
        }
        if (word(game, self + 156u) != 0u) {
            return 0u;
        }
    }
    if (const u32 limit = word(game, self + 148u); limit != 0u) {
        const u32 count = word(game, self + 160u) + 1u;
        put(game, self + 160u, count);
        if (!(count < limit)) {
            return 1u;
        }
    }
    (void)func_08991E44(game, self);
    return 0u;
}

// func_08991FE0(this) -> func_08991E44(this), clearing +0xA0 after.
GT_FUNCTION(0x08991FE0u, func_08991FE0, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08991E44(game, self);
    }
    put(game, self + 0xA0u, 0u);
    return result;
}

GT_FUNCTION(0x08992090u, func_08992090, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0xA4u, 4u);
    func_08991B54(game, object);
    put(game, block, object);
    return func_089FFC94(game, out, block);
}

GT_FUNCTION(0x089920E0u, func_089920E0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0xA4u, 0x4u);
    func_08991B54(game, object);
    put(game, frame.at(0u), object);
    func_089FFC94(game, out, frame.at(0u));
}

GT_FUNCTION(0x08992130u, func_08992130, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089920E0(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08992170u, func_08992170, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CCC4F0u);
    put(game, self, 0x08CCC310u);
    return func_089FFD5C(game, self);
}

GT_FUNCTION(0x0899218Cu, func_0899218C, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CCC4F0u);
    put(game, self, 0x08CCC310u);
    return func_089FFD5C(game, self);
}

GT_FUNCTION(0x089921A8u, func_089921A8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CCC310u);
        put(game, self + 0x38u, 0x08CCC4F0u);
        func_089FFD5C(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089922DCu, func_089922DC, Word, (Game &game)) {
    return word(game, 0x08CF43C8u);
}

GT_FUNCTION(0x089922E8u, func_089922E8, Word, (Game &game)) {
    return func_089922DC(game);
}

GT_FUNCTION(0x089922F0u, func_089922F0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF43C8u, answer);
    return result;
}

GT_FUNCTION(0x08992314u, func_08992314, Word, (Game &game)) {
    put(game, 0x08CF43C8u, 0u);
    return ((0x08CF43C8u + 0x8000u) & 0xFFFF0000u);
}

// func_08992320(self, flag): re-lays the children of a panel by the margins of its three anchors (self[0x124], self[0x128] and the neighbours) and finishes with func_08A01C30(self, flag). Nothing but that when func_089673F4(self) answers 0. Otherwise func_08A0D048(self, sp + 8, sp + 0xC, sp + 0x10, sp + 0x14) (four integers: left, right, top, bottom of the frame) and func_0896A35C(self, 0, 0, sp, sp + 4) (the pair (x, y)); f24 = x - (float)sp[0xC], f23 = y - (float)sp[0x14], f22 = (float)sp[8], f21 = (float)sp[0x10]. For the anchor a = self[0x124] (when func_08A00448(self, a) answers non-zero): the pair func_0896B7AC(a, sp + 0x18, sp + 0x1C) and func_08966B20(a, 0, 0, sp + 0x10, sp + 0x14) give w = (float)(sp[0x10] + sp[0x14]) + sp[0x1C] (stored back to sp[0x1C]), and by func_089670A0(a): 3 gives f25 = self[0x138] + w (f27 = 0.0f), other values f27 = self[0x138] + w (f25 = 0.0f); no anchor gives both 0.0f. The anchor b = self[0x128] does the same with func_08966B20(b, sp + 8, sp + 0xC, 0, 0) and func_089670A0(b) == 2: f20 = self[0x134] + (...) else f26 = self[0x134] + (...), with sp[0x18]. func_08A16EA4(sp + 0x20); then for every child c of the list self[0xF4], c = func_08968A38(c) while non-zero, that func_08A00448(self, c) accepts: the rectangle (f12, f13, f14, f15) is (f26 + f22, f24 - f20, f27 + f21, f23 - f25) for the child self[0x120], (f26 + f22, f24 - f20, f21, f23) for self[0x124], (f22, f24, f27 + f21, f23 - f25) for self[0x128] and (f22, f24, f21, f23) for any other, and func_08A17414(sp + 0x20, c; f12 .. f15) runs.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (anchor_a != 0u && call_set(rt, ctx, 0x08A00448u, {self, anchor_a}) != 0u) {`; `if (kind == 3u) {`; `else {`; `if (anchor_b != 0u && call_set(rt, ctx, 0x08A00448u, {self, anchor_b}) != 0u) {`; `if (kind != 2u) {`; `if (child != 0u) {`; `if (child == word(rt, self + 0x120u)) {`; `else if (child == word(rt, self + 0x124u)) {`; `else if (child == word(rt, self + 0x128u)) {`.
GT_FUNCTION(0x08992320u, func_08992320, Void, (Game &game, u32 self, u32 flag)) {
    Frame frame(game, 0x70u);
    if (func_089673F4(game, self) != 0u) {
        func_08A0D048(game, self, frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u));
        func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
        const auto whole = [&](u32 at) { return static_cast<float>(signed_of(word(game, at))); };
        const float f2 = whole(frame.at(0xCu)), f3 = whole(frame.at(0x14u));
        const u32 anchor_a = word(game, self + 0x124u);
        const float f24 = float_at(game, frame.at(0u)) - f2;
        const float f23 = float_at(game, frame.at(4u)) - f3;
        const float f22 = whole(frame.at(8u));
        const float f21 = whole(frame.at(0x10u));
        float f25 = 0.0f, f27 = 0.0f, f20 = 0.0f, f26 = 0.0f;
        if (anchor_a != 0u && func_08A00448(game, self, anchor_a) != 0u) {
            func_0896B7AC(game, word(game, self + 0x124u), frame.at(0x18u), frame.at(0x1Cu));
            func_08966B20(game, word(game, self + 0x124u), 0u, 0u, frame.at(0x10u), frame.at(0x14u));
            const u32 sum = word(game, frame.at(0x10u)) + word(game, frame.at(0x14u));
            float w = static_cast<float>(signed_of(sum)) + float_at(game, frame.at(0x1Cu));
            put_float(game, frame.at(0x1Cu), w);
            const u32 kind = func_089670A0(game, word(game, self + 0x124u));
            const float f1 = float_at(game, self + 0x138u);
            w = float_at(game, frame.at(0x1Cu));
            if (kind == 3u) {
                f27 = 0.0f;
                f25 = f1 + w;
            } else {
                f25 = 0.0f;
                f27 = f1 + w;
            }
        }
        const u32 anchor_b = word(game, self + 0x128u);
        if (anchor_b != 0u && func_08A00448(game, self, anchor_b) != 0u) {
            func_0896B7AC(game, word(game, self + 0x128u), frame.at(0x18u), frame.at(0x1Cu));
            func_08966B20(game, word(game, self + 0x128u), frame.at(8u), frame.at(0xCu), 0u, 0u);
            const u32 sum = word(game, frame.at(8u)) + word(game, frame.at(0xCu));
            float w = static_cast<float>(signed_of(sum)) + float_at(game, frame.at(0x18u));
            put_float(game, frame.at(0x18u), w);
            const u32 kind = func_089670A0(game, word(game, self + 0x128u));
            const float f1 = float_at(game, self + 0x134u);
            w = float_at(game, frame.at(0x18u));
            if (kind != 2u) {
                f20 = 0.0f;
                f26 = f1 + w;
            } else {
                f26 = 0.0f;
                f20 = f1 + w;
            }
        }
        func_08A16EA4(game, frame.at(0x20u));
        u32 child = word(game, self + 0xF4u);
        if (child != 0u) {
            do {
                if (func_08A00448(game, self, child) != 0u) {
                    float r12, r13, r14, r15;
                    if (child == word(game, self + 0x120u)) {
                        r12 = f26 + f22;
                        r13 = f24 - f20;
                        r14 = f27 + f21;
                        r15 = f23 - f25;
                    } else if (child == word(game, self + 0x124u)) {
                        r12 = f26 + f22;
                        r13 = f24 - f20;
                        r14 = f21;
                        r15 = f23;
                    } else if (child == word(game, self + 0x128u)) {
                        r12 = f22;
                        r13 = f24;
                        r14 = f27 + f21;
                        r15 = f23 - f25;
                    } else {
                        r12 = f22;
                        r13 = f24;
                        r14 = f21;
                        r15 = f23;
                    }
                    func_08A17414(game, frame.at(0x20u), child, r12, r13, r14, r15);
                }
                child = func_08968A38(game, child);
            } while (child != 0u);
        }
    }
    func_08A01C30(game, self, flag);
}

GT_FUNCTION(0x0899268Cu, func_0899268C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF43B4u, 0x08CA404Cu, 0x140u, 0x089922F0u, 0x08992F5Cu, 0x08992314u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089926E8u, func_089926E8, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_089922E8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08992800u, func_08992800, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D868(game, a0, a1);
}

GT_FUNCTION(0x08992808u, func_08992808, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D868(game, a0, a1);
}

GT_FUNCTION(0x08992810u, func_08992810, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D858(game, a0, a1);
}

GT_FUNCTION(0x08992818u, func_08992818, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D858(game, a0, a1);
}

GT_FUNCTION(0x08992820u, func_08992820, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08992754(game, out, source);
}

// 0x08992860 (a0, a1 = object): 0x08A0D868(a0, 0x08CF6ED8); tail 0x08992754(a0, a1).
GT_FUNCTION(0x08992860u, func_08992860, Word, (Game &game, u32 object, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_08A0D868(game, object, 0x08CF6ED8u);
    }
    return func_08992754(game, object, second);
}

// 0x089928A0 (a0 = the owner with a count at +0xF4 and three slots at +0x120..+0x128, a1 = the stop value): clears the three
// slots, then walks the list at +0xF4 (0x08968A38 gives the next). Each entry that is not the stop value fills the first free
// slot after a 0x08994488 / 0x089ECF9C / 0x089767AC test and 0x08A76F20. Afterwards the filled slots are released with
// 0x08A0EE4C, 0x08994C00 or 0x08994574, 0x08993480 and 0x08A5B9EC.
GT_FUNCTION(0x089928A0u, func_089928A0, Word, (Game &game, u32 owner, u32 stop)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    u32 node = word(game, owner + 0xF4u);
    put(game, owner + 0x120u, 0u);
    put(game, owner + 0x124u, 0u);
    put(game, owner + 0x128u, 0u);
    const auto claim = [&](u32 entry) {
        if (word(game, owner + 0x120u) == 0u) {
            const u32 q = func_08994488(game);
            if (gt_game_isInstanceOf(game, entry, q) != 0u) {
                put(game, owner + 0x120u, entry);
                return;
            }
        }
        if (word(game, owner + 0x124u) == 0u) {
            const u32 q = func_089ECF9C(game);
            if (gt_game_isInstanceOf(game, entry, q) != 0u) {
                put(game, owner + 0x124u, entry);
                return;
            }
        }
        if (word(game, owner + 0x128u) == 0u) {
            const u32 q = func_089767AC(game);
            if (gt_game_isInstanceOf(game, entry, q) != 0u) put(game, owner + 0x128u, entry);
        }
    };
    while (node != 0u) {
        if (node != stop) claim(node);
        node = func_08968A38(game, node);
    }
    answer = word(game, owner + 0x120u); result = answer;
    if (answer != 0u) {
        if (word(game, owner + 0x124u) != 0u) {
            func_08A0EE4C(game, frame.at(0u));
            func_08994C00(game, word(game, owner + 0x120u), word(game, frame.at(0u)));
            func_08993480(game, word(game, owner + 0x124u), word(game, frame.at(0u)));
            gt_core_holder_destroy(game, frame.at(0u));
        }
        answer_2 = word(game, owner + 0x128u); result = answer_2;
        if (answer_2 != 0u) {
            func_08A0EE4C(game, frame.at(0u));
            func_08994574(game, word(game, owner + 0x120u), word(game, frame.at(0u)));
            func_08993480(game, word(game, owner + 0x128u), word(game, frame.at(0u)));
            return gt_core_holder_destroy(game, frame.at(0u));
        }
    }
    return result;
}

// func_089929EC(this, x): as func_08993B3C, ending in func_089928A0(this, r).
GT_FUNCTION(0x089929ECu, func_089929EC, Word, (Game &game, u32 self, u32 x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A00574(game, self, x);
        answer = call_pointer(game, word(game, word(game, x) + 0x16Cu), {x}).v0; result = answer;
    }
    if (answer != 0u) return func_089928A0(game, self, answer);
    return result;
}

GT_FUNCTION(0x08992A4Cu, func_08992A4C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A009BC(game, self);
    }
    return func_089928A0(game, self, 0u);
}

// func_08992A78(this): func_08A02218(this), then func_089928A0(this, 0) (tail call).
GT_FUNCTION(0x08992A78u, func_08992A78, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A02218(game, self, a1);
    }
    func_089928A0(game, self, 0u);
}

// Sizes the container `self` from its children (list at +0xF4) and its three special ones (+0x120/+0x124/+0x128, offset at
// +0x134/+0x138), and hands the size to 0x08966CF0 when it is above zero. The result register is left as last written.
GT_FUNCTION(0x08992AA4u, func_08992AA4, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x60u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    func_08A00AB0(game, self, arg);
    if (func_08968DE4(game, self) == 0u) return;
    float max_x = 0.0f;
    float max_y = 0.0f;
    // Adds the sum of the bounds at 0xC/0x10 (x) and 0x14/0x18 (y) to the pair at `slot`.
    const auto add_bounds = [&](u32 slot) {
        const s32 sum_x = s32_at(game, at(0xCu)) + s32_at(game, at(0x10u));
        const s32 sum_y = s32_at(game, at(0x14u)) + s32_at(game, at(0x18u));
        const float x = static_cast<float>(sum_x) + float_at(game, at(slot));
        const float y = static_cast<float>(sum_y) + float_at(game, at(slot + 4u));
        put_float(game, at(slot), x);
        put_float(game, at(slot + 4u), y);
    };
    for (u32 child = word(game, self + 0xF4u); child != 0u; child = func_08968A38(game, child)) {
        if (child == word(game, self + 0x120u) || child == word(game, self + 0x124u) || child == word(game, self + 0x128u)) continue;
        if (func_08A00448(game, self, child) == 0u) continue;
        func_0896B7AC(game, child, at(4u), at(8u));
        func_08966B20(game, child, at(0xCu), at(0x10u), at(0x14u), at(0x18u));
        add_bounds(4u);
        func_0896726C(game, child, at(0u), at(1u));
        const float x = float_at(game, at(4u));
        const float y = float_at(game, at(8u));
        if (max_x < x) max_x = x;
        if (max_y < y) max_y = y;
    }
    // The special child at self + field, when there is one and it is accepted: its bounds go to the pair at `slot`.
    const auto add_special = [&](u32 child, u32 field, u32 slot) {
        if (child == 0u || func_08A00448(game, self, child) == 0u) return;
        func_0896B7AC(game, word(game, self + field), at(slot), at(slot + 4u));
        func_08966B20(game, word(game, self + field), at(0xCu), at(0x10u), at(0x14u), at(0x18u));
        add_bounds(slot);
    };
    u32 special = word(game, self + 0x120u);
    put(game, at(0x1Cu), 0u);
    put(game, at(0x20u), 0u);
    add_special(special, 0x120u, 0x1Cu);
    special = word(game, self + 0x124u);
    put(game, at(0x24u), 0u);
    put(game, at(0x28u), 0u);
    add_special(special, 0x124u, 0x24u);
    special = word(game, self + 0x128u);
    put_float(game, at(0x2Cu), 0.0f);
    put_float(game, at(0x30u), 0.0f);
    add_special(special, 0x128u, 0x2Cu);
    const float third_x = float_at(game, at(0x2Cu));
    const float third_y = float_at(game, at(0x30u));
    const float first_x = float_at(game, at(0x1Cu));
    const float second_x = float_at(game, at(0x24u));
    const float wider = first_x < second_x ? second_x : first_x;
    const float first_y = float_at(game, at(0x20u));
    const float taller = first_y < third_y ? third_y : first_y;
    put_float(game, at(4u), wider);
    const float off_x = float_at(game, self + 0x134u);
    const float off_y = float_at(game, self + 0x138u);
    const float second_y = float_at(game, at(0x28u));
    const float width = wider + (off_x + third_x);
    const float height = taller + (off_y + second_y);
    put_float(game, at(4u), width);
    put_float(game, at(8u), height);
    const float out_x = max_x < width ? width : max_x;
    const float out_y = max_y < height ? height : max_y;
    if (!(0.0f < out_x) && !(0.0f < out_y)) return;
    call_address(game, 0x08A0D048u, {self, at(0xCu), at(0x10u), at(0x14u), at(0x18u)}, {wider, taller});
    const s32 sum_x = s32_at(game, at(0xCu)) + s32_at(game, at(0x10u));
    const s32 sum_y = s32_at(game, at(0x14u)) + s32_at(game, at(0x18u));
    func_08966CF0(game, self, out_x + static_cast<float>(sum_x), out_y + static_cast<float>(sum_y));
}

// func_08992FC0 with other constants:
GT_FUNCTION(0x08992F68u, func_08992F68, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A0D658(game, self);
    put(game, self, 0x08CCC098u);
    put(game, self + 0x38u, 0x08CCC2F0u);
    for (const u32 offset : {0x138u, 0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u}) put(game, self + offset, 0u);
    return 0x08CCC098u;
}

GT_FUNCTION(0x08992FC0u, func_08992FC0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A0D658(game, self);
    put(game, self, 0x08CCC098u);
    put(game, self + 0x38u, 0x08CCC2F0u);
    for (const u32 offset : {0x138u, 0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08993018u, func_08993018, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x140u, 0x4u);
    func_08992FC0(game, object);
    put(game, frame.at(0u), object);
    func_08A0D868(game, out, frame.at(0u));
}

GT_FUNCTION(0x08993068u, func_08993068, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08993018(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089930A8u, func_089930A8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x140u, 4u);
    func_08992FC0(game, object);
    put(game, block, object);
    return func_08A0D868(game, out, block);
}

// Vtable stores at 0 and +0x38; a call on the member at +0x130 and one on the member at +0x12C, each only when non-null; tail call with this.
GT_FUNCTION(0x089930F8u, func_089930F8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x130u);
        put(game, self, 0x08CCC098u);
        put(game, self + 0x38u, 0x08CCC2F0u);
        if (first != 0u) gt_core_object_release_weak(game, first);
        const u32 second = word(game, self + 0x12Cu);
        if (second != 0u) gt_core_object_release_weak(game, second);
    }
    return func_08A0DD40(game, self);
}

// func_089931C0(this): deleting destructor — vtables 0x08CCC098 / 0x08CCC2F0, references +0x130 and +0x12C
// released, base func_08A0DD40, 320 bytes freed.
GT_FUNCTION(0x089931C0u, func_089931C0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCC098u);
    put(game, self + 56u, 0x08CCC2F0u);
    {
        Frame frame(game, 0x10u);
        if (const u32 a = word(game, self + 304u); a != 0u) (void)gt_core_object_release_weak(game, a);
        if (const u32 b = word(game, self + 300u); b != 0u) (void)gt_core_object_release_weak(game, b);
        func_08A0DD40(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08993234u, func_08993234, Word, (Game &game)) {
    return word(game, 0x08CF43F4u);
}

GT_FUNCTION(0x08993240u, func_08993240, Word, (Game &game)) {
    return func_08993234(game);
}

GT_FUNCTION(0x08993248u, func_08993248, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF43F4u, answer);
    return result;
}

GT_FUNCTION(0x0899326Cu, func_0899326C, Word, (Game &game)) {
    put(game, 0x08CF43F4u, 0u);
    return ((0x08CF43F4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08993278u, func_08993278, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

// Copy assignment: the base, then the words at +0x134 and +0x128 and the byte at +0x124.
GT_FUNCTION(0x089932B4u, func_089932B4, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A0D0CC(game, self, source);
    if (source == 0u) return;
    const u32 first = word(game, source + 0x134u);
    const u8 flag = u8_at(game, source + 0x124u);
    const u32 second = word(game, source + 0x128u);
    put(game, self + 0x134u, first);
    put8(game, self + 0x124u, flag);
    put(game, self + 0x128u, second);
}

// Mode 1 with value 0xFFFF registers the object at 0x08CF43E0 and its three named entries; mode 0 with 0xFFFF ends in
// 0x08B28DC4(0x08CF442C). Otherwise the result is 0xFFFF for modes 0 and 1, and 1 for any other mode.
GT_FUNCTION(0x08993304u, func_08993304, Word, (Game &game, u32 mode, u32 value)) {
    Frame frame(game, 0x30u);
    if (mode == 1u) {
        if (value != 0xFFFFu) return 0xFFFFu;
        func_08A92114(game, 0x08CF43E0u, 0x08CA40C0u, 0x150u, 0x08993248u, 0x089940B0u, 0x0899326Cu);
        func_08B28DCC(game, 0x08CF442Cu);
        func_0897D534(game, 0x08CF43D0u, 0x08CA40C0u, 0x08994274u, 0x08994230u);
        // each call gets a copy, on the frame, of a pair of words
        const auto add_entry = [&](u32 source, u32 slot, u32 name, u32 label) {
            const u32 first = word(game, source);
            const u32 second = word(game, source + 4u);
            put(game, frame.at(slot), first);
            put(game, frame.at(slot + 4u), second);
            return func_08BF0984(game, name, label, frame.at(slot));
        };
        add_entry(0x08C8C184u, 0x10u, 0x08CF441Cu, 0x08CA40CCu);
        add_entry(0x08C8C17Cu, 0x8u, 0x08CF440Cu, 0x08CA40D8u);
        return add_entry(0x08C8C174u, 0x0u, 0x08CF43FCu, 0x08CA40E0u);
    }
    if (mode != 0u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;
    frame.close();
    return func_08B28DC4(game, 0x08CF442Cu);
}

// Holder swap under the lock 0x08CF442C: replace_holder on the object's +0x144 with a1, then tail-call the unlock 0x08B3457C.
GT_FUNCTION(0x08993480u, func_08993480, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        {
            u32 slot = self + 0x144u;
            gt_libc_page_heap_heap_lock(game, 0x08CF442Cu);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = word(game, slot);
            if (old != 0u) gt_core_object_release_weak(game, old);
            put(game, slot, value);
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF442Cu);
}

// func_089934EC(this): lays out this's children (+0xF4, next func_08968A38) that func_08A00448 accepts —
// the three special ones (+0x138 / +0x13C / +0x140) on the line layout (func_08A17D7C, started from +0x120
// by func_08A17BD0), the rest on the free one (func_08A16D08) — then sizes this to the larger of the two
// (func_08A17B68).
GT_FUNCTION(0x089934ECu, func_089934EC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 line = frame.at(8u), free = frame.at(0u);
    (void)func_08A00AB0(game, self, a1);
    if (func_08968DE4(game, self) == 0u) return;
    (void)func_08A17BD0(game, line, self + 288u);
    (void)func_08A16CFC(game, free);
    for (u32 child = word(game, self + 244u); child != 0u; child = func_08968A38(game, child)) {
        if (func_08A00448(game, self, child) == 0u) continue;
        if (child == word(game, self + 312u) || child == word(game, self + 316u) || child == word(game, self + 320u))
            (void)func_08A17D7C(game, line, child);
        else
            (void)func_08A16D08(game, free, child);
    }
    (void)func_08A17F08(game, line, self);
    (void)func_08A16DC0(game, free, self);
    float width = float_at(game, line + 4u);
    if (const float other = float_at(game, free); !(other < width)) width = other;
    float height = float_at(game, line + 8u);
    if (const float other = float_at(game, free + 4u); !(other < height)) height = other;
    func_08A17B68(game, line, self, width, height);
}

// func_089936C4(this, arg): when func_089673F4(this) answers non-zero a transform is built (func_08A17C48(sp + 0x18, this + 0x120), func_08A16EA4(sp + 8), func_08A180CC(sp + 0x18, this), func_08A16EB8(sp + 8, this)) and every child c of this[0xF4] (next = func_08968A38(c)) for which func_08A00448(this, c) answers non-zero is handled by the kind of c: this[0x138] == c: func_08A18494(sp + 0x18, c) and
// func_08A18010(sp + 0x18, c, this + 0x148, 0, this + 0x14C, 0); c == this[0x13C] or this[0x140]: func_08A18494(sp + 0x18, c); anything else: func_08A17104(sp + 8, c). Then k = func_08993668(this) (nothing more when 0): func_089687D8(this[0x140], k[0x1D]) (when the object is non-null) and func_089687D8(this[0x13C], k[0x1C]); f20 = k[0x18], f21 = k[0x14] (callee-saved floats, restored); s2 = 1 when this[0x134] is 0 or
// when it is 1 and f20 < 1.0f. With this[0x138] non-zero func_08A17C48(sp + 0x18, this + 0x120) is rebuilt and func_08A18270(sp + 0x18, this[0x138], sp, 0, sp + 4, 0) runs with sp[0] = this[0x148] + f21 * this[0x14C] and sp[4] = f20 * this[0x14C]; a non-zero s2 ends with func_08A01C30(this, arg). v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (child == word(rt, self + 0x138u)) {`; `} else if (child == word(rt, self + 0x13Cu) || child == word(rt, self + 0x140u)) {`; `} else {`; `if (kind == 0u) return;`; `if (word(rt, self + 0x140u) != 0u) (void)call_set(rt, ctx, 0x089687D8u, {word(rt, self + 0x140u), byte_u(rt...`; `if (word(rt, self + 0x13Cu) != 0u) (void)call_set(rt, ctx, 0x089687D8u, {word(rt, self + 0x13Cu), byte_u(rt...`; `if (word(rt, self + 0x138u) != 0u) {`
GT_FUNCTION(0x089936C4u, func_089936C4, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x60u);
    const u32 transform = frame.at(0x18u), local = frame.at(8u);
    if (func_089673F4(game, self) != 0u) {
        func_08A17C48(game, transform, self + 0x120u);
        func_08A16EA4(game, local);
        func_08A180CC(game, transform, self);
        func_08A16EB8(game, local, self);
        u32 child = word(game, self + 0xF4u);
        while (child != 0u) {
            if (func_08A00448(game, self, child) != 0u) {
                if (child == word(game, self + 0x138u)) {
                    func_08A18494(game, transform, child);
                    func_08A18010(game, transform, word(game, self + 0x138u), self + 0x148u, 0u, self + 0x14Cu, 0u);
                } else if (child == word(game, self + 0x13Cu) || child == word(game, self + 0x140u)) {
                    func_08A18494(game, transform, child);
                } else {
                    func_08A17104(game, local, child);
                }
            }
            child = func_08968A38(game, child);
        }
    }
    const u32 kind = func_08993668(game, self);
    if (kind == 0u) return;
    if (word(game, self + 0x140u) != 0u) (void)func_089687D8(game, word(game, self + 0x140u), u8_at(game, kind + 0x1Du));
    if (word(game, self + 0x13Cu) != 0u) (void)func_089687D8(game, word(game, self + 0x13Cu), u8_at(game, kind + 0x1Cu));
    const float f20 = float_at(game, kind + 0x18u), f21 = float_at(game, kind + 0x14u);
    const u32 mode = word(game, self + 0x134u);
    bool finish = mode == 0u;
    if (mode == 1u) finish = f20 < 1.0f;
    if (word(game, self + 0x138u) != 0u) {
        func_08A17C48(game, transform, self + 0x120u);
        const float scale = float_at(game, self + 0x14Cu), base = float_at(game, self + 0x148u);
        put_float(game, frame.at(0u), base + hot::psp_mul(f21, scale));
        put_float(game, frame.at(4u), hot::psp_mul(f20, scale));  // the delay slot of the jal
        func_08A18270(game, transform, word(game, self + 0x138u), frame.at(0u), 0u, frame.at(4u), 0u);
    }
    if (finish) (void)func_08A01C30(game, self, arg);
}

GT_FUNCTION(0x08993928u, func_08993928, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08993240(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, made);
}

// func_08993B3C(this, x): func_08A00574(this, x), then func_089939D4(this, r) for r = x's virtual +0x16C.
GT_FUNCTION(0x08993B3Cu, func_08993B3C, Void, (Game &game, u32 self, u32 x)) {
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A00574(game, self, x);
        answer = call_pointer(game, word(game, word(game, x) + 0x16Cu), {x}).v0;
    }
    if (answer != 0u) func_089939D4(game, self, answer);
}

// func_08993B9C(this): func_08A009BC(this), then func_089939D4(this, 0).
GT_FUNCTION(0x08993B9Cu, func_08993B9C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A009BC(game, self);
    }
    func_089939D4(game, self, 0u);
}

// func_08993BC8(this): func_08A02218(this), then func_089939D4(this, 0).
GT_FUNCTION(0x08993BC8u, func_08993BC8, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A02218(game, self, a1);
    }
    func_089939D4(game, self, 0u);
}

GT_FUNCTION(0x08993BF4u, func_08993BF4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D868(game, a0, a1);
}

GT_FUNCTION(0x08993BFCu, func_08993BFC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D868(game, a0, a1);
}

GT_FUNCTION(0x08993C04u, func_08993C04, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D858(game, a0, a1);
}

GT_FUNCTION(0x08993C0Cu, func_08993C0C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0D858(game, a0, a1);
}

GT_FUNCTION(0x08993C14u, func_08993C14, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08993928(game, out, source);
}

GT_FUNCTION(0x08993C54u, func_08993C54, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08993928(game, out, source);
}

GT_FUNCTION(0x08993C94u, func_08993C94, Word, (Game &game, u32 a0)) {
    return func_08A0D868(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08993CA0u, func_08993CA0, Word, (Game &game, u32 a0)) {
    return func_08A0D868(game, a0, 0x08CF6ED8u);
}

// func_08993DEC(this, x): constructor — base func_08A0D658, vtables 0x08CC89D0 / 0x08CC8C28, the member at
// +0x120 built from x (func_08A17B10), +0x134..+0x14C cleared.
GT_FUNCTION(0x08993DECu, func_08993DEC, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A0D658(game, self);
        put(game, self, 0x08CC89D0u);
        put(game, self + 0x38u, 0x08CC8C28u);
        (void)func_08A17B10(game, self + 0x120u, x);
    }
    for (const u32 at : {332u, 308u, 312u, 316u, 320u, 324u, 328u}) put(game, self + at, 0u);
}

// 0x08993E5C (a0 = this, a1 = a parameter): 0x08A0D658(this, a1), then vtable 0x08CC89D0 at +0 and the table
// 0x08CC8C28 at +0x38 (stored in the `jal` delay slot, before the callee), the member at +0x120 built by
// 0x08A17B10(self + 0x120, a1) with its word = a1, and words +0x134..+0x14C zeroed (+0x14C first).
// v0 = 0x08CC8C28: 0x08A17B10 is a leaf that never writes v0, so the caller's word survives the call.
GT_FUNCTION(0x08993E5Cu, func_08993E5C, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    func_08A0D658(game, self);
    put(game, self, 0x08CC89D0u);
    put(game, self + 0x38u, 0x08CC8C28u);
    func_08A17B10(game, self + 0x120u, argument_value);
    put(game, self + 0x14Cu, 0u);
    put(game, self + 0x134u, 0u);
    put(game, self + 0x138u, 0u);
    put(game, self + 0x13Cu, 0u);
    put(game, self + 0x140u, 0u);
    put(game, self + 0x144u, 0u);
    put(game, self + 0x148u, 0u);
}

// Destructors with two vtables: func_08993ECC (func_08A5B930(the object at +0x144) when set, then
// func_08A0DD40(this)); func_08994FD4 (after func_089946BC, clears +0x120..+0x128).
GT_FUNCTION(0x08993ECCu, func_08993ECC, Word, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x144u);
    put(game, self, 0x08CC89D0u);
    put(game, self + 0x38u, 0x08CC8C28u);
    if (object != 0u) {
        Frame frame(game, 0x10u);
        gt_core_object_release_weak(game, object);
    }
    return func_08A0DD40(game, self);
}

} // namespace gt::game
