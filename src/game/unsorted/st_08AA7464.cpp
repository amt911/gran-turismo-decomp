// Structured rewrites of functions from 08AA7464 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA7464 {

using namespace gt::game::structured;

namespace {

// Characters the format text skips between tokens.
static bool is_space_zr915(s32 c) { return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r'; }

static bool is_digit_zr915(s32 c) { return static_cast<u32>(c - '0') < 10u; }

// Consumes `c` (just read at the cursor) and the spaces behind it; returns the first other character and leaves the cursor past it.
static s32 next_token_zr915(Runtime &rt, u32 &cursor, s32 c) {
    if (is_space_zr915(c)) {
        do {
            ++cursor;
            c = s8_at(rt, cursor);
        } while (is_space_zr915(c));
    }
    ++cursor;
    return c;
}

// Drops a reference to a std::string (characters at `text`, reference count at text - 4) and frees it when it was the last.
static void release_string_zr915(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 rep = text - 0xCu;
    if (rep == 0x08D74FD0u) return;  // the shared empty string
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, allocator});
}

// Collects the run of digits starting with `digit` into the std::string at `scratch`, stores its value at `result` and
// returns the character that ended the run (0 at the end of the text).
static s32 read_number_zr915(Runtime &rt, AllegrexContext &ctx, u32 &cursor, s32 digit, u32 scratch, u32 result, u32 allocator,
                             bool counting) {
    put(rt, scratch, 0x08D74FDCu);
    s32 c = digit;
    // atoi receives a second argument left over from the space test, unless a growth of the string overwrote it since.
    bool flag_left = false;
    u32 space_flag = 0u;
    for (;;) {
        // push_back: the string grows when it is full or shared.
        const u32 text = word(rt, scratch);
        const u32 length = word(rt, text - 0xCu);
        const u32 wanted = length + 1u;
        u32 position;
        if (word(rt, text - 8u) < wanted || s32_at(rt, text - 4u) > 0) {
            call(rt, ctx, 0x08B864ECu, {scratch, wanted, text - 0xCu});
            const u32 moved = word(rt, scratch);
            position = moved + word(rt, moved - 0xCu);
            flag_left = false;
        } else {
            position = text + length;
        }
        put8(rt, position, static_cast<u32>(c));
        const u32 current = word(rt, scratch);
        put(rt, current - 4u, 0u);
        put(rt, current - 0xCu, wanted);
        put8(rt, current + wanted, 0u);

        const s32 next = s8_at(rt, cursor);
        if (next == 0) {
            c = 0;
            break;
        }
        space_flag = !counting && (next == ' ' || next == '\n' || next == '\f' || next == '\r') ? 1u : 0u;
        flag_left = true;
        c = next_token_zr915(rt, cursor, next);
        if (c == 0 || !is_digit_zr915(c)) break;
    }
    const u32 number = flag_left ? call(rt, ctx, 0x08B77BFCu, {word(rt, scratch), space_flag})
                                          : call(rt, ctx, 0x08B77BFCu, {word(rt, scratch)});
    put(rt, result, number);
    release_string_zr915(rt, ctx, word(rt, scratch), allocator);
    return c;
}

// Has the container in `holder` write element `index` into `slot` (a counted pointer).
static void element_at_zr915(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot, u32 index) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2F34u});
    call_virtual(rt, ctx, object, 0x84u, {slot, object, index});
}

// Appends the element at `index` to `out_string` as the type letter says, using `slot` to hold it.
static void pack_typed_zr915(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot, u32 index, s32 type, u32 out_string) {
    element_at_zr915(rt, ctx, holder, slot, index);
    call(rt, ctx, 0x08AA72CCu, {static_cast<u32>(type), slot, out_string});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Appends the element at `index` to `out_string` as raw bytes; the width is read after the element is fetched.
static void pack_bytes_zr915(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot, u32 index, u32 reversed, u32 width_slot,
                             u32 out_string) {
    element_at_zr915(rt, ctx, holder, slot, index);
    call(rt, ctx, 0x08AA71CCu, {reversed, slot, word(rt, width_slot), out_string});
    call(rt, ctx, guest::holder_destroy, {slot});
}

} // namespace

// Packs container elements into a byte string as the format text says (u/U: raw bytes, width; type letter; * or *n: repeat).
// a0 = the value to build, a1 = pointer to the format text, a2 = holder of the container. Returns a0.
void func_08AA7464(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 format = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    const SavedAndReloaded callers(rt, ctx, frame,
                                   {{23u, 0x5Cu}, {31u, 0x64u}, {30u, 0x60u}, {22u, 0x58u}, {21u, 0x54u}, {20u, 0x50u},
                                    {19u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    const u32 out_string = frame.at(0x1Cu);
    const u32 scratch = frame.at(0x20u);
    const u32 width_slot = frame.at(0x34u);
    const u32 first_object = word(rt, holder);
    put(rt, out_string, 0x08D74FDCu);
    put(rt, frame.at(0x3Cu), out);
    u32 cursor = word(rt, format);
    if (first_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2F34u});
    const u32 count = call_virtual(rt, ctx, first_object, 0x7Cu, {first_object});

    u32 index = 0u;
    s32 pending = 0;  // a character already read that starts the next token
    // The first token is parsed even from an empty container.
    for (bool first = true; first || index < count; first = false) {
        s32 type = pending;
        if (type == 0) {
            const s32 c = s8_at(rt, cursor);
            if (c == 0) break;
            type = next_token_zr915(rt, cursor, c);
            if (type == 0) break;
        }

        s32 raw = 0;  // the 'u' or 'U' that was read
        if (type == 'u' || type == 'U') {
            raw = type;
            const s32 c = s8_at(rt, cursor);
            type = c == 0 ? 0 : next_token_zr915(rt, cursor, c);
        }

        if (call(rt, ctx, 0x08B7BA50u, {0x08CB2FFCu, static_cast<u32>(type)}) != 0u) {  // strchr("bBsSiIlLfFdD", type)
            s32 next = s8_at(rt, cursor);
            if (next != 0) next = next_token_zr915(rt, cursor, next);
            if (next != '*') {
                pack_typed_zr915(rt, ctx, holder, frame.at(0x10u), index++, type, out_string);
                pending = next;
                continue;
            }
            s32 after = s8_at(rt, cursor);
            if (after != 0) after = next_token_zr915(rt, cursor, after);
            if (!is_digit_zr915(after)) {
                do {
                    pack_typed_zr915(rt, ctx, holder, frame.at(0x14u), index++, type, out_string);
                } while (index < count);
                pending = after;
                continue;
            }
            pending = read_number_zr915(rt, ctx, cursor, after, scratch, frame.at(0x38u), frame.at(3u), true);
            if (word(rt, frame.at(0x38u)) != 0u) {
                u32 done = 0u;
                do {
                    pack_typed_zr915(rt, ctx, holder, frame.at(0x18u), index++, type, out_string);
                    ++done;
                } while (index < count && done < word(rt, frame.at(0x38u)));
            }
            continue;
        }

        if (raw == 0) {
            pending = 0;
            continue;
        }
        const u32 reversed = raw == 'u' ? 1u : 0u;
        put(rt, width_slot, 0xFFFFFFFFu);  // the value's own size
        s32 end = type;
        if (is_digit_zr915(type)) end = read_number_zr915(rt, ctx, cursor, type, scratch, width_slot, frame.at(2u), false);
        if (end != '*') {
            pack_bytes_zr915(rt, ctx, holder, frame.at(4u), index++, reversed, width_slot, out_string);
            pending = end;
            continue;
        }
        s32 after = s8_at(rt, cursor);
        if (after != 0) after = next_token_zr915(rt, cursor, after);
        if (!is_digit_zr915(after)) {
            do {
                pack_bytes_zr915(rt, ctx, holder, frame.at(8u), index++, reversed, width_slot, out_string);
            } while (index < count);
            pending = after;
            continue;
        }
        pending = read_number_zr915(rt, ctx, cursor, after, scratch, frame.at(0x30u), frame.at(1u), false);
        if (word(rt, frame.at(0x30u)) != 0u) {
            u32 done = 0u;
            do {
                pack_bytes_zr915(rt, ctx, holder, frame.at(0xCu), index++, reversed, width_slot, out_string);
                ++done;
            } while (index < count && done < word(rt, frame.at(0x30u)));
        }
    }

    // The packed text becomes a value of type 0x10, then the string is dropped.
    const u32 text = word(rt, out_string);
    call(rt, ctx, 0x08A950D0u, {word(rt, frame.at(0x3Cu)), text, word(rt, text - 0xCu), 0x10u});
    release_string_zr915(rt, ctx, word(rt, out_string), frame.at(0u));
    give(ctx, word(rt, frame.at(0x3Cu)));
}

} // namespace st_08AA7464
} // namespace gt::game

GT_DECOMP(0x08AA7464u, gt::game::st_08AA7464::func_08AA7464, gt::ReturnKind::Word);
