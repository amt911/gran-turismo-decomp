// Structured rewrites of functions from 08A32A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32A14 {

using namespace gt::game::structured;

namespace {

// Releases the string held at text_slot: the header is 0xC bytes before the characters, and unless it is the shared empty one
// its count (data - 4) drops by one; with none left, the header is freed.
static void release_text_363(Runtime &rt, AllegrexContext &ctx, u32 text_slot, u32 scratch) {
    const u32 data = word(rt, text_slot);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Replaces the weakly counted handle at object + 0x38 with a new one from 0x08A76A94, retaining the new and releasing the old.
static void install_handle_363(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
}

} // namespace

} // namespace st_08A32A14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A32A14;

// Clears the head of the object and the three words at +0x408, then continues in 0x08C1ABE0(object + 0x408, 0, argument 1).
GT_FUNCTION(0x08A32A14u, func_08A32A14, Word, (Game &game, u32 object, u32 a1)) {
    const u32 member = object + 0x408u;
    put(game, member, 0u);
    put8(game, object, 0u);
    put(game, object + 4u, 0u);
    put(game, member + 4u, 0u);
    put(game, member + 8u, 0u);
    return func_08C1ABE0(game, member, 0u, a1);
}

// Clears the head of the object and the three words at +0x408, then continues in 0x08C1ABE0(object + 0x408, 0, argument 1).
GT_FUNCTION(0x08A32BC8u, func_08A32BC8, Word, (Game &game, u32 object, u32 a1)) {
    const u32 member = object + 0x408u;
    put(game, member, 0u);
    put8(game, object, 0u);
    put(game, object + 4u, 0u);
    put(game, member + 4u, 0u);
    put(game, member + 8u, 0u);
    return func_08C1ABE0(game, member, 0u, a1);
}

// Stores the seven fields of the record (argument 0) from arguments 1 to 7.
GT_FUNCTION(0x08A33410u, func_08A33410, Void, (Game &game, u32 record, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    put(game, record + 0x1Cu, a7);
    put16(game, record + 0x14u, a1);
    put8(game, record + 0x16u, a2);
    put8(game, record + 0x17u, a3);
    put8(game, record + 0x18u, a4);
    put8(game, record + 0x19u, a5);
    put8(game, record + 0x1Au, a6);
}

// Copies the seven fields of the record (argument 0) into the out pointers in arguments 1 to 7.
GT_FUNCTION(0x08A33430u, func_08A33430, Word, (Game &game, u32 record, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    put(game, a1, static_cast<u32>(s16_at(game, record + 0x14u)));
    put(game, a2, u8_at(game, record + 0x16u));
    put(game, a3, u8_at(game, record + 0x17u));
    put(game, a4, u8_at(game, record + 0x18u));
    put(game, a5, u8_at(game, record + 0x19u));
    put(game, a6, u8_at(game, record + 0x1Au));
    const u32 last = word(game, record + 0x1Cu);
    put(game, a7, last);
    return last;
}

// Builds a new 0x24-byte object, wraps it in a temporary smart pointer and assigns that to the holder in argument 0.
GT_FUNCTION(0x08A34788u, func_08A34788, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A342CC(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, temporary, frame.at(0u));
    if (holder != temporary) gt_core_holder_reset(game, holder, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Sets up the object in argument 0: passes a text to its virtual +0x108, installs a new handle at +0x38 and registers its handlers.
GT_FUNCTION(0x08A34BACu, func_08A34BAC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 table = word(game, object);
    const u32 set_text = word(game, table + 0x108u);
    func_08B85EB8(game, text, 0x08CACE80u, frame.at(1u));
    call_address(game, set_text, {object, text});
    release_text_363(game.rt, game.ctx, text, frame.at(0u));
    install_handle_363(game.rt, game.ctx, object);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A34788u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A3449Cu);
    func_08B87108(game, object, 0x08CACE88u, 0x08A34450u);
    func_08B87108(game, object, 0x08CACE90u, 0x08A34404u);
    func_08B878E8(game, object, 0x08CACE98u, 0x08A347FCu, 0x08A347FCu);
    func_08B878E8(game, object, 0x08CACEA0u, 0x08A348C0u, 0x08A348C0u);
    return func_08B878E8(game, object, 0x08CACEACu, 0x08A349BCu, 0x08A349BCu);
}

// When the name in argument 1 differs from the string at 0x08CACEF4, forwards it and float argument 0 to the object at owner + 0x1C.
GT_FUNCTION(0x08A34FB8u, func_08A34FB8, Void, (Game &game, u32 owner, u32 name, float amount)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x20u);
        if (gt_libc_strcmp(game, name, 0x08CACEF4u) == 0u) return;
        object = word(game, owner + 0x1Cu);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08A3A3E4(game, object, name, amount);
}

// Continues in 0x08A3A6FC with the object at argument 0 + 0x18.
GT_FUNCTION(0x08A3533Cu, func_08A3533C, Void, (Game &game, u32 a0)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = word(game, a0 + 0x18u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08A3A6FC(game, object);
}

// Constructor of the object in argument 0: base part, table 0x08CCE588, two members at +0x14 / +0x18, one at +0x1C, then 0 and 1.0.
GT_FUNCTION(0x08A35594u, func_08A35594, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, object);
    const u32 first_member = object + 0x14u;
    put(game, object, 0x08CCE588u);
    func_08A3AB20(game, first_member);
    func_08A3AB20(game, object + 0x18u);
    func_08A3A91C(game, object + 0x1Cu, first_member);
    put_float(game, object + 0x24u, 1.0f);
    put(game, object + 0x20u, 0u);
}

// Only when argument 2 is 1: asks the object at *argument 3 (virtual +0x30) for a byte and hands it to a new object made from argument 1.
GT_FUNCTION(0x08A356E0u, MSound_pauseStream, Word, (Game &game, u32, u32 source, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    if (a2 != 1u) return 1u;
    const u32 provider = word(game, a3);
    if (provider == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, provider, 0x30u, {provider}).v0 & 0xFFu;
    func_08A354EC(game, frame.at(0u), source);
    const u32 created = word(game, frame.at(0u));
    if (created == 0u) gt_core_null_object_check(game);
    func_08A352F4(game, created, value);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Continues in 0x08B48A74(object + 0x14, *argument 1, 0, -1).
GT_FUNCTION(0x08A36E44u, func_08A36E44, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B48A74(game, a0 + 0x14u, word(game, a1), 0u, 0xFFFFFFFFu);
}

// Sets up the object in argument 0: passes a text to its virtual +0x108, installs a new handle at +0x38 and registers its handlers.
GT_FUNCTION(0x08A37258u, func_08A37258, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 table = word(game, object);
    const u32 set_text = word(game, table + 0x108u);
    func_08B85EB8(game, text, 0x08CAD0CCu, frame.at(1u));
    call_address(game, set_text, {object, text});
    release_text_363(game.rt, game.ctx, text, frame.at(0u));
    install_handle_363(game.rt, game.ctx, object);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A370FCu);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A36DD8u);
    func_08B87108(game, object, 0x08CAD100u, 0x08A37510u);
    func_08B87108(game, object, 0x08CAD108u, 0x08A37010u);
    return func_08B87108(game, object, 0x08CAD110u, 0x08A373A4u);
}

} // namespace gt::game
