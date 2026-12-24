// Structured rewrites of functions from 089B86C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B86C4 {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string given its characters; the shared empty string at 0x08D74FD0 is never freed.
static void release_string_069(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}
// Reads one byte from `stream` through its virtual +8, with a temporary string in the caller's frame.
static u32 read_byte_069(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 stream) {
    const u32 table = word(rt, stream);
    put(rt, frame.at(8u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(4u), table});
    const u32 data = word(rt, frame.at(8u));
    put(rt, frame.at(4u), 0x08CCD990u);
    release_string_069(rt, ctx, data, frame.at(0u));
    return u8_at(rt, frame.at(1u));
}

} // namespace

// Reads a byte from the stream (argument 1) and stores it at +0x144 of the object (argument 0).
void func_089B86C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = read_byte_069(rt, ctx, frame, stream);
    put8(rt, self + 0x144u, value);
    give(ctx, value);
}

// Removes the nodes first..last (arguments 1 and 2) from the list (argument 0): notifies each, unlinks the chain, then releases each node.
void func_089B8A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, first | last);
    if ((first | last) == 0u) return;
    for (u32 node = first; node != 0u; node = word(rt, node + 0x54u)) {
        const u32 owner = word(rt, list + 4u);
        call_virtual(rt, ctx, owner, 0x18Cu, {owner, node});
        if (node == last) break;
    }
    call(rt, ctx, 0x08B344ECu, {0x08CF4C2Cu});
    const u32 previous = word(rt, first + 0x50u);
    const u32 following = word(rt, last + 0x54u);
    if (previous != 0u) {
        put(rt, previous + 0x54u, following);
    } else {
        put(rt, list + 0xCu, following);
    }
    if (following != 0u) {
        put(rt, following + 0x50u, previous);
    } else {
        put(rt, list + 0x10u, previous);
    }
    u32 node = first;
    do {
        call(rt, ctx, 0x089BA6CCu, {node, 0u});
        put(rt, list + 8u, word(rt, list + 8u) - 1u);
        if (last == node) break;
        node = word(rt, node + 0x54u);
    } while (node != 0u);
    call(rt, ctx, 0x08B34584u, {0x08CF4C2Cu});
    while (true) {
        put(rt, first + 0x50u, 0u);
        const u32 next = word(rt, first + 0x54u);
        put(rt, first + 0x54u, 0u);
        const u32 owner = word(rt, list + 4u);
        const u32 key = call(rt, ctx, 0x08A7BCC0u, {first});
        call(rt, ctx, 0x08A7DE18u, {owner, key});
        call(rt, ctx, guest::object_release, {first});
        if (last == first || next == 0u) break;
        first = next;
    }
}

// Static initializer of this file: runs only for (initialize = 1, priority = 0xFFFF) and registers its class and two entries.
void func_089B93AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (initialize != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF4C68u, 0x08CA5B00u, 0x80u, 0x089B92B8u, 0x089B9B3Cu, 0x089B92DCu});
    call(rt, ctx, 0x0897D534u, {0x08CF4C58u, 0x08CA5B00u, 0x089B9D00u, 0x089B9CBCu});

    const u32 first_low = word(rt, 0x08C8C9E0u), first_high = word(rt, 0x08C8C9E4u);
    put(rt, frame.at(8u), first_low);
    put(rt, frame.at(0xCu), first_high);
    give(ctx, 0x08C8C9E0u);
    call(rt, ctx, 0x08BFE5C8u, {0x08CF4C94u, 0x08CA5B0Cu, frame.at(8u), 0x08CF4C58u, first_low, first_high});

    const u32 second_low = word(rt, 0x08C8C9D8u), second_high = word(rt, 0x08C8C9DCu);
    put(rt, frame.at(0u), second_low);
    put(rt, frame.at(4u), second_high);
    give(ctx, 0x08C8C9D8u);
    call(rt, ctx, 0x08BFE5C8u, {0x08CF4C84u, 0x08CA5B14u, frame.at(0u), 0x08CF4C58u, second_low, second_high});
}

// The first time (bit 5 of +0x60) it runs virtual +0x138 of self; then virtual +0x150(value) on every child of every node of
// the list at +0x44. On that first time, with bit 2 of +0x60 set, it also builds some holders and calls virtual +0xCC of one.
void func_089BBF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 flags = word(rt, self + 0x60u);
    const u32 was_set = bit_field(flags, 5u, 1u);
    if (was_set == 0u) {
        const u32 table = word(rt, self);
        give(ctx, table);
        put(rt, self + 0x60u, flags | 0x20u);
        const u32 method = word(rt, table + 0x138u);
        call(rt, ctx, method, {self, value, method});
    }
    for (u32 node = word(rt, self + 0x44u); node != 0u; node = word(rt, node + 0x18u)) {
        for (u32 child = word(rt, node + 0xCu); child != 0u; child = word(rt, child + 0x54u)) {
            call_virtual(rt, ctx, child, 0x150u, {child, value});
        }
    }
    if (was_set != 0u) return;
    const u32 mode = word(rt, self + 0x60u) & 4u;
    give(ctx, mode);
    if (mode == 0u) return;

    const u32 holder = frame.at(0xCu);
    const u32 name = frame.at(8u);
    call(rt, ctx, 0x08A76AA0u, {holder});
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5CF4u});
    call(rt, ctx, 0x08A7BFD0u, {self, holder, name});
    call(rt, ctx, 0x08A69D68u, {name});
    const u32 found = word(rt, holder);
    give(ctx, found);
    if (found != 0u) {
        const u32 result_holder = frame.at(0x10u);
        const u32 argument_holder = frame.at(0x14u);
        const u32 source_holder = frame.at(4u);
        call(rt, ctx, 0x08A76AA0u, {result_holder});
        call(rt, ctx, 0x08A76AA0u, {argument_holder});
        put(rt, frame.at(0u), value);
        call(rt, ctx, 0x08A76AACu, {source_holder, frame.at(0u)});
        // The asm skips this when the two stack slots are the same, which they never are.
        call(rt, ctx, guest::holder_reset, {argument_holder, word(rt, source_holder)});
        call(rt, ctx, guest::holder_destroy, {source_holder});
        const u32 target = word(rt, holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CA8u});
        const u32 table = word(rt, target);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0xCCu), {target, result_holder, 1u, argument_holder});
        call(rt, ctx, guest::holder_destroy, {argument_holder});
        call(rt, ctx, guest::holder_destroy, {result_holder});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Builds in *out (argument 0) the string of the node (argument 1): first, recursively, that of its child at +0x4C (unless it is
// `stop`, argument 2) followed by the separator (argument 3), then the node's own name. Returns out.
void func_089BCE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 stop = argument(ctx, 2);
    const u32 separator = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    put(rt, out, 0x08D74FD0u + 0xCu);
    const u32 child = word(rt, node + 0x4Cu);
    if (child != 0u && stop != child) {
        const u32 prefix = frame.at(4u);
        const u32 joined = frame.at(8u);
        call(rt, ctx, 0x089BCE20u, {prefix, child, stop, separator});
        call(rt, ctx, 0x08B88F44u, {joined, prefix});
        const u32 separator_length = call(rt, ctx, guest::strlen, {separator});
        call(rt, ctx, 0x08BEED1Cu, {joined, separator, separator_length});
        call(rt, ctx, 0x08B855E0u, {out, joined});
        release_string_069(rt, ctx, word(rt, joined), frame.at(1u));
        release_string_069(rt, ctx, word(rt, prefix), frame.at(0u));
    }
    const u32 name = call(rt, ctx, 0x08A7BDB0u, {node});
    const u32 length = call(rt, ctx, guest::strlen, {name});
    call(rt, ctx, 0x08BEED1Cu, {out, name, length});
    give(ctx, out);
}

// Opens an object (0x089BB3A8), turns the value 0x089BD4DC gets from it into a holder and assigns that to the destination (argument 0).
void func_089BDF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 opened = frame.at(0u);
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x089BB3A8u, {opened});
    const u32 object = word(rt, opened);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5CB0u});
    const u32 result = call(rt, ctx, 0x089BD4DCu, {object});
    put(rt, frame.at(4u), result);
    call(rt, ctx, 0x089A32B4u, {holder, frame.at(4u)});
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, guest::holder_destroy, {opened});
}

// Reads a byte from the stream (argument 1); when it is not zero runs 0x089BCF5C on the object (argument 0).
void func_089BE26C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = read_byte_069(rt, ctx, frame, stream);
    give(ctx, value);
    if (value != 0u) call(rt, ctx, 0x089BCF5Cu, {self});
}

// Under the lock at +0x2B0, forwards arguments 1-3 to virtual +0x5C of the object at +0x264; returns its result, or 0 without one.
void func_089BF318(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = self + 0x2B0u;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 object = word(rt, self + 0x264u);
    u32 result = 0u;
    if (object != 0u) {
        // a1 is not set again after the lock call: the method gets what that left there.
        result = call_virtual(rt, ctx, object, 0x5Cu, {object, argument(ctx, 1), third, fourth});
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// Under the lock at +0x2B0, calls 0x08A19BA0 on the part at +0x22C with 1 and argument 1.
void func_089BF818(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 lock = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        call(rt, ctx, 0x08A19BA0u, {self + 0x22Cu, 1u, value});
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// With two or more values (count, argument 2) at argument 3: reads the two, gets the object for argument 1 and runs 0x089BF6C0 on it.
void func_089BF978(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;
    const u32 target_holder = frame.at(0u);
    const u32 first_holder = frame.at(4u);
    const u32 second_holder = frame.at(8u);
    call(rt, ctx, 0x08A85940u, {first_holder, values, 0u});
    call(rt, ctx, 0x08A85940u, {second_holder, values + 4u});
    call(rt, ctx, 0x089BEE4Cu, {target_holder, context});
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 first = word(rt, first_holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EACu});
    const u32 first_value = call(rt, ctx, 0x08A855E8u, {first});
    const u32 second = word(rt, second_holder);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EACu});
    const u32 second_value = call(rt, ctx, 0x08A855E8u, {second});
    call(rt, ctx, 0x089BF6C0u, {target, first_value, second_value});
    call(rt, ctx, guest::holder_destroy, {target_holder});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
}

// With a positive count (argument 2): asks the object at *argument 3 for a value (virtual +0x40), passes it to 0x089BF318 and
// assigns the answer, as an integer object, to the destination (argument 0).
void func_089C0094(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 target_holder = frame.at(0u);
    const u32 result_holder = frame.at(4u);
    call(rt, ctx, 0x089BEE4Cu, {target_holder, context});
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
    const u32 value = call_virtual(rt, ctx, object, 0x40u, {object});
    const u32 value_high = given_high(ctx);
    const u32 answer = call(rt, ctx, 0x089BF318u, {target, argument(ctx, 1), value, value_high});
    call(rt, ctx, guest::new_integer_object, {result_holder, answer});
    if (destination != result_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, result_holder)});
    call(rt, ctx, guest::holder_destroy, {result_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// A boolean property (byte +0x243 of the object for argument 1): with a positive count (argument 2) sets it from virtual +0x3C of
// the object at *argument 3; otherwise assigns it, as an integer object, to the destination (argument 0).
void func_089C0270(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 target_holder = frame.at(8u);
        call(rt, ctx, 0x089BEE4Cu, {target_holder, context});
        const u32 target = word(rt, target_holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
        const u32 flag = call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u ? 1u : 0u;
        put8(rt, target + 0x243u, flag);
        give(ctx, flag);
        call(rt, ctx, guest::holder_destroy, {target_holder});
    } else {
        const u32 target_holder = frame.at(0u);
        const u32 result_holder = frame.at(4u);
        call(rt, ctx, 0x089BEE4Cu, {target_holder, context});
        const u32 target = word(rt, target_holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
        const u32 flag = u8_at(rt, target + 0x243u);
        call(rt, ctx, guest::new_integer_object, {result_holder, flag != 0u ? 1u : 0u});
        const u32 result = word(rt, result_holder);
        if (destination != result_holder) call(rt, ctx, guest::holder_reset, {destination, result});
        call(rt, ctx, guest::holder_destroy, {result_holder});
        call(rt, ctx, guest::holder_destroy, {target_holder});
    }
}

} // namespace st_089B86C4
} // namespace gt::game

GT_DECOMP(0x089B86C4u, gt::game::st_089B86C4::func_089B86C4, gt::ReturnKind::Word);
GT_DECOMP(0x089B8A6Cu, gt::game::st_089B86C4::func_089B8A6C, gt::ReturnKind::Word);
GT_DECOMP(0x089B93ACu, gt::game::st_089B86C4::func_089B93AC, gt::ReturnKind::Word);
GT_DECOMP(0x089BBF8Cu, gt::game::st_089B86C4::func_089BBF8C, gt::ReturnKind::Word);
GT_DECOMP(0x089BCE20u, gt::game::st_089B86C4::func_089BCE20, gt::ReturnKind::Word);
GT_DECOMP(0x089BDF0Cu, gt::game::st_089B86C4::func_089BDF0C, gt::ReturnKind::Word);
GT_DECOMP(0x089BE26Cu, gt::game::st_089B86C4::func_089BE26C, gt::ReturnKind::Word);
GT_DECOMP(0x089BF318u, gt::game::st_089B86C4::func_089BF318, gt::ReturnKind::Word);
GT_DECOMP(0x089BF818u, gt::game::st_089B86C4::func_089BF818, gt::ReturnKind::Word);
GT_DECOMP(0x089BF978u, gt::game::st_089B86C4::func_089BF978, gt::ReturnKind::Word);
GT_DECOMP(0x089C0094u, gt::game::st_089B86C4::func_089C0094, gt::ReturnKind::Word);
GT_DECOMP(0x089C0270u, gt::game::st_089B86C4::func_089C0270, gt::ReturnKind::Word);
