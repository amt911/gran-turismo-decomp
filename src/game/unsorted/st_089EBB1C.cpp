// Structured rewrites of functions from 089EBB1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089EBB1C {

using namespace gt::game::structured;

namespace {

// The empty string's block: a string holds a pointer to its characters, 0xC bytes into its block (reference count at +8).
static constexpr u32 kEmptyStringBlock_353 = 0x08D74FD0u;

// Drops one reference of the string whose characters are at `text` and frees its block when that was the last one.
static void release_string_353(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 block = text - 0xCu;
    if (block == kEmptyStringBlock_353) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, allocator});
}

} // namespace

} // namespace st_089EBB1C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089EBB1C;

// Mode 0: `make` builds a string from the object of a new holder and `destination` takes it. Mode 1: `store` gets that object
// and a string made from `text`. Any other mode does nothing and returns 1.
static u32 access_property_353(Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 make, u32 store) {
    const u32 destination = a0, mode = a2, text = a3;
    Frame frame(game, 0x20u);
    const u32 built = frame.at(0x0u), holder = frame.at(0x4u), value = frame.at(0x8u);
    if (mode == 0u) {
        func_089E5E50(game, holder, a1);
        const u32 held = word(game, holder);
        if (held == 0u) gt_core_null_object_check(game);
        call_address(game, make, {built, held});
        if (destination != built) gt_core_holder_reset(game, destination, word(game, built));
        gt_core_holder_destroy(game, built);
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) return 1u;
    func_089E5E50(game, holder, a1);
    func_08A76ABC(game, value, text);
    const u32 held = word(game, holder);
    if (held == 0u) gt_core_null_object_check(game);
    call_address(game, store, {held, value});
    gt_core_holder_destroy(game, value);
    return gt_core_holder_destroy(game, holder);
}

// Calls the object's virtual +0x108 with the string `name`, swaps the weak reference at +0x38 for what `create` returns and
// registers the two handlers on the object.
static u32 rebuild_child_353(Game &game, u32 self, u32 name, u32 create, u32 first_handler, u32 second_handler) {
    Frame frame(game, 0x20u);
    const u32 label = frame.at(0x4u);
    const u32 method = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, label, name, frame.at(0x1u));
    call_pointer(game, method, {self, label});
    const u32 text = word(game, label);
    release_string_353(game.rt, game.ctx, text, frame.at(0x0u));
    const u32 child = call_address(game, create, {}).v0;
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, child);
    func_08B8850C(game, self, 0x08CF6F14u, first_handler);
    return func_08B8A004(game, self, 0x08CF6F24u, second_handler);
}

// Property accessor (destination string, -, mode, text): mode 0 reads through 0x089E4D5C, mode 1 writes through 0x089EBB00.
GT_FUNCTION(0x089EBB1Cu, func_089EBB1C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return access_property_353(game, a0, a1, a2, a3, 0x089E4D5Cu, 0x089EBB00u);
}

// Property accessor (destination string, -, mode, text): mode 0 reads through 0x089E4D88, mode 1 writes through 0x089EBC08.
GT_FUNCTION(0x089EBC24u, func_089EBC24, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return access_property_353(game, a0, a1, a2, a3, 0x089E4D88u, 0x089EBC08u);
}

// Property accessor (destination string, -, mode, text): mode 0 reads through 0x089E4DB4, mode 1 writes through 0x089EBD10.
GT_FUNCTION(0x089EBD2Cu, func_089EBD2C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return access_property_353(game, a0, a1, a2, a3, 0x089E4DB4u, 0x089EBD10u);
}

// Destructor of `self`: frees the vector at +0x14, releases the holder at +0x10 and the strings at +8 and +4, then the base.
GT_FUNCTION(0x089ECE50u, func_089ECE50, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCFA30u);
    func_089EC798(game, self);
    func_08C0A850(game, word(game, self + 0x14u), word(game, self + 0x18u));
    const u32 begin = word(game, self + 0x14u);
    if (begin != 0u) {
        func_08A5BC54(game, begin);
        gt_core_holder_destroy(game, self + 0x10u);
    } else {
        gt_core_holder_destroy(game, self + 0x10u);
    }
    release_string_353(game.rt, game.ctx, word(game, self + 0x8u), frame.at(0x1u));
    const u32 text = word(game, self + 0x4u);
    const u32 block = text - 0xCu;
    if (block == kEmptyStringBlock_353) {
        func_08B64654(game, self);
    } else if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) {
        func_08B64654(game, self);
    } else {
        func_08B8542C(game, block);
        func_08B64654(game, self);
    }
}

// Sets the float at self+0x258 to 1 and copies 0x804 bytes from `source` to self+0x264, between 0x08B34880 and 0x08B34B1C on 0x08CF587C.
GT_FUNCTION(0x089EDA30u, func_089EDA30, Void, (Game &game, u32 self, u32 source)) {
    const u32 end = source + 0x800u;
    u32 last_word = 0u, last_fourth = 0u;
    {
        Frame frame(game, 0x10u);
        func_08B34880(game, 0x08CF587Cu);
        put_float(game, self + 0x258u, 1.0f);
        u32 from = source;
        u32 to = self + 0x264u;
        do {
            const u32 first = word(game, from);
            const u32 second = word(game, from + 4u);
            const u32 third = word(game, from + 8u);
            last_fourth = word(game, from + 0xCu);
            put(game, to, first);
            put(game, to + 4u, second);
            put(game, to + 8u, third);
            put(game, to + 0xCu, last_fourth);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        last_word = word(game, from);
        put(game, to, last_word);
    }
    func_08B34B1C(game, 0x08CF587Cu);
}

// Refreshes the holder at object+0x240 from a string built by 0x089E4C14 and clears bit 7 of the flags at +0x60.
GT_FUNCTION(0x089EFEB4u, func_089EFEB4, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 built = frame.at(0x0u);
    func_08B855E0(game, object + 0x238u, a1);
    func_089E4C14(game, built, 0x08CF6ED8u);
    const u32 holder = object + 0x240u;
    if (holder != built) gt_core_holder_reset(game, holder, word(game, built));
    gt_core_holder_destroy(game, built);
    const u32 flags = with_bit_field(word(game, object + 0x60u), 0u, 7u, 1u);
    put(game, object + 0x60u, flags);
}

// (target, object): lets the object's virtual +8 fill a request on the stack, formats it with 0x089ECF44 and hands the text to 0x089EFEB4.
GT_FUNCTION(0x089F0450u, func_089F0450, Void, (Game &game, u32 target, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 value = frame.at(0x8u);
    const u32 request = frame.at(0xCu);
    const u32 table = word(game, object);
    const u32 empty_text = kEmptyStringBlock_353 + 0xCu;
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), empty_text);
    put(game, value, empty_text);
    put(game, request, 0x08CCD9D8u);
    put(game, frame.at(0x18u), value);
    call_pointer(game, word(game, table + 8u), {object, request, table});
    const u32 request_text = word(game, frame.at(0x10u));
    put(game, request, 0x08CCD990u);
    release_string_353(game.rt, game.ctx, request_text, frame.at(0x2u));
    func_089ECF44(game, text, object, value);
    func_089EFEB4(game, target, text);
    const u32 formatted = word(game, text);
    release_string_353(game.rt, game.ctx, formatted, frame.at(0x1u));
    const u32 filled = word(game, value);
    release_string_353(game.rt, game.ctx, filled, frame.at(0x0u));
}

// Rebuilds the child of `self` (string 0x08CA8058, factory 0x089FD934, handlers 0x089F1468 and 0x089F15E4).
GT_FUNCTION(0x089F0F5Cu, func_089F0F5C, Word, (Game &game, u32 self)) {
    return rebuild_child_353(game, self, 0x08CA8058u, 0x089FD934u, 0x089F1468u, 0x089F15E4u);
}

// Destructor of `self`: destroys the range at +0x20, frees its storage, releases the holder at +0x1C and runs 0x089FDE00.
GT_FUNCTION(0x089F10A0u, func_089F10A0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBA5F8u);
    func_08B856B0(game, word(game, self + 0x20u), word(game, self + 0x24u), frame.at(0x0u));
    const u32 begin = word(game, self + 0x20u);
    if (begin != 0u) {
        func_08A5BC54(game, begin);
        gt_core_holder_destroy(game, self + 0x1Cu);
    } else {
        gt_core_holder_destroy(game, self + 0x1Cu);
    }
    return func_089FDE00(game, self);
}

// Rebuilds the child of `self` (string 0x08CA82D8, factory 0x089FEDFC, handlers 0x089F59B8 and 0x089F5660).
GT_FUNCTION(0x089F57A8u, func_089F57A8, Word, (Game &game, u32 self)) {
    return rebuild_child_353(game, self, 0x08CA82D8u, 0x089FEDFCu, 0x089F59B8u, 0x089F5660u);
}

// Rebuilds the child of `self` (string 0x08CA8358, factory 0x089FEDFC, handlers 0x089F600C and 0x089F5CB4).
GT_FUNCTION(0x089F5DFCu, func_089F5DFC, Word, (Game &game, u32 self)) {
    return rebuild_child_353(game, self, 0x08CA8358u, 0x089FEDFCu, 0x089F600Cu, 0x089F5CB4u);
}

// Runs 0x08A105B8 on `self` and, when bit 9 of its flags at +0x60 is set, clears the word at +0x78.
GT_FUNCTION(0x089F65F0u, func_089F65F0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A105B8(game, self);
    const u32 flag = word(game, self + 0x60u) & 0x200u;
    if (flag != 0u) put(game, self + 0x78u, 0u);
    return flag;
}

} // namespace gt::game
