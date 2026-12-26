// Functions from 08A70000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A701B8u, func_08A701B8, Word, (Game &game)) {
    return word(game, 0x08CFF37Cu);
}

GT_FUNCTION(0x08A701C4u, func_08A701C4, Word, (Game &game)) {
    return func_08A701B8(game);
}

GT_FUNCTION(0x08A701CCu, func_08A701CC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF37Cu, answer);
    return result;
}

GT_FUNCTION(0x08A701F0u, func_08A701F0, Word, (Game &game)) {
    put(game, 0x08CFF37Cu, 0u);
    return ((0x08CFF37Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A701FCu, func_08A701FC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF368u, 0x08CB08ECu, 0x1Cu, 0x08A701CCu, 0x08A70934u, 0x08A701F0u);
    }
    return 0xFFFFu;
}

// Sets a field of the linked object, when there is one.
GT_FUNCTION(0x08A70258u, func_08A70258, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 linked = word(game, a0 + 0x14u);
    if (linked != 0u) put(game, linked + 0x14u, a1);
    return linked;
}

GT_FUNCTION(0x08A7026Cu, func_08A7026C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A70274u, func_08A70274, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A7027Cu, func_08A7027C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A70284u, func_08A70284, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A7028Cu, func_08A7028C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A701C4(game);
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

GT_FUNCTION(0x08A70338u, func_08A70338, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A7028C(game, out, source);
}

// 0x08A70378: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A7028C(a0, a1).
GT_FUNCTION(0x08A70378u, func_08A70378, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A7028C(game, self, other);
}

GT_FUNCTION(0x08A703B8u, func_08A703B8, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, arg);
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A701C4(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, word(game, arg));
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A70424u, func_08A70424, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    return object == 0u ? 4u : word(game, object + 0x14u);
}

GT_FUNCTION(0x08A704C8u, adhoc_init_26C820_close, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_08A70338(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x10Cu), {object});
    return gt_core_holder_destroy(game, sp);
}

// 0x08A705F8 (a0 = the destination string slot, a1 = a pass-through argument, a2 = the mode, a3 = the pair object): only mode 3 does anything (v0 = 3 otherwise).
// 0x08A76ABC(frame + 8, pair) builds a temporary; the pair holds two objects (+4 and +8) whose virtual +0x3C gives a first and a second length; the temporary's virtual
// +0xD8 gives its size, and when the first length is below it the second length is cut to the size left (or left alone while the size covers the sum). With
// 0x08A71E70(frame + 4, argument) a result is built through the pair's virtual +0xDC(temporary, first length) and the +0x10C handler of the new object (object, that,
// second length); a size not above the first length gives 0. Every null object calls the error function 0x08A5BB7C (0x08CB08E4, or 0x08CB08FC for the new object)
// before it is read. At the end 0x08A85B1C(frame, result) fills the frame result, which goes through 0x08A5BAD8(destination, frame word) unless the destination is the
// frame itself, then both temporaries are 0x08A5B9EC'd. v0 = the last callee's.
GT_FUNCTION(0x08A705F8u, adhoc_init_26C820_write, Word, (Game &game, u32 destination, u32 argument_value, u32 mode, u32 pair_value)) {
    Frame frame(game, 0x40u);
    if (mode != 3u) return 3u;
    // A pointer read after the error call that guards it (the call never returns in practice, but the read happens as in the original).
    const auto checked = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
        return pointer;
    };
    const u32 temporary = frame.at(0x8u);
    func_08A76ABC(game, temporary, pair_value);
    const u32 first_object = checked(word(game, pair_value + 0x4u), 0x08CB08E4u);
    const u32 first_length = call_pointer(game, word(game, word(game, first_object) + 0x3Cu), {first_object}).v0;
    const u32 second_object = checked(word(game, pair_value + 0x8u), 0x08CB08E4u);
    u32 second_length = call_pointer(game, word(game, word(game, second_object) + 0x3Cu), {second_object}).v0;
    u32 result = 0u;
    u32 holder = checked(word(game, frame.at(0x8u)), 0x08CB08E4u);
    u32 size = call_pointer(game, word(game, word(game, holder) + 0xD8u), {holder}).v0;
    if (first_length < size) {
        const u32 sum = first_length + second_length;
        holder = checked(word(game, frame.at(0x8u)), 0x08CB08E4u);
        size = call_pointer(game, word(game, word(game, holder) + 0xD8u), {holder}).v0;
        if (size < sum) {
            holder = checked(word(game, frame.at(0x8u)), 0x08CB08E4u);
            size = call_pointer(game, word(game, word(game, holder) + 0xD8u), {holder}).v0;
            second_length = size - first_length;
        }
        const u32 built = frame.at(0x4u);
        func_08A71E70(game, built, argument_value);
        const u32 object = checked(word(game, frame.at(0x4u)), 0x08CB08FCu);
        const u32 handler = word(game, word(game, object) + 0x10Cu);
        holder = checked(word(game, frame.at(0x8u)), 0x08CB08E4u);
        const u32 piece = call_pointer(game, word(game, word(game, holder) + 0xDCu), {holder, first_length}).v0;
        result = call_pointer(game, handler, {object, piece, second_length}).v0;
        gt_core_holder_destroy(game, built);
    }
    adhoc_new_integer_object(game, frame.at(0x0u), result);
    if (destination != frame.at(0x0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x0u)));
    gt_core_holder_destroy(game, frame.at(0x0u));
    return gt_core_holder_destroy(game, temporary);
}

// The source pointer is a member: a1 = a1 + 0x18 / + 0x14.
GT_FUNCTION(0x08A707F4u, func_08A707F4, Word, (Game &game, u32 self, u32 a1)) {
    u32 argument1 = a1 + 0x18u;
    Frame frame(game, 0x10u);
    func_08B88F44(game, self, argument1);
    return self;
}

// 0x08A70AC4 (a0 = object, a1 = member source): base 0x08A76ACC, vtable at +0, 0x08A71E28(+0x14, a1), then the second
// vtable at +0x18. v0 = that vtable constant.
GT_FUNCTION(0x08A70AC4u, func_08A70AC4, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCD860u);
    func_08A71E28(game, self + 0x14u, other);
    put(game, self + 0x18u, 0x08D74FD0u + 0xCu);
    return 0x08D74FD0u + 0xCu;
}

GT_FUNCTION(0x08A70B1Cu, func_08A70B1C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCD860u);
    func_08A71E28(game, self + 0x14u, a1);
    put(game, self + 0x18u, 0x08D74FDCu);
}

GT_FUNCTION(0x08A70B74u, func_08A70B74, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B855E0(game, a0 + 0x18u, a1);
}

// Notifies the object at +0x14 and replaces it with a new one, then resets the string at +0x18.
GT_FUNCTION(0x08A70B7Cu, func_08A70B7C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 held = self + 0x14u;
    const u32 old = word(game, self + 0x14u);
    if (old != 0u) {
        const u32 table = word(game, old);
        const u32 method = word(game, table + 0x11Cu);
        call_address(game, method, {old});
    }
    func_08A71E18(game, frame.at(0x8u), 0x08CF6ED8u);
    if (held != frame.at(0x8u)) gt_core_holder_reset(game, held, word(game, frame.at(0x8u)));
    gt_core_holder_destroy(game, frame.at(0x8u));
    put(game, frame.at(0x4u), 0x08D74FD0u + 0xCu);
    func_08B855E0(game, self + 0x18u, frame.at(0x4u));
    const u32 text = word(game, frame.at(0x4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 references = func_08B60804(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, header);
    }
}

GT_FUNCTION(0x08A70C44u, func_08A70C44, Word, (Game &game)) {
    return word(game, 0x08CFF398u);
}

GT_FUNCTION(0x08A70C50u, func_08A70C50, Word, (Game &game)) {
    return func_08A70C44(game);
}

GT_FUNCTION(0x08A70C58u, func_08A70C58, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF398u, answer);
    return result;
}

GT_FUNCTION(0x08A70C7Cu, func_08A70C7C, Word, (Game &game)) {
    put(game, 0x08CFF398u, 0u);
    return ((0x08CFF398u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A70C88u, func_08A70C88, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF384u, 0x08CB0994u, 0x24u, 0x08A70C58u, 0x08A719A0u, 0x08A70C7Cu);
    }
    return 0xFFFFu;
}

// Asks a1's source (virtual +0x108) to fill the result at a0, or default-constructs it.
GT_FUNCTION(0x08A70CE4u, func_08A70CE4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, a1 + 0x14u);
    if (source == 0u) {
        func_08B85EB8(game, self, 0x08C8EE78u, frame.at(0u));
    } else {
        call_pointer(game, word(game, word(game, source) + 0x108u), {self, source, frame.at(0u)});
    }
    return self;
}

// 0x08A70D40: appends a1's low byte to the byte queue at a0+0x18. When its word at +4 equals the one at +8 (or, after
// the same check for a null +4, which stores 1) 0x08C24AEC(queue, +4 word, &byte, queue) grows it; otherwise the byte
// is stored at the pointer and the pointer advanced by 1. v0 is the queue's word at +8 (the grow call's result there).
GT_FUNCTION(0x08A70D40u, func_08A70D40, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 queue = a0 + 0x18u;
    const u32 value = a1 & 0xFFu;
    put8(game, frame.at(0x0u), value);
    const u32 begin = word(game, queue + 0x4u), capacity = word(game, queue + 0x8u);
    if (begin == capacity) {
        return func_08C24AEC(game, queue, begin, frame.at(0x0u));
    }
    if (begin == 0u) {
        put(game, queue + 0x4u, 1u);
        return capacity;
    }
    put8(game, begin, value);
    put(game, queue + 0x4u, word(game, queue + 0x4u) + 1u);
    return capacity;
}

// If *(self+0x14) is non-null, stores a1 there.
GT_FUNCTION(0x08A70D9Cu, func_08A70D9C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 target = word(game, a0 + 0x14u);
    if (target != 0u) put(game, target + 0x14u, a1);
    return target;
}

GT_FUNCTION(0x08A70E1Cu, func_08A70E1C, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08A70C50(game);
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

GT_FUNCTION(0x08A70EC8u, func_08A70EC8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A70ED0u, func_08A70ED0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A70ED8u, func_08A70ED8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A70EE0u, func_08A70EE0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A70EE8u, func_08A70EE8, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A70E1C(game, out, source);
}

GT_FUNCTION(0x08A70F28u, func_08A70F28, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A70E1C(game, out, source);
}

GT_FUNCTION(0x08A70F68u, func_08A70F68, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A70F74u, func_08A70F74, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

// func_08A704C8 with other constants:
GT_FUNCTION(0x08A70F80u, adhoc_init_26D844_close, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_08A70F28(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x10Cu), {object});
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08A71064u, func_08A71064, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    return object == 0u ? 4u : word(game, object + 0x14u);
}

// 0x08A7107C: 0x08A71064(self) decides: non-zero returns -1; zero calls the vtable entry +0x108 with (self, &flag, 1, -1) and returns
// the flag byte when that call returns exactly 1, else -1.
GT_FUNCTION(0x08A7107Cu, func_08A7107C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 result = 0xFFFFFFFFu;
    if (func_08A71064(game, self) == 0u) {
        const u32 entry = word(game, word(game, self) + 0x108u);
        put8(game, frame.at(0u), 0u);
        if (call_pointer(game, entry, {self, frame.at(0u), 1u, 0xFFFFFFFFu}).v0 == 1u) result = u8_at(game, frame.at(0u));
    }
    return result;
}

GT_FUNCTION(0x08A710DCu, func_08A710DC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_08A7107C(game, self);
    func_08A70D40(game, self, handle);
    return handle;
}

// Block holder destructor: vtable 0x08CCD748, fill 0x08C249F8, free the block, release the member at + 0x14, base 0x08A780B0 (helper release_block_holder).
GT_FUNCTION(0x08A716A4u, func_08A716A4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD748u);
    func_08C249F8(game, word(game, self + 0x18u), word(game, self + 0x1Cu));
    const u32 begin = word(game, self + 0x18u);
    if (begin != 0u) func_08A5BC54(game, begin);
    gt_core_holder_destroy(game, self + 0x14u);
    return func_08A780B0(game, self);
}

// Block holder destructor: vtable 0x08CCD748, fill 0x08C249F8, free the block, release the member at + 0x14, base 0x08A780B0 (helper release_block_holder).
GT_FUNCTION(0x08A7171Cu, func_08A7171C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD748u);
    func_08C249F8(game, word(game, self + 0x18u), word(game, self + 0x1Cu));
    const u32 begin = word(game, self + 0x18u);
    if (begin != 0u) func_08A5BC54(game, begin);
    gt_core_holder_destroy(game, self + 0x14u);
    return func_08A780B0(game, self);
}

// 0x08A71794 (a0 = object, a1 = member source): base 0x08A76ACC, vtable at +0, 0x08A71E28(+0x14, a1), then three zero
// words at +0x18..+0x20. v0 = the address of that zero block (this + 0x18).
GT_FUNCTION(0x08A71794u, func_08A71794, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCD748u);
    func_08A71E28(game, self + 0x14u, other);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x18u + 8u, 0u);
    put(game, self + 0x18u + 4u, 0u);
    return self + 0x18u;
}

GT_FUNCTION(0x08A717ECu, func_08A717EC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCD748u);
    func_08A71E28(game, self + 0x14u, a1);
    const u32 tail_block = self + 0x18u;
    put(game, self + 0x18u, 0u);
    put(game, tail_block + 8u, 0u);
    put(game, tail_block + 4u, 0u);
}

GT_FUNCTION(0x08A719ACu, func_08A719AC, Word, (Game &game)) {
    return word(game, 0x08CFF3B4u);
}

GT_FUNCTION(0x08A719B8u, func_08A719B8, Word, (Game &game)) {
    return func_08A719AC(game);
}

GT_FUNCTION(0x08A719C0u, func_08A719C0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF3B4u, answer);
    return result;
}

GT_FUNCTION(0x08A719E4u, func_08A719E4, Word, (Game &game)) {
    put(game, 0x08CFF3B4u, 0u);
    return ((0x08CFF3B4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A719F0u, func_08A719F0, Void, (Game &game, u32 self)) {
    constexpr u32 kVtableD618 = 0x08CCD618u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A76ACC(game, self);
    }
    put(game, self, kVtableD618);
    put(game, self + 0x14u, 2u);
    put(game, self + 0x18u, 0u);
}

// 0x08A71A2C: base 0x08A76ACC(this); vtable at this, +0x14 = 2, +0x18 = 0; v0 = vtable.
GT_FUNCTION(0x08A71A2Cu, func_08A71A2C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCD618u);
    put(game, self + 0x14u, 2u);
    put(game, self + 0x18u, 0u);
    return 0x08CCD618u;
}

// func_08A71A68(this) -> the byte the virtual +0x110 reads (this, &byte, 1, -1) when it returns 1;
// -1 when it doesn't, or when +0x14 is set.
GT_FUNCTION(0x08A71A68u, func_08A71A68, Word, (Game &game, u32 self)) {
    u32 value = 0xFFFFFFFFu;
    if (word(game, self + 0x14u) == 0u) {
        Frame frame(game, 0x20u);
        put8(game, frame.at(0u), 0u);
        const u32 read = call_pointer(game, word(game, word(game, self) + 0x110u), {self, frame.at(0u), 1u, 0xFFFFFFFFu}).v0;
        if (read == 1u) value = u8_at(game, frame.at(0u));
    }
    return value;
}

// The byte argument goes into the frame slot and to the virtual at vtable +0x10C with a2 = 1; unless that returns 1,
// self +0x14 becomes 2 (v0 = 2 and v1 = 1 either way).
GT_FUNCTION(0x08A71AB8u, func_08A71AB8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    put8(game, slot, a1);
    const u32 answer = call_pointer(game, word(game, word(game, self) + 0x10Cu), {self, slot, 1u}).v0;
    const bool accepted = answer == 1u;
    if (!accepted) put(game, self + 0x14u, 2u);
}

// func_08A71B00(stream, n): writes n as a 1-4 byte variable-length code (the high bits of the first byte
// give the length: 0, 10, 110, 1110) through the stream's virtual +0x10C(stream, bytes, length); n above
// 28 bits writes nothing.
GT_FUNCTION(0x08A71B00u, func_08A71B00, Void, (Game &game, u32 stream, u32 n)) {
    Frame frame(game, 0x20u);
    const u32 bytes = frame.at(0u);
    u32 length;
    if (n < 0x80u) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((n & 0x7Fu))));
        length = 1u;
    } else if (n < 0x4000u) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((((n >> 8) & 0x3Fu) | 0x80u))));
        put8(game, bytes + 1u, static_cast<u8>(static_cast<u8>(n)));
        length = 2u;
    } else if (n <= 0x1FFFFFu) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((((n >> 16) & 0x1Fu) | 0xC0u))));
        put8(game, bytes + 1u, static_cast<u8>(static_cast<u8>((n >> 8))));
        put8(game, bytes + 2u, static_cast<u8>(static_cast<u8>(n)));
        length = 3u;
    } else if (n <= 0x0FFFFFFFu) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((((n >> 24) & 0xFu) | 0xE0u))));
        put8(game, bytes + 1u, static_cast<u8>(static_cast<u8>((n >> 16))));
        put8(game, bytes + 2u, static_cast<u8>(static_cast<u8>((n >> 8))));
        put8(game, bytes + 3u, static_cast<u8>(static_cast<u8>(n)));
        length = 4u;
    } else {
        return;
    }
    call_pointer(game, word(game, word(game, stream) + 268u), {stream, bytes, length});
}

GT_FUNCTION(0x08A71C9Cu, func_08A71C9C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF3A0u, 0x08CB0A68u, 0x1Cu, 0x08A719C0u, 0x08A724A8u, 0x08A719E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A71CF8u, func_08A71CF8, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A719B8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A71E10u, func_08A71E10, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A71E18u, func_08A71E18, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A71E20u, func_08A71E20, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A71E28u, func_08A71E28, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A71E30u, func_08A71E30, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A71D64(game, out, source);
}

GT_FUNCTION(0x08A71E70u, func_08A71E70, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A71D64(game, out, source);
}

GT_FUNCTION(0x08A71EB0u, func_08A71EB0, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A71EBCu, func_08A71EBC, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A71EC8u, adhoc_init_26E364_close, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_08A71E70(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x11Cu), {object});
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08A71F1Cu, adhoc_init_26E364_flush, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_08A71E70(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x120u), {object});
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08A72308u, func_08A72308, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCD618u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A72318u, func_08A72318, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCD618u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A72328u, func_08A72328, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCD618u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// Fetches a string through a virtual, converts it and assigns it to the output string.
GT_FUNCTION(0x08A724B4u, func_08A724B4, Word, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    func_08A71E70(game, sp + 4u, a1);
    const u32 object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    call_pointer(game, word(game, table + 0x108u), {sp + 8u, object});
    func_08A6D2D4(game, sp + 0xCu, sp + 8u);
    if (out != sp + 0xCu) gt_core_holder_reset(game, out, word(game, sp + 0xCu));
    gt_core_holder_destroy(game, sp + 0xCu);
    const u32 text = word(game, sp + 8u);
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
    return gt_core_holder_destroy(game, sp + 4u);
}

GT_FUNCTION(0x08A72598u, func_08A72598, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A725A0u, func_08A725A0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A5D5A0(game, self, a1);
    put(game, self, 0x08CD3990u);
}

// 0x08A725D0: base 0x08A5D5A0, vtable 0x08CD3990.
GT_FUNCTION(0x08A725D0u, func_08A725D0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A5D5A0(game, self, a1);
    put(game, self, 0x08CD3990u);
    return 0x08CD3990u;
}

// 0x08A72600: func_08A5D444(a0, a1) then func_08A8DC58(a1, its answer).
GT_FUNCTION(0x08A72600u, func_08A72600, Word, (Game &game, u32 first, u32 second)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = func_08A5D444(game, first);
    }
    return func_08A8DC58(game, second, answer);
}

GT_FUNCTION(0x08A7262Cu, func_08A7262C, Void, (Game &)) {
}

GT_FUNCTION(0x08A72634u, func_08A72634, Void, (Game &)) {
}

GT_FUNCTION(0x08A7263Cu, func_08A7263C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A72644u, func_08A72644, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D40C(game, a0, a1);
}

GT_FUNCTION(0x08A7264Cu, func_08A7264C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A5D41C(game, a0, a1);
}

GT_FUNCTION(0x08A72654u, func_08A72654, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3990u);
    return func_08A5D638(game, self);
}

GT_FUNCTION(0x08A72664u, func_08A72664, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3990u);
    return func_08A5D638(game, self);
}

GT_FUNCTION(0x08A72674u, func_08A72674, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3990u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08A72708(stack) -> &items[--count] (items at +0, count at +0x1C).
GT_FUNCTION(0x08A72708u, func_08A72708, Word, (Game &game, u32 a0)) {
    const u32 count = word(game, a0 + 0x1Cu) - 1u;
    put(game, a0 + 0x1Cu, count);
    return word(game, a0) + (count << 2);
}

// func_08A72724(stack) -> &items[top - 1] (the word stack of func_08A7273C).
GT_FUNCTION(0x08A72724u, func_08A72724, Word, (Game &game, u32 a0)) {
    return word(game, a0) + (word(game, a0 + 0x1Cu) << 2) - 4u;
}

// func_08A7273C(stack, n) -> &items[top -= n]: pops n words (items at +0x0, top at +0x1C);
// func_08A6159C(this, n): pops from the stack at +0x3C when n > 0, else returns 0.
GT_FUNCTION(0x08A7273Cu, func_08A7273C, Word, (Game &game, u32 stack, u32 a1)) {
    const u32 top = word(game, stack + 0x1Cu) - a1;
    put(game, stack + 0x1Cu, top);
    return word(game, stack) + (top << 2);
}

// func_08B2080C with other constants:
GT_FUNCTION(0x08A72758u, func_08A72758, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0xCu);
    return word(game, a0 + 0x14u) - kept_v1;
}

// func_08A72768(stack, i) -> &items[base + i] (base at +0xC).
GT_FUNCTION(0x08A72768u, func_08A72768, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0) + ((word(game, a0 + 0xCu) + a1) << 2);
}

GT_FUNCTION(0x08A72780u, func_08A72780, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0) + (a1 << 2);
}

GT_FUNCTION(0x08A72790u, func_08A72790, Word, (Game &game, u32 self)) {
    return word(game, self + 8u);
}

// func_08A72768 with other constants:
GT_FUNCTION(0x08A72798u, func_08A72798, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0) + ((word(game, a0 + 0x8u) + a1) << 2);
}

GT_FUNCTION(0x08A727B0u, func_08A727B0, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x8u);
    return word(game, a0 + 0xCu) - kept_v1;
}

// func_08A72818(a, b, c, d) -> a new (a + b + c + d) * 4 + 32-byte object func_08A726B0 builds, or 0.
GT_FUNCTION(0x08A72818u, func_08A72818, Word, (Game &game, u32 a, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, ((a + b + c + d) << 2) + 32u, 4u);
    if (object != 0u) (void)func_08A726B0(game, object, a, b, c, d);
    return object;
}

// func_08A728A0(this, value*): appends *value at slot +0x1C of the array at +0x0 (keeping the high
// mark at +0x18).
GT_FUNCTION(0x08A728A0u, func_08A728A0, Word, (Game &game, u32 self, u32 value)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 count = word(game, self + 0x1Cu);
    const u32 slot = word(game, self) + (count << 2);
    if (slot != value) {
        {
            Frame frame(game, 0x10u);
            (void)gt_core_holder_reset(game, slot, word(game, value));
        }
        count = word(game, self + 0x1Cu);
    }
    answer = static_cast<s32>(word(game, self + 0x18u)) < static_cast<s32>(count) ? 1u : 0u; result = answer;
    if (answer != 0u) put(game, self + 0x18u, count);
    put(game, self + 0x1Cu, count + 1u);
    return result;
}

// func_08A728FC(stack, n): pops the value stack (data +0x0, top +0x18) down to the frame base +0x14 + n,
// clearing every popped slot to a fresh func_08A76AA0 value.
GT_FUNCTION(0x08A728FCu, func_08A728FC, Void, (Game &game, u32 self, u32 a1)) {
    const u32 floor = word(game, self + 0x14u) + a1;
    Frame frame(game, 0x30u);
    for (u32 top = word(game, self + 0x18u); !(static_cast<s32>(top) < static_cast<s32>(floor)); --top) {
        const u32 slot = word(game, self) + (top << 2);
        (void)func_08A76AA0(game, frame.at(0u));
        if (slot != frame.at(0u)) (void)gt_core_holder_reset(game, slot, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
    put(game, self + 0x18u, floor - 1u);
}

// func_08A729A4(stack, i, const holder *h) -> &items[base + i] after storing *h there (and raising the
// high-water mark at +0x10 to base + i).
GT_FUNCTION(0x08A729A4u, func_08A729A4, Word, (Game &game, u32 stack, u32 a1, u32 source)) {
    const u32 index = word(game, stack + 0xCu) + a1;
    if (static_cast<s32>(word(game, stack + 0x10u)) < static_cast<s32>(index))
        put(game, stack + 0x10u, index);
    const u32 item = word(game, stack) + (index << 2);
    if (item != source) {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_reset(game, item, word(game, source));
    }
    return item;
}

// func_08A729F8(stack, n): pops the value stack (data +0x0, top +0x10) down to the frame base +0xC + n;
// each non-empty slot is cleared and its old value's virtual +0x20 run (a destructor-like release).
GT_FUNCTION(0x08A729F8u, func_08A729F8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 floor = word(game, self + 12u) + a1;
    Frame frame(game, 0x30u);
    for (u32 top = word(game, self + 16u); !(static_cast<s32>(top) < static_cast<s32>(floor)); --top) {
        const u32 offset = top << 2;
        const u32 slot = word(game, self) + offset;
        if (word(game, slot) == 0u) continue;
        (void)func_08A76ABC(game, frame.at(4u), slot);
        const u32 data = word(game, self);
        (void)func_08A76AA0(game, frame.at(0u));
        if (data + offset != frame.at(0u)) (void)gt_core_holder_reset(game, data + offset, word(game, frame.at(0u)));
        (void)gt_core_holder_destroy(game, frame.at(0u));
        const u32 old = word(game, frame.at(4u));
        if (old == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, old) + 0x20u), {old});
        gt_core_holder_destroy(game, frame.at(4u));
    }
    put(game, self + 16u, floor - 1u);
}

// ---- 0x08A72AF4 (a0 = list): reset through 0x08A728FC / 0x08A729F8, then for every entry of the
// array the count at +0xC selects, build a temporary and assign it into the entry. ----
GT_FUNCTION(0x08A72AF4u, func_08A72AF4, Void, (Game &game, u32 list)) {
    Frame frame(game, 0x30u);
    func_08A728FC(game, list, 0u);
    func_08A729F8(game, list, 0u);
    u32 count = word(game, list + 0xCu);
    if (static_cast<s32>(count) <= 0) {
        return;
    }
    u32 index = 0u;
    do {
        const u32 element = word(game, list) + (index << 2);
        func_08A76AA0(game, frame.at(0));
        if (element != frame.at(0)) gt_core_holder_reset(game, element, word(game, frame.at(0)));
        gt_core_holder_destroy(game, frame.at(0));
        count = word(game, list + 0xCu);
        ++index;
          // the loop's slt leaves 0 in v0 on the exit path
    } while (index < count);
}

// func_08A72B94(this): func_08A72AF4(this), then frees the 32 + 4 * count bytes (count at +0x4).
GT_FUNCTION(0x08A72B94u, func_08A72B94, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08A72AF4(game, self);
    }
    func_08A5BC54(game, self);
}

// func_08A72BD8(array, i, const holder *h) -> &items[i] after storing *h there (func_08A5BAD8),
// unless it is h itself.
GT_FUNCTION(0x08A72BD8u, func_08A72BD8, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    const u32 item = word(game, a0) + (a1 << 2);
    if (item != source) {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_reset(game, item, word(game, source));
    }
    return item;
}

// 0x08A72C14 (a0 = self): two setup calls, then for each of the `count` (+0xC, signed) entries of the array at
// +0 call 0x08A76AA0 on a temp, release the entry through 0x08A5BAD8 when it is not the temp's own end, and 0x08A5B9EC.
// v0 = 0 after a loop, else the count (a count <= 0 is returned as is).
GT_FUNCTION(0x08A72C14u, func_08A72C14, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    func_08A728FC(game, self, 0u);
    func_08A729F8(game, self, 0u);
    u32 count = word(game, self + 0xCu);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        do {
            const u32 slot = word(game, self) + (index << 2);
            index += 1u;
            func_08A76AA0(game, frame.at(0u));
            if (slot != frame.at(0u)) gt_core_holder_reset(game, slot, word(game, frame.at(0u)));
            gt_core_holder_destroy(game, frame.at(0u));
            count = word(game, self + 0xCu);
        } while (static_cast<s32>(index) < static_cast<s32>(count));
        return 0u;
    } else {
        return count;
    }
}

GT_FUNCTION(0x08A72CB4u, func_08A72CB4, Word, (Game &game)) {
    return word(game, 0x08CFF3D8u);
}

GT_FUNCTION(0x08A72CC0u, func_08A72CC0, Word, (Game &game)) {
    return func_08A72CB4(game);
}

GT_FUNCTION(0x08A72CC8u, func_08A72CC8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF3D8u, answer);
    return result;
}

GT_FUNCTION(0x08A72CECu, func_08A72CEC, Word, (Game &game)) {
    put(game, 0x08CFF3D8u, 0u);
    return ((0x08CFF3D8u + 0x8000u) & 0xFFFF0000u);
}

// 0x08A72CF8: func_272ACC(this, a1); halfword this+0x14 = a1 (seh then sh: the low 16 bits); this+0 = 0x08CD1FB0; v0 = 0x08CD1FB0.
GT_FUNCTION(0x08A72CF8u, func_08A72CF8, Word, (Game &game, u32 self, u32 a1)) {
    const u16 half = static_cast<u16>(a1);
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, self);
    }
    put16(game, self + 0x14u, half);
    put(game, self, 0x08CD1FB0u);
    return 0x08CD1FB0u;
}

GT_FUNCTION(0x08A72D38u, func_08A72D38, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
        const u32 self = a0;
        func_08A76ACC(game, self);
        if (2u == 2u) put16(game, self + 0x14u, static_cast<u16>(value));
        else put8(game, self + 0x14u, static_cast<u8>(value));
        put(game, self, 0x08CD1FB0u);
    }
}

GT_FUNCTION(0x08A72E44u, func_08A72E44, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 20u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08A72E4Cu, func_08A72E4C, Void, (Game &)) {
}

// Whether the halfword at +0x14 is set.
GT_FUNCTION(0x08A72E5Cu, func_08A72E5C, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u) != 0u ? 1u : 0u;
}

// The signed halfword at a0+0x14, sign-extended to 64 bits.
GT_FUNCTION(0x08A72E80u, func_08A72E80, DoubleWord, (Game &game, u32 a0)) {
    const s32 value = s16_at(game, a0 + 0x14u);
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 31));
}

GT_FUNCTION(0x08A72E90u, func_08A72E90, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A72E98u, func_08A72E98, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u);
}

GT_FUNCTION(0x08A72EA0u, func_08A72EA0, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u);
}

// The halfword at a0+0x14, zero-extended to 64 bits.
GT_FUNCTION(0x08A72EA8u, func_08A72EA8, DoubleWord, (Game &game, u32 a0)) {
    const u32 value = u16_at(game, a0 + 0x14u);
    return pair(value & 0xFFFFu, 0u);
}

// The signed halfword at a0+0x14 as a float.
GT_FUNCTION(0x08A72EB8u, func_08A72EB8, Float, (Game &game, u32 a0)) {
    const s32 value = s16_at(game, a0 + 0x14u);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A72EC8u, func_08A72EC8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return static_cast<u32>(func_08B71CE0(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, a0 + 0x14u))))));
}

GT_FUNCTION(0x08A72EE4u, func_08A72EE4, Word, (Game &game, u32 self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, word(game, word(game, self) + 0xD8u), {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08A72FF0u, func_08A72FF0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF3C4u, 0x08CB0BB0u, 0x18u, 0x08A72CC8u, 0x08A742ECu, 0x08A72CECu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A7304Cu, func_08A7304C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A73054u, func_08A73054, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A7305Cu, func_08A7305C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A73064u, func_08A73064, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A7306Cu, func_08A7306C, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A72CC0(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A73188u, func_08A73188, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A730D8(game, out, source);
}

GT_FUNCTION(0x08A731C8u, func_08A731C8, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A730D8(game, self, argument_value);
}

GT_FUNCTION(0x08A73298u, func_08A73298, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, a1);
    if (object == 0u) gt_core_null_object_check(game);
    put16(game, self + 0x14u, (result = call_pointer(game, word(game, word(game, object) + 0x38u), {object}).v0));
    return result;
}

// 08A732EC `seh $s1, $a1`: the key is the sign-extended halfword of a1.
GT_FUNCTION(0x08A732ECu, func_08A732EC, Word, (Game &game, u32 self, u32 a1)) {
    u32 argument_value = static_cast<u32>(static_cast<s16>(a1));
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A72D38(game, block, argument_value);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// func_08A7334C(holder *out, short x): out = a new 24-byte func_08A72D38(x) (func_08A76AB4).
GT_FUNCTION(0x08A7334Cu, func_08A7334C, Void, (Game &game, u32 out, u32 a1)) {
    const auto x = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A72D38(game, object, x);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A733ACu, func_08A733AC, Word, (Game &game, u32 self, u32, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x38u), {object}).v0;
    func_08A7334C(game, frame.at(0u), value);
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A73420u, func_08A73420, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, a1 + 0x14u)))));
        const u32 self = a0;
        func_08A7334C(game, slot, key);
        func_08A76ABC(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// 0x08A73464: the same allocation shape, with 0x08A72D38 as the constructor.
GT_FUNCTION(0x08A73464u, func_08A73464, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 allocated = func_08A5BC20(game, 0x18u, 4u);
    func_08A72D38(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A734B8u, func_08A734B8, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    func_08A72D38(game, node, 0u);
    put(game, slot, node);
    func_08A76AB4(game, out, slot);
}

GT_FUNCTION(0x08A7350Cu, func_08A7350C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A734B8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A7354Cu, func_08A7354C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD1FB0u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A7355Cu, func_08A7355C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD1FB0u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08A7356Cu, func_08A7356C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD1FB0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A73D2Cu, func_08A73D2C, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u16_at(game, self + 0x14u) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (true) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) put16(game, self + 0x14u, value);
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, slot, value);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A73D84u, func_08A73D84, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u16_at(game, self + 0x14u) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (true) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) put16(game, self + 0x14u, value);
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, slot, value);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A73DDCu, func_08A73DDC, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 2u == 4u ? word(game, self + 0x14u)
                  : 2u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 1u;
    if (2u == 4u) put(game, self + 0x14u, stepped);
    else if (2u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, slot, false ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A73E30u, func_08A73E30, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 old = 2u == 4u ? word(game, self + 0x14u)
                  : 2u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (2u == 4u) put(game, self + 0x14u, stepped);
    else if (2u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, slot, false ? stepped : old);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

} // namespace gt::game
