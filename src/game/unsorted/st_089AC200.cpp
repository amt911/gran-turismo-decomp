// Structured rewrites of functions from 089AC200 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Under the heap lock: if byte +0x6C of `self` is set, calls its virtual +0x108 with a frame record and then 0x089AC0A0;
// then runs 0x089A73B8 on the member at +0x68 when there is one.
void func_089AC200(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {0x08CF4ACCu});
    if (u8_at(rt, self + 0x6Cu) != 0u) {
        const u32 record = frame.at(0u);
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x108u);
        put_float(rt, record + 0xCu, 1.0f);
        put(rt, record, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
        give(ctx, table);
        call(rt, ctx, method, {self, record});
        const float third = float_at(rt, 0x08CDE764u);
        const float fourth = float_at(rt, 0x08CDE760u);
        give(ctx, 0x08CE0000u);
        call(rt, ctx, 0x089AC0A0u, {self}, {0.0f, 0.0f, third, fourth});
    }
    const u32 member = word(rt, self + 0x68u);
    give(ctx, member);
    if (member != 0u) call(rt, ctx, 0x089A73B8u, {member, self});
    call(rt, ctx, guest::heap_unlock, {0x08CF4ACCu});
}

// Under the heap lock: stores the low byte of `flag` at +0xFC of `self` (clearing +0xFD when it turns on), then builds a
// temporary string with 0x089ACBB4, hands it to 0x089AF334 and releases it.
void func_089AF5E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(4u);
    call(rt, ctx, guest::heap_lock, {0x08CF4ACCu});
    if (flag != 0u) {
        const u32 previous = u8_at(rt, self + 0xFCu);
        give(ctx, previous);
        if (previous == 0u) put8(rt, self + 0xFDu, 0u);
    }
    put8(rt, self + 0xFCu, flag);
    call(rt, ctx, 0x089ACBB4u, {name, self});
    call(rt, ctx, 0x089AF334u, {self, name});
    release_string_347(rt, ctx, word(rt, name), frame.at(0u));
    call(rt, ctx, guest::heap_unlock, {0x08CF4ACCu});
}

// Re-points the weak reference at +0x50 of `self` to what 0x089A95D0 finds for `source` (only if 0x089BD4DC and 0x089AAC8C
// agree). With no source, or nothing at word(+0x40) + 4, the reference is just released and cleared.
void func_089AFE84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    bool linked = false;
    if (source != 0u) {
        const u32 link = word(rt, self + 0x40u);
        const u32 target = link != 0u ? word(rt, link + 4u) : 0u;
        give(ctx, target);
        linked = target != 0u;
    }
    if (!linked) {
        const u32 held = word(rt, self + 0x50u);
        if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
        put(rt, self + 0x50u, 0u);
        return;
    }
    const u32 wanted = call(rt, ctx, 0x089BD4DCu, {source});
    if (call(rt, ctx, 0x089AAC8Cu, {self}) != wanted) return;
    const u32 found = call(rt, ctx, 0x089A95D0u, {source});
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 held = word(rt, self + 0x50u);
    if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    put(rt, self + 0x50u, found);
}

// Under the heap lock, replaces the object in the weak slot at +0x44 of `self` by `incoming`: tells 0x08968E00 about the old
// one (0) and the new one (1), and moves the weak reference.
void func_089B05F8(Runtime &rt, AllegrexContext &ctx) {
    {
        const u32 self = argument(ctx, 0);
        const u32 incoming = argument(ctx, 1);
        const u32 slot = self + 0x44u;
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {0x08CF4ACCu});
        const u32 record = word(rt, slot);
        give(ctx, record);
        if (record != 0u) {
            const u32 state = word(rt, record + 4u);
            give(ctx, state);
            if (state != 0u) {
                const u32 current = word(rt, slot);
                if (current != 0u) {
                    const u32 current_state = word(rt, current + 4u);
                    give(ctx, current_state);
                    call(rt, ctx, 0x08968E00u, {current_state != 0u ? current : 0u, 0u});
                }
            }
        }
        if (incoming != 0u) {
            call(rt, ctx, 0x08968E00u, {incoming, 1u});
            call(rt, ctx, guest::object_retain_weak, {incoming});
        }
        const u32 held = word(rt, slot);
        if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
        put(rt, slot, incoming);
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF4ACCu});
}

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

// Transforms the box at `box` (x, y, width, height) by `transform`: both corners go through 0x08B4AD64 and `result` gets the
// new origin and extent.
void func_089B30F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 transform = argument(ctx, 1);
    const u32 box = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 near_corner = frame.at(0u);
    const u32 far_corner = frame.at(8u);
    const float top = float_at(rt, box + 4u);
    const float left = float_at(rt, box);
    const float width = float_at(rt, box + 8u);
    const float height = float_at(rt, box + 0xCu);
    put_float(rt, near_corner, left);
    put_float(rt, far_corner, left + width);
    put_float(rt, far_corner + 4u, top + height);
    put_float(rt, near_corner + 4u, top);
    call(rt, ctx, 0x08B4AD64u, {near_corner, transform, near_corner});
    call(rt, ctx, 0x08B4AD64u, {far_corner, transform, far_corner});
    const float x = float_at(rt, near_corner);
    const float y = float_at(rt, near_corner + 4u);
    const float right = float_at(rt, far_corner);
    const float bottom = float_at(rt, far_corner + 4u);
    put_float(rt, result, x);
    put_float(rt, result + 4u, y);
    put_float(rt, result + 0xCu, bottom - y);
    put_float(rt, result + 8u, right - x);
}

} // namespace st_089AC200
} // namespace gt::game

GT_DECOMP(0x089AC200u, gt::game::st_089AC200::func_089AC200, gt::ReturnKind::Word);
GT_DECOMP(0x089AF5E8u, gt::game::st_089AC200::func_089AF5E8, gt::ReturnKind::Word);
GT_DECOMP(0x089AFE84u, gt::game::st_089AC200::func_089AFE84, gt::ReturnKind::Word);
GT_DECOMP(0x089B05F8u, gt::game::st_089AC200::func_089B05F8, gt::ReturnKind::Word);
GT_DECOMP(0x089B25B4u, gt::game::st_089AC200::func_089B25B4, gt::ReturnKind::Word);
GT_DECOMP(0x089B30F8u, gt::game::st_089AC200::func_089B30F8, gt::ReturnKind::Word);
