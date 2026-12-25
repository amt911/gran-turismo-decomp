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

// 0x08C699FC (a0 = this, unused; a1 = &begin iterator, a2 = &end iterator, a3 = &ios_base, t0 = &iostate,
// t1 = &value): the facet's integer extraction. Returns the iterator in v0 (streambuf) and v1 (cached character).
void func_08C699FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 string_slot = frame.at(4u);  // string __found_grouping
    const u32 io = ctx.gpr[7];
    Iterator beg{word(rt, ctx.gpr[5]), static_cast<s32>(word(rt, ctx.gpr[5] + 4u))};
    Iterator end{word(rt, ctx.gpr[6]), static_cast<s32>(word(rt, ctx.gpr[6] + 4u))};
    const u32 err_slot = ctx.gpr[8];
    const u32 value_slot = ctx.gpr[9];

    // __use_cache<__numpunct_cache<char> >( __io._M_getloc() ): the facet's cache, built and installed on first use.
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {kNumPunctId});
    const u32 implementation = word(rt, io + 0x6Cu);                    // locale::_Impl of __io._M_ios_locale
    const u32 cache_slot = word(rt, implementation + 0xCu) + index * 4u;  // _M_caches[index]
    u32 cache = word(rt, cache_slot);
    if (cache == 0u) {
        cache = call(rt, ctx, 0x08B62344u, {0x68u});                    // operator new(sizeof(cache))
        put(rt, cache, kCacheVtable);
        put(rt, cache + 4u, 0u);
        put(rt, cache + 8u, 0u);
        put(rt, cache + 0xCu, 0u);
        rt.memory().store8(cache + 0x10u, 0u);
        put(rt, cache + 0x14u, 0u);
        put(rt, cache + 0x18u, 0u);
        put(rt, cache + 0x1Cu, 0u);
        put(rt, cache + 0x20u, 0u);
        rt.memory().store8(cache + 0x24u, 0u);
        rt.memory().store8(cache + 0x25u, 0u);
        rt.memory().store8(cache + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {cache, io + 0x6Cu});                // cache->_M_cache(locale const&)
        call(rt, ctx, 0x08B5C2F8u, {implementation, cache, index});     // _M_impl->_M_install_cache(cache, index)
        cache = word(rt, cache_slot);
    }
    const u32 atoms = cache + 0x4Au;       // _M_atoms_in: [0] '-', [1] '+', [2] 'x', [3] 'X', [4] '0', digits...
    const u32 digits = atoms + 4u;         // __lit_zero = __lit + __num_base::_S_izero

    // __basefield = __io.flags() & ios_base::basefield; __base = oct ? 8 : (hex ? 16 : 10).
    const u32 basefield = word(rt, io + 0xCu) & kBaseField;
    s32 base = basefield == kOct ? 8 : (basefield == kHex ? 16 : 10);

    // bool __testeof = __beg == __end;
    bool testeof = iterators_equal(rt, ctx, beg, end);
    s32 c = 0;                             // char_type __c = char_type()
    bool negative = false;

    // The optional sign, which a thousands separator or a decimal point in that position takes back.
    if (!testeof) {
        c = iterator_char(rt, ctx, beg);
        negative = c == signed_char_at(rt, atoms);
        if ((negative || c == signed_char_at(rt, atoms + 1u)) && !(use_grouping(rt, cache) && c == thousands_sep(rt, cache)) &&
            c != decimal_point(rt, cache)) {
            testeof = advance(rt, ctx, beg, end, c);
        }
    }

    // Leading zeros, and the `0x` / `0X` prefix that picks base 16 when the stream names no base.
    bool found_zero = false;
    while (!testeof) {
        if ((use_grouping(rt, cache) && c == thousands_sep(rt, cache)) || c == decimal_point(rt, cache)) break;
        if (c == signed_char_at(rt, digits) && (!found_zero || base == 10)) {
            found_zero = true;
        } else if (found_zero) {
            if (c == signed_char_at(rt, atoms + 2u) || c == signed_char_at(rt, atoms + 3u)) {
                if (basefield == 0u) base = 16;
                if (base == 16) found_zero = false;
                else break;
            } else {
                if (basefield == 0u) base = 8;
                break;
            }
        } else {
            break;
        }
        if (advance(rt, ctx, beg, end, c)) {
            testeof = true;
            break;
        }
        if (!found_zero) break;
    }

    // The digits: __found_grouping collects the separator positions, __result accumulates with an overflow guard.
    const u32 length = base == 16 ? kHexDigitCount : static_cast<u32>(base);  // how many atoms are digits
    put(rt, string_slot, kEmptyRep + 0xCu);                               // __found_grouping = "" (shared empty rep)
    if (use_grouping(rt, cache)) call(rt, ctx, 0x08C75840u, {string_slot, 0x20u});  // __found_grouping.reserve(32)
    s32 sep_pos = 0;
    bool overflow = false;
    const u32 max = negative ? 0x80000000u : 0x7FFFFFFFu;                 // -min() or max() of the signed type
    const u32 smax = max / static_cast<u32>(base);
    u32 result = 0;
    while (!testeof) {
        if (use_grouping(rt, cache) && c == thousands_sep(rt, cache)) {
            if (sep_pos != 0) {
                string_push_back(rt, ctx, string_slot, static_cast<u32>(sep_pos));
                sep_pos = 0;
            } else {
                put(rt, err_slot, word(rt, err_slot) | kFailBit);
                break;
            }
        } else if (c == decimal_point(rt, cache)) {
            break;
        } else {
            const u32 found = call(rt, ctx, 0x08B79998u, {digits, static_cast<u32>(c), length});  // traits::find
            if (found == 0u) break;
            s32 digit = static_cast<s32>(found - digits);
            if (digit > 15) digit -= 6;                                  // 'a'-'f' / 'A'-'F' come after '9'
            if (result > smax) {
                overflow = true;
            } else {
                result *= static_cast<u32>(base);
                overflow = overflow || result > max - static_cast<u32>(digit);
                result += static_cast<u32>(digit);
                ++sep_pos;
            }
        }
        testeof = advance(rt, ctx, beg, end, c);
    }

    // The thousands grouping has to match the locale's canonical one, or the parse fails.
    if (string_size(rt, string_slot) != 0u) {
        string_push_back(rt, ctx, string_slot, static_cast<u32>(sep_pos));
        if (call(rt, ctx, 0x08B60568u, {word(rt, cache + 8u), word(rt, cache + 0xCu), string_slot}) == 0u)
            put(rt, err_slot, word(rt, err_slot) | kFailBit);
    }

    // __v = __negative ? -__result : __result, unless nothing valid was read (failbit).
    if ((word(rt, err_slot) & kFailBit) != 0u || overflow ||
        (sep_pos == 0 && !found_zero && string_size(rt, string_slot) == 0u)) {
        put(rt, err_slot, word(rt, err_slot) | kFailBit);
    } else {
        put(rt, value_slot, negative ? 0u - result : result);
    }

    if (testeof) put(rt, err_slot, word(rt, err_slot) | kEofBit);
    string_release(rt, ctx, string_slot);
    ctx.gpr[2] = beg.sbuf;
    ctx.gpr[3] = static_cast<u32>(beg.c);
}

} // namespace
} // namespace big_08C699FC
} // namespace gt::game

#define BIG316(address, name, kind) GT_DECOMP(address, gt::game::big_08C699FC::name, gt::ReturnKind::kind)
BIG316(0x08C699FCu, func_08C699FC, DoubleWord);
