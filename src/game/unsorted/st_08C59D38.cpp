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

// Calls virtual +0x1C of the object (a0) on a copy of the record at a1; a2, the signed byte a3 and t0.. are passed on.
void func_08C59D38(Runtime &rt, AllegrexContext &ctx) {
    call_on_record_210(rt, ctx, 0x1Cu, argument(ctx, 5), argument(ctx, 6));
}

// Calls virtual +0x20 of the object (a0) on a copy of the record at a1; a2, the signed byte a3 and t0.. are passed on.
void func_08C59D8C(Runtime &rt, AllegrexContext &ctx) {
    call_on_record_210(rt, ctx, 0x20u, argument(ctx, 5), argument(ctx, 6));
}

// Calls virtual +0x24 of the object (a0) on a copy of the record at a1; a2, the signed byte a3 and t0 are passed on.
void func_08C59DE0(Runtime &rt, AllegrexContext &ctx) {
    call_on_record_210(rt, ctx, 0x24u, argument(ctx, 5), argument(ctx, 6));
}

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

// Parses from the stream range [*a1, *a2) with the facet of the locale in a3 (flags at t0); returns the new position pair
// and sets flag 2 when "left is at its end" equals "right is at its end".
void func_08C61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 left_range = argument(ctx, 1);
    const u32 right_range = argument(ctx, 2);
    const u32 format = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra_argument = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu}, {30u, 0x60u}, {31u, 0x64u}});
    const u32 left_stream = word(rt, left_range);
    const u32 right_stream = word(rt, right_range);
    const u32 left_position = word(rt, left_range + 4u);
    const u32 right_position = word(rt, right_range + 4u);
    const u32 id = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 facets = word(rt, format + 0x6Cu);
    const u32 count = word(rt, facets + 8u);
    const u32 entries = word(rt, facets + 4u);
    const u32 entry = id < count ? word(rt, entries + id * 4u) : 0u;

    // The values the "facet missing" path goes on with, should 0x08B5A9FC return.
    u32 stream = format;
    u32 current = self;
    u32 left_char = extra_argument;
    u32 right_char = right_position;
    if (entry == 0u) {
        give_pair(ctx, 0u, entries);
        call(rt, ctx, 0x08B5A9FCu, {id});
        right_char = peek_210(rt, ctx, right_stream, given_high(ctx));
    } else {
        const u32 facet = word(rt, entry + 8u);
        const u32 method = word(rt, facet + 0x10u);
        put(rt, frame.at(0x14u), left_position);
        put(rt, frame.at(0x10u), left_stream);
        put(rt, frame.at(0xCu), right_position);
        put(rt, frame.at(8u), right_stream);
        const GuestResult parsed = call_full(rt, ctx, 0x08C5FBACu,
                                             {self, frame.at(0x10u), frame.at(8u), format, flags, extra_argument, method});
        stream = parsed.v0;
        current = parsed.v1;
        left_char = 0xFFFFFFFFu;
        if (stream != 0u) {
            left_char = current;
            if (current == 0xFFFFFFFFu) {
                left_char = peek_210(rt, ctx, stream, word(rt, stream + 8u));
                current = left_char;
                if (left_char == 0xFFFFFFFFu) stream = 0u;
            }
        }
        if (right_stream == 0u) {
            right_char = 0xFFFFFFFFu;
        } else if (right_position == 0xFFFFFFFFu) {
            right_char = peek_210(rt, ctx, right_stream, word(rt, right_stream + 8u));
        }
    }

    if ((left_char == 0xFFFFFFFFu) == (right_char == 0xFFFFFFFFu)) put(rt, flags, word(rt, flags) | 2u);
    give_pair(ctx, stream, current);
}

// Converts the ranges at a1 and a2 (0x08C637BC if the byte a3 is set, else 0x08C61C54) into a temporary shared string,
// passes its text on to 0x08B61A80 with t2 and t1, releases it and returns the converter's pair.
void func_08C64BB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_range = argument(ctx, 1);
    const u32 second_range = argument(ctx, 2);
    const u32 wide = argument(ctx, 3) & 0xFFu;
    const u32 format = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 last_value = argument(ctx, 6);
    GuestFrame frame(ctx, 0x60u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u}, {31u, 0x58u}});
    const u32 first_position = word(rt, first_range + 4u);
    const u32 first_stream = word(rt, first_range);
    const u32 second_stream = word(rt, second_range);
    const u32 second_position = word(rt, second_range + 4u);
    put(rt, frame.at(0x1Cu), first_stream);
    put(rt, frame.at(0x20u), first_position);
    put(rt, frame.at(0x18u), second_position);
    put(rt, frame.at(0x14u), second_stream);
    put(rt, frame.at(8u), 0x08D77498u + 0xCu);
    const u32 converter = wide != 0u ? 0x08C637BCu : 0x08C61C54u;
    const GuestResult converted = call_full(rt, ctx, converter,
                                            {self, frame.at(0x1Cu), frame.at(0x14u), format, flags, frame.at(8u)});
    put(rt, frame.at(0x1Cu), converted.v0);
    put(rt, frame.at(0x20u), converted.v1);
    const u32 text = word(rt, frame.at(8u));
    put(rt, frame.at(4u), call(rt, ctx, 0x08B5C230u));
    call(rt, ctx, 0x08B61A80u, {text, last_value, flags, frame.at(4u)});
    const u32 data = word(rt, frame.at(8u));
    const u32 stream = word(rt, frame.at(0x1Cu));
    const u32 position = word(rt, frame.at(0x20u));
    put(rt, frame.at(0xCu), stream);
    put(rt, frame.at(0x10u), position);
    release_string_210(rt, ctx, data, frame.at(0u));
    give_pair(ctx, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)));
}

// Converts the ranges at a1 and a2 with 0x08C684A4 into a temporary shared string, passes its text on to 0x08B61BD8 with
// t1 and t0, releases it and returns the converter's pair.
void func_08C69534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_range = argument(ctx, 1);
    const u32 second_range = argument(ctx, 2);
    const u32 format = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 last_value = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu}, {31u, 0x60u}});
    const u32 second_stream = word(rt, second_range);
    const u32 first_position = word(rt, first_range + 4u);
    const u32 first_stream = word(rt, first_range);
    const u32 second_position = word(rt, second_range + 4u);
    put(rt, frame.at(0x20u), first_position);
    put(rt, frame.at(0x18u), second_position);
    put(rt, frame.at(0x1Cu), first_stream);
    put(rt, frame.at(0x14u), second_stream);
    put(rt, frame.at(8u), 0x08D77498u + 0xCu);
    call(rt, ctx, 0x08C75840u, {frame.at(8u), 0x20u, 0x08D77498u + 0xCu});
    const GuestResult converted = call_full(rt, ctx, 0x08C684A4u,
                                            {self, frame.at(0x1Cu), frame.at(0x14u), format, flags, frame.at(8u)});
    put(rt, frame.at(0x1Cu), converted.v0);
    put(rt, frame.at(0x20u), converted.v1);
    const u32 text = word(rt, frame.at(8u));
    put(rt, frame.at(4u), call(rt, ctx, 0x08B5C230u));
    call(rt, ctx, 0x08B61BD8u, {text, last_value, flags, frame.at(4u)});
    const u32 data = word(rt, frame.at(8u));
    const u32 stream = word(rt, frame.at(0x1Cu));
    const u32 position = word(rt, frame.at(0x20u));
    put(rt, frame.at(0xCu), stream);
    put(rt, frame.at(0x10u), position);
    release_string_210(rt, ctx, data, frame.at(0u));
    give_pair(ctx, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)));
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

GT_DECOMP(0x08C59D38u, gt::game::st_08C59D38::func_08C59D38, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59D8Cu, gt::game::st_08C59D38::func_08C59D8C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59DE0u, gt::game::st_08C59D38::func_08C59DE0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59E34u, gt::game::st_08C59D38::func_08C59E34, gt::ReturnKind::Word);
GT_DECOMP(0x08C5A2B4u, gt::game::st_08C59D38::func_08C5A2B4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C5F858u, gt::game::st_08C59D38::func_08C5F858, gt::ReturnKind::Word);
GT_DECOMP(0x08C61010u, gt::game::st_08C59D38::func_08C61010, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C64BB4u, gt::game::st_08C59D38::func_08C64BB4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C69534u, gt::game::st_08C59D38::func_08C69534, gt::ReturnKind::Word);
GT_DECOMP(0x08C6EE0Cu, gt::game::st_08C59D38::func_08C6EE0C, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F250u, gt::game::st_08C59D38::func_08C6F250, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F354u, gt::game::st_08C59D38::func_08C6F354, gt::ReturnKind::Word);
