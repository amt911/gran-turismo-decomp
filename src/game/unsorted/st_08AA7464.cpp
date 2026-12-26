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

} // namespace st_08AA7464
} // namespace gt::game

