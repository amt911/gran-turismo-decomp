// Structured rewrites of functions from 08A1FA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1FA54 {

using namespace gt::game::structured;

namespace {

// Drops the script string whose characters start at `text` (header at text - 0xC); the shared empty string is left alone.
static void release_text_r344(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 block = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, allocator});
}

} // namespace

// Script native (result, argc, argv): stores into `result` the text of argv[0], taken as a 64-bit value (virtual +0x40) when
// 0x08A76F20 accepts its type, else as a sign-extended 32-bit one (virtual +0x3C).
void func_08A1FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 argv = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (argc <= 0) return;
    const u32 first = word(rt, argv);
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
    const u32 type = call(rt, ctx, 0x08A82A5Cu);
    const u32 is_long = call(rt, ctx, 0x08A76F20u, {first, type});
    const u32 object = word(rt, argv);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
    u32 low = 0u, high = 0u;
    if (is_long != 0u) {
        low = call_virtual(rt, ctx, object, 0x40u, {object});
        high = given_high(ctx);
    } else {
        low = call_virtual(rt, ctx, object, 0x3Cu, {object});
        high = static_cast<u32>(signed_of(low) >> 31);
    }
    call(rt, ctx, 0x08ABE778u, {low, high, frame.at(0xCu), 0x80u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), frame.at(0xCu), frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    if (result != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    release_text_r344(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// Script native (result, argc, argv): stores into `result` the float of argv[0] (virtual +0x54), passed through 0x08B48F54
// and rounded to an integer value.
void func_08A25C7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, list);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAAFBCu});
    const float value = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    const float scaled = call_float(rt, ctx, 0x08B48F54u, {0x08D6950Cu}, {value});
    const u32 whole = static_cast<u32>(gt::trunc_word(scaled + 0.5f));
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), whole});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Script native (result, argc, argv): formats the float of argv[0] (virtual +0x54), converted by the unit object 0x08D6950C
// when set, in tenths with that unit's suffix, and stores the string into `result`.
void func_08A265F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 handle_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0xC0u);
    if (count <= 0) return;
    const u32 object = word(rt, handle_slot);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAAFBCu});
    float value = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    constexpr u32 kUnit = 0x08D6950Cu;
    const u32 unit = word(rt, kUnit);
    give(ctx, unit);
    if (unit != 0u) value = call_float(rt, ctx, 0x08B48EACu, {kUnit}, {value * float_of(0x3E8E38E4u)});
    const u32 suffix = call(rt, ctx, 0x08B48BFCu, {kUnit});
    const u32 tenths = static_cast<u32>(gt::trunc_word(value * 10.0f + 0.5f));
    const u32 converted = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u32 text = frame.at(0xCu);
    call(rt, ctx, 0x08B37640u, {text, 0x08CAB284u, tenths, suffix});
    call(rt, ctx, 0x08B85EB8u, {converted, text, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, converted});
    if (destination != holder) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, holder)});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    release_text_r344(rt, ctx, word(rt, converted), frame.at(0u));
}

// Tail call to 0x08A3A4CC with the member at +0x1C of `self` and a float of 0, after checking the member is not null.
void func_08A35088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 member = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        member = word(rt, self + 0x1Cu);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    call(rt, ctx, 0x08A3A4CCu, {member}, {0.0f});
}

// (-, name, count, holder): looks `name` up into a temporary; with a positive count passes the value found and the text of the
// object in *holder (virtual +0xC) to 0x08A35160, else passes the value found with the string 0x08CAD024.
void func_08A3676C(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08A354ECu, {frame.at(0xCu), name});
    if (count > 0) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEB8u});
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0x10u), object});
        call(rt, ctx, 0x08A354ECu, {frame.at(8u), name});
        const u32 found = word(rt, frame.at(8u));
        u32 text = word(rt, frame.at(0x10u));
        if (found == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CACF04u});
            text = word(rt, frame.at(0x10u));
        }
        call(rt, ctx, 0x08A35160u, {found, text});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        release_text_r344(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0u));
    } else {
        call(rt, ctx, 0x08A354ECu, {frame.at(4u), name});
        const u32 found = word(rt, frame.at(4u));
        if (found == 0u) call(rt, ctx, guest::null_object_check, {0x08CACF04u});
        call(rt, ctx, 0x08A35160u, {found, 0x08CAD024u});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
}

// (flag): a non-zero low byte clears the global 0x08CF6750; zero creates the 0x9DC-byte object held there if missing. Returns the global.
void func_08A37DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = argument(ctx, 0) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    if (flag != 0u) {
        put(rt, 0x08CF6750u, 0u);
    } else if (word(rt, 0x08CF6750u) == 0u) {
        const u32 object = call(rt, ctx, 0x08A5BC20u, {0x9DCu, 4u});
        call(rt, ctx, 0x08A37D94u, {object});
        put(rt, 0x08CF6750u, object);
    }
    give(ctx, word(rt, 0x08CF6750u));
}

} // namespace st_08A1FA54
} // namespace gt::game

GT_DECOMP(0x08A1FA54u, gt::game::st_08A1FA54::func_08A1FA54, gt::ReturnKind::Void);
GT_DECOMP(0x08A25C7Cu, gt::game::st_08A1FA54::func_08A25C7C, gt::ReturnKind::Word);
GT_DECOMP(0x08A265F8u, gt::game::st_08A1FA54::func_08A265F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A35088u, gt::game::st_08A1FA54::func_08A35088, gt::ReturnKind::Word);
GT_DECOMP(0x08A3676Cu, gt::game::st_08A1FA54::func_08A3676C, gt::ReturnKind::Word);
GT_DECOMP(0x08A37DD0u, gt::game::st_08A1FA54::func_08A37DD0, gt::ReturnKind::Word);
