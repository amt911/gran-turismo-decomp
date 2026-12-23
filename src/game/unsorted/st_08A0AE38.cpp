// Structured rewrites of functions from 08A0AE38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0AE38 {

using namespace gt::game::structured;

namespace {

// Builds the string `literal` in the caller's slot `text`, hands it to the object's virtual +0x108 and releases it.
// `allocator` and `scratch` are the two one-byte stack slots the string constructor and its release take.
static void apply_text_356(Runtime &rt, AllegrexContext &ctx, u32 object, u32 literal, u32 text, u32 allocator, u32 scratch) {
    const u32 handler = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, literal, allocator});
    call(rt, ctx, handler, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;  // the shared empty string
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes a weak reference on the resource `getter` returns and stores it at object+0x38 in place of the old one.
static void replace_resource_356(Runtime &rt, AllegrexContext &ctx, u32 object, u32 getter) {
    const u32 resource = call(rt, ctx, getter);
    if (resource != 0u) call(rt, ctx, guest::object_retain_weak, {resource});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, resource);
}

} // namespace

// Returns the third of the floats 0x08A0AD9C writes for the object in a0.
void func_08A0AE38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A0AD9Cu, {argument(ctx, 0), frame.at(0u), frame.at(4u), frame.at(8u)});
    give_float(ctx, float_at(rt, frame.at(8u)));
}

// Reads the object's three floats (0x08A0AD9C) and writes them back (0x08A0AF00) with the third replaced by f12.
void func_08A0AF60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float replacement = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A0AD9Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u)});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    call(rt, ctx, 0x08A0AF00u, {object}, {first, second, replacement});
}

// Reads the object's three floats (0x08A0AD9C) and writes them back (0x08A0AF00) with the second replaced by f12.
void func_08A0AFB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float replacement = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A0AD9Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u)});
    const float first = float_at(rt, frame.at(0u));
    const float third = float_at(rt, frame.at(8u));
    call(rt, ctx, 0x08A0AF00u, {object}, {first, replacement, third});
}

// Reads the object's three floats (0x08A0AD9C) and writes them back (0x08A0AF00) with the first replaced by f12.
void func_08A0B000(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float replacement = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A0AD9Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u)});
    const float second = float_at(rt, frame.at(4u));
    const float third = float_at(rt, frame.at(8u));
    call(rt, ctx, 0x08A0AF00u, {object}, {replacement, second, third});
}

// Converts a1 with 0x089F9F7C and passes the result with the object in a0 on to 0x08A0B050.
void func_08A0B09C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x089F9F7Cu, {argument(ctx, 1)});
    }
    tail_call(ctx, 0x08A0B050u, {object, value});
}

// Allocates a 0x24-byte block, fills it from a1 and a2 (0x08A0BA2C) and hands a pointer to it to 0x08965854 on the object in a0.
void func_08A0BE48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A0BA2Cu, {block, first, second});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08965854u, {object, frame.at(0u)});
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38 and registers two handlers.
void func_08A0BF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    apply_text_356(rt, ctx, object, 0x08CA92DCu, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(rt, ctx, object, 0x08965418u);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A0BEB8u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A0BC44u});
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38, registers a handler and then
// five named entries, each with a copy of its 8-byte value on the stack.
void func_08A0CDA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    apply_text_356(rt, ctx, object, 0x08CA9454u, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(rt, ctx, object, 0x08965418u);
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A0CBA4u});

    struct Entry {
        u32 source, name, slot, add;
    };
    const Entry entries[] = {
        {0x08C8DF94u, 0x08CA9464u, 0x28u, 0x08C145E4u},
        {0x08C8DF8Cu, 0x08CA9468u, 0x20u, 0x08C145E4u},
        {0x08C8DF84u, 0x08CA946Cu, 0x18u, 0x08C1433Cu},
        {0x08C8DF7Cu, 0x08CA9474u, 0x10u, 0x08C14490u},
        {0x08C8DF74u, 0x08CA947Cu, 0x8u, 0x08C1433Cu},
    };
    for (const Entry &entry : entries) {
        const u32 low = word(rt, entry.source);
        const u32 high = word(rt, entry.source + 4u);
        put(rt, frame.at(entry.slot), low);
        put(rt, frame.at(entry.slot + 4u), high);
        give(ctx, entry.source);
        call(rt, ctx, entry.add, {object, entry.name, frame.at(entry.slot), 0u, low, high});
    }
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38 and registers its handlers.
void func_08A0DDC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    apply_text_356(rt, ctx, object, 0x08CA9574u, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(rt, ctx, object, 0x08A003B4u);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A0DA0Cu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA9494u, 0x08A0DA4Cu, 0x08A0DA4Cu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA94A4u, 0x08A0DB48u, 0x08A0DB48u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA94B4u, 0x08A0DC44u, 0x08A0DC44u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA94C4u, 0x08A0D870u, 0x08A0D870u});
}

// Screen setup of the object in a0: sets its text, swaps the resource at +0x38 and registers two handlers.
void func_08A0EF38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    apply_text_356(rt, ctx, object, 0x08CA95E0u, frame.at(4u), frame.at(1u), frame.at(0u));
    replace_resource_356(rt, ctx, object, 0x08A76A94u);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A0EE9Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CA95ECu, 0x08A0EBF4u});
}

// Constructs the string at a0 (returned) from the text 0x08B20968 gives for the low nibble of the byte at a1+0x63,
// or as the empty string when there is none.
void func_08A0F990(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B20920u, {frame.at(4u), 0x08C8E004u});
    const u32 index = u8_at(rt, source + 0x63u) & 0xFu;
    const u32 text = call(rt, ctx, 0x08B20968u, {frame.at(4u), index});
    if (text != 0u) {
        call(rt, ctx, 0x08B85EB8u, {result, text, frame.at(0u)});
    } else {
        put(rt, result, 0x08D74FDCu);
    }
    give(ctx, result);
}

// Constructs the string at a0 (returned) from the text 0x08B20968 gives for bits 20..23 of the word at a1+0x60,
// or as the empty string when there is none.
void func_08A0FA1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B20920u, {frame.at(4u), 0x08C8E004u});
    const u32 index = bit_field(word(rt, source + 0x60u), 20u, 4u);
    const u32 text = call(rt, ctx, 0x08B20968u, {frame.at(4u), index});
    if (text != 0u) {
        call(rt, ctx, 0x08B85EB8u, {result, text, frame.at(0u)});
    } else {
        put(rt, result, 0x08D74FDCu);
    }
    give(ctx, result);
}

} // namespace st_08A0AE38
} // namespace gt::game

GT_DECOMP(0x08A0AE38u, gt::game::st_08A0AE38::func_08A0AE38, gt::ReturnKind::Float);
GT_DECOMP(0x08A0AF60u, gt::game::st_08A0AE38::func_08A0AF60, gt::ReturnKind::Word);
GT_DECOMP(0x08A0AFB0u, gt::game::st_08A0AE38::func_08A0AFB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0B000u, gt::game::st_08A0AE38::func_08A0B000, gt::ReturnKind::Word);
GT_DECOMP(0x08A0B09Cu, gt::game::st_08A0AE38::func_08A0B09C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0BE48u, gt::game::st_08A0AE38::func_08A0BE48, gt::ReturnKind::Word);
GT_DECOMP(0x08A0BF5Cu, gt::game::st_08A0AE38::func_08A0BF5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0CDA4u, gt::game::st_08A0AE38::func_08A0CDA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0DDC0u, gt::game::st_08A0AE38::func_08A0DDC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0EF38u, gt::game::st_08A0AE38::func_08A0EF38, gt::ReturnKind::Word);
GT_DECOMP(0x08A0F990u, gt::game::st_08A0AE38::func_08A0F990, gt::ReturnKind::Word);
GT_DECOMP(0x08A0FA1Cu, gt::game::st_08A0AE38::func_08A0FA1C, gt::ReturnKind::Word);
