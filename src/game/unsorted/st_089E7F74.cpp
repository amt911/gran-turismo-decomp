// Structured rewrites of functions from 089E7F74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E7F74 {

using namespace gt::game::structured;

// Takes over up to `count` entries of `self`, walking its indices upwards from the current one (wrapping when flag 2 of +0x150
// is set), then hands the entry reached to 0x089E7C4C. Returns 1 when it did, 0 when the walk ran out.
void func_089E7F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    s32 index = signed_of(call(rt, ctx, 0x089E4EA0u, {self}));
    const u32 span = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0) {
        if (index < 0) {
            give(ctx, 0u);
            return;
        }
        ++index;
        if (index == s32_at(rt, self + 0x154u)) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = -1;
                continue;
            }
            index = 0;
        } else if (index < 0) {
            continue;
        }
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        --remaining;
        if (call(rt, ctx, 0x089E4EA0u, {self}) == static_cast<u32>(index)) index = -1;
    }
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

// Like 0x089E7F74 but walking the indices downwards (wrapping to the count at +0x154 when flag 2 of +0x150 is set). Returns 1
// when an entry was handed to 0x089E7C4C, 0 when the walk ran out.
void func_089E80A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    s32 index = signed_of(call(rt, ctx, 0x089E4EA0u, {self}));
    const u32 span = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0) {
        if (index < 0) {
            give(ctx, 0u);
            return;
        }
        --index;
        if (index < 0) {
            if ((word(rt, self + 0x150u) & 2u) == 0u) {
                index = -1;
                continue;
            }
            index = signed_of(word(rt, self + 0x154u) - 1u);
            if (index < 0) continue;
        }
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) != 0u) continue;
        if (call(rt, ctx, 0x089E7520u, {self, entry}) == 0u) continue;
        --remaining;
        if (call(rt, ctx, 0x089E4EA0u, {self}) == static_cast<u32>(index)) index = -1;
    }
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

// Writes the floats f12 and f13 at +0x18 and +0x1C of the record of `self` that 0x089E4DE0 picks, when its index is in range.
void func_089E8238(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const s32 index = signed_of(call(rt, ctx, 0x089E4DE0u, {self, argument(ctx, 1), argument(ctx, 2)}));
    if (index < 0) return;
    if (index >= signed_of(call(rt, ctx, 0x089E6B00u, {self}))) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 1u);
    u32 record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x18u, first);
    record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x1Cu, second);
}

// Writes the floats f12 and f13 at +0x10 and +0x14 of the record of `self` that 0x089E4DE0 picks, when its index is in range.
void func_089E82BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const s32 index = signed_of(call(rt, ctx, 0x089E4DE0u, {self, argument(ctx, 1), argument(ctx, 2)}));
    if (index < 0) return;
    if (index >= signed_of(call(rt, ctx, 0x089E6B00u, {self}))) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 1u);
    u32 record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x10u, first);
    record = call(rt, ctx, 0x089E5814u, {self, static_cast<u32>(index)});
    put_float(rt, record + 0x14u, second);
}

// Script binding setup of `self`: builds a name through its virtual +0x108, swaps the object held at +0x38, then registers
// every property and method name with its accessor pair or handler.
void func_089E8CF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);

    const u32 name_slot = frame.at(4u);
    const u32 build_name = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08CA7A10u, frame.at(1u)});
    call_pointer(rt, ctx, build_name, {self, name_slot});

    const u32 text = word(rt, name_slot);
    const u32 header = text - 0xCu;
    constexpr u32 empty_header = 0x08D74FD0u;
    give(ctx, empty_header);
    if (header != empty_header) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }

    const u32 object = call(rt, ctx, 0x0899A8ECu);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, object);

    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x089E9504u});

    // Properties with two member-pointer pairs, copied to the stack from consecutive rodata entries.
    struct Property {
        u32 bind, name;
    };
    static constexpr Property properties[] = {
        {0x08C09D7Cu, 0x08CA7A70u}, {0x08C09D7Cu, 0x08CA7A7Cu}, {0x08C09D7Cu, 0x08CA78ECu}, {0x08C09D7Cu, 0x08CA78F8u},
        {0x08C09A84u, 0x08CA7904u}, {0x08C09A84u, 0x08CA7918u}, {0x08C09A84u, 0x08CA7924u}, {0x08C09C00u, 0x08CA7968u},
        {0x08C09C00u, 0x08CA7978u}, {0x08C09C00u, 0x08CA7994u}, {0x08C09C00u, 0x08CA7980u}, {0x08C09A84u, 0x08CA7930u},
        {0x08C09A84u, 0x08CA7940u}, {0x08C09A84u, 0x08CA7950u}, {0x08C09A84u, 0x08CA795Cu}};
    u32 slot = 0xF8u;
    u32 source = 0x08C8D7B8u;
    for (const Property &property : properties) {
        const u32 first_low = word(rt, source), first_high = word(rt, source + 4u);
        const u32 second_low = word(rt, source - 8u), second_high = word(rt, source - 4u);
        const u32 first = frame.at(slot);
        const u32 second = frame.at(slot - 8u);
        put(rt, first, first_low);
        put(rt, first + 4u, first_high);
        put(rt, second, second_low);
        put(rt, second + 4u, second_high);
        give(ctx, first_low);
        call(rt, ctx, property.bind, {self, property.name, first, second, first_high, second_high});
        slot -= 0x10u;
        source -= 0x10u;
    }

    call(rt, ctx, 0x08B878E8u, {self, 0x08CA7A88u, 0x089EBB1Cu, 0x089EBB1Cu});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA7A98u, 0x089EBC24u, 0x089EBC24u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA7AA8u, 0x089EBD2Cu, 0x089EBD2Cu});

    struct Method {
        u32 name, handler;
    };
    static constexpr Method methods[] = {
        {0x08CA7AB8u, 0x089E9544u}, {0x08CA7AC4u, 0x089E9620u}, {0x08CA7AD0u, 0x089E96FCu}, {0x08CA7AD8u, 0x089E97D8u},
        {0x08CA7AE4u, 0x089E6160u}, {0x08CA7AF4u, 0x089E98B4u}, {0x08CA7B04u, 0x089E8894u}, {0x08CA7B14u, 0x089E9944u},
        {0x08CA7B24u, 0x089E7A00u}, {0x08CA7B34u, 0x089E9AC8u}, {0x08CA7B44u, 0x089E7630u}, {0x08CA7B54u, 0x089E9B94u},
        {0x08CA7B68u, 0x089E7450u}, {0x08CA7B7Cu, 0x089E9C60u}, {0x08CA7B90u, 0x089E7270u}, {0x08CA7BA4u, 0x089E9D2Cu},
        {0x08CA7BB4u, 0x089E709Cu}, {0x08CA7BC4u, 0x089E9DF8u}, {0x08CA7BD4u, 0x089E6D90u}, {0x08CA7BE4u, 0x089E9EC4u},
        {0x08CA7BF8u, 0x089E6BB0u}, {0x08CA7C0Cu, 0x089E6460u}, {0x08CA7C1Cu, 0x089E6FA0u}};
    for (const Method &method : methods) {
        call(rt, ctx, 0x08B87108u, {self, method.name, method.handler});
    }

    constexpr u32 pair_source = 0x08C8D6C8u;
    const u32 pair_low = word(rt, pair_source), pair_high = word(rt, pair_source + 4u);
    const u32 pair = frame.at(8u);
    put(rt, pair + 4u, pair_high);
    put(rt, pair, pair_low);
    give(ctx, pair_source);
    call(rt, ctx, 0x08C0A010u, {self, 0x08CA7C2Cu, pair, pair_low, pair_high});

    call(rt, ctx, 0x08B878E8u, {self, 0x08CA7C38u, 0x089EBB1Cu, 0x089EBB1Cu});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA7C48u, 0x089EBC24u, 0x089EBC24u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CA7C5Cu, 0x089EBD2Cu, 0x089EBD2Cu});
}

} // namespace st_089E7F74
} // namespace gt::game

GT_DECOMP(0x089E7F74u, gt::game::st_089E7F74::func_089E7F74, gt::ReturnKind::Word);
GT_DECOMP(0x089E80A4u, gt::game::st_089E7F74::func_089E80A4, gt::ReturnKind::Word);
GT_DECOMP(0x089E8238u, gt::game::st_089E7F74::func_089E8238, gt::ReturnKind::Word);
GT_DECOMP(0x089E82BCu, gt::game::st_089E7F74::func_089E82BC, gt::ReturnKind::Word);
GT_DECOMP(0x089E8CF4u, gt::game::st_089E7F74::func_089E8CF4, gt::ReturnKind::Word);
