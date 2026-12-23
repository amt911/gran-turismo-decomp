// Structured rewrites of functions from 08A9C340 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9C340 {

using namespace gt::game::structured;

namespace {

// Releases the counted string whose characters start at `data` (header 0xC bytes below; the shared empty one stays). `scratch`
// is the second argument of the free.
static void release_string_102(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Returns `object` after reporting it (with the class name at `name`) when it is null.
static u32 required_102(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {name});
    return object;
}

// Points the holder at `field` at what `routine` makes from the global handle 0x08CF6ED8, through the temporary holder `temporary`.
static void reset_holder_102(Runtime &rt, AllegrexContext &ctx, u32 routine, u32 field, u32 temporary) {
    call(rt, ctx, routine, {temporary, 0x08CF6ED8u});
    if (field != temporary) call(rt, ctx, guest::holder_reset, {field, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

// One-time setup of the object (flag byte at +0x7C): runs the two hooks of every node of the list from 0x08A920E0, then builds
// the holders at +0x34 and +0x38 and links them to the members at +0x3C and +0x40.
void func_08A9C340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 ready = u8_at(rt, self + 0x7Cu);
    if (ready != 0u) {
        give(ctx, ready);
        return;
    }
    put8(rt, self + 0x7Cu, 1u);

    const u32 list = call(rt, ctx, 0x08A920E0u, {0u});
    if (list != 0u) {
        for (u32 node = list; node != 0u; node = word(rt, node + 0x10u)) call_pointer(rt, ctx, word(rt, node + 4u));
        for (u32 node = list; node != 0u; node = word(rt, node + 0x10u)) call_pointer(rt, ctx, word(rt, node + 8u));
    }

    const u32 found = frame.at(8u);
    call(rt, ctx, 0x08AA0AA4u, {found});
    if (self + 0x34u != found) call(rt, ctx, guest::holder_reset, {self + 0x34u, word(rt, found)});
    call(rt, ctx, guest::holder_destroy, {found});

    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {object, 0x08CF6F0Cu});
    put(rt, frame.at(0u), object);
    const u32 made = frame.at(4u);
    call(rt, ctx, 0x08A76AB4u, {made, frame.at(0u)});
    if (self + 0x38u != made) call(rt, ctx, guest::holder_reset, {self + 0x38u, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});

    const u32 child = required_102(rt, ctx, word(rt, self + 0x38u), 0x08CB2570u);
    call(rt, ctx, 0x08A7BE18u, {child, word(rt, self + 0x34u)});
    const u32 first = required_102(rt, ctx, word(rt, self + 0x34u), 0x08CB2570u);
    call(rt, ctx, 0x08A7BFD0u, {first, self + 0x3Cu, 0x08CF6F38u});
    const u32 second = required_102(rt, ctx, word(rt, self + 0x34u), 0x08CB2570u);
    call(rt, ctx, 0x08A7BFD0u, {second, self + 0x40u, 0x08CF6FECu});
}

// Map assignment under the lock at self + 0x4C: stores `value` in the node of the string `key` in the tree at self + 0xC,
// inserting a node when the key is not there.
void func_08A9CB38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, guest::heap_lock, {self + 0x4Cu});
    const u32 node = call(rt, ctx, 0x08C2FB58u, {self + 0xCu, key});

    bool present = false;
    if (self + 0x10u != node) {  // the lower bound is not the end node
        const u32 text = word(rt, key);
        const u32 length = word(rt, text - 0xCu);
        const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, word(rt, node + 0x10u), shorter}));
        if (order == 0) order = signed_of(length - node_length);
        present = order >= 0;
    }

    if (present) {
        put(rt, node + 0x14u, value);
    } else {
        const u32 holder = frame.at(0xCu);
        call(rt, ctx, 0x08B88F44u, {holder, key});
        put(rt, frame.at(0x10u), 0u);
        const u32 fresh = call(rt, ctx, 0x08C2FED8u, {self + 0xCu, node, holder});
        const u32 data = word(rt, holder);
        if (data - 0xCu == 0x08D74FD0u) give(ctx, 0x08D74FD0u);
        release_string_102(rt, ctx, data, frame.at(0u));
        put(rt, fresh + 0x14u, value);
    }
    call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
}

// Builds a string in `out` from `source` and the string at `slot`; with an empty one, `out` gets the string at 0x08C8FA68.
// Returns `out`.
void func_08A9CD70(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, word(rt, slot) - 0xCu) == 0u) {
        call(rt, ctx, 0x08B85EB8u, {out, 0x08C8FA68u, frame.at(4u)});
        give(ctx, out);
        return;
    }

    const u32 prefix = frame.at(0xCu), middle = frame.at(8u), suffix = frame.at(0x10u), joined = frame.at(0x14u);
    const u32 text = call(rt, ctx, 0x08A9BE00u, {source});
    call(rt, ctx, 0x08B88F44u, {prefix, text});
    call(rt, ctx, 0x08AA45F8u, {middle});
    call(rt, ctx, 0x08AA51E0u, {suffix, middle, slot});
    release_string_102(rt, ctx, word(rt, middle), frame.at(3u));

    call(rt, ctx, 0x08AA553Cu, {joined, prefix, suffix});
    call(rt, ctx, 0x08B88F44u, {out, joined});

    release_string_102(rt, ctx, word(rt, joined), frame.at(2u));
    release_string_102(rt, ctx, word(rt, suffix), frame.at(1u));
    release_string_102(rt, ctx, word(rt, prefix), frame.at(0u));
    give(ctx, out);
}

// Teardown of an object set up once (flag byte at +0x7C): notifies the nodes of the list at +0x24, resets the holders at
// +0x34..+0x40, +0x74 and +0x78, re-initialises the list at +0x2C and empties the tree at +0xC.
void func_08A9CEFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A5B8B8u, {object});
    call(rt, ctx, 0x08A7BE84u);
    const u32 ready = u8_at(rt, object + 0x7Cu);
    const u32 head = object + 0x24u;
    if (ready == 0u) {
        give(ctx, head);
        return;
    }

    const u32 end = word(rt, head);
    put8(rt, object + 0x7Cu, 0u);
    if (head != end) {
        u32 node = head;
        do {
            call_pointer(rt, ctx, word(rt, word(rt, node + 4u) + 8u), {1u});
            node = word(rt, node + 4u);
        } while (end != node);
    }

    reset_holder_102(rt, ctx, 0x08A983D8u, object + 0x78u, frame.at(0x14u));
    reset_holder_102(rt, ctx, 0x08A983D8u, object + 0x74u, frame.at(0x10u));
    reset_holder_102(rt, ctx, 0x08A7C0E0u, object + 0x40u, frame.at(0xCu));
    reset_holder_102(rt, ctx, 0x08A7C0E0u, object + 0x3Cu, frame.at(8u));
    reset_holder_102(rt, ctx, 0x08A7C0E0u, object + 0x38u, frame.at(4u));
    reset_holder_102(rt, ctx, 0x08A7C0E0u, object + 0x34u, frame.at(0u));

    const u32 list = object + 0x2Cu;
    call(rt, ctx, 0x08C2F9F0u, {list});
    put(rt, list + 4u, list);
    put(rt, list, list);

    const u32 tree = object + 0xCu;
    const u32 sentinel = object + 0x10u;
    for (u32 node = word(rt, tree + 0xCu); node != sentinel;) node = call(rt, ctx, 0x08B5F100u, {node});
    give(ctx, sentinel);
    call(rt, ctx, 0x08C301B0u, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, sentinel);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, sentinel);
    put(rt, tree + 8u, 0u);
}

// Variadic forwarder: spills the six trailing argument registers, records that va_list at self + 0x24 and calls the virtual
// function at +0x20 with the arguments unchanged.
void func_08A9E224(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, self);
    const u32 variadic = frame.at(0x18u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, variadic + i * 4u, argument(ctx, 2u + i));
    put(rt, self + 0x24u, variadic);
    call_pointer(rt, ctx, word(rt, table + 0x20u),
                 {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
                  argument(ctx, 6), argument(ctx, 7)});
}

// Fills `out` with a value looked up for `input` (the global handle 0x08CF6ED8 when `input` is null). Returns `out`.
void func_08A9FA9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (input == 0u) {
        call(rt, ctx, 0x08A76AACu, {out, 0x08CF6ED8u});
        give(ctx, out);
        return;
    }
    const u32 owner = frame.at(4u), result = frame.at(8u), name = frame.at(0u);
    call(rt, ctx, 0x08A9DD14u, {owner, 0x08CF6ED8u});
    call(rt, ctx, 0x08A76AA0u, {result});
    const u32 handle = required_102(rt, ctx, word(rt, owner), 0x08CB277Cu);
    const u32 slot = call(rt, ctx, 0x08A9BD30u, {handle});
    const u32 object = required_102(rt, ctx, word(rt, slot), 0x08CB2784u);
    call(rt, ctx, 0x08A69B3Cu, {name, input});
    call(rt, ctx, 0x08A7BFD0u, {object, result, name});
    call(rt, ctx, 0x08A69D68u, {name});
    call(rt, ctx, 0x08A76ABCu, {out, result});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {owner});
    give(ctx, out);
}

// When 0x08A69530 accepts the string made from `name`, looks up the object for it and hands it with `value` to 0x08B7C830 on
// `self`. Returns 1 when that happened, else 0.
void func_08A9FFD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    const u32 accepted = call(rt, ctx, 0x08A69530u, {text});
    const u32 data = word(rt, text);
    if (data - 0xCu == 0x08D74FD0u) give(ctx, 0x08D74FD0u);
    release_string_102(rt, ctx, data, frame.at(0u));
    if (accepted == 0u) {
        give(ctx, 0u);
        return;
    }

    const u32 owner = frame.at(0xCu), found = frame.at(0x10u), key = frame.at(4u);
    call(rt, ctx, 0x08A9DD14u, {owner});
    call(rt, ctx, 0x08A6D2D4u, {found, 0x08CFF348u});
    const u32 handle = required_102(rt, ctx, word(rt, owner), 0x08CB277Cu);
    const u32 slot = call(rt, ctx, 0x08A9BD30u, {handle});
    const u32 object = required_102(rt, ctx, word(rt, slot), 0x08CB2784u);
    call(rt, ctx, 0x08A69B3Cu, {key, name});
    call(rt, ctx, 0x08A7BFD0u, {object, found, key});
    call(rt, ctx, 0x08A69D68u, {key});

    u32 done = 0u;
    const u32 pending = word(rt, found);
    if (pending != 0u) {
        done = 1u;
        const u32 made = call(rt, ctx, 0x08A6BFFCu, {pending});
        call(rt, ctx, 0x08B7C830u, {self, made, value});
    }
    call(rt, ctx, guest::holder_destroy, {found});
    call(rt, ctx, guest::holder_destroy, {owner});
    give(ctx, done);
}

// Looks up the number named by `source` and writes it as a float to *out. Returns 1 when it was written, else 0.
void func_08AA027C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, source, frame.at(1u)});
    const u32 accepted = call(rt, ctx, 0x08A69530u, {text});
    const u32 data = word(rt, text);
    if (data - 0xCu == 0x08D74FD0u) give(ctx, 0x08D74FD0u);
    release_string_102(rt, ctx, data, frame.at(0u));
    if (accepted == 0u) {
        give(ctx, 0u);
        return;
    }

    const u32 owner = frame.at(0xCu), number = frame.at(0x10u), key = frame.at(4u);
    call(rt, ctx, 0x08A9DD14u, {owner});
    call(rt, ctx, guest::new_float_object, {number}, {0.0f});
    const u32 handle = required_102(rt, ctx, word(rt, owner), 0x08CB277Cu);
    const u32 slot = call(rt, ctx, 0x08A9BD30u, {handle});
    const u32 object = required_102(rt, ctx, word(rt, slot), 0x08CB2784u);
    call(rt, ctx, 0x08A69B3Cu, {key, source});
    call(rt, ctx, 0x08A7BFD0u, {object, number, key});
    call(rt, ctx, 0x08A69D68u, {key});

    u32 written = 0u;
    const u32 result = word(rt, number);
    if (result != 0u) {
        written = 1u;
        put_float(rt, out, call_float(rt, ctx, 0x08A87824u, {result}));
    }
    call(rt, ctx, guest::holder_destroy, {number});
    call(rt, ctx, guest::holder_destroy, {owner});
    give(ctx, written);
}

// Sets up the holder `out` with a new object, names it with two strings through a record from 0x08AA0DAC and attaches that
// record and a second new object to it. Returns `out`.
void func_08AA0AA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 record = frame.at(0x14u);

    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {object, 0x08CF6F04u});
    put(rt, frame.at(8u), object);
    call(rt, ctx, 0x08A76AB4u, {out, frame.at(8u)});
    call(rt, ctx, 0x08AA0DACu, {record});
    const u32 target = required_102(rt, ctx, word(rt, out), 0x08CB28ACu);
    call(rt, ctx, 0x08A7CE50u, {target, record});

    const u32 named = required_102(rt, ctx, word(rt, out), 0x08CB28ACu);
    const u32 first_text = frame.at(0x10u), second_text = frame.at(0xCu);
    call(rt, ctx, 0x08B85EB8u, {first_text, 0x08CB28B4u, frame.at(3u)});
    call(rt, ctx, 0x08B85EB8u, {second_text, 0x08CB28B8u, frame.at(2u)});
    call(rt, ctx, 0x08A7EAD8u, {named, record, first_text, second_text});
    release_string_102(rt, ctx, word(rt, second_text), frame.at(1u));
    release_string_102(rt, ctx, word(rt, first_text), frame.at(0u));

    const u32 extra = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    const u32 holder = frame.at(0x18u);
    call(rt, ctx, 0x08A7E914u, {extra, 0x08CF6FECu});
    put(rt, frame.at(4u), extra);
    call(rt, ctx, 0x08A76AB4u, {holder, frame.at(4u)});
    const u32 receiver = required_102(rt, ctx, word(rt, out), 0x08CB28ACu);
    call(rt, ctx, 0x08A7CE50u, {receiver, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, guest::holder_destroy, {record});
    give(ctx, out);
}

} // namespace st_08A9C340
} // namespace gt::game

GT_DECOMP(0x08A9C340u, gt::game::st_08A9C340::func_08A9C340, gt::ReturnKind::Word);
GT_DECOMP(0x08A9CB38u, gt::game::st_08A9C340::func_08A9CB38, gt::ReturnKind::Word);
GT_DECOMP(0x08A9CD70u, gt::game::st_08A9C340::func_08A9CD70, gt::ReturnKind::Word);
GT_DECOMP(0x08A9CEFCu, gt::game::st_08A9C340::func_08A9CEFC, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E224u, gt::game::st_08A9C340::func_08A9E224, gt::ReturnKind::Word);
GT_DECOMP(0x08A9FA9Cu, gt::game::st_08A9C340::func_08A9FA9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9FFD0u, gt::game::st_08A9C340::func_08A9FFD0, gt::ReturnKind::Word);
GT_DECOMP(0x08AA027Cu, gt::game::st_08A9C340::func_08AA027C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0AA4u, gt::game::st_08A9C340::func_08AA0AA4, gt::ReturnKind::Word);
