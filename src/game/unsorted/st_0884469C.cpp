// Structured rewrites of functions from 0884469C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884469C {

using namespace gt::game::structured;

namespace {

// Drops the frame's reference to a reference-counted string (text - 0xC is its header); the shared empty string is left alone.
static void release_string_708(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_string = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_string);
    if (header == empty_string) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Calls 0x0884464C with the arguments (1, 0xFFFF).
void func_0884469C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0884464Cu, {1u, 0xFFFFu});
}

// Calls 0x08844EF0 on the object held in the global at 0x08CE2C70.
void func_08845090(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08844EF0u, {word(rt, 0x08CE2C70u)});
}

// Calls 0x088457A0 with the arguments (1, 0xFFFF).
void func_088457F0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088457A0u, {1u, 0xFFFFu});
}

// Calls 0x08845F08 on the object held in the global at 0x08CE2C8C.
void func_08846070(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08845F08u, {word(rt, 0x08CE2C8Cu)});
}

// Calls 0x08846E6C with the arguments (1, 0xFFFF).
void func_08846EBC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08846E6Cu, {1u, 0xFFFFu});
}

// Calls 0x08847C90 on the object held in the global at 0x08CE2CA8.
void func_0884838C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08847C90u, {word(rt, 0x08CE2CA8u)});
}

// Script property (target, -, count, value holder) of the object named by the value 0x08847008 fills. With count > 0 the
// held value is assigned to it, as a string if it is of the kind 0x08A6BF34 names, else as a 64-bit number; otherwise the
// property is read into a new long object stored in target.
void func_08849B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count > 0) {
        const u32 source = frame.at(0xCu);
        call(rt, ctx, 0x08847008u, {source});
        const u32 name = word(rt, source);
        if (name == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CBBCu});
        const u32 object = call(rt, ctx, 0x08846E50u, {name});
        call(rt, ctx, guest::holder_destroy, {source});

        u32 value = word(rt, holder);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
        const u32 kind = call(rt, ctx, 0x08A6BF34u);
        const bool is_text = call(rt, ctx, guest::isInstanceOf, {value, kind}) != 0u;
        value = word(rt, holder);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
        if (is_text) {
            const u32 string = frame.at(0x10u);
            call_virtual(rt, ctx, value, 0xCu, {string, value});
            call(rt, ctx, 0x088D5FA4u, {object, word(rt, string)});
            release_string_708(rt, ctx, word(rt, string), frame.at(0u));
        } else {
            const u32 low = call_virtual(rt, ctx, value, 0x50u, {value});
            const u32 high = given_high(ctx);
            call(rt, ctx, 0x088D5ED0u, {object, 0u, low, high, 0u});
        }
        return;
    }
    const u32 source = frame.at(8u);
    call(rt, ctx, 0x08847008u, {source});
    const u32 name = word(rt, source);
    if (name == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CBBCu});
    const u32 object = call(rt, ctx, 0x08846E50u, {name});
    call(rt, ctx, guest::holder_destroy, {source});
    const u64 number = call_wide(rt, ctx, 0x088D5E80u, {object});
    const u32 result = frame.at(4u);
    call(rt, ctx, guest::new_long_object, {result, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32)});
    if (target != result) call(rt, ctx, guest::holder_reset, {target, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Calls 0x0884C6D4 with the arguments (1, 0xFFFF).
void func_0884C724(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0884C6D4u, {1u, 0xFFFFu});
}

// Calls 0x0884CDB8 on the object held in the global at 0x08CE2CC4.
void func_0884CF6C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0884CDB8u, {word(rt, 0x08CE2CC4u)});
}

// Script access (destination, key, count, values) to the settings record 0x0884C868 finds by key. Without values it reads
// the record's 64-bit number into destination; else values[0] (text or number) sets that number and values[1], if given,
// the halfword at +0x20.
void func_0884CF78(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 values = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x0884C868u, {holder, key});
        const u32 record = word(rt, holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D094u});
        const u32 low = word(rt, record + 0x18u);
        const u32 high = word(rt, record + 0x1Cu);
        const u32 result = frame.at(8u);
        call(rt, ctx, guest::new_long_object, {result, 0u, low, high});
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    u32 value = word(rt, values);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D08Cu});
    const u32 kind = call(rt, ctx, 0x08A6BF34u);
    if (call(rt, ctx, guest::isInstanceOf, {value, kind}) != 0u) {
        value = word(rt, values);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D08Cu});
        const u32 string = frame.at(0x18u);
        call_virtual(rt, ctx, value, 0xCu, {string, value});
        const u32 holder = frame.at(0x14u);
        call(rt, ctx, 0x0884C868u, {holder, key});
        const u32 record = word(rt, holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D094u});
        const u64 number = call_wide(rt, ctx, 0x08930170u, {word(rt, string)});
        put(rt, record + 0x18u, static_cast<u32>(number));
        put(rt, record + 0x1Cu, static_cast<u32>(number >> 32));
        call(rt, ctx, guest::holder_destroy, {holder});
        release_string_708(rt, ctx, word(rt, string), frame.at(0u));
    } else {
        const u32 holder = frame.at(0x10u);
        call(rt, ctx, 0x0884C868u, {holder, key});
        const u32 record = word(rt, holder);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D094u});
        value = word(rt, values);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D08Cu});
        const u32 low = call_virtual(rt, ctx, value, 0x50u, {value});
        const u32 high = given_high(ctx);
        put(rt, record + 0x18u, low);
        put(rt, record + 0x1Cu, high);
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    if (count < 2) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x0884C868u, {holder, key});
    const u32 record = word(rt, holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D094u});
    value = word(rt, values + 4u);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D08Cu});
    const u32 flags = call_virtual(rt, ctx, value, 0x3Cu, {value});
    put16(rt, record + 0x20u, flags);
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Script access (result, key, count, value holder) to the 64-bit number at +0x18 of the record 0x0884C868 finds by key:
// with count > 0 the held value's text is parsed into it, otherwise it is formatted to a string object put in result.
void func_0884D1E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0xC0u);
    if (count > 0) {
        const u32 value = word(rt, holder);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D08Cu});
        const u32 string = frame.at(0x14u);
        call_virtual(rt, ctx, value, 0xCu, {string, value});
        const u64 number = call_wide(rt, ctx, 0x08930170u, {word(rt, string)});
        const u32 found = frame.at(0x10u);
        call(rt, ctx, 0x0884C868u, {found, key});
        const u32 record = word(rt, found);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D094u});
        put(rt, record + 0x18u, static_cast<u32>(number));
        put(rt, record + 0x1Cu, static_cast<u32>(number >> 32));
        call(rt, ctx, guest::holder_destroy, {found});
        release_string_708(rt, ctx, word(rt, string), frame.at(1u));
        return;
    }
    const u32 found = frame.at(0xCu);
    call(rt, ctx, 0x0884C868u, {found, key});
    const u32 record = word(rt, found);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D094u});
    const u32 high = word(rt, record + 0x1Cu);
    const u32 low = word(rt, record + 0x18u);
    const u32 buffer = frame.at(0x14u);
    call(rt, ctx, 0x0892FFE0u, {low, high, buffer, 0x80u});
    call(rt, ctx, guest::holder_destroy, {found});
    const u32 string = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {string, buffer, frame.at(2u)});
    const u32 object = frame.at(8u);
    call(rt, ctx, 0x08A6D2D4u, {object, string});
    if (result != object) call(rt, ctx, guest::holder_reset, {result, word(rt, object)});
    call(rt, ctx, guest::holder_destroy, {object});
    release_string_708(rt, ctx, word(rt, string), frame.at(0u));
}

// Calls 0x0884D3EC with the arguments (1, 0xFFFF).
void func_0884D43C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0884D3ECu, {1u, 0xFFFFu});
}

} // namespace st_0884469C
} // namespace gt::game

GT_DECOMP(0x0884469Cu, gt::game::st_0884469C::func_0884469C, gt::ReturnKind::Word);
GT_DECOMP(0x08845090u, gt::game::st_0884469C::func_08845090, gt::ReturnKind::Word);
GT_DECOMP(0x088457F0u, gt::game::st_0884469C::func_088457F0, gt::ReturnKind::Word);
GT_DECOMP(0x08846070u, gt::game::st_0884469C::func_08846070, gt::ReturnKind::Word);
GT_DECOMP(0x08846EBCu, gt::game::st_0884469C::func_08846EBC, gt::ReturnKind::Word);
GT_DECOMP(0x0884838Cu, gt::game::st_0884469C::func_0884838C, gt::ReturnKind::Word);
GT_DECOMP(0x08849B8Cu, gt::game::st_0884469C::func_08849B8C, gt::ReturnKind::Word);
GT_DECOMP(0x0884C724u, gt::game::st_0884469C::func_0884C724, gt::ReturnKind::Word);
GT_DECOMP(0x0884CF6Cu, gt::game::st_0884469C::func_0884CF6C, gt::ReturnKind::Word);
GT_DECOMP(0x0884CF78u, gt::game::st_0884469C::func_0884CF78, gt::ReturnKind::Word);
GT_DECOMP(0x0884D1E0u, gt::game::st_0884469C::func_0884D1E0, gt::ReturnKind::Word);
GT_DECOMP(0x0884D43Cu, gt::game::st_0884469C::func_0884D43C, gt::ReturnKind::Word);
