// Batch main-316: libstdc++'s integer parser behind `istream >> value`, not game code. `tools.disasm 08C699FC` is
// std::num_get<char>::_M_extract_int<long> (bits/locale_facets.tcc): it walks the input iterator, reads the
// numpunct<char> cache (decimal point, thousands separator, grouping string, the _S_atoms_in table), accumulates
// digits in the base the stream's fmtflags select, checks the thousands-grouping against the locale's canonical
// one and stores the value through the caller's reference. Structured C below; every offset is the one the
// disassembly reads.
//
// Audits: frame_audit 0 wrong (0x90-byte frame, the local string at sp+4); literal_check 0 missing; arg_reads 0.
// tools.sp_loads lists one line, `08C69B30: lw $fp, 0x30($sp)`, which is not a saved callee register: sp+0x30 is
// the original's own `int __base` slot (stored at 08C69A90 / 08C69AB4), reloaded into $fp for `__len` here and
// modelled by the `base` local. sp+0x30..sp+0x40 are dead locals the harness ignores.
// a0 (the facet's `this`) is never read: the first call gets the numpunct facet id instead.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C699FC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ios_base's iostate bits and the basefield mask (dec | hex | oct), as the flags word at +0xC is masked in the asm.
inline constexpr u32 kFailBit = 4u;
inline constexpr u32 kEofBit = 2u;
inline constexpr u32 kBaseField = 0x4Au;
inline constexpr u32 kOct = 0x40u;
inline constexpr u32 kHex = 8u;
// numpunct<char>::id, the facet id the cache lookup keys on (the .bss id object passed to locale::id::_M_id()).
inline constexpr u32 kNumPunctId = 0x08D77484u;
// basic_string<char>'s shared empty _Rep; its _M_refdata() is 12 bytes into it.
inline constexpr u32 kEmptyRep = 0x08D77498u;
// __numpunct_cache<char>'s vtable and the length of __num_base::_S_atoms_in ('-', '+', 'x', 'X', then the digits).
inline constexpr u32 kCacheVtable = 0x08CDBAD8u;
inline constexpr u32 kHexDigitCount = 0x16u;

// istreambuf_iterator<char>: the streambuf and the cached character (-1 = eof, "fetch it again"), the two words the
// function's a1 / a2 arguments point at and the pair it returns in v0 / v1.
struct Iterator {
    u32 sbuf;
    s32 c;
};

// basic_streambuf<char>: _M_in_cur at +8, _M_in_end at +0xC. The two slow paths of sgetc() / sbumpc() are the
// virtuals at vtable +0x24 (answer the character, do not advance) and +0x28 (advance), both taking `this`.
u32 streambuf_peek(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 current = word(rt, buffer + 8u);
    if (current < word(rt, buffer + 0xCu)) return rt.memory().load8(current);
    return call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x24u), {buffer});
}
void streambuf_advance(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 current = word(rt, buffer + 8u);
    if (current < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, current + 1u);
        return;
    }
    call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x28u), {buffer});
}

// istreambuf_iterator::_M_get(): the cached character, else the streambuf's; an eof answer nulls the streambuf.
u32 iterator_get(Runtime &rt, AllegrexContext &ctx, Iterator &it) {
    if (it.sbuf == 0u) return 0xFFFFFFFFu;
    if (it.c != -1) return static_cast<u32>(it.c);
    const u32 fetched = streambuf_peek(rt, ctx, it.sbuf);
    if (fetched != 0xFFFFFFFFu) it.c = static_cast<s32>(fetched);
    else it.sbuf = 0u;
    return fetched;
}
bool iterator_at_eof(Runtime &rt, AllegrexContext &ctx, Iterator &it) {
    return iterator_get(rt, ctx, it) == 0xFFFFFFFFu;
}
// operator== on two istreambuf_iterators: both at eof or neither (istreambuf_iterator::equal()).
bool iterators_equal(Runtime &rt, AllegrexContext &ctx, Iterator &left, Iterator &right) {
    const bool left_eof = iterator_at_eof(rt, ctx, left);
    const bool right_eof = iterator_at_eof(rt, ctx, right);
    return (left_eof && right_eof) || (!left_eof && !right_eof);
}
// to_char_type(_M_get()): the character, sign-extended as the `seb` of every comparison in the asm.
s32 iterator_char(Runtime &rt, AllegrexContext &ctx, Iterator &it) {
    return static_cast<s32>(static_cast<std::int8_t>(static_cast<u8>(iterator_get(rt, ctx, it) & 0xFFu)));
}

// `if (++__beg != __end) __c = *__beg; else __testeof = true;` — answers __testeof.
bool advance(Runtime &rt, AllegrexContext &ctx, Iterator &beg, Iterator &end, s32 &c) {
    if (beg.sbuf != 0u) {
        streambuf_advance(rt, ctx, beg.sbuf);
        beg.c = -1;
    }
    if (!iterators_equal(rt, ctx, beg, end)) {
        c = iterator_char(rt, ctx, beg);
        return false;
    }
    return true;
}

// __numpunct_cache<char>: the byte at +0x10 says whether grouping is used, the signed chars at +0x24 / +0x25 are
// the decimal point and the thousands separator, +0x4A starts __num_base::_S_atoms_in.
bool use_grouping(Runtime &rt, u32 cache) { return rt.memory().load8(cache + 0x10u) != 0u; }
s32 signed_char_at(Runtime &rt, u32 at) { return static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(at))); }
s32 decimal_point(Runtime &rt, u32 cache) { return signed_char_at(rt, cache + 0x24u); }
s32 thousands_sep(Runtime &rt, u32 cache) { return signed_char_at(rt, cache + 0x25u); }

// The local __found_grouping: a libstdc++ 3.x copy-on-write basic_string<char>. Its only member is the data
// pointer; the _Rep in front of it holds the length at -12, the capacity at -8 and the refcount at -4.
u32 string_data(Runtime &rt, u32 slot) { return word(rt, slot); }
u32 string_size(Runtime &rt, u32 slot) { return word(rt, string_data(rt, slot) - 12u); }

// push_back(): grow (or unshare) through 0x08C75840 when the capacity is short or the rep is shared, then append
// the character and the terminating nul (the byte of 0x08CDBE28, which holds 0).
void string_push_back(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 value) {
    u32 data = string_data(rt, slot);
    u32 size = word(rt, data - 12u);
    const u32 wanted = size + 1u;
    if (word(rt, data - 8u) < wanted || static_cast<s32>(word(rt, data - 4u)) > 0) {
        call(rt, ctx, 0x08C75840u, {slot, wanted});
        data = string_data(rt, slot);
        size = word(rt, data - 12u);
    }
    rt.memory().store8(data + size, static_cast<u8>(value));
    put(rt, data - 4u, 0u);
    put(rt, data - 12u, wanted);
    rt.memory().store8(data + wanted, rt.memory().load8(0x08CDBE28u));
}

// ~basic_string(): drop the reference, and free the block when this was the last one; the shared empty rep is
// never touched. The destructor's free call gets the caller's sp as its second argument, as in the asm.
void string_release(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 data = string_data(rt, slot);
    if (data - 12u == kEmptyRep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08C74884u, {data - 12u, ctx.gpr[29]});
}

} // namespace
} // namespace big_08C699FC
} // namespace gt::game

#define BIG316(address, name, kind) GT_DECOMP(address, gt::game::big_08C699FC::name, gt::ReturnKind::kind)
