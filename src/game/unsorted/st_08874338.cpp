// Structured rewrites of functions from 08874338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08874338 {

using namespace gt::game::structured;

namespace {

// Drops a counted string by its data pointer: unless its header (data - 0xC) is the shared empty one, the count at data - 4 is
// decremented and, with none left, the header is freed.
static void release_string_311(Runtime &rt, AllegrexContext &ctx, u32 data, u32 empty_header, u32 spare) {
    const u32 header = data - 0xCu;
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, spare});
}

// Fills a new record: first vtable, two empty strings, four zero words and flag bytes, then the final vtable with bit 16 of
// the flags cleared.
static void init_record_311(Runtime &rt, u32 record, u32 base_vtable, u32 final_vtable) {
    const u32 empty_text = 0x08D75298u + 0xCu;
    put(rt, record, base_vtable);
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    for (u32 i = 0u; i < 2u; ++i) put(rt, record + 0xCu + i * 4u, empty_text);
    for (u32 i = 0u; i < 4u; ++i) put(rt, record + 0x14u + i * 4u, 0u);
    put8(rt, record + 0x24u, 0u);
    put8(rt, record + 0x25u, 0u);
    const u32 flags = word(rt, record + 0x24u);
    put(rt, record, final_vtable);
    put(rt, record + 0x24u, with_bit_field(flags, 0u, 16u, 1u));
}

} // namespace

// Constructor of the object (a0): two shared pointers, at +0xC and +0x14, to new records of 0x28 and 0x68 bytes; 0x08B8E380
// is told about each one.
void func_08874338(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 second_slot = 0u;
    u32 second = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);

        const u32 first = call(rt, ctx, 0x08B62344u, {0x28u});
        init_record_311(rt, first, 0x08CBFC50u, 0x08CBFC10u);
        put(rt, self + 0xCu, first);
        const u32 first_block = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, first_block, 0x08CBFC90u);
        put(rt, first_block + 4u, 1u);
        put(rt, first_block + 0xCu, first);
        put(rt, first_block + 8u, 1u);
        put(rt, self + 0x10u, first_block);
        call(rt, ctx, 0x08B8E380u, {self + 0x10u, first, first, 1u});

        second = call(rt, ctx, 0x08B62344u, {0x68u});
        init_record_311(rt, second, 0x08CBFB30u, 0x08CBFAF0u);
        second_slot = self + 0x14u;
        put(rt, second_slot, second);
        const u32 second_block = call(rt, ctx, 0x08B62344u, {0x10u});
        put(rt, second_block + 4u, 1u);
        put(rt, second_block, 0x08CBFBB0u);
        put(rt, second_block + 8u, 1u);
        put(rt, second_block + 0xCu, second);
        put(rt, second_slot + 4u, second_block);
    }
    tail_call(ctx, 0x08B8E380u, {second_slot + 4u, second, second, 1u});
}

// Destroys the object *a0 points to: releases its five shared pointers at +0x830 from the last to the first, then its
// members and the object itself.
void func_08875138(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 first_pair = object + 0x830u;
    give(ctx, first_pair);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x20u);
        if (first_pair != 0u) {
            for (u32 pair = object + 0x858u; pair != first_pair;) {
                pair -= 8u;
                release_block(rt, ctx, word(rt, pair + 4u));
            }
        }
        call(rt, ctx, 0x0887BEB0u, {object + 0x814u});
        call(rt, ctx, 0x08AD0574u, {object + 0x3E0u});
        call(rt, ctx, 0x08AD0700u, {object + 0x10u});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Destroys the object *a0 points to: releases its five shared pointers at +0x830 from the last to the first, then its
// members and the object itself.
void func_08875234(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 first_pair = object + 0x830u;
    give(ctx, first_pair);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x20u);
        if (first_pair != 0u) {
            for (u32 pair = object + 0x858u; pair != first_pair;) {
                pair -= 8u;
                release_block(rt, ctx, word(rt, pair + 4u));
            }
        }
        call(rt, ctx, 0x0887BEB0u, {object + 0x814u});
        call(rt, ctx, 0x08AD0574u, {object + 0x3E0u});
        call(rt, ctx, 0x08AD0700u, {object + 0x10u});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Makes an object with 0x0886A9A0(a1, 3) and sets its option bits (+0x10) and flag word (+0xC) from the bytes a2 and a3 and
// three comparisons of the string t0. Returns the object.
void func_08875418(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 first_option = argument(ctx, 2) & 0xFFu;
    const u32 second_option = argument(ctx, 3) & 0xFFu;
    const u32 text = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x0886A9A0u, {source, 3u});
    if (object != 0u) {
        const bool first_match = call(rt, ctx, 0x08B7B8C4u, {text, 0x08C9FF70u}) == 0u;
        u32 options = word(rt, object + 0x10u);
        options = with_bit_field(options, first_option, 0u, 1u);
        options = with_bit_field(options, second_option, 1u, 1u);
        options = with_bit_field(options, first_match ? 1u : 0u, 2u, 1u);
        put(rt, object + 0x10u, options);
        const u32 second_result = call(rt, ctx, 0x08B7B8C4u, {text, 0x08C9FF78u});
        const u32 third_result = call(rt, ctx, 0x08B7B8C4u, {text, 0x08C9FF80u});
        u32 flags = 0x80u;
        if (first_option != 0u) {
            if (second_result == 0u) flags = 0x92u;
            else if (third_result == 0u) flags = 0x10080u;
            else flags = 0x89u;
        }
        if (second_option != 0u) flags |= 9u;
        if (first_match) flags |= 8u;
        put(rt, object + 0xCu, flags);
    }
    give(ctx, object);
}

// Fills the a3 words at a1: each one is 0x08B77BFC of the next item 0x08AB856C reads from a2.
void func_08875658(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 slot = argument(ctx, 1);
    const u32 reader = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    if (count <= 0) return;
    for (s32 index = 0; index != count; ++index) {
        const u32 item = call(rt, ctx, 0x08AB856Cu, {reader});
        put(rt, slot, call(rt, ctx, 0x08B77BFCu, {item}));
        slot += 4u;
    }
}

// Reads ';'-ended lines and runs on the object (a0) the member function each one names. Returns 1 at an empty or comment
// line and 0 at a name 0x08875330 does not know.
void func_08875AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x860u);
    const u32 reader = frame.at(0x4u);
    const u32 text = frame.at(0x14u);
    const u32 line = frame.at(0x24u);
    enum class Outcome { stop, unknown, handled };
    call(rt, ctx, 0x08AB85F0u, {reader});
    put8(rt, line, 0u);
    u32 empty_header;
    u32 result;
    for (;;) {
        for (;;) {
            const u32 piece = call(rt, ctx, 0x08AB8430u, {reader, 1u});
            if (piece == 0u) break;
            call(rt, ctx, 0x08B7B9ACu, {line, piece});
            call(rt, ctx, 0x08B7B9ACu, {line, 0x08C9FFB0u});
            if (s8_at(rt, reader + 0xCu) == ';') break;
        }
        if (s8_at(rt, line) == 0) {
            empty_header = 0x08D75298u;
            result = 1u;
            break;
        }
        call(rt, ctx, 0x08AB85F0u, {text, line});
        const u32 name = call(rt, ctx, 0x08AB856Cu, {text});
        const s32 lead = s8_at(rt, name);
        Outcome outcome = Outcome::stop;
        if (lead != 0 && lead != '\n' && lead != '#') {
            const u32 member = call(rt, ctx, 0x08875330u, {object, name});
            outcome = Outcome::unknown;
            if (member != 0u) {
                const u32 value = call(rt, ctx, 0x08AB8594u, {text});
                const u32 encoded = word(rt, member + 8u);
                const u32 adjusted = object + static_cast<u32>(signed_of(encoded) >> 1);
                u32 target;
                if ((encoded & 1u) != 0u) {
                    const u32 table = word(rt, adjusted);
                    target = word(rt, table + word(rt, member + 4u));
                } else {
                    target = word(rt, member + 4u);
                }
                call_pointer(rt, ctx, target, {adjusted, value != 0u ? value : 0x08C891ECu, encoded});
                outcome = Outcome::handled;
            }
        }
        empty_header = word(rt, 0x08CB6054u);
        release_string_311(rt, ctx, word(rt, text), empty_header, frame.at(1u));
        if (outcome != Outcome::handled) {
            result = outcome == Outcome::stop ? 1u : 0u;
            break;
        }
        put8(rt, line, 0u);
    }
    release_string_311(rt, ctx, word(rt, reader), empty_header, frame.at(0u));
    give(ctx, result);
}

// Passes each non-empty item of a reader, with the byte a2, to 0x0890B0F4 on what 0x08875878(a0, 0) returns.
void func_088762F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 byte = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = frame.at(0x4u);
    call(rt, ctx, 0x08AB85F0u, {reader});
    u32 item = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 target = call(rt, ctx, 0x08875878u, {object, 0u});
    if (target != 0u) {
        while (item != 0u && s8_at(rt, item) != 0) {
            call(rt, ctx, 0x0890B0F4u, {target, item, byte});
            item = call(rt, ctx, 0x08AB856Cu, {reader});
        }
    }
    const u32 data = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_311(rt, ctx, data, 0x08D75298u, frame.at(0u));
}

// Reads one number and two optional strings (an empty one becomes null) and passes them to 0x0886B1AC with the first word of
// the object (a0).
void func_08876BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = frame.at(0x4u);
    call(rt, ctx, 0x08AB85F0u, {reader});
    const u32 number_text = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 number = call(rt, ctx, 0x08B77BFCu, {number_text});
    u32 first_text = call(rt, ctx, 0x08AB856Cu, {reader});
    u32 second_text = call(rt, ctx, 0x08AB856Cu, {reader});
    if (first_text != 0u && s8_at(rt, first_text) == 0) first_text = 0u;
    if (second_text != 0u && s8_at(rt, second_text) == 0) second_text = 0u;
    call(rt, ctx, 0x0886B1ACu, {word(rt, self), number, first_text, second_text});
    const u32 data = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_311(rt, ctx, data, 0x08D75298u, frame.at(0u));
}

// If the reader holds text and 0x088756F0 / 0x088757B0 find the entry on the object (a0), calls 0x088723DC on it with 0 or 4
// depending on a string comparison.
void func_08876EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(0x4u);
    call(rt, ctx, 0x08AB85F0u, {reader});
    const u32 text = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, reader + 8u) > 0 && call(rt, ctx, 0x088756F0u, {self, 0x08CA0070u, 0x08CA0074u}) != 0u) {
        const u32 entry = call(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
        if (entry != 0u) {
            const u32 differs = call(rt, ctx, 0x08B7B8C4u, {text, 0x08CA007Cu});
            call(rt, ctx, 0x088723DCu, {entry, differs != 0u ? 0u : 4u});
        }
    }
    const u32 data = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_311(rt, ctx, data, 0x08D75298u, frame.at(0u));
}

// Reads a number and two 3-float vectors for the object (a0); with a long enough text the second vector goes from degrees to
// radians and 0x088726B8 gets both, with the number, on the object's entry.
void func_08877090(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 position = frame.at(0x4u);
    const u32 angles = frame.at(0x10u);
    const u32 reader = frame.at(0x1Cu);
    call(rt, ctx, 0x08AB85F0u, {reader});
    call(rt, ctx, 0x088755E4u, {object, position, reader, 3u});
    call(rt, ctx, 0x088755E4u, {object, angles, reader, 3u});
    const u32 number_text = call(rt, ctx, 0x08AB856Cu, {reader});
    const u64 parsed = call_wide(rt, ctx, 0x08B77BF4u, {number_text});
    const float number =
        call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(parsed), static_cast<u32>(parsed >> 32)});
    if (s32_at(rt, reader + 8u) >= 7) {
        const u32 entry = call(rt, ctx, 0x088757B0u, {object, 0x08CA0074u});
        if (entry != 0u) {
            const float radians_per_degree = float_of(0x3C8EFA35u);
            for (u32 i = 0u; i < 3u; ++i) {
                const u32 angle = angles + i * 4u;
                put_float(rt, angle, float_at(rt, angle) * radians_per_degree);
            }
            call(rt, ctx, 0x088726B8u, {entry, position, angles}, {number});
        }
    }
    const u32 data = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_311(rt, ctx, data, 0x08D75298u, frame.at(0u));
}

// Reads four floats for the object (a0) and, with a long enough text, sends the first, third and fourth to the object's entry
// through 0x08AF4458, 0x08AF4468 and 0x08AF4470.
void func_08877658(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = frame.at(0x4u);
    const u32 values = frame.at(0x14u);
    call(rt, ctx, 0x08AB85F0u, {reader});
    call(rt, ctx, 0x088755E4u, {self, values, reader, 4u});
    if (s32_at(rt, reader + 8u) >= 4) {
        const u32 entry = call(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
        if (entry != 0u) {
            const u32 target = entry + 0xCu;
            call(rt, ctx, 0x08AF4458u, {target}, {float_at(rt, values)});
            call(rt, ctx, 0x08AF4468u, {target}, {float_at(rt, values + 8u)});
            call(rt, ctx, 0x08AF4470u, {target}, {float_at(rt, values + 0xCu)});
        }
    }
    const u32 data = word(rt, reader);
    give(ctx, 0x08D75298u);
    release_string_311(rt, ctx, data, 0x08D75298u, frame.at(0u));
}

} // namespace st_08874338
} // namespace gt::game

GT_DECOMP(0x08874338u, gt::game::st_08874338::func_08874338, gt::ReturnKind::Word);
GT_DECOMP(0x08875138u, gt::game::st_08874338::func_08875138, gt::ReturnKind::Word);
GT_DECOMP(0x08875234u, gt::game::st_08874338::func_08875234, gt::ReturnKind::Word);
GT_DECOMP(0x08875418u, gt::game::st_08874338::func_08875418, gt::ReturnKind::Word);
GT_DECOMP(0x08875658u, gt::game::st_08874338::func_08875658, gt::ReturnKind::Word);
GT_DECOMP(0x08875AD8u, gt::game::st_08874338::func_08875AD8, gt::ReturnKind::Word);
GT_DECOMP(0x088762F8u, gt::game::st_08874338::func_088762F8, gt::ReturnKind::Word);
GT_DECOMP(0x08876BACu, gt::game::st_08874338::func_08876BAC, gt::ReturnKind::Word);
GT_DECOMP(0x08876EC0u, gt::game::st_08874338::func_08876EC0, gt::ReturnKind::Word);
GT_DECOMP(0x08877090u, gt::game::st_08874338::func_08877090, gt::ReturnKind::Word);
GT_DECOMP(0x08877658u, gt::game::st_08874338::func_08877658, gt::ReturnKind::Word);
