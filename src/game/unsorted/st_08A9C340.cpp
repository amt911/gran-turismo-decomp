// Structured rewrites of functions from 08A9C340 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A9C340
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A9C340;

// One-time setup of the object (flag byte at +0x7C): runs the two hooks of every node of the list from 0x08A920E0, then builds
// the holders at +0x34 and +0x38 and links them to the members at +0x3C and +0x40.
GT_FUNCTION(0x08A9C340u, func_08A9C340, Word, (Game &game, Ptr<Object_08A9C340> self)) {
    Frame frame(game, 0x30u);
    const u32 ready = self->f7C;
    if (ready != 0u) {
        return ready;
    }
    self->f7C = 1u;

    const Ptr<Object_08A9C340_list> list = func_08A920E0(game, 0u);
    if (list != 0u) {
        for (Ptr<Object_08A9C340_list> node = list; node != 0u; node = node->f10) call_pointer(game, node->f4, {});
        for (Ptr<Object_08A9C340_list> node = list; node != 0u; node = node->f10) call_pointer(game, node->f8, {});
    }

    const u32 found = frame.at(8u);
    func_08AA0AA4(game, found);
    if (self + 0x34u != found) gt_core_holder_reset(game, self + 0x34u, word(game, found));
    gt_core_holder_destroy(game, found);

    const Ptr<Object_08A7D4E4> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, 0x08CF6F0Cu);
    put(game, frame.at(0u), object);
    const u32 made = frame.at(4u);
    func_08A76AB4(game, made, frame.at(0u));
    if (self + 0x38u != made) gt_core_holder_reset(game, self + 0x38u, word(game, made));
    gt_core_holder_destroy(game, made);

    const u32 child = required_102(game.rt, game.ctx, self->f38, 0x08CB2570u);
    func_08A7BE18(game, child, self->f34);
    const u32 first = required_102(game.rt, game.ctx, self->f34, 0x08CB2570u);
    func_08A7BFD0(game, first, self + 0x3Cu, 0x08CF6F38u);
    const u32 second = required_102(game.rt, game.ctx, self->f34, 0x08CB2570u);
    return func_08A7BFD0(game, second, self + 0x40u, 0x08CF6FECu);
}

// Builds a string in `out` from `source` and the string at `slot`; with an empty one, `out` gets the string at 0x08C8FA68.
// Returns `out`.
GT_FUNCTION(0x08A9CD70u, func_08A9CD70, Void, (Game &game, u32 out, Ptr<Object_08A9BE00> source, Ptr<u32> slot)) {
    Frame frame(game, 0x40u);
    if (word(game, *slot - 0xCu) == 0u) {
        func_08B85EB8(game, out, 0x08C8FA68u, frame.at(4u));
        return;
    }

    const u32 prefix = frame.at(0xCu);
    const u32 middle = frame.at(8u);
    const u32 suffix = frame.at(0x10u);
    const u32 joined = frame.at(0x14u);
    const Ptr<Object_08808608> text = func_08A9BE00(game, source);
    func_08B88F44(game, prefix, text);
    func_08AA45F8(game, middle);
    func_08AA51E0(game, suffix, middle, pointer_cast<Object_08808608>(slot));
    release_string_102(game.rt, game.ctx, word(game, middle), frame.at(3u));

    func_08AA553C(game, joined, prefix, suffix);
    func_08B88F44(game, out, joined);

    release_string_102(game.rt, game.ctx, word(game, joined), frame.at(2u));
    release_string_102(game.rt, game.ctx, word(game, suffix), frame.at(1u));
    release_string_102(game.rt, game.ctx, word(game, prefix), frame.at(0u));
}

// Teardown of an object set up once (flag byte at +0x7C): notifies the nodes of the list at +0x24, resets the holders at
// +0x34..+0x40, +0x74 and +0x78, re-initialises the list at +0x2C and empties the tree at +0xC.
GT_FUNCTION(0x08A9CEFCu, func_08A9CEFC, Void, (Game &game, Ptr<Object_08A9CEFC> object)) {
    Frame frame(game, 0x40u);
    func_08A5B8B8(game);
    func_08A7BE84(game);
    const u32 ready = u8_at(game, object + 0x7Cu);
    const Ptr<Object_08C2F9A4> head = address_of(object->f24);
    if (ready == 0u) {
        return;
    }

    const Ptr<Object_08A9CEFC_end> end = head->f0;
    put8(game, object + 0x7Cu, 0u);
    if (head != end) {
        Ptr<Object_08C2F9A4> node = head;
        do {
            call_pointer(game, node->f4->f8, {1u});
            node = node->f4;
        } while (end != node);
    }

    reset_holder_102(game.rt, game.ctx, 0x08A983D8u, object + 0x78u, frame.at(0x14u));
    reset_holder_102(game.rt, game.ctx, 0x08A983D8u, object + 0x74u, frame.at(0x10u));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x40u, frame.at(0xCu));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x3Cu, frame.at(8u));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x38u, frame.at(4u));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x34u, frame.at(0u));

    const Ptr<Object_08C2F9F0> list = object + 0x2Cu;
    func_08C2F9F0(game, list);
    list->f4 = list;
    list->f0 = list;

    const Ptr<Object_08C301B0> tree = address_of(object->fC);
    const u32 sentinel = object + 0x10u;
    for (u32 node = tree->fC; node != sentinel;) node = func_08B5F100(game, node);
    func_08C301B0(game, tree, tree->f8);
    tree->f10 = sentinel;
    tree->f14 = 0u;
    tree->fC = sentinel;
    tree->f8 = 0u;
}

// Fills `out` with a value looked up for `input` (the global handle 0x08CF6ED8 when `input` is null). Returns `out`.
GT_FUNCTION(0x08A9FA9Cu, func_08A9FA9C, Void, (Game &game, Ptr<Object_08808608> out, Ptr<u8> input)) {
    Frame frame(game, 0x30u);
    if (input == 0u) {
        func_08A76AAC(game, out, 0x08CF6ED8u);
        return;
    }
    const u32 owner = frame.at(4u);
    const u32 result = frame.at(8u);
    const u32 name = frame.at(0u);
    func_08A9DD14(game, owner);
    func_08A76AA0(game, result);
    const u32 handle = required_102(game.rt, game.ctx, word(game, owner), 0x08CB277Cu);
    const Ptr<u32> slot = func_08A9BD30(game, handle);
    const u32 object = required_102(game.rt, game.ctx, *slot, 0x08CB2784u);
    func_08A69B3C(game, name, input);
    func_08A7BFD0(game, object, result, name);
    func_08A69D68(game, name);
    func_08A76ABC(game, out, result);
    gt_core_holder_destroy(game, result);
    gt_core_holder_destroy(game, owner);
}

// Looks up the number named by `source` and writes it as a float to *out. Returns 1 when it was written, else 0.
GT_FUNCTION(0x08AA027Cu, func_08AA027C, Void, (Game &game, Ptr<float> out, Ptr<u8> source)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(8u);
    func_08B85EB8(game, text, source, frame.at(1u));
    const u32 accepted = func_08A69530(game, text);
    const u32 data = word(game, text);
    release_string_102(game.rt, game.ctx, data, frame.at(0u));
    if (accepted == 0u) {
        return;
    }

    const u32 owner = frame.at(0xCu);
    const u32 number = frame.at(0x10u);
    const u32 key = frame.at(4u);
    func_08A9DD14(game, owner);
    adhoc_new_float_object(game, number, 0.0f);
    const u32 handle = required_102(game.rt, game.ctx, word(game, owner), 0x08CB277Cu);
    const Ptr<u32> slot = func_08A9BD30(game, handle);
    const u32 object = required_102(game.rt, game.ctx, *slot, 0x08CB2784u);
    func_08A69B3C(game, key, source);
    func_08A7BFD0(game, object, number, key);
    func_08A69D68(game, key);

    const Ptr<Object_08A87824> result = word(game, number);
    if (result != 0u) {
        *out = func_08A87824(game, result);
    }
    gt_core_holder_destroy(game, number);
    gt_core_holder_destroy(game, owner);
}

// Sets up the holder `out` with a new object, names it with two strings through a record from 0x08AA0DAC and attaches that
// record and a second new object to it. Returns `out`.
GT_FUNCTION(0x08AA0AA4u, func_08AA0AA4, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x40u);
    const u32 record = frame.at(0x14u);

    const Ptr<Object_08A7D4E4> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, 0x08CF6F04u);
    put(game, frame.at(8u), object);
    func_08A76AB4(game, out, frame.at(8u));
    func_08AA0DAC(game, record);
    const Ptr<Object_08808D54> target = required_102(game.rt, game.ctx, out->f0[0u], 0x08CB28ACu);
    func_08A7CE50(game, target, record);

    const Ptr<Object_08808D54> named = required_102(game.rt, game.ctx, out->f0[0u], 0x08CB28ACu);
    const u32 first_text = frame.at(0x10u);
    const u32 second_text = frame.at(0xCu);
    func_08B85EB8(game, first_text, 0x08CB28B4u, frame.at(3u));
    func_08B85EB8(game, second_text, 0x08CB28B8u, frame.at(2u));
    func_08A7EAD8(game, named, record, first_text, second_text);
    release_string_102(game.rt, game.ctx, word(game, second_text), frame.at(1u));
    release_string_102(game.rt, game.ctx, word(game, first_text), frame.at(0u));

    const Ptr<Object_08A7D4E4> extra = func_08A5BC20(game, 0x38u, 4u);
    const u32 holder = frame.at(0x18u);
    func_08A7E914(game, extra, 0x08CF6FECu);
    put(game, frame.at(4u), extra);
    func_08A76AB4(game, holder, frame.at(4u));
    const Ptr<Object_08808D54> receiver = required_102(game.rt, game.ctx, out->f0[0u], 0x08CB28ACu);
    func_08A7CE50(game, receiver, holder);
    gt_core_holder_destroy(game, holder);
    gt_core_holder_destroy(game, record);
}

} // namespace gt::game

