// Structured rewrites of functions from 08A98B10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A98B10 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 0xC bytes before, count at data-4); the empty
// string is left alone, and `sink` is scratch stack for the free. False for the empty string.
static bool release_string_600(Runtime &rt, AllegrexContext &ctx, u32 data, u32 sink) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return false;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, sink});
    return true;
}

} // namespace

} // namespace st_08A98B10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A98B10;

// Constructor of `object`: base constructor, vtable 0x08CB7108, three words at +0x14 and the byte at +0x20 cleared.
GT_FUNCTION(0x08A98B10u, func_08A98B10, Word, (Game &game, Ptr<Object_08A987EC> object)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(object));
    object->f0 = 0x08CB7108u;
    object->f14.f0[0u] = 0u;
    object->f14.f8[0u] = 0u;
    object->f14.f0[1u] = 0u;
    object->f20 = 0u;
    return 0x08CB7108u;
}

// Builds `object` from (text, name, value): when the last four characters of *name compare equal to the string made from
// 0x08CB2698, the default holder is replaced by one made from `text` and `name`; then 0x08A9C1C0 constructs it. Returns object.
GT_FUNCTION(0x08A9D0D4u, func_08A9D0D4, Void, (Game &game, u32 object, Ptr<Object_08A9BED4> text, Ptr<Object_08808608> name, u32 a3)) {
    Frame frame(game, 0x60u);
    const u32 holder = frame.at(0x14u);
    const u32 extra = frame.at(0x8u);
    put(game, frame.at(0x20u), a3);
    func_08A90470(game, holder, 0x08CF6ED8u);
    const u32 length = word(game, name->f0[0u] - 0xCu);
    if (signed_of(length) >= 4) {
        const u32 start = length - 4u;
        if (length < start) func_08B5AEDC(game, 0x08CB2680u);
        func_08B8D96C(game, frame.at(0x10u), pointer_cast<Object_08B8D8B4_1>(name), start, 4u);
        func_08B85EB8(game, frame.at(0x4u), 0x08CB2698u, frame.at(0x2u));
        Ptr<Object_08838DA8_1> suffix = word(game, frame.at(0x10u));
        const Ptr<Object_08838DA8_1> expected = word(game, frame.at(0x4u));
        const u32 suffix_length = word(game, suffix - 0xCu);
        put(game, frame.at(0x18u), suffix_length);
        const u32 expected_length = word(game, expected - 0xCu);
        put(game, frame.at(0x1Cu), expected_length);
        const Ptr<Object_08A9D0D4_shorter> shorter = expected_length < suffix_length ? frame.at(0x1Cu) : frame.at(0x18u);
        s32 order = signed_of(suffix_length - expected_length);
        const u32 compared = gt_libc_memcmp(game, suffix, expected, shorter->f0);
        if (compared != 0u) order = signed_of(compared);
        if (release_string_600(game.rt, game.ctx, expected, frame.at(0x1u))) suffix = word(game, frame.at(0x10u));
        release_string_600(game.rt, game.ctx, suffix, frame.at(0x0u));
        if (order == 0) {
            const u32 replacement = frame.at(0xCu);
            func_08A9C7B8(game, replacement, text, name);
            gt_core_holder_reset(game, holder, word(game, replacement));
            gt_core_holder_destroy(game, replacement);
        }
    }
    func_08A76AA0(game, extra);
    func_08A9C1C0(game, object, text, holder, word(game, frame.at(0x20u)), extra, 0u, 0u);
    gt_core_holder_destroy(game, extra);
    gt_core_holder_destroy(game, holder);
}

// Runs 0x08A9D0D4 on `object` with (text, name) and the value text + 0x40; returns object.
GT_FUNCTION(0x08A9D2ACu, func_08A9D2AC, Word, (Game &game, u32 object, Ptr<Object_08A9BED4> text, Ptr<Object_08808608> a2)) {
    Frame frame(game, 0x10u);
    func_08A9D0D4(game, object, text, a2, text + 0x40u);
    return object;
}

// Singleton at 0x08CFF6EC: a nonzero low byte of the argument forgets it; otherwise it is created (0x80 bytes) if null.
// Returns the pointer as stored.
GT_FUNCTION(0x08A9DCB0u, func_08A9DCB0, Word, (Game &game, u32 a0)) {
    const u32 forget = a0 & 0xFFu;
    Frame frame(game, 0x10u);
    if (forget != 0u) {
        put(game, 0x08CFF6ECu, 0u);
    } else if (word(game, 0x08CFF6ECu) == 0u) {
        const Ptr<Object_08A9CEFC> block = func_08A5BC20(game, 0x80u, 4u);
        func_08A9DBE0(game, block);
        put(game, 0x08CFF6ECu, block);
    }
    return word(game, 0x08CFF6ECu);
}

// Constructor of `object`: base constructor, vtable 0x08CD48E0, `value` at +0x20 and +0x24 cleared.
GT_FUNCTION(0x08A9E0F4u, func_08A9E0F4, Word, (Game &game, Ptr<Object_08A9E0F4> object, Ptr<u32> value)) {
    Frame frame(game, 0x10u);
    func_08A9E820(game, pointer_cast<Object_08A9E820>(object));
    object->f0 = 0x08CD48E0u;
    object->f20 = value;
    object->f24 = 0u;
    return 0x08CD48E0u;
}

// Stores the third argument at object+0x24 and tail-calls the virtual method at vtable slot 0x20.
GT_FUNCTION(0x08A9E20Cu, func_08A9E20C, Void, (Game &game, Ptr<Object_08A9E20C> object, u32 a1, u32 a2)) {
    const Ptr<Object_08A9E20C_table> table = object->f0;
    object->f24 = a2;
    const u32 target = table->f20;
    call_address(game, target, {object, a1, a2});
}

// Takes the next word of the stream (cursor at stream+0x24) and hands it to 0x08B85EB8 with `object`; returns object.
GT_FUNCTION(0x08A9E268u, func_08A9E268, Word, (Game &game, Ptr<Object_08A9E0F4> object, Ptr<Object_08A9E268_1> stream)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A9E268_cursor> cursor = stream->f24;
    stream->f24 = cursor + 4u;
    func_08B85EB8(game, pointer_cast<Object_08B85EB8>(object), cursor->f0, frame.at(0u));
    return object;
}

// Forwards to 0x08BEED1C on the member at object+0x20; returns object.
GT_FUNCTION(0x08A9E300u, func_08A9E300, Word, (Game &game, Ptr<Object_08A9E300> object, Ptr<u8> a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08BEED1C(game, object->f20, a1, a2);
    return object;
}

// Forwards to 0x08B89054 on the member at object+0x20; returns object.
GT_FUNCTION(0x08A9E3FCu, func_08A9E3FC, Word, (Game &game, Ptr<Object_08A9E3FC> object, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B89054(game, object->f20, a1);
    return object;
}

// Looks up a value with three keys through 0x08AA0690 and, if found, converts it into (object, destination) with
// 0x08B7C830. Returns 1 when that happened, else 0.
GT_FUNCTION(0x08AA0800u, func_08AA0800, Word, (Game &game, Ptr<u8> object, u32 destination, Ptr<u8> first_key, u32 second_key, u32 third_key)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0u);
    func_08A6D2D4(game, holder, 0x08CFF348u);
    u32 converted = 0u;
    if (func_08AA0690(game, holder, first_key, second_key, third_key) != 0u && word(game, holder) != 0u) {
        const Ptr<u8> value = func_08A6BFFC(game, word(game, holder));
        func_08B7C830(game, object, value, destination);
        converted = 1u;
    }
    gt_core_holder_destroy(game, holder);
    return converted;
}

// Tail-calls the virtual method at vtable slot 0x110 with 1 as third argument.
GT_FUNCTION(0x08AA1988u, func_08AA1988, Void, (Game &game, Ptr<Object_08AA1988> object, u32 a1)) {
    const Ptr<Object_08AA1988_table> table = object->f0;
    const u32 target = table->f110;
    call_address(game, target, {object, a1, 1u});
}

} // namespace gt::game
