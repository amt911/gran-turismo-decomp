// Functions from 08978000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08978000u, func_08978000, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08977F54(game, out, source);
}

// 0x08978040: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x08978040u, func_08978040, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08977F54(game, self, handle);
}

// 0x0897851C (a0 = self): two intrusive list heads at +0x184 and +0x18C, each initialised by 0x08BEDDC4 and made its own
// successor. v0 is the second call's.
GT_FUNCTION(0x0897851Cu, func_0897851C, Void, (Game &game, u32 self)) {
    const u32 first = self + 0x184u;
    const u32 second = self + 0x18Cu;
    Frame frame(game, 0x10u);
    func_08BEDDC4(game, first);
    put(game, self + 0x184u, first);
    put(game, first + 4u, first);
    func_08BEDDC4(game, second);
    put(game, self + 0x18Cu, second);
    put(game, second + 4u, second);
}

// 0x08978574 (a0 = object): the number of links in the two rings at a0 + 0x18C and a0 + 0x184, added. v0 = the sum.
GT_FUNCTION(0x08978574u, func_08978574, Word, (Game &game, u32 self)) {
    const u32 first_head = self + 0x18Cu;
    u32 first = 0u;
    u32 node = word(game, first_head);
    while (node != first_head) {
        node = word(game, node);
        first += 1u;
    }
    const u32 second_head = self + 0x184u;
    u32 second = 0u;
    node = word(game, second_head);
    while (node != second_head) {
        node = word(game, node);
        second += 1u;
    }
    return second + first;
}

// 0x089785BC (a0 = the object, a1 = a bit index): clears that bit of the bit vector at the object's +0x74 (its words +0x74, its count +0x80,
// with +0x7C / +0x78 folding in), a negative index only acting on -1 (the last bit); v0 is the mask, the index below the count for an
// out-of-range one, or -1 for another negative index.
GT_FUNCTION(0x089785BCu, func_089785BC, Void, (Game &game, u32 self, u32 index)) {
    const auto clear_bit = [&](u32 bit, u32 words, u32 biased) {
        const u32 sign = static_cast<u32>(static_cast<s32>(bit) >> 31) >> 27;
        const u32 negative = static_cast<s32>(bit) < 0 ? 1u : 0u;
        u32 word_index = negative == 0u ? bit : biased;
        const u32 position = (bit + sign) & 0x1Fu;
        u32 slot = words + (static_cast<u32>(static_cast<s32>(word_index) >> 5) << 2u);
        u32 low = position - sign;
        if (static_cast<s32>(low) < 0) {
            low += 0x20u;
            slot -= 4u;
        }
        const u32 mask = ~(1u << (low & 31u));
        put(game, slot, word(game, slot) & mask);
        return mask;
    };
    if (static_cast<s32>(index) >= 0) {
        const u32 base = word(game, self + 0x78u);
        const u32 count = word(game, self + 0x80u) + ((word(game, self + 0x7Cu) - word(game, self + 0x74u)) << 3u) - base;
        if (static_cast<s32>(index) < static_cast<s32>(count)) {
            const u32 bit = base + index;
            (void)(clear_bit(bit, word(game, self + 0x74u), bit + 0x1Fu));
        }
    } else {
        if (index == 0xFFFFFFFFu) {
            const u32 count = word(game, self + 0x80u);
            (void)(clear_bit(count - 1u, word(game, self + 0x7Cu), count + 0x1Eu));
        }
    }
}

// func_089786D0(_, a, n, holder): the target func_08978000 makes for a gets the held object's value
// (virtual +0x3C, or -1 for n <= 0) through func_089785BC.
GT_FUNCTION(0x089786D0u, MUpdateContext_leaveEventLoop, Void, (Game &game, u32, u32 a, u32 n, u32 holder)) {
    Frame frame(game, 0x20u);
    u32 value = 0xFFFFFFFFu;
    if (static_cast<s32>(n) > 0) {
        const u32 held = word(game, holder);
        if (held == 0u) (void)gt_core_null_object_check(game);
        value = call_pointer(game, word(game, word(game, held) + 60u), {held}).v0;
    }
    (void)func_08978000(game, frame.at(0u), a);
    const u32 target = word(game, frame.at(0u));
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)func_089785BC(game, target, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_0897876C(self, key): under the lock at self + 0x20, func_08BEDE74(self + 0x18, key, &list) collects nodes into a
// frame list (a circular head at frame +0); then for each node, while the last bit of the bit vector at self + 0x74
// (begin word / bit at +0x74 / +0x78, end at +0x7C / +0x80) is set and the vector is not empty, the node's object (+8;
// func_08A5BB7C(0x08CA2F7C) when 0) gets its virtual slot 0x108. func_08BEDD64(&list) frees the list.
GT_FUNCTION(0x0897876Cu, func_0897876C, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 list = frame.at(0u);
    put(game, list, list);
    put(game, list + 4u, list);
    gt_libc_page_heap_heap_lock(game, self + 0x20u);
    func_08BEDE74(game, self + 0x18u, key, list);
    gt_libc_page_heap_heap_unlock(game, self + 0x20u);
    for (u32 node = word(game, list); node != list; node = word(game, node)) {
        const u32 end_word = word(game, self + 0x7Cu);
        const u32 end_bit = word(game, self + 0x80u);
        if (word(game, self + 0x74u) == end_word && word(game, self + 0x78u) == end_bit) continue;
        const s32 last = signed_of(end_bit) - 1;
        u32 address = end_word + static_cast<u32>(((last < 0 ? last + 31 : last) >> 5) * 4);
        s32 bit = last % 32;
        if (bit < 0) {
            bit += 32;
            address -= 4u;
        }
        if (((word(game, address) >> bit) & 1u) == 0u) continue;
        const u32 object = word(game, node + 8u);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x108u, {object});
    }
    func_08BEDD64(game, list);
}

// func_089788A8(this) -> the free room: +0x80 + (+0x7C - +0x74) * 8 - +0x78.
GT_FUNCTION(0x089788A8u, func_089788A8, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    kept_v1 = (word(game, self + 0x7Cu) - word(game, self + 0x74u)) << 3;
    return word(game, self + 0x80u) + kept_v1 - word(game, self + 0x78u);
}

// func_089788CC(this, x): queues the value func_08973DA0 makes of x on +0x184 (a 12-byte node,
// func_08973DB0 / func_08B5C078).
GT_FUNCTION(0x089788CCu, func_089788CC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    (void)func_08973DA0(game, frame.at(4u), frame.at(0u));
    const u32 node = func_08A5BC20(game, 12u, 4u);
    if (node + 8u != 0u) (void)func_08973DB0(game, node + 8u, frame.at(4u));
    (void)func_08B5C078(game, node, self + 388u);
    gt_core_holder_destroy(game, frame.at(4u));
}

// 0x08978C74 (a0 = this): destructor: vtable 0x08CBB740, the four members at +0x19C..+0x1A8 released with 0x08A5B9EC (last
// first), the lists at +0x18C / +0x184 with 0x08BEDDC4, the buffer at +0x74 (end at +0x84, size rounded to words) freed with
// 0x08A5BC54, then 0x08B28BE0(+0x48), 0x08B28DC4(+0x20), 0x08BEDD64(+0x18), 0x08A780B0(this) and a tail call
// 0x08A5BC54(this, 0x210, 4).
GT_FUNCTION(0x08978C74u, func_08978C74, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBB740u);
        u32 member = self + 0x1ACu;
        member -= 4u;
        for (u32 remaining = 4u; remaining != 0u; --remaining, member -= 4u) gt_core_holder_destroy(game, member);
        func_08BEDDC4(game, self + 0x18Cu);
        func_08BEDDC4(game, self + 0x184u);
        const u32 buffer = word(game, self + 0x74u);
        if (buffer != 0u) {
            func_08A5BC54(game, buffer);
        }
        func_08B28BE0(game);
        func_08B28DC4(game, self + 0x20u);
        func_08BEDD64(game, self + 0x18u);
        func_08A780B0(game, self);
    }
    func_08A5BC54(game, self);
}

// Assigns the word at a1 to a0 unless a2 is set or both are the same.
GT_FUNCTION(0x08979154u, func_08979154, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    if (a2 == 0u && a0 != a1) gt_core_holder_reset(game, a0, word(game, a1));
}

GT_FUNCTION(0x089797C0u, func_089797C0, Word, (Game &game, u32 a0, u32 end)) {
    Frame frame(game, 0x10u);
    u32 cursor = a0 + 0x190u;
    u32 count = 0u;
    for (;;) {
        if (word(game, cursor + 0xCu) != 0u) {
            count += 1u;
            cursor += 4u;
            if (count == 4u) {
                count = 0xFFFFFFFFu;
                break;
            }
            continue;
        }
        cursor += 0xCu;
        if (cursor != end) gt_core_holder_reset(game, cursor, word(game, end));
        break;
    }
    return count;
}

GT_FUNCTION(0x089798C0u, func_089798C0, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 destination = a0 + a1 * 4u + 0x19Cu;
    const u32 slot = frame.at(0x0u);
    func_08A76AAC(game, slot, 0x08CF6ED8u);
    if (destination != slot) gt_core_holder_reset(game, destination, word(game, slot));
    gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08979A20u, MUpdateContext_clearTickCallback, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08978000(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_0897999C(game, object);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Script class setup of `self`: asks it (virtual +0x108) for the class of a given name, keeps a weak reference to that class
// at +0x38 and registers the class's attributes and methods by name.
GT_FUNCTION(0x08979D50u, func_08979D50, Word, (Game &game, u32 self)) {
    struct Binding {
        u32 name;
        u32 handler;
    };
    Frame frame(game, 0x50u);

    const u32 name_text = frame.at(4u);
    const u32 lookup_method = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, name_text, 0x08CA2F94u, frame.at(1u));
    call_address(game, lookup_method, {self, name_text});
    const u32 text = word(game, name_text);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
    }

    const u32 found = func_08A76A94(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, found);

    static const Binding attributes[] = {
        {0x08CA2FE8u, 0x08978E78u}, {0x08CA2FFCu, 0x08978F6Cu}, {0x08CA300Cu, 0x08979060u}};
    for (const Binding &attribute : attributes) func_08B878E8(game, self, attribute.name, attribute.handler, attribute.handler);
    func_08B8D51C(game, self, 0x08CA301Cu, 0x08979154u, 0u);

    static const Binding first_methods[] = {
        {0x08CA3024u, 0x08979174u}, {0x08CA3038u, 0x08979240u}, {0x08CA3050u, 0x0897930Cu}, {0x08CA3064u, 0x08979410u},
        {0x08CA307Cu, 0x0897AFF0u}, {0x08CA3090u, 0x089772B8u}, {0x08CA30A4u, 0x08979514u}};
    for (const Binding &method : first_methods) func_08B87108(game, self, method.name, method.handler);

    const u32 pair_low = word(game, 0x08C8BE28u);
    const u32 pair_high = word(game, 0x08C8BE2Cu);
    put(game, frame.at(0x38u), pair_low);
    put(game, frame.at(0x3Cu), pair_high);
    func_08BEE500(game, self, 0x08CA30B8u, frame.at(0x38u));

    static const Binding middle_methods[] = {
        {0x08CA30CCu, 0x0897BFECu}, {0x08CA30DCu, 0x089786D0u}, {0x08CA30ECu, 0x0897AEE4u}, {0x08CA30F8u, 0x0897AD70u},
        {0x08CA3108u, 0x0897ABF8u}, {0x08CA3118u, 0x0897AAB4u}, {0x08CA3120u, 0x0897A9C4u}, {0x08CA3130u, 0x0897A8BCu},
        {0x08CA3140u, 0x0897A7BCu}, {0x08CA3150u, 0x0897A588u}, {0x08CA315Cu, 0x0897A244u}, {0x08CA3168u, 0x089780E0u},
        {0x08CA317Cu, 0x08978248u}, {0x08CA3190u, 0x089795ACu}};
    for (const Binding &method : middle_methods) func_08B87108(game, self, method.name, method.handler);

    func_08B86FB0(game, self, 0x08CA31A4u, 0x08978080u);

    static const Binding last_methods[] = {
        {0x08CA31ACu, 0x089772D0u}, {0x08CA31C4u, 0x089772D8u}, {0x08CA31DCu, 0x08979820u}, {0x08CA31ECu, 0x08979910u},
        {0x08CA3200u, 0x08979738u}, {0x08CA3218u, 0x08979A20u}, {0x08CA322Cu, 0x0897837Cu}};
    for (const Binding &method : last_methods) func_08B87108(game, self, method.name, method.handler);

    // Each of these takes two 64-bit values, copied to the stack from the constants.
    const auto bind_ranges = [&](u32 name, u32 first_source, u32 first_slot, u32 second_source, u32 second_slot) {
        const u32 first_high = word(game, first_source + 4u);
        const u32 second_high = word(game, second_source + 4u);
        const u32 first_low = word(game, first_source);
        const u32 second_low = word(game, second_source);
        put(game, frame.at(first_slot), first_low);
        put(game, frame.at(first_slot + 4u), first_high);
        put(game, frame.at(second_slot), second_low);
        put(game, frame.at(second_slot + 4u), second_high);
        return func_08BEE39C(game, self, name, frame.at(first_slot), frame.at(second_slot));
    };
    bind_ranges(0x08CA3238u, 0x08C8BE20u, 0x30u, 0x08C8BE18u, 0x28u);
    bind_ranges(0x08CA3244u, 0x08C8BE10u, 0x20u, 0x08C8BE08u, 0x18u);
    return bind_ranges(0x08CA324Cu, 0x08C8BE00u, 0x10u, 0x08C8BDF8u, 0x08u);
}

// Fills the string at `out` from the arguments: type 2 looks a value up by name, above 2 reads a course entry.
GT_FUNCTION(0x0897A244u, MUpdateContext_translate, Void, (Game &game, u32 out, u32, s32 type, u32 arguments)) {
    const Frame frame(game, 0x50u);
    const auto release = [&](u32 string_at, u32 scratch) {
        const u32 data = word(game, string_at);
        const u32 rep = data - 12u;
        if (rep == 0x08D74FD0u) return;
        if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, rep);
    };
    if (type == 2) {
        const u32 holder = frame.at(0x20u);
        func_089A354C(game, holder, arguments);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = func_089BD608(game, object);
        const u32 named = word(game, arguments + 4u);
        const u32 key = word(game, holder);
        const u32 second = arguments + 4u;
        if (named == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x1Cu);
        call_pointer(game, word(game, word(game, named) + 0xCu), {text, named});
        const u32 found = func_089B4754(game, table, key, text);
        release(text, frame.at(4u));
        if (found != 0u) {
            const u32 name_string = frame.at(0x14u);
            const u32 value = frame.at(0x18u);
            func_08B85EB8(game, name_string, found, frame.at(6u));
            func_08A6D2D4(game, value, name_string);
            if (out != value) gt_core_holder_reset(game, out, word(game, value));
            gt_core_holder_destroy(game, value);
            release(name_string, frame.at(3u));
        } else if (out != second) {
            gt_core_holder_reset(game, out, word(game, second));
        }
        gt_core_holder_destroy(game, holder);
    } else if (type < 3) {
    } else {
        const u32 holder = frame.at(0x10u);
        func_08969244(game, holder, arguments);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = func_089BD608(game, object);
        gt_core_holder_destroy(game, holder);
        const u32 first = word(game, arguments + 4u);
        const u32 courses = table + 0x120u;
        if (first == 0u) gt_core_null_object_check(game);
        const u32 first_text = frame.at(0x20u);
        const u32 second_slot = arguments + 8u;
        call_pointer(game, word(game, word(game, first) + 0xCu), {first_text, first});
        const u32 second = word(game, arguments + 8u);
        if (second == 0u) gt_core_null_object_check(game);
        const u32 second_text = frame.at(0x24u);
        call_pointer(game, word(game, word(game, second) + 0xCu), {second_text, second});
        const u32 found = func_08B488BC(game, courses, word(game, first_text), word(game, second_text));
        if (found != 0u) {
            const u32 name_string = frame.at(8u);
            const u32 value = frame.at(0xCu);
            func_08B85EB8(game, name_string, found, frame.at(5u));
            func_08A6D2D4(game, value, name_string);
            if (out != value) gt_core_holder_reset(game, out, word(game, value));
            gt_core_holder_destroy(game, value);
            release(name_string, frame.at(2u));
        } else if (second_slot != out) {
            gt_core_holder_reset(game, out, word(game, arguments + 8u));
        }
        release(second_text, frame.at(1u));
        release(first_text, frame.at(0u));
    }
}

// Reads a record through 0x089C9C34 into a stack word, calls the record's hook (+0x108) and the slot object's method (+0xC)
// with the buffer, then unless the buffer's value equals 0x08D74FD0 calls 0x08B60804 (a1 = -1) and, when its result is
// <= 0, 0x08B8542C on the slot; 0x08A5B9EC on the buffer ends it. Does nothing when count <= 0.
GT_FUNCTION(0x0897A9C4u, MUpdateContext_loadGpbFromMC, Void, (Game &game, u32, u32, u32 count, u32 slot)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) > 0) {
        func_089C9C34(game, frame.at(8u));
        const u32 object = word(game, frame.at(8u));
        if (object == 0u) gt_core_null_object_check(game);
        const u32 slot_object = word(game, slot);
        const u32 hook = word(game, word(game, object) + 0x108u);
        if (slot_object == 0u) gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, slot_object) + 0x0Cu), {frame.at(4u), slot_object});
        call_address(game, hook, {object, frame.at(4u)});
        const u32 value = word(game, frame.at(4u));
        const u32 record = value - 0x0Cu;
        if (record != 0x08D74FD0u) {
            const u32 sign = func_08B60804(game, value - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(sign) <= 0) func_08B8542C(game, record);
        }
        gt_core_holder_destroy(game, frame.at(8u));
    }
}

// 0x0897AEE4 (a0 = this, a1, a2 = a count, a3 = a member pointer): with a count above zero, the member's virtual +0xC
// fills a local at sp+0x10, 0x089C9C34 builds a local at sp+8 and 0x089C4C20 looks the count word up in it; a found entry
// goes to 0x08A44D9C(sp+4, entry, the count word, 1) into a local that is released. The sp+0x10 header is released last
// (0x08B60804 / 0x08B8542C). A non-positive count returns with v0 untouched.
GT_FUNCTION(0x0897AEE4u, MUpdateContext_loadFile, Void, (Game &game, u32 self, u32, u32 count, u32 member_pointer)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    put(game, frame.at(0xCu), 0u);
    const u32 member = word(game, member_pointer);
    if (member == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, member) + 0xCu), {frame.at(0x10u), member});
    const u32 local = frame.at(8u);
    func_089C9C34(game, local);
    const u32 handle = word(game, local);
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 found = func_089C4C20(game, handle, word(game, frame.at(0x10u)), frame.at(0xCu));
    gt_core_holder_destroy(game, local);
    if (found != 0u) {
        const u32 slot = frame.at(4u);
        func_08A44D9C(game, slot, found, word(game, frame.at(0xCu)), 1u);
        if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
        gt_core_holder_destroy(game, slot);
    }
    const u32 holder = word(game, frame.at(0x10u));
    const u32 inner = holder - 0xCu;
    if (inner != 0x08D74FD0u) {
        const u32 released = func_08B60804(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(released) <= 0) func_08B8542C(game, inner);
    }
}

GT_FUNCTION(0x0897B5C0u, func_0897B5C0, Word, (Game &game, u32 self, u32 out)) {
    constexpr u32 kAcceptSlot = 0x110u;
    const Frame original_frame(game, 0x20u);
    const u32 sentinel = self + 0x18u;
    const u32 lock = self + 0x20u;

    (void)gt_libc_page_heap_heap_lock(game, lock);
    u32 result = 0u;
    if (word(game, sentinel) != sentinel) {
        u32 node = word(game, sentinel + 4u);
        if (out != node + 8u) (void)gt_core_holder_reset(game, out, word(game, node + 8u));
        {
            u32 node = word(game, sentinel + 4u);
            (void)func_08B5C094(game, node);
            (void)gt_core_holder_destroy(game, node + 8u);
            (void)func_08A5BC54(game, node);
        }
        result = 1u;
        while (word(game, sentinel) != sentinel) {
            u32 object = word(game, out);
            if (object == 0u) (void)gt_core_null_object_check(game);
            node = word(game, sentinel + 4u);
            const u32 accepted = call_pointer(game, word(game, word(game, object) + kAcceptSlot), {object, word(game, node + 8u), node}).v0;
            if (accepted == 0u) break;
            {
                u32 node = word(game, sentinel + 4u);
                (void)func_08B5C094(game, node);
                (void)gt_core_holder_destroy(game, node + 8u);
                (void)func_08A5BC54(game, node);
            }
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

GT_FUNCTION(0x0897BB18u, func_0897BB18, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        func_08BEE778(game, self + 0x18u, a1);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x20u));
}

// ---- 0x0897BC08 ----
GT_FUNCTION(0x0897BC08u, func_0897BC08, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 stack = self + 0x74u;
    const u32 begin_word = stack;       // +0
    const u32 begin_bit = stack + 4u;   // +4
    const u32 end_word = stack + 8u;    // +8
    const u32 end_bit = stack + 0xCu;   // +0xC
    const u32 limit = stack + 0x10u;    // +0x10

    u32 state = func_089D5B30(game);
    func_0897BB18(game, self, state);

    const u32 old_end = word(game, end_word);
    if (old_end != word(game, limit)) {
        const u32 bit = word(game, self + 0x80u);
        const u32 at = word(game, self + 0x7Cu);
        const u32 next = bit + 1u;
        put(game, self + 0x80u, next);
        if (next == 0x20u) {
            put(game, self + 0x80u, 0u);
            put(game, self + 0x7Cu, at + 4u);
        }
        put(game, at, word(game, at) | (1u << (bit & 31u)));
    } else {
        const u32 size = ((word(game, self + 0x7Cu) - word(game, self + 0x74u)) << 3) + word(game, self + 0x80u) - word(game, begin_bit);
        const u32 old_bit = word(game, end_bit);
        const u32 capacity = size == 0u ? 0x3Fu : (size << 1) + 0x1Fu;
        const u32 bytes = (capacity >> 5) << 2;
        const u32 storage = func_08A5BC20(game, bytes, 4u);
        const u32 source = word(game, begin_word);
        const u32 source_bit = word(game, begin_bit);
        const s32 count = static_cast<s32>(((old_end - source) << 3) + old_bit - source_bit);
        u32 current = word(game, storage);
        u32 out = storage;
        u32 next_bit = 0u;  // the position of the pushed bit in *out
        u32 after = 1u;
        if (count > 0) {
            u32 in = source;
            u32 in_bit = source_bit;
            u32 out_bit = 0u;
            for (s32 done = 0; done != count;) {
                const u32 present = (1u << (in_bit & 31u)) & word(game, in);
                const u32 mask = 1u << (out_bit & 31u);
                if (present != 0u) {
                    current |= mask;
                } else {
                    current &= ~mask;
                }
                put(game, out, current);
                ++in_bit;
                ++done;
                u32 advanced = out_bit + 1u;
                after = out_bit + 2u;
                if (in_bit == 0x20u) {
                    in += 4u;
                    in_bit = 0u;
                }
                if (advanced == 0x20u) {
                    out += 4u;
                    current = word(game, out);
                    advanced = 0u;
                    after = 1u;
                }
                next_bit = advanced;
                out_bit = advanced;
            }
        }
        u32 tail = out;
        if (after == 0x20u) {
            tail = out + 4u;
            after = 0u;
        }
        put(game, out, (1u << (next_bit & 31u)) | current);
        u32 to_bit = after;
        u32 to = tail;
        const u32 end_now = word(game, end_word);
        const s32 rest = static_cast<s32>(((end_now - old_end) << 3) + word(game, end_bit) - old_bit);
        if (rest > 0) {
            u32 in = old_end;
            u32 in_bit = old_bit;
            for (s32 done = 0; done != rest;) {
                const u32 present = (1u << (in_bit & 31u)) & word(game, in);
                const u32 mask = 1u << (to_bit & 31u);
                if (present != 0u) {
                    put(game, to, mask | word(game, to));
                } else {
                    put(game, to, word(game, to) & ~mask);
                }
                ++in_bit;
                ++done;
                ++to_bit;
                if (in_bit == 0x20u) {
                    in += 4u;
                    in_bit = 0u;
                }
                if (to_bit == 0x20u) {
                    to += 4u;
                    to_bit = 0u;
                }
            }
        }
        const u32 old_storage = word(game, begin_word);
        put(game, end_bit, to_bit);
        put(game, end_word, to);
        if (old_storage != 0u) {
            func_08A5BC54(game, old_storage);
        }
        put(game, limit, storage + bytes);
        put(game, begin_word, storage);
        put(game, begin_bit, 0u);
    }

    for (;;) {
        const s32 bit_count = static_cast<s32>(word(game, end_bit));
        const u32 word_pointer = word(game, end_word);
        const s32 last = static_cast<s32>(static_cast<u32>(bit_count) - 1u);
        const s32 quotient_source = last < 0 ? static_cast<s32>(static_cast<u32>(bit_count) + 0x1Eu) : last;
        u32 at = static_cast<u32>(quotient_source >> 5) * 4u + word_pointer;
        s32 remainder = last % 32;
        if (remainder < 0) {
            remainder += 32;
            at -= 4u;
        }
        if ((word(game, at) & (1u << static_cast<u32>(remainder))) == 0u) break;
        func_0897B6E4(game, self);
        func_0897B800(game, self);
        if (u8_at(game, self + 0x88u) == 0u) {
            func_08979C60(game, self);
            func_08977318(game, self);
        }
        if (u8_at(game, self + 0x88u) != 0u) func_0897BB68(game, self);
        func_08B1A844(game);
    }
    const u32 word_pointer = word(game, end_word);
    const u32 popped = word(game, end_bit) - 1u;
    put(game, end_bit, popped);
    if (popped == 0xFFFFFFFFu) {
        put(game, end_bit, 0x1Fu);
        put(game, end_word, word_pointer - 4u);
    }
    state = func_089D5B30(game);
    func_0897BB18(game, self, state);
    const u32 end_now = word(game, end_word);
    const u32 begin_now = word(game, begin_word);
    if (begin_now != end_now || word(game, begin_bit) != word(game, end_bit)) return;
    if (static_cast<s32>(func_08978574(game, self)) <= 0) return;
    frame.close();
    func_0897851C(game, self);
}

} // namespace gt::game
