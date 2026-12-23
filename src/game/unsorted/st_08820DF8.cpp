// Structured rewrites of functions from 08820DF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08820DF8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (the shared empty string is left alone).
static void release_string_705(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

// Debug dump of the record in a0: builds an object at sp + 0x28 and fills it according to the record's first word
// (2, 3: a member's value; 4, 5: the +4 word; 0x20: the sub-record's name, +8/+0xC, optional data and +4).
void func_08820DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08820B14u, {record}) == 0u) return;
    if (call(rt, ctx, 0x08820AC0u) == 0u) return;
    const u32 dump = frame.at(0x28u);
    call(rt, ctx, 0x08A98C1Cu, {dump, 8u});

    const u32 kind = word(rt, record);
    if (kind >= 0x21u) {
        give(ctx, kind * 4u);
    } else {
        give(ctx, 0x08C87E78u + kind * 4u);
        switch (kind) {
        case 2u: {
            const u32 member = word(rt, record + 0x14u);
            const u32 object = word(rt, dump);
            give(ctx, object);
            const u32 value = word(rt, member);
            const u32 target = word(rt, object + 0x14u);
            const u32 holder = frame.at(0x24u);
            call(rt, ctx, guest::new_integer_object, {holder, value});
            if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
            call(rt, ctx, guest::holder_destroy, {holder});
            call(rt, ctx, 0x08820D1Cu, {0x08C99418u, dump});
            break;
        }
        case 3u: {
            const u32 object = word(rt, dump);
            give(ctx, object);
            const u32 value = word(rt, record + 0x14u);
            const u32 target = word(rt, object + 0x14u);
            const u32 holder = frame.at(0x20u);
            call(rt, ctx, 0x08A2DCE0u, {holder, value});
            if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
            call(rt, ctx, guest::holder_destroy, {holder});
            call(rt, ctx, 0x08820D1Cu, {0x08C9942Cu, dump});
            break;
        }
        case 4u: {
            const u32 object = word(rt, dump);
            give(ctx, object);
            const u32 value = word(rt, record + 4u);
            const u32 target = word(rt, object + 0x14u);
            const u32 text = frame.at(0x10u);
            const u32 holder = frame.at(0x14u);
            call(rt, ctx, 0x08B85EB8u, {text, value, frame.at(0x04u)});
            call(rt, ctx, 0x08A6D2D4u, {holder, text});
            if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
            call(rt, ctx, guest::holder_destroy, {holder});
            const u32 characters = word(rt, text);
            give(ctx, 0x08D74FD0u);
            release_string_705(rt, ctx, characters, frame.at(0x01u));
            call(rt, ctx, 0x08820D1Cu, {0x08C99558u, dump});
            break;
        }
        case 5u: {
            const u32 object = word(rt, dump);
            give(ctx, object);
            const u32 value = word(rt, record + 4u);
            const u32 target = word(rt, object + 0x14u);
            const u32 text = frame.at(0x08u);
            const u32 holder = frame.at(0x0Cu);
            call(rt, ctx, 0x08B85EB8u, {text, value, frame.at(0x03u)});
            call(rt, ctx, 0x08A6D2D4u, {holder, text});
            if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
            call(rt, ctx, guest::holder_destroy, {holder});
            const u32 characters = word(rt, text);
            give(ctx, 0x08D74FD0u);
            release_string_705(rt, ctx, characters, frame.at(0x00u));
            call(rt, ctx, 0x08820D1Cu, {0x08C99564u, dump});
            break;
        }
        case 0x20u: {
            const u32 sub = word(rt, record + 0x14u);
            const u32 name = frame.at(0x2Cu);
            put(rt, name, 0x08D74FD0u + 0xCu);
            const u32 sub_kind = word(rt, sub);
            u32 literal = 0u;
            u32 length = 0u;
            switch (sub_kind) {
            case 1u: literal = 0x08C9943Cu; length = 0x14u; break;
            case 2u: literal = 0x08C99454u; length = 0x16u; break;
            case 3u: literal = 0x08C9946Cu; length = 0x14u; break;
            case 4u: literal = 0x08C99484u; length = 0x13u; break;
            case 5u: literal = 0x08C99498u; length = 0x15u; break;
            case 6u: literal = 0x08C994B0u; length = 0x15u; break;
            case 7u: literal = 0x08C994C8u; length = 0x1Au; break;
            case 8u: literal = 0x08C994E4u; length = 0x16u; break;
            case 10u: literal = 0x08C994FCu; length = 0x12u; break;
            case 11u: literal = 0x08C99510u; length = 0x13u; break;
            case 13u: literal = 0x08C99524u; length = 0x1Au; break;
            case 14u: literal = 0x08C99540u; length = 0x14u; break;
            default: break;
            }
            give(ctx, sub_kind < 0xFu ? 0x08C87EFCu + sub_kind * 4u : sub_kind * 4u);
            if (literal == 0u) break;
            call(rt, ctx, 0x08B8A4C0u, {name, literal, length});

            u32 object = word(rt, dump);
            give(ctx, object);
            const u32 low = word(rt, sub + 8u), high = word(rt, sub + 0xCu);
            u32 target = word(rt, object + 0x14u);
            const u32 long_holder = frame.at(0x1Cu);
            call(rt, ctx, guest::new_long_object, {long_holder, 0u, low, high});
            if (target != long_holder) call(rt, ctx, guest::holder_reset, {target, word(rt, long_holder)});
            call(rt, ctx, guest::holder_destroy, {long_holder});

            const s32 size = s32_at(rt, sub + 0x10u);
            if (size > 0) {
                const u32 data = call(rt, ctx, 0x08B2B5E0u, {static_cast<u32>(size)});
                call(rt, ctx, guest::memcpy, {data, word(rt, sub + 0x14u), word(rt, sub + 0x10u)});
                const u32 data_holder = frame.at(0x30u);
                call(rt, ctx, 0x08A44D9Cu, {data_holder, data, word(rt, sub + 0x10u), 1u});
                object = word(rt, dump);
                give(ctx, object);
                target = word(rt, object + 0x14u) + 4u;
                if (target != data_holder) call(rt, ctx, guest::holder_reset, {target, word(rt, data_holder)});
                call(rt, ctx, guest::holder_destroy, {data_holder});
            }

            object = word(rt, dump);
            give(ctx, object);
            const u32 value = word(rt, sub + 4u);
            target = word(rt, object + 0x14u) + 8u;
            const u32 holder = frame.at(0x18u);
            call(rt, ctx, guest::new_integer_object, {holder, value});
            if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
            call(rt, ctx, guest::holder_destroy, {holder});
            call(rt, ctx, 0x08820D1Cu, {word(rt, name), dump});
            release_string_705(rt, ctx, word(rt, name), frame.at(0x02u));
            break;
        }
        default: break;
        }
    }
    call(rt, ctx, guest::holder_destroy, {dump});
}

// Length of the zero-terminated 16-bit string at a0.
void func_088212D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 0);
    u32 length = 0u;
    while (u16_at(rt, text + length * 2u) != 0u) ++length;
    give(ctx, length);
}

// Calls 0x08824718 with (1, 0xFFFF).
void func_08824768(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    tail_call(ctx, 0x08824718u, {1u, 0xFFFFu});
}

// Calls 0x0882506C with the object held in the global at 0x08CE2B34.
void func_088257FC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0882506Cu, {word(rt, 0x08CE2B34u)});
}

// Calls 0x08829370 with (1, 0xFFFF).
void func_08829440(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    tail_call(ctx, 0x08829370u, {1u, 0xFFFFu});
}

// Calls 0x08829370 with (0, 0xFFFF).
void func_0882944C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    tail_call(ctx, 0x08829370u, {0u, 0xFFFFu});
}

// Gets a value object from 0x088297A8, converts its content and hands it through 0x0885EE58 to 0x088936D4.
void func_08829B34(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x088297A8u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 converted = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 next = call(rt, ctx, 0x0885EE58u, {converted});
    call(rt, ctx, 0x088936D4u, {next});
}

// Gets the value object for the key in a1, converts its content and passes it to 0x0885E758 with two zeros.
void func_08829C4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08829598u, {0u});
    call(rt, ctx, 0x08829604u, {0u});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x088297A8u, {holder, key});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 converted = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, 0x0885E758u, {converted, 0u, 0u});
}

// Calls 0x0882C2A8 with the object held in the global at 0x08CE2B54.
void func_0882D3D8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0882C2A8u, {word(rt, 0x08CE2B54u)});
}

// Formats the text in a1 with the values of the six objects held in the array at a3 (only when a2 >= 6), then replaces
// the holder in a0 with a new integer object of value 1.
void func_0882E624(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holders = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 6) return;
    const auto value_of = [&](u32 index) {
        const u32 object = word(rt, holders + index * 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
        return call_virtual(rt, ctx, object, 0x3Cu, {object});
    };
    const u32 first = value_of(0u);
    const u32 values = frame.at(8u);
    put8(rt, frame.at(9u), value_of(1u));
    put8(rt, frame.at(0xAu), value_of(2u));
    put8(rt, frame.at(0xBu), value_of(3u));
    put16(rt, frame.at(0xCu), value_of(4u));
    put16(rt, frame.at(0xEu), value_of(5u));

    const u32 pattern = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {pattern, text});
    const u32 object = word(rt, pattern);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 converted = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, 0x08860AD8u, {converted, first, values});
    call(rt, ctx, guest::holder_destroy, {pattern});

    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, 1u});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Stores into the holder in a0 a new bool object made from what 0x08862BF8 says about the current value object.
void func_08833B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 converted = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {source});
    const u32 flag = call(rt, ctx, 0x08862BF8u, {converted});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {result, flag});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Like 0x08833B90, but the flag comes from 0x088DE9CC applied to what 0x0885EDF8 returns; the source object is
// destroyed last.
void func_08833CAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = frame.at(0u);
    const u32 result = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 converted = call(rt, ctx, 0x088294D0u, {object});
    const u32 subject = call(rt, ctx, 0x0885EDF8u, {converted});
    const u32 flag = call(rt, ctx, 0x088DE9CCu, {subject});
    call(rt, ctx, guest::new_bool_object, {result, flag});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {source});
}

} // namespace st_08820DF8
} // namespace gt::game

GT_DECOMP(0x08820DF8u, gt::game::st_08820DF8::func_08820DF8, gt::ReturnKind::Word);
GT_DECOMP(0x088212D0u, gt::game::st_08820DF8::func_088212D0, gt::ReturnKind::Word);
GT_DECOMP(0x08824768u, gt::game::st_08820DF8::func_08824768, gt::ReturnKind::Word);
GT_DECOMP(0x088257FCu, gt::game::st_08820DF8::func_088257FC, gt::ReturnKind::Word);
GT_DECOMP(0x08829440u, gt::game::st_08820DF8::func_08829440, gt::ReturnKind::Word);
GT_DECOMP(0x0882944Cu, gt::game::st_08820DF8::func_0882944C, gt::ReturnKind::Word);
GT_DECOMP(0x08829B34u, gt::game::st_08820DF8::func_08829B34, gt::ReturnKind::Word);
GT_DECOMP(0x08829C4Cu, gt::game::st_08820DF8::func_08829C4C, gt::ReturnKind::Word);
GT_DECOMP(0x0882D3D8u, gt::game::st_08820DF8::func_0882D3D8, gt::ReturnKind::Word);
GT_DECOMP(0x0882E624u, gt::game::st_08820DF8::func_0882E624, gt::ReturnKind::Word);
GT_DECOMP(0x08833B90u, gt::game::st_08820DF8::func_08833B90, gt::ReturnKind::Word);
GT_DECOMP(0x08833CACu, gt::game::st_08820DF8::func_08833CAC, gt::ReturnKind::Word);
