// Structured rewrites of functions from 0883A3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883A3DC {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is left alone, and `scratch` is the stack byte handed to the deallocator.
static void release_string_707(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes the object out of the temporary holder, converts it with 0x0884177C and destroys the holder.
static u32 unwrap_707(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 value = word(rt, holder);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C584u});
    const u32 result = call(rt, ctx, 0x0884177Cu, {value});
    call(rt, ctx, guest::holder_destroy, {holder});
    return result;
}

// Stores the temporary holder's object in `target`, then destroys the temporary.
static void move_to_holder_707(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// The four bytes of a word in reverse order.
static u32 reverse_bytes_707(u32 value) {
    return value << 24 | (value & 0x0000FF00u) << 8 | (value >> 8 & 0x0000FF00u) | value >> 24;
}

} // namespace

// Puts into the holder `target` (a0) a new integer object with the value 0x0888FC14 gives for the object that
// 0x088418B4 reads from a1.
void func_08841BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088418B4u, {frame.at(4u), argument(ctx, 1)});
    const u32 object = unwrap_707(rt, ctx, frame.at(4u));
    const u32 record = call(rt, ctx, 0x0888EB9Cu, {object});
    const u32 value = call(rt, ctx, 0x0888FC14u, {record});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    move_to_holder_707(rt, ctx, target, frame.at(0u));
}

// Puts into the holder `target` (a0) a new integer object with the byte-reversed word at +0xE0 of the record of the
// object that 0x088418B4 reads from a1.
void func_08842018(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088418B4u, {frame.at(4u), argument(ctx, 1)});
    const u32 object = unwrap_707(rt, ctx, frame.at(4u));
    const u32 record = call(rt, ctx, 0x0888EB9Cu, {object});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), reverse_bytes_707(word(rt, record + 0xE0u))});
    move_to_holder_707(rt, ctx, target, frame.at(0u));
}

} // namespace st_0883A3DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883A3DC;

// Fills a table of 8-byte pairs with 0x08930338 and returns the pair of entry `index` (a3): the one at +0 for selector
// (a2) 0, the one at +0x18 for selector 1 or 2; -1 / -1 for any other selector or when the call fails.
GT_FUNCTION(0x0883A3DCu, func_0883A3DC, DoubleWord, (Game &game, u32 a0, u32 a1, s32 selector, u32 index)) {
    Frame frame(game, 0x60u);
    if (func_08930338(game, a0, a1, frame.at(0u)) != 0u) {
        const u32 entry = frame.at(0u) + index * 8u;
        if (selector == 0) {
            return pair(word(game, entry), word(game, entry + 4u));
        }
        if (selector > 0 && selector < 3) {
            return pair(word(game, entry + 0x18u), word(game, entry + 0x1Cu));
        }
    }
    return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
}

// With a positive count (a1), assigns the first entry of the list (a2) to the holder `object` (a0): as it is when it is
// an instance of the 0x08A6BF34 class, otherwise through a new object built from its virtual +0x50 value.
GT_FUNCTION(0x0883EB00u, MSpecDB_getRaceLabel, Void, (Game &game, u32 object, s32 count, u32 list)) {
    Frame frame(game, 0xB0u);
    if (count <= 0) return;
    const u32 first = word(game, list);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 wanted_class = func_08A6BF34(game);
    if (gt_game_isInstanceOf(game, first, wanted_class) != 0u) {
        if (list != object) gt_core_holder_reset(game, object, word(game, list));
        return;
    }
    const u32 element = word(game, list);
    if (element == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, element, 0x50u, {element});
    func_0892FFE0(game, both.v0, both.v1, frame.at(0xCu), 0x80u);
    func_08B85EB8(game, frame.at(4u), frame.at(0xCu), frame.at(1u));
    func_08A6D2D4(game, frame.at(8u), frame.at(4u));
    const u32 made = word(game, frame.at(8u));
    if (object != frame.at(8u)) gt_core_holder_reset(game, object, made);
    gt_core_holder_destroy(game, frame.at(8u));
    release_string_707(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
}

// With count (a1) of 2 or more: looks up the value of the first holder of the pair `holders` (a2) and, when found, puts
// into `destination` (a0) the string 0x0883F508 formats with the second holder's virtual +0x3C result.
GT_FUNCTION(0x0883F73Cu, MSpecDB_getOpponentCars, Void, (Game &game, u32 destination, u32 a1, u32 holders)) {
    GuestResult both{};
    const bool too_few = signed_of(a1) < 2;
    Frame frame(game, 0x50u);
    if (too_few) return;
    u32 first = word(game, holders);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 wanted_class = func_08A6BF34(game);
    const bool is_instance = gt_game_isInstanceOf(game, first, wanted_class) != 0u;
    first = word(game, holders);
    if (first == 0u) gt_core_null_object_check(game);
    u32 key_low, key_high;
    if (is_instance) {
        call_virtual(game, first, 0xCu, {frame.at(8u), first});
        const u64 key = func_08930308(game, word(game, frame.at(8u)));
        key_low = static_cast<u32>(key);
        key_high = static_cast<u32>(key >> 32);
        release_string_707(game.rt, game.ctx, word(game, frame.at(8u)), frame.at(0u));
    } else {
        key_low = (both = call_virtual(game, first, 0x50u, {first})).v0;
        key_high = both.v1;
    }
    const u32 state = frame.at(0x10u);
    func_08931B74(game, state);
    if (func_08931D70(game, state, 0u, key_low, key_high) != 0u) {
        const u32 second = word(game, holders + 4u);
        if (second == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, second, 0x3Cu, {second}).v0;
        const u32 text = frame.at(4u);
        func_0883F508(game, text, state, value);
        if (destination != text) gt_core_holder_reset(game, destination, word(game, text));
        gt_core_holder_destroy(game, text);
    }
    func_08931C38(game, state);
}

// Calls 0x08841784 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x088417D4u, func_088417D4, Word, (Game &game)) {
    return func_08841784(game, 1u, 0xFFFFu);
}

// Calls 0x088429A0 on the object held in the global at 0x08CE2C38.
GT_FUNCTION(0x08842CACu, func_08842CAC, Word, (Game &game)) {
    return func_088429A0(game, word(game, 0x08CE2C38u));
}

// Calls 0x08843414 with the fixed arguments 1 and 0xFFFF.
GT_FUNCTION(0x08843464u, func_08843464, Word, (Game &game)) {
    return func_08843414(game, 1u, 0xFFFFu);
}

// Registers the script class `self` (a0): names it through its virtual +0x108, takes a weak reference of the
// 0x08A76A94 object into +0x38 and registers its constants, methods and attributes.
GT_FUNCTION(0x08843F8Cu, func_08843F8C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    const u32 table = word(game, self);
    const u32 set_name = word(game, table + 0x108u);
    func_08B85EB8(game, name, 0x08C9C7CCu, frame.at(1u));
    call_pointer(game, set_name, {self, name});
    release_string_707(game.rt, game.ctx, word(game, name), frame.at(0u));
    const u32 made = func_08A76A94(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, made);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08844338u);
    func_08B8A004(game, self, 0x08CF6F24u, 0x0884340Cu);
    func_08B87108(game, self, 0x08C9C820u, 0x08843978u);
    func_08B87108(game, self, 0x08C9C82Cu, 0x08843924u);
    func_08B87108(game, self, 0x08C9C838u, 0x088438D0u);
    func_08B87108(game, self, 0x08C9C850u, 0x08843BD0u);
    func_08B878E8(game, self, 0x08C9C864u, 0x08843D64u, 0x08843D64u);
    func_08B878E8(game, self, 0x08C9C878u, 0x08843DF4u, 0x08843838u);
    func_08B878E8(game, self, 0x08C9C890u, 0x08843E7Cu, 0x088437A0u);
    func_08B878E8(game, self, 0x08C9C8A0u, 0x08843F04u, 0x08843708u);
    return func_08B878E8(game, self, 0x08C9C8B4u, 0x08843680u, 0x088435E8u);
}

// Registers (0x08843F8C) the class object held in the global at 0x08CE2C54.
GT_FUNCTION(0x08844174u, func_08844174, Word, (Game &game)) {
    return func_08843F8C(game, word(game, 0x08CE2C54u));
}

} // namespace gt::game

GT_DECOMP(0x08841BD4u, gt::game::st_0883A3DC::func_08841BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08842018u, gt::game::st_0883A3DC::func_08842018, gt::ReturnKind::Word);
