// Structured rewrites of functions from 0883F508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When `count` (a1) > 0: takes the object in *slot (a2), asserts it is not null (0x08C9BD48), asks its virtual +0x40
// (with the object as argument), crc32s that word and builds an integer object into a temporary, which replaces
// `self` (a0) unless `self` is the temporary. v0 is left as it was when count <= 0.
GT_FUNCTION(0x088407D0u, MSpecDB_getCodeHash, Void, (Game &game, u32 self, u32 count, u32 slot)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(game, slot);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, object, 0x40u, {object}).v0;
        const u32 crc_slot = frame.at(4u);
        put(game, crc_slot, answer);
        const u32 crc = gt_game_crc32(game, 0u, crc_slot, 4u);
        const u32 temporary = frame.at(0u);
        adhoc_new_integer_object(game, temporary, crc);
        if (self != temporary) gt_core_holder_reset(game, self, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
}

// Looks up the entry for `key` (a1) and builds its value (0x0888EB74); with count (a2) > 0 the first holder in *holders (a3)
// supplies the value through virtual +0x3C, with count >= 2 the second holder supplies the third argument.
// 0x0888EBF4(entry, value, third) is then assigned into `self` (a0) when it answers non-null.
GT_FUNCTION(0x088424D8u, MReplayInfo_getDriverParameter, Word, (Game &game, u32 self, u32 key, u32 count, u32 holders)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(4u);
    func_088418B4(game, holder, key);
    const u32 entry_holder = word(game, holder);
    if (entry_holder == 0u) gt_core_null_object_check(game);
    const u32 entry = func_0884177C(game, entry_holder);
    gt_core_holder_destroy(game, holder);
    u32 value = func_0888EB74(game, entry);
    if (static_cast<s32>(count) > 0) {
        const u32 item = word(game, holders);
        if (item == 0u) gt_core_null_object_check(game);
        value = call_virtual(game, item, 0x3Cu, {item}).v0;
    }
    u32 third = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 item = word(game, holders + 4u);
        if (item == 0u) gt_core_null_object_check(game);
        third = call_virtual(game, item, 0x3Cu, {item}).v0;
    }
    const u32 result = func_0888EBF4(game, entry, value, third);
    if (result == 0u) return result;
    const u32 temporary = frame.at(0u);
    func_0884F674(game, temporary, result);
    if (self != temporary) gt_core_holder_reset(game, self, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Destructor of the object `self` (a0): sets vtable 0x08CBD898, releases the member pair at +0x14 through its first
// member's vtable entry 0, calls 0x08A780B0(self) and tail-calls 0x08A5BC54(self, 0x1C, 4) to free the object.
GT_FUNCTION(0x08843B60u, func_08843B60, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBD898u);
        const u32 member = word(game, self + 0x18u);
        if (member != 0u) {
            const u32 other = word(game, self + 0x14u);
            call_virtual(game, member, 0u, {member, other});
            put(game, self + 0x18u, 0u);
            put(game, self + 0x14u, 0u);
        }
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Registers the object's handlers: formats a text into a temporary (0x08B85EB8(text, 0x08C9CA90, frame+1)), passes it to
// the object's virtual +0x108(object, text), releases the text, replaces the weak reference at +0x38 with a fresh handle
// from 0x08A76A94 and registers the event handlers 0x08B8850C, 0x08B87108 and four 0x08B878E8 bindings.
GT_FUNCTION(0x08845F08u, func_08845F08, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 virtual_call = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08C9CA90u, frame.at(1u));
    call_address(game, virtual_call, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    const u32 handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08846234u);
    func_08B87108(game, object, 0x08C9CACCu, 0x08845910u);
    func_08B878E8(game, object, 0x08C9CAD8u, 0x08845BA8u, 0x08845BA8u);
    func_08B878E8(game, object, 0x08C9CAE4u, 0x088467D4u, 0x088467D4u);
    func_08B878E8(game, object, 0x08C9CAF4u, 0x08845CB0u, 0x08845CB0u);
    return func_08B878E8(game, object, 0x08C9CB08u, 0x088464ECu, 0x088464ECu);
}

// Handler `target` (a0) for the key `key` (a1), direction `flag` (a2), `value` (a3): with flag == 0 builds the value list
// (two value objects, then one per bit set in the bit set of the key) and assigns it to `target`; otherwise each entry of
// `value`'s list table (+0x14) through virtual +0x3C sets a bit of the key's bit set.
GT_FUNCTION(0x088464ECu, func_088464EC, Word, (Game &game, u32 target, u32 key, u32 flag, u32 value)) {
    Frame frame(game, 0x50u);
    if (flag == 0u) {
        const u32 holder = frame.at(8u);
        func_088458D0(game, holder, key);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 chosen = func_08845798(game, object);
        gt_core_holder_destroy(game, holder);
        const u32 bits = func_08894170(game, chosen);
        const u32 first = frame.at(0x10u);
        func_08A98C1C(game, first, 2u);
        const u32 packed = word(game, bits);
        const u32 sum = u8_at(game, 0x08CBEC60u + (packed >> 24)) + u8_at(game, 0x08CBEC60u + ((packed >> 16) & 0xFFu)) +
                        u8_at(game, 0x08CBEC60u + ((packed >> 8) & 0xFFu)) + u8_at(game, 0x08CBEC60u + (packed & 0xFFu));
        const u32 second = frame.at(0xCu);
        func_08A98C1C(game, second, sum & 0xFFu);
        u32 used = 0u;
        for (s32 bit = 0; bit < 15; ++bit) {
            const u32 mask = word(game, bits + (static_cast<u32>(bit) >> 5) * 4u);
            if (((mask >> (bit & 31)) & 1u) == 0u) continue;
            const u32 temporary = frame.at(4u);
            const u32 slot = word(game, word(game, second) + 0x14u) + used * 4u;
            ++used;
            adhoc_new_integer_object(game, temporary, static_cast<u32>(bit));
            if (slot != temporary) gt_core_holder_reset(game, slot, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
        }
        const u32 head = word(game, word(game, first) + 0x14u);
        if (head != second) gt_core_holder_reset(game, head, word(game, second));
        if (target != first) gt_core_holder_reset(game, target, word(game, first));
        gt_core_holder_destroy(game, second);
        return gt_core_holder_destroy(game, first);
    }
    const u32 list = frame.at(0xCu);
    func_08A98674(game, list, value);
    const u32 holder = frame.at(0u);
    func_088458D0(game, holder, key);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 chosen = func_08845798(game, object);
    gt_core_holder_destroy(game, holder);
    const u32 bits = func_0889417C(game, chosen);
    const u32 table = word(game, word(game, list) + 0x14u);
    if (word(game, table) != 0u) {
        const u32 second = frame.at(0x10u);
        func_08A98674(game, second, table);
        s32 index = 0;
        for (;;) {
            const u32 element = word(game, second);
            if (element == 0u) gt_core_null_object_check(game);
            const s32 count = static_cast<s32>(word(game, element + 0x18u) - word(game, element + 0x14u)) >> 2;
            const u32 offset = static_cast<u32>(index) * 4u;
            const s32 current = index++;
            if (!(current < count)) break;
            const u32 entry = word(game, word(game, word(game, second) + 0x14u) + offset);
            if (entry == 0u) gt_core_null_object_check(game);
            const u32 bit = call_virtual(game, entry, 0x3Cu, {entry}).v0;
            if (static_cast<s32>(bit) < 0) continue;
            if (!(static_cast<s32>(bit) < 15)) continue;
            const u32 address = bits + (static_cast<u32>(static_cast<s32>(bit) >> 5) * 4u);
            put(game, address, word(game, address) | (1u << (bit & 31)));
        }
        gt_core_holder_destroy(game, second);
    }
    return gt_core_holder_destroy(game, list);
}

// When `count` (a2) > 0: converts the text of a0 and of a3 through 0x08847008/0x08846E50 and hands both results to 0x088D4824.
GT_FUNCTION(0x08847088u, MRaceParameter_deepCopy, Void, (Game &game, u32, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(4u);
    if (static_cast<s32>(a2) > 0) {
        func_08847008(game, first, a1);
        const u32 first_object = word(game, first);
        if (first_object == 0u) gt_core_null_object_check(game);
        const u32 first_result = func_08846E50(game, first_object);
        gt_core_holder_destroy(game, first);
        const u32 second = frame.at(0u);
        func_08847008(game, second, a3);
        const u32 second_object = word(game, second);
        if (second_object == 0u) gt_core_null_object_check(game);
        const u32 second_result = func_08846E50(game, second_object);
        gt_core_holder_destroy(game, second);
        func_088D4824(game, first_result, second_result);
    }
}

// Converts the text of a1 into a time through 0x08847008/0x08846E50 and 0x088D5D54; with mode (a2) > 0 asks the object in
// *other (a3) for its virtual +0x3C (masked to 16 bits), stores that halfword and sets the time through 0x088D5AC8; otherwise
// builds the value at the halfword of frame+0xA into `output` (a0).
GT_FUNCTION(0x0884AE4Cu, MRaceParameter_packet_timeout_latency, Word, (Game &game, u32 output, u32 a1, s32 mode, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(4u);
    func_08847008(game, temporary, a1);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, temporary);
    RaceParameter_packet_timeouts(game, converted, frame.at(8u), frame.at(0x0Au), frame.at(0x0Cu));
    if (mode > 0) {
        const u32 member = word(game, other);
        if (member == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, member, 0x3Cu, {member}).v0 & 0xFFFFu;
        const u32 first = u16_at(game, frame.at(8u));
        const u32 third = u16_at(game, frame.at(0x0Cu));
        put16(game, frame.at(0x0Au), answer);
        return RaceParameter_set_packet_timeouts(game, converted, first, answer, third);
    } else {
        const u32 temporary_out = frame.at(0u);
        adhoc_new_integer_object(game, temporary_out, u16_at(game, frame.at(0x0Au)));
        if (output != temporary_out) gt_core_holder_reset(game, output, word(game, temporary_out));
        return gt_core_holder_destroy(game, temporary_out);
    }
}

// Initialises the object `self` (a0) after 0x08A76ACC(self): vtable 0x08CBD348, `arg2` (a2) at +0x18, `arg3` (a3) at
// +0x1C, the halfword `arg4` (t0) at +0x20 and a zero halfword at +0x22. v0 is the vtable.
GT_FUNCTION(0x0884C590u, func_0884C590, Void, (Game &game, u32 self, u32, u32 arg2, u32 arg3, u32 arg4)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CBD348u);
    put(game, self + 0x18u, arg2);
    put(game, self + 0x1Cu, arg3);
    put16(game, self + 0x20u, arg4);
    put16(game, self + 0x22u, 0u);
}

// Initialises the object `self` (a0) after 0x08A76ACC(self): vtable 0x08CBD348, the halfword `arg5` (t1) at +0x22, `arg2`
// (a2) at +0x18, `arg3` (a3) at +0x1C and the halfword `arg4` (t0) at +0x20. v0 is the vtable.
GT_FUNCTION(0x0884C664u, func_0884C664, Void, (Game &game, u32 self, u32, u32 arg2, u32 arg3, u32 arg4, u32 arg5)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    put16(game, self + 0x22u, arg5);
    put(game, self, 0x08CBD348u);
    put(game, self + 0x18u, arg2);
    put(game, self + 0x1Cu, arg3);
    put16(game, self + 0x20u, arg4);
}

// Builds the element at `out` (a0) from `arg2` (a2), `arg3` (a3) and `arg4` (t0): allocates 0x28 bytes (0x08A5BC20(0x28, 4)),
// constructs it with 0x0884C590(object, 4, arg2, arg3, arg4) and assigns it through 0x08A76AB4(out, &object). v0 is that call's.
GT_FUNCTION(0x0884CC18u, func_0884CC18, Void, (Game &game, u32 out, u32, u32 arg2, u32 arg3, u32 arg4)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 0x28u, 4u);
    func_0884C590(game, object, 4u, arg2, arg3, arg4);
    const u32 temporary = frame.at(0u);
    put(game, temporary, object);
    func_08A76AB4(game, out, temporary);
}

} // namespace gt::game
