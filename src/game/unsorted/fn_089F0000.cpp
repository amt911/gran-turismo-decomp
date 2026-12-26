// Functions from 089F0000 on, in address order.
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089F09D4u, func_089F09D4, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x089F09DCu, func_089F09DC, Void, (Game &game, u32 a0, u32 a1)) {
    gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x089F09E4u, func_089F09E4, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x089F09ECu, func_089F09EC, Void, (Game &game, u32 a0, u32 a1)) {
    gt_core_holder_copy(game, a0, a1);
}

// func_08B247B0 with other constants:
GT_FUNCTION(0x089F09F4u, func_089F09F4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08A5B828(game, self);
        put(game, self, 0x08CCFA50u);
    }
    func_08B0B06C(game, self + 0xCu);
}

GT_FUNCTION(0x089F0A28u, func_089F0A28, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A5B828(game, self);
            put(game, self, 0x08CCFA50u);
        }
    }
    func_08B0B06C(game, self + 0xCu);
}

// func_089F0A5C(this): deleting destructor — vtable 0x08CCFA50, the member +0xC (func_08B0B0FC), base
// func_08A5BB5C, 40 bytes.
GT_FUNCTION(0x089F0A5Cu, func_089F0A5C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCFA50u);
    {
        Frame frame(game, 0x10u);
        (void)func_08B0B0FC(game);
        func_08A5BB5C(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089F0AA4u, func_089F0AA4, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x28u, 0x4u);
    func_089F0A28(game, object);
    put(game, frame.at(0u), object);
    gt_core_holder_copy_2(game, out, frame.at(0u));
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
GT_FUNCTION(0x089F0AF4u, func_089F0AF4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B0B8CC(game, a0 + 0xCu, a1);
}

GT_FUNCTION(0x089F0AFCu, func_089F0AFC, Void, (Game &game, u32 a0)) {
    func_08B0B630(game, a0 + 0xCu);
}

GT_FUNCTION(0x089F0B04u, func_089F0B04, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_08B0B36C(game, a0 + 0xCu, a1, a2, a3);
}

GT_FUNCTION(0x089F0B0Cu, func_089F0B0C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 next_a0 = a0 + (0xCu);
    {
                    Frame frame(game, 0x10u);
                    {
                        const u32 result = func_08B0B428(game, next_a0, a1);
                        return result;
                    }
                }
}

GT_FUNCTION(0x089F0B28u, func_089F0B28, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B0B87C(game, a0 + 12u, a1);
}

GT_FUNCTION(0x089F0B30u, func_089F0B30, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x28u, 0x4u);
    func_089F0A28(game, object);
    put(game, frame.at(0u), object);
    return gt_core_holder_copy_2(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F0BB8u, func_089F0BB8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCFA50u);
    {
        Frame frame(game, 0x10u);
        func_08B0B0FC(game);
    }
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x089F0BF0u, func_089F0BF0, Word, (Game &game)) {
    return word(game, 0x08CF58C0u);
}

GT_FUNCTION(0x089F0BFCu, func_089F0BFC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF58C0u, answer);
    return result;
}

GT_FUNCTION(0x089F0C20u, func_089F0C20, Word, (Game &game)) {
    put(game, 0x08CF58C0u, 0u);
    return ((0x08CF58C0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F0C2Cu, func_089F0C2C, Word, (Game &game)) {
    return func_089F0BF0(game);
}

GT_FUNCTION(0x089F0C34u, func_089F0C34, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF58ACu, 0x08CA7FF0u, 0x2Cu, 0x089F0BFCu, 0x089F1054u, 0x089F0C20u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089F0C90u, func_089F0C90, Word, (Game &game, u32 self)) {
    // If there is a listener, hands it the list's element count with an empty string.
    Frame frame(game, 0x20);
    if (word(game, self + 0x1C) != 0) {
        func_08A76AA0(game, frame.at(0));
        const u32 listener = word(game, self + 0x1C);
        if (listener == 0) gt_core_null_object_check(game);
        const u32 table = word(game, listener);
        const u32 begin = word(game, self + 0x20);
        const u32 end = word(game, self + 0x24);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        call_pointer(game, word(game, table + 0xCC), {listener, frame.at(0), count, begin});
        gt_core_holder_destroy(game, frame.at(0));
    }
    return 1;
}

GT_FUNCTION(0x089F0D14u, func_089F0D14, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAC0(game, a0, a1);
}

GT_FUNCTION(0x089F0D1Cu, func_089F0D1C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAC0(game, a0, a1);
}

GT_FUNCTION(0x089F0D24u, func_089F0D24, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAB0(game, a0, a1);
}

GT_FUNCTION(0x089F0D2Cu, func_089F0D2C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FDAB0(game, a0, a1);
}

GT_FUNCTION(0x089F0D34u, func_089F0D34, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089F0C2C(game);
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

GT_FUNCTION(0x089F0DE0u, func_089F0DE0, Void, (Game &game, u32 out, u32 source)) {
    func_089FDAB0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F0D34(game, out, source);
}

GT_FUNCTION(0x089F0E20u, func_089F0E20, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089FDAB0(game, object, 0x08CF6ED8u);
    }
    return func_089F0D34(game, object, argument_value);
}

// func_089F0ECC(this): deleting destructor — vtable 0x08CBA5F8, the string vector +0x20 (func_08B856B0, storage
// freed), the value +0x1C, base func_089FDE00, 44 bytes.
GT_FUNCTION(0x089F0ECCu, func_089F0ECC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBA5F8u);
    Frame frame(game, 0x20u);
    (void)func_08B856B0(game, word(game, self + 32u), word(game, self + 36u), frame.at(0u));
    if (const u32 data = word(game, self + 32u); data != 0u)
        (void)func_08A5BC54(game, data);
    (void)gt_core_holder_destroy(game, self + 28u);
    (void)func_089FDE00(game, self);
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089F1060u, func_089F1060, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x1Cu;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

// 0x089F1120 (a0 = self): vtable 0x08CBA5F8, the vector at +0x20 trimmed by 0x08B856B0(begin, end, sp), its storage
// released when begin is not null (0x08A5BC54(begin, (end-begin), 4)), +0x1C cleared, then 0x089FDE00(self).
GT_FUNCTION(0x089F1120u, func_089F1120, Word, (Game &game, u32 self)) {
    const u32 range = self + 0x20u;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBA5F8u);
    func_08B856B0(game, word(game, range), word(game, range + 4u), frame.at(0u));
    const u32 begin = word(game, range);
    if (begin != 0u) {
         // v0 holds the begin the free gets
        func_08A5BC54(game, begin);
    }
    gt_core_holder_destroy(game, self + 0x1Cu);
    return func_089FDE00(game, self);
}

// func_089F11A0: allocates count words, copies the source list into it, and calls func_08A5BAD8 for each slot that differs.
GT_FUNCTION(0x089F11A0u, func_089F11A0, Word, (Game &game, u32 self, u32 a1, u32 count, u32 source0)) {
    u32 result = 0u;
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0);
    const u32 bytes = count << 2;
    func_089FD978(game, self);
    put(game, self, 0x08CBA5F8u);
    func_08A76ABC(game, self + 0x1Cu, a1);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    const u32 base = func_08A5BC20(game, bytes, 4u);
    put(game, self + 0x28u, base + bytes);
    put(game, self + 0x20u, base);
    put(game, self + 0x24u, base);
    func_08A76AA0(game, sp + 4u);
    func_08B85AF4(game, base, count, sp + 4u);
    result = gt_core_holder_destroy(game, sp + 4u);
    const u32 end = bytes + word(game, self + 0x20u);
    put(game, self + 0x24u, end);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 source = source0;
        do {
            const u32 p = word(game, self + 0x20u) + (index << 2);
            ++index;
            if (source != p) {
                result = gt_core_holder_reset(game, p, word(game, source));
            } else {
                result = p;
            }
            source += 4u;
        } while (index != count);
    }
    return result;
}

// 0x089F13E8 (a0 = object, a1..a3): allocates a 0x2C-byte record (0x08A5BC20(0x2C, 4)), fills it with
// 0x089F12C4(record, a1, a2, a3) and registers it with 0x089FDAB0 through a one-word stack record.
GT_FUNCTION(0x089F13E8u, func_089F13E8, Void, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    const u32 record = func_08A5BC20(game, 0x2Cu, 4u);
    func_089F12C4(game, record, first, second, third);
    put(game, frame.at(0), record);
    func_089FDAB0(game, self, frame.at(0));
}

// func_089F1468(holder *out): out = func_089F13E8(&fresh, 0, 0).
GT_FUNCTION(0x089F1468u, func_089F1468, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, frame.at(0u));
    (void)func_089F13E8(game, frame.at(4u), frame.at(0u), 0u, 0u);
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089F16E8u, func_089F16E8, Word, (Game &game)) {
    return word(game, 0x08CF58ECu);
}

GT_FUNCTION(0x089F16F4u, func_089F16F4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF58ECu, answer);
    return result;
}

GT_FUNCTION(0x089F1718u, func_089F1718, Word, (Game &game)) {
    put(game, 0x08CF58ECu, 0u);
    return ((0x08CF58ECu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F1724u, func_089F1724, Word, (Game &game)) {
    return func_089F16E8(game);
}

GT_FUNCTION(0x089F172Cu, func_089F172C, Word, (Game &, u32 self)) {
    return self + 556u;
}

GT_FUNCTION(0x089F1734u, func_089F1734, Word, (Game &, u32 self)) {
    return self + 560u;
}

GT_FUNCTION(0x089F173Cu, func_089F173C, Word, (Game &, u32 self)) {
    return self + 564u;
}

GT_FUNCTION(0x089F1744u, func_089F1744, Word, (Game &, u32 self)) {
    return self + 568u;
}

GT_FUNCTION(0x089F174Cu, func_089F174C, Word, (Game &, u32 self)) {
    return self + 572u;
}

GT_FUNCTION(0x089F1754u, func_089F1754, Word, (Game &, u32 self)) {
    return self + 576u;
}

GT_FUNCTION(0x089F175Cu, func_089F175C, Word, (Game &, u32 self)) {
    return self + 580u;
}

GT_FUNCTION(0x089F1764u, func_089F1764, Word, (Game &, u32 self)) {
    return self + 584u;
}

GT_FUNCTION(0x089F176Cu, func_089F176C, Word, (Game &game, u32 a0)) {
    return func_089DFA28(game, a0);
}

GT_FUNCTION(0x089F1774u, func_089F1774, Word, (Game &game, u32 a0, u32 a1, u32, u32, u32, u32, u32, u32)) {
    return func_089E3200(game, a0, a1);
}

// Runs the base step, then vtable slot 0x230 with 1.
GT_FUNCTION(0x089F177Cu, func_089F177C, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_089E0288(game, self, a1);
    }
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x230u), {self, 1u}).v0;
}

GT_FUNCTION(0x089F17B0u, func_089F17B0, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

// One-time registration, only for command 1 with priority 0xFFFF: two registry calls, then ten {word, word} rows, each copied
// to the frame and registered in order. Returns the last registration's result; the early exits leave 1 or 0xFFFF.
GT_FUNCTION(0x089F1850u, func_089F1850, Word, (Game &game, u32 command, u32 priority)) {
    if (command != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    Frame frame(game, 0x60u);
    func_08A92114(game, 0x08CF58D8u, 0x08CA808Cu, 0x280u, 0x089F16F4u, 0x089F4500u, 0x089F1718u);
    func_0897D534(game, 0x08CF58C8u, 0x08CA808Cu, 0x089F46C4u, 0x089F4680u);
    struct Row {
        u32 pair_address;
        u32 descriptor;
        u32 name;
        u32 offset;
    };
    static constexpr Row rows[] = {
        {0x08C8D944u, 0x08CF5984u, 0x08CA809Cu, 0x48u}, {0x08C8D93Cu, 0x08CF5974u, 0x08CA80ACu, 0x40u},
        {0x08C8D934u, 0x08CF5964u, 0x08CA80BCu, 0x38u}, {0x08C8D92Cu, 0x08CF5954u, 0x08CA80CCu, 0x30u},
        {0x08C8D924u, 0x08CF5944u, 0x08CA80DCu, 0x28u}, {0x08C8D91Cu, 0x08CF5934u, 0x08CA80ECu, 0x20u},
        {0x08C8D914u, 0x08CF5924u, 0x08CA80FCu, 0x18u}, {0x08C8D90Cu, 0x08CF5914u, 0x08CA810Cu, 0x10u},
        {0x08C8D904u, 0x08CF5904u, 0x08CA811Cu, 0x8u},  {0x08C8D8FCu, 0x08CF58F4u, 0x08CA8128u, 0x0u},
    };
    u32 result = 0u;
    for (const Row &row : rows) {
        const u32 first = word(game, row.pair_address);
        const u32 second = word(game, row.pair_address + 4u);
        put(game, frame.at(row.offset), first);
        put(game, frame.at(row.offset + 4u), second);
        result = func_08C0B44C(game, row.descriptor, row.name, frame.at(row.offset));
    }
    return result;
}

GT_FUNCTION(0x089F24B8u, func_089F24B8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

GT_FUNCTION(0x089F24C0u, func_089F24C0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

GT_FUNCTION(0x089F24C8u, func_089F24C8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089F24D0u, func_089F24D0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089F24D8u, func_089F24D8, Void, (Game &game, u32 out, u32 source)) {
    func_089E119C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F240C(game, out, source);
}

GT_FUNCTION(0x089F2518u, func_089F2518, Void, (Game &game, u32 out, u32 source)) {
    func_089E119C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089F240C(game, out, source);
}

// func_089F25E0(self, object): after func_08A07B70(), byte object->+0x118 = 1 and the object's virtual slot 0x110(object,
// (self->+0x1A0 >> 6) & 3) runs; when func_08A06EC8(self) == 1 the slot 0x108 of the object gets (object,
// func_08A06E94(self, 0)). func_089E0570(frame +0, self) fills a frame value; nine words are gathered at frame +0x24
// (self +0x25C / +0x24C / +0x260 / +0x254, frame word +0, self +0x258 / +0x264 / +0x250 / +0x268). f20 = func_089A8B68(object),
// f21 = func_089A8B80(object). With only the first word set and its object's virtual slot 0x28 answering non-zero, that
// object (halfwords +0x12 / +0x14 as divisors of self +0x26C / +0x270) and the constant records at 0x08CDEB10 / 0x08CDEB30
// feed three calls of func_089F2028(self, object, record, frame +4, frame +0x48 / +0x4C / +0x50). Otherwise a table of nine
// 16-byte rectangles (frame +0x48) is built from f20 / f21 and the self +0x26C / +0x270 floats (zero where no neighbour word
// is set) and func_089F1AEC(self, object, word, rectangle) runs for each non-zero gathered word. Then the object's virtual
// slot 0x114, func_089A8C24(object), func_08A07CE0(self, object) and the destruction func_08A5B9EC(frame +0).
GT_FUNCTION(0x089F25E0u, func_089F25E0, Word, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x110u);
    func_08A07B70(game, self, object);
    put8(game, object + 0x118u, 1u);
    call_virtual(game, object, 0x110u, {object, (word(game, self + 0x1A0u) >> 6) & 3u});
    if (func_08A06EC8(game, self) == 1u) {
        const u32 handler = word(game, word(game, object) + 0x108u);
        const u32 argument = func_08A06E94(game, self, 0u);
        call_address(game, handler, {object, argument});
    }
    func_089E0570(game, frame.at(0u), self);
    const u32 gathered = frame.at(0x24u);
    put(game, frame.at(0x24u), word(game, self + 0x25Cu));
    put(game, frame.at(0x30u), word(game, self + 0x254u));
    put(game, frame.at(0x38u), word(game, self + 0x258u));
    put(game, frame.at(0x40u), word(game, self + 0x250u));
    put(game, frame.at(0x44u), word(game, self + 0x268u));
    put(game, frame.at(0x28u), word(game, self + 0x24Cu));
    put(game, frame.at(0x2Cu), word(game, self + 0x260u));
    put(game, frame.at(0x34u), word(game, frame.at(0u)));
    put(game, frame.at(0x3Cu), word(game, self + 0x264u));
    const float f20 = func_089A8B68(game, object);
    const float f21 = func_089A8B80(game, object);
    u32 mask = 0u;
    for (u32 index = 0u; index < 9u; ++index) {
        if (word(game, gathered + index * 4u) != 0u) mask |= 1u << index;
    }
    const u32 first = word(game, frame.at(0x24u));
    const float x = float_at(game, self + 0x26Cu);
    const float y = float_at(game, self + 0x270u);
    bool use_record = false;
    if (mask == 1u && first != 0u) {
        use_record = call_virtual(game, first, 0x28u, {first}).v0 != 0u;
    }
    if (use_record) {
        put8(game, object + 0x118u, 1u);
        put(game, object + 0x11Cu, first);
        const float one = float_of(0x3F800000u);
        const float width = static_cast<float>(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, first + 0x12u))))));
        const float height = static_cast<float>(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, first + 0x14u))))));
        const float f7 = f21 - y;
        const float ratio_x = x / width;
        const float f1 = f20 - x;
        const float ratio_y = y / height;
        const u32 t1 = word(game, 0x08CDEB30u);
        const u32 t2 = word(game, 0x08CDEB40u);
        const u32 t3 = word(game, 0x08CDEB4Cu);
        const u32 t4 = word(game, 0x08CDEB10u);
        const u32 t5 = word(game, 0x08CDEB2Cu);
        const u32 t6 = word(game, 0x08CDEB20u);
        const u32 record = frame.at(4u);
        put(game, frame.at(4u), t1);
        put(game, frame.at(0x14u), t2);
        put(game, frame.at(0x20u), t3);
        put_float(game, frame.at(0xCu), f1);
        put(game, frame.at(0x48u), t4);
        put_float(game, frame.at(0x1Cu), one - ratio_x);
        put(game, frame.at(0x58u), t6);
        put_float(game, frame.at(0x60u), one - ratio_y);
        put(game, frame.at(0x64u), t5);
        put_float(game, frame.at(0x50u), f7);
        put_float(game, frame.at(8u), x);
        put_float(game, frame.at(0x18u), ratio_x);
        put_float(game, frame.at(0x4Cu), y);
        put_float(game, frame.at(0x5Cu), ratio_y);
        put_float(game, frame.at(0x10u), f20);
        put_float(game, frame.at(0x54u), f21);
        func_089F2028(game, self, object, first, record, frame.at(0x48u));
        func_089F2028(game, self, object, first, record, frame.at(0x4Cu));
        func_089F2028(game, self, object, first, record, frame.at(0x50u));
    } else {
        const u32 e1 = word(game, frame.at(0x28u));
        const u32 e2 = word(game, frame.at(0x2Cu));
        const u32 e3 = word(game, frame.at(0x30u));
        const u32 e5 = word(game, frame.at(0x38u));
        const u32 e6 = word(game, frame.at(0x3Cu));
        const u32 e7 = word(game, frame.at(0x40u));
        const u32 e8 = word(game, frame.at(0x44u));
        const float f3 = (first == 0u && e3 == 0u && e6 == 0u) ? 0.0f : x;
        const bool reach = first != 0u || e1 != 0u || e2 != 0u;
        const float f2 = reach ? y : 0.0f;
        const bool skip = reach && e2 != 0u;
        const float f0 = (skip || e5 != 0u || e8 != 0u) ? x : 0.0f;
        const float f1 = (e6 != 0u || e7 != 0u || e8 != 0u) ? y : 0.0f;
        const float left = f20 - f0;
        const float bottom = f21 - f1;
        const float zero = 0.0f;
        const float values[] = {zero, zero, f3, f2, f3, zero, left, f2, left, zero, f20, f2, zero, f2, f3, bottom,
                                f3, f2, left, bottom, left, f2, f20, bottom, zero, bottom, f3, f21, f3, bottom, left, f21,
                                left, bottom, f20, f21};
        // Nine rectangles of four floats starting at frame +0x48.
        for (u32 index = 0u; index < 9u; ++index) {
            for (u32 member = 0u; member < 4u; ++member) {
                put_float(game, frame.at(0x48u) + index * 0x10u + member * 4u, values[index * 4u + member]);
            }
        }
        u32 entry = frame.at(0x48u);
        for (u32 index = 0u; index < 9u; ++index, entry += 0x10u) {
            const u32 item = word(game, gathered + index * 4u);
            if (item != 0u) func_089F1AEC(game, self, object, item, entry);
        }
    }
    call_virtual(game, object, 0x114u, {object});
    func_089A8C24(game, object);
    func_08A07CE0(game, self, object);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089F2DC8u, func_089F2DC8, Void, (Game &game, u32 self, u32 path)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08B855E0(game, self + 556u, path);
    {
        u32 offset = 556u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    put(game, self + 96u, word(game, self + 96u) & ~0x80u);
}

GT_FUNCTION(0x089F2E30u, func_089F2E30, Void, (Game &game, u32 self, u32 path)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08B855E0(game, self + 560u, path);
    {
        u32 offset = 560u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    put(game, self + 96u, word(game, self + 96u) & ~0x80u);
}

GT_FUNCTION(0x089F2E98u, func_089F2E98, Void, (Game &game, u32 self, u32 path)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08B855E0(game, self + 564u, path);
    {
        u32 offset = 564u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    put(game, self + 96u, word(game, self + 96u) & ~0x80u);
}

// func_089F2F00(this, text): as func_089F2F68 with the name +0x238 and the value +0x258.
GT_FUNCTION(0x089F2F00u, func_089F2F00, Void, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    {
        Frame frame(game, 0x20u);
        (void)func_08B855E0(game, self + 568u, a1);
        {
            u32 local = frame.at(0u);
            (void)func_089E4C14(game, local, kLookupTable);
            if (self + 600u != local) (void)gt_core_holder_reset(game, self + 600u, word(game, local));
            gt_core_holder_destroy(game, local);
        }
    }
    put(game, self + 0x60u, word(game, self + 0x60u) & ~0x80u);
}

// func_089F2F68(this, text): the name +0x23C = text, the value +0x25C reset (func_089E4C14 with
// kLookupTable), bit 7 of +0x60 cleared.
GT_FUNCTION(0x089F2F68u, func_089F2F68, Void, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    {
        Frame frame(game, 0x20u);
        (void)func_08B855E0(game, self + 572u, a1);
        {
            u32 local = frame.at(0u);
            (void)func_089E4C14(game, local, kLookupTable);
            if (self + 604u != local) (void)gt_core_holder_reset(game, self + 604u, word(game, local));
            gt_core_holder_destroy(game, local);
        }
    }
    put(game, self + 0x60u, word(game, self + 0x60u) & ~0x80u);
}

GT_FUNCTION(0x089F2FD0u, func_089F2FD0, Void, (Game &game, u32 self, u32 path)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08B855E0(game, self + 576u, path);
    {
        u32 offset = 576u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    put(game, self + 96u, word(game, self + 96u) & ~0x80u);
}

GT_FUNCTION(0x089F3038u, func_089F3038, Void, (Game &game, u32 self, u32 path)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08B855E0(game, self + 580u, path);
    {
        u32 offset = 580u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    put(game, self + 96u, word(game, self + 96u) & ~0x80u);
}

// Path setters (path_setter): func_089F30A0 (+0x248), func_089F3038 (+0x244), func_089F2FD0 (+0x240),
// func_089F2E98 (+0x234), func_089F2E30 (+0x230), func_089F2DC8 (+0x22C).
GT_FUNCTION(0x089F30A0u, func_089F30A0, Void, (Game &game, u32 self, u32 path)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08B855E0(game, self + 584u, path);
    {
        u32 offset = 584u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    put(game, self + 96u, word(game, self + 96u) & ~0x80u);
}

// func_089F3108(self, force): func_089E1C90(self, force & 0xFF), then for each of the eight name strings at
// self+0x22C..0x248 the value object at self+0x24C..0x268 is (re)built when `force` or the slot is still 0: a non-empty
// name goes through func_089A50A0(temp, func_089BD4DC(self), &name, 0, 0, 1), an empty one gives
// func_089E4C14(temp, D_08CF6ED8) (as func_089F37AC does); func_08A5BAD8(slot, *temp) stores it and func_08A5B9EC
// destroys the temporary (sp + 0x3C - 8k for a name, sp + 0x38 - 8k for the default).
// v0 = the last call's answer, or the last slot when it is kept.
GT_FUNCTION(0x089F3108u, func_089F3108, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    const u32 force = a1 & 0xFFu;
    Frame frame(game, 0x60u);
    result = func_089E1C90(game, self, force);
    for (u32 k = 0u; k != 8u; ++k) {
        const u32 name = self + 0x22Cu + 4u * k;
        const u32 slot = self + 0x24Cu + 4u * k;
        if (force == 0u && word(game, slot) != 0u) {
            result = word(game, slot);
            continue;
        }
        u32 temp;
        if (word(game, word(game, name) - 0xCu) != 0u) {
            temp = frame.at(0x3Cu - 8u * k);
            const u32 owner = func_089BD4DC(game, self);
            func_089A50A0(game, temp, owner, name, 0u, 0u, 1u);
        } else {
            temp = frame.at(0x38u - 8u * k);
            func_089E4C14(game, temp, 0x08CF6ED8u);
        }
        gt_core_holder_reset(game, slot, word(game, temp));
        result = gt_core_holder_destroy(game, temp);
    }
    return result;
}

// func_089F3610(this): func_089E1ABC(this), then the eight holders +0x24C..+0x268 reset to the value
// func_089E4C14 makes of the null value.
GT_FUNCTION(0x089F3610u, func_089F3610, Void, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x40u);
    (void)func_089E1ABC(game, self, a1);
    for (u32 k = 0u; k < 8u; ++k) {
        const u32 local = frame.at(28u - 4u * k), field = self + 588u + 4u * k;
        (void)func_089E4C14(game, local, kNullValue);
        if (field != local) (void)gt_core_holder_reset(game, field, word(game, local));
        gt_core_holder_destroy(game, local);
    }
}

// 0x089F3A70: constructor — vtable words, eight sub-object initialisers and two 16.0f fields; v0 is the last initialiser's.
GT_FUNCTION(0x089F3A70u, func_089F3A70, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_089E20D0(game, self);
    put(game, self, 0x08CC8288u);
    put(game, self + 0x38u, 0x08CC84C4u);
    const u32 shared = 0x08D74FD0u + 0xCu;
    put(game, self + 0x248u, shared);
    put(game, self + 0x22Cu, shared);
    put(game, self + 0x230u, shared);
    put(game, self + 0x234u, shared);
    put(game, self + 0x238u, shared);
    put(game, self + 0x23Cu, shared);
    put(game, self + 0x240u, shared);
    put(game, self + 0x244u, shared);
    for (u32 offset = 0x24Cu; offset <= 0x264u; offset += 4u) {
        func_089E4C14(game, self + offset, 0x08CF6ED8u);
    }
    result = func_089E4C14(game, self + 0x268u, 0x08CF6ED8u);
    put_float(game, self + 0x270u, 16.0f);
    put(game, self + 0x274u, 0u);
    put_float(game, self + 0x26Cu, 16.0f);
    return result;
}

GT_FUNCTION(0x089F3C40u, func_089F3C40, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x280u, 0x4u);
    func_089F3B58(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F3C90u, func_089F3C90, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089F3C40(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089F3D20u, func_089F3D20, Word, (Game &game, u32 self)) {
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    Frame frame(game, 0x20u);

    put(game, self, 0x08CC8288u);
    put(game, self + 0x38u, 0x08CC84C4u);

    for (u32 offset = 0x268u; offset >= 0x24Cu; offset -= 4u) gt_core_holder_destroy(game, self + offset);

    u32 slot = 7u;
    for (u32 offset = 0x248u; offset >= 0x22Cu; offset -= 4u, --slot) {
        const u32 characters = word(game, self + offset);
        const u32 rep = characters - 0xCu;
        if (rep == kEmptyRep) continue;
        const s32 references = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (references <= 0) func_08B8542C(game, rep);
    }

    return func_089E2430(game, self);
}

} // namespace gt::game
