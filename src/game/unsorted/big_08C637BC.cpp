// New batch 358 (main session): one function the recompiler emitted and no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C; a draft batch, not yet verified by the gate.
//
// 0x08C637BC (a1 = the input iterator pair {object, char}, a2 = the second iterator pair, a3 = the parse context,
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
namespace big_08C637BC {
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
constexpr u32 kFacetId = 0x08D77490u;      // the locale::id of the facet
constexpr u32 kFacetVtable = 0x08CDBAC8u;
constexpr u32 kDigitTable = 0x08CE0E18u;  // word(kDigitTable) is the "-0123456789" string
constexpr u32 kZeroByte = 0x08CDBE28u;    // a .bss zero byte, used as the strings' terminator

// The inlined `getc` of one character source (08C642A4 and its copies): a buffered byte, or vtable+0x24 (which
// answers -1 at its end).
u32 fetch(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 cursor = word(rt, object + 8u);
    if (cursor < word(rt, object + 0xCu)) return rt.memory().load8(cursor);
    return call_indirect(rt, ctx, word(rt, word(rt, object) + 0x24u), {object});
}

// The inlined "skip one char" (08C64330): advance the buffered cursor, or vtable+0x28.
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
// at data-4): unshare or grow when needed, then store the byte and the terminator (08C63D30, 08C63BD0).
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

// The callee-saved registers the prologue stores at sp+0x70.. and the epilogue (0x08C63A60) reloads, and ra.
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

void func_08C637BC(Runtime &rt, AllegrexContext &ctx) {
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

    // --- the facet and its ctype table (08C637BC - 08C6384C) ---------------------------------
    a_work = initial_context + 0x6Cu;  // s1 until the loop overwrites it (08C637C4)
    ctx.gpr[4] = initial_context + 0x6Cu;
    ctype = call(rt, ctx, 0x08B64C80u, {initial_context + 0x6Cu});  // sw v0, 0x48(sp) in the next call's delay slot
    {
        const u32 id = call(rt, ctx, 0x08B5C2B0u, {kFacetId});
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        put(rt, frame.at(0x68u), 0u);  // 08C63838 / 08C63840: a2 and a3 are zero
        put(rt, frame.at(0x6Cu), 0u);
        const u32 slot = word(rt, word(rt, context() + 0x6Cu) + 0x0Cu) + id * 4u;
        facet = word(rt, slot);
        if (facet == 0u) {  // 08C643CC: build the facet and install it in the locale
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
            call(rt, ctx, 0x08C6304Cu, {facet, a_work});  // s1 is still context + 0x6C
            call(rt, ctx, 0x08B5C2F8u, {word(rt, a_work), facet, id});
            facet = word(rt, slot);
        }
    }

    digits = facet + 0x38u;  // the facet's copy of the digit set (sw a3, 0x44(sp))
    ctx.gpr[6] = 0u;                  // a2 from 08C6382C
    ctx.gpr[7] = digits;              // a3 from 08C63858
    // 08C63854: whether the facet asked for both marker sets, and which buffer it fills.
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

    // --- one round per state byte (08C638E8) -------------------------------------------------
L_08C638E8:
    switch (signed_byte(rt, frame.at(0x08u) + position)) {  // lb v0, 0(fp + sp + 8): read from the frame
    case 0:  // 08C63DEC: nothing to read
        consumed = 1u;
        goto L_08C63DF4;

    case 1:  // 08C63F58: skip whitespace while the second source is exhausted
        b_work = a_cache;
        if (a_object != 0u) {
            if (a_cache == kNoChar) {  // 08C6457C: the byte goes to both s0 and s1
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
        a_cache = b_work;  // the delay slots of 08C63F8C / 08C63F94 / 08C641B4
        if (a_work == kNoChar) {  // 08C641B4
            if (value >= 1u) goto L_08C63F9C;
            consumed = 0u;
            goto L_08C63DF4;
        }
        if (value >= 1u) {  // 08C63F94
            consumed = 0u;
            goto L_08C63DF4;
        }
        goto L_08C63F9C;

    case 2:  // 08C6393C: skip the facet's character set
        if ((word(rt, context() + 0xCu) & 0x200u) != 0u) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C6402C;
        }
        if (set_count >= 2u) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C6402C;
        }
        if (position == 0u) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C6402C;
        }
        if (position == 1u) goto L_08C64004;
        if (position != 2u) {
            consumed = 1u;
            goto L_08C639A8;
        }
        if (byte3 == 4) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C6402C;
        }
        if (flag_38 == 0u) {
            consumed = 1u;
            goto L_08C639A8;
        }
        if (byte3 == 3) {
            set_length = word(rt, facet + 0x18u);
            goto L_08C6402C;
        }
        consumed = 1u;
        goto L_08C639A8;

    case 3:  // 08C63E44: match one of the facet's marker characters
        b_work = a_cache;
        a_work = b_cache;
        if (word(rt, facet + 0x20u) == 0u) goto L_08C63EBC;
        if (a_object == 0u) {
            a_cache = kNoChar;  // b_work keeps the old a_cache (08C63E48)
        } else {
            if (a_cache == kNoChar) {  // 08C646B0
                a_cache = fetch(rt, ctx, a_object);
                if (a_cache == kNoChar) a_object = 0u;
            }
            b_work = a_cache;
        }
        if (b_object == 0u) {
            value = kNoChar;
        } else if (b_cache == kNoChar) {  // 08C646DC
            b_cache = fetch(rt, ctx, b_object);
            if (b_cache == kNoChar) b_object = 0u;
            value = b_cache;
        } else {
            value = b_cache;
        }
        value = value + 1u;  // 08C63E80
        if (a_cache != kNoChar) {  // 08C64464
            if (value < 1u) goto L_08C63E98;
            a_work = b_cache;
            goto L_08C63EBC;
        }
        if (value < 1u) {  // 08C63E90
            a_work = b_cache;
            goto L_08C63EBC;
        }
        goto L_08C63E98;
    case 4:  // 08C63CBC: collect a digit
        b_work = a_cache;
        index = b_cache;
        if (a_object == 0u) {
            a_work = b_work;
            b_work = kNoChar;
            goto L_08C63CD8;
        }
        goto L_08C63CC8;

    default:
        consumed = 1u;
        goto L_08C639A8;
    }

    // --- advance to the next position (08C639A4, 08C639A8) -----------------------------------
L_08C639A4:
    consumed = 1u;
L_08C639A8:
    ++position;
    if (position == 4u || consumed == 0u) goto L_08C639C0;
    goto L_08C638E8;

    // --- all four positions done (08C639C0) --------------------------------------------------
L_08C639C0:
    if (set_count < 2u) {  // 08C64388
        if (consumed != 0u) goto L_08C63B10;
        a_work = a_cache;  // 08C64398, the delay slot of the jump to 08C639DC
        b_work = b_cache;
        goto L_08C639E0;
    }
    if (consumed == 0u) {  // 08C639D0
        a_work = a_cache;
        b_work = b_cache;
        goto L_08C639E0;
    }
    // 08C63AAC: match the whole marker set, one character at a time.
    set_pointer = flag_40 != 0u ? word(rt, facet + 0x24u) : word(rt, facet + 0x1Cu);
    b_work = a_cache;
    index = 1u;
    a_cache = kNoChar;  // 08C63AC4, the delay slot
    if (a_object == 0u) {  // 08C64354
        a_work = b_work;
        b_work = kNoChar;
        goto L_08C63AD4;
    }
L_08C63AC8:
    if (b_work == kNoChar) {  // 08C64214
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
L_08C63AD4:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == a_cache) {  // 08C641EC
        value = fetch(rt, ctx, b_object);
        b_cache = value;
        if (value == a_cache) {
            b_object = 0u;
            value = kNoChar;
        }
    } else {
        value = b_cache;
    }
    // 08C63AE8
    value = value + 1u;
    {
        const bool ended = value < 1u;  // v0 = sltiu(v0, 1)
        const bool at_64300 = (b_work != kNoChar) ? ended : !ended;
        if (!at_64300) {  // 08C63B00
            b_work = b_cache;  // 08C63B04, the delay slot
            if (set_count != index) goto L_08C639E0;
            a_cache = a_work;
            goto L_08C63B10;
        }
        b_work = a_work;  // 08C64304, the delay slot
        if (set_count == index) {
            a_cache = a_work;
            goto L_08C63B10;
        }
    }

L_08C64308:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (a_work == a_cache) {  // 08C647EC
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
        a_work = b_work;  // 08C64324, the delay slot
        if (static_cast<s32>(expected) != character) {  // 08C648C4
            b_work = b_cache;
            goto L_08C639E0;
        }
    }
    // 08C64324: the marker character matched, skip it
    if (a_object != 0u) {
        skip(rt, ctx, a_object);
        b_work = kNoChar;
    }
    ++index;  // 08C64350
    if (a_object != 0u) goto L_08C63AC8;  // 08C6434C
    a_work = b_work;
    b_work = kNoChar;
    goto L_08C63AD4;

    // --- the token is ready: normalize it and copy it out (08C63B0C) --------------------------
L_08C63B10:
    stale_a1 = ctx.gpr[5];  // a1 as the original leaves it for the 08C75524 calls
    if (word(rt, word(rt, str_b) - 0xCu) >= 2u) {  // 08C73830: find the first '0'
        stale_a1 = 0x30u;
        value = call(rt, ctx, 0x08C73830u, {str_b, 0x30u, 0u});
        if (value != 0u) {
            if (value == kNoChar) value = word(rt, word(rt, str_b) - 0xCu) - 1u;  // 08C64848
            const u32 size = word(rt, word(rt, str_b) - 0xCu);
            const u32 count = value < size ? value : size;
            call(rt, ctx, 0x08C74B68u, {str_b, 0u, count, 0u});
            stale_a1 = 0u;
        }
    }
    b_work = word(rt, str_a);  // 08C63B5C's delay slot reuses s0 as the buffer's data pointer
    if (flag_40 != 0u) {       // 08C63B5C: prepend the sign unless the token starts with a '0'
        u32 data = word(rt, str_b);  // 08C63B68
        if (static_cast<s32>(word(rt, data - 4u)) < 0) {
            expected = static_cast<u32>(signed_byte(rt, data));
        } else {
            call(rt, ctx, 0x08C75524u, {str_b, stale_a1, data});
            data = word(rt, str_b);
            expected = static_cast<u32>(signed_byte(rt, data));
        }
        b_work = word(rt, str_a);  // 08C63B8C, the beq's delay
        if (static_cast<s32>(expected) != 0x30) {
            if (static_cast<s32>(word(rt, word(rt, str_b) - 4u)) >= 0) {
                call(rt, ctx, 0x08C75524u, {str_b, stale_a1, word(rt, str_b)});
            }
            call(rt, ctx, 0x08C74FACu, {str_b, 0u, 0u, 1u, 0x2Du});
            put(rt, word(rt, str_b) - 4u, kNoChar);
        }
    }
    // 08C63BD0: append the position's character to the sign buffer
    accepted = true;
    ctx.gpr[5] = word(rt, word(rt, str_a) - 0xCu);  // 08C63BD0: lw a1, -0xC(s0)
    if (word(rt, word(rt, str_a) - 0xCu) != 0u) {
        const u32 character = flag_28 != 0u ? (count_b & 0xFFu) : (count_a & 0xFFu);
        ctx.gpr[6] = count_b;   // 08C63BDC: lw a2, 0x34(sp)
        ctx.gpr[7] = flag_28;   // 08C63BE0: lw a3, 0x28(sp)
        append_byte(rt, ctx, str_a, character);
        accepted = false;
        if (call(rt, ctx, 0x08B60568u, {word(rt, facet + 0x08u), word(rt, facet + 0x0Cu), str_a, flag_28})  // a3 is still flag_28 (08C63BE0)
                    != 0u) {
            accepted = true;  // 08C641E4
        }
    }
    // 08C63C64
    if (flag_28 != 0u && static_cast<s32>(word(rt, facet + 0x2Cu)) > 0 &&
        word(rt, facet + 0x2Cu) != count_a) {
        a_work = a_cache;
        b_work = b_cache;
        goto L_08C639E0;
    }
    if (!accepted) {  // 08C63C88
        a_work = a_cache;
        b_work = b_cache;
        goto L_08C639E0;
    }
    call(rt, ctx, 0x08C766E8u, {out_string(), str_b});
    a_work = a_cache;
    b_work = b_cache;
    goto L_08C639F0;

    // --- case 4's tails (08C63CC8) -----------------------------------------------------------
L_08C63CC8:
    if (b_work == kNoChar) {  // 08C64278: read the input's char into b_work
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
L_08C63CD8:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == kNoChar) {  // 08C64250: read the second source into index
        index = fetch(rt, ctx, b_object);
        value = index;
        if (index == kNoChar) b_object = 0u;
    } else {
        value = b_cache;
    }
    // 08C63CEC
    value = value + 1u;
    if ((b_work != kNoChar) == (value >= 1u)) goto L_08C640E0;
    // 08C63D04: only one of the two sources has a character left
    {
        u32 character = kNoChar;
        if (a_object != 0u) {
            if (a_work == kNoChar) {  // 08C64818
                a_work = fetch(rt, ctx, a_object);
                if (a_work == kNoChar) a_object = 0u;
            }
            if (a_work != kNoChar) character = sext_byte(a_work);
        }
        b_work = character;
        value = call(rt, ctx, 0x08B79998u, {digits_plus_one, character, 10u});  // memchr in "0123456789"
        if (value == 0u) goto L_08C644B0;
        // 08C63D30: a localized digit; translate it through the "-0123456789" table
        const u32 translated = static_cast<u32>(signed_byte(rt, word(rt, kDigitTable) + (value - digits)));
        append_byte(rt, ctx, str_b, translated);
        ++count_a;
    }
L_08C63DB4:
    if (a_object != 0u) {
        skip(rt, ctx, a_object);
        a_work = kNoChar;
    }
    if (a_object != 0u) {  // 08C63DD8
        b_work = a_work;
        goto L_08C63CC8;
    }
    b_work = kNoChar;
    goto L_08C63CD8;

L_08C640E0:
    consumed = 1u;
    a_cache = a_work;
    if (word(rt, word(rt, str_b) - 0xCu) == 0u) consumed = 0u;  // 08C640F8
    b_cache = index;
    goto L_08C639A8;

L_08C644B0:
    if (static_cast<s32>(signed_byte(rt, facet + 0x11u)) == static_cast<s32>(b_work) &&
        flag_28 == 0u) {  // 08C64758: the facet's separator starts the fractional part
        count_b = count_a;
        flag_28 = 1u;
        count_a = 0u;
        goto L_08C63DB4;
    }
    if (rt.memory().load8(facet + 0x10u) == 0u) goto L_08C640E0;  // 08C644C0
    if (static_cast<s32>(signed_byte(rt, facet + 0x12u)) != static_cast<s32>(b_work)) {
        goto L_08C640E0;  // 08C644C8
    }
    if (flag_28 != 0u) goto L_08C640E0;  // 08C644D4
    if (count_a == 0u) {                 // 08C64A8C
        consumed = 0u;
        flag_28 = 0u;
        a_cache = a_work;
        b_cache = index;
        goto L_08C639A8;
    }
    append_byte(rt, ctx, str_a, count_a & 0xFFu);  // 08C644E4
    count_a = 0u;
    flag_28 = 0u;
    goto L_08C63DB4;

    // --- the shared "position done" tail (08C63DF4) ------------------------------------------
L_08C63DF4:
    b_work = a_cache;  // 08C63DF8, the beq's delay
    if (position == 3u) goto L_08C639A8;
    a_cache = kNoChar;
L_08C63E04:
    if (a_object == 0u) {  // 08C6423C
        a_work = b_work;
        b_work = kNoChar;
        goto L_08C63E18;
    }
    if (b_work == a_cache) {  // 08C642A4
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
L_08C63E18:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == a_cache) {  // 08C64550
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
    // 08C63E28
    value = value + 1u;
    if (b_work != a_cache) {  // 08C64134: v0 = (value ended)
        if (value >= 1u) {
            a_cache = a_work;
            goto L_08C639A8;
        }
        b_work = a_work;
        goto L_08C64140;
    }
    b_work = a_work;  // 08C63E38, the delay slot
    if (value >= 1u) goto L_08C64140;
    a_cache = a_work;
    goto L_08C639A8;

L_08C64140:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (a_work == a_cache) {  // 08C64608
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
        if ((char_class(rt, ctype, static_cast<u32>(character)) & 0x08u) == 0u) {  // 08C64150
            a_cache = b_work;
            goto L_08C639A8;
        }
    }
    if (a_object == 0u) {  // 08C64170
        a_work = b_work;
        b_work = kNoChar;
        goto L_08C63E18;
    }
    skip(rt, ctx, a_object);  // 08C64178
    b_work = kNoChar;
    goto L_08C63E04;

    // --- case 2's character-set skip (08C6402C) ---------------------------------------------
L_08C64004:
    if (flag_38 != 0u) {
        set_length = word(rt, facet + 0x18u);
        goto L_08C6402C;
    }
    if (byte0 == 3) {
        set_length = word(rt, facet + 0x18u);
        goto L_08C6402C;
    }
    if (byte2 != static_cast<s32>(position)) {
        consumed = 1u;
        goto L_08C639A8;
    }
L_08C64028:
    set_length = word(rt, facet + 0x18u);
L_08C6402C:
    put(rt, frame.at(0x20u), set_length);  // sw a2, 0x20(sp)
    b_work = a_cache;
    index = 0u;
    a_cache = kNoChar;
L_08C6403C:
    if (a_object == 0u) {  // 08C6444C
        a_work = b_work;   // 08C64040, the beqz's delay
        b_work = kNoChar;
        goto L_08C64050;
    }
    if (b_work == a_cache) {  // 08C642CC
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
L_08C64050:
    if (b_object == 0u) {
        value = kNoChar;
    } else if (b_cache == a_cache) {  // 08C64484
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
L_08C64060:
    value = value + 1u;
    if (b_work != a_cache) {  // 08C64198
        if (value < 1u) goto L_08C64078;
        if (index != word(rt, frame.at(0x20u))) goto L_08C6410C;
        a_cache = a_work;
        consumed = 1u;
        goto L_08C639A8;
    }
    if (value == 0u) goto L_08C64104;  // 08C6406C: both ended
L_08C64078:
    b_work = a_work;  // 08C64080, the beqz's delay slot
    if (index >= word(rt, frame.at(0x20u))) goto L_08C64100;  // 08C6407C
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (a_work == a_cache) {  // 08C645DC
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
        if (static_cast<s32>(expected) != character) {  // 08C64100
            a_work = b_work;
            goto L_08C64100;
        }
        a_work = b_work;
    }
    // 08C640A4: the character matched the set, skip it and go on
    if (a_object != 0u) {
        skip(rt, ctx, a_object);
        b_work = kNoChar;
    }
    ++index;
    goto L_08C6403C;

L_08C64100:
    if (index == word(rt, frame.at(0x20u))) {
        a_cache = a_work;
        consumed = 1u;
        goto L_08C639A8;
    }
L_08C6410C:
    if (index != 0u) {
        a_cache = a_work;
        consumed = 0u;
        goto L_08C639A8;
    }
    if ((word(rt, context() + 0xCu) & 0x200u) == 0u) {
        a_cache = a_work;
        consumed = 1u;
        goto L_08C639A8;
    }
    a_cache = a_work;
    consumed = 0u;
    goto L_08C639A8;

L_08C64104:
    if (index == word(rt, frame.at(0x20u))) {
        a_cache = a_work;
        consumed = 1u;
        goto L_08C639A8;
    }
    goto L_08C6410C;

    // --- case 3's marker checks (08C63E98) ---------------------------------------------------
L_08C63E98:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (b_work == kNoChar) {  // 08C64778
                value = fetch(rt, ctx, a_object);
                b_work = value;
                if (value != kNoChar) character = static_cast<std::int8_t>(value);
                else a_object = 0u;
            } else {
                character = static_cast<std::int8_t>(b_work);
            }
        }
        expected = static_cast<u32>(signed_byte(rt, word(rt, facet + 0x1Cu)));
        a_work = b_cache;  // 08C63EB8, the beq's delay
        if (static_cast<s32>(expected) != character) goto L_08C63EBC;
    }
    {  // 08C64634: the facet's first marker character matched
        set_count = word(rt, facet + 0x20u);
        a_cache = b_work;
        consumed = 1u;
        if (a_object != 0u) {
            skip(rt, ctx, a_object);
            a_cache = kNoChar;
        }
        goto L_08C639A8;
    }

L_08C63EBC:
    if (word(rt, facet + 0x28u) == 0u) {
        value = word(rt, facet + 0x20u);
        goto L_08C63F34;
    }
    a_cache = b_work;  // 08C63ECC, the delay slot
    if (a_object == 0u) {  // 08C64854
        b_work = kNoChar;
    } else if (b_work == kNoChar) {  // 08C64704
        b_work = fetch(rt, ctx, a_object);
        if (b_work != kNoChar) {
            a_cache = b_work;
        } else {
            a_object = 0u;
            a_cache = kNoChar;
        }
    }
    if (b_object == 0u) {  // 08C63EE0
        value = kNoChar;
    } else if (b_cache == kNoChar) {  // 08C64730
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
    value = value + 1u;  // 08C63EF4
    {
        const bool ended = value < 1u;
        const bool equal = b_work == kNoChar;
        b_work = a_cache;  // the delay slots at 08C63F08 / 08C64478
        if (equal) {
            if (ended) goto L_08C63F30;
        } else if (!ended) {
            value = word(rt, facet + 0x20u);
            goto L_08C63F34;
        }
    }
    {  // 08C63F0C
        s32 character = -1;
        if (a_object != 0u) {
            if (a_cache == kNoChar) {  // 08C647A8
                a_cache = fetch(rt, ctx, a_object);
                if (a_cache != kNoChar) character = static_cast<std::int8_t>(a_cache);
                else a_object = 0u;
            } else {
                character = static_cast<std::int8_t>(a_cache);
            }
        }
        expected = static_cast<u32>(signed_byte(rt, word(rt, facet + 0x24u)));
        b_work = a_cache;  // 08C63F2C, the delay slot
        if (static_cast<s32>(expected) != character) goto L_08C63F30;
    }
    {  // 08C64674: the facet's second marker character matched
        set_count = word(rt, facet + 0x28u);
        if (a_object != 0u) {
            skip(rt, ctx, a_object);
            a_cache = kNoChar;
        }
        b_cache = a_work;
        flag_40 = 1u;
        consumed = 1u;
        goto L_08C639A8;
    }

L_08C63F30:
    value = word(rt, facet + 0x20u);
L_08C63F34:
    if (value != 0u && word(rt, facet + 0x28u) == 0u) {  // 08C641CC
        flag_40 = 1u;
        a_cache = b_work;
        b_cache = a_work;
        consumed = 1u;
        goto L_08C639A8;
    }
    a_cache = b_work;  // 08C63F40 / 08C64454
    b_cache = a_work;
    consumed = flag_38 == 0u ? 1u : 0u;
    goto L_08C639A8;

    // --- case 1's whitespace check (08C63F9C) -----------------------------------------------
L_08C63F9C:
    {
        s32 character = -1;
        if (a_object != 0u) {
            if (b_work == kNoChar) {  // 08C6485C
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
        if ((char_class(rt, ctype, static_cast<u32>(character)) & 0x08u) == 0u) {  // 08C63FC8
            a_cache = b_work;
            consumed = 0u;
            goto L_08C63DF4;
        }
        consumed = 1u;
        if (a_object != 0u) {
            skip(rt, ctx, a_object);
            a_cache = kNoChar;
        }
    }
    goto L_08C63DF4;

    // --- the final tail (08C639E0) -----------------------------------------------------------
L_08C639E0:
    ctx.gpr[6] = status();  // 08C639E0: lw a2, 0x5C(sp)
    put(rt, status(), word(rt, status()) | 4u);
L_08C639F0:
    a_cache = kNoChar;  // 08C639F4, the beqz's delay
    if (a_object == 0u) goto L_08C63A04;
    a_cache = a_work;
    if (a_work != kNoChar) goto L_08C63A04;
    a_cache = fetch(rt, ctx, a_object);  // 08C6439C
    if (a_cache != kNoChar) {
        a_work = a_cache;
    } else {
        a_object = 0u;
        a_work = kNoChar;
    }
L_08C63A04:
    if (b_object == 0u) {
        b_work = kNoChar;
    } else if (b_work == kNoChar) {  // 08C64360
        b_work = fetch(rt, ctx, b_object);
        if (b_work == kNoChar) b_object = 0u;
    }
L_08C63A18:
    value = b_work + 1u;
    if (a_cache == kNoChar) {  // 08C63A90: the bit is set when both ended
        if (value < 1u) {
            ctx.gpr[7] = status();  // 08C63A98: lw a3, 0x5C(sp)
            put(rt, status(), word(rt, status()) | 2u);
        }
        goto L_08C63A30;
    }
    ctx.gpr[7] = status();  // 08C63A2C, the beqz's delay slot
    if (value >= 1u) put(rt, status(), word(rt, status()) | 2u);  // 08C63A9C
L_08C63A30:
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
} // namespace big_08C637BC
} // namespace gt::game

// v0 = the updated input object, v1 = its char: the caller stores both (08C64BB4), so the pair is compared.
GT_DECOMP(0x08C637BCu, gt::game::big_08C637BC::func_08C637BC, gt::ReturnKind::DoubleWord);
