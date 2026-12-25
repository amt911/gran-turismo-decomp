// New batch main-320 (draft, unverified): one 777-instruction Adhoc value builder, structured C from tools.disasm.
//
// 0x08AA7464 is the build helper of the `Pack` native (0x08AA8088 passes it to bind_member_pair): (out = a0,
// *(u32*)a1 = the format text, a2 = holder), where *(u32*)holder is a container whose vtable slot 0x7C answers its
// element count and slot 0x84 writes element `index` into a frame slot (a counted pointer that 0x08A5B9EC releases).
// It walks the format text, packs elements into a std::string of bytes (the shared empty representation 0x08D74FD0,
// its characters 0x08D74FDC), and closes with 0x08A950D0(out, text, length, 0x10) — a value of type 0x10. v0 = `out`:
// the original's last word is `lw v0, 0x3C(sp)`, not 0x08A950D0's answer.
//
// The format text: whitespace separates tokens. `u`/`U` introduces the raw form and marks its byte order (the asm's
// s6: lowercase reverses, 0x08AA71CC's a0); a number behind it is the byte width (none: -1, which makes 0x08AA71CC ask
// the value's own size through slot 0xD8). A letter of "bBsSiIlLfFdD" packs the element as its type says (0x08AA72CC).
// `*` alone packs every remaining element, `*<n>` the next n. A number is read into a scratch std::string (push_back
// inlined: it grows through 0x08B864EC when the capacity is short or the representation is shared, then writes the
// byte, the length and the terminator), answered by atoi 0x08B77BFC, and its reference dropped (0x08B60804 and
// 0x08B8542C when it reaches zero).
//
// Two traps of the asm already handled here: a `jal`'s delay slot runs before the callee (the element index and the
// raw flag move in those slots, so each call passes the index the previous one left behind), and the character that
// ends a token is carried into the next one (the asm's pending v1 at 0x08AA7F40; 0 counts as "read the next token").
// `strchr` is the real 0x08B7BA50 (its answer for a 0 character — the terminator's address, not null — sends a text
// ending in 'u' down the type-letter path with type 0, as the original does).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AA7464 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The shared empty std::string representation (this libstdc++ string is copy-on-write: the string object is a char*
// to the characters, and length / capacity / reference count sit at -0xC, -8 and -4 of them).
constexpr u32 kEmptyString = 0x08D74FD0u;
constexpr u32 kEmptyText = 0x08D74FDCu;    // kEmptyString + 0xC: the empty text itself
constexpr u32 kTypeLetters = 0x08CB2FFCu;  // "bBsSiIlLfFdD"
constexpr u32 kNullMessage = 0x08CB2F34u;  // "HObject"
constexpr u32 kTab = 0x2A;                 // '*'

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void report_null(Runtime &rt, AllegrexContext &ctx, u32 message) { call(rt, ctx, 0x08A5BB7Cu, {message}); }

// `lb`: the format text is read as signed characters (only equality tests and stores of the low byte follow).
s32 char_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
bool is_space(s32 c) { return c == 0x0Cu || c == 0x20 || c == 0x0Au || c == 0x0Du || c == 0x09 || c == 0x0B; }
bool is_digit(s32 c) { return static_cast<u32>(c - 0x30) < 0x0Au; }

// The asm's whitespace skip: the character just read is consumed with any spaces behind it, and `cursor` ends one past
// the first character that is not a space, which is answered (0 at the end of the text).
s32 next_token(Runtime &rt, u32 &cursor, s32 c) {
    if (is_space(c)) {
        do {
            ++cursor;
            c = char_at(rt, cursor);
        } while (is_space(c));
    }
    ++cursor;
    return c;
}

// std::string::push_back inlined into the callers: grow the representation through 0x08B864EC when the capacity is
// short or the reference count is positive (shared), store the byte where the — possibly reloaded — length points,
// then mark the representation sharable and write the terminator.
void push_char(Runtime &rt, AllegrexContext &ctx, u32 slot, s32 c) {
    const u32 text = word(rt, slot);
    const u32 length = word(rt, text - 0xCu);
    const u32 wanted = length + 1u;
    u32 position;
    if (word(rt, text - 8u) < wanted || static_cast<s32>(word(rt, text - 4u)) > 0) {
        call(rt, ctx, 0x08B864ECu, {slot, wanted});
        const u32 moved = word(rt, slot);
        position = moved + word(rt, moved - 0xCu);
    } else {
        position = text + length;
    }
    rt.memory().store8(position, static_cast<std::uint8_t>(c));
    const u32 current = word(rt, slot);
    put(rt, current - 4u, 0u);
    put(rt, current - 0xCu, wanted);
    rt.memory().store8(current + wanted, 0u);
}

// A run of digits (the asm has this body three times, at 0x08AA7750, 0x08AA7A20 and 0x08AA7C60): each digit appended
// to the scratch std::string, answered by atoi once a non-digit ends the run, then its reference dropped with the
// `flag` byte the original passes as the allocator argument. The terminating character goes to `end` — the asm keeps
// it in s0 (typed `*`) or s3 (raw form) and reprocesses it as the next token.
u32 read_number(Runtime &rt, AllegrexContext &ctx, u32 &cursor, s32 digit, u32 scratch, u32 flag, s32 &end, u32 store,
                u32 frame_flag_typed) {
    put(rt, scratch, kEmptyText);
    s32 c = digit;
    for (;;) {
        push_char(rt, ctx, scratch, c);
        const s32 next = char_at(rt, cursor);
        if (next == 0) {
            c = 0;
            break;
        }
        // The whitespace test leaves `a1` = (the character is one of \f ' ' \n \r). The typed-count copy (0x08AA77AC) tests
        // again in its skip loop, which ends on a character that is not a space (a1 = 0); the other two copies
        // (0x08AA7A84, 0x08AA7CC8) keep the first test's a1 (their skip loops only use v0/v1/a0).
        const bool typed_copy = flag == frame_flag_typed;
        ctx.gpr[5] = (!typed_copy && (next == 0x0C || next == 0x20 || next == 0x0A || next == 0x0D)) ? 1u : 0u;
        c = next_token(rt, cursor, next);
        if (c == 0 || !is_digit(c)) break;
    }
    end = c;
    const u32 number = call(rt, ctx, 0x08B77BFCu, {word(rt, scratch)});
    put(rt, store, number);  // the frame slot the original keeps it in: callees may rewrite it, it is read back below
    const u32 text = word(rt, scratch);
    if (text - 0xCu != kEmptyString) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {text - 0xCu, flag});
    }
    return word(rt, store);
}

// The container: *(u32*)holder is the object (a null one reports through 0x08A5BB7C and is used anyway, as the
// original); its vtable slot 0x7C answers the element count and slot 0x84 writes element `index` into `slot`.
u32 element_count(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) report_null(rt, ctx, kNullMessage);
    return call_indirect(rt, ctx, word(rt, word(rt, object) + 0x7Cu), {object});
}
void element_at(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot, u32 index) {
    const u32 object = word(rt, holder);
    if (object == 0u) report_null(rt, ctx, kNullMessage);
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x84u), {slot, object, index});
}

// Appends one element as its type letter says (0x08AA72CC) and releases the element slot.
void pack_typed(Runtime &rt, AllegrexContext &ctx, s32 type_char, u32 slot, u32 out_string) {
    call(rt, ctx, 0x08AA72CCu, {static_cast<u32>(type_char), slot, out_string});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}
// Appends `width` bytes of the element, reversed when `reversed` (0x08AA71CC: a width of -1 asks the value's own
// size through its vtable slot 0xD8), and releases the element slot.
void pack_bytes(Runtime &rt, AllegrexContext &ctx, u32 reversed, u32 slot, u32 width, u32 out_string) {
    call(rt, ctx, 0x08AA71CCu, {reversed, slot, width, out_string});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// 0x08AA7464: the format packer described at the top of this file.
void func_08AA7464(Runtime &rt, AllegrexContext &ctx) {
    const u32 saved_ra = ctx.gpr[31];
    const u32 out = ctx.gpr[4];
    const u32 holder = ctx.gpr[6];
    u32 cursor = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x70u);
    // Prologue 0x08AA7464..0x08AA74A4: the callee-saved registers and the destination go to the frame; a callee may
    // rewrite any frame word not stored since, so the epilogue and the final `lw v0, 0x3C(sp)` read them back.
    put(rt, frame.at(0x64u), saved_ra);
    put(rt, frame.at(0x60u), ctx.gpr[30]);
    for (u32 reg = 0; reg < 8u; ++reg) put(rt, frame.at(0x40u + 4u * reg), ctx.gpr[16 + reg]);
    put(rt, frame.at(0x3Cu), out);
    const u32 out_string = frame.at(0x1Cu);  // the packed text
    const u32 scratch = frame.at(0x20u);     // the number being read
    put(rt, out_string, kEmptyText);

    const u32 count = element_count(rt, ctx, holder);
    u32 index = 0u;
    s32 pending = 0;  // a token character an earlier path already read (0: read the next one from the text)

    // Every remaining element as its type letter says (0x08AA7938).
    const auto pack_rest_typed = [&](s32 type_char, s32 end) -> s32 {
        for (;;) {
            const u32 at = index;
            ++index;
            element_at(rt, ctx, holder, frame.at(0x14u), at);
            pack_typed(rt, ctx, type_char, frame.at(0x14u), out_string);
            if (!(index < count)) return end;
        }
    };
    // Up to `elements` of them (0x08AA78C0); the asm counts the elements it packed in s2.
    const auto pack_typed_run = [&](s32 type_char, s32 end) -> s32 {
        u32 done = 0u;
        for (;;) {
            const u32 at = index;
            ++index;
            ++done;
            element_at(rt, ctx, holder, frame.at(0x18u), at);
            pack_typed(rt, ctx, type_char, frame.at(0x18u), out_string);
            if (!(index < count) || !(done < word(rt, frame.at(0x38u)))) return end;
        }
    };
    // Every remaining element as raw bytes (0x08AA7E60).
    const auto pack_rest_bytes = [&](u32 reversed, s32 end) -> s32 {
        for (;;) {
            const u32 at = index;
            ++index;
            element_at(rt, ctx, holder, frame.at(8u), at);
            pack_bytes(rt, ctx, reversed, frame.at(8u), word(rt, frame.at(0x34u)), out_string);
            if (!(index < count)) return end;
        }
    };
    // Up to `elements` of them (0x08AA7DE4).
    const auto pack_bytes_run = [&](u32 reversed, s32 end) -> s32 {
        u32 done = 0u;
        for (;;) {
            const u32 at = index;
            ++index;
            ++done;
            element_at(rt, ctx, holder, frame.at(0xCu), at);
            pack_bytes(rt, ctx, reversed, frame.at(0xCu), word(rt, frame.at(0x34u)), out_string);
            if (!(index < count) || !(done < word(rt, frame.at(0x30u)))) return end;
        }
    };
    // One element at the current index, packed as its type letter says (0x08AA799C).
    const auto pack_one_typed = [&](s32 type_char) {
        const u32 at = index;
        ++index;
        element_at(rt, ctx, holder, frame.at(0x10u), at);
        pack_typed(rt, ctx, type_char, frame.at(0x10u), out_string);
    };
    // One element at the current index, packed as raw bytes (0x08AA7ECC).
    const auto pack_one_bytes = [&](u32 reversed) {
        const u32 at = index;
        ++index;
        element_at(rt, ctx, holder, frame.at(4u), at);
        pack_bytes(rt, ctx, reversed, frame.at(4u), word(rt, frame.at(0x34u)), out_string);
    };

    // The asm enters the token loop directly (0x08AA7F54) and checks the element count only at its tail (0x08AA7F40),
    // so an empty container still parses one token — and packs its element 0, as the original does.
    for (bool after_a_token = false;; after_a_token = true) {
        if (after_a_token && !(index < count)) break;
        s32 type_char;
        if (pending != 0) {
            type_char = pending;
        } else {
            s32 c = char_at(rt, cursor);  // 0x08AA7F54
            if (c == 0) break;
            c = next_token(rt, cursor, c);
            if (c == 0) break;
            type_char = c;
        }

        // `u`/`U` (0x08AA74DC): the raw form's byte order, skipped before a type letter.
        s32 u_flag = 0;
        if (type_char == 0x75 || type_char == 0x55) {
            u_flag = type_char;
            const s32 after = char_at(rt, cursor);
            type_char = after == 0 ? 0 : next_token(rt, cursor, after);
        }
        const u32 reversed = u_flag == 0x75 ? 1u : 0u;

        if (call(rt, ctx, 0x08B7BA50u, {kTypeLetters, static_cast<u32>(type_char)}) == 0u) {
            // No type letter (0x08AA79F4): a token without a `u` packs nothing.
            if (u_flag == 0) {
                pending = 0;
                continue;
            }
            put(rt, frame.at(0x34u), 0xFFFFFFFFu);  // 0x08AA7A0C: the asm's -1, the value's own size
            s32 end = type_char;
            if (is_digit(type_char)) read_number(rt, ctx, cursor, type_char, scratch, frame.at(2u), end, frame.at(0x34u), frame.at(3u));
            if (end != kTab) {
                pack_one_bytes(reversed);  // 0x08AA7ECC
                pending = end;
                continue;
            }
            // `<u-form>*` (0x08AA7B90): every remaining element when no number follows, else that many of them.
            s32 next = char_at(rt, cursor);
            if (next == 0) {
                pending = pack_rest_bytes(reversed, 0);
                continue;
            }
            next = next_token(rt, cursor, next);
            if (!is_digit(next)) {
                pending = pack_rest_bytes(reversed, next);
                continue;
            }
            s32 end_of_count = next;
            const u32 elements = read_number(rt, ctx, cursor, next, scratch, frame.at(1u), end_of_count, frame.at(0x30u), frame.at(3u));
            pending = elements == 0u ? end_of_count : pack_bytes_run(reversed, end_of_count);
            continue;
        }

        // A type letter (0x08AA75BC): the character behind it picks the form.
        s32 next = char_at(rt, cursor);
        if (next == 0) {
            pack_one_typed(type_char);  // 0x08AA7998
            pending = 0;
            continue;
        }
        next = next_token(rt, cursor, next);
        if (next != kTab) {
            pack_one_typed(type_char);  // 0x08AA799C
            pending = next;
            continue;
        }
        // `<type>*` (0x08AA7674): every remaining element, or the number of them read behind the `*`.
        s32 count_char = char_at(rt, cursor);
        if (count_char == 0) {
            pending = pack_rest_typed(type_char, 0);
            continue;
        }
        count_char = next_token(rt, cursor, count_char);
        if (!is_digit(count_char)) {
            pending = pack_rest_typed(type_char, count_char);
            continue;
        }
        s32 end_of_count = count_char;
        const u32 elements = read_number(rt, ctx, cursor, count_char, scratch, frame.at(3u), end_of_count, frame.at(0x38u), frame.at(3u));
        pending = elements == 0u ? end_of_count : pack_typed_run(type_char, end_of_count);
    }

    // 0x08AA800C: the packed text becomes a value of type 0x10, then its reference is dropped.
    const u32 text = word(rt, out_string);
    call(rt, ctx, 0x08A950D0u, {word(rt, frame.at(0x3Cu)), text, word(rt, text - 0xCu), 0x10u});
    const u32 packed = word(rt, out_string);
    if (packed - 0xCu != kEmptyString) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {packed - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {packed - 0xCu, frame.at(0u)});
    }
    ctx.gpr[2] = word(rt, frame.at(0x3Cu));  // the original's last `lw v0, 0x3C(sp)`
    ctx.gpr[31] = word(rt, frame.at(0x64u));
    ctx.gpr[30] = word(rt, frame.at(0x60u));
    for (u32 reg = 0; reg < 8u; ++reg) ctx.gpr[16 + reg] = word(rt, frame.at(0x40u + 4u * reg));
}

} // namespace
} // namespace big_08AA7464
} // namespace gt::game

#define BIG_08AA7464(address, name, kind) GT_DECOMP(address, gt::game::big_08AA7464::name, gt::ReturnKind::kind)
BIG_08AA7464(0x08AA7464u, func_08AA7464, Word);
