// Structured rewrites of functions from 088779F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088779F8 {

using namespace gt::game::structured;

namespace {

// The counted string whose characters are at `text`: unless it is the shared empty one (header 0x08D75298), a use is
// dropped (0x08B60804) and the last one frees it (0x08B93554); `scratch` is the stack byte handed to the free.
static void release_string_312(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, scratch});
    }
}

// A float as an unsigned word, truncated (values from 2^31 up get the top bit back).
static u32 unsigned_word_312(float value) {
    if (2147483648.0f <= value) return static_cast<u32>(gt::trunc_word(value - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

} // namespace

// Reads a list of floats from the stream `a1` into a temporary array and, with 2 or more arguments, hands it to
// 0x0890AF90 of the thing 0x08875878 finds for the object `a0`. The array and the reader's string are freed.
void func_088779F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = call(rt, ctx, 0x08875878u, {object, 0u});
    if (owner == 0u) return;

    const u32 reader = frame.at(0x14u);
    call(rt, ctx, 0x08AB85F0u, {reader, input});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    put(rt, frame.at(8u), 0u);     // the array: start,
    put(rt, frame.at(0xCu), 0u);   // end,
    put(rt, frame.at(0x10u), 0u);  // end of storage
    while (true) {
        const u32 item = call(rt, ctx, 0x08AB856Cu, {reader});
        if (item == 0u || s8_at(rt, item) == 0) break;
        const u32 low = call(rt, ctx, 0x08B77BF4u, {item});
        const float value = call_float(rt, ctx, 0x08B71EC8u, {low, given_high(ctx)});
        const u32 end = word(rt, frame.at(0xCu));
        const u32 limit = word(rt, frame.at(0x10u));
        put_float(rt, frame.at(4u), value);
        if (end == limit) {
            call(rt, ctx, 0x08B9A5C4u, {frame.at(8u), end, frame.at(4u)});
        } else if (end == 0u) {
            put(rt, frame.at(0xCu), end + 4u);
        } else {
            put_float(rt, end, value);
            put(rt, frame.at(0xCu), word(rt, frame.at(0xCu)) + 4u);
        }
    }

    if (s32_at(rt, frame.at(0x1Cu)) >= 2) {
        const u32 values = word(rt, frame.at(8u));
        const s32 count = signed_of(word(rt, frame.at(0xCu)) - values) >> 2;
        call(rt, ctx, 0x0890AF90u, {owner, static_cast<u32>(count), values, name});
    } else {
        give(ctx, word(rt, frame.at(8u)));
    }
    call(rt, ctx, 0x08B9A574u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(1u)});
    if (word(rt, frame.at(8u)) != 0u) call(rt, ctx, guest::free, {word(rt, frame.at(8u))});

    const u32 text = word(rt, frame.at(0x14u));
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads from the stream `a1`: a first name gives (through 0x088755B4 of `a0`) a value that, with arguments left, is
// passed to 0x08881D28 of part 2 of the thing the second name finds.
void func_088782F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 kept = call(rt, ctx, 0x088755B4u, {self, first});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, name});
        if (found != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {found, 2u});
            if (part != 0u) call(rt, ctx, 0x08881D28u, {part, kept});
        }
    }
    const u32 text = word(rt, frame.at(4u));
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads two names from the stream `a1`; with arguments left, the first becomes an index (0x08A517A4) that is passed to
// 0x0886F8AC of part 5 of the thing the second name finds in `a0`.
void func_08878E14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const s32 index = signed_of(call(rt, ctx, 0x08A517A4u, {first}));
        if (index >= 0) {
            const u32 found = call(rt, ctx, 0x088756F0u, {self, 0u, second});
            if (found != 0u) {
                const u32 part = call(rt, ctx, 0x0886A9A0u, {found, 5u});
                if (part != 0u) call(rt, ctx, 0x0886F8ACu, {part, static_cast<u32>(index)});
            }
        }
    }
    const u32 text = word(rt, frame.at(4u));
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads a value and a name from the stream `a1`; with arguments left, the value goes to 0x0886F84C of what
// 0x08B9A72C makes of part 1 of the thing the name finds in `a0`.
void func_088790C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 token = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 value = call(rt, ctx, 0x08B77BFCu, {token});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0u, name});
        if (found != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {found, 1u});
            const u32 target = call(rt, ctx, 0x08B9A72Cu, {part});
            if (target != 0u) call(rt, ctx, 0x0886F84Cu, {target, value});
        }
    }
    const u32 text = word(rt, frame.at(4u));
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads from the stream `a1` and decodes a string of hex digits into single bits (digit i gives bit i & 3 of its
// value), stored from a start position on into part 2 of an item of `a0`; a negative position sets them all instead.
void func_08879190(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(0xCu);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 start = word(rt, 0x08C8981Cu);
    const u32 length = word(rt, 0x08C8981Cu + 4u);
    put(rt, frame.at(4u), start);
    put(rt, frame.at(8u), length);
    call(rt, ctx, 0x08875658u, {self, frame.at(4u), reader, 2u});
    const u32 digits = call(rt, ctx, 0x08AB856Cu, {reader});

    if (s32_at(rt, frame.at(0x14u)) >= 2) {
        const u32 object = call(rt, ctx, 0x0886B2F4u, {word(rt, self)});
        if (object != 0u && call(rt, ctx, 0x0886A950u, {object, 0x08CA008Cu}) != 0u) {
            const u32 target = call(rt, ctx, 0x0886A9A0u, {object, 2u});
            if (s32_at(rt, frame.at(4u)) < 0) {
                call(rt, ctx, 0x088852C4u, {target, word(rt, frame.at(8u)) != 0u ? 1u : 0u});
            } else if (s32_at(rt, frame.at(8u)) > 0) {
                s32 index = 0;
                s32 character = s8_at(rt, digits);
                while (character != 0) {
                    const u32 position = word(rt, frame.at(4u)) + static_cast<u32>(index);
                    const u32 code = static_cast<u32>(character);
                    const bool is_digit = code - '0' < 10u;
                    const bool is_hex = is_digit || code - 'A' < 6u || code - 'a' < 6u;
                    const u32 bit = static_cast<u32>(index) & 3u;
                    ++index;
                    if (is_hex) {
                        u32 value = code - '0';
                        if (!is_digit) {
                            const u32 case_offset = code - 'a' < 26u ? 0x20u : 0u;
                            value = code - case_offset - 0x37u;
                        }
                        const u32 flag = static_cast<u32>(signed_of(value) >> bit) & 1u;
                        call(rt, ctx, 0x088852D0u, {target, position, flag, code});
                    }
                    if (index >= s32_at(rt, frame.at(8u))) break;
                    character = s8_at(rt, digits + static_cast<u32>(index / 4));
                }
            }
        }
    }
    const u32 text = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads a value from the stream `a1`; with arguments left, every element of the list of `a0` gets it through
// 0x088758FC.
void func_088794DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 token = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 value = call(rt, ctx, 0x08B77BFCu, {token});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const s32 count = signed_of(call(rt, ctx, 0x0886B2E0u, {word(rt, self)}));
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                const u32 element = call(rt, ctx, 0x0886BC5Cu, {word(rt, self), static_cast<u32>(index)});
                call(rt, ctx, 0x088758FCu, {self, element, value});
            }
        }
    }
    const u32 text = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads an id and two numbers from the stream `a1`; with arguments left, both numbers become fixed point (x 2^20,
// at most 0x800000) and go with the id to the handler of `a0` (virtual +8). One argument means zero for both, two
// mean zero for the second.
void func_08879B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 id = call(rt, ctx, 0x08B77BFCu, {name});
    const u32 first_token = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 first_low = call(rt, ctx, 0x08B77BF4u, {first_token});
    const float first = call_float(rt, ctx, 0x08B71EC8u, {first_low, given_high(ctx)});
    const u32 second_token = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 second_low = call(rt, ctx, 0x08B77BF4u, {second_token});
    const float second = call_float(rt, ctx, 0x08B71EC8u, {second_low, given_high(ctx)});

    const s32 arguments = s32_at(rt, frame.at(0xCu));
    if (arguments > 0) {
        u32 x = unsigned_word_312(first * 1024.0f) << 10;
        u32 y = unsigned_word_312(second * 1024.0f) << 10;
        if (arguments < 3) y = 0u;
        if (arguments == 1) {
            x = 0u;
        } else {
            if (0x00800000u < y) y = 0x00800000u;
            if (0x00800000u < x) x = 0x00800000u;
        }
        const u32 handler = call(rt, ctx, 0x0886B080u, {word(rt, owner)});
        if (handler != 0u) call_virtual(rt, ctx, handler, 8u, {handler, id, x, y});
    }
    const u32 text = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads two words from the stream `a1` and applies the second to `a0` (0x088757EC), then lets 0x08879E14 read the
// rest of the stream into `a0`.
void func_0887A038(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, source});
    call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    call(rt, ctx, 0x088757ECu, {destination, name});
    call(rt, ctx, 0x08879E14u, {destination, source});
    const u32 text = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_312(rt, ctx, text, frame.at(0u));
}

// Reads two names from the stream `a1`; with arguments left, builds a new 0x7C-byte item from the second, configures
// its part 3, connects it to the description 0x0886C798 makes of the first name and adds it to `a0`.
void func_0887A28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        const u32 owner = word(rt, self);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x7Cu});
        call(rt, ctx, 0x0887FFBCu, {block, second, owner});
        const u32 part = call(rt, ctx, 0x0886A9A0u, {block, 3u});
        if (part != 0u) {
            const u32 flags = word(rt, part + 0x10u);
            put(rt, part + 0xCu, 0x24u);
            put(rt, part + 0x10u, with_bit_field(flags | 3u, 0u, 2u, 1u));
        }
        call(rt, ctx, 0x0886C798u, {frame.at(4u), word(rt, self), first});
        call(rt, ctx, 0x0887F7C8u, {block, word(rt, frame.at(4u))});
        call(rt, ctx, 0x0886ADECu, {block, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, self), block});
        const u32 described = word(rt, frame.at(4u));
        give(ctx, 0x08D70000u);
        release_string_312(rt, ctx, described, frame.at(1u));
    } else {
        give(ctx, 0x08D75298u);
    }
    release_string_312(rt, ctx, word(rt, reader), frame.at(0u));
}

// Reads a name from the stream `a1`; with arguments left, the thing 0x088756F0 finds in `a0` gets (0x0886DF90) the
// description 0x0886C798 makes of that name.
void func_0887A830(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, argument(ctx, 1)});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0x08CA0084u, 0x08CA0074u});
        if (found != 0u) {
            call(rt, ctx, 0x0886C798u, {frame.at(4u), word(rt, self), name});
            call(rt, ctx, 0x0886DF90u, {found, word(rt, frame.at(4u))});
            const u32 described = word(rt, frame.at(4u));
            give(ctx, 0x08D70000u);
            release_string_312(rt, ctx, described, frame.at(1u));
        } else {
            give(ctx, 0x08D70000u);
        }
    } else {
        give(ctx, 0x08D75298u);
    }
    release_string_312(rt, ctx, word(rt, reader), frame.at(0u));
}

// Destructor of `a0`: releases the object at +8 (virtual +0, with the word at +4), clears both, sets the base table
// and continues in 0x08B64654.
void func_0887AC44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBFDA8u);
        const u32 child = word(rt, self + 8u);
        if (child != 0u) {
            call_virtual(rt, ctx, child, 0u, {child, word(rt, self + 4u)});
            put(rt, self + 8u, 0u);
            put(rt, self + 4u, 0u);
        }
        put(rt, self, 0x08CBFDE8u);
        give(ctx, 0x08CBFDE8u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

} // namespace st_088779F8
} // namespace gt::game

GT_DECOMP(0x088779F8u, gt::game::st_088779F8::func_088779F8, gt::ReturnKind::Word);
GT_DECOMP(0x088782F8u, gt::game::st_088779F8::func_088782F8, gt::ReturnKind::Word);
GT_DECOMP(0x08878E14u, gt::game::st_088779F8::func_08878E14, gt::ReturnKind::Word);
GT_DECOMP(0x088790C0u, gt::game::st_088779F8::func_088790C0, gt::ReturnKind::Word);
GT_DECOMP(0x08879190u, gt::game::st_088779F8::func_08879190, gt::ReturnKind::Word);
GT_DECOMP(0x088794DCu, gt::game::st_088779F8::func_088794DC, gt::ReturnKind::Word);
GT_DECOMP(0x08879B00u, gt::game::st_088779F8::func_08879B00, gt::ReturnKind::Word);
GT_DECOMP(0x0887A038u, gt::game::st_088779F8::func_0887A038, gt::ReturnKind::Word);
GT_DECOMP(0x0887A28Cu, gt::game::st_088779F8::func_0887A28C, gt::ReturnKind::Word);
GT_DECOMP(0x0887A830u, gt::game::st_088779F8::func_0887A830, gt::ReturnKind::Word);
GT_DECOMP(0x0887AC44u, gt::game::st_088779F8::func_0887AC44, gt::ReturnKind::Word);
