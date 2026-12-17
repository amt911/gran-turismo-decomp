// Main-session batch 1076: func_08B7F220, the scanf core (a FreeBSD-style vfscanf over a stream {ptr +0, count +4}).
// Draft, unverified: written from the asm section by section (docs in the comments name the asm label of each part).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1076 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

constexpr u32 kCtype = 0x08C96BD9u;      // isspace = bit 3 (0x08), isupper = bit 0 (0x01)
constexpr u32 kBasefix = 0x08C97144u;    // s16 basefix[17]: {10, 1, 2, ... 16}
constexpr u32 kMbCurMax = 0x08CE11F4u;
constexpr u32 kStrtol = 0x08B7DD9Cu;     // signed conversion function
constexpr u32 kStrtoul = 0x08B7E314u;    // unsigned conversion function
constexpr u32 kStrtoq = 0x08B7E014u;
constexpr u32 kStrtouq = 0x08B7E564u;
constexpr u32 kStrtod = 0x08B7CABCu;
constexpr u32 kDoubleToFloat = 0x08B71EC8u;
constexpr u32 kRefill = 0x08B7B0CCu;
constexpr u32 kUngetc = 0x08B7EF8Cu;
constexpr u32 kParseSet = 0x08B7F148u;   // fills the 256-byte set table at a0, returns the format pointer after ']'
constexpr u32 kFread = 0x08B78850u;      // (dest, 1, count, stream)
constexpr u32 kMbrtowc = 0x08B80874u;    // (loc, wcp, buf, n, mbstate)
constexpr u32 kIswspace = 0x08B807D4u;
constexpr u32 kMemset = 0x08B36018u;
constexpr u32 kSprintf = 0x08B37640u;
constexpr u32 kExponentFormat = 0x08CB6048u;  // "e%ld"
constexpr u32 kStrtolExp = 0x08B79D9Cu;

enum class Flow { Next, InputFailure, ReturnCount };

class Scanner {
public:
    Scanner(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame)
        : rt_(rt), ctx_(ctx), loc_(ctx.gpr[4]), stream_(ctx.gpr[5]), fmt_(ctx.gpr[6]), ap_(ctx.gpr[7]),
          buf_(frame.at(0x10Cu)), ccl_(frame.at(0xCu)), mbs_(frame.at(4u)), wc_(frame.at(0u)), scratch_end_(frame.at(0x25Fu)),
          scratch_last_(frame.at(0x25Eu)) {}

    u32 run() {
        for (;;) {
            const s32 c = signed_byte(rt_, fmt_);
            fmt_ += 1u;
            rt_.memory().store16(wc_, static_cast<std::uint16_t>(c & 0xFFFF));
            if (c == 0) break;
            Flow flow;
            if (ctype(static_cast<u32>(c) & 0xFFFFu) & 8u) {
                skip_format_space();
                continue;
            }
            if (c != '%') {
                flow = literal();
            } else {
                flow = conversion();
            }
            if (flow == Flow::InputFailure) return input_failure();
            if (flow == Flow::ReturnCount) return count_;
            if (flow == Flow::Next && aborted_) return 0xFFFFFFFFu;
        }
        return count_;
    }

private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    u32 loc_, stream_, fmt_, ap_;
    u32 buf_, ccl_, mbs_, wc_, scratch_end_, scratch_last_;
    u32 nread_ = 0, count_ = 0;
    u32 flags_ = 0, width_ = 0, klass_ = 0, ccfn_ = 0, base_ = 0;
    u32 start_ = 0;  // s7: nread after the leading white space of this conversion
    bool aborted_ = false;

    u32 call(u32 target, std::initializer_list<u32> arguments) {
        ctx_.gpr[2] = call_guest(rt_, ctx_, target, arguments);
        return ctx_.gpr[2];
    }
    GuestResult call_result(u32 target, std::initializer_list<u32> arguments) {
        const GuestResult r = call_guest(rt_, ctx_, target, arguments, {});
        ctx_.gpr[2] = r.v0;
        ctx_.gpr[3] = r.v1;
        ctx_.fpr[0] = r.f0;
        return r;
    }
    u32 ctype(u32 index) { return rt_.memory().load8(kCtype + index); }
    u32 ptr() { return word(rt_, stream_); }
    s32 cnt() { return static_cast<s32>(word(rt_, stream_ + 4u)); }
    void set_ptr(u32 v) { put(rt_, stream_, v); }
    void set_cnt(s32 v) { put(rt_, stream_ + 4u, static_cast<u32>(v)); }
    bool refill() { return call(kRefill, {stream_}) != 0u; }  // true = end of input
    void unget(s32 c) { call(kUngetc, {static_cast<u32>(c), stream_}); }
    u32 input_failure() {
        if (count_ == 0u) count_ = 0xFFFFFFFFu;
        return count_;
    }

    // 08B7F29C: a white space in the format skips all white space of the input.
    void skip_format_space() {
        for (;;) {
            if (cnt() <= 0 && refill()) break;
            const u32 p = ptr();
            if (!(ctype(rt_.memory().load8(p)) & 8u)) break;
            nread_ += 1u;
            const s32 left = cnt() - 1;
            set_ptr(p + 1u);
            set_cnt(left);
        }
    }

    // 08B7F334: the format byte before fmt_ must equal the next input byte.
    Flow literal() {
        if (cnt() <= 0 && refill()) return Flow::InputFailure;
        const u32 p = ptr();
        const s32 expected = signed_byte(rt_, fmt_ - 1u);
        if (rt_.memory().load8(p) != static_cast<u32>(expected)) return Flow::ReturnCount;
        nread_ += 1u;
        const s32 left = cnt() - 1;
        set_cnt(left);
        set_ptr(p + 1u);
        return Flow::Next;
    }

    // 08B7F39C: after '%': flags, width, length modifiers and the conversion letter.
    Flow conversion() {
        flags_ = 0;
        width_ = 0;
        u32 current = rt_.memory().load8(fmt_);
        for (;;) {
            const s32 ch = static_cast<std::int8_t>(current);
            fmt_ += 1u;
            bool done = false;
            if (static_cast<u32>(ch) < 0x79u) {
                switch (ch) {
                case 0:  // a format that ends inside a conversion
                    count_ = 0xFFFFFFFFu;
                    aborted_ = true;
                    return Flow::Next;
                case '%': return literal();
                case '*':
                    flags_ |= 0x10u;
                    current = rt_.memory().load8(fmt_);
                    continue;
                case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                    width_ = width_ * 10u + static_cast<u32>(ch) - 0x30u;
                    current = rt_.memory().load8(fmt_);
                    continue;
                case 'h':
                    if (static_cast<std::int8_t>(rt_.memory().load8(fmt_)) == 'h') {
                        fmt_ += 1u;
                        flags_ |= 8u;
                    } else {
                        flags_ |= 4u;
                    }
                    current = rt_.memory().load8(fmt_);
                    continue;
                case 'l':
                    if (static_cast<std::int8_t>(rt_.memory().load8(fmt_)) == 'l') {
                        fmt_ += 1u;
                        flags_ |= 2u;
                    } else {
                        flags_ |= 1u;
                    }
                    current = rt_.memory().load8(fmt_);
                    continue;
                case 'L':
                    flags_ |= 2u;
                    current = rt_.memory().load8(fmt_);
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
                    fmt_ = call(kParseSet, {ccl_, fmt_});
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
        ccfn_ = function;
        base_ = base;
        klass_ = 3u;
    }

    // 08B7F984: %n stores the number of characters read so far, sized by the length modifier.
    Flow store_count() {
        if (flags_ & 0x10u) return Flow::Next;
        const u32 dest = word(rt_, ap_);
        ap_ += 4u;
        if (flags_ & 8u) {
            rt_.memory().store8(dest, static_cast<std::uint8_t>(nread_));
        } else if (flags_ & 4u) {
            rt_.memory().store16(dest, static_cast<std::uint16_t>(nread_));
        } else if (flags_ & 1u) {
            put(rt_, dest, nread_);
        } else if (flags_ & 2u) {
            put(rt_, dest, nread_);
            put(rt_, dest + 4u, static_cast<u32>(static_cast<s32>(nread_) >> 31));
        } else {
            put(rt_, dest, nread_);
        }
        return Flow::Next;
    }

    // 08B7F404: input must be available; unless %c/%[ skip the leading white space; then the class switch.
    Flow convert() {
        if (cnt() <= 0 && refill()) return Flow::InputFailure;
        u32 skipped = nread_;
        if (!(flags_ & 0x40u)) {
            for (;;) {
                const u32 p = ptr();
                if (!(ctype(rt_.memory().load8(p)) & 8u)) break;
                skipped += 1u;
                const s32 left = cnt() - 1;
                set_cnt(left);
                if (left > 0) {
                    set_ptr(p + 1u);
                    continue;
                }
                if (refill()) return Flow::InputFailure;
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
        default: return Flow::Next;
        }
    }

    // 08B7F4B0: %c
    Flow convert_char() {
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
                        return skipped != 0u ? Flow::Next : Flow::InputFailure;
                    }
                    continue;
                }
                set_cnt(have - static_cast<s32>(width_));
                set_ptr(p + width_);
                skipped += width_;
                nread_ = skipped + start_;
                return Flow::Next;
            }
        }
        const u32 dest = word(rt_, ap_);
        const u32 got = call(kFread, {dest, 1u, width_, stream_});
        if (got == 0u) return Flow::InputFailure;
        nread_ = got + start_;
        ap_ += 4u;
        count_ += 1u;
        return Flow::Next;
    }

    // 08B7F4C0: %lc / %C through the multibyte decoder.
    Flow convert_wide_char() {
        const bool suppress = (flags_ & 0x10u) != 0u;
        u32 dest = 0;
        if (!suppress) {
            dest = word(rt_, ap_);
            ap_ += 4u;
        }
        if (width_ != 0u) {
            if (word(rt_, kMbCurMax) == 0u) return Flow::InputFailure;
            u32 n = 0;
            for (;;) {
                const u32 p = ptr();
                const s32 left = cnt() - 1;
                const u32 byte = rt_.memory().load8(p);
                set_cnt(left);
                set_ptr(p + 1u);
                rt_.memory().store8(buf_ + n, static_cast<std::uint8_t>(byte));
                n += 1u;
                call(kMemset, {mbs_, 0u, 8u});
                const u32 nconv = call(kMbrtowc, {loc_, dest, buf_, n, mbs_});
                if (nconv == 0xFFFFFFFFu) return Flow::InputFailure;
                if (nconv == 0u && !suppress) rt_.memory().store16(dest, 0);
                if (nconv != 0xFFFFFFFEu) {
                    nread_ += n;
                    width_ -= 1u;
                    n = 0;
                    if (!suppress) dest += 2u;
                }
                if (cnt() <= 0 && refill()) {
                    if (n != 0u) return Flow::InputFailure;
                    break;
                }
                if (width_ == 0u) break;
                if (n == word(rt_, kMbCurMax)) return Flow::InputFailure;
            }
        }
        if (!suppress) count_ += 1u;
        return Flow::Next;
    }

    // 08B7F4F8: %[
    Flow convert_set() {
        if (width_ == 0u) width_ = 0xFFFFFFFFu;
        if (flags_ & 0x10u) {  // 08B7F50C: count the bytes of the set, store nothing
            u32 n = 0;
            for (;;) {
                const u32 p = ptr();
                if (signed_byte(rt_, ccl_ + rt_.memory().load8(p)) == 0) break;
                const s32 left = cnt() - 1;
                n += 1u;
                set_ptr(p + 1u);
                set_cnt(left);
                if (width_ == n) break;
                if (left > 0) continue;
                if (refill()) {
                    nread_ = start_ + n;
                    return n == 0u ? Flow::InputFailure : Flow::Next;
                }
            }
            nread_ = start_ + n;
            return n == 0u ? Flow::ReturnCount : Flow::Next;
        }
        const u32 dest = word(rt_, ap_);
        const u32 next_ap = ap_ + 4u;
        const u32 end = dest + width_;
        u32 cur = dest;
        for (;;) {
            const u32 p = ptr();
            const u32 byte = rt_.memory().load8(p);
            if (signed_byte(rt_, ccl_ + byte) == 0) break;
            const s32 left = cnt() - 1;
            set_cnt(left);
            rt_.memory().store8(cur, static_cast<std::uint8_t>(byte));
            cur += 1u;
            set_ptr(p + 1u);
            if (end == cur) break;
            if (cnt() > 0) continue;
            if (refill()) {
                if (dest == cur) return Flow::InputFailure;
                break;
            }
        }
        ap_ = next_ap;
        const u32 n = cur - dest;
        if (n == 0u) return Flow::ReturnCount;
        rt_.memory().store8(cur, 0);
        nread_ = start_ + n;
        count_ += 1u;
        return Flow::Next;
    }

    // 08B7F674: %s
    Flow convert_string() {
        if (width_ == 0u) width_ = 0xFFFFFFFFu;
        if (flags_ & 1u) return convert_wide_string();
        if (flags_ & 0x10u) {  // 08B7FA64: skip a word
            u32 n = 0;
            for (;;) {
                const u32 p = ptr();
                if (ctype(rt_.memory().load8(p)) & 8u) break;
                const s32 left = cnt() - 1;
                n += 1u;
                set_ptr(p + 1u);
                set_cnt(left);
                if (width_ == n) break;
                if (left <= 0 && refill()) break;
            }
            nread_ = start_ + n;
            return Flow::Next;
        }
        const u32 dest = word(rt_, ap_);
        const u32 next_ap = ap_ + 4u;
        const u32 end = dest + width_;
        u32 cur = dest;
        for (;;) {
            const u32 p = ptr();
            const u32 byte = rt_.memory().load8(p);
            if (ctype(byte) & 8u) break;
            const s32 left = cnt() - 1;
            set_cnt(left);
            rt_.memory().store8(cur, static_cast<std::uint8_t>(byte));
            cur += 1u;
            set_ptr(p + 1u);
            if (end == cur) break;
            if (cnt() > 0) continue;
            if (refill()) break;
        }
        rt_.memory().store8(cur, 0);
        nread_ = start_ + (cur - dest);
        ap_ = next_ap;
        count_ += 1u;
        return Flow::Next;
    }

    // 08B7F684: %ls / %S through the multibyte decoder; the wide string ends at the first wide white space.
    Flow convert_wide_string() {
        const bool suppress = (flags_ & 0x10u) != 0u;
        u32 dest = wc_;  // suppressed conversions decode into the frame
        if (!suppress) {
            dest = word(rt_, ap_);
            ap_ += 4u;
        }
        nread_ = start_;
        u32 n = 0;
        for (;;) {
            const u32 p = ptr();
            const u32 byte = rt_.memory().load8(p);
            if (ctype(byte) & 8u) break;
            if (width_ == 0u) break;
            if (n == word(rt_, kMbCurMax)) return Flow::InputFailure;
            const s32 left = cnt() - 1;
            set_cnt(left);
            rt_.memory().store8(buf_ + n, static_cast<std::uint8_t>(byte));
            set_ptr(p + 1u);
            n += 1u;
            call(kMemset, {mbs_, 0u, 8u});
            const u32 nconv = call(kMbrtowc, {loc_, dest, buf_, n, mbs_});
            if (nconv == 0xFFFFFFFFu) return Flow::InputFailure;
            if (nconv == 0u) rt_.memory().store16(dest, 0);
            if (nconv != 0xFFFFFFFEu) {
                const bool space = call(kIswspace, {rt_.memory().load16(dest)}) != 0u;
                width_ -= 1u;
                if (space) {  // push the bytes of that character back
                    for (u32 i = 0; i < n; ++i) unget(signed_byte(rt_, buf_ + n - 1u - i));
                    break;
                }
                nread_ += n;
                n = 0;
                if (!suppress) dest += 2u;
            }
            if (cnt() <= 0 && refill()) {
                if (n == 0u) break;
                return Flow::InputFailure;
            }
        }
        if (suppress) return Flow::Next;
        rt_.memory().store16(dest, 0);
        count_ += 1u;
        return Flow::Next;
    }

    // 08B7F564: %d %i %o %u %x %p
    Flow convert_int() {
        u32 limit = width_;
        if (!(limit - 1u < 0x15Du)) limit = 0x15Du;
        u32 f = flags_ | 0x580u;
        u32 cur = buf_;
        for (;;) {
            const u32 p = ptr();
            const u32 c = rt_.memory().load8(p);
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
                    if (base_ == 0u) {
                        base_ = 8u;
                        f |= 0x200u;
                    }
                    f &= (f & 0x400u) ? ~0x580u : ~0x380u;
                    accept = true;
                    break;
                case 6: case 7: case 8: case 9: case 10: case 11: case 12:  // '1'..'7'
                    base_ = static_cast<u32>(signed_half(rt_, kBasefix + base_ * 2u));
                    f &= ~0x380u;
                    accept = true;
                    break;
                case 13: case 14:  // '8' '9'
                    base_ = static_cast<u32>(signed_half(rt_, kBasefix + base_ * 2u));
                    if (static_cast<s32>(base_) >= 9) {
                        f &= ~0x380u;
                        accept = true;
                    }
                    break;
                case 22: case 23: case 24: case 25: case 26: case 27:  // 'A'..'F'
                case 54: case 55: case 56: case 57: case 58: case 59:  // 'a'..'f'
                    if (static_cast<s32>(base_) >= 0xB) {
                        f &= ~0x380u;
                        accept = true;
                    }
                    break;
                case 45: case 77:  // 'X' 'x'
                    if ((f & 0x200u) && cur == buf_ + 1u) {
                        f &= ~0x200u;
                        base_ = 16u;
                        accept = true;
                    }
                    break;
                default: break;
                }
            }
            if (!accept) break;
            rt_.memory().store8(cur, static_cast<std::uint8_t>(c));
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
            if (buf_ < cur) unget(signed_byte(rt_, cur - 1u));
            return Flow::ReturnCount;
        }
        const s32 last = signed_byte(rt_, cur - 1u);
        if (last == 'x' || last == 'X') {
            cur -= 1u;
            unget(last);
        }
        if (f & 0x10u) {
            nread_ = start_ + (cur - buf_);
            return Flow::Next;
        }
        rt_.memory().store8(cur, 0);
        const u32 value = call(ccfn_, {loc_, buf_, 0u, base_});
        const u32 dest = word(rt_, ap_);
        if (f & 0x20u) {
            put(rt_, dest, value);
        } else if (f & 8u) {
            rt_.memory().store8(dest, static_cast<std::uint8_t>(value));
        } else if (f & 4u) {
            rt_.memory().store16(dest, static_cast<std::uint16_t>(value));
        } else if (f & 1u) {
            put(rt_, dest, value);
        } else if (f & 2u) {
            const GuestResult r = call_result(ccfn_ == kStrtoul ? kStrtouq : kStrtoq, {loc_, buf_, 0u, base_});
            put(rt_, dest, r.v0);
            put(rt_, dest + 4u, r.v1);
        } else {
            put(rt_, dest, value);
        }
        ap_ += 4u;
        count_ += 1u;
        nread_ = start_ + (cur - buf_);
        return Flow::Next;
    }

    // 08B7F5B4: %e %f %g
    Flow convert_float() {
        u32 limit = width_;
        if (!(limit - 1u < 0x15Du)) limit = 0x15Du;
        u32 f = flags_ | 0x780u;
        u32 run = start_;           // s2: characters consumed so far, white space included
        u32 cur = buf_;             // s4: where the next character is stored
        u32 digits = 0;             // sp+0x27C: leading zeros seen (and digits since the exponent)
        u32 point = 0;              // sp+0x280: `digits` when the decimal point came
        u32 exponent_at = 0;        // sp+0x278: where the exponent letter is stored
        u32 adjust = 0;             // s5
        for (;;) {
            const u32 p = ptr();
            const u32 c = rt_.memory().load8(p);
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
                    point = digits;
                }
            } else if (index == 5u) {  // '0'
                if (!(f & 0x100u)) {
                    f &= ~0x180u;
                } else {
                    f &= ~0x80u;
                    digits += 1u;
                    store = false;
                }
            } else if (index >= 6u && index <= 14u) {  // '1'..'9'
                f &= ~0x180u;
            } else if (index == 26u || index == 58u) {  // 'E' 'e'
                bool exponent_ok = (f & 0x500u) == 0x400u;
                if (!exponent_ok) {
                    if (!(f & 0x400u) || digits == 0u) {
                        end = true;
                    } else {
                        exponent_ok = true;
                    }
                }
                if (exponent_ok) {
                    if (!(f & 0x200u)) {
                        exponent_at = cur;
                        adjust = digits - point;
                    }
                    f = (f & ~0x600u) | 0x180u;
                    digits = 0;
                }
            } else {
                end = true;
            }
            if (end) break;
            if (store) {
                rt_.memory().store8(cur, static_cast<std::uint8_t>(c));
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
        if (digits != 0u) f &= ~0x100u;
        if (f & 0x100u) {  // no digit seen
            if (f & 0x400u) {
                if (buf_ < cur) {
                    u32 q = cur;
                    do {
                        q -= 1u;
                        unget(signed_byte(rt_, q));
                    } while (buf_ < q);
                }
                return Flow::ReturnCount;
            }
            const s32 last = signed_byte(rt_, cur - 1u);
            if (last == 'e' || last == 'E') {
                run -= 1u;
                cur -= 1u;
                unget(last);
            } else {
                unget(last);
                cur -= 2u;
                run -= 2u;
                unget(signed_byte(rt_, cur));
            }
        }
        nread_ = run;
        if (f & 0x10u) return Flow::Next;
        rt_.memory().store8(cur, 0);
        bool write_exponent = false;
        s32 exponent = 0;
        if ((f & 0x600u) == 0x400u) {
            exponent_at = cur;
            const u32 diff = digits - point;
            if (diff != 0u) {
                exponent = -static_cast<s32>(diff);
                write_exponent = true;
            }
        } else if (adjust != 0u) {
            const u32 v = call(kStrtolExp, {loc_, exponent_at + 1u, 0u, 10u});
            exponent = static_cast<s32>(v - adjust);
            write_exponent = true;
        }
        if (write_exponent) {
            const u32 at = exponent_at < scratch_end_ ? exponent_at : scratch_last_;
            call(kSprintf, {at, kExponentFormat, static_cast<u32>(exponent)});
        }
        const GuestResult number = call_result(kStrtod, {loc_, buf_, 0u});
        const u32 dest = word(rt_, ap_);
        if ((f & 1u) || (f & 2u)) {
            put(rt_, dest, number.v0);
            put(rt_, dest + 4u, number.v1);
        } else {
            const GuestResult narrow = call_result(kDoubleToFloat, {number.v0, number.v1});
            put(rt_, dest, std::bit_cast<u32>(narrow.f0));
        }
        ap_ += 4u;
        count_ += 1u;
        return Flow::Next;
    }
};

// 0x08B7F220 (a0 = locale/context, a1 = stream {ptr +0, count +4}, a2 = format, a3 = argument list): v0 = items assigned, or -1.
void func_08B7F220(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x2D0u);
    Scanner scanner(rt, ctx, frame);
    ctx.gpr[2] = scanner.run();
}
} // namespace
} // namespace new_batch_main_1076
} // namespace gt::game

#define NEWM1076(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1076::name, gt::ReturnKind::kind)
NEWM1076(0x08B7F220u, func_08B7F220, Word);
