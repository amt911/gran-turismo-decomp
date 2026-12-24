// 0x08C61C54: twin of big_08C637BC (the same code for a second custom locale facet: its own locale id 0x08D77494, vtable
// 0x08CDBAB8, facet constructor 0x08C614E4 and jump table 0x08CDBC88). Written from the asm of this function; the two
// bodies agree instruction by instruction apart from those constants.
//
// 0x08C61C54 (a1 = the input iterator pair {object, char}, a2 = the second iterator pair, a3 = the parse context,
// t0 = a status word, t1 = the destination string; v0 = the updated input object, v1 = its char): the reader of the
// custom locale facet. It looks the facet up in the locale at a3+0x6C (allocating it and installing it through
// 0x08B5C2F8 on first use), then walks the facet's four per-position state bytes at facet+0x34. The byte value picks
// how that input position is read: 0 only brings the input's char up to date, 1 skips whitespace while the second
// source is exhausted, 2 skips the facet's character set (facet+0x14, count facet+0x18), 3 matches one of the
// facet's two marker characters (facet+0x1C / facet+0x24), 4 collects the digits of the number into a std::string,
// translating each localized digit through the facet's digit set (facet+0x38) and the "-0123456789" string that
// word(0x08CE0E18) points at. The collected token is then normalized (leading zeros dropped, a '-' prepended when
// the facet asks for a sign) and copied into t1. *t0 gets bit 2 when exactly one of the two sources ended and bit 4
// when the last position consumed nothing.
//
// The original inlines its character source everywhere: an object whose vtable is at +0, buffered cursor at +8 and
// end pointer at +0xC; an in-range char is `lbu *cursor`, anything else is vtable+0x24 (`peek`), and one char is
// skipped with a cursor bump or vtable+0x28. Every inlined copy keeps its own object and cache word (-1 = read
// again), so they stay separate here as well: the fetch/skip helpers plus each site's own cache bookkeeping. The
// labels are the original's basic blocks, named by address.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C61C54 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

constexpr u32 kNoChar = 0xFFFFFFFFu;       // the sources' "no char" (and "read again") marker
constexpr u32 kEmptyString = 0x08D774A4u;  // the shared empty std::string data pointer (0x08D77498 + 0xC)
constexpr u32 kFacetId = 0x08D77494u;      // the locale::id of the facet
constexpr u32 kFacetVtable = 0x08CDBAB8u;
constexpr u32 kDigitTable = 0x08CE0E18u;  // word(kDigitTable) is the "-0123456789" string
constexpr u32 kZeroByte = 0x08CDBE28u;    // a .bss zero byte, used as the strings' terminator

// The inlined `getc` of one character source (08C6273C and its copies): a buffered byte, or vtable+0x24 (which
// answers -1 at its end).
u32 fetch(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 cursor = word(rt, object + 8u);
    if (cursor < word(rt, object + 0xCu)) return rt.memory().load8(cursor);
    return call_indirect(rt, ctx, word(rt, word(rt, object) + 0x24u), {object});
}

// The inlined "skip one char" (08C627C8): advance the buffered cursor, or vtable+0x28.
void skip(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 cursor = word(rt, object + 8u);
    if (cursor < word(rt, object + 0xCu)) put(rt, object + 8u, cursor + 1u);
    else call_indirect(rt, ctx, word(rt, word(rt, object) + 0x28u), {object});
}

u32 sext_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// One byte of the ctype facet's class table (bit 0x08 is whitespace).
u32 char_class(Runtime &rt, u32 ctype, u32 character) {
    return rt.memory().load8(word(rt, ctype + 0x18u) + (character & 0xFFu));
}

// Append one byte to a std::string (copy-on-write layout: size at data-0xC, capacity at data-8, the "shared" word
// at data-4): unshare or grow when needed, then store the byte and the terminator (08C621C8, 08C62068).
void append_byte(Runtime &rt, AllegrexContext &ctx, u32 object, u32 value) {
    u32 data = word(rt, object);
    u32 size = word(rt, data - 0xCu);
    const u32 grown = size + 1u;
    if (word(rt, data - 8u) < grown || static_cast<s32>(word(rt, data - 4u)) > 0) {
        call(rt, ctx, 0x08C75840u, {object, grown});
        data = word(rt, object);
        size = word(rt, data - 0xCu);
    }
    rt.memory().store8(data + size, static_cast<std::uint8_t>(value));
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    rt.memory().store8(data + grown, rt.memory().load8(kZeroByte));
}

// A variable the original keeps in its stack frame (a spill): every read and write goes through the guest memory, so a
// callee that changes the slot is seen and the slot holds what the original stored.
struct Slot {
    Runtime &rt;
    u32 address;
    operator u32() const { return word(rt, address); }
    Slot &operator=(u32 value) { put(rt, address, value); return *this; }
    Slot &operator=(const Slot &other) { put(rt, address, static_cast<u32>(other)); return *this; }
    Slot &operator+=(u32 value) { put(rt, address, word(rt, address) + value); return *this; }
    u32 operator++() { put(rt, address, word(rt, address) + 1u); return word(rt, address); }
    u32 operator++(int) { const u32 old = word(rt, address); put(rt, address, old + 1u); return old; }
};
struct SlotSigned {
    Runtime &rt;
    u32 address;
    operator s32() const { return static_cast<s32>(word(rt, address)); }
    SlotSigned &operator=(s32 value) { put(rt, address, static_cast<u32>(value)); return *this; }
};

// The callee-saved registers the prologue stores at sp+0x70.. and the epilogue (0x08C61EF8) reloads, and ra.
struct FrameSaves {
    FrameSaves(Runtime &runtime, AllegrexContext &context, GuestFrame &stack_frame)
        : rt(runtime), ctx(context), frame(stack_frame) {
        put(rt, frame.at(0x94u), ctx.gpr[31]);
        put(rt, frame.at(0x90u), ctx.gpr[30]);
        for (u32 i = 0u; i < 8u; ++i) put(rt, frame.at(0x70u + 4u * i), ctx.gpr[16u + i]);
    }
    ~FrameSaves() {
        ctx.gpr[31] = word(rt, frame.at(0x94u));
        ctx.gpr[30] = word(rt, frame.at(0x90u));
        for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x70u + 4u * i));
    }
    Runtime &rt;
    AllegrexContext &ctx;
    GuestFrame &frame;
};

void func_08C61C54(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const u32 str_a = frame.at(0x00u);  // std::string of the sign character
    const u32 str_b = frame.at(0x04u);  // std::string of the collected token
    // The prologue's saves, reloaded by the epilogue (a callee can change them), and the spilled arguments.
    FrameSaves saves(rt, ctx, frame);
    const u32 initial_context = ctx.gpr[7];  // a3 until the first call
    put(rt, frame.at(0x58u), ctx.gpr[7]);
    put(rt, frame.at(0x5Cu), ctx.gpr[8]);
    put(rt, frame.at(0x60u), ctx.gpr[9]);
    auto context = [&]() { return word(rt, frame.at(0x58u)); };     // a3, re-read from its spill
    auto status = [&]() { return word(rt, frame.at(0x5Cu)); };      // t0, the flags word
    auto out_string = [&]() { return word(rt, frame.at(0x60u)); };  // t1

    u32 a_object = word(rt, ctx.gpr[5]);      // s3, the input source (a1[0])
    u32 a_cache = word(rt, ctx.gpr[5] + 4u);  // s2, its cached char (-1: read)
    u32 b_object = word(rt, ctx.gpr[6]);      // s7, the second source (a2[0])
    u32 b_cache = word(rt, ctx.gpr[6] + 4u);  // s4, its cached char
    u32 a_work = 0u;                          // s1
    u32 b_work = 0u;                          // s0
    u32 index = 0u;                           // s5
    u32 set_pointer = 0u;                     // fp, the marker set being matched
    u32 facet = 0u;                           // s6
    Slot ctype{rt, frame.at(0x48u)};
    Slot set_count{rt, frame.at(0x3Cu)};
    u32 set_length = 0u;
    Slot count_a{rt, frame.at(0x30u)};
    Slot count_b{rt, frame.at(0x34u)};
    Slot flag_28{rt, frame.at(0x28u)};
    Slot flag_40{rt, frame.at(0x40u)};
    Slot consumed{rt, frame.at(0x2Cu)};
    u32 position = 0u;
    u32 state_word = 0u;
    Slot digits{rt, frame.at(0x44u)};
    Slot digits_plus_one{rt, frame.at(0x24u)};
    SlotSigned byte0{rt, frame.at(0x54u)};
    SlotSigned byte2{rt, frame.at(0x50u)};
    SlotSigned byte3{rt, frame.at(0x4Cu)};
    u32 value = 0u;     // v0
    u32 expected = 0u;  // v1 / the character compared against
    u32 returned = 0u;
    u32 returned_char = 0u;
    Slot flag_38{rt, frame.at(0x38u)};
    bool reserve_a = false;
    u32 stale_a1 = 0u;
    bool accepted = true;

    // --- the facet and its ctype table (08C61C54 - 08C61CE4) ---------------------------------
    a_work = initial_context + 0x6Cu;  // s1 until the loop overwrites it (08C61C5C)
    ctx.gpr[4] = initial_context + 0x6Cu;
    ctype = call(rt, ctx, 0x08B64C80u, {initial_context + 0x6Cu});  // sw v0, 0x48(sp) in the next call's delay slot
    {
        const u32 id = call(rt, ctx, 0x08B5C2B0u, {kFacetId});
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        put(rt, frame.at(0x68u), 0u);  // 08C61CD0 / 08C61CD8: a2 and a3 are zero
        put(rt, frame.at(0x6Cu), 0u);
        const u32 slot = word(rt, word(rt, context() + 0x6Cu) + 0x0Cu) + id * 4u;
        facet = word(rt, slot);
        if (facet == 0u) {  // 08C62864: build the facet and install it in the locale
            facet = call(rt, ctx, 0x08B62344u, {0x44u});
            put(rt, facet, kFacetVtable);
            put(rt, facet + 0x04u, 0u);
            put(rt, facet + 0x08u, 0u);
            put(rt, facet + 0x0Cu, 0u);
            rt.memory().store8(facet + 0x10u, 0u);
            rt.memory().store8(facet + 0x11u, 0u);
            rt.memory().store8(facet + 0x12u, 0u);
            put(rt, facet + 0x14u, 0u);
            put(rt, facet + 0x18u, 0u);
            put(rt, facet + 0x1Cu, 0u);
            put(rt, facet + 0x20u, 0u);
            put(rt, facet + 0x24u, 0u);
            put(rt, facet + 0x28u, 0u);
            put(rt, facet + 0x2Cu, 0u);
            put(rt, facet + 0x30u, 0u);
            put(rt, facet + 0x34u, 0u);
            rt.memory().store8(facet + 0x43u, 0u);
            call(rt, ctx, 0x08C614E4u, {facet, a_work});  // s1 is still context + 0x6C
            call(rt, ctx, 0x08B5C2F8u, {word(rt, a_work), facet, id});
            facet = word(rt, slot);
        }
    }

    digits = facet + 0x38u;  // the facet's copy of the digit set (sw a3, 0x44(sp))
    ctx.gpr[6] = 0u;                  // a2 from 08C61CC4
    ctx.gpr[7] = digits;              // a3 from 08C61CF0
    // 08C61CEC: whether the facet asked for both marker sets, and which buffer it fills.
    flag_38 = (word(rt, facet + 0x20u) != 0u && word(rt, facet + 0x28u) != 0u) ? 1u : 0u;
    reserve_a = rt.memory().load8(facet + 0x10u) != 0u;
    put(rt, str_a, kEmptyString);
    if (reserve_a) call(rt, ctx, 0x08C75840u, {str_a, 0x20u});
    put(rt, str_b, kEmptyString);
    call(rt, ctx, 0x08C75840u, {str_b, 0x20u});

    state_word = word(rt, facet + 0x34u);
    set_count = 0u;
    put(rt, frame.at(0x08u), state_word);
    digits_plus_one = digits + 1u;
    byte3 = signed_byte(rt, frame.at(0x0Bu));
    byte0 = signed_byte(rt, frame.at(0x08u));
    byte2 = signed_byte(rt, frame.at(0x0Au));
    count_b = 0u;
    count_a = 0u;
    flag_28 = 0u;
    flag_40 = 0u;
    position = 0u;

    // --- one round per state byte (08C61D80) -------------------------------------------------
L_08C61D80:
    switch (signed_byte(rt, frame.at(0x08u) + position)) {  // lb v0, 0(fp + sp + 8): read from the frame
    case 0:  // 08C62284: nothing to read
        consumed = 1u;
        goto L_08C6228C;

    case 1:  // 08C623F0: skip whitespace while the second source is exhausted
        b_work = a_cache;
        if (a_object != 0u) {
            if (a_cache == kNoChar) {  // 08C62A14: the byte goes to both s0 and s1
                b_work = fetch(rt, ctx, a_object);
                a_work = b_work;
                if (b_work == kNoChar) a_object = 0u;
            } else {
                a_work = a_cache;
            }
        } else {
            a_work = kNoChar;
        }
        if (b_object == 0u) {
            expected = kNoChar;
        } else {
            if (b_cache == kNoChar) {
                b_cache = fetch(rt, ctx, b_object);
                if (b_cache == kNoChar) b_object = 0u;
            }
            expected = b_cache;
        }
        value = expected + 1u;
        a_cache = b_work;  // the delay slots of 08C62424 / 08C6242C / 08C6264C
        if (a_work == kNoChar) {  // 08C6264C
            if (value >= 1u) goto L_08C62434;
            consumed = 0u;
            goto L_08C6228C;
        }
        if (value >= 1u) {  // 08C6242C
            consumed = 0u;
            goto L_08C6228C;
        }
        goto L_08C62434;

    case 2:  // 08C61DD4: skip the facet's character set
        if ((word(rt, context() + 0xCu) & 0x200u) != 0u) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C624C4;
        }
        if (set_count >= 2u) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C624C4;
        }
        if (position == 0u) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C624C4;
        }
        if (position == 1u) goto L_08C6249C;
        if (position != 2u) {
            consumed = 1u;
            goto L_08C61E40;
        }
        if (byte3 == 4) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C624C4;
        }
        if (flag_38 == 0u) {
            consumed = 1u;
            goto L_08C61E40;
        }
        if (byte3 == 3) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C624C4;
        }
        consumed = 1u;
        goto L_08C61E40;

    case 3:  // 08C622DC: match one of the facet's marker characters
        b_work = a_cache;
        a_work = b_cache;
        if (word(rt, facet + 0x20u) == 0u) goto L_08C62354;
        if (a_object == 0u) {
            a_cache = kNoChar;  // b_work keeps the old a_cache (08C622E0)
        } else {
            if (a_cache == kNoChar) {  // 08C62B48
                a_cache = fetch(rt, ctx, a_object);
                if (a_cache == kNoChar) a_object = 0u;
            }
            b_work = a_cache;
        }
        if (b_object == 0u) {
            value = kNoChar;
        } else if (b_cache == kNoChar) {  // 08C62B74
            b_cache = fetch(rt, ctx, b_object);
            if (b_cache == kNoChar) b_object = 0u;
            value = b_cache;
        } else {
            value = b_cache;
        }
        value = value + 1u;  // 08C62318
        if (a_cache != kNoChar) {  // 08C628FC
            if (value < 1u) goto L_08C62330;
            a_work = b_cache;
            goto L_08C62354;
        }
        if (value < 1u) {  // 08C62328
            a_work = b_cache;
            goto L_08C62354;
        }
        goto L_08C62330;
    case 4:  // 08C62154: collect a digit
        b_work = a_cache;
        index = b_cache;
        if (a_object == 0u) {
            a_work = b_work;
            b_work = kNoChar;
            goto L_08C62170;
        }
        goto L_08C62160;

    default:
        consumed = 1u;
        goto L_08C61E40;
    }

    // --- advance to the next position (08C61E3C, 08C61E40) -----------------------------------
L_08C61E3C:
    consumed = 1u;
L_08C61E40:
    ++position;
    if (position == 4u || consumed == 0u) goto L_08C61E58;
    goto L_08C61D80;

    // --- all four positions done (08C61E58) --------------------------------------------------
L_08C61E58:
    if (set_count < 2u) {  // 08C62820
        if (consumed != 0u) goto L_08C61FA8;
        a_work = a_cache;  // 08C62830, the delay slot of the jump to 08C61E74
        b_work = b_cache;
        goto L_08C61E78;
    }
    if (consumed == 0u) {  // 08C61E68
        a_work = a_cache;
        b_work = b_cache;
        goto L_08C61E78;
    }
    // 08C61F44: match the whole marker set, one character at a time.
    set_pointer = flag_40 != 0u ? word(rt, facet + 0x24u) : word(rt, facet + 0x1Cu);
    b_work = a_cache;
    index = 1u;
    a_cache = kNoChar;  // 08C61F5C, the delay slot
    if (a_object == 0u) {  // 08C627EC
        a_work = b_work;
        b_work = kNoChar;
        goto L_08C61F6C;
    }
L_08C61F60:
    if (b_work == kNoChar) {  // 08C626AC
        value = fetch(rt, ctx, a_object);
        b_work = value;
        if (value != kNoChar) {
            a_work = b_work;
        } else {
            a_object = 0u;
            a_work = kNoChar;
        }
    } else {
        a_work = b_work;
    }
L_08C61F6C:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == a_cache) {  // 08C62684
        value = fetch(rt, ctx, b_object);
        b_cache = value;
        if (value == a_cache) {
            b_object = 0u;
            value = kNoChar;
        }
    } else {
        value = b_cache;
    }
    // 08C61F80
    value = value + 1u;
    {
        const bool ended = value < 1u;  // v0 = sltiu(v0, 1)
        const bool at_64300 = (b_work != kNoChar) ? ended : !ended;
        if (!at_64300) {  // 08C61F98
            b_work = b_cache;  // 08C61F9C, the delay slot
            if (set_count != index) goto L_08C61E78;
            a_cache = a_work;
            goto L_08C61FA8;
        }
        b_work = a_work;  // 08C6279C, the delay slot
        if (set_count == index) {
            a_cache = a_work;
            goto L_08C61FA8;
        }
    }

L_08C627A0:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (a_work == a_cache) {  // 08C62C84
                value = fetch(rt, ctx, a_object);
                b_work = value;
                if (value != a_cache) {
                    character = static_cast<std::int8_t>(value);
                } else {
                    a_object = 0u;
                    b_work = kNoChar;
                }
            } else {
                character = static_cast<std::int8_t>(a_work);
            }
        }
        expected = static_cast<u32>(signed_byte(rt, set_pointer + index));
        a_work = b_work;  // 08C627BC, the delay slot
        if (static_cast<s32>(expected) != character) {  // 08C62D5C
            b_work = b_cache;
            goto L_08C61E78;
        }
    }
    // 08C627BC: the marker character matched, skip it
    if (a_object != 0u) {
        skip(rt, ctx, a_object);
        b_work = kNoChar;
    }
    ++index;  // 08C627E8
    if (a_object != 0u) goto L_08C61F60;  // 08C627E4
    a_work = b_work;
    b_work = kNoChar;
    goto L_08C61F6C;

    // --- the token is ready: normalize it and copy it out (08C61FA4) --------------------------
L_08C61FA8:
    stale_a1 = ctx.gpr[5];  // a1 as the original leaves it for the 08C75524 calls
    if (word(rt, word(rt, str_b) - 0xCu) >= 2u) {  // 08C73830: find the first '0'
        stale_a1 = 0x30u;
        value = call(rt, ctx, 0x08C73830u, {str_b, 0x30u, 0u});
        if (value != 0u) {
            if (value == kNoChar) value = word(rt, word(rt, str_b) - 0xCu) - 1u;  // 08C62CE0
            const u32 size = word(rt, word(rt, str_b) - 0xCu);
            const u32 count = value < size ? value : size;
            call(rt, ctx, 0x08C74B68u, {str_b, 0u, count, 0u});
            stale_a1 = 0u;
        }
    }
    b_work = word(rt, str_a);  // 08C61FF4's delay slot reuses s0 as the buffer's data pointer
    if (flag_40 != 0u) {       // 08C61FF4: prepend the sign unless the token starts with a '0'
        u32 data = word(rt, str_b);  // 08C62000
        if (static_cast<s32>(word(rt, data - 4u)) < 0) {
            expected = static_cast<u32>(signed_byte(rt, data));
        } else {
            call(rt, ctx, 0x08C75524u, {str_b, stale_a1, data});
            data = word(rt, str_b);
            expected = static_cast<u32>(signed_byte(rt, data));
        }
        b_work = word(rt, str_a);  // 08C62024, the beq's delay
        if (static_cast<s32>(expected) != 0x30) {
            if (static_cast<s32>(word(rt, word(rt, str_b) - 4u)) >= 0) {
                call(rt, ctx, 0x08C75524u, {str_b, stale_a1, word(rt, str_b)});
            }
            call(rt, ctx, 0x08C74FACu, {str_b, 0u, 0u, 1u, 0x2Du});
            put(rt, word(rt, str_b) - 4u, kNoChar);
        }
    }
    // 08C62068: append the position's character to the sign buffer
    accepted = true;
    ctx.gpr[5] = word(rt, word(rt, str_a) - 0xCu);  // 08C62068: lw a1, -0xC(s0)
    if (word(rt, word(rt, str_a) - 0xCu) != 0u) {
        const u32 character = flag_28 != 0u ? (count_b & 0xFFu) : (count_a & 0xFFu);
        ctx.gpr[6] = count_b;   // 08C62074: lw a2, 0x34(sp)
        ctx.gpr[7] = flag_28;   // 08C62078: lw a3, 0x28(sp)
        append_byte(rt, ctx, str_a, character);
        accepted = false;
        if (call(rt, ctx, 0x08B60568u, {word(rt, facet + 0x08u), word(rt, facet + 0x0Cu), str_a, flag_28})  // a3 is still flag_28 (08C62078)
                    != 0u) {
            accepted = true;  // 08C6267C
        }
    }
    // 08C620FC
    if (flag_28 != 0u && static_cast<s32>(word(rt, facet + 0x2Cu)) > 0 &&
        word(rt, facet + 0x2Cu) != count_a) {
        a_work = a_cache;
        b_work = b_cache;
        goto L_08C61E78;
    }
    if (!accepted) {  // 08C62120
        a_work = a_cache;
        b_work = b_cache;
        goto L_08C61E78;
    }
    call(rt, ctx, 0x08C766E8u, {out_string(), str_b});
    a_work = a_cache;
    b_work = b_cache;
    goto L_08C61E88;

    // --- case 4's tails (08C62160) -----------------------------------------------------------
L_08C62160:
    if (b_work == kNoChar) {  // 08C62710: read the input's char into b_work
        b_work = fetch(rt, ctx, a_object);
        if (b_work != kNoChar) {
            a_work = b_work;
        } else {
            a_object = 0u;
            a_work = kNoChar;
        }
    } else {
        a_work = b_work;
    }
L_08C62170:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == kNoChar) {  // 08C626E8: read the second source into index
        index = fetch(rt, ctx, b_object);
        value = index;
        if (index == kNoChar) b_object = 0u;
    } else {
        value = b_cache;
    }
    // 08C62184
    value = value + 1u;
    if ((b_work != kNoChar) == (value >= 1u)) goto L_08C62578;
    // 08C6219C: only one of the two sources has a character left
    {
        u32 character = kNoChar;
        if (a_object != 0u) {
            if (a_work == kNoChar) {  // 08C62CB0
                a_work = fetch(rt, ctx, a_object);
                if (a_work == kNoChar) a_object = 0u;
            }
            if (a_work != kNoChar) character = sext_byte(a_work);
        }
        b_work = character;
        value = call(rt, ctx, 0x08B79998u, {digits_plus_one, character, 10u});  // memchr in "0123456789"
        if (value == 0u) goto L_08C62948;
        // 08C621C8: a localized digit; translate it through the "-0123456789" table
        const u32 translated = static_cast<u32>(signed_byte(rt, word(rt, kDigitTable) + (value - digits)));
        append_byte(rt, ctx, str_b, translated);
        ++count_a;
    }
L_08C6224C:
    if (a_object != 0u) {
        skip(rt, ctx, a_object);
        a_work = kNoChar;
    }
    if (a_object != 0u) {  // 08C62270
        b_work = a_work;
        goto L_08C62160;
    }
    b_work = kNoChar;
    goto L_08C62170;

L_08C62578:
    consumed = 1u;
    a_cache = a_work;
    if (word(rt, word(rt, str_b) - 0xCu) == 0u) consumed = 0u;  // 08C62590
    b_cache = index;
    goto L_08C61E40;

L_08C62948:
    if (static_cast<s32>(signed_byte(rt, facet + 0x11u)) == static_cast<s32>(b_work) &&
        flag_28 == 0u) {  // 08C62BF0: the facet's separator starts the fractional part
        count_b = count_a;
        flag_28 = 1u;
        count_a = 0u;
        goto L_08C6224C;
    }
    if (rt.memory().load8(facet + 0x10u) == 0u) goto L_08C62578;  // 08C62958
    if (static_cast<s32>(signed_byte(rt, facet + 0x12u)) != static_cast<s32>(b_work)) {
        goto L_08C62578;  // 08C62960
    }
    if (flag_28 != 0u) goto L_08C62578;  // 08C6296C
    if (count_a == 0u) {                 // 08C62F24
        consumed = 0u;
        flag_28 = 0u;
        a_cache = a_work;
        b_cache = index;
        goto L_08C61E40;
    }
    append_byte(rt, ctx, str_a, count_a & 0xFFu);  // 08C6297C
    count_a = 0u;
    flag_28 = 0u;
    goto L_08C6224C;

    // --- the shared "position done" tail (08C6228C) ------------------------------------------
L_08C6228C:
    b_work = a_cache;  // 08C62290, the beq's delay
    if (position == 3u) goto L_08C61E40;
    a_cache = kNoChar;
L_08C6229C:
    if (a_object == 0u) {  // 08C626D4
        a_work = b_work;
        b_work = kNoChar;
        goto L_08C622B0;
    }
    if (b_work == a_cache) {  // 08C6273C
        b_work = fetch(rt, ctx, a_object);
        if (b_work != a_cache) {
            a_work = b_work;
        } else {
            a_object = 0u;
            a_work = kNoChar;
        }
    } else {
        a_work = b_work;
    }
L_08C622B0:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == a_cache) {  // 08C629E8
        value = fetch(rt, ctx, b_object);
        if (value != a_cache) {
            b_cache = value;
        } else {
            b_cache = kNoChar;
            b_object = 0u;
        }
    } else {
        value = b_cache;
    }
    // 08C622C0
    value = value + 1u;
    if (b_work != a_cache) {  // 08C625CC: v0 = (value ended)
        if (value >= 1u) {
            a_cache = a_work;
            goto L_08C61E40;
        }
        b_work = a_work;
        goto L_08C625D8;
    }
    b_work = a_work;  // 08C622D0, the delay slot
    if (value >= 1u) goto L_08C625D8;
    a_cache = a_work;
    goto L_08C61E40;

L_08C625D8:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (a_work == a_cache) {  // 08C62AA0
                value = fetch(rt, ctx, a_object);
                if (value != a_cache) {
                    b_work = value;
                    character = static_cast<std::int8_t>(value);
                } else {
                    a_object = 0u;
                    b_work = kNoChar;
                }
            } else {
                character = static_cast<std::int8_t>(a_work);
            }
        }
        if ((char_class(rt, ctype, static_cast<u32>(character)) & 0x08u) == 0u) {  // 08C625E8
            a_cache = b_work;
            goto L_08C61E40;
        }
    }
    if (a_object == 0u) {  // 08C62608
        a_work = b_work;
        b_work = kNoChar;
        goto L_08C622B0;
    }
    skip(rt, ctx, a_object);  // 08C62610
    b_work = kNoChar;
    goto L_08C6229C;

    // --- case 2's character-set skip (08C624C4) ---------------------------------------------
L_08C6249C:
    if (flag_38 != 0u) {
        set_length = word(rt, facet + 0x18u);
        goto L_08C624C4;
    }
    if (byte0 == 3) {
        set_length = word(rt, facet + 0x18u);
        goto L_08C624C4;
    }
    if (byte2 != static_cast<s32>(position)) {
        consumed = 1u;
        goto L_08C61E40;
    }
L_08C624C0:
    set_length = word(rt, facet + 0x18u);
L_08C624C4:
    put(rt, frame.at(0x20u), set_length);  // sw a2, 0x20(sp)
    b_work = a_cache;
    index = 0u;
    a_cache = kNoChar;
L_08C624D4:
    if (a_object == 0u) {  // 08C628E4
        a_work = b_work;   // 08C624D8, the beqz's delay
        b_work = kNoChar;
        goto L_08C624E8;
    }
    if (b_work == a_cache) {  // 08C62764
        b_work = fetch(rt, ctx, a_object);
        if (b_work != a_cache) {
            a_work = b_work;
        } else {
            a_object = 0u;
            a_work = kNoChar;
        }
    } else {
        a_work = b_work;
    }
L_08C624E8:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == a_cache) {  // 08C6291C
        value = fetch(rt, ctx, b_object);
        if (value != a_cache) {
            b_cache = value;
        } else {
            b_cache = kNoChar;
            b_object = 0u;
        }
    } else {
        value = b_cache;
    }
L_08C624F8:
    value = value + 1u;
    if (b_work != a_cache) {  // 08C62630
        if (value < 1u) goto L_08C62510;
        if (index != word(rt, frame.at(0x20u))) goto L_08C625A4;
        a_cache = a_work;
        consumed = 1u;
        goto L_08C61E40;
    }
    if (value == 0u) goto L_08C6259C;  // 08C62504: both ended
L_08C62510:
    b_work = a_work;  // 08C62518, the beqz's delay slot
    if (index >= word(rt, frame.at(0x20u))) goto L_08C62598;  // 08C62514
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (a_work == a_cache) {  // 08C62A74
                value = fetch(rt, ctx, a_object);
                if (value == a_cache) {
                    a_object = 0u;
                    b_work = kNoChar;
                } else {
                    b_work = value;
                    character = static_cast<std::int8_t>(value);
                }
            } else {
                character = static_cast<std::int8_t>(a_work);
            }
        }
        expected = static_cast<u32>(signed_byte(rt, word(rt, facet + 0x14u) + index));
        if (static_cast<s32>(expected) != character) {  // 08C62598
            a_work = b_work;
            goto L_08C62598;
        }
        a_work = b_work;
    }
    // 08C6253C: the character matched the set, skip it and go on
    if (a_object != 0u) {
        skip(rt, ctx, a_object);
        b_work = kNoChar;
    }
    ++index;
    goto L_08C624D4;

L_08C62598:
    if (index == word(rt, frame.at(0x20u))) {
        a_cache = a_work;
        consumed = 1u;
        goto L_08C61E40;
    }
L_08C625A4:
    if (index != 0u) {
        a_cache = a_work;
        consumed = 0u;
        goto L_08C61E40;
    }
    if ((word(rt, context() + 0xCu) & 0x200u) == 0u) {
        a_cache = a_work;
        consumed = 1u;
        goto L_08C61E40;
    }
    a_cache = a_work;
    consumed = 0u;
    goto L_08C61E40;

L_08C6259C:
    if (index == word(rt, frame.at(0x20u))) {
        a_cache = a_work;
        consumed = 1u;
        goto L_08C61E40;
    }
    goto L_08C625A4;

    // --- case 3's marker checks (08C62330) ---------------------------------------------------
L_08C62330:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (b_work == kNoChar) {  // 08C62C10
                value = fetch(rt, ctx, a_object);
                b_work = value;
                if (value != kNoChar) character = static_cast<std::int8_t>(value);
                else a_object = 0u;
            } else {
                character = static_cast<std::int8_t>(b_work);
            }
        }
        expected = static_cast<u32>(signed_byte(rt, word(rt, facet + 0x1Cu)));
        a_work = b_cache;  // 08C62350, the beq's delay
        if (static_cast<s32>(expected) != character) goto L_08C62354;
    }
    {  // 08C62ACC: the facet's first marker character matched
        set_count = word(rt, facet + 0x20u);
        a_cache = b_work;
        consumed = 1u;
        if (a_object != 0u) {
            skip(rt, ctx, a_object);
            a_cache = kNoChar;
        }
        goto L_08C61E40;
    }

L_08C62354:
    if (word(rt, facet + 0x28u) == 0u) {
        value = word(rt, facet + 0x20u);
        goto L_08C623CC;
    }
    a_cache = b_work;  // 08C62364, the delay slot
    if (a_object == 0u) {  // 08C62CEC
        b_work = kNoChar;
    } else if (b_work == kNoChar) {  // 08C62B9C
        b_work = fetch(rt, ctx, a_object);
        if (b_work != kNoChar) {
            a_cache = b_work;
        } else {
            a_object = 0u;
            a_cache = kNoChar;
        }
    }
    if (b_object == 0u) {  // 08C62378
        value = kNoChar;
    } else if (b_cache == kNoChar) {  // 08C62BC8
        a_work = fetch(rt, ctx, b_object);
        if (a_work != kNoChar) {
            value = a_work;
        } else {
            b_object = 0u;
            value = kNoChar;
        }
    } else {
        value = a_work;
    }
    value = value + 1u;  // 08C6238C
    {
        const bool ended = value < 1u;
        const bool equal = b_work == kNoChar;
        b_work = a_cache;  // the delay slots at 08C623A0 / 08C62910
        if (equal) {
            if (ended) goto L_08C623C8;
        } else if (!ended) {
            value = word(rt, facet + 0x20u);
            goto L_08C623CC;
        }
    }
    {  // 08C623A4
        s32 character = -1;
        if (a_object != 0u) {
            if (a_cache == kNoChar) {  // 08C62C40
                a_cache = fetch(rt, ctx, a_object);
                if (a_cache != kNoChar) character = static_cast<std::int8_t>(a_cache);
                else a_object = 0u;
            } else {
                character = static_cast<std::int8_t>(a_cache);
            }
        }
        expected = static_cast<u32>(signed_byte(rt, word(rt, facet + 0x24u)));
        b_work = a_cache;  // 08C623C4, the delay slot
        if (static_cast<s32>(expected) != character) goto L_08C623C8;
    }
    {  // 08C62B0C: the facet's second marker character matched
        set_count = word(rt, facet + 0x28u);
        if (a_object != 0u) {
            skip(rt, ctx, a_object);
            a_cache = kNoChar;
        }
        b_cache = a_work;
        flag_40 = 1u;
        consumed = 1u;
        goto L_08C61E40;
    }

L_08C623C8:
    value = word(rt, facet + 0x20u);
L_08C623CC:
    if (value != 0u && word(rt, facet + 0x28u) == 0u) {  // 08C62664
        flag_40 = 1u;
        a_cache = b_work;
        b_cache = a_work;
        consumed = 1u;
        goto L_08C61E40;
    }
    a_cache = b_work;  // 08C623D8 / 08C628EC
    b_cache = a_work;
    consumed = flag_38 == 0u ? 1u : 0u;
    goto L_08C61E40;

    // --- case 1's whitespace check (08C62434) -----------------------------------------------
L_08C62434:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (b_work == kNoChar) {  // 08C62CF4
                value = fetch(rt, ctx, a_object);
                b_work = value;
                if (value != kNoChar) {
                    character = static_cast<std::int8_t>(value);
                } else {
                    a_object = 0u;
                }
            } else {
                character = static_cast<std::int8_t>(b_work);
            }
        }
        if ((char_class(rt, ctype, static_cast<u32>(character)) & 0x08u) == 0u) {  // 08C62460
            a_cache = b_work;
            consumed = 0u;
            goto L_08C6228C;
        }
        consumed = 1u;
        if (a_object != 0u) {
            skip(rt, ctx, a_object);
            a_cache = kNoChar;
        }
    }
    goto L_08C6228C;

    // --- the final tail (08C61E78) -----------------------------------------------------------
L_08C61E78:
    ctx.gpr[6] = status();  // 08C61E78: lw a2, 0x5C(sp)
    put(rt, status(), word(rt, status()) | 4u);
L_08C61E88:
    a_cache = kNoChar;  // 08C61E8C, the beqz's delay
    if (a_object == 0u) goto L_08C61E9C;
    a_cache = a_work;
    if (a_work != kNoChar) goto L_08C61E9C;
    a_cache = fetch(rt, ctx, a_object);  // 08C62834
    if (a_cache != kNoChar) {
        a_work = a_cache;
    } else {
        a_object = 0u;
        a_work = kNoChar;
    }
L_08C61E9C:
    if (b_object == 0u) {
        b_work = kNoChar;
    } else if (b_work == kNoChar) {  // 08C627F8
        b_work = fetch(rt, ctx, b_object);
        if (b_work == kNoChar) b_object = 0u;
    }
L_08C61EB0:
    value = b_work + 1u;
    if (a_cache == kNoChar) {  // 08C61F28: the bit is set when both ended
        if (value < 1u) {
            ctx.gpr[7] = status();  // 08C61F30: lw a3, 0x5C(sp)
            put(rt, status(), word(rt, status()) | 2u);
        }
        goto L_08C61EC8;
    }
    ctx.gpr[7] = status();  // 08C61EC4, the beqz's delay slot
    if (value >= 1u) put(rt, status(), word(rt, status()) | 2u);  // 08C61F34
L_08C61EC8:
    put(rt, frame.at(0x0Cu), a_object);  // sw s3, 0xC(sp)
    put(rt, frame.at(0x10u), a_work);    // sw s1, 0x10(sp) in the delay slot of the first destructor call
    call(rt, ctx, 0x08C757D8u, {str_b});
    call(rt, ctx, 0x08C757D8u, {str_a});
    returned = word(rt, frame.at(0x0Cu));
    returned_char = word(rt, frame.at(0x10u));
    ctx.gpr[2] = returned;
    ctx.gpr[3] = returned_char;
}

} // namespace
} // namespace big_08C61C54
} // namespace gt::game

// v0 = the updated input object, v1 = its char: the caller stores both (08C64BB4), so the pair is compared.
GT_DECOMP(0x08C61C54u, gt::game::big_08C61C54::func_08C61C54, gt::ReturnKind::DoubleWord);
