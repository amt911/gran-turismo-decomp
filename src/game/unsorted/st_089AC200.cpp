// Structured rewrites of functions from 089AC200 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AC200 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `text` (header 0xC bytes before them), unless it is the shared
// empty one; `scratch` is a stack byte for the deallocation.
static void release_string_347(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Script binding of `self`'s class: calls its virtual +0x108 for a temporary string, renews the weak reference at +0x38 with
// the object from 0x08A76A94, then registers every method and attribute (name, handler or 8-byte descriptor).
void func_089B25B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x100u);
    const u32 name_slot = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 virtual_method = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08CA50C4u, frame.at(1u)});
    call(rt, ctx, virtual_method, {self, name_slot});
    release_string_347(rt, ctx, word(rt, name_slot), frame.at(0u));

    const u32 created = call(rt, ctx, 0x08A76A94u);
    if (created != 0u) call(rt, ctx, guest::object_retain_weak, {created});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, created);

    const auto method = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B87108u, {self, name, handler}); };
    const auto attribute = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B878E8u, {self, name, handler, handler}); };
    // Registers a property described by one 8-byte constant, passed as a copy on the stack.
    const auto property = [&](u32 registrar, u32 name, u32 offset, u32 source) {
        const u32 high = word(rt, source + 4u);
        const u32 low = word(rt, source);
        const u32 copy = frame.at(offset);
        put(rt, copy, low);
        put(rt, copy + 4u, high);
        give(ctx, source);
        call(rt, ctx, registrar, {self, name, copy});
    };
    // The same with two constants (the copies are 8 bytes apart).
    const auto property_pair = [&](u32 registrar, u32 name, u32 offset, u32 first_source, u32 second_source) {
        const u32 first_high = word(rt, first_source + 4u);
        const u32 second_high = word(rt, second_source + 4u);
        const u32 first_low = word(rt, first_source);
        const u32 second_low = word(rt, second_source);
        const u32 first = frame.at(offset);
        const u32 second = frame.at(offset - 8u);
        put(rt, first, first_low);
        put(rt, first + 4u, first_high);
        put(rt, second, second_low);
        put(rt, second + 4u, second_high);
        give(ctx, first_low);
        call(rt, ctx, registrar, {self, name, first, second});
    };

    method(0x08CA5200u, 0x089B2324u);
    method(0x08CA520Cu, 0x089B2014u);
    method(0x08CA5218u, 0x089B1D10u);
    method(0x08CA5224u, 0x089AFE00u);
    method(0x08CA5230u, 0x089B1820u);
    property(0x08BFB644u, 0x08CA523Cu, 0xE0u, 0x08C8C8D8u);
    property(0x08BFB644u, 0x08CA524Cu, 0xD8u, 0x08C8C8D0u);
    property(0x08BFD13Cu, 0x08CA525Cu, 0xD0u, 0x08C8C8C8u);
    property(0x08BFD13Cu, 0x08CA526Cu, 0xC8u, 0x08C8C8C0u);
    method(0x08CA527Cu, 0x089AB5D8u);
    method(0x08CA5284u, 0x089AEF20u);
    method(0x08CA528Cu, 0x089AECECu);
    method(0x08CA5298u, 0x089AEBE4u);
    method(0x08CA52A8u, 0x089A890Cu);
    method(0x08CA52B0u, 0x089A890Cu);
    method(0x08CA52B8u, 0x089AB54Cu);
    method(0x08CA52C4u, 0x089AB4F4u);
    method(0x08CA52D8u, 0x089AB49Cu);
    method(0x08CA52ECu, 0x089AB444u);
    method(0x08CA52FCu, 0x089AB3ECu);
    method(0x08CA530Cu, 0x089AF064u);
    method(0x08CA5318u, 0x089AF1CCu);
    property(0x08BFCC68u, 0x08CA5324u, 0xC0u, 0x08C8C8B8u);
    property(0x08BFCC68u, 0x08CA5334u, 0xB8u, 0x08C8C8B0u);
    method(0x08CA5344u, 0x089AEB0Cu);
    method(0x08CA5350u, 0x089AD804u);
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA5364u, 0x089AD804u, 0u});
    method(0x08CA536Cu, 0x089AE690u);
    method(0x08CA5378u, 0x089AE57Cu);
    method(0x08CA5388u, 0x089AD88Cu);
    method(0x08CA5398u, 0x089AB3B0u);
    method(0x08CA53A8u, 0x089AD9FCu);
    method(0x08CA53BCu, 0x089ADA98u);
    method(0x08CA53D0u, 0x089ABA7Cu);
    property_pair(0x08BFB06Cu, 0x08CA53E8u, 0xB0u, 0x08C8C8A8u, 0x08C8C8A0u);
    property_pair(0x08BFB4E0u, 0x08CA53F0u, 0xA0u, 0x08C8C898u, 0x08C8C890u);
    attribute(0x08CA53FCu, 0x089ADB38u);
    property_pair(0x08BFB06Cu, 0x08CA5404u, 0x90u, 0x08C8C888u, 0x08C8C880u);
    attribute(0x08CA540Cu, 0x089ADC30u);
    attribute(0x08CA541Cu, 0x089A8918u);
    attribute(0x08CA5428u, 0x089ADD40u);
    property_pair(0x08BFB364u, 0x08CA5440u, 0x80u, 0x08C8C878u, 0x08C8C870u);
    property_pair(0x08BFB1E8u, 0x08CA5448u, 0x70u, 0x08C8C868u, 0x08C8C860u);
    property_pair(0x08BFB06Cu, 0x08CA5450u, 0x60u, 0x08C8C858u, 0x08C8C850u);
    attribute(0x08CA5460u, 0x089ADE38u);
    attribute(0x08CA5474u, 0x089B04FCu);
    call(rt, ctx, 0x08BEEBB4u, {self, 0x08CA5480u, 0u, 0x089AB9FCu});
    call(rt, ctx, 0x08BEEBB4u, {self, 0x08CA5490u, 0u, 0x089AFF8Cu});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CA54A0u, 0x089ADF28u, 0u});
    method(0x08CA54ACu, 0x089ADF70u);
    property(0x08BFCFA0u, 0x08CA54C0u, 0x50u, 0x08C8C848u);
    property_pair(0x08BFB06Cu, 0x08CA54D4u, 0x48u, 0x08C8C840u, 0x08C8C838u);
    property_pair(0x08BFB06Cu, 0x08CA54E4u, 0x38u, 0x08C8C830u, 0x08C8C828u);
    property(0x08BFCE04u, 0x08CA54F4u, 0x28u, 0x08C8C820u);
    property(0x08BFCC68u, 0x08CA5504u, 0x20u, 0x08C8C818u);
    property(0x08BFCC68u, 0x08CA551Cu, 0x18u, 0x08C8C810u);
    property(0x08BFCC68u, 0x08CA5534u, 0x10u, 0x08C8C808u);
    property(0x08BFCC68u, 0x08CA554Cu, 0x08u, 0x08C8C800u);
    method(0x08CA5564u, 0x089AC020u);
}

} // namespace st_089AC200
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089AC200;

// Under the heap lock: if byte +0x6C of `self` is set, calls its virtual +0x108 with a frame record and then 0x089AC0A0;
// then runs 0x089A73B8 on the member at +0x68 when there is one.
GT_FUNCTION(0x089AC200u, func_089AC200, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
    if (u8_at(game, self + 0x6Cu) != 0u) {
        const u32 record = frame.at(0u);
        const u32 table = word(game, self);
        const u32 method = word(game, table + 0x108u);
        put_float(game, record + 0xCu, 1.0f);
        put(game, record, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 8u, 0u);
        low_word_before(game, table);
        call_address(game, method, {self, record});
        const float third = float_at(game, 0x08CDE764u);
        const float fourth = float_at(game, 0x08CDE760u);
        func_089AC0A0(game, self, 0.0f, 0.0f, third, fourth);
    }
    const u32 member = word(game, self + 0x68u);
    if (member != 0u) func_089A73B8(game, member, self);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu);
}

// Under the heap lock: stores the low byte of `flag` at +0xFC of `self` (clearing +0xFD when it turns on), then builds a
// temporary string with 0x089ACBB4, hands it to 0x089AF334 and releases it.
GT_FUNCTION(0x089AF5E8u, func_089AF5E8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 name = frame.at(4u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
    if (flag != 0u) {
        const u32 previous = u8_at(game, self + 0xFCu);
        if (previous == 0u) put8(game, self + 0xFDu, 0u);
    }
    put8(game, self + 0xFCu, flag);
    func_089ACBB4(game, name, self);
    func_089AF334(game, self, name);
    release_string_347(game.rt, game.ctx, word(game, name), frame.at(0u));
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu));
}

// Under the heap lock, replaces the object in the weak slot at +0x44 of `self` by `incoming`: tells 0x08968E00 about the old
// one (0) and the new one (1), and moves the weak reference.
GT_FUNCTION(0x089B05F8u, func_089B05F8, Void, (Game &game, u32 a0, u32 a1)) {
    {
        const u32 self = a0;
        const u32 incoming = a1;
        const u32 slot = self + 0x44u;
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
        const u32 record = word(game, slot);
        if (record != 0u) {
            const u32 state = word(game, record + 4u);
            if (state != 0u) {
                const u32 current = word(game, slot);
                if (current != 0u) {
                    const u32 current_state = word(game, current + 4u);
                    func_08968E00(game, current_state != 0u ? current : 0u, 0u);
                }
            }
        }
        if (incoming != 0u) {
            func_08968E00(game, incoming, 1u);
            gt_core_object_retain_weak(game, incoming);
        }
        const u32 held = word(game, slot);
        if (held != 0u) gt_core_object_release_weak(game, held);
        put(game, slot, incoming);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu);
}

} // namespace gt::game

GT_DECOMP(0x089B25B4u, gt::game::st_089AC200::func_089B25B4, gt::ReturnKind::Word);
