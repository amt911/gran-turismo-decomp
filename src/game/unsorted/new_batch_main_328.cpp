// New batch 328 (main session): func_08C6AC7C, the third copy of the library's integer reader -- the
// 16-bit (`unsigned short`) instance of
// `std::num_get<char, std::istreambuf_iterator<char> >::_M_extract_int<unsigned short>`
// (a statically linked piece of the C++ library, not game code).
//
// It shares its body with the two copies drafted in new_batch_main_314 (0x08C6B8FC / 0x08C6C56C, the
// `unsigned 32-bit` instance): tools.disasm shows the same instruction sequence block for block, with
// every branch target shifted by the instructions the 16-bit form adds, and exactly these four
// differences, so this file is the 314 model re-typed for 16-bit arithmetic:
//   - the accumulate limit is 0xFFFF, not 0xFFFFFFFF: `ori $v0, $zero, 0xFFFF; div; andi $v0, 0xFFFF`
//     at 0x08C6ADD4..0x08C6ADF4 (a signed `div`; both operands are positive, so the value is the same);
//   - the digit fold is 16-bit: `mult` then `andi 0xFFFF`, the sum masked back to 16 bits, and the
//     overflow test `(0xFFFF - digit) < product` (a signed `slt` of two non-negative values);
//   - the result goes out as a halfword: `sh $a1, 0x0($v1)` at 0x08C6B0D0 (the 32-bit copies `sw`);
//   - one extra frame word (the base moves from 0x2C to 0x30, the limit gets its own 0x20) -- the only
//     frame slot this model reads back is the base (0x08C6ADB4 `lw $fp, 0x30($sp)`), see tools.sp_loads.
//
// What the asm shows (as in the 314 file): `func_08B5C2B0(0x08D77484)` is the facet-id lookup
// (`numpunct<char>::id`), `word(a3 + 0x6C)` the locale's `_Impl` and `word(impl + 0xC)` its cache array.
// A null slot gets a fresh 0x68-byte cache: vtable 0x08CDBAD8, the fields zeroed, filled by
// 0x08C661C4(locale) and installed by 0x08B5C2F8(cache, index), then the slot is read again.
// That cache is `__numpunct_cache<char>`: +8/+0xC `_M_grouping` and its size, +0x10 `_M_use_grouping`,
// +0x24 `_M_decimal_point`, +0x25 `_M_thousands_sep`, +0x4A `_M_atoms_in`
// ("-+xX0123456789abcdefABCDEF", 26 chars: +4 is '0', +2 'x', +3 'X', +1 '+', +22 the end used as the hex
// digit count) and +0x64 `_M_allocated`.
// `word(a3 + 0xC) & 0x4A` is the stream's basefield (dec 2, hex 8, oct 0x40); 0x08B79998 is
// `char_traits::find` over the atoms, 0x08B60568 is `std::__verify_grouping`; the COW string at sp+4
// collects one `(char)__sep_pos` per group, grown by 0x08C75840 and released through 0x08B60804 /
// 0x08C74884. The iostate gets failbit 4 and eofbit 2; the returned pair is the advanced `__beg`
// iterator {_M_sbuf, _M_c} -- a 2-word istreambuf_iterator in this build, so v0/v1 carry it
// (ReturnKind::DoubleWord). Arguments: a1/a2 point at the caller's __beg/__end, a3 at the stream object
// (only +0xC flags and +0x6C locale are read), t0 at the iostate, t1 at the 16-bit result; a0 is dead
// (the first instruction pair overwrites it with the facet-id constant).
// The iterator is walked exactly as the asm does it, including libstdc++ 4.0's `equal()`: it asks both
// sides' `_M_at_eof()` (each of which reads and caches through `_M_get()`) and answers true when both
// are at eof *or* when neither is. s7 is reused by the compiler as the leading-zero flag in the prefix
// stage and as the eof sentinel (0xFFFFFFFF) in the digit loop; both are modelled as named locals.
//
// A draft batch, not yet verified by the differential gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_328 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The guest's std::istreambuf_iterator<char>: the streambuf pointer and the cached int_type character,
// 0xFFFFFFFF while nothing was read yet and after end of stream (asm: the two-word `lw` pairs, every
// `lbu`/`sgetc` below feeds the second word).
struct Iterator {
    u32 stream;
    u32 character;
};

// basic_streambuf as the iterator reads it: +8/+0xC are `_M_in_cur` / `_M_in_end` and +0 is the vtable,
// whose slot 0x24 answers `sgetc()` on an empty buffer and slot 0x28 `sbumpc()` (asm 0x08C6B6A0 calls
// 0x24, 0x08C6B688 calls 0x28).
constexpr u32 kInCur = 0x08u;
constexpr u32 kInEnd = 0x0Cu;
constexpr u32 kUnderflow = 0x24u;
constexpr u32 kUflow = 0x28u;

// std::__numpunct_cache<char>, the cache 0x08C661C4 fills (see the header comment for the offsets).
constexpr u32 kGrouping = 0x08u;
constexpr u32 kGroupingSize = 0x0Cu;
constexpr u32 kUseGrouping = 0x10u;
constexpr u32 kDecimalPoint = 0x24u;
constexpr u32 kThousandsSep = 0x25u;
constexpr u32 kAtomsIn = 0x4Au;
constexpr u32 kCacheVtable = 0x08CDBAD8u;
constexpr u32 kCacheSize = 0x68u;
constexpr u32 kNumpunctId = 0x08D77484u;

// The COW string representation this build uses: the object holds the character pointer and the header
// sits in front of it -- length at -0xC, capacity at -8, reference count at -4.
constexpr u32 kLengthOffset = 0x0Cu;
constexpr u32 kCapacityOffset = 0x08u;
constexpr u32 kRefcountOffset = 0x04u;
constexpr u32 kEmptyRep = 0x08D77498u;
constexpr u32 kEmptyData = kEmptyRep + kLengthOffset;  // 0x08D774A4
constexpr u32 kTerminal = 0x08CDBE28u;                 // the byte `_M_set_length` writes past the end

// The ios_base flags and iostate bits the asm names: 0x4A is `basefield`, 0x40 oct, 8 hex; 4 is failbit
// and 2 eofbit (`ori $v1, $v1, 0x4` / `ori $v1, $v0, 0x2`).
constexpr u32 kBasefieldMask = 0x4Au;
constexpr u32 kOct = 0x40u;
constexpr u32 kHex = 0x08u;
constexpr u32 kFailbit = 0x04u;
constexpr u32 kEofbit = 0x02u;
constexpr u32 kEof = 0xFFFFFFFFu;

// The 16-bit accumulate limit of this instance (asm `ori $v0, $zero, 0xFFFF`) and the widest item the
// atoms table holds past the base's own digits ('A'-'F' become 10-15, hence the -6 below).
constexpr u32 kMax = 0xFFFFu;
constexpr u32 kLastLetterDigit = 15u;

// The character a read answers, as the asm compares it: the byte sign-extended (`seb $a1, $s4`), so a
// 0xFF byte and end of stream both compare as -1.
s32 character_of(u32 read) { return static_cast<s8>(static_cast<u8>(read)); }
s32 signed_char_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }

// `*__beg`: istreambuf_iterator::_M_get(). Reads the cached character, else asks the streambuf (sgetc)
// and caches the answer; end of stream clears the streambuf pointer (asm 0x08C6B6A0 and its copies).
u32 iterator_get(Runtime &rt, AllegrexContext &ctx, Iterator &iterator) {
    if (iterator.stream == 0u) return kEof;
    if (iterator.character != kEof) return iterator.character;
    const u32 cur = word(rt, iterator.stream + kInCur);
    const u32 stop = word(rt, iterator.stream + kInEnd);
    u32 read;
    if (cur < stop) {
        read = rt.memory().load8(cur);
    } else {
        const u32 target = word(rt, word(rt, iterator.stream) + kUnderflow);
        read = call_indirect(rt, ctx, target, {iterator.stream});
    }
    if (read == kEof) {
        iterator.stream = 0u;
        return kEof;
    }
    iterator.character = read;
    return read;
}

// iterator::_M_at_eof(): `_M_get() == eof`, with the read and the cache update that implies.
bool iterator_at_eof(Runtime &rt, AllegrexContext &ctx, Iterator &iterator) {
    return iterator_get(rt, ctx, iterator) == kEof;
}

// `++__beg`: operator++() -- `sbumpc()` (a full buffer only moves _M_in_cur; the character it returns is
// dropped) and then the cached character is forgotten (asm 0x08C6B140, 0x08C6B318, 0x08C6B3AC).
void iterator_incr(Runtime &rt, AllegrexContext &ctx, Iterator &iterator) {
    if (iterator.stream == 0u) return;
    const u32 cur = word(rt, iterator.stream + kInCur);
    const u32 stop = word(rt, iterator.stream + kInEnd);
    if (cur < stop) {
        put(rt, iterator.stream + kInCur, cur + 1u);
    } else {
        const u32 target = word(rt, word(rt, iterator.stream) + kUflow);
        (void)call_indirect(rt, ctx, target, {iterator.stream});
    }
    iterator.character = kEof;
}

// `__beg == __end`: equal() asks both sides' _M_at_eof(), left one first.
bool iterator_equal(Runtime &rt, AllegrexContext &ctx, Iterator &left, Iterator &right) {
    const bool left_eof = iterator_at_eof(rt, ctx, left);
    const bool right_eof = iterator_at_eof(rt, ctx, right);
    return left_eof == right_eof;
}

u32 string_size(Runtime &rt, u32 string) { return word(rt, word(rt, string) - kLengthOffset); }

// `__found_grouping += (char)__n`: basic_string::push_back with _M_set_length, as inlined at
// 0x08C6B1E4 and 0x08C6AE0C -- a buffer that is too small or shared is reallocated through 0x08C75840
// first, the character goes at size(), the reference count drops to 0 (the buffer is unshared) and a
// terminator follows the new end.
void string_append(Runtime &rt, AllegrexContext &ctx, u32 string, u32 character) {
    u32 data = word(rt, string);
    const u32 size = word(rt, data - kLengthOffset);
    const u32 capacity = word(rt, data - kCapacityOffset);
    const bool shared = static_cast<s32>(word(rt, data - kRefcountOffset)) > 0;
    if (capacity < size + 1u || shared) {
        call(rt, ctx, 0x08C75840u, {string, size + 1u});
        data = word(rt, string);
    }
    const u32 length = word(rt, data - kLengthOffset);  // reloaded after the grow, as the asm does
    rt.memory().store8(data + length, static_cast<u8>(character));
    put(rt, data - kRefcountOffset, 0u);
    put(rt, data - kLengthOffset, size + 1u);
    rt.memory().store8(data + size + 1u, rt.memory().load8(kTerminal));
}

// `~basic_string()` as the epilogue inlines it (asm 0x08C6B660): the shared empty representation is left
// alone, any other buffer loses a reference and is deleted at zero.
void string_destroy(Runtime &rt, AllegrexContext &ctx, u32 string, u32 frame) {
    const u32 data = word(rt, string);
    if (data - kLengthOffset == kEmptyRep) return;
    const s32 left = static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - kRefcountOffset, kEof}));
    if (left <= 0) call(rt, ctx, 0x08C74884u, {data - kLengthOffset, frame});
}

// `__use_cache<__numpunct_cache<char> >()(locale)`: the cache array slot of the numpunct id, built and
// installed on first use (asm 0x08C6ACD0-0x08C6ACEC and the creation block at 0x08C6B4DC).
u32 numpunct_cache(Runtime &rt, AllegrexContext &ctx, u32 io) {
    const u32 locale = io + 0x6Cu;
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {kNumpunctId});
    const u32 slot = word(rt, word(rt, locale) + 0x0Cu) + 4u * index;
    if (word(rt, slot) != 0u) return word(rt, slot);
    const u32 cache = call(rt, ctx, 0x08B62344u, {kCacheSize});
    put(rt, cache, kCacheVtable);
    put(rt, cache + 4u, 0u);
    put(rt, cache + kGrouping, 0u);
    put(rt, cache + kGroupingSize, 0u);
    rt.memory().store8(cache + kUseGrouping, 0u);
    put(rt, cache + 0x14u, 0u);
    put(rt, cache + 0x18u, 0u);
    put(rt, cache + 0x1Cu, 0u);
    put(rt, cache + 0x20u, 0u);
    rt.memory().store8(cache + kDecimalPoint, 0u);
    rt.memory().store8(cache + kThousandsSep, 0u);
    rt.memory().store8(cache + 0x64u, 0u);
    call(rt, ctx, 0x08C661C4u, {cache, locale});
    call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), cache, index});
    return word(rt, slot);
}

// The body of 0x08C6AC7C. Branch targets the routes and the synthetic cases may not take have been read
// against the asm by hand: the oct/hex/dec and basefield-0 bases, the '0x' prefix, the grouping
// separator at the first position (failbit), an overflowing value (the 16-bit fold at 0x08C6B24C), a
// 0xFF byte, the end-iterator-never-eof paths, and both sides of `equal()` at every increment.
void extract_unsigned_short(Runtime &rt, AllegrexContext &ctx) {
    Iterator begin{word(rt, ctx.gpr[5]), word(rt, ctx.gpr[5] + 4u)};
    Iterator end{word(rt, ctx.gpr[6]), word(rt, ctx.gpr[6] + 4u)};
    const u32 io = ctx.gpr[7];
    const u32 error = ctx.gpr[8];
    const u32 value = ctx.gpr[9];

    GuestFrame frame(ctx, 0x80u);
    const u32 grouping = frame.at(4u);      // the local `string __found_grouping`
    const u32 base_slot = frame.at(0x30u);  // 0x08C6ADB4 reloads the base from here (tools.sp_loads)

    const u32 cache = numpunct_cache(rt, ctx, io);
    const u32 atoms = cache + kAtomsIn;
    const u32 numbers = atoms + 4u;  // __lit + _S_izero
    const u32 basefield = word(rt, io + 0x0Cu) & kBasefieldMask;
    s32 base = basefield == kOct ? 8 : (basefield == kHex ? 16 : 10);
    put(rt, base_slot, static_cast<u32>(base));
    const bool use_grouping = rt.memory().load8(cache + kUseGrouping) != 0u;
    const s32 decimal_point = signed_char_at(rt, cache + kDecimalPoint);
    const s32 thousands_sep = signed_char_at(rt, cache + kThousandsSep);

    // bool __testeof = __beg == __end;
    bool test_eof = iterator_equal(rt, ctx, begin, end);
    s32 c = 0;
    if (!test_eof) {
        // First the sign: this instantiation is unsigned, so the '-' test folded away and only '+' is
        // compared with __lit[_S_iplus]; not a sign when it also is the separator or the point.
        c = character_of(iterator_get(rt, ctx, begin));
        const bool plus = c == signed_char_at(rt, atoms + 1u);
        if (plus && !(use_grouping && c == thousands_sep) && !(c == decimal_point)) {
            iterator_incr(rt, ctx, begin);
            if (!iterator_equal(rt, ctx, begin, end)) c = character_of(iterator_get(rt, ctx, begin));
            else test_eof = true;
        }
    }

    // Leading zeros decide the base for a stream that does not name one.
    bool found_zero = false;
    while (!test_eof) {
        if ((use_grouping && c == thousands_sep) || c == decimal_point) break;
        if (c == signed_char_at(rt, atoms + 4u) && (!found_zero || base == 10)) {
            found_zero = true;
        } else if (found_zero) {
            if (c == signed_char_at(rt, atoms + 2u) || c == signed_char_at(rt, atoms + 3u)) {
                if (basefield == 0u) {
                    base = 16;
                    put(rt, base_slot, static_cast<u32>(base));
                }
                if (base == 16) found_zero = false;
                else break;
            } else {
                if (basefield == 0u) {
                    base = 8;
                    put(rt, base_slot, static_cast<u32>(base));
                }
                break;
            }
        } else {
            break;
        }
        iterator_incr(rt, ctx, begin);
        if (!iterator_equal(rt, ctx, begin, end)) {
            c = character_of(iterator_get(rt, ctx, begin));
            if (!found_zero) break;
        } else {
            test_eof = true;
        }
    }

    // If not hex, only the base's own digits are valid input. The base is read back from its frame slot
    // here (0x08C6ADB4 `lw $fp, 0x30($sp)`, 0x16 on the hex path): the one `tools.sp_loads` line of the
    // file, modelled as `word(rt, base_slot)`.
    const u32 loaded_base = word(rt, base_slot);
    const u32 digit_count = loaded_base == 16u ? 22u : loaded_base;
    put(rt, grouping, kEmptyData);
    if (use_grouping) call(rt, ctx, 0x08C75840u, {grouping, 32u});
    s32 separator_count = 0;  // __sep_pos
    bool overflow = false;
    // __max / __base in the 16-bit form (asm 0x08C6ADD0: `ori 0xFFFF`, a signed `div`, `andi 0xFFFF`).
    const s32 base_value = static_cast<s32>(word(rt, base_slot));
    const u32 scaled_max = (static_cast<u32>(static_cast<s32>(kMax) / base_value)) & kMax;
    u32 result = 0;

    while (!test_eof) {
        if (use_grouping && c == thousands_sep) {
            // A separator first, or two in a row, is a failure.
            if (separator_count != 0) {
                string_append(rt, ctx, grouping, static_cast<u32>(separator_count));
                separator_count = 0;
            } else {
                put(rt, error, word(rt, error) | kFailbit);
                break;
            }
        } else if (c == decimal_point) {
            break;
        } else {
            const u32 found = call(rt, ctx, 0x08B79998u, {numbers, static_cast<u32>(c), digit_count});
            if (found == 0u) break;  // not a valid input item
            s32 digit = static_cast<s32>(found - numbers);
            if (digit > static_cast<s32>(kLastLetterDigit)) digit -= 6;  // 'A'-'F' follow the lowercase ones
            if (result > scaled_max) overflow = true;
            else {
                // The 16-bit fold (0x08C6B24C): the product and the sum are truncated to 16 bits and the
                // carry out of the sum is the overflow flag.
                const u32 product = (static_cast<u32>(word(rt, base_slot)) * result) & kMax;
                overflow = overflow || (kMax - static_cast<u32>(digit)) < product;
                result = (static_cast<u32>(digit) + product) & kMax;
                ++separator_count;
            }
        }
        iterator_incr(rt, ctx, begin);
        if (!iterator_equal(rt, ctx, begin, end)) c = character_of(iterator_get(rt, ctx, begin));
        else test_eof = true;
    }

    // The grouping found has to match the one the cache holds.
    const u32 grouping_size = string_size(rt, grouping);
    if (grouping_size != 0u) {
        string_append(rt, ctx, grouping, static_cast<u32>(separator_count));
        const u32 verified = call(rt, ctx, 0x08B60568u,
                                  {word(rt, cache + kGrouping), word(rt, cache + kGroupingSize), grouping});
        if (verified == 0u) put(rt, error, word(rt, error) | kFailbit);
    }

    const u32 state = word(rt, error);
    if ((state & kFailbit) != 0u || overflow ||
        !(separator_count != 0 || found_zero || string_size(rt, grouping) != 0u)) {
        put(rt, error, word(rt, error) | kFailbit);
    } else {
        // `sh $a1, 0x0($v1)` at 0x08C6B0CC: this instance's result is a halfword.
        rt.memory().store16(value, static_cast<std::uint16_t>(result));
    }
    if (test_eof) put(rt, error, word(rt, error) | kEofbit);

    string_destroy(rt, ctx, grouping, frame.at(0u));

    ctx.gpr[2] = begin.stream;  // the advanced iterator, returned by value
    ctx.gpr[3] = begin.character;
}

} // namespace

void func_08C6AC7C(Runtime &rt, AllegrexContext &ctx) { extract_unsigned_short(rt, ctx); }

} // namespace new_batch_main_328
} // namespace gt::game

#define NEW328(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_328::name, gt::ReturnKind::kind)
NEW328(0x08C6AC7Cu, func_08C6AC7C, DoubleWord);
