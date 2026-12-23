// Structured rewrites of functions from 08AC9CC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC9CC8 {

using namespace gt::game::structured;

// (self, name, create): returns the looked-up entry + 0x28; on a miss with create (low byte) builds the entry: one object per word of a
// list for the name at 0x08CB4948, else a single object made from the name. Returns 0 when nothing is found or made.
void func_08AC9CC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 create = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x1040u);
    constexpr u32 kListName = 0x08CB4948u;
    constexpr u32 kFormat = 0x08CB4950u;

    const u64 key = call_wide(rt, ctx, 0x08B1CE38u, {name, name});
    const u32 found = call(rt, ctx, 0x08AC99A4u, {static_cast<u32>(key), static_cast<u32>(key >> 32)});
    if (found != 0u) {
        give(ctx, found + 0x28u);
        return;
    }
    if (create == 0u) {
        give(ctx, 0u);
        return;
    }

    u32 entry;
    const u32 text = frame.at(0x808u);
    if (call(rt, ctx, guest::strcmp, {name, kListName}) == 0u) {
        const u32 prefix = frame.at(8u);
        const u32 path = frame.at(0x408u);
        const u32 owner = call(rt, ctx, 0x08AD354Cu);
        const u32 label = call(rt, ctx, 0x08C1A0C4u, {0x08D00138u});
        call(rt, ctx, guest::sprintf, {prefix, kFormat, owner, label});
        const u32 list = call(rt, ctx, 0x08C3CEDCu, {0x08D00120u});
        if (word(rt, list) == 0u) {
            give(ctx, 0u);
            return;
        }
        u32 count = 1u;
        while (word(rt, list + count * 4u) != 0u) ++count;

        entry = call(rt, ctx, 0x08AC9A68u, {kListName});
        const u32 objects = entry + 0x30u;
        put(rt, frame.at(4u), 0u);
        const u32 end = word(rt, objects + 4u);
        const u32 begin = word(rt, objects);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        if (count < size) {
            call(rt, ctx, 0x08C3D0C8u, {objects, begin + count * 4u, end});
        } else {
            call(rt, ctx, 0x08C3D298u, {objects, end, count - size, frame.at(4u)});
        }

        u32 total = 0u;
        for (s32 index = 0; index < signed_of(count); ++index) {
            const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
            call(rt, ctx, 0x08AD5590u, {object});
            put(rt, word(rt, objects) + index * 4u, object);
            call(rt, ctx, guest::sprintf, {path, kFormat, prefix, word(rt, list + index * 4u)});
            if (call(rt, ctx, 0x08AD5460u, {object, path}) != 0u) {
                call(rt, ctx, 0x08AD542Cu, {object});
                total += call(rt, ctx, 0x08ADC988u, {word(rt, object + 0x10u), 0u});
            }
        }
        call(rt, ctx, 0x08AD36ACu, {entry, total});

        u32 offset = 0u;
        for (s32 index = 0; index < signed_of(count); ++index) {
            const u32 object = word(rt, word(rt, objects) + index * 4u);
            const u32 resource = word(rt, object + 0x10u);
            const u32 bytes = call(rt, ctx, 0x08ADC988u, {resource, text});
            call(rt, ctx, 0x08AC963Cu, {entry, resource, text, bytes, static_cast<u32>(index), offset});
            offset += bytes;
        }
    } else {
        entry = call(rt, ctx, 0x08AC9A68u, {name});
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        call(rt, ctx, 0x08AD5590u, {object});
        if (call(rt, ctx, 0x08AD5460u, {object, name}) == 0u) {
            if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
            call(rt, ctx, 0x08AC9240u, {entry});
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x08AD542Cu, {object});
        const u32 resource = word(rt, object + 0x10u);
        const u32 bytes = call(rt, ctx, 0x08ADC988u, {resource, text});
        call(rt, ctx, 0x08AD36ACu, {entry, bytes});

        // push the object on the entry's vector (end at +4, capacity end at +8)
        put(rt, frame.at(0u), object);
        const u32 objects = entry + 0x30u;
        u32 end = word(rt, objects + 4u);
        if (end == word(rt, objects + 8u)) {
            call(rt, ctx, 0x08C3D12Cu, {objects, end, frame.at(0u)});
        } else {
            if (end != 0u) {
                put(rt, end, object);
                end = word(rt, objects + 4u);
            }
            put(rt, objects + 4u, end + 4u);
        }
        call(rt, ctx, 0x08AC963Cu, {entry, resource, text, bytes, 0u, 0u});
    }

    if (entry == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, entry + 0x28u, self);
    put(rt, entry + 0x2Cu, entry);
    give(ctx, entry + 0x28u);
}

// Calls 0x08ACA02C with (0, 0xFFFF) as a tail call.
void func_08ACA12C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACA02Cu, {0u, 0xFFFFu});
}

// Calls 0x08ACA02C with (1, 0xFFFF) as a tail call.
void func_08ACA138(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACA02Cu, {1u, 0xFFFFu});
}

// Maps the error code in a0 to the 0x8000xxxx code the game reports; unknown codes give 0x80001063.
void func_08ACA144(Runtime &rt, AllegrexContext &ctx) {
    u32 result;
    switch (argument(ctx, 0)) {
    case 0x80550901u:
    case 0x80550902u:
    case 0x80550906u:
    case 0x80550912u:
    case 0x80550916u: result = 0x80001028u; break;
    case 0x80550904u:
    case 0x80550905u:
    case 0x80550907u:
    case 0x80550908u:
    case 0x80550909u: result = 0x80001029u; break;
    case 0x80550910u: result = 0x8000102Au; break;
    case 0x80550903u:
    case 0x80550911u: result = 0x8000102Bu; break;
    case 0x80550913u:
    case 0x80550917u: result = 0x8000102Cu; break;
    case 0x80550914u: result = 0x8000102Du; break;
    case 0x80550915u: result = 0x8000102Eu; break;
    case 0x80020193u:
    case 0x80020320u:
    case 0x80020323u:
    case 0x80020324u: result = 0x80001015u; break;
    case 0x80020321u: result = 0x80001016u; break;
    case 0x80020325u: result = 0x80001017u; break;
    case 0x80000001u: result = 0x8000102Fu; break;
    case 0x80010002u: result = 0x80001014u; break;
    default: result = 0x80001063u; break;
    }
    give(ctx, result);
}

// (unused, object): when object is non-null and passes 0x08ACA4BC, calls 0x08B2EEB8 on 0x08D003E8 and returns 0; else 0x80001000.
void func_08ACA4F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u || call(rt, ctx, 0x08ACA4BCu, {object}) == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    call(rt, ctx, 0x08B2EEB8u, {0x08D003E8u});
    give(ctx, 0u);
}

// (unused, object): when object is non-null and passes 0x08ACA4BC, calls 0x08B2EE2C on 0x08D003E8 and returns 0; else 0x80001000.
void func_08ACA53C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u || call(rt, ctx, 0x08ACA4BCu, {object}) == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    call(rt, ctx, 0x08B2EE2Cu, {0x08D003E8u});
    give(ctx, 0u);
}

// Calls 0x08ACA9B4 with (1, 0xFFFF) as a tail call.
void func_08ACAA08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACA9B4u, {1u, 0xFFFFu});
}

// Calls 0x08ACA9B4 with (0, 0xFFFF) as a tail call.
void func_08ACAA14(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACA9B4u, {0u, 0xFFFFu});
}

// Calls 0x08ACB1C8 with (1, 0xFFFF) as a tail call.
void func_08ACB2F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACB1C8u, {1u, 0xFFFFu});
}

// Calls 0x08ACB1C8 with (0, 0xFFFF) as a tail call.
void func_08ACB300(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACB1C8u, {0u, 0xFFFFu});
}

// Calls 0x08ACB7CC with (1, 0xFFFF) as a tail call.
void func_08ACB8F8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACB7CCu, {1u, 0xFFFFu});
}

// Calls 0x08ACB7CC with (0, 0xFFFF) as a tail call.
void func_08ACB904(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACB7CCu, {0u, 0xFFFFu});
}

} // namespace st_08AC9CC8
} // namespace gt::game

GT_DECOMP(0x08AC9CC8u, gt::game::st_08AC9CC8::func_08AC9CC8, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA12Cu, gt::game::st_08AC9CC8::func_08ACA12C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA138u, gt::game::st_08AC9CC8::func_08ACA138, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA144u, gt::game::st_08AC9CC8::func_08ACA144, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA4F4u, gt::game::st_08AC9CC8::func_08ACA4F4, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA53Cu, gt::game::st_08AC9CC8::func_08ACA53C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACAA08u, gt::game::st_08AC9CC8::func_08ACAA08, gt::ReturnKind::Word);
GT_DECOMP(0x08ACAA14u, gt::game::st_08AC9CC8::func_08ACAA14, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB2F4u, gt::game::st_08AC9CC8::func_08ACB2F4, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB300u, gt::game::st_08AC9CC8::func_08ACB300, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB8F8u, gt::game::st_08AC9CC8::func_08ACB8F8, gt::ReturnKind::Word);
GT_DECOMP(0x08ACB904u, gt::game::st_08AC9CC8::func_08ACB904, gt::ReturnKind::Word);
