// Structured rewrites of functions from 08C59D38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C59D38 {

using namespace gt::game::structured;

namespace {

// Calls the method at `slot` of the object's vtable with a copy of the record (word + tag byte). v0 is the method's result;
// v1 is the stack word whose low byte is the low byte of the method's v1.
static void call_on_record_210(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 option, u32 extra) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + slot);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4), option, extra});
    put8(rt, frame.at(4u), result.v1);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

// The current character of a stream buffer read at `position`: that byte while it is before the end, else virtual +0x24.
static u32 peek_210(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 position) {
    if (position < word(rt, stream + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, stream, 0x24u, {stream});
}

// Drops one reference to the shared string whose text is at `data` (the shared empty one at 0x08D77498 is left alone).
static void release_string_210(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D77498u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08C74884u, {header, scratch});
}

// sprintf(a0 = buffer, a2 = format, t3, a3 as left, t0, t1) with locale category 4 switched to "C" for the call.
static void format_in_c_locale_210(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 format = argument(ctx, 2);
    const u32 first_value = argument(ctx, 7);
    const u32 third_value = argument(ctx, 4);
    const u32 fourth_value = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    u32 saved_locale = 0u;
    const u32 locale = call(rt, ctx, 0x08B79794u, {4u, 0u});
    if (call(rt, ctx, guest::strcmp, {locale, 0x08CB5818u}) != 0u) {
        const u32 length = call(rt, ctx, guest::strlen, {locale});
        saved_locale = call(rt, ctx, 0x08B6461Cu, {length + 1u});
        call(rt, ctx, 0x08B7BB6Cu, {saved_locale, locale});
        call(rt, ctx, 0x08B79794u, {4u, 0x08CB5818u});
    }
    const u32 written = call(rt, ctx, guest::sprintf,
                             {buffer, format, first_value, argument(ctx, 3), third_value, fourth_value});
    if (saved_locale != 0u) {
        call(rt, ctx, 0x08B79794u, {4u, saved_locale});
        call(rt, ctx, 0x08B61FC0u, {saved_locale});
    }
    give(ctx, written);
}

} // namespace

// Calls 0x08C5942C(t1, signed byte a3, a1, a2, t2, *t3 + t2), then stores its result minus t1 at *t3 and returns it.
void func_08C59E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 5);
    const u32 step = argument(ctx, 6);
    const u32 slot = argument(ctx, 7);
    const u32 value = word(rt, slot);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x10u);
    const u32 end = call(rt, ctx, 0x08C5942Cu,
                         {base, mode, argument(ctx, 1), argument(ctx, 2), step, value + step});
    const u32 length = end - base;
    put(rt, slot, length);
    give(ctx, length);
}

// Calls virtual +8 of the object (a0) on a copy of the record at a1; a3, t1 and t2 are passed as signed bytes.
void func_08C5A2B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 option = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 5))));
    const u32 extra = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 6))));
    call_on_record_210(rt, ctx, 8u, option, extra);
}

// Calls 0x08C5F3E4(a3, signed byte a1, t0, t1, a2, *t2, 1) and then stores a2 at t2.
void func_08C5F858(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 2);
    const u32 slot = argument(ctx, 6);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C5F3E4u,
         {argument(ctx, 3), mode, argument(ctx, 4), argument(ctx, 5), value, word(rt, slot), 1u});
    put(rt, slot, value);
}

// Locale-aware comparison (-1, 0, 1) of the ranges [a1, a2) and [a3, t0) with the collator in a0: both are copied into
// strings and compared one NUL-terminated piece at a time.
void func_08C6EE0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 collator = argument(ctx, 0);
    const u32 second_begin = argument(ctx, 3);
    const u32 second_end = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    call(rt, ctx, 0x08C74968u, {frame.at(4u), argument(ctx, 1), argument(ctx, 2), frame.at(3u)});
    call(rt, ctx, 0x08C74968u, {frame.at(8u), second_begin, second_end, frame.at(2u)});
    u32 left = word(rt, frame.at(4u));
    u32 right = word(rt, frame.at(8u));
    const u32 left_end = left + word(rt, left - 0xCu);
    const u32 right_end = right + word(rt, right - 0xCu);
    u32 order;
    while (true) {
        order = call(rt, ctx, 0x08B60864u, {collator, left, right});
        if (order != 0u) break;
        left += call(rt, ctx, guest::strlen, {left});
        const u32 right_stop = right + call(rt, ctx, guest::strlen, {right});
        if (left == left_end) {
            if (right_stop != right_end) order = 0xFFFFFFFFu;
            break;
        }
        if (right_stop == right_end) {
            order = 1u;
            break;
        }
        left += 1u;
        right = right_stop + 1u;
    }
    release_string_210(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    release_string_210(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    give(ctx, order);
}

// sprintf into a0 with the format in a2 and the values in t3, a3, t0, t1, done under the "C" locale.
void func_08C6F250(Runtime &rt, AllegrexContext &ctx) {
    format_in_c_locale_210(rt, ctx);
}

// A second copy of 0x08C6F250: sprintf into a0 with the format in a2, done under the "C" locale.
void func_08C6F354(Runtime &rt, AllegrexContext &ctx) {
    format_in_c_locale_210(rt, ctx);
}

} // namespace st_08C59D38
} // namespace gt::game

GT_DECOMP(0x08C59E34u, gt::game::st_08C59D38::func_08C59E34, gt::ReturnKind::Word);
GT_DECOMP(0x08C5A2B4u, gt::game::st_08C59D38::func_08C5A2B4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C5F858u, gt::game::st_08C59D38::func_08C5F858, gt::ReturnKind::Word);
GT_DECOMP(0x08C6EE0Cu, gt::game::st_08C59D38::func_08C6EE0C, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F250u, gt::game::st_08C59D38::func_08C6F250, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F354u, gt::game::st_08C59D38::func_08C6F354, gt::ReturnKind::Word);
