// Functions of the C++ library's locale facets that reach imports which block (the allocator's and the locale's locks), so the
// synthetic gate compares them only with the harness answering those imports (docs/superpowers/specs/2026-12-21-synth-blocking-
// imports-design.md). Hand-written from `tools.disasm`; 0x08C6304C and 0x08C661C4 start from the earlier drafts of main-session
// batches 1031 and 3591. No names: none of the five has evidence.
//
//  - 0x08C6304C (a0 = money facet object, a1 = holder of the locale's facet table) and 0x08C661C4 (the number facet's twin):
//    fill the object from the facet at the key's slot (copies of its counted strings, its chars, its conversion tables).
//  - 0x08C6500C (a1 = output iterator {streambuf, failed byte}, a2 = ios_base, a3 = fill, t0 = digit string; v0:v1 = the
//    iterator): the money put's formatting of a digit string.
//  - 0x08C65F04 (a0, a1 = output iterator, a2 = international flag, a3 = ios_base, t0 = fill, t2:t3 = the value): prints the
//    value, widens it and hands it to 0x08C6500C or 0x08C65724.
//  - 0x08C773A4 (a0 = file buffer, a1 = characters, a2 = count): converts them through the codecvt facet and writes them; v0 =
//    whether everything was written.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// A counted string is a character pointer with its length at -0xC, its capacity at -8 and its reference count at -4.
constexpr u32 kEmptyRecord = 0x08D77498u;  // the shared empty string's header; its characters are at +0xC
constexpr u32 kEmptyChars = 0x08D774A4u;
constexpr u32 kZeroByte = 0x08CDBE28u;

constexpr u32 kRelease = 0x08B60804u;      // counted release: answers the old count
constexpr u32 kDeallocate = 0x08C74884u;
constexpr u32 kFacetId = 0x08B5C2B0u;
constexpr u32 kUseCtype = 0x08B64C80u;
constexpr u32 kMemcpy = 0x08B79A88u;
constexpr u32 kMemcmp = 0x08B36170u;
constexpr u32 kReserve = 0x08C75840u;
constexpr u32 kAppendBytes = 0x08C74DD8u;
constexpr u32 kAppendRange = 0x08C75AF8u;
constexpr u32 kAppendRepeat = 0x08C7598Cu;
constexpr u32 kAppendString = 0x08C75D90u;

// Drops the string whose characters are `data`; `scratch` is the dead local the original hands the deallocator.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 record = data - 0xCu;
    if (record == kEmptyRecord) return;
    if (static_cast<s32>(call_full(rt, ctx, kRelease, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    (void)call_full(rt, ctx, kDeallocate, {record, scratch});
}

// std::string::push_back on the string at `slot`: unshare or grow when needed, then the byte and the terminator.
void push_back(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    u32 data = word(rt, slot);
    const u32 grown = word(rt, data - 0xCu) + 1u;
    if (word(rt, data - 8u) < grown || static_cast<s32>(word(rt, data - 4u)) > 0) {
        (void)call_full(rt, ctx, kReserve, {slot, grown});
        data = word(rt, slot);
    }
    put8(rt, data + word(rt, data - 0xCu), value);
    data = word(rt, slot);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    put8(rt, data + grown, byte_u(rt, kZeroByte));
}

// The conversion through the ctype object's table cache (state byte at +0x1C, table at +0x1D): 1 = the identity, copied;
// 0 = not built yet (the 256 identity bytes go through the virtual first, and a difference marks it 2); else converted.
void widen(Runtime &rt, AllegrexContext &ctx, u32 cache, u32 first, u32 length, u32 out, u32 identity, u32 identity_end) {
    const s32 state = byte_s(rt, cache + 0x1Cu);
    if (state == 1) {
        (void)call_full(rt, ctx, kMemcpy, {out, first, length});
        return;
    }
    if (state == 0) {
        for (u32 value = 0u; value != 0x100u; ++value) put8(rt, identity + value, value);
        const u32 table = cache + 0x1Du;
        (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, identity, identity_end, table});
        put8(rt, cache + 0x1Cu, 1u);
        if (call_full(rt, ctx, kMemcmp, {identity, table, 0x100u}).v0 != 0u) put8(rt, cache + 0x1Cu, 2u);
    }
    (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, first, first + length, out});
}

// ---- 0x08C6500C -----------------------------------------------------------------------------------------------------
void func_08C6500C(Runtime &rt, AllegrexContext &ctx) {
    GuestVarFrame frame(ctx, 0xA0u);  // the blocks taken below move sp
    const auto fp = [&](u32 offset) { return frame.at(offset); };
    const u32 iterator = ctx.gpr[5];
    const u32 ios = ctx.gpr[6];
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[7])));
    const u32 digits_string = ctx.gpr[8];
    const u32 locale = ios + 0x6Cu;

    const u32 iterator_buffer = word(rt, iterator);
    const u32 iterator_failed = byte_u(rt, iterator + 4u);
    put(rt, fp(0x4Cu), ios);
    put(rt, fp(0x20u), iterator_buffer);
    put(rt, fp(0x50u), fill);
    put8(rt, fp(0x24u), iterator_failed);
    const u32 ctype = call_full(rt, ctx, kUseCtype, {locale}).v0;
    put(rt, fp(0x48u), ctype);
    const u32 index = call_full(rt, ctx, kFacetId, {0x08D77490u}).v0;
    const u32 cache_slot = word(rt, word(rt, word(rt, fp(0x4Cu)) + 0x6Cu) + 0xCu) + index * 4u;
    u32 entry = word(rt, cache_slot);
    if (entry == 0u) {  // build the money facet's cache and install it
        const u32 made = call_full(rt, ctx, 0x08B62344u, {0x44u}).v0;
        put(rt, made, 0x08CDBAC8u);
        put(rt, made + 4u, 0u);
        put(rt, made + 8u, 0u);
        put(rt, made + 0xCu, 0u);
        put8(rt, made + 0x10u, 0u);
        put8(rt, made + 0x11u, 0u);
        put8(rt, made + 0x12u, 0u);
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, made + offset, 0u);
        put8(rt, made + 0x43u, 0u);
        (void)call_full(rt, ctx, 0x08C6304Cu, {made, locale});
        (void)call_full(rt, ctx, 0x08B5C2F8u, {word(rt, locale), made, index});
        entry = word(rt, cache_slot);
    }

    u32 digits = word(rt, digits_string);
    put(rt, fp(0x44u), entry + 0x38u);
    const bool negative = byte_s(rt, digits) == byte_s(rt, entry + 0x38u);
    const u32 pattern = word(rt, entry + (negative ? 0x34u : 0x30u));
    for (u32 i = 0u; i != 4u; ++i) put8(rt, fp(2u + i), pattern >> (8u * i));
    const u32 original_record = digits - 0xCu;
    u32 sign = 0u;
    u32 sign_length = 0u;
    if (negative) {
        sign = word(rt, entry + 0x24u);
        put(rt, fp(0x40u), sign);
        digits += word(rt, original_record) != 0u ? 1u : 0u;
        sign_length = word(rt, entry + 0x28u);
    } else {
        sign = word(rt, entry + 0x1Cu);
        sign_length = word(rt, entry + 0x20u);
        put(rt, fp(0x40u), sign);
    }
    put(rt, fp(0x3Cu), sign_length);

    const u32 end = digits + word(rt, original_record);  // one past the digits after a '-': the original's arithmetic
    u32 count = 0u;
    u32 table = 0u;
    if (digits < end) {
        table = word(rt, word(rt, fp(0x48u)) + 0x18u);
        if ((byte_s(rt, table + byte_u(rt, digits)) & 4) != 0) {
            u32 cursor = digits + 1u;
            while (cursor != end && (byte_s(rt, table + byte_u(rt, cursor)) & 4) != 0) ++cursor;
            count = cursor - digits;
        }
    }

    const auto finish = [&](u32 failed) {
        put8(rt, fp(0x14u), failed);
        put(rt, word(rt, fp(0x4Cu)) + 8u, 0u);  // width(0)
        ctx.gpr[2] = word(rt, fp(0x20u));
        ctx.gpr[3] = word(rt, fp(0x14u));
    };
    if (count == 0u) {
        finish(byte_u(rt, fp(0x24u)));
        return;
    }

    const u32 number = fp(8u);
    const u32 output = fp(0xCu);
    put(rt, number, kEmptyChars);
    (void)call_full(rt, ctx, kReserve, {number, count * 2u});
    const s32 fraction = static_cast<s32>(word(rt, entry + 0x2Cu));
    s32 whole = static_cast<s32>(count - static_cast<u32>(fraction));
    if (whole > 0) {
        const u32 grouping_length = word(rt, entry + 0xCu);
        if (fraction < 0) whole = static_cast<s32>(count);
        if (grouping_length != 0u) {
            ctx.gpr[29] -= ((count * 2u + 0x1Eu) >> 4u) << 4u;  // the grouped digits, built on the stack (`ins`)
            const u32 grouped = ctx.gpr[29];
            const u32 grouped_end =
                call_full(rt, ctx, 0x08C5942Cu,
                          {grouped, static_cast<u32>(byte_s(rt, entry + 0x12u)), word(rt, entry + 8u), grouping_length,
                           digits, digits + static_cast<u32>(whole)})
                    .v0;
            (void)call_full(rt, ctx, kAppendBytes, {number, grouped, grouped_end - grouped});
        } else {
            (void)call_full(rt, ctx, kAppendBytes, {number, digits, static_cast<u32>(whole)});
        }
    }
    if (static_cast<s32>(word(rt, entry + 0x2Cu)) > 0) {
        const u32 point = static_cast<u32>(byte_s(rt, entry + 0x11u));
        put(rt, fp(0x34u), point);
        push_back(rt, ctx, number, point);
        if (whole < 0) {
            const u32 zero = static_cast<u32>(byte_s(rt, word(rt, fp(0x44u)) + 1u));
            (void)call_full(rt, ctx, kAppendRepeat, {number, static_cast<u32>(-whole), zero});
            (void)call_full(rt, ctx, kAppendRange, {number, digits, count});
        } else {
            (void)call_full(rt, ctx, kAppendRange,
                            {number, digits + static_cast<u32>(whole), word(rt, entry + 0x2Cu)});
        }
    }

    const u32 flags = word(rt, word(rt, fp(0x4Cu)) + 0xCu);
    const u32 adjust = flags & 0xB0u;
    put(rt, fp(0x30u), adjust);
    const u32 symbol_length = (flags & 0x200u) != 0u ? word(rt, entry + 0x18u) : 0u;
    const u32 total = symbol_length + word(rt, fp(0x3Cu)) + word(rt, word(rt, number) - 0xCu);
    put(rt, output, kEmptyChars);
    (void)call_full(rt, ctx, kReserve, {output, total * 2u});

    const u32 width = word(rt, word(rt, fp(0x4Cu)) + 8u);
    const bool internal = word(rt, fp(0x30u)) == 0x10u && total < width;
    put(rt, fp(0x38u), internal ? 1u : 0u);
    for (u32 part = fp(2u); part != fp(6u); ++part) {
        switch (static_cast<u32>(byte_s(rt, part))) {
        case 0u:  // none
            if (word(rt, fp(0x38u)) != 0u)
                (void)call_full(rt, ctx, kAppendRepeat, {output, width - total, word(rt, fp(0x50u))});
            break;
        case 1u:  // space
            if (word(rt, fp(0x38u)) != 0u)
                (void)call_full(rt, ctx, kAppendRepeat, {output, width - total, word(rt, fp(0x50u))});
            else
                push_back(rt, ctx, output, word(rt, fp(0x50u)));
            break;
        case 2u:  // symbol
            if ((word(rt, word(rt, fp(0x4Cu)) + 0xCu) & 0x200u) != 0u)
                (void)call_full(rt, ctx, kAppendRange, {output, word(rt, entry + 0x14u), word(rt, entry + 0x18u)});
            break;
        case 3u:  // first character of the sign
            if (word(rt, fp(0x3Cu)) != 0u)
                push_back(rt, ctx, output, static_cast<u32>(byte_s(rt, word(rt, fp(0x40u)))));
            break;
        case 4u:  // value
            (void)call_full(rt, ctx, kAppendString, {output, number});
            break;
        default:
            break;
        }
    }
    const u32 signs = word(rt, fp(0x3Cu));
    if (signs >= 2u) (void)call_full(rt, ctx, kAppendRange, {output, word(rt, fp(0x40u)) + 1u, signs - 1u});

    u32 data = word(rt, output);
    u32 length = word(rt, data - 0xCu);
    if (length < width) {
        if (word(rt, fp(0x30u)) == 0x20u)
            (void)call_full(rt, ctx, kAppendRepeat, {output, width - length, word(rt, fp(0x50u))});
        else
            (void)call_full(rt, ctx, 0x08C74FACu, {output, 0u, 0u, width - length, word(rt, fp(0x50u))});
        data = word(rt, output);
        length = width;
    }

    u32 failed = byte_u(rt, fp(0x24u));
    const u32 buffer = word(rt, fp(0x20u));
    if (failed == 0u) {
        const u32 written = call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x30u), {buffer, data, length});
        data = word(rt, output);
        if (written != length) failed = 1u;
    }
    put(rt, fp(0x20u), buffer);
    put8(rt, fp(0x24u), failed);
    put8(rt, fp(0x1Cu), failed);
    put(rt, fp(0x18u), buffer);
    release_string(rt, ctx, data, fp(1u));
    release_string(rt, ctx, word(rt, number), fp(0u));
    finish(byte_u(rt, fp(0x24u)));
}

// ---- 0x08C65F04 -----------------------------------------------------------------------------------------------------
void func_08C65F04(Runtime &rt, AllegrexContext &ctx) {
    GuestVarFrame frame(ctx, 0x190u);  // the blocks taken below move sp
    const auto fp = [&](u32 offset) { return frame.at(offset); };
    const u32 result = ctx.gpr[4];
    const u32 iterator = ctx.gpr[5];
    const u32 international = ctx.gpr[6] & 0xFFu;
    const u32 ios = ctx.gpr[7];
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[8])));
    const u32 value_low = ctx.gpr[10];
    const u32 value_high = ctx.gpr[11];

    const u32 iterator_failed = byte_u(rt, iterator + 4u);
    const u32 iterator_buffer = word(rt, iterator);
    put(rt, fp(0x138u), result);
    put8(rt, fp(0x1Cu), iterator_failed);
    put(rt, fp(0x13Cu), international);
    put(rt, fp(0x18u), iterator_buffer);
    put(rt, fp(0x140u), fill);
    const u32 locale = fp(8u);
    (void)call_full(rt, ctx, 0x08B5C450u, {locale, ios + 0x6Cu});
    const u32 ctype = call_full(rt, ctx, kUseCtype, {locale}).v0;

    ctx.gpr[29] -= 0x150u;  // the printed value
    const u32 printed = ctx.gpr[29];
    const u32 c_locale = call_full(rt, ctx, 0x08B5C230u).v0;
    put(rt, fp(4u), c_locale);
    const u32 length =
        call_full(rt, ctx, 0x08C6F354u,
                  {printed, 0u, 0x08CB5810u, ctx.gpr[7], value_low, value_high, fp(4u), 0u})
            .v0;
    put(rt, fp(0x134u), length);
    put(rt, fp(0x130u), printed + length);

    ctx.gpr[29] -= 0x150u;  // the widened characters
    const u32 wide = ctx.gpr[29];
    widen(rt, ctx, ctype, printed, word(rt, fp(0x130u)) - printed, wide, fp(0x20u), fp(0x120u));

    const u32 digits_string = fp(0xCu);
    (void)call_full(rt, ctx, 0x08C749D0u, {digits_string, wide, word(rt, fp(0x134u)), fp(1u)});
    const u32 put_money = word(rt, fp(0x13Cu)) != 0u ? 0x08C6500Cu : 0x08C65724u;
    const GuestResult written = call_full(
        rt, ctx, put_money, {word(rt, fp(0x138u)), fp(0x18u), ios, word(rt, fp(0x140u)), digits_string});
    put(rt, fp(0x124u), written.v1);
    const u32 data = word(rt, digits_string);
    const u32 failed = byte_u(rt, fp(0x124u));
    put(rt, fp(0x10u), written.v0);
    put(rt, fp(0x120u), written.v0);
    put8(rt, fp(0x14u), failed);
    release_string(rt, ctx, data, fp(0u));
    (void)call_full(rt, ctx, 0x08B5D34Cu, {locale});
    ctx.gpr[2] = word(rt, fp(0x10u));
    ctx.gpr[3] = word(rt, fp(0x14u));
}

// ---- 0x08C773A4 -----------------------------------------------------------------------------------------------------

}  // namespace
}  // namespace walls_e1
}  // namespace gt::game

GT_DECOMP(0x08C6500Cu, gt::game::walls_e1::func_08C6500C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C65F04u, gt::game::walls_e1::func_08C65F04, gt::ReturnKind::DoubleWord);
