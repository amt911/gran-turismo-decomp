// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C_r2137 {

using namespace gt::game::structured;

namespace {

// `scale * count` (count unsigned) truncated to an unsigned word, the way the compiler converts values from 2^31 up.
static u32 scaled_count_r2137(float scale, u32 count) {
    const float product = scale * static_cast<float>(count);
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

} // namespace

// Looks `key` (a1) up in the map at self+8 (0x08C31D6C), inserts a new node when absent or ordered before the node found,
// then hands the word at +4 of the node's value and the holder self+4 to 0x08A71B00; returns the value and releases the key.
void func_08AAAB6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = word(rt, self + 4u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    const u32 name = frame.at(4u);
    const u32 map = self + 8u;
    call(rt, ctx, 0x08B85EB8u, {name, key, frame.at(2u)});
    const u32 found = call(rt, ctx, 0x08C31D6Cu, {map, name});

    u32 node = found;
    bool insert = self + 0xCu == found;
    if (!insert) {
        const u32 name_data = word(rt, name);
        const u32 name_length = word(rt, name_data - 0xCu);
        const u32 node_data = word(rt, found + 0x10u);
        const u32 node_length = word(rt, node_data - 0xCu);
        put(rt, frame.at(8u), name_length);
        put(rt, frame.at(0xCu), node_length);
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = call(rt, ctx, 0x08B36170u, {name_data, node_data, shorter});
        if (order != 0u) difference = order;
        if (signed_of(difference) < 0) insert = true;
    }
    if (insert) {
        const u32 entry = frame.at(0x10u);
        call(rt, ctx, 0x08B88F44u, {entry, name});
        put(rt, frame.at(0x14u), 0u);
        node = call(rt, ctx, 0x08C335FCu, {map, found, entry});
        const u32 entry_string = word(rt, entry);
        const u32 entry_rep = entry_string - 0xCu;
        if (entry_rep != 0x08D74FD0u &&
            signed_of(call(rt, ctx, 0x08B60804u, {entry_string - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {entry_rep, frame.at(1u)});
        }
    }

    const u32 value = word(rt, node + 0x14u);
    give(ctx, value);
    call(rt, ctx, 0x08A71B00u, {holder, word(rt, value + 4u)});
    const u32 name_string = word(rt, name);
    const u32 name_rep = name_string - 0xCu;
    if (name_rep != 0x08D74FD0u &&
        signed_of(call(rt, ctx, 0x08B60804u, {name_string - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {name_rep, frame.at(0u)});
    }
}

// key = a0, out = a1, extra a2/a3/t0: under 0x08AEB808 / 0x08AEB82C, 0x08ADB39C fills a stack table of record pointers
// (one per word at 0x08D40630, size rounded up to 16). 0x08ADC4E0(record[+8], key, a2, a3, t0) runs on each in order;
// the first nonzero answer stores record[+8] through out (when not null) and returns 1; else 0.
void func_08ADC764(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 extra_a = argument(ctx, 2);
    const u32 extra_b = argument(ctx, 3);
    const u32 extra_c = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    // The callee-saved registers and ra are visible in the live frame at every call.
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                       {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    const u32 out_slot = frame.at(0u);  // taken before the table lowers sp
    put(rt, out_slot, out);
    call(rt, ctx, 0x08AEB808u);
    // One pointer per entry of 0x08D40630, in a stack block below the frame that stays allocated to the end.
    const u32 size = (word(rt, 0x08D40630u) * 4u + 0xFu) & ~0xFu;
    GuestFrame block(ctx, size);
    const u32 table = block.at(0u);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08ADB39Cu, {table}));
    call(rt, ctx, 0x08AEB82Cu);
    for (s32 index = 0; index < count; ++index) {
        const u32 record = word(rt, table + static_cast<u32>(index) * 4u);
        if (call(rt, ctx, 0x08ADC4E0u, {word(rt, record + 8u), key, extra_a, extra_b, extra_c}) == 0u)
            continue;
        if (word(rt, out_slot) != 0u) put(rt, word(rt, out_slot), word(rt, record + 8u));
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

// Walks the ring (object, count, source, visitor, bounds {limit, span}): positions at or past `limit` are moved up
// by `span` for both the index and the value passed to visitor(object, position, target).
void func_08C4FD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    const u32 bounds = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 span = word(rt, bounds + 4u);
    const u32 limit = word(rt, bounds);
    const u32 linear_count = count < limit ? count : count - span;
    const u32 rounds = linear_count - 1u;
    put(rt, frame.at(0u), object);
    if (rounds == 0u) {
        give(ctx, count - span);  // v0 is the difference whichever count was chosen
        return;
    }
    u32 index = rounds;
    u32 wrapped_index = rounds + span;
    for (u32 round = 0u; round != rounds; ++round) {
        const u32 position = index < limit ? index : wrapped_index;
        const float scale = call_float(rt, ctx, 0x08B1EF70u, {source});
        const u32 chosen = scaled_count_r2137(scale, index + 1u);
        wrapped_index -= 1u;
        index -= 1u;
        // a chosen value at or past `limit` moves up by `span` too
        const u32 target = chosen < limit ? chosen : chosen + span;
        call(rt, ctx, visitor, {word(rt, frame.at(0u)), position, target});
    }
    give(ctx, index < limit ? 1u : 0u);  // the `sltu` in the delay slot of the last loop branch
}

// Reads a signed 16-bit value from the stream in argument 0 into the halfword at argument 1, through the virtual at +0xC of
// the base's member at +0x84. Errors and out of range values go to the base's state bits. Returns the stream.
void func_08C58450(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    const u32 stream_table = word(rt, stream);
    put(rt, frame.at(4u), 0u);
    const u32 base_offset = word(rt, stream_table - 0xCu);
    const u32 base = stream + base_offset;
    const u32 parser = word(rt, base + 0x84u);
    u32 errors = 0u;
    if (parser == 0u) {
        // No parser: 0x08B5A9FC raises; what follows is the catch handler, which sets the badbit.
        give(ctx, base_offset);
        call(rt, ctx, 0x08B5A9FCu, {0u});
        call(rt, ctx, 0x08B62198u);
        const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 bad = word(rt, ios + 0x14u) | 1u;
        const bool rethrow = (word(rt, ios + 0x10u) & 1u) != 0u;
        put(rt, ios + 0x14u, bad);
        if (rethrow) {
            call(rt, ctx, 0x08B6250Cu, {ios});
            // Only the unwinder comes back here, with the exception already in a0: no argument is passed on.
            call(rt, ctx, 0x08B62260u);
            call(rt, ctx, 0x08B75710u);
            // Should the rethrow come back, the code runs on into the next function.
            tail_call(ctx, 0x08C585C4u, {stream, destination});
            return;
        }
        call(rt, ctx, 0x08B62260u, {ios});
        errors = word(rt, frame.at(4u));
    } else {
        const u32 buffer = word(rt, base + 0x78u);
        const u32 parser_table = word(rt, parser);
        put(rt, frame.at(0x1Cu), buffer);
        put(rt, frame.at(0x18u), 0xFFFFFFFFu);
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), 0u);
        const u32 method = word(rt, parser_table + 0xCu);
        give(ctx, method);  // left in v0, returned untouched if the method does not write it
        const GuestResult parsed = call_full(rt, ctx, method,
                                             {parser, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u)});
        errors = word(rt, frame.at(4u));
        put(rt, frame.at(0xCu), parsed.v0);
        put(rt, frame.at(0x10u), parsed.v1);
        put(rt, frame.at(0x30u), parsed.v0);
        put(rt, frame.at(0x34u), parsed.v1);
        bool failed = (errors & 4u) != 0u;
        if (!failed) {
            const s32 value = s32_at(rt, frame.at(8u));
            failed = value < -0x8000 || value > 0x7FFF;
            if (!failed) put16(rt, destination, static_cast<u32>(value));
        }
        if (failed) {
            errors |= 4u;
            put(rt, frame.at(4u), errors);
        }
    }
    if (errors != 0u) {
        const u32 state_base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | errors, errors});
    }
    give(ctx, stream);
}

// Formats one field (a1 = {sink, byte}, a2 = locale holder, t0 = value, t1 / t2 = format letter and modifier) into a scratch
// buffer and writes it to the sink. Returns the sink in v0 and, in v1, the word holding the failed flag.
void func_08C5F1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 value = argument(ctx, 4);
    const u32 letter = static_cast<u32>(static_cast<s8>(argument(ctx, 5)));
    const u32 modifier = static_cast<u32>(static_cast<s8>(argument(ctx, 6)));
    // Entry s3 and s7: read only when the missing-element call comes back, which leaves them unset.
    const u32 entry_s3 = argument(ctx, 15u);
    const u32 entry_s7 = argument(ctx, 19u);
    GuestFrame frame(ctx, 0x160u);
    const u32 format = frame.at(0u);
    const u32 sink = word(rt, output);
    const u32 failed_before = u8_at(rt, output + 4u);
    put(rt, format + 0x114u, value);
    put(rt, format + 0x118u, letter);
    put(rt, format + 0x11Cu, modifier);
    put(rt, format + 0x110u, failed_before);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {holder + 0x6Cu});
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 container = word(rt, holder + 0x6Cu);
    const u32 count = word(rt, container + 8u);
    const u32 items = word(rt, container + 4u);
    const u32 element = index < count ? word(rt, items + index * 4u) : 0u;
    const bool missing = element == 0u;
    // Filled only for an element that exists; the block lies below the frame.
    std::optional<GuestFrame> scratch;
    u32 buffer = entry_s3;
    u32 target_element = index < count ? element : entry_s7;
    if (missing) {
        call(rt, ctx, 0x08B5A9FCu, {index});  // throws: no such element
        const u32 table = given_high(ctx);
        put8(rt, facet + 0x1Cu, 2u);
        put8(rt, format, call_pointer(rt, ctx, word(rt, table + 0x18u), {facet, 0x25u}));
    } else {
        scratch.emplace(ctx, 0x90u);
        buffer = scratch->at(0u);
        if (s8_at(rt, facet + 0x1Cu) != 0) {
            put8(rt, format, u8_at(rt, facet + 0x42u));
        } else {
            for (u32 i = 0u; i < 0x100u; ++i) put8(rt, format + 0xCu + i, i);
            const u32 identity = format + 0xCu;
            call_virtual(rt, ctx, facet, 0x1Cu, {facet, identity, format + 0x10Cu, facet + 0x1Du});
            put8(rt, facet + 0x1Cu, 1u);
            if (call(rt, ctx, 0x08B36170u, {identity, facet + 0x1Du, 0x100u}) != 0u) put8(rt, facet + 0x1Cu, 2u);
            put8(rt, format, call_virtual(rt, ctx, facet, 0x18u, {facet, 0x25u}));
        }
    }
    const u32 new_modifier = word(rt, format + 0x11Cu);
    const u32 new_letter = word(rt, format + 0x118u);
    if (new_modifier != 0u) {
        put8(rt, format + 3u, 0u);
        put8(rt, format + 1u, new_modifier);
        put8(rt, format + 2u, new_letter);
    } else {
        put8(rt, format + 2u, 0u);
        put8(rt, format + 1u, new_letter);
    }
    call(rt, ctx, 0x08B61010u, {target_element, buffer, 0x80u, format, word(rt, format + 0x114u)});
    const u32 length = call(rt, ctx, guest::strlen, {buffer});
    u32 failed = word(rt, format + 0x110u);
    if (failed == 0u) {
        const u32 written = call_virtual(rt, ctx, sink, 0x30u, {sink, buffer, length});
        if (length != written) failed = 1u;
    }
    put8(rt, format + 8u, failed);
    give_pair(ctx, sink, word(rt, format + 8u));
}

} // namespace st_08AAAB6C_r2137
} // namespace gt::game

GT_DECOMP(0x08AAAB6Cu, gt::game::st_08AAAB6C_r2137::func_08AAAB6C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC764u, gt::game::st_08AAAB6C_r2137::func_08ADC764, gt::ReturnKind::Word);
GT_DECOMP(0x08C4FD6Cu, gt::game::st_08AAAB6C_r2137::func_08C4FD6C, gt::ReturnKind::Word);
GT_DECOMP(0x08C58450u, gt::game::st_08AAAB6C_r2137::func_08C58450, gt::ReturnKind::Word);
GT_DECOMP(0x08C5F1C8u, gt::game::st_08AAAB6C_r2137::func_08C5F1C8, gt::ReturnKind::DoubleWord);
