// Functions from 08A80000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A80214u, func_08A80214, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A5D5A0(game, self, a1);
    put(game, self, 0x08CD4120u);
}

// --- constructors that only store the vtable (a0 = this) ----------------------------------------------------------
// 0x08A80244: 0x08A5D5A0(this, a1), vtable 0x08CD4120.
GT_FUNCTION(0x08A80244u, func_08A80244, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08A5D5A0(game, self, a1);
        put(game, self, 0x08CD4120u);
        return 0x08CD4120u;
    }
}

GT_FUNCTION(0x08A80274u, func_08A80274, Word, (Game &game, u32 a0)) {
    return func_08A5D40C(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A80280u, func_08A80280, Void, (Game &)) {
}

GT_FUNCTION(0x08A80288u, func_08A80288, Word, (Game &game, u32 first, u32 second)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = func_08A5D444(game, first);
    }
    return func_08A8DC28(game, second, answer);
}

GT_FUNCTION(0x08A802B4u, func_08A802B4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A802BCu, func_08A802BC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A802C4u, func_08A802C4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A802CCu, func_08A802CC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A802D4u, func_08A802D4, Word, (Game &game, u32 a0)) {
    return func_08A5D40C(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A802E0u, func_08A802E0, Word, (Game &game, u32 first, u32 out, u32 second)) {
    // Creates a 0x1C-byte object and returns it through a smart pointer assigned to a1.
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A80608(game, object, second, first);
    put(game, frame.at(0u), object);
    func_08A80B54(game, frame.at(4u), frame.at(0u));
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08A8036Cu, func_08A8036C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4120u);
    return func_08A5D638(game, self);
}

GT_FUNCTION(0x08A8037Cu, func_08A8037C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4120u);
    return func_08A5D638(game, self);
}

GT_FUNCTION(0x08A8038Cu, func_08A8038C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4120u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A803C8u, func_08A803C8, Word, (Game &game)) {
    return word(game, 0x08CFF490u);
}

GT_FUNCTION(0x08A803D4u, func_08A803D4, Word, (Game &game)) {
    return func_08A803C8(game);
}

GT_FUNCTION(0x08A803DCu, func_08A803DC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF490u, answer);
    return result;
}

GT_FUNCTION(0x08A80400u, func_08A80400, Word, (Game &game)) {
    put(game, 0x08CFF490u, 0u);
    return ((0x08CFF490u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8040Cu, func_08A8040C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF47Cu, 0x08CB14D0u, 0x1Cu, 0x08A803DCu, 0x08A80EC4u, 0x08A80400u);
    }
    return 0xFFFFu;
}

// Formats a name from a record into the string at `out`, through a temporary string stream.
GT_FUNCTION(0x08A80468u, func_08A80468, Word, (Game &game, u32 out, u32 record)) {
    Frame frame(game, 0x30u);
    const u32 stream = frame.at(0x4u);
    func_08AAB5DC(game, stream);
    const u32 first = func_08AABA8C(game, stream, 0x08CB1514u);
    const u32 item = word(game, record + 0x18u);
    if (item == 0u) gt_core_null_object_check(game);
    const u32 name = func_08A5D454(game, item);
    const u32 second = func_08AABA8C(game, first, name);
    func_08AABA8C(game, second, 0x08CB1534u);
    const u32 text = func_08AAB540(game, stream);
    func_08B88F44(game, out, text);
    const u32 data = word(game, frame.at(0x4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 previous = func_08B60804(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(previous) <= 0) func_08B8542C(game, header);
    }
    return out;
}

GT_FUNCTION(0x08A805ACu, func_08A805AC, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, self);
        put(game, self, 0x08CCFA70u);
        func_08A76ABC(game, self + 0x14u, a1);
    }
    return func_08A802CC(game, self + 0x18u, a2);
}

// 0x08A8066C: this->vtable = 0x08CCFA70 after the first call; this+0x14 gets a1; this+0x18 gets a2 through a local.
GT_FUNCTION(0x08A8066Cu, func_08A8066C, Word, (Game &game, u32 self, u32 arg1, u32 arg2)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCFA70u);
    func_08A76ABC(game, self + 0x14u, arg1);
    put(game, frame.at(0u), arg2);
    return func_08A802BC(game, self + 0x18u, frame.at(0u));
}

// func_08A806D0(this, a, b, c) -> the virtual +0x38 (object, a, this + 0x14, b, c) of the object at +0x18;
// func_08A74ABC(this, p, b, c, d) -> func_08A62DC8(*p, this + 0x14, b, c, d).
GT_FUNCTION(0x08A806D0u, func_08A806D0, Word, (Game &game, u32 self, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    const u32 object = word(game, self + 0x18u);
    if (object == 0u) {
        Frame frame(game, 0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, word(game, object)); answer = word(game, object);
    low_word_before(game, answer);
    return call_address(game, word(game, answer + 0x38u), {object, a, self + 0x14u, b, c}).v0;
}

// func_08A806D0 with other constants:
GT_FUNCTION(0x08A80750u, func_08A80750, Word, (Game &game, u32 self, u32 a, u32 b, u32 c)) {
    u32 answer = 0u;
    const u32 object = word(game, self + 0x18u);
    if (object == 0u) {
        Frame frame(game, 0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, word(game, object)); answer = word(game, object);
    low_word_before(game, answer);
    return call_address(game, word(game, answer + 0x34u), {object, a, self + 0x14u, b, c}).v0;
}

// Passes a temporary and the record at +0x14 to the member's virtual +0x38.
GT_FUNCTION(0x08A807D0u, func_08A807D0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08A76AA0(game, frame.at(0x0u));
    const u32 member = word(game, self + 0x18u);
    if (member == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, member) + 0x38u), {member, frame.at(0x0u), self + 0x14u, 0u, 0u});
    return gt_core_holder_destroy(game, frame.at(0x0u));
}

GT_FUNCTION(0x08A80AA0u, func_08A80AA0, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08A803D4(game);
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

GT_FUNCTION(0x08A80B4Cu, func_08A80B4C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A80B54u, func_08A80B54, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A80B5Cu, func_08A80B5C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A80B64u, func_08A80B64, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A80B6Cu, func_08A80B6C, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A80AA0(game, out, source);
}

GT_FUNCTION(0x08A80BACu, func_08A80BAC, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A80AA0(game, out, source);
}

GT_FUNCTION(0x08A80CB8u, func_08A80CB8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCFA70u);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A80CF8u, func_08A80CF8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CCFA70u);
            gt_core_holder_destroy(game, self + 0x18u);
            gt_core_holder_destroy(game, self + 0x18u - 4u);
        }
    }
    return func_08A780B0(game, self);
}

// func_08A80D38(this): deleting destructor (members +0x18 and +0x14, func_08A780B0, 28 bytes).
GT_FUNCTION(0x08A80D38u, func_08A80D38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCFA70u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x18u);
        (void)gt_core_holder_destroy(game, self + 0x14u);
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A80ED0u, func_08A80ED0, Word, (Game &game)) {
    return word(game, 0x08CFF4ACu);
}

GT_FUNCTION(0x08A80EDCu, func_08A80EDC, Word, (Game &game)) {
    return func_08A80ED0(game);
}

GT_FUNCTION(0x08A80EE4u, func_08A80EE4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF4ACu, answer);
    return result;
}

GT_FUNCTION(0x08A80F08u, func_08A80F08, Word, (Game &game)) {
    put(game, 0x08CFF4ACu, 0u);
    return ((0x08CFF4ACu + 0x8000u) & 0xFFFF0000u);
}

// Forwards a2 as the fourth argument with a constant object.
GT_FUNCTION(0x08A80F14u, func_08A80F14, Word, (Game &game, u32 a0, u32, u32 a2)) {
    static_cast<void>(game.rt);
    return func_08A7858C(game, a0, 0x08CF6FA8u, 0x2u, a2);
}

GT_FUNCTION(0x08A80F28u, func_08A80F28, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF498u, 0x08CB158Cu, 0x34u, 0x08A80EE4u, 0x08A82588u, 0x08A80F08u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A80F84u, func_08A80F84, Word, (Game &game, u32 self)) {
    return word(game, self + 40u);
}

GT_FUNCTION(0x08A80F8Cu, func_08A80F8C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A80F94u, func_08A80F94, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A80F9Cu, func_08A80F9C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A80FA4u, func_08A80FA4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A80FACu, func_08A80FAC, Word, (Game &game, u32 holder, u32 source)) {
    // Builds a 0x18-byte node from the object in a1 and hands it to the holder in a0.
    Frame frame(game, 0x30u);
    const u32 shared = word(game, source + 0x20u);
    const u32 node = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, node, 0x08CD1F30u);
    func_08A76AA0(game, node + 4u);
    put(game, node, 0x08CD41C8u);
    put(game, frame.at(0u), source);
    func_08A76AAC(game, node + 8u, frame.at(0u));
    put(game, node + 0x10u, source + 0x18u);
    put(game, node + 0x14u, shared);
    put(game, node + 0xCu, shared);
    func_08A851CC(game, holder, node);
    return holder;
}

GT_FUNCTION(0x08A81048u, func_08A81048, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A80EDC(game);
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

GT_FUNCTION(0x08A810F4u, func_08A810F4, Word, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    return func_08A81048(game, out, source);
}

GT_FUNCTION(0x08A81134u, func_08A81134, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A81048(game, self, argument_value);
}

GT_FUNCTION(0x08A81174u, func_08A81174, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, arg);
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A80EDC(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, word(game, arg));
            result = 1u;
        }
    }
    return result;
}

// func_08A811E0(this): deleting destructor (members +0x30 / +0x2C released, func_08C28648(this + 0x14,
// +0x1C), func_08A780B0, 52 bytes).
GT_FUNCTION(0x08A811E0u, func_08A811E0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CB8798u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x30u);
        (void)gt_core_holder_destroy(game, self + 0x2Cu);
        (void)func_08C28648(game, self + 0x14u, word(game, self + 0x1Cu));
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// 0x08A81380: initialises the record at a0 (vtable 0x08CB8798; its node at +0x14 links to itself, with empty lists at +0x18..+0x28), then
// calls 0x08A812D4 on the frame scratch and 0x08A76ABC / 0x08A5B9EC / 0x08A76AA0 on the sub-objects at +0x2C and +0x30.
GT_FUNCTION(0x08A81380u, func_08A81380, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    const u32 node = self + 0x14u;
    const u32 tail = self + 0x18u;
    put(game, self, 0x08CB8798u);
    put(game, node + 0x10u, tail);
    put(game, node + 0xCu, tail);
    put(game, node + 0x14u, 0u);
    put(game, node + 4u, 0u);
    put(game, node + 8u, 0u);
    put(game, self + 0x14u, self);
    func_08A812D4(game, frame.at(0u));
    func_08A76ABC(game, self + 0x2Cu, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    func_08A76AA0(game, self + 0x30u);
}

GT_FUNCTION(0x08A813F4u, func_08A813F4, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x34u, 0x4u);
    func_08A81380(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A81444u, func_08A81444, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x34u, 4u);
    func_08A81380(game, block);
    put(game, frame.at(0u), block);
    const u32 result = func_08A76AB4(game, self, frame.at(0u));
    return result;
}

// 0x08A81494 (a0 = self): vtable 0x08CB8798, self-linked list head at +0x14, two constructors on a local, returns the last call's v0.
GT_FUNCTION(0x08A81494u, func_08A81494, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CB8798u);
    const u32 head = self + 0x14u;
    const u32 inner = self + 0x18u;
    put(game, head + 0x10u, inner);
    put(game, head + 0x0Cu, inner);
    put(game, head + 0x14u, 0u);
    put(game, head + 4u, 0u);
    put(game, head + 8u, 0u);
    put(game, head, self);
    func_08A812D4(game, sp);
    func_08A76ABC(game, self + 0x2Cu, sp);
    gt_core_holder_destroy(game, sp);
    return func_08A76AA0(game, self + 0x30u);
}

GT_FUNCTION(0x08A81508u, func_08A81508, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A813F4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_08A81548(_, a, n, holder *value): with n == 1, the object func_08A810F4 gives takes the value at +0x2C.
GT_FUNCTION(0x08A81548u, func_08A81548, Void, (Game &game, u32, u32 a1, u32 a2, u32 value)) {
    if (a2 != 1u) return;
    Frame frame(game, 0x20u);
    (void)func_08A810F4(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (value != object + 44u) (void)gt_core_holder_reset(game, object + 44u, word(game, value));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A815B8 (a0 = the caller's holder): builds a temporary at sp, and when the object its word 0 points to has a zero
// word at +0x28, emits a true bool into sp + 4 (sltiu $a1, $a1, 1); then resets a0 and destroys both holders.
GT_FUNCTION(0x08A815B8u, adhoc_init_27E3E4_empty, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temp = frame.at(0u) + 4u;
    func_08A810F4(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_bool_object(game, temp, word(game, object + 0x28u) == 0u ? 1u : 0u);
    if (out != temp) gt_core_holder_reset(game, out, word(game, temp));
    gt_core_holder_destroy(game, temp);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A8163C(holder *out, a, mode, b): in mode 0 only, out = an int value of the +0x28 of the object
// func_08A810F4 gives.
GT_FUNCTION(0x08A8163Cu, func_08A8163C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    if (a2 != 0u) return;
    {
        const u32 out = a0;
        Frame frame(game, 0x20u);
        (void)func_08A810F4(game, frame.at(0u), a1);
        const u32 object = word(game, frame.at(0u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_integer_object(game, frame.at(4u), word(game, object + 40u));
        if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
        (void)gt_core_holder_destroy(game, frame.at(4u));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

GT_FUNCTION(0x08A816C4u, func_08A816C4, Void, (Game &game, u32 self, u32 receiver_slot)) {
    Frame frame(game, 0x40u);
    const u32 sentinel = self + 0x18u;
    const u32 array_value = frame.at(4u);
    const u32 node_value = frame.at(8u);
    u32 node = word(game, self + 0x20u);
    while (node != sentinel) {
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        const u32 block = func_08A5BC20(game, 8u, 4u);
        put(game, frame.at(0x14u), block + 8u);
        put(game, frame.at(0xCu), block);
        put(game, frame.at(0x10u), block);
        func_08A76AA0(game, array_value);
        func_08B85AF4(game, block, 2u, array_value);
        gt_core_holder_destroy(game, array_value);
        u32 target = word(game, frame.at(0xCu));
        put(game, frame.at(0x10u), target + 8u);
        if (target != node + 0x10u) {
            gt_core_holder_reset(game, target, word(game, node + 0x10u));
            target = word(game, frame.at(0xCu));
        }
        if (target + 4u != node + 0x14u) gt_core_holder_reset(game, target + 4u, word(game, node + 0x14u));
        func_08A76AA0(game, node_value);
        const u32 receiver = word(game, receiver_slot);
        if (receiver == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, receiver);
        const u32 slot = word(game, table + 0xCCu);
        call_address(game, slot, {receiver, node_value, 2u, word(game, frame.at(0xCu))});
        node = func_08B5F100(game, node);
        gt_core_holder_destroy(game, node_value);
        func_08B856B0(game, word(game, frame.at(0xCu)), word(game, frame.at(0x10u)), frame.at(0u));
        const u32 begin = word(game, frame.at(0xCu));
        if (begin != 0u) func_08A5BC54(game, begin);
    }
}

GT_FUNCTION(0x08A819B4u, func_08A819B4, Word, (Game &game, u32 scope, u32 iterable_ref)) {
    Frame frame(game, 0x50u);
    const u32 value = frame.at(0x0u);     // the value Ref
    const u32 key = frame.at(0x4u);       // the key Ref
    const u32 iterator = frame.at(0x8u);  // the iterator Ref
    const u32 current = frame.at(0xCu);   // the current Ref
    const u32 found = frame.at(0x10u);    // the lookup's Ref

    u32 iterable = word(game, iterable_ref);
    if (iterable == 0u) (void)gt_core_null_object_check(game);
    call_slot(game, iterable, 0xA8u, {iterator, iterable});

    for (;;) {
        u32 holder = word(game, iterator);
        if (holder == 0u) (void)gt_core_null_object_check(game);
        u32 inner = word(game, holder + 0x14u);
        if (call_pointer(game, word(game, word(game, inner) + 0x8u), {inner}).v0 == 0u) break;
        inner = word(game, holder + 0x14u);
        call_pointer(game, word(game, word(game, inner) + 0xCu), {inner});

        holder = word(game, iterator);
        if (holder == 0u) (void)gt_core_null_object_check(game);
        func_08A76ABC(game, current, word(game, holder + 0x14u) + 4u);
        u32 object = word(game, current);
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, object) + 0x84u), {key, object, 0u});
        func_08A818A0(game, found, scope, key);
        gt_core_holder_destroy(game, key);

        if (word(game, found) != 0u) {
            object = word(game, current);
            const u32 setter = word(game, word(game, scope) + 0xA0u);
            if (object == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, object) + 0x84u), {value, object, 1u});
            call_pointer(game, setter, {scope, found, value});
            gt_core_holder_destroy(game, value);
        }
        gt_core_holder_destroy(game, found);
        gt_core_holder_destroy(game, current);
    }
    return gt_core_holder_destroy(game, iterator);
}

// func_08A81B74(out, source) -> out: assigned from the entry func_08C29370(source + 0x14, &key) finds for
// the key func_08A818A0(&key, source) gives, or cleared (func_08A76AA0) without one.
GT_FUNCTION(0x08A81B74u, func_08A81B74, Word, (Game &game, u32 out, u32 source, u32 a2)) {
    Frame frame(game, 0x20u);
    (void)func_08A818A0(game, frame.at(0u), source, a2);
    bool found = false;
    if (word(game, frame.at(0u)) != 0u) {
        const u32 entry = func_08C29370(game, source + 0x14u, frame.at(0u));
        if (entry != source + 0x18u) {
            (void)func_08A76ABC(game, out, entry + 0x14u);
            found = true;
        }
    }
    if (!found) (void)func_08A76AA0(game, out);
    (void)gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08A81C60u, func_08A81C60, Word, (Game &game, u32 self, u32 holder)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const u32 iterator_ref = frame.at(8);
    const u32 key_ref = frame.at(0xC);
    const u32 name_ref = frame.at(4);
    const u32 found_ref = frame.at(0x10);
    const u32 value_ref = frame.at(0);
    const u32 collection = word(game, holder);
    if (collection == 0u) {
        return 0u;
    }
    if ((result = call_virtual(game, collection, 0x90u, {collection}).v0) == 0u) return result;
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xA8u, {iterator_ref, object});
    for (;;) {
        object = word(game, iterator_ref);
        if (object == 0u) gt_core_null_object_check(game);
        u32 iterator = word(game, object + 0x14u);
        if (call_virtual(game, iterator, 8u, {iterator}).v0 == 0u) {
            return gt_core_holder_destroy(game, iterator_ref);
        }
        iterator = word(game, object + 0x14u);
        call_virtual(game, iterator, 0xCu, {iterator});
        object = word(game, iterator_ref);
        if (object == 0u) {
            gt_core_null_object_check(game);
        }
        // 08A81D0C: the iterator's +4 holds the key Ref
        func_08A76ABC(game, key_ref, word(game, object + 0x14u) + 4u);
        u32 key = word(game, key_ref);
        if (key == 0u) gt_core_null_object_check(game);
        call_virtual(game, key, 0x84u, {name_ref, key, 0u});
        func_08A818A0(game, found_ref, self, name_ref);
        gt_core_holder_destroy(game, name_ref);
        if (word(game, found_ref) != 0u) {
            key = word(game, key_ref);
            const u32 setter = word(game, word(game, self) + 0xA0u);  // the delay slot loads it even when key is null
            if (key == 0u) gt_core_null_object_check(game);
            call_virtual(game, key, 0x84u, {value_ref, key, 1u});
            call_pointer(game, setter, {self, found_ref, value_ref});
            gt_core_holder_destroy(game, value_ref);
        }
        gt_core_holder_destroy(game, found_ref);
        gt_core_holder_destroy(game, key_ref);
    }
}

GT_FUNCTION(0x08A81F2Cu, func_08A81F2C, Word, (Game &game, u32 a0)) {
    return func_08A81EB4(game, a0);
}

GT_FUNCTION(0x08A81F34u, adhoc_init_27E3E4_clear, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08A810F4(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_08A81EB4(game, object);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A82170(holder *out, a, n, x): with n == 1, out = func_08A8207C of the object func_08A810F4 gives
// and x.
GT_FUNCTION(0x08A82170u, adhoc_init_27E3E4_find, Void, (Game &game, u32 out, u32 a1, u32 a2, u32 x)) {
    if (a2 != 1u) return;
    Frame frame(game, 0x30u);
    (void)func_08A810F4(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A8207C(game, frame.at(4u), object, x);
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A8220C(self, key): map lookup with refresh. The key value made by func_08A818A0 is looked up in the map at
// self+0x14 (func_08C287AC). A hit is checked first: (self+0x14)'s object +0x2C gets slot 0xCC(fresh, 2, {key, entry
// value}) and the fresh value's slot 0x30 decides; zero keeps the hit. A miss, or a non-zero answer, inserts {key, empty}
// at the found place (func_08C28D70). Both calls on the map take it
// from frame+0x20. Returns the node's value address (+0x14). Null objects go to func_08A5BB7C(0x08CB15A0).
GT_FUNCTION(0x08A8220Cu, func_08A8220C, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x60u);
    const u32 map = self + 0x14u;
    const u32 made = frame.at(4u);
    put(game, frame.at(0x20u), map);
    func_08A818A0(game, made, self, key);
    const u32 place = func_08C287AC(game, word(game, frame.at(0x20u)), made);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    u32 node = place;
    bool insert = place == self + 0x18u;
    if (!insert) {
        const u32 owner = word(game, self + 0x14u);
        const u32 fresh = frame.at(8u);
        const u32 pair = frame.at(0x14u);
        func_08A76AA0(game, fresh);
        func_08A76AA0(game, pair);
        func_08A76AA0(game, pair + 4u);
        gt_core_holder_reset(game, pair, word(game, made));
        gt_core_holder_reset(game, pair + 4u, word(game, place + 0x10u));
        const u32 checker = checked(word(game, owner + 0x2Cu));
        call_virtual(game, checker, 0xCCu, {checker, fresh, 2u, pair});
        const u32 answer_object = checked(word(game, fresh));
        const u32 answer = call_virtual(game, answer_object, 0x30u, {answer_object}).v0;
        gt_core_holder_destroy(game, pair + 4u);
        gt_core_holder_destroy(game, pair);
        gt_core_holder_destroy(game, fresh);
        insert = answer != 0u;
    }
    if (insert) {
        const u32 empty = frame.at(0u);
        const u32 entry = frame.at(0xCu);
        func_08A76AA0(game, empty);
        func_08A76ABC(game, entry, made);
        func_08A76ABC(game, entry + 4u, empty);
        node = func_08C28D70(game, word(game, frame.at(0x20u)), place, entry);
        gt_core_holder_destroy(game, entry + 4u);
        gt_core_holder_destroy(game, entry);
        gt_core_holder_destroy(game, empty);
    }
    gt_core_holder_destroy(game, made);
    return node + 0x14u;
}

// Writes a text description of a node list into a string stream and returns it through `output`.
GT_FUNCTION(0x08A82594u, func_08A82594, Word, (Game &game, u32 output, u32 object)) {
    Frame frame(game, 0x50);
    const u32 sp = frame.at(0);
    const u32 stream = sp + 0xC;
    put(game, sp + 0x10, output);
    const u32 tail = object + 0x14;
    const u32 sentinel = object + 0x18;
    const auto write = [&](u32 to, u32 text) { return func_08AABA8C(game, to, text); };
    const auto release = [&](u32 holder, u32 flag) {
        const u32 text = word(game, holder);
        if (text - 0xC != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, text - 4, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, text - 0xC);
    };
    func_08AAB5DC(game, stream);
    const u32 head = write(stream, 0x08CB1664u);
    const u32 type = call_pointer(game, word(game, word(game, object) + 0x24), {object}).v0;
    write(head, func_08A7BDB0(game, type));
    const u32 line = write(stream, 0x08CB1664u);
    write(func_08AAB8F0(game, line, word(game, tail + 0x14)), 0x08CB1668u);
    write(stream, 0x08CB166Cu);
    u32 node = word(game, tail + 0xC);
    while (node != sentinel) {
        if (word(game, tail + 0xC) != node) write(stream, 0x08CB1670u);
        write(stream, 0x08CB166Cu);
        const u32 key = word(game, node + 0x10);
        if (key == 0) {
            write(stream, 0x08CB1674u);
        } else {
            call_pointer(game, word(game, word(game, key) + 0xC), {sp + 8, key});
            func_08AAB710(game, stream, sp + 8);
            release(sp + 8, sp + 2);
        }
        write(stream, 0x08CB1678u);
        const u32 value = word(game, node + 0x14);
        if (value == 0) {
            write(stream, 0x08CB1674u);
        } else {
            call_pointer(game, word(game, word(game, value) + 0xC), {sp + 4, value});
            func_08AAB710(game, stream, sp + 4);
            release(sp + 4, sp + 1);
        }
        write(stream, 0x08CB167Cu);
        const u32 so_far = func_08AAB540(game, stream);
        if (word(game, word(game, so_far) - 0xC) > 0x80u) {
            write(stream, 0x08CB1680u);
            break;
        }
        node = func_08B5F16C(game, node);
    }
    write(stream, 0x08CB167Cu);
    write(stream, 0x08CB1688u);
    const u32 contents = func_08AAB540(game, stream);
    func_08B88F44(game, word(game, sp + 0x10), contents);
    release(sp + 0xC, sp);
    return word(game, sp + 0x10);
}

// func_08A82864(this, key, out): a lookup in the map at this + 0x14 (a tree whose end node is this + 0x18). func_08A818A0(sp + 4, this, key) makes a key holder (nothing else happens when sp[4] is 0); n = func_08C287AC(this + 0x14, sp + 4) is the node found. When it is not the end node an array of two holders (sp + 0x14, sp + 0x18) is made (func_08A76AA0 each, sp[0x14] = sp[4] and sp[0x18] = n[0x10]
// assigned with func_08A5BAD8 unless the destination is the source), o = this[0x14][0x2C] (null: func_08A5BB7C(D_08CB15A0 (0x08CB15A0)) first) runs its virtual slot 0xCC with (sp + 8, 2, the array) and p = sp[8] (null: D_08CB15A0) its virtual slot 0x30; the array is destroyed from its end and sp + 8 too. A non-zero answer (or the end node found) inserts: holders sp + 0xC (a copy of sp + 4) and
// sp + 0x10 (a copy of sp[0]) and n' = func_08C28D70(sp[0x20] (this + 0x14), n, sp + 0xC), all three destroyed. Then *out (func_08A5BAD8(n + 0x14, *out) unless it is out) is assigned and sp + 4 destroyed. v0 = the last callee's.
// The delay slot of the jal after the insertion call sets s1 (the destination of the final assignment) to its result.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, frame.at(4u)) != 0u) {`; `if (pair != holder) (void)call_set(rt, ctx, 0x08A5BAD8u, {pair, word(rt, frame.at(4u))});`; `if (frame.at(0x18u) != node + 0x10u) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x18u), word(rt, node +...`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});`; `if (insert) {`; `if (target != out) (void)call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, out)});`
GT_FUNCTION(0x08A82864u, func_08A82864, Word, (Game &game, u32 self, u32 key, u32 out)) {
    Frame frame(game, 0x60u);
    const u32 holder = frame.at(4u);
    put(game, frame.at(0x24u), out);
    func_08A818A0(game, holder, self, key);
    if (word(game, frame.at(4u)) != 0u) {
        put(game, frame.at(0x20u), self + 0x14u);
        const u32 node = func_08C287AC(game, self + 0x14u, holder);
        u32 destination = node;  // s1
        bool insert = true;
        if (self + 0x18u != node) {
            const u32 pair = frame.at(0x14u), results = frame.at(8u), first = word(game, self + 0x14u);
            func_08A76AA0(game, results);
            for (u32 cell = pair; cell != frame.at(0x1Cu); cell += 4u) (void)func_08A76AA0(game, cell);
            if (pair != holder) (void)gt_core_holder_reset(game, pair, word(game, frame.at(4u)));
            if (frame.at(0x18u) != node + 0x10u) (void)gt_core_holder_reset(game, frame.at(0x18u), word(game, node + 0x10u));
            u32 object = word(game, first + 0x2Cu);
            if (object == 0u) (void)gt_core_null_object_check(game);
            call_slot(game, object, 0xCCu, {object, results, 2u, pair});
            object = word(game, frame.at(8u));
            if (object == 0u) (void)gt_core_null_object_check(game);
            const u32 answer = call_pointer(game, word(game, word(game, object) + 0x30u), {object}).v0;
            u32 cell = frame.at(0x1Cu);
            do {
                cell -= 4u;
                gt_core_holder_destroy(game, cell);
            } while (cell != pair);
            gt_core_holder_destroy(game, results);
            insert = answer != 0u;
        }
        if (insert) {
            const u32 copy = frame.at(0xCu), second = frame.at(0x10u);
            func_08A76AA0(game, frame.at(0u));
            func_08A76ABC(game, copy, holder);
            func_08A76ABC(game, second, frame.at(0u));
            const u32 made = func_08C28D70(game, word(game, frame.at(0x20u)), node, copy);
            destination = made;  // the delay slot of the next jal
            gt_core_holder_destroy(game, second);
            gt_core_holder_destroy(game, copy);
            gt_core_holder_destroy(game, frame.at(0u));
        }
        const u32 target = destination + 0x14u;
        if (target != out) (void)gt_core_holder_reset(game, target, word(game, out));
    }
    return gt_core_holder_destroy(game, holder);
}

GT_FUNCTION(0x08A82A5Cu, func_08A82A5C, Word, (Game &game)) {
    return word(game, 0x08CFF4C8u);
}

GT_FUNCTION(0x08A82A68u, func_08A82A68, Word, (Game &game)) {
    return func_08A82A5C(game);
}

GT_FUNCTION(0x08A82A70u, func_08A82A70, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF4C8u, answer);
    return result;
}

GT_FUNCTION(0x08A82A94u, func_08A82A94, Word, (Game &game)) {
    put(game, 0x08CFF4C8u, 0u);
    return ((0x08CFF4C8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A82AA0u, func_08A82AA0, Word, (Game &game, u32 self, u32, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self + 0x18u, second);
    put(game, self + 0x1Cu, third);
    put(game, self, 0x08CBBD00u);
    return 0x08CBBD00u;
}

// Calls 0x08A76ACC with the caller's a0-a3 (the object is a0); then the object gets the vtable 0x08CBBD00 and the words a2 (+0x18) and a3 (+0x1C).
GT_FUNCTION(0x08A82AF0u, func_08A82AF0, Void, (Game &game, u32 object, u32, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, object);
    put(game, object + 0x18u, first);
    put(game, object + 0x1Cu, second);
    put(game, object, 0x08CBBD00u);
}

// 0x08A82B40 (76 B): as 0x08A5D7F0 with vtable 0x08CBBD00.
GT_FUNCTION(0x08A82B40u, func_08A82B40, Word, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x10u);
    func_08A782D8(game, dst, src);
    const u32 first = word(game, src + 0x18u);
    const u32 second = word(game, src + 0x1Cu);
    put(game, dst + 0x18u, first);
    put(game, dst + 0x1Cu, second);
    put(game, dst, 0x08CBBD00u);
    return first;
}

GT_FUNCTION(0x08A82B8Cu, func_08A82B8C, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A782D8(game, self, source);
    const u32 first = word(game, source + 0x18u);
    const u32 second = word(game, source + 0x1Cu);
    put(game, self + 0x18u, first);
    put(game, self + 0x1Cu, second);
    put(game, self, 0x08CBBD00u);
    return first;
}

// 0x08A82BD8: the same copy.
GT_FUNCTION(0x08A82BD8u, func_08A82BD8, Word, (Game &game, u32 dst, u32 src)) {
    Frame frame(game, 0x10u);
    if (dst != src) {
        func_08A781D4(game, dst, src);
        const u32 first = word(game, src + 0x18u);
        const u32 second = word(game, src + 0x1Cu);
        put(game, dst + 0x18u, first);
        put(game, dst + 0x1Cu, second);
    }
    return dst;
}

GT_FUNCTION(0x08A82C24u, func_08A82C24, Void, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    put(game, a0 + 0x18u, a2);
    put(game, a0 + 0x1Cu, a3);
}

GT_FUNCTION(0x08A82C30u, func_08A82C30, Void, (Game &)) {
}

GT_FUNCTION(0x08A82C38u, func_08A82C38, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x18u), word(game, a0 + 0x1Cu));
}

// func_08A5D8F4 with other constants:
GT_FUNCTION(0x08A82C44u, func_08A82C44, Word, (Game &game, u32 a0)) {
    const u32 high = word(game, a0 + 0x1Cu);
    const u32 low = word(game, a0 + 0x18u);
    return (low | high) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A82C68u, func_08A82C68, Word, (Game &game, u32 self)) {
    return word(game, self + 24u);
}

GT_FUNCTION(0x08A82C70u, func_08A82C70, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x18u), word(game, a0 + 0x1Cu));
}

GT_FUNCTION(0x08A82C7Cu, func_08A82C7C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 24u);
}

GT_FUNCTION(0x08A82C84u, func_08A82C84, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x18u);
}

GT_FUNCTION(0x08A82C8Cu, func_08A82C8C, Word, (Game &game, u32 self)) {
    return word(game, self + 24u);
}

GT_FUNCTION(0x08A82C94u, func_08A82C94, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x18u), word(game, a0 + 0x1Cu));
}

GT_FUNCTION(0x08A82CC0u, func_08A82CC0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B6EE80(game, word(game, self + 24u), word(game, self + 28u)));
}

GT_FUNCTION(0x08A82CE0u, func_08A82CE0, Word, (Game &game, u32 self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, word(game, word(game, self) + 0xD8u), {self, index}).v0;
    }
    kept_v1 = index < count ? self + 24u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A82DECu, func_08A82DEC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF4B4u, 0x08CB1694u, 0x20u, 0x08A82A70u, 0x08A84394u, 0x08A82A94u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A82E48u, func_08A82E48, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A82E50u, func_08A82E50, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A82E58u, func_08A82E58, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A82E60u, func_08A82E60, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A82F70u, func_08A82F70, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A82EC0(game, out, source);
}

// 0x08A81134: call 0x08A76AB4; tail 0x08A81048.
// 0x08A83044: call 0x08A76AB4; tail 0x08A82EC0.
GT_FUNCTION(0x08A83044u, func_08A83044, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A82EC0(game, object, argument_value);
}

// 0x08A830F0 (a0 = self, a2, a3): as 0x08A5DE78 with constructor 0x08A82AF0.
GT_FUNCTION(0x08A830F0u, func_08A830F0, Word, (Game &game, u32 self, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x20u, 4u);
    func_08A82AF0(game, block, 4u, a2, a3);
    put(game, sp, block);
    return func_08A76AB4(game, self, sp);
}

// func_08A83248(result, source) -> result: like func_08A5FB60 with func_08A83160(temp, source, source->+0x18, source->+0x1C).
GT_FUNCTION(0x08A83248u, func_08A83248, Word, (Game &game, u32 result, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_08A83160(game, temporary, source, word(game, source + 0x18u), word(game, source + 0x1Cu));
    func_08A76ABC(game, result, temporary);
    gt_core_holder_destroy(game, temporary);
    return result;
}

// 0x08A83290 (a0 = container): allocates 0x20 bytes (alignment 4), constructs with 0x08A82AF0(block, 0, 0, 0), then
// 0x08A76AB4(this, &block). v0 = that last call's answer.
GT_FUNCTION(0x08A83290u, func_08A83290, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 allocated = func_08A5BC20(game, 0x20u, 4u);
    func_08A82AF0(game, allocated, 0u, 0u, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A832E8u, func_08A832E8, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 node = func_08A5BC20(game, 0x20u, 4u);
    func_08A82AF0(game, node, 4u, 0u, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A83340u, func_08A83340, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A832E8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A83380u, func_08A83380, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBBD00u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A83390u, func_08A83390, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBBD00u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A833A0u, func_08A833A0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBBD00u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// 0x08A8350C (a0 = an object, a1 = a result slot, a3 = a pointer to a pointer to a source): the source's virtual slot 0x40
// gives a 64-bit value (v1:v0) that is multiplied by the object's pair (+0x18, +0x1C); the two words of the product go to
// 0x08A83160 with a block on the frame, which is then copied over a1 (0x08A5BAD8) unless it is a1, and released (0x08A5B9EC).
GT_FUNCTION(0x08A8350Cu, func_08A8350C, Word, (Game &game, u32 self, u32 slot, u32, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 source = word(game, holder);
    const u32 low_factor = word(game, self + 0x18u);
    const u32 high_factor = word(game, self + 0x1Cu);
    if (source == 0u) gt_core_null_object_check(game);
    const GuestResult size = call_virtual(game, source, 0x40u, {source});
    const u64 product = static_cast<u64>(low_factor) * size.v0;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32) + low_factor * size.v1 + size.v0 * high_factor;
    func_08A83160(game, frame.at(0), size.a1, product_low, product_high);
    if (slot != frame.at(0)) gt_core_holder_reset(game, slot, word(game, frame.at(0)));
    return gt_core_holder_destroy(game, frame.at(0));
}

// 0x08A83758 (a0 = a pair holder, a1 = a result slot, a3 = pointer to an object): the 64-bit values map through 0x08B6EE80 /
// 0x08B6683C / 0x08B6F300 and 0x08A83160(frame, ..., result) builds a frame string that is copied to the slot and released;
// the object (null asserts with 0x08CB168C) supplies the second operand through its vtable slot 0x40.
GT_FUNCTION(0x08A83758u, func_08A83758, Word, (Game &game, u32 holder, u32 slot, u32, u32 object_pointer)) {
    Frame frame(game, 0x30u);
    const u64 left = func_08B6EE80(game, word(game, holder + 0x18u), word(game, holder + 0x1Cu));
    const u32 object = word(game, object_pointer);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult asked = call_virtual(game, object, 0x40u, {object});
    const u64 right = func_08B6EE80(game, asked.v0, asked.v1);
    const u64 sum = func_08B6683C(game, static_cast<u32>(left), static_cast<u32>(left >> 32), static_cast<u32>(right), static_cast<u32>(right >> 32));
    const u64 mapped = func_08B6F300(game, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
    func_08A83160(game, frame.at(0), static_cast<u32>(sum >> 32), static_cast<u32>(mapped), static_cast<u32>(mapped >> 32));
    if (slot != frame.at(0)) gt_core_holder_reset(game, slot, word(game, frame.at(0)));
    return gt_core_holder_destroy(game, frame.at(0));
}

GT_FUNCTION(0x08A83B70u, func_08A83B70, Word, (Game &game, u32 pair_value, u32 out, u32, u32 holder_ref)) {
    Frame frame(game, 0x30u);
    const u32 low = word(game, pair_value + 0x18u);
    const u32 high = word(game, pair_value + 0x1Cu);
    const u32 object = word(game, holder_ref);
    if (object == 0u) gt_core_null_object_check(game);
    // `lw v1, 0(s0)` loads the vtable into v1 and `lw v0, 0x40(v1)` the slot into v0 before the `jalr`: the callee
    // enters with v1 = vtable, v0 = its own address, a0 = the object.
    const u32 vtable = word(game, object);
    high_word_before(game, vtable);
    const GuestResult loaded = call_pointer(game, word(game, vtable + 0x40u), {object});
    // The asm sets a1 = 0 when loaded < pair_value (signed high word, then unsigned low word) and a1 = 1 otherwise.
    const bool less = static_cast<s32>(loaded.v1) < static_cast<s32>(high) || (loaded.v1 == high && loaded.v0 < low);
    adhoc_new_bool_object(game, frame.at(0u), less ? 0u : 1u);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A83C70u, func_08A83C70, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 negated_low = 0u - word(game, self + 0x18u);
    const u32 borrow = negated_low != 0u ? 1u : 0u;
    const u32 negated_high = 0u - word(game, self + 0x1Cu) - borrow;
    func_08A83160(game, slot, borrow, negated_low, negated_high);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A83160(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
GT_FUNCTION(0x08A83CC8u, func_08A83CC8, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08A83160(game, slot, out, word(game, self + 0x18u), word(game, self + 0x1Cu));
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A83D10: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A83160 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
GT_FUNCTION(0x08A83D10u, func_08A83D10, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, self + 0x18u);
    const u32 next = low + 1u;
    const u32 carry = next < low ? 1u : 0u;
    const u32 high = carry + word(game, self + 0x1Cu);
    put(game, self + 0x18u, next);
    put(game, self + 0x1Cu, high);
    func_08A83160(game, frame.at(0u), carry, next, high);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A83FB8: the exclusive OR again, with 0x08A83160 making the value and this module's assert text.
GT_FUNCTION(0x08A83FB8u, func_08A83FB8, Word, (Game &game, u32 self, u32 destination, u32, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, source);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, word(game, object));  // the vtable: the high word of a method that returns none
    const GuestResult limits = call_pointer(game, word(game, word(game, object) + 0x50u), {object});
    func_08A83160(game, frame.at(0u), limits.a1, low ^ limits.v0, high ^ limits.v1);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
