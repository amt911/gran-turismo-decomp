// Structured rewrites of functions from 089ADF70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089ADF70 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `data` (its header is 0xC bytes before, the count 4 bytes
// before). The shared empty string at 0x08D74FD0 is never released.
static void release_string_067(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Reads two floats from the object prepared from argument 1, boxes each into a new float object stored in the two words
// at +0x14 of a new two-entry holder, and stores that holder in the destination (argument 0).
void func_089ADF70(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 second_box = frame.at(0u);
    const u32 first_box = frame.at(4u);
    const u32 prepared = frame.at(8u);
    const u32 first_float = frame.at(0xCu);
    const u32 second_float = frame.at(0x10u);
    const u32 entries = frame.at(0x14u);

    call(rt, ctx, 0x089AB370u, {prepared, argument(ctx, 1)});
    const u32 object = word(rt, prepared);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x089AA95Cu, {object, first_float, second_float});
    call(rt, ctx, guest::holder_destroy, {prepared});
    call(rt, ctx, 0x08A98C1Cu, {entries, 2u});

    const u32 first_slot = word(rt, word(rt, entries) + 0x14u);
    call(rt, ctx, guest::new_float_object, {first_box}, {float_at(rt, first_float)});
    if (first_slot != first_box) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, first_box)});
    call(rt, ctx, guest::holder_destroy, {first_box});

    const float second_value = float_at(rt, second_float);
    const u32 second_slot = word(rt, word(rt, entries) + 0x14u) + 4u;
    call(rt, ctx, guest::new_float_object, {second_box}, {second_value});
    if (second_slot != second_box) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, second_box)});
    call(rt, ctx, guest::holder_destroy, {second_box});

    if (destination != entries) call(rt, ctx, guest::holder_reset, {destination, word(rt, entries)});
    call(rt, ctx, guest::holder_destroy, {entries});
}

// Only when argument 2 is 1: asks the object behind *argument 3 for a string (virtual +0xC), hands it to virtual +0x188
// of the object prepared from argument 1, and releases both.
void func_089AEB0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 prepared = frame.at(4u);
    const u32 text = frame.at(8u);

    call(rt, ctx, 0x089AB370u, {prepared, argument(ctx, 1)});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u32 target = word(rt, prepared);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call_virtual(rt, ctx, target, 0x188u, {target, word(rt, text)});

    const u32 data = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_067(rt, ctx, data, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {prepared});
}

// When argument 2 is positive: gets the string of the object behind *argument 3, turns it into an integer through
// 0x089C677C on the object 0x089C9C34 returns, and stores that integer object in the holder of argument 0.
void func_089AEBE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    const u32 text = frame.at(4u);
    const u32 owner_holder = frame.at(8u);
    const u32 number = frame.at(0xCu);

    call(rt, ctx, 0x089C9C34u, {owner_holder});
    const u32 owner = word(rt, owner_holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA518Cu});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u32 parsed = call(rt, ctx, 0x089C677Cu, {owner, text});
    call(rt, ctx, guest::new_integer_object, {number, parsed});
    const u32 boxed = word(rt, number);
    if (destination != number) call(rt, ctx, guest::holder_reset, {destination, boxed});
    call(rt, ctx, guest::holder_destroy, {number});

    const u32 data = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_067(rt, ctx, data, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {owner_holder});
}

// Under the lock at 0x08CF4A04: retains the object (argument 1), marks it (+0x138 bit 9), finds or inserts the node of
// this owner's (argument 0) key in a tree, gives the node a new callback block, and notifies around the object's virtual +0x164.
void func_089AFC78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 key_slot = frame.at(0u);
    const u32 entry = frame.at(4u);
    const u32 record = frame.at(0xCu);
    const u32 tree = frame.at(0x10u);
    const u32 end_node = frame.at(0x14u);

    call(rt, ctx, guest::heap_lock, {0x08CF4A04u});
    call(rt, ctx, guest::object_retain, {object});
    put(rt, object + 0x138u, word(rt, object + 0x138u) | 0x200u);
    call(rt, ctx, 0x089AFA10u, {self, self + 0x30u, self + 0x18u});
    put(rt, record, 0x08CCFD88u);
    put(rt, frame.at(0x24u), 0u);
    put(rt, end_node, 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), end_node);
    put(rt, frame.at(0x20u), end_node);
    put(rt, key_slot, call(rt, ctx, 0x089B9E60u));  // a0 is not set for this call
    u32 node = call(rt, ctx, 0x08BF9104u, {tree, key_slot});
    if (node == end_node || word(rt, key_slot) < word(rt, node + 0x10u)) {
        put(rt, entry, word(rt, key_slot));
        put(rt, frame.at(8u), 0u);
        node = call(rt, ctx, 0x08BF99BCu, {tree, node, entry});
    }
    const u32 block = call(rt, ctx, 0x08B62344u, {0xCu});
    put(rt, block, 0x08CCEA88u);
    put(rt, block + 4u, 0x08BF8A7Cu);
    put(rt, block + 8u, 0u);
    put(rt, node + 0x14u, block);
    put(rt, record, 0x08CCEA78u);
    put(rt, frame.at(0x28u), object);
    call(rt, ctx, 0x089A931Cu, {self, record});
    call_virtual(rt, ctx, object, 0x164u, {object, self});
    call(rt, ctx, 0x089A9314u, {self, record});
    call(rt, ctx, guest::object_release, {object});
    call(rt, ctx, 0x08A5BC6Cu);
    put(rt, record, 0x08CCEA78u);
    call(rt, ctx, 0x089FD82Cu, {record});
    call(rt, ctx, guest::heap_unlock, {0x08CF4A04u});
}

// Under the lock at 0x08CF4A04 (nothing if it is not taken): takes the two handles of the owner (argument 0). A handle is
// live when its +4 is set; if the live ones differ, the first is reported, 0x089B0044 gets the second, and it is reported.
void func_089B00BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08B3453Cu, {0x08CF4A04u}) == 0u) return;
    const u32 first = call(rt, ctx, 0x089AA48Cu, {owner});
    if (first != 0u) call(rt, ctx, guest::object_retain_weak, {first});
    const u32 second = call(rt, ctx, 0x089AB068u, {owner});
    if (second != 0u) call(rt, ctx, guest::object_retain_weak, {second});

    const u32 live_first = first != 0u && word(rt, first + 4u) != 0u ? first : 0u;
    const u32 live_second = second != 0u && word(rt, second + 4u) != 0u ? second : 0u;
    if (live_first != live_second) {
        if (first != 0u && word(rt, first + 4u) != 0u) {
            const u32 listener = word(rt, owner + 0x14u);
            const u32 event = frame.at(4u);
            call(rt, ctx, 0x089F5948u, {event, owner, first});
            call(rt, ctx, 0x0897783Cu, {listener, event});
            call(rt, ctx, guest::holder_destroy, {event});
        }
        call(rt, ctx, 0x089B0044u, {owner, second != 0u && word(rt, second + 4u) != 0u ? second : 0u});
        if (second != 0u && word(rt, second + 4u) != 0u) {
            const u32 listener = word(rt, owner + 0x14u);
            const u32 event = frame.at(0u);
            call(rt, ctx, 0x089F5F9Cu, {event, owner, second});
            call(rt, ctx, 0x0897783Cu, {listener, event});
            call(rt, ctx, guest::holder_destroy, {event});
        }
    }
    if (second != 0u) call(rt, ctx, guest::object_release_weak, {second});
    if (first != 0u) call(rt, ctx, guest::object_release_weak, {first});
    call(rt, ctx, guest::heap_unlock, {0x08CF4A04u});
}

// With argument 2 (count) of 2 or more: collects values of the source (argument 3) into a temporary vector (its own items
// if virtual +0x78 says so, else the count - 1 words from +4) and passes it to 0x089B1CC8 on the object of argument 1.
void func_089B1D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (signed_of(count) < 2) {
        give(ctx, 1u);
        return;
    }
    const u32 prepared = frame.at(0xCu);
    const u32 copy = frame.at(0x1Cu);
    const u32 vector = frame.at(0x20u);  // begin, end, capacity end
    const u32 vector_end = frame.at(0x24u);
    const u32 vector_capacity = frame.at(0x28u);

    call(rt, ctx, 0x089A354Cu, {copy, source});
    const u32 list = word(rt, source + 4u);
    put(rt, vector, 0u);
    put(rt, vector_end, 0u);
    put(rt, vector_capacity, 0u);
    if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
    if (call_virtual(rt, ctx, list, 0x78u, {list}) != 0u) {
        const u32 counted = word(rt, source + 4u);
        if (counted == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
        const u32 wanted = call_virtual(rt, ctx, counted, 0x7Cu, {counted});
        const u32 end = word(rt, vector_end);
        const u32 begin = word(rt, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        const u32 zero = frame.at(8u);
        put(rt, zero, 0u);
        if (wanted < size) {
            call(rt, ctx, 0x08BF9B6Cu, {vector, begin + wanted * 4u, end});
        } else {
            call(rt, ctx, 0x08BFB68Cu, {vector, end, wanted - size, zero});
        }
        const u32 item = frame.at(0x14u);
        const u32 item_copy = frame.at(0x18u);
        for (u32 index = 0u; index != wanted; ++index) {
            const u32 slot = word(rt, vector) + index * 4u;
            const u32 items = word(rt, source + 4u);
            if (items == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50BCu});
            call_virtual(rt, ctx, items, 0x84u, {item, items, index});
            call(rt, ctx, 0x089A354Cu, {item_copy, item});
            put(rt, slot, word(rt, item_copy));
            call(rt, ctx, guest::holder_destroy, {item_copy});
            call(rt, ctx, guest::holder_destroy, {item});
        }
    } else {
        const u32 end = word(rt, vector_end);
        const u32 begin = word(rt, vector);
        const u32 wanted = count - 1u;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        const u32 zero = frame.at(4u);
        put(rt, zero, 0u);
        if (wanted < size) {
            call(rt, ctx, 0x08BF9B6Cu, {vector, begin + wanted * 4u, end});
        } else {
            call(rt, ctx, 0x08BFB68Cu, {vector, end, wanted - size, zero});
        }
        const u32 item_copy = frame.at(0x10u);
        u32 from = source + 4u;
        u32 offset = 0u;
        for (u32 next = 1u; next != count; ++next, offset += 4u, from += 4u) {
            const u32 base = word(rt, vector);
            call(rt, ctx, 0x089A354Cu, {item_copy, from});
            put(rt, base + offset, word(rt, item_copy));
            call(rt, ctx, guest::holder_destroy, {item_copy});
        }
    }
    call(rt, ctx, 0x089AB370u, {prepared, destination});
    const u32 target = word(rt, prepared);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x089B1CC8u, {target, word(rt, copy), vector});
    call(rt, ctx, guest::holder_destroy, {prepared});
    call(rt, ctx, 0x08BF8B48u, {word(rt, vector), word(rt, vector_end), frame.at(0u)});
    const u32 storage = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, vector_capacity) - storage) >> 2);
    give(ctx, capacity);
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, capacity * 4u, 4u});
    call(rt, ctx, guest::holder_destroy, {copy});
}

// Static initialiser shape: only for (argument 0, argument 1) == (1, 0xFFFF) it registers three static objects, the last
// with a copy of the two words at 0x08C8C914.
void func_089B35BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (initialise != 1u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF4B78u, 0x08CA5630u, 0x130u, 0x089B3418u, 0x089B3CD8u, 0x089B343Cu});
    call(rt, ctx, 0x0897D534u, {0x08CF4B68u, 0x08CA5630u, 0x089B437Cu, 0x089B3A58u});
    const u32 high = word(rt, 0x08C8C918u);
    const u32 low = word(rt, 0x08C8C914u);
    const u32 pair = frame.at(0u);
    put(rt, pair, low);
    put(rt, pair + 4u, high);
    give(ctx, 0x08C8C914u);
    call(rt, ctx, 0x08BFD208u, {0x08CF4B94u, 0x08CA563Cu, pair, 0x08CF4B68u, low, high});
}

// When argument 2 is positive: gets an object from 0x089B3840 and passes it to 0x089B34B0 with whether virtual +0x3C of
// the object behind *argument 3 answered non-zero.
void func_089B3880(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    const u32 owner_holder = frame.at(0u);
    call(rt, ctx, 0x089B3840u, {owner_holder});
    const u32 owner = word(rt, owner_holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA567Cu});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5650u});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x089B34B0u, {owner, answer != 0u ? 1u : 0u});
    call(rt, ctx, guest::holder_destroy, {owner_holder});
}

// Walks the nodes from object (argument 0) +0xF4 and returns the last one whose name equals the string at *argument 1
// (compare the common length, then the lengths); 0 when none does.
void func_089B3A9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(4u);
    const u32 wanted_length = frame.at(8u);
    const u32 name_length = frame.at(0xCu);
    u32 found = 0u;
    for (u32 node = word(rt, object + 0xF4u); node != 0u; node = call(rt, ctx, 0x08968A38u, {node})) {
        const u32 value = call(rt, ctx, 0x08A7BDB0u, {node});
        call(rt, ctx, 0x08B85EB8u, {name, value, frame.at(1u)});
        const u32 head = word(rt, wanted);
        const u32 data = word(rt, name);
        const u32 length = word(rt, head - 0xCu);
        put(rt, wanted_length, length);
        const u32 other = word(rt, data - 0xCu);
        const u32 shorter = other < length ? name_length : wanted_length;
        put(rt, name_length, other);
        u32 difference = length - other;
        const u32 compared = call(rt, ctx, guest::memcmp, {head, data, word(rt, shorter), shorter});
        if (compared != 0u) difference = compared;
        if (difference == 0u) found = node;
        release_string_067(rt, ctx, data, frame.at(0u));
    }
    give(ctx, found);
}

// When argument 2 is positive: looks up (0x089B3A9C) the node named by the string of the object behind *argument 3 in the
// object from 0x089B3840, boxes it with 0x089A32B4 and stores the box in the holder of argument 0.
void func_089B3DC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    const u32 node_slot = frame.at(4u);
    const u32 box = frame.at(8u);
    const u32 text = frame.at(0xCu);
    const u32 owner_holder = frame.at(0x10u);

    call(rt, ctx, 0x089B3840u, {owner_holder});
    const u32 owner = word(rt, owner_holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA567Cu});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5650u});
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u32 node = call(rt, ctx, 0x089B3A9Cu, {owner, text});

    const u32 data = word(rt, text);
    give(ctx, 0x08D74FD0u);
    release_string_067(rt, ctx, data, frame.at(0u));
    put(rt, node_slot, node);
    call(rt, ctx, 0x089A32B4u, {box, node_slot});
    const u32 boxed = word(rt, box);
    if (destination != box) call(rt, ctx, guest::holder_reset, {destination, boxed});
    call(rt, ctx, guest::holder_destroy, {box});
    call(rt, ctx, guest::holder_destroy, {owner_holder});
}

} // namespace st_089ADF70
} // namespace gt::game

GT_DECOMP(0x089ADF70u, gt::game::st_089ADF70::func_089ADF70, gt::ReturnKind::Word);
GT_DECOMP(0x089AEB0Cu, gt::game::st_089ADF70::func_089AEB0C, gt::ReturnKind::Word);
GT_DECOMP(0x089AEBE4u, gt::game::st_089ADF70::func_089AEBE4, gt::ReturnKind::Word);
GT_DECOMP(0x089AFC78u, gt::game::st_089ADF70::func_089AFC78, gt::ReturnKind::Word);
GT_DECOMP(0x089B00BCu, gt::game::st_089ADF70::func_089B00BC, gt::ReturnKind::Word);
GT_DECOMP(0x089B1D10u, gt::game::st_089ADF70::func_089B1D10, gt::ReturnKind::Word);
GT_DECOMP(0x089B35BCu, gt::game::st_089ADF70::func_089B35BC, gt::ReturnKind::Word);
GT_DECOMP(0x089B3880u, gt::game::st_089ADF70::func_089B3880, gt::ReturnKind::Word);
GT_DECOMP(0x089B3A9Cu, gt::game::st_089ADF70::func_089B3A9C, gt::ReturnKind::Word);
GT_DECOMP(0x089B3DC0u, gt::game::st_089ADF70::func_089B3DC0, gt::ReturnKind::Word);
