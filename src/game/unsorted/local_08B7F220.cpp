// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kCtype = table_character_classes;      // isspace = bit 3 (0x08), isupper = bit 0 (0x01)
constexpr u32 kBasefix = data_08C97144;    // s16 basefix[17]: {10, 1, 2, ... 16}
constexpr u32 kMbCurMax = data_08CE11F4;
constexpr u32 kStrtol = 0x08B7DD9Cu;     // signed conversion function
constexpr u32 kStrtoul = 0x08B7E314u;    // unsigned conversion function
constexpr u32 kExponentFormat = text_08CB6048;  // "e%ld"

enum class ScanFlow { Next, InputFailure, ReturnCount };

class GuestScanner {
public:
    GuestScanner(Game &game, const Frame &frame, u32 locale, u32 stream, u32 format, u32 arguments)
        : game_(game), stream_(stream), fmt_(format), ap_(arguments), buf_(frame.at(0x10Cu)), ccl_(frame.at(0xCu)),
          mbs_(frame.at(4u)), wc_(frame.at(0u)), scratch_end_(frame.at(0x25Fu)), scratch_last_(frame.at(0x25Eu)) {
        // The variables the original keeps in its frame, where the functions it calls can see them.
        put(game_, wc_ + 0x290u, locale);
        put(game_, wc_ + 0x288u, 0u);
        put(game_, wc_ + 0x284u, 0u);
        put(game_, wc_ + 0x28Cu, 0u);
    }

    u32 run() {
        for (;;) {
            const s32 c = s8_at(game_, fmt_);
            fmt_ += 1u;
            put16(game_, wc_, c & 0xFFFF);
            if (c == 0) break;
            ScanFlow flow;
            if (ctype(static_cast<u32>(c) & 0xFFFFu) & 8u) {
                skip_format_space();
                continue;
            }
            if (c != '%') {
                flow = literal();
            } else {
                flow = conversion();
            }
            if (flow == ScanFlow::InputFailure) return input_failure();
            if (flow == ScanFlow::ReturnCount) return count();
            if (flow == ScanFlow::Next && aborted_) return 0xFFFFFFFFu;
        }
        return count();
    }

private:
    Game &game_;
    u32 stream_, fmt_, ap_;
    u32 buf_, ccl_, mbs_, wc_, scratch_end_, scratch_last_;
    u32 nread_ = 0;
    u32 flags_ = 0, width_ = 0, klass_ = 0;
    u32 start_ = 0;  // s7: nread after the leading white space of this conversion
    bool aborted_ = false;

    u32 locale() { return word(game_, wc_ + 0x290u); }
    u32 base() { return word(game_, wc_ + 0x288u); }
    u32 conversion_function() { return word(game_, wc_ + 0x284u); }
    u32 digits() { return word(game_, wc_ + 0x27Cu); }
    u32 point() { return word(game_, wc_ + 0x280u); }
    u32 exponent_at() { return word(game_, wc_ + 0x278u); }
    void set_digits(u32 value) { put(game_, wc_ + 0x27Cu, value); }
    void set_exponent_at(u32 value) { put(game_, wc_ + 0x278u, value); }
    u32 count() { return word(game_, wc_ + 0x28Cu); }
    void set_count(u32 value) { put(game_, wc_ + 0x28Cu, value); }
    void set_base(u32 value) { put(game_, wc_ + 0x288u, value); }
    bool suppressed() { return (word(game_, wc_ + 0x270u) & 1u) != 0u; }
    u32 wide_dest() { return word(game_, wc_ + 0x274u); }
    u32 ctype(u32 index) { return u8_at(game_, kCtype + index); }
    u32 ptr() { return word(game_, stream_); }
    s32 cnt() { return static_cast<s32>(word(game_, stream_ + 4u)); }
    void set_ptr(u32 v) { put(game_, stream_, v); }
    void set_cnt(s32 v) { put(game_, stream_ + 4u, static_cast<u32>(v)); }
    bool refill() { return refill_read_buffer(game_, stream_) != 0u; }  // true = end of input
    void unget(s32 c) { push_back_character_3(game_, static_cast<u32>(c), stream_); }
    u32 input_failure() {
        if (count() == 0u) set_count(0xFFFFFFFFu);
        return count();
    }

    // 08B7F29C: a white space in the format skips all white space of the input.
    void skip_format_space() {
        for (;;) {
            if (cnt() <= 0 && refill()) break;
            const u32 p = ptr();
            if (!(ctype(u8_at(game_, p)) & 8u)) break;
            nread_ += 1u;
            const s32 left = cnt() - 1;
            set_ptr(p + 1u);
            set_cnt(left);
        }
    }

    // 08B7F334: the format byte before fmt_ must equal the next input byte.
    ScanFlow literal() {
        if (cnt() <= 0 && refill()) return ScanFlow::InputFailure;
        const u32 p = ptr();
        const s32 expected = s8_at(game_, fmt_ - 1u);
        if (u8_at(game_, p) != static_cast<u32>(expected)) return ScanFlow::ReturnCount;
        nread_ += 1u;
        const s32 left = cnt() - 1;
        set_cnt(left);
        set_ptr(p + 1u);
        return ScanFlow::Next;
    }

    // 08B7F39C: after '%': flags, width, length modifiers and the conversion letter.
    ScanFlow conversion() {
        flags_ = 0;
        width_ = 0;
        u32 current = u8_at(game_, fmt_);
        for (;;) {
            const s32 ch = static_cast<s8>(current);
            fmt_ += 1u;
            bool done = false;
            if (static_cast<u32>(ch) < 0x79u) {
                switch (ch) {
                case 0:  // a format that ends inside a conversion
                    set_count(0xFFFFFFFFu);
                    aborted_ = true;
                    return ScanFlow::Next;
                case '%': return literal();
                case '*':
                    flags_ |= 0x10u;
                    current = u8_at(game_, fmt_);
                    continue;
                case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                    width_ = width_ * 10u + static_cast<u32>(ch) - 0x30u;
                    current = u8_at(game_, fmt_);
                    continue;
                case 'h':
                    if (static_cast<s8>(u8_at(game_, fmt_)) == 'h') {
                        fmt_ += 1u;
                        flags_ |= 8u;
                    } else {
                        flags_ |= 4u;
                    }
                    current = u8_at(game_, fmt_);
                    continue;
                case 'l':
                    if (static_cast<s8>(u8_at(game_, fmt_)) == 'l') {
                        fmt_ += 1u;
                        flags_ |= 2u;
                    } else {
                        flags_ |= 1u;
                    }
                    current = u8_at(game_, fmt_);
                    continue;
                case 'L':
                    flags_ |= 2u;
                    current = u8_at(game_, fmt_);
                    continue;
                case 'n': return store_count();
                case 'D': flags_ |= 1u; [[fallthrough]];
                case 'd': set_int(kStrtol, 10u); done = true; break;
                case 'i': set_int(kStrtol, 0u); done = true; break;
                case 'O': flags_ |= 1u; [[fallthrough]];
                case 'o': set_int(kStrtoul, 8u); done = true; break;
                case 'u': set_int(kStrtoul, 10u); done = true; break;
                case 'X': case 'x': flags_ |= 0x200u; set_int(kStrtoul, 16u); done = true; break;
                case 'p': flags_ |= 0x220u; set_int(kStrtoul, 16u); done = true; break;
                case 'E': case 'G': case 'e': case 'f': case 'g': klass_ = 4u; done = true; break;
                case 'C': flags_ |= 1u; [[fallthrough]];
                case 'c': flags_ |= 0x40u; klass_ = 0u; done = true; break;
                case 'S': flags_ |= 1u; [[fallthrough]];
                case 's': klass_ = 2u; done = true; break;
                case '[':
                    fmt_ = build_scanset_table(game_, ccl_, fmt_);
                    flags_ |= 0x40u;
                    klass_ = 1u;
                    done = true;
                    break;
                default: break;
                }
            }
            if (!done) {  // any other letter: an upper-case one is the long form of its lower-case; read it as an integer
                if (ctype(static_cast<u32>(ch)) & 1u) flags_ |= 1u;
                set_int(kStrtol, 10u);
            }
            break;
        }
        return convert();
    }

    void set_int(u32 function, u32 base) {
        put(game_, wc_ + 0x284u, function);
        set_base(base);
        klass_ = 3u;
    }

    // 08B7F984: %n stores the number of characters read so far, sized by the length modifier.
    ScanFlow store_count() {
        if (flags_ & 0x10u) return ScanFlow::Next;
        const u32 dest = word(game_, ap_);
        ap_ += 4u;
        if (flags_ & 8u) {
            put8(game_, dest, nread_);
        } else if (flags_ & 4u) {
            put16(game_, dest, nread_);
        } else if (flags_ & 1u) {
            put(game_, dest, nread_);
        } else if (flags_ & 2u) {
            put(game_, dest, nread_);
            put(game_, dest + 4u, static_cast<u32>(static_cast<s32>(nread_) >> 31));
        } else {
            put(game_, dest, nread_);
        }
        return ScanFlow::Next;
    }

    // 08B7F404: input must be available; unless %c/%[ skip the leading white space; then the class switch.
    ScanFlow convert() {
        if (cnt() <= 0 && refill()) return ScanFlow::InputFailure;
        u32 skipped = nread_;
        if (!(flags_ & 0x40u)) {
            for (;;) {
                const u32 p = ptr();
                if (!(ctype(u8_at(game_, p)) & 8u)) break;
                skipped += 1u;
                const s32 left = cnt() - 1;
                set_cnt(left);
                if (left > 0) {
                    set_ptr(p + 1u);
                    continue;
                }
                if (refill()) return ScanFlow::InputFailure;
            }
        }
        nread_ = skipped;
        start_ = skipped;
        switch (klass_) {
        case 0: return convert_char();
        case 1: return convert_set();
        case 2: return convert_string();
        case 3: return convert_int();
        case 4: return convert_float();
        default: return ScanFlow::Next;
        }
    }

    // 08B7F4B0: %c
    ScanFlow convert_char() {
        if (width_ == 0u) width_ = 1u;
        if (flags_ & 1u) return convert_wide_char();
        if (flags_ & 0x10u) {  // 08B7FAB8: skip `width` bytes
            u32 skipped = 0;
            for (;;) {
                const s32 have = cnt();
                const u32 p = ptr();
                if (have < static_cast<s32>(width_)) {
                    skipped += static_cast<u32>(have);
                    set_ptr(p + static_cast<u32>(have));
                    width_ -= static_cast<u32>(have);
                    if (refill()) {
                        nread_ = skipped + start_;
                        return skipped != 0u ? ScanFlow::Next : ScanFlow::InputFailure;
                    }
                    continue;
                }
                set_cnt(have - static_cast<s32>(width_));
                set_ptr(p + width_);
                skipped += width_;
                nread_ = skipped + start_;
                return ScanFlow::Next;
            }
        }
        const u32 dest = word(game_, ap_);
        const u32 got = read_stream_blocks(game_, dest, 1u, width_, stream_);
        if (got == 0u) return ScanFlow::InputFailure;
        nread_ = got + start_;
        ap_ += 4u;
        set_count(count() + 1u);
        return ScanFlow::Next;
    }

    // 08B7F4C0: %lc / %C through the multibyte decoder.
    ScanFlow convert_wide_char() {
        const bool suppress = (flags_ & 0x10u) != 0u;
        u32 dest = 0;
        if (!suppress) {
            dest = word(game_, ap_);
            ap_ += 4u;
        }
        if (width_ != 0u) {
            if (word(game_, kMbCurMax) == 0u) return ScanFlow::InputFailure;
            u32 n = 0;
            for (;;) {
                const u32 p = ptr();
                const s32 left = cnt() - 1;
                const u32 byte = u8_at(game_, p);
                set_cnt(left);
                set_ptr(p + 1u);
                put8(game_, buf_ + n, byte);
                n += 1u;
                gt_libc_memset(game_, mbs_, 0u, 8u);
                const u32 nconv = store_wide_char_checked(game_, locale(), dest, buf_, n, mbs_);
                if (nconv == 0xFFFFFFFFu) return ScanFlow::InputFailure;
                if (nconv == 0u && !suppress) put16(game_, dest, 0);
                if (nconv != 0xFFFFFFFEu) {
                    nread_ += n;
                    width_ -= 1u;
                    n = 0;
                    if (!suppress) dest += 2u;
                }
                if (cnt() <= 0 && refill()) {
                    if (n != 0u) return ScanFlow::InputFailure;
                    break;
                }
                if (width_ == 0u) break;
                if (n == word(game_, kMbCurMax)) return ScanFlow::InputFailure;
            }
        }
        if (!suppress) set_count(count() + 1u);
        return ScanFlow::Next;
    }

    // 08B7F4F8: %[
    ScanFlow convert_set() {
        if (width_ == 0u) width_ = 0xFFFFFFFFu;
        if (flags_ & 0x10u) {  // 08B7F50C: count the bytes of the set, store nothing
            u32 n = 0;
            for (;;) {
                const u32 p = ptr();
                if (s8_at(game_, ccl_ + u8_at(game_, p)) == 0) break;
                const s32 left = cnt() - 1;
                n += 1u;
                set_ptr(p + 1u);
                set_cnt(left);
                if (width_ == n) break;
                if (left > 0) continue;
                if (refill()) {
                    nread_ = start_ + n;
                    return n == 0u ? ScanFlow::InputFailure : ScanFlow::Next;
                }
            }
            nread_ = start_ + n;
            return n == 0u ? ScanFlow::ReturnCount : ScanFlow::Next;
        }
        const u32 dest = word(game_, ap_);
        const u32 next_ap = ap_ + 4u;
        const u32 end = dest + width_;
        u32 cur = dest;
        for (;;) {
            const u32 p = ptr();
            const u32 byte = u8_at(game_, p);
            if (s8_at(game_, ccl_ + byte) == 0) break;
            const s32 left = cnt() - 1;
            set_cnt(left);
            put8(game_, cur, byte);
            cur += 1u;
            set_ptr(p + 1u);
            if (end == cur) break;
            if (cnt() > 0) continue;
            if (refill()) {
                if (dest == cur) return ScanFlow::InputFailure;
                break;
            }
        }
        ap_ = next_ap;
        const u32 n = cur - dest;
        if (n == 0u) return ScanFlow::ReturnCount;
        put8(game_, cur, 0);
        nread_ = start_ + n;
        set_count(count() + 1u);
        return ScanFlow::Next;
    }

    // 08B7F674: %s
    ScanFlow convert_string() {
        if (width_ == 0u) width_ = 0xFFFFFFFFu;
        if (flags_ & 1u) return convert_wide_string();
        if (flags_ & 0x10u) {  // 08B7FA64: skip a word
            u32 n = 0;
            for (;;) {
                const u32 p = ptr();
                if (ctype(u8_at(game_, p)) & 8u) break;
                const s32 left = cnt() - 1;
                n += 1u;
                set_ptr(p + 1u);
                set_cnt(left);
                if (width_ == n) break;
                if (left <= 0 && refill()) break;
            }
            nread_ = start_ + n;
            return ScanFlow::Next;
        }
        const u32 dest = word(game_, ap_);
        const u32 next_ap = ap_ + 4u;
        const u32 end = dest + width_;
        u32 cur = dest;
        for (;;) {
            const u32 p = ptr();
            const u32 byte = u8_at(game_, p);
            if (ctype(byte) & 8u) break;
            const s32 left = cnt() - 1;
            set_cnt(left);
            put8(game_, cur, byte);
            cur += 1u;
            set_ptr(p + 1u);
            if (end == cur) break;
            if (cnt() > 0) continue;
            if (refill()) break;
        }
        put8(game_, cur, 0);
        nread_ = start_ + (cur - dest);
        ap_ = next_ap;
        set_count(count() + 1u);
        return ScanFlow::Next;
    }

    // 08B7F684: %ls / %S through the multibyte decoder; the wide string ends at the first wide white space.
    ScanFlow convert_wide_string() {
        put(game_, wc_ + 0x270u, flags_ >> 4u);
        put(game_, wc_ + 0x274u, wc_);  // suppressed conversions decode into the frame
        if (!suppressed()) {
            put(game_, wc_ + 0x274u, word(game_, ap_));
            ap_ += 4u;
        }
        nread_ = start_;
        u32 n = 0;
        for (;;) {
            const u32 p = ptr();
            const u32 byte = u8_at(game_, p);
            if (ctype(byte) & 8u) break;
            if (width_ == 0u) break;
            if (n == word(game_, kMbCurMax)) return ScanFlow::InputFailure;
            const s32 left = cnt() - 1;
            set_cnt(left);
            put8(game_, buf_ + n, byte);
            set_ptr(p + 1u);
            n += 1u;
            gt_libc_memset(game_, mbs_, 0u, 8u);
            const u32 nconv = store_wide_char_checked(game_, locale(), wide_dest(), buf_, n, mbs_);
            if (nconv == 0xFFFFFFFFu) return ScanFlow::InputFailure;
            if (nconv == 0u) put16(game_, wide_dest(), 0);
            if (nconv != 0xFFFFFFFEu) {
                const bool space = is_space_2(game_, u16_at(game_, wide_dest())) != 0u;
                width_ -= 1u;
                if (space) {  // push the bytes of that character back
                    for (u32 i = 0; i < n; ++i) unget(s8_at(game_, buf_ + n - 1u - i));
                    break;
                }
                nread_ += n;
                n = 0;
                if (!suppressed()) put(game_, wc_ + 0x274u, wide_dest() + 2u);
            }
            if (cnt() <= 0 && refill()) {
                if (n == 0u) break;
                return ScanFlow::InputFailure;
            }
        }
        if (suppressed()) return ScanFlow::Next;
        put16(game_, wide_dest(), 0);
        set_count(count() + 1u);
        return ScanFlow::Next;
    }

    // 08B7F564: %d %i %o %u %x %p
    ScanFlow convert_int() {
        u32 limit = width_;
        if (!(limit - 1u < 0x15Du)) limit = 0x15Du;
        u32 f = flags_ | 0x580u;
        u32 cur = buf_;
        for (;;) {
            const u32 p = ptr();
            const u32 c = u8_at(game_, p);
            const u32 index = c - 0x2Bu;
            bool accept = false;
            if (index < 0x4Eu) {
                switch (index) {
                case 0: case 2:  // + -
                    if (f & 0x80u) {
                        f &= ~0x80u;
                        accept = true;
                    }
                    break;
                case 5:  // '0'
                    if (base() == 0u) {
                        set_base(8u);
                        f |= 0x200u;
                    }
                    f &= (f & 0x400u) ? ~0x580u : ~0x380u;
                    accept = true;
                    break;
                case 6: case 7: case 8: case 9: case 10: case 11: case 12:  // '1'..'7'
                    set_base(static_cast<u32>(s16_at(game_, kBasefix + base() * 2u)));
                    f &= ~0x380u;
                    accept = true;
                    break;
                case 13: case 14:  // '8' '9'
                    set_base(static_cast<u32>(s16_at(game_, kBasefix + base() * 2u)));
                    if (static_cast<s32>(base()) >= 9) {
                        f &= ~0x380u;
                        accept = true;
                    }
                    break;
                case 22: case 23: case 24: case 25: case 26: case 27:  // 'A'..'F'
                case 54: case 55: case 56: case 57: case 58: case 59:  // 'a'..'f'
                    if (static_cast<s32>(base()) >= 0xB) {
                        f &= ~0x380u;
                        accept = true;
                    }
                    break;
                case 45: case 77:  // 'X' 'x'
                    if ((f & 0x200u) && cur == buf_ + 1u) {
                        f &= ~0x200u;
                        set_base(16u);
                        accept = true;
                    }
                    break;
                default: break;
                }
            }
            if (!accept) break;
            put8(game_, cur, c);
            cur += 1u;
            const s32 left = cnt() - 1;
            set_cnt(left);
            if (left <= 0) {
                if (refill()) break;
            } else {
                set_ptr(p + 1u);
            }
            if (cur == buf_ + limit) break;
        }
        if (f & 0x100u) {  // no digit: nothing matched
            if (buf_ < cur) unget(s8_at(game_, cur - 1u));
            return ScanFlow::ReturnCount;
        }
        const s32 last = s8_at(game_, cur - 1u);
        if (last == 'x' || last == 'X') {
            cur -= 1u;
            unget(last);
        }
        if (f & 0x10u) {
            nread_ = start_ + (cur - buf_);
            return ScanFlow::Next;
        }
        put8(game_, cur, 0);
        const u32 value = call_address(game_, conversion_function(), {locale(), buf_, 0u, base()}).v0;
        const u32 dest = word(game_, ap_);
        if (f & 0x20u) {
            put(game_, dest, value);
        } else if (f & 8u) {
            put8(game_, dest, value);
        } else if (f & 4u) {
            put16(game_, dest, value);
        } else if (f & 1u) {
            put(game_, dest, value);
        } else if (f & 2u) {
            const u64 wide = conversion_function() == kStrtoul ? parse_unsigned_int64(game_, locale(), buf_, 0u, base())
                                                               : parse_signed_int64(game_, locale(), buf_, 0u, base());
            const u32 target = word(game_, ap_);
            put(game_, target, static_cast<u32>(wide));
            put(game_, target + 4u, static_cast<u32>(wide >> 32));
        } else {
            put(game_, dest, value);
        }
        ap_ += 4u;
        set_count(count() + 1u);
        nread_ = start_ + (cur - buf_);
        return ScanFlow::Next;
    }

    // 08B7F5B4: %e %f %g
    ScanFlow convert_float() {
        u32 limit = width_;
        if (!(limit - 1u < 0x15Du)) limit = 0x15Du;
        u32 f = flags_ | 0x780u;
        u32 run = start_;           // s2: characters consumed so far, white space included
        u32 cur = buf_;             // s4: where the next character is stored
        u32 adjust = 0;             // s5
        put(game_, wc_ + 0x280u, 0u);  // digits() when the decimal point came
        set_exponent_at(0u);           // where the exponent letter is stored
        set_digits(0u);                // leading zeros seen, and digits since the exponent
        for (;;) {
            const u32 p = ptr();
            const u32 c = u8_at(game_, p);
            const u32 index = c - 0x2Bu;
            bool end = false;
            bool store = true;
            if (index >= 0x3Bu) {
                end = true;
            } else if (index == 0u || index == 2u) {  // + -
                if (!(f & 0x80u)) end = true; else f &= ~0x80u;
            } else if (index == 3u) {  // '.'
                if (!(f & 0x200u)) {
                    end = true;
                } else {
                    f &= ~0x280u;
                    put(game_, wc_ + 0x280u, digits());
                }
            } else if (index == 5u) {  // '0'
                if (!(f & 0x100u)) {
                    f &= ~0x180u;
                } else {
                    f &= ~0x80u;
                    set_digits(digits() + 1u);
                    store = false;
                }
            } else if (index >= 6u && index <= 14u) {  // '1'..'9'
                f &= ~0x180u;
            } else if (index == 26u || index == 58u) {  // 'E' 'e'
                bool exponent_ok = (f & 0x500u) == 0x400u;
                if (!exponent_ok) {
                    if (!(f & 0x400u) || digits() == 0u) {
                        end = true;
                    } else {
                        exponent_ok = true;
                    }
                }
                if (exponent_ok) {
                    if (!(f & 0x200u)) {
                        set_exponent_at(cur);
                        adjust = digits() - point();
                    }
                    f = (f & ~0x600u) | 0x180u;
                    set_digits(0u);
                }
            } else {
                end = true;
            }
            if (end) break;
            if (store) {
                put8(game_, cur, c);
                cur += 1u;
            }
            run += 1u;
            const s32 left = cnt() - 1;
            set_cnt(left);
            if (left <= 0) {
                if (refill()) break;
            } else {
                set_ptr(ptr() + 1u);
            }
            if (run == start_ + limit) break;
        }
        if (digits() != 0u) f &= ~0x100u;
        if (f & 0x100u) {  // no digit seen
            if (f & 0x400u) {
                if (buf_ < cur) {
                    u32 q = cur;
                    do {
                        q -= 1u;
                        unget(s8_at(game_, q));
                    } while (buf_ < q);
                }
                return ScanFlow::ReturnCount;
            }
            const s32 last = s8_at(game_, cur - 1u);
            if (last == 'e' || last == 'E') {
                run -= 1u;
                cur -= 1u;
                unget(last);
            } else {
                unget(last);
                cur -= 2u;
                run -= 2u;
                unget(s8_at(game_, cur));
            }
        }
        nread_ = run;
        if (f & 0x10u) return ScanFlow::Next;
        put8(game_, cur, 0);
        bool write_exponent = false;
        s32 exponent = 0;
        if ((f & 0x600u) == 0x400u) {
            set_exponent_at(cur);
            const u32 diff = digits() - point();
            if (diff != 0u) {
                exponent = -static_cast<s32>(diff);
                write_exponent = true;
            }
        } else if (adjust != 0u) {
            const u32 parsed = parse_signed_integer(game_, locale(), exponent_at() + 1u, 0u, 10u);
            exponent = static_cast<s32>(parsed - adjust);
            write_exponent = true;
        }
        if (write_exponent) {
            const u32 at = exponent_at() < scratch_end_ ? exponent_at() : scratch_last_;
            set_exponent_at(at);
            gt_libc_sprintf(game_, at, kExponentFormat, static_cast<u32>(exponent));
        }
        const u64 number = parse_double(game_, locale(), buf_, 0u);
        const u32 low = static_cast<u32>(number);
        const u32 high = static_cast<u32>(number >> 32);
        const u32 dest = word(game_, ap_);
        if ((f & 1u) || (f & 2u)) {
            put(game_, dest, low);
            put(game_, dest + 4u, high);
        } else {
            const float narrow = double_to_float(game_, low, high);
            put(game_, dest, bits_of(narrow));
        }
        ap_ += 4u;
        set_count(count() + 1u);
        return ScanFlow::Next;
    }
};

} // namespace

// scanf core over a stream {next byte +0, bytes left +4}: reads by `format`, stores through the argument list; items assigned, or -1.
GT_FUNCTION(0x08B7F220u, scan_formatted, Word, (Game &game, u32 locale, u32 stream, u32 format, u32 arguments)) {
    Frame frame(game, 0x2D0u);
    GuestScanner scanner(game, frame, locale, stream, format, arguments);
    return scanner.run();
}

} // namespace gt::game
