// Main-session batch 1074 (draft, UNVERIFIED): one large function, written from `tools.disasm` as structured C.
//
// 0x08C684A4 is libstdc++ 4.0's num_get<char, istreambuf_iterator<char>>::_M_extract_float, inlined down to its
// streambuf operations (the observations are the asm's; the names of the std pieces are the shapes they have):
//   func_08C684A4(a0 unused, a1 = &beg {streambuf, cached char}, a2 = &end {streambuf, cached char}, a3 = ios_base,
//                 t0 = &iostate, t1 = &string) -> v0:v1 = the advanced beg {streambuf, cached char}.
// The numpunct cache is facet slot `func_08B5C2B0(0x08D77484)` of the locale (built with func_08B62344(0x68) and
// func_08C661C4 / func_08B5C2F8 when the slot is empty). Its bytes: +0x10 use_grouping, +0x24 decimal point, +0x25
// thousands separator, +8/+0xC the grouping string and its size, +0x4A the literal table (lit[0] minus, lit[1] plus,
// lit[4] zero, lit[0x12] 'e', lit[0x18] 'E'). The digits are looked up with func_08B79998 (memchr over lit + 4, 10
// bytes) and translated through the pointer at 0x08CE0E14. The extracted text is appended to the string at t1 with
// the inlined push_back (func_08C75840 reserves when the capacity is short or the string is shared); a second
// stack string collects the digit group sizes and func_08B60568 verifies them against the grouping.
// A streambuf is {vtable +0, get area: gptr +8, egptr +0xC}; reading a character is `gptr < egptr ? *gptr :
// vtable[0x24](sbuf)`, bumping is `gptr < egptr ? ++gptr : vtable[0x28](sbuf)`. Every `++beg` is a bump followed by
// the read; the end iterator is read again after each (a null streambuf, or a read of -1, is "at the end").
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1074 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers written as the original writes them before its `jal` (a0-a3, t0-t3 in order).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A virtual call: v1 = vtable (object[0]), v0 = the slot's function, then `jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
s32 sext8(u32 value) { return static_cast<s32>(static_cast<s8>(value)); }

class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

constexpr u32 kEof = 0xFFFFFFFFu;
constexpr u32 kEmptyRep = 0x08D77498u;      // the shared empty string representation; its data starts 0xC later
constexpr u32 kEmptyData = kEmptyRep + 0xCu;
constexpr u32 kTerminator = 0x08CDBE28u;    // the byte written after the last character of a string

// gptr < egptr ? *gptr : underflow(sbuf)
u32 stream_peek(Runtime &rt, AllegrexContext &ctx, u32 sbuf) {
    const u32 gptr = word(rt, sbuf + 8u);
    const u32 egptr = word(rt, sbuf + 0xCu);
    if (gptr < egptr) return byte_u(rt, gptr);
    return call_virtual(rt, ctx, sbuf, 0x24u, {sbuf}).v0;
}
// ++beg's streambuf work: bump (gptr < egptr ? ++gptr : uflow(sbuf), the result unused), then the peek of the next character.
// The end of the get area is read once on the fast path and again after a uflow call.
u32 stream_bump_and_peek(Runtime &rt, AllegrexContext &ctx, u32 sbuf) {
    const u32 gptr = word(rt, sbuf + 8u);
    u32 egptr = word(rt, sbuf + 0xCu);
    if (gptr < egptr) {
        put(rt, sbuf + 8u, gptr + 1u);
    } else {
        call_virtual(rt, ctx, sbuf, 0x28u, {sbuf});
        egptr = word(rt, sbuf + 0xCu);
    }
    const u32 next = word(rt, sbuf + 8u);
    if (next < egptr) return byte_u(rt, next);
    return call_virtual(rt, ctx, sbuf, 0x24u, {sbuf}).v0;
}

// string::push_back through the string object at `slot` (its word is the data pointer; the representation sits 0xC
// before it: length +0, capacity +4, reference count +8): grow when length + 1 passes the capacity or the count is
// positive, store the byte, then count 0, the new length and the terminator.
void push_back(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    u32 data = word(rt, slot);
    const u32 wanted = word(rt, data - 0xCu) + 1u;
    bool grow = word(rt, data - 8u) < wanted;
    if (!grow) grow = static_cast<s32>(word(rt, data - 4u)) > 0;
    if (grow) {
        call(rt, ctx, 0x08C75840u, {slot, wanted});
        data = word(rt, slot);
    }
    put8(rt, data + word(rt, data - 0xCu), value);
    data = word(rt, slot);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, wanted);
    put8(rt, data + wanted, byte_u(rt, kTerminator));
}

void or_into(Runtime &rt, u32 address, u32 bits) { put(rt, address, word(rt, address) | bits); }

void func_08C684A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 beg_pointer = ctx.gpr[5];
    const u32 end_pointer = ctx.gpr[6];
    const u32 stream = ctx.gpr[7];  // the ios_base; its locale is at +0x6C
    const u32 state = ctx.gpr[8];   // the iostate word
    const u32 extracted = ctx.gpr[9];  // the string the text is appended to
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x70u);
    const u32 found = frame.at(4u);  // the stack string of digit group sizes

    u32 end_streambuf = word(rt, end_pointer);
    u32 end_char = word(rt, end_pointer + 4u);
    const u32 beg_in = word(rt, beg_pointer);
    u32 beg_char = word(rt, beg_pointer + 4u);

    // The numpunct cache of the stream's locale: facet slot `index`, created and installed when empty.
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 locale = stream + 0x6Cu;
    const u32 slot = word(rt, word(rt, locale) + 0xCu) + (index << 2);
    u32 cache = word(rt, slot);
    if (cache == 0u) {
        const u32 object = call(rt, ctx, 0x08B62344u, {0x68u});
        put(rt, object, 0x08CDBAD8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put8(rt, object + 0x24u, 0u);
        put8(rt, object + 0x25u, 0u);
        put8(rt, object + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {object, locale});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), object, index});
        cache = word(rt, slot);
    }
    const u32 literals = cache + 0x4Au;
    const u32 zero_literal = literals + 4u;

    // beg: a null streambuf is "at the end"; a cached -1 is read from the streambuf now.
    u32 beg_streambuf = 0u;
    u32 beg_value = kEof;
    if (beg_in != 0u) {
        beg_streambuf = beg_in;
        beg_value = beg_char;
        if (beg_char == kEof) {
            beg_value = stream_peek(rt, ctx, beg_in);
            if (beg_value == kEof) {
                beg_streambuf = 0u;
                beg_char = kEof;
            } else {
                beg_char = beg_value;
            }
        }
    }

    // The end iterator's value: its cached character, read from its streambuf when still -1 (a -1 read ends it).
    auto end_value = [&]() -> u32 {
        if (end_streambuf == 0u) return kEof;
        if (end_char != kEof) return end_char;
        const u32 value = stream_peek(rt, ctx, end_streambuf);
        if (value == kEof) {
            end_streambuf = 0u;
        } else {
            end_char = value;
        }
        return value;
    };

    s32 current = -1;  // the character *beg
    // ++beg; at the end of input when beg and end agree on being at the end; otherwise current = *beg.
    auto advance = [&]() -> bool {
        bool beg_at_end = true;
        if (beg_streambuf != 0u) {
            const u32 next = stream_bump_and_peek(rt, ctx, beg_streambuf);
            if (next == kEof) {
                beg_streambuf = 0u;
                beg_char = kEof;
            } else {
                beg_at_end = false;
                beg_char = next;
            }
        }
        const bool end_at_end = end_value() == kEof;
        const bool at_end = beg_at_end == end_at_end;
        if (!at_end) current = (beg_streambuf != 0u) ? sext8(beg_char) : -1;
        return at_end;
    };
    auto grouping_on = [&]() -> bool { return byte_u(rt, cache + 0x10u) != 0u; };
    auto is_thousands = [&]() -> bool {
        return grouping_on() && current == signed_byte(rt, cache + 0x25u);
    };
    auto is_decimal = [&]() -> bool { return current == signed_byte(rt, cache + 0x24u); };
    // A '+' or '-' that is not also the thousands separator or the decimal point.
    auto sign_char = [&](u32 &sign) -> bool {
        const bool plus = current == signed_byte(rt, literals + 1u);
        if (!plus && current != signed_byte(rt, literals)) return false;
        if (is_thousands() || is_decimal()) return false;
        sign = plus ? 0x2Bu : 0x2Du;
        return true;
    };

    bool testeof = (beg_value == kEof) == (end_value() == kEof);
    bool found_mantissa = false;
    if (!testeof) {
        current = (beg_streambuf != 0u) ? sext8(beg_char) : -1;
        u32 sign = 0u;
        // The optional sign.
        if (sign_char(sign)) {
            push_back(rt, ctx, extracted, sign);
            testeof = advance();
        }
        // Leading zeros: one '0' is kept.
        while (!testeof) {
            if (is_thousands() || is_decimal()) break;
            if (current != signed_byte(rt, literals + 4u)) break;
            if (!found_mantissa) {
                push_back(rt, ctx, extracted, 0x30u);
                found_mantissa = true;
            }
            testeof = advance();
        }
    }

    put(rt, found, kEmptyData);
    if (grouping_on()) call(rt, ctx, 0x08C75840u, {found, 0x20u});

    bool found_decimal = false;
    bool found_exponent = false;
    u32 group_size = 0u;
    if (!testeof) {
        for (;;) {
            if (is_thousands()) {
                if (found_decimal || found_exponent) break;
                if (group_size == 0u) {
                    or_into(rt, state, 4u);
                    break;
                }
                push_back(rt, ctx, found, static_cast<u32>(sext8(group_size)));
                group_size = 0u;
                testeof = advance();
                if (testeof) break;
            } else if (is_decimal()) {
                if (found_decimal || found_exponent) break;
                if (word(rt, word(rt, found) - 0xCu) != 0u) push_back(rt, ctx, found, static_cast<u32>(sext8(group_size)));
                push_back(rt, ctx, extracted, 0x2Eu);
                found_decimal = true;
                testeof = advance();
                if (testeof) break;
            } else {
                const u32 hit = call(rt, ctx, 0x08B79998u, {zero_literal, static_cast<u32>(current), 10u});
                if (hit != 0u) {
                    const u32 digits = word(rt, 0x08CE0E14u);
                    const u32 digit = static_cast<u32>(signed_byte(rt, digits + (hit - literals)));
                    push_back(rt, ctx, extracted, digit);
                    ++group_size;
                    found_mantissa = true;
                    testeof = advance();
                    if (testeof) break;
                } else if ((current == signed_byte(rt, literals + 0x12u) || current == signed_byte(rt, literals + 0x18u)) &&
                           found_mantissa && !found_exponent) {
                    if (word(rt, word(rt, found) - 0xCu) != 0u && !found_decimal)
                        push_back(rt, ctx, found, static_cast<u32>(sext8(group_size)));
                    push_back(rt, ctx, extracted, 0x65u);
                    found_exponent = true;
                    testeof = advance();
                    if (testeof) break;
                    // An optional sign of the exponent.
                    u32 exponent_sign = 0u;
                    if (sign_char(exponent_sign)) {
                        push_back(rt, ctx, extracted, exponent_sign);
                        testeof = advance();
                        if (testeof) break;
                    }
                } else {
                    break;
                }
            }
        }
    }

    // The group sizes are checked against the locale's grouping; a mismatch sets failbit, the end of input eofbit.
    if (word(rt, word(rt, found) - 0xCu) != 0u) {
        if (!found_decimal && !found_exponent) push_back(rt, ctx, found, static_cast<u32>(sext8(group_size)));
        const u32 verified = call(rt, ctx, 0x08B60568u, {word(rt, cache + 8u), word(rt, cache + 0xCu), found});
        if (verified == 0u) or_into(rt, state, 4u);
    }
    if (testeof) or_into(rt, state, 2u);

    // The stack string's destructor: a shared representation other than the empty one loses a reference and is freed at zero.
    const u32 data = word(rt, found);
    const u32 representation = data - 0xCu;
    if (representation != kEmptyRep) {
        const u32 before = call(rt, ctx, 0x08B60804u, {data - 4u, kEof});
        if (static_cast<s32>(before) <= 0) call(rt, ctx, 0x08C74884u, {representation, frame.at(0u)});
    }
    ctx.gpr[2] = beg_streambuf;
    ctx.gpr[3] = beg_char;
}

} // namespace
} // namespace new_batch_main_1074
} // namespace gt::game

#define MAIN1074(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1074::name, gt::ReturnKind::kind)
MAIN1074(0x08C684A4u, func_08C684A4, DoubleWord);
