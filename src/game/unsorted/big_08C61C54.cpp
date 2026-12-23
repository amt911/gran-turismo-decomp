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

} // namespace
} // namespace big_08C61C54
} // namespace gt::game

// v0 = the updated input object, v1 = its char: the caller stores both (08C64BB4), so the pair is compared.
