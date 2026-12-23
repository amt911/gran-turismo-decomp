// shape_batch_25: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_25 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Fills a set from a list of key/value name pairs (0-terminated), then appends the finished entry to the vector at self+0x408
// and marks self ready.
void func_08A32D14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 pairs = ctx.gpr[6];
    gt::GuestFrame frame(ctx, 0x60);
    const u32 sp = frame.at(0);
    const u32 list = self + 0x408;
    put(rt, sp + 0x20, self);
    put(rt, sp + 0x24, list);
    call(rt, ctx, 0x08A40C24u, {sp + 0x14, word(rt, list + 4) - 4, pairs});
    call(rt, ctx, 0x08A431F8u, {sp + 0x18});
    const u32 set = word(rt, sp + 0x14);
    if (set == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CACC60u});
    const auto release = [&](u32 holder, u32 flag) {
        const u32 text = word(rt, holder);
        if (text - 0xC != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {text - 0xC, flag});
    };
    call(rt, ctx, 0x08B85EB8u, {sp + 0x10, name, sp + 5});
    call(rt, ctx, 0x08A42F54u, {set, sp + 0x10, sp + 0x18});
    release(sp + 0x10, sp + 2);
    for (u32 offset = 0; word(rt, pairs + offset) != 0; offset += 8) {
        call(rt, ctx, 0x08A431F8u, {sp + 0x1C});
        const u32 entry = word(rt, sp + 0x1C);
        if (entry == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CACC60u});
        call(rt, ctx, 0x08B85EB8u, {sp + 0xC, word(rt, pairs + offset + 4), sp + 4});
        call(rt, ctx, 0x08B855E0u, {entry + 0x44, sp + 0xC});
        release(sp + 0xC, sp + 1);
        const u32 target = word(rt, sp + 0x18);
        if (target == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CACC60u});
        call(rt, ctx, 0x08B85EB8u, {sp + 8, word(rt, pairs + offset), sp + 3});
        call(rt, ctx, 0x08A430A8u, {target, sp + 8, sp + 0x1C});
        release(sp + 8, sp);
        call(rt, ctx, 0x08A5B9ECu, {sp + 0x1C});
    }
    const u32 vector = word(rt, sp + 0x24);
    u32 end = word(rt, vector + 4);
    const u32 capacity = word(rt, vector + 8);
    const u32 owner = word(rt, sp + 0x20);
    if (end != capacity) {
        if (end != 0) {
            call(rt, ctx, 0x08A40C24u, {end, sp + 0x18});
            end = word(rt, word(rt, sp + 0x24) + 4);
        }
        put(rt, word(rt, sp + 0x24) + 4, end + 4);
    } else {
        call(rt, ctx, 0x08C1ABE0u, {word(rt, sp + 0x24), word(rt, owner + 0x40C), sp + 0x18});
    }
    const u32 done = word(rt, sp + 0x20);
    rt.memory().store8(done, 1);
    rt.memory().store8(done + 8, 0);
    put(rt, done + 4, 0);
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x18});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x14});
}

// Module event handler: (1, 0xFFFF) builds the static objects and registers eight name/handler pairs; (0, 0xFFFF) tears down.
void func_089EDC38(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    if (phase == 1) {
        ctx.gpr[2] = 0xFFFF;
        if (priority != 0xFFFF) return;
        gt::GuestFrame frame(ctx, 0x50);
        const u32 sp = frame.at(0);
        call(rt, ctx, 0x08A92114u, {0x08CF57D0u, 0x08CA7E14u, 0xE70u, 0x089ED9F8u, 0x089EF564u, 0x089EDA1Cu});
        call(rt, ctx, 0x08B28D34u, {0x08CF587Cu});
        call(rt, ctx, 0x08B20920u, {0x08CF5874u, 0x08C8D7DCu});
        call(rt, ctx, 0x08B20920u, {0x08CF586Cu, 0x08C8D7CCu});
        call(rt, ctx, 0x0897D534u, {0x08CF57C0u, 0x08CA7E14u, 0x089EFE94u, 0x089EF234u});
        const auto add = [&](u32 pair, u32 slot, u32 object, u32 text) {
            const u32 high = word(rt, pair + 4);
            const u32 low = word(rt, pair);
            put(rt, slot, low);
            put(rt, slot + 4, high);
            call(rt, ctx, 0x08C0AAC4u, {object, text, slot, 0x08CF57C0u, low, high});
        };
        add(0x08C8D838u, sp + 0x38, 0x08CF585Cu, 0x08CA7E20u);
        add(0x08C8D830u, sp + 0x30, 0x08CF584Cu, 0x08CA7E2Cu);
        add(0x08C8D828u, sp + 0x28, 0x08CF583Cu, 0x08CA7E38u);
        add(0x08C8D820u, sp + 0x20, 0x08CF582Cu, 0x08CA7E44u);
        add(0x08C8D818u, sp + 0x18, 0x08CF581Cu, 0x08CA7E50u);
        add(0x08C8D810u, sp + 0x10, 0x08CF580Cu, 0x08CA7E5Cu);
        add(0x08C8D808u, sp + 8, 0x08CF57FCu, 0x08CA7E68u);
        add(0x08C8D800u, sp, 0x08CF57ECu, 0x08CA7E78u);
        return;
    }
    ctx.gpr[2] = 0xFFFF;
    if (phase == 0 && priority == 0xFFFF) gt::tail_call(ctx, 0x08B28BE0u, {0x08CF587Cu});
}

// When count > 0: reads the current record's settings and writes four text fields and one float field of the panel.
void func_08A23118(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 holder = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0xE0);
    const u32 sp = frame.at(0);
    if (count <= 0) return;
    for (u32 offset = 0; offset < 0x88; offset += 4) put(rt, sp + 0x20 + offset, 0);
    const u32 manager = call(rt, ctx, 0x08ABC2B8u, {0x08CAAC44u});
    if (manager == 0) return;
    if (call(rt, ctx, 0x08ABC608u, {manager, sp + 0x20}) == 0) return;
    const u32 object = word(rt, holder);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAAA48u});
    const u32 index = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3C), {object});
    call(rt, ctx, 0x08A98C1Cu, {sp + 0x1C, 5});
    const u32 record = index * 0x44 + sp;
    const u32 packed = word(rt, record + 0x20);
    u32 field = word(rt, word(rt, sp + 0x1C) + 0x14);
    call(rt, ctx, 0x08A85B1Cu, {sp + 0x18, packed & 0x3FF});
    u32 text = word(rt, sp + 0x18);
    if (field != sp + 0x18) call(rt, ctx, 0x08A5BAD8u, {field, text});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x18});
    field = word(rt, word(rt, sp + 0x1C) + 0x14) + 4;
    call(rt, ctx, 0x08A85B1Cu, {sp + 0x14, (packed >> 10) & 0x3F});
    text = word(rt, sp + 0x14);
    if (field != sp + 0x14) call(rt, ctx, 0x08A5BAD8u, {field, text});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x14});
    const u32 value = word(rt, record + 0x24);
    field = word(rt, word(rt, sp + 0x1C) + 0x14) + 8;
    const u32 formatted = call(rt, ctx, 0x08B20968u, {0x08CF64C4u, value});
    call(rt, ctx, 0x08B85EB8u, {sp + 0xC, formatted, sp + 1});
    call(rt, ctx, 0x08A6D2D4u, {sp + 0x10, sp + 0xC});
    text = word(rt, sp + 0x10);
    if (field != sp + 0x10) call(rt, ctx, 0x08A5BAD8u, {field, text});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x10});
    const u32 temporary = word(rt, sp + 0xC);
    if (temporary - 0xC != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {temporary - 4, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {temporary - 0xC, sp});
    field = word(rt, word(rt, sp + 0x1C) + 0x14) + 0xC;
    call(rt, ctx, 0x08A85B1Cu, {sp + 8, word(rt, record + 0x28)});
    text = word(rt, sp + 8);
    if (field != sp + 8) call(rt, ctx, 0x08A5BAD8u, {field, text});
    call(rt, ctx, 0x08A5B9ECu, {sp + 8});
    const float amount = float_at(rt, record + 0x30);
    field = word(rt, word(rt, sp + 0x1C) + 0x14) + 0x10;
    const GuestResult result = call_guest(rt, ctx, 0x08A87EECu, {sp + 4}, {amount});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    text = word(rt, sp + 4);
    if (field != sp + 4) call(rt, ctx, 0x08A5BAD8u, {field, text});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4});
    if (output != sp + 0x1C) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, sp + 0x1C)});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x1C});
}

// Tears down a screen: releases its owned objects and the four cached slots at self+0x3FE0, then resets its two views.
void func_0886309C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x40);
    const u32 sp = frame.at(0);
    const auto virtual_call = [&](u32 object, u32 slot) {
        gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
    };
    const u32 listener = word(rt, self + 0x5B8);
    if (listener != 0) virtual_call(listener, 4);
    call(rt, ctx, 0x088663ECu, {self + 0x401C});
    const u32 worker = word(rt, self + 0x5FC);
    if (worker != 0) {
        call(rt, ctx, 0x0889D674u, {worker});
        call(rt, ctx, 0x08B64654u, {worker});
    }
    u32 resource = word(rt, self + 0x5F8);
    put(rt, self + 0x5FC, 0);
    call(rt, ctx, 0x088EF7ECu, {sp + 2, resource});
    resource = word(rt, self + 0x5F4);
    put(rt, self + 0x5F8, 0);
    call(rt, ctx, 0x088B13A4u, {sp + 1, resource});
    resource = word(rt, self + 0x5F0);
    put(rt, self + 0x5F4, 0);
    call(rt, ctx, 0x088C53FCu, {sp, resource});
    const u32 child = word(rt, self + 0x5AC);
    put(rt, self + 0x5F0, 0);
    call(rt, ctx, 0x088D9E60u, {child, 0});
    call(rt, ctx, 0x08917E54u, {self + 0x5CC});
    call(rt, ctx, 0x08917F44u, {self + 0x5CC});
    call(rt, ctx, 0x08896CC0u, {self + 0x5BC});
    call(rt, ctx, 0x08865F30u, {self + 0x3F58});
    call(rt, ctx, 0x08891708u, {self + 0x3F80});
    call(rt, ctx, 0x08893654u, {self + 0x600});
    const u32 owned = word(rt, self + 0x5B0);
    if (owned != 0) {
        put(rt, self + 0x5B0, 0);
        virtual_call(owned, 4);
    }
    const u32 scene = word(rt, self + 0x5AC);
    if (scene != 0) {
        put(rt, self + 0x5AC, 0);
        call(rt, ctx, 0x088E379Cu, {scene});
        call(rt, ctx, 0x08B64654u, {scene});
    }
    call(rt, ctx, 0x0892B9DCu, {self + 0xD8, self + 0xA0});
    const u32 second = word(rt, self + 0x94);
    put(rt, self + 0x58, 0);
    rt.memory().store8(self + 0x9C, 0);
    gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, second) + 0x30), {second, 0, second});
    const u32 first = word(rt, self + 0x90);
    gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, first) + 0x30), {first, 0});
    const u32 extra = word(rt, self + 0x98);
    if (extra != 0) {
        call(rt, ctx, 0x0890B62Cu, {extra});
        call(rt, ctx, 0x08B64654u, {extra});
    }
    put(rt, self + 0x98, 0);
    for (u32 i = 0; i != 4; ++i) {
        const u32 entry = self + 0x3FE0 + i * 8;
        const u32 size = word(rt, entry + 0xC);
        if (size == 0) continue;
        const u32 cached = word(rt, entry + 0x10);
        if (cached != 0) {
            gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, cached)), {cached, size});
            put(rt, entry + 0x10, 0);
            put(rt, entry + 0xC, 0);
        }
        put(rt, entry + 0xC, 0);
        // The shared empty object, made on first use.
        if (static_cast<std::int8_t>(rt.memory().load8(0x08D75220u)) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D75220u}) != 0) {
            put(rt, 0x08D7525Cu, 0x08CBF338u);
            call(rt, ctx, 0x08B64494u, {0x08D75220u});
        }
        put(rt, entry + 0x10, 0x08D7525Cu);
    }
    virtual_call(word(rt, self + 0x94), 0x10);
    virtual_call(word(rt, self + 0x94), 0);
    virtual_call(word(rt, self + 0x90), 0x10);
    virtual_call(word(rt, self + 0x90), 0);
    call(rt, ctx, 0x08866910u, {self});
}

// Collects 23 option flags of a device into one mask and sends it, then sends its 22 signed levels scaled by 1/128.
void func_089C41FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x30);
    call(rt, ctx, 0x08B22630u, {self + 0x208});
    const u32 options = call(rt, ctx, 0x08A189A8u, {self + 0x240});
    u32 mask = call(rt, ctx, 0x08B21410u, {options, 1});
    const auto add = [&](u32 id, u32 bit) {
        if (call(rt, ctx, 0x08B21410u, {options, id}) != 0) mask |= bit;
    };
    add(2, 0x2);
    add(3, 0x4);
    add(4, 0x8);
    add(7, 0x4000);
    add(8, 0x8000);
    add(0xD, 0x10);
    add(0xE, 0x20);
    add(0xF, 0x40);
    add(0x10, 0x80);
    add(0x11, 0x100);
    add(0x12, 0x200);
    add(0x13, 0x400);
    add(0x14, 0x800);
    add(0x15, 0x1000);
    add(0x16, 0x2000);
    add(5, 0x10000);
    add(6, 0x20000);
    add(0xA, 0x40000);
    add(0xB, 0x80000);
    add(0xC, 0x100000);
    add(9, 0x200000);
    add(0, 0x400000);
    call(rt, ctx, 0x08977358u, {self, 0, mask});
    const u32 levels = call(rt, ctx, 0x08A189B4u, {self + 0x240});
    for (u32 i = 0; i != 0x16; ++i) {
        const auto level = static_cast<std::int16_t>(call(rt, ctx, 0x08B21590u, {levels, i}));
        const GuestResult result = call_guest(rt, ctx, 0x08977368u, {self, 0, i}, {psp_mul(static_cast<float>(level), 0.0078125f)});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
    }
}

// Builds a message from the object's name and one of three optional texts and posts it to the object's target.
void func_0880C584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0x60);
    const u32 sp = frame.at(0);
    call(rt, ctx, 0x08A76AA0u, {sp + 0x24});
    call(rt, ctx, 0x08B344E0u, {self});
    if (sp + 0x24 != self + 0x208) call(rt, ctx, 0x08A5BAD8u, {sp + 0x24, word(rt, self + 0x208)});
    const u32 target = word(rt, self + 0x200);
    call(rt, ctx, 0x08B3457Cu, {self});
    if (word(rt, sp + 0x24) == 0 || target == 0) {
        call(rt, ctx, 0x08A5B9ECu, {sp + 0x24});
        return;
    }
    const auto assign = [&](u32 field, u32 holder) {
        const u32 text = word(rt, holder);
        if (field != holder) call(rt, ctx, 0x08A5BAD8u, {field, text});
        call(rt, ctx, 0x08A5B9ECu, {holder});
    };
    const auto release = [&](u32 holder, u32 flag) {
        const u32 text = word(rt, holder);
        if (text - 0xC != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {text - 0xC, flag});
    };
    call(rt, ctx, 0x08A98C1Cu, {sp + 0x28, 2});
    const u32 panel = word(rt, sp + 0x28);
    if (first != 0) {
        const u32 field = word(rt, panel + 0x14);
        call(rt, ctx, 0x08A85B1Cu, {sp + 0x20, first});
        assign(field, sp + 0x20);
    } else if (second != 0) {
        const u32 field = word(rt, panel + 0x14);
        call(rt, ctx, 0x08B85EB8u, {sp + 0x18, second, sp + 3});
        call(rt, ctx, 0x08A6D2D4u, {sp + 0x1C, sp + 0x18});
        assign(field, sp + 0x1C);
        release(sp + 0x18, sp + 1);
    } else {
        const u32 field = word(rt, word(rt, sp + 0x28) + 0x14);
        call(rt, ctx, 0x08A85B1Cu, {sp + 0x14, 0});
        assign(field, sp + 0x14);
    }
    const u32 view = word(rt, sp + 0x28);
    if (third != 0) {
        const u32 field = word(rt, view + 0x14) + 4;
        call(rt, ctx, 0x08B85EB8u, {sp + 0xC, third, sp + 2});
        call(rt, ctx, 0x08A6D2D4u, {sp + 0x10, sp + 0xC});
        assign(field, sp + 0x10);
        release(sp + 0xC, sp);
    } else {
        const u32 field = word(rt, view + 0x14) + 4;
        call(rt, ctx, 0x08A6C348u, {sp + 8, 0x08CF6ED8u});
        assign(field, sp + 8);
    }
    call(rt, ctx, 0x0899C97Cu, {sp + 4, target, word(rt, self + 0x204), sp + 0x24, sp + 0x28});
    call(rt, ctx, 0x089A9324u, {target, sp + 4});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x28});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0x24});
}

// When count > 0: picks the object matching the source's name, then copies six settings of the chosen entry into it.
void func_08848398(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 source = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0x40);
    const u32 sp = frame.at(0);
    if (count <= 0) return;
    call(rt, ctx, 0x0883A2F4u, {sp + 0xC});
    u32 object = word(rt, source);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
    u32 kind = call(rt, ctx, 0x08838D64u);
    u32 entry;
    if (call(rt, ctx, 0x08A76F20u, {object, kind}) != 0) {
        call(rt, ctx, 0x08838FBCu, {sp + 8, source});
        const u32 found = word(rt, sp + 8);
        if (found == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CFDCu});
        entry = call(rt, ctx, 0x08838DC4u, {found});
        call(rt, ctx, 0x08A5B9ECu, {sp + 8});
    } else {
        object = word(rt, source);
        if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        kind = call(rt, ctx, 0x08A6BF34u);
        if (call(rt, ctx, 0x08A76F20u, {object, kind}) == 0) {
            const u32 holder = word(rt, sp + 0xC);
            if (holder == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CFDCu});
            const u32 value = word(rt, source);
            if (value == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
            ctx.gpr[3] = word(rt, value);  // v1 = the vtable at the jalr: a method with no high word leaves it
            const GuestResult wide = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, value) + 0x50), {value}, {});
            call(rt, ctx, 0x08838E68u, {holder, wide.a1, wide.v0, wide.v1});
        } else {
            const u32 value = word(rt, source);
            if (value == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
            gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, value) + 0xC), {sp + 0x10, value});
            const u32 holder = word(rt, sp + 0xC);
            u32 text = word(rt, sp + 0x10);
            if (holder == 0) {
                call(rt, ctx, 0x08A5BB7Cu, {0x08C9CFDCu});
                text = word(rt, sp + 0x10);
            }
            call(rt, ctx, 0x08838E28u, {holder, text});
            const u32 temporary = word(rt, sp + 0x10);
            if (temporary - 0xC != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {temporary - 4, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B8542Cu, {temporary - 0xC, sp});
        }
        const u32 holder = word(rt, sp + 0xC);
        if (holder == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CFDCu});
        entry = call(rt, ctx, 0x08838DC4u, {holder});
    }
    call(rt, ctx, 0x08847008u, {sp + 4, key});
    const u32 found = word(rt, sp + 4);
    if (found == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 settings = call(rt, ctx, 0x08846E50u, {found});
    call(rt, ctx, 0x08A5B9ECu, {sp + 4});
    u32 value = call(rt, ctx, 0x08931820u, {entry});
    call(rt, ctx, 0x088D4E68u, {settings, 0, value});
    value = call(rt, ctx, 0x0893182Cu, {entry});
    call(rt, ctx, 0x088D4EE4u, {settings, 0, value});
    value = call(rt, ctx, 0x08931838u, {entry});
    call(rt, ctx, 0x088D4F48u, {settings, 0, value});
    value = call(rt, ctx, 0x0893185Cu, {entry});
    call(rt, ctx, 0x088D4E68u, {settings, 1, value});
    value = call(rt, ctx, 0x08931844u, {entry});
    call(rt, ctx, 0x088D4EE4u, {settings, 1, value});
    value = call(rt, ctx, 0x08931850u, {entry});
    call(rt, ctx, 0x088D4F48u, {settings, 1, value});
    call(rt, ctx, 0x08A5B9ECu, {sp + 0xC});
}

// Deleting destructor: drops the six shared references and the member at +0x20, then frees the object.
void func_08BAE8E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    {
        gt::GuestFrame frame(ctx, 0x10);
        if (self == 0) return;
        // A count block: strong count at +4 (slot 8 disposes), weak count at +8 (slot 0xC destroys). ll/sc leaves 1 in v0.
        const auto release = [&](u32 block) {
            if (block == 0) return;
            const u32 strong = word(rt, block + 4);
            put(rt, block + 4, strong - 1);
            ctx.gpr[2] = 1;
            if (strong != 1) return;
            gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, block) + 8), {block});
            const u32 weak = word(rt, block + 8);
            put(rt, block + 8, weak - 1);
            ctx.gpr[2] = 1;
            if (weak == 1) gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, block) + 0xC), {block});
        };
        release(word(rt, self + 0x58));
        release(word(rt, self + 0x50));
        call(rt, ctx, 0x08B28DC4u, {self + 0x20});
        release(word(rt, self + 0x1C));
        release(word(rt, self + 0x14));
        release(word(rt, self + 0xC));
        release(word(rt, self + 4));
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Writes a text description of a node list into a string stream and returns it through `output`.
void func_08A82594(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x50);
    const u32 sp = frame.at(0);
    const u32 stream = sp + 0xC;
    put(rt, sp + 0x10, output);
    const u32 tail = object + 0x14;
    const u32 sentinel = object + 0x18;
    const auto write = [&](u32 to, u32 text) { return call(rt, ctx, 0x08AABA8Cu, {to, text}); };
    const auto release = [&](u32 holder, u32 flag) {
        const u32 text = word(rt, holder);
        if (text - 0xC != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {text - 0xC, flag});
    };
    call(rt, ctx, 0x08AAB5DCu, {stream});
    const u32 head = write(stream, 0x08CB1664u);
    const u32 type = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x24), {object});
    write(head, call(rt, ctx, 0x08A7BDB0u, {type}));
    const u32 line = write(stream, 0x08CB1664u);
    write(call(rt, ctx, 0x08AAB8F0u, {line, word(rt, tail + 0x14)}), 0x08CB1668u);
    write(stream, 0x08CB166Cu);
    u32 node = word(rt, tail + 0xC);
    while (node != sentinel) {
        if (word(rt, tail + 0xC) != node) write(stream, 0x08CB1670u);
        write(stream, 0x08CB166Cu);
        const u32 key = word(rt, node + 0x10);
        if (key == 0) {
            write(stream, 0x08CB1674u);
        } else {
            gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, key) + 0xC), {sp + 8, key});
            call(rt, ctx, 0x08AAB710u, {stream, sp + 8});
            release(sp + 8, sp + 2);
        }
        write(stream, 0x08CB1678u);
        const u32 value = word(rt, node + 0x14);
        if (value == 0) {
            write(stream, 0x08CB1674u);
        } else {
            gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, value) + 0xC), {sp + 4, value});
            call(rt, ctx, 0x08AAB710u, {stream, sp + 4});
            release(sp + 4, sp + 1);
        }
        write(stream, 0x08CB167Cu);
        const u32 so_far = call(rt, ctx, 0x08AAB540u, {stream});
        if (word(rt, word(rt, so_far) - 0xC) > 0x80u) {
            write(stream, 0x08CB1680u);
            break;
        }
        node = call(rt, ctx, 0x08B5F16Cu, {node});
    }
    write(stream, 0x08CB167Cu);
    write(stream, 0x08CB1688u);
    const u32 contents = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {word(rt, sp + 0x10), contents});
    release(sp + 0xC, sp);
    ctx.gpr[2] = word(rt, sp + 0x10);
}

} // namespace shape_batch_25
} // namespace gt::game

#define SHAPE25(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_25::name, gt::ReturnKind::kind)

SHAPE25(0x08A32D14u, func_08A32D14, Word);
SHAPE25(0x089EDC38u, func_089EDC38, Word);
SHAPE25(0x08A23118u, func_08A23118, Word);
SHAPE25(0x0886309Cu, func_0886309C, Word);
SHAPE25(0x089C41FCu, func_089C41FC, Word);
SHAPE25(0x0880C584u, func_0880C584, Word);
SHAPE25(0x08848398u, func_08848398, Word);
SHAPE25(0x08BAE8E0u, func_08BAE8E0, Word);
SHAPE25(0x08A82594u, func_08A82594, Word);
