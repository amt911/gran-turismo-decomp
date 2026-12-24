// shape_batch_51: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_51 {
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

// Builds a string (into `out`) from the objects of `source`; with fewer than nine fields it is the default text 13.
void func_08A1D910(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    const s32 fields = static_cast<s32>(ctx.gpr[7]);
    const u32 source = ctx.gpr[8];
    GuestFrame frame(ctx, 0xC0);
    if (fields < 9) {
        const u32 text = frame.at(0x8);
        call(rt, ctx, 0x08A85B1Cu, {text, 13});
        if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text)});
        call(rt, ctx, 0x08A5B9ECu, {text});
        return;
    }
    const u32 lookup = frame.at(0x14);
    call(rt, ctx, 0x08A1D50Cu, {lookup, key});
    const u32 entry = word(rt, lookup);
    if (entry == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA370u});
    const u32 count = call(rt, ctx, 0x08A1CB14u, {entry});
    call(rt, ctx, 0x08A5B9ECu, {lookup});

    // Six names, one from each of the first six objects, into the handles at sp+0x18..0x2C.
    for (u32 index = 0; index < 6; ++index) {
        const u32 object = word(rt, source + index * 4);
        if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
        const u32 method = word(rt, word(rt, object) + 0xC);
        call_indirect(rt, ctx, method, {frame.at(0x18 + index * 4), object});
    }
    call(rt, ctx, 0x08A85940u, {frame.at(0x30), source + 0x18});

    const u32 title = word(rt, frame.at(0x30));
    for (u32 index = 0; index < 6; ++index) put(rt, frame.at(0x58 + index * 4), word(rt, frame.at(0x18 + index * 4)));
    if (title == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA410u});
    put(rt, frame.at(0x70), call(rt, ctx, 0x08A855E8u, {title}));

    // The value (vtable +0xDC) and the unit (+0xD8) of a field object, stored at `destination` and after it.
    const auto value_of = [&](u32 offset, u32 destination) {
        u32 object = word(rt, source + offset);
        if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xDC), {object, 0});
        object = word(rt, source + offset);
        put(rt, frame.at(destination), value);
        if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
        const u32 unit = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xD8), {object});
        put(rt, frame.at(destination + 4), unit);
    };
    value_of(0x1C, 0x74);

    // A list of names, one 20-byte record each and a closing zero byte.
    u32 records = 0;
    const u32 list = word(rt, source + 0x20);
    if (list != 0) {
        const s32 names = static_cast<s32>(call_indirect(rt, ctx, word(rt, word(rt, list) + 0x7C), {list}));
        records = call(rt, ctx, 0x08B6461Cu, {(static_cast<u32>(names) + 1) * 20});
        if (names > 0) {
            const u32 handle = frame.at(0x10);
            u32 record = records;
            s32 index = 0;
            do {
                const u32 owner = word(rt, source + 0x20);
                if (owner == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
                call_indirect(rt, ctx, word(rt, word(rt, owner) + 0x84), {handle, owner, static_cast<u32>(index)});
                ++index;
                const u32 item = word(rt, handle);
                if (item == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA324u});
                call_indirect(rt, ctx, word(rt, word(rt, item) + 0xC), {frame.at(0x34), item});
                call(rt, ctx, 0x08A5B9ECu, {handle});
                call(rt, ctx, 0x08B7C830u, {record, word(rt, frame.at(0x34)), 0x14});
                const u32 characters = word(rt, frame.at(0x34));
                const u32 rep = characters - 0xC;
                record += 0x14;
                if (rep != 0x08D74FD0u) {
                    const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4, 0xFFFFFFFFu}));
                    if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0x6)});
                }
            } while (index != names);
        }
        rt.memory().store8(records + static_cast<u32>(names) * 20, 0);
    }

    for (u32 offset = 0x38; offset < 0x58; offset += 4) put(rt, frame.at(offset), 0);
    if (fields >= 13) value_of(0x30, 0x50);
    if (fields >= 12) value_of(0x2C, 0x48);
    if (fields >= 11) value_of(0x28, 0x40);
    if (fields >= 10) value_of(0x24, 0x38);

    const u32 composed = call(rt, ctx, 0x08A1D07Cu, {count, context, frame.at(0x58), frame.at(0x38), records});
    call(rt, ctx, 0x08B64654u, {records});
    const u32 result = frame.at(0xC);
    call(rt, ctx, 0x08A85B1Cu, {result, composed});
    if (out != result) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, result)});
    call(rt, ctx, 0x08A5B9ECu, {result});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x30)});

    // Drop the six name strings (the shared empty representation is never counted).
    const auto release = [&](u32 offset, u32 allocator) {
        const u32 characters = word(rt, frame.at(offset));
        const u32 rep = characters - 0xC;
        ctx.gpr[2] = 0x08D74FD0u;
        if (rep == 0x08D74FD0u) return;
        const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4, 0xFFFFFFFFu}));
        if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(allocator)});
    };
    release(0x2C, 0x5);
    release(0x28, 0x4);
    release(0x24, 0x3);
    release(0x20, 0x2);
    release(0x1C, 0x1);
    release(0x18, 0x0);
}

// Loads one car-like record (and up to eight sub-records) of a table from a data node, when its version is 4 or more.
void func_08836844(Runtime &rt, AllegrexContext &ctx) {
    if (static_cast<s32>(ctx.gpr[5]) < 4) return;
    const u32 node = ctx.gpr[6];
    GuestFrame frame(ctx, 0xA0);
    const auto require = [&](u32 value, u32 message) {
        if (value == 0) call(rt, ctx, 0x08A5BB7Cu, {message});
    };

    const u32 tag = word(rt, node + 4);
    require(tag, 0x08C9B798u);
    const u32 expected = call(rt, ctx, 0x08A85454u);
    if (call(rt, ctx, 0x08A76F20u, {tag, expected}) == 0) return;

    u32 object = word(rt, node);
    require(object, 0x08C9B798u);
    const u32 group = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3C), {object});
    object = word(rt, node + 4);
    require(object, 0x08C9B798u);
    const u32 slot = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3C), {object});

    const u32 root = frame.at(0x34);
    const u32 children = frame.at(0x38);
    const u32 field = frame.at(0x3C);
    call(rt, ctx, 0x08A76ABCu, {root, node + 8});
    call(rt, ctx, 0x08A98674u, {children, node + 0xC});
    u32 record = 0x08CEA190u + group * 0x798 + slot * 0x288;
    call(rt, ctx, 0x08A76AA0u, {field});

    // Looks `name` up under the node of `parent` into `child`; true when it is there.
    const auto find = [&](u32 parent, u32 child, u32 key, u32 name) {
        const u32 owner = word(rt, parent);
        require(owner, 0x08C9B798u);
        call(rt, ctx, 0x08A69B3Cu, {key, name});
        const u32 found = call(rt, ctx, 0x08A774B0u, {owner, child, key});
        call(rt, ctx, 0x08A69D68u, {key});
        return found != 0;
    };
    const auto integer_of = [&](u32 child) {
        const u32 value = word(rt, child);
        require(value, 0x08C9B798u);
        return call_indirect(rt, ctx, word(rt, word(rt, value) + 0x3C), {value});
    };
    const auto float_of = [&](u32 value) {
        require(value, 0x08C9B798u);
        call_indirect(rt, ctx, word(rt, word(rt, value) + 0x54), {value});
        return static_cast<float>(ctx.fpr[0]);
    };

    if (find(root, field, frame.at(0x30), 0x08C9B990u)) {
        rt.memory().store8(record + 0xF, static_cast<std::uint8_t>(integer_of(field)));
    }
    if (find(root, field, frame.at(0x2C), 0x08C9B998u)) {
        const u32 value = word(rt, field);
        require(value, 0x08C9B798u);
        const u32 text = frame.at(0x28);
        call_indirect(rt, ctx, word(rt, word(rt, value) + 0xC), {text, value});
        call(rt, ctx, 0x08B7C830u, {record, word(rt, text), 0xE});
        const u32 characters = word(rt, text);
        const u32 rep = characters - 0xC;
        if (rep != 0x08D74FD0u) {
            const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4, 0xFFFFFFFFu}));
            if (left <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0x0)});
        }
        rt.memory().store8(record + 0xE, 0);
    }
    if (find(root, field, frame.at(0x24), 0x08C9B9A0u)) put_float(rt, record + 0x18, float_of(word(rt, field)));
    if (find(root, field, frame.at(0x20), 0x08C9B9A8u)) put_float(rt, record + 0x1C, float_of(word(rt, field)));

    u32 list = word(rt, children);
    require(list, 0x08C9B7F0u);
    const s32 available = static_cast<s32>(word(rt, list + 0x18) - word(rt, list + 0x14)) >> 2;
    put(rt, frame.at(0x18), 8);
    put(rt, frame.at(0x1C), static_cast<u32>(available));
    const s32 entries = available < 9 ? available : 8;
    if (entries > 0) {
        record += 0x20;
        const u32 child = frame.at(0x40);
        const u32 value = frame.at(0x44);
        const u32 points = frame.at(0x48);
        const u32 point = frame.at(0x4C);
        s32 index = 0;
        do {
            call(rt, ctx, 0x08A76ABCu, {child, word(rt, word(rt, children) + 0x14) + static_cast<u32>(index) * 4});
            call(rt, ctx, 0x08A76AA0u, {value});
            if (find(child, value, frame.at(0x14), 0x08C9B990u)) {
                rt.memory().store8(record + 0x46, static_cast<std::uint8_t>(integer_of(value)));
            }
            if (find(child, value, frame.at(0x10), 0x08C9B9B0u)) {
                rt.memory().store8(record + 0x47, static_cast<std::uint8_t>(integer_of(value)));
            }
            if (find(child, value, frame.at(0xC), 0x08C9B9BCu)) {
                rt.memory().store8(record + 0x48, static_cast<std::uint8_t>(integer_of(value)));
            }
            if (find(child, value, frame.at(0x8), 0x08C9B9C4u)) {
                rt.memory().store8(record + 0x49, static_cast<std::uint8_t>(integer_of(value)));
            }
            if (find(child, value, frame.at(0x4), 0x08C9B9CCu)) {
                // A table of pairs of floats, its size first.
                call(rt, ctx, 0x08A98674u, {points, value});
                const u32 table = word(rt, points);
                require(table, 0x08C9B7F0u);
                const s32 size = static_cast<s32>(word(rt, table + 0x18) - word(rt, table + 0x14)) >> 2;
                rt.memory().store8(record + 0x44, static_cast<std::uint8_t>(size - 1));
                for (s32 at = 0;; ) {
                    const u32 current = word(rt, points);
                    require(current, 0x08C9B7F0u);
                    if (at >= static_cast<s32>(word(rt, current + 0x18) - word(rt, current + 0x14)) >> 2) break;
                    call(rt, ctx, 0x08A98674u,
                         {point, word(rt, word(rt, points) + 0x14) + static_cast<u32>(at) * 4});
                    const float first = float_of(word(rt, word(rt, word(rt, point) + 0x14)));
                    const float second = float_of(word(rt, word(rt, word(rt, point) + 0x14) + 4));
                    const u32 offset = static_cast<u32>(at) * 16;
                    put_float(rt, word(rt, record + 0x40) + offset, first);
                    ++at;
                    put_float(rt, word(rt, record + 0x40) + offset + 4, second);
                    call(rt, ctx, 0x08A5B9ECu, {point});
                }
                call(rt, ctx, 0x08A5B9ECu, {points});
            }
            call(rt, ctx, 0x08910864u, {record});
            call(rt, ctx, 0x08A5B9ECu, {value});
            call(rt, ctx, 0x08A5B9ECu, {child});
            ++index;
            record += 0x4C;
        } while (index != entries);
    }
    call(rt, ctx, 0x08A5B9ECu, {field});
    call(rt, ctx, 0x08A5B9ECu, {children});
    call(rt, ctx, 0x08A5B9ECu, {root});
}

} // namespace shape_batch_51
} // namespace gt::game

#define SHAPE51(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_51::name, gt::ReturnKind::kind)

SHAPE51(0x08A1D910u, func_08A1D910, Void);
SHAPE51(0x08836844u, func_08836844, Void);
