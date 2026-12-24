// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891F04_r2277 {

using namespace gt::game::structured;

namespace {

// The epilogue's reload: the saved registers come back from their frame slots, which a callee may have rewritten.
static void restore_saved_r2277(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                                std::initializer_list<std::pair<unsigned, u32>> slots) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, frame.at(offset));
}

// The libstdc++ string release idiom: data points into a rep whose header sits at data-0xC; the shared empty rep
// (its address stays in v0) skips it, otherwise 0x08B60804(data-4, -1) drops the count and 0x08B8542C frees the rep.
static void release_string_r2277(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    give(ctx, 0x08D74FD0u);
    if (data - 0xCu == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
}

// The node of `key` in the map: the one found, or a new copy of the key (hash at +4, zero at +8) inserted when the
// hash and the string compare say it is absent. The end marker is read from `end_slot`.
static u32 map_node_r2277(Runtime &rt, AllegrexContext &ctx, u32 map, u32 end_slot, u32 key, u32 hash_slot,
                          u32 copy_slot, u32 length_slot, u32 node_length_slot, u32 release_scratch) {
    const u32 found = call(rt, ctx, 0x08C34770u, {map, key});
    bool insert = found == word(rt, end_slot);
    if (!insert) {
        const u32 hash = word(rt, hash_slot);
        const u32 node_hash = word(rt, found + 0x14u);
        if (hash < node_hash) {
            insert = true;
        } else if (!(node_hash < hash)) {
            const u32 key_data = word(rt, key);
            const u32 key_length = word(rt, key_data - 0xCu);
            put(rt, length_slot, key_length);
            const u32 node_key = word(rt, found + 0x10u);
            const u32 node_length = word(rt, node_key - 0xCu);
            put(rt, node_length_slot, node_length);
            const u32 shortest = node_length < key_length ? node_length : key_length;
            const s32 compared = signed_of(call(rt, ctx, 0x08B36170u, {key_data, node_key, shortest}));
            const s32 order = compared != 0 ? compared : signed_of(key_length - node_length);
            insert = order < 0;
        }
    }
    if (!insert) return found;
    call(rt, ctx, 0x08B88F44u, {copy_slot, key});
    put(rt, copy_slot + 4u, word(rt, hash_slot));
    put(rt, copy_slot + 8u, 0u);
    const u32 node = call(rt, ctx, 0x08C34C58u, {map, found, copy_slot});
    release_string_r2277(rt, ctx, word(rt, copy_slot), release_scratch);
    return node;
}

} // namespace

// self (a0). If word(self) is set: builds a stream at self+8 from the two words at self, reads `count` entries of the
// object at self+0x94 into a stack array and for each calls 0x08890C5C and 0x08890B20 with its index and hands the
// entry with both answers to 0x08896040; then virtual +0x1C on that object, sets byte self+0xA0 and calls 0x088910B8.
// Returns 1 (0 when word(self) is clear).
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu}, {31u, 0x30u}});
    const auto restore = [&] {
        restore_saved_r2277(rt, ctx, frame,
                            {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                             {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu}, {31u, 0x30u}});
    };
    if (word(rt, self) == 0u) {
        restore();
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    call(rt, ctx, 0x0888F53Cu, {self + 8u, word(rt, self), word(rt, self + 4u)});
    const u32 stream = self + 8u;
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    {
        // variable-size stack array: the stack stays lowered for the calls that follow
        GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);
        const u32 entries = array.at(0u);
        call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
        if (signed_of(count) > 0) {
            for (u32 index = 0u; index != count; ++index) {
                const u32 entry = word(rt, entries + index * 4u);
                const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
                const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
                call(rt, ctx, 0x08896040u, {entry, first, second});
            }
        }
        const u32 object = word(rt, self + 0x94u);
        call_virtual(rt, ctx, object, 0x1Cu, {object});
        put8(rt, self + 0xA0u, 1u);
        call(rt, ctx, 0x088910B8u, {self + 0x14u});
    }
    restore();
    give(ctx, 1u);
}

// a1 = mode, a2 = pointer to an object pointer. mode 0 calls 0x08B77D5C(0); mode 1 takes *a2 (0x08A5BB7C(0x08CB28D0)
// when null), calls its virtual +0x3C on it and passes the answer to 0x08B77D5C. v0 is 1 except after a call.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    u32 mode = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    // the mode is tested in a1 as that call left it
    if (mode == 0u) mode = call_full(rt, ctx, 0x08B77D5Cu, {0u}).a1;
    if (mode != 1u) {
        restore_saved_r2277(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        give(ctx, 1u);
        return;
    }
    // the reload of ra is in the branch delay slot, before the object is looked at
    restore_saved_r2277(rt, ctx, frame, {{31u, 0x4u}});
    const u32 object = word(rt, slot);
    if (object == 0u) {
        // the null object is kept: the original does not read the slot again
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
    }
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {result});
    restore_saved_r2277(rt, ctx, frame, {{16u, 0x0u}});
}

// (self, mode): mode 0 empties the slot self[record.index] of every record in the table at 0x08CDF80C and drops the node
// at +0x80. Any other mode creates a node per record, plus one for the string at 0x08CB3374 kept at +0x80, and files
// each in the map at +0x68 (the end marker is self+0x6C).
void func_08AACE40(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kRecordTable = 0x08CDF80Cu;
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);
    const Saved saved(rt, ctx, frame, {{16u, 0x80u}, {17u, 0x84u}, {18u, 0x88u}, {19u, 0x8Cu}, {20u, 0x90u},
                                       {21u, 0x94u}, {22u, 0x98u}, {23u, 0x9Cu}, {30u, 0xA0u}, {31u, 0xA4u}});
    const auto restore = [&] {
        restore_saved_r2277(rt, ctx, frame,
                            {{16u, 0x80u}, {17u, 0x84u}, {18u, 0x88u}, {19u, 0x8Cu}, {20u, 0x90u},
                             {21u, 0x94u}, {22u, 0x98u}, {23u, 0x9Cu}, {30u, 0xA0u}, {31u, 0xA4u}});
    };

    if (mode == 0u) {
        if (word(rt, kRecordTable + 4u) != 0u) {
            const u32 holder = frame.at(0x10u);
            u32 record = kRecordTable;
            for (;;) {
                const u32 slot = self + word(rt, record) * 4u;
                call(rt, ctx, 0x08A69798u, {holder, 0u});
                call(rt, ctx, 0x08A6A23Cu, {slot, holder});
                call(rt, ctx, 0x08A69D68u, {holder});
                const u32 next_name = word(rt, record + 0x10u);
                record += 0xCu;
                if (next_name == 0u) break;
            }
        }
        call(rt, ctx, 0x08A69D3Cu, {word(rt, self + 0x80u)});
        restore();
        return;
    }

    const u32 map = self + 0x68u;
    const u32 map_end = self + 0x6Cu;
    const u32 end_slot = frame.at(0x70u);
    put(rt, end_slot, map_end);
    u32 name = word(rt, kRecordTable + 4u);
    if (name != 0u) {
        const u32 holder = frame.at(0x24u);
        const u32 key = frame.at(0x3Cu);
        u32 record = kRecordTable;
        do {
            call(rt, ctx, 0x08B85EB8u, {frame.at(0x28u), name, frame.at(0xFu)});
            const u32 created = call(rt, ctx, 0x08A69520u, {0xCu});
            const u32 record_index = word(rt, record);
            put(rt, created, 0u);
            call(rt, ctx, 0x08B88F44u, {created + 4u, frame.at(0x28u)});
            put(rt, created + 8u, record_index);
            release_string_r2277(rt, ctx, word(rt, frame.at(0x28u)), frame.at(0xAu));
            const u32 slot = self + word(rt, record) * 4u;
            call(rt, ctx, 0x08A69798u, {holder, created});
            call(rt, ctx, 0x08A6A23Cu, {slot, holder});
            call(rt, ctx, 0x08A69D68u, {holder});

            call(rt, ctx, 0x08B85EB8u, {frame.at(0x20u), word(rt, record + 4u), frame.at(0xEu)});
            call(rt, ctx, 0x08B88F44u, {key, frame.at(0x20u)});
            const u32 first_data = word(rt, frame.at(0x20u));
            put(rt, frame.at(0x40u), call(rt, ctx, 0x08B29E88u, {0u, first_data, word(rt, first_data - 0xCu)}));
            release_string_r2277(rt, ctx, word(rt, frame.at(0x20u)), frame.at(9u));
            const u32 first_node = map_node_r2277(rt, ctx, map, end_slot, key, frame.at(0x40u), frame.at(0x5Cu),
                                                  frame.at(0x2Cu), frame.at(0x30u), frame.at(8u));
            put(rt, first_node + 0x18u, created);
            release_string_r2277(rt, ctx, word(rt, key), frame.at(7u));

            call(rt, ctx, 0x08B85EB8u, {frame.at(0x1Cu), word(rt, record + 8u), frame.at(0xDu)});
            call(rt, ctx, 0x08B88F44u, {key, frame.at(0x1Cu)});
            const u32 second_data = word(rt, frame.at(0x1Cu));
            put(rt, frame.at(0x40u), call(rt, ctx, 0x08B29E88u, {0u, second_data, word(rt, second_data - 0xCu)}));
            release_string_r2277(rt, ctx, word(rt, frame.at(0x1Cu)), frame.at(6u));
            const u32 second_node = map_node_r2277(rt, ctx, map, end_slot, key, frame.at(0x40u), frame.at(0x50u),
                                                   frame.at(0x30u), frame.at(0x2Cu), frame.at(5u));
            put(rt, second_node + 0x18u, created);
            release_string_r2277(rt, ctx, word(rt, key), frame.at(4u));

            name = word(rt, record + 0x10u);
            record += 0xCu;
        } while (name != 0u);
    }

    call(rt, ctx, 0x08B85EB8u, {frame.at(0x18u), 0x08CB3374u, frame.at(0xCu)});
    const u32 extra = call(rt, ctx, 0x08A69520u, {0xCu});
    put(rt, extra, 0u);
    call(rt, ctx, 0x08B88F44u, {extra + 4u, frame.at(0x18u)});
    put(rt, extra + 8u, 0x1Au);
    const u32 extra_name = word(rt, frame.at(0x18u));
    put(rt, self + 0x80u, extra);
    release_string_r2277(rt, ctx, extra_name, frame.at(3u));
    call(rt, ctx, 0x08A69638u, {word(rt, self + 0x80u)});

    const u32 extra_key = frame.at(0x34u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x14u), 0x08CB3374u, frame.at(0xBu)});
    call(rt, ctx, 0x08B88F44u, {extra_key, frame.at(0x14u)});
    const u32 extra_data = word(rt, frame.at(0x14u));
    put(rt, frame.at(0x38u), call(rt, ctx, 0x08B29E88u, {0u, extra_data, word(rt, extra_data - 0xCu)}));
    release_string_r2277(rt, ctx, word(rt, frame.at(0x14u)), frame.at(2u));
    const u32 extra_node = map_node_r2277(rt, ctx, map, end_slot, extra_key, frame.at(0x38u), frame.at(0x44u),
                                          frame.at(0x2Cu), frame.at(0x30u), frame.at(1u));
    put(rt, extra_node + 0x18u, word(rt, self + 0x80u));
    release_string_r2277(rt, ctx, word(rt, extra_key), frame.at(0u));
    restore();
}

// Formats a number (a0, a1 = its two words; a3 = decimals) into the buffer (t0, size t1), then rewrites it with a '.'
// before the decimals and, when a group size (a2) is given, a ',' between groups; the text is built backwards on the
// stack and copied back.
void func_08ABE3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const s32 group = signed_of(argument(ctx, 2));
    const s32 decimals = signed_of(argument(ctx, 3));
    const u32 buffer = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    // The caller's registers stay in the frame: a text buffer that reaches up here reads them.
    const Saved saved(rt, ctx, frame, {{19u, 0x8Cu}, {18u, 0x88u}, {17u, 0x84u}, {31u, 0x90u}, {16u, 0x80u}});
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, 0x08B35F60u, {buffer}));
    put8(rt, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        u32 index = 1u - static_cast<u32>(decimals);  // wraps like the original's
        s32 copied = 0;
        do {
            put8(rt, frame.at(static_cast<u32>(position)), u8_at(rt, source));
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(rt, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(rt, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(signed_of(index), group) == 0) {
                    put8(rt, frame.at(static_cast<u32>(next)), ',');
                    next = position - 2;
                }
            }
            position = next;
            --source;
            ++index;
        } while (length != copied);
    }
    // Not more digits than decimals: pad with zeros and put "0." in front.
    if (decimals >= length) {
        // the difference wraps like the original's (signed overflow here would let the compiler add a '0')
        const u32 zeros = static_cast<u32>(decimals) - static_cast<u32>(length);
        if (signed_of(zeros) > 0) {
            for (u32 index = 0u; index != zeros; ++index) {
                put8(rt, frame.at(static_cast<u32>(position)), '0');
                --position;
            }
        }
        put8(rt, frame.at(static_cast<u32>(position - 1)), '0');
        put8(rt, frame.at(static_cast<u32>(position)), '.');
        position -= 2;
    }
    call(rt, ctx, 0x08B7C830u, {buffer, frame.at(static_cast<u32>(position + 1)), size});
    // v0 stays as the last call left it.
}

} // namespace st_08891F04_r2277
} // namespace gt::game

GT_DECOMP(0x08891F04u, gt::game::st_08891F04_r2277::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_08891F04_r2277::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AACE40u, gt::game::st_08891F04_r2277::func_08AACE40, gt::ReturnKind::Void);
GT_DECOMP(0x08ABE3A4u, gt::game::st_08891F04_r2277::func_08ABE3A4, gt::ReturnKind::Word);
