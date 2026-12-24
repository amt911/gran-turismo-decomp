// Structured rewrites of functions from 08A18494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A18494 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers $s0-$s2 as the original holds them across its calls (callees spill them); restored on exit.
struct KeptRegisters_r162 {
    AllegrexContext &ctx;
    const u32 before[3];
    explicit KeptRegisters_r162(AllegrexContext &context) : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18]} {}
    ~KeptRegisters_r162() {
        for (unsigned i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r162(const KeptRegisters_r162 &) = delete;
    KeptRegisters_r162 &operator=(const KeptRegisters_r162 &) = delete;
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

// Drops one reference of the counted string whose characters are at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is never counted. `allocator` is the stack byte handed to the deallocation.
static void release_string_r162(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

// (self, obj): fills the frame from six layout helpers (float pairs, integer pairs, floats, flag bytes), adjusts the
// width and height from the child's flags and the placement kind 0x08A17B38, clamps the y pair, then hands the four
// floats (f12..f15) to 0x08A1845C and returns its result.
void func_08A18494(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 obj = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    KeptRegisters_r162 kept(ctx);
    kept.hold(0u, self);
    kept.hold(1u, obj);
    call(rt, ctx, 0x08A1804Cu, {self, obj, frame.at(4u), frame.at(8u)});
    call(rt, ctx, 0x08A17CACu, {self, obj, frame.at(0xCu), frame.at(0x10u)});
    call(rt, ctx, 0x08A17CD8u, {self, obj, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
    call(rt, ctx, 0x08A17D24u, {self, obj, frame.at(0x24u), frame.at(0x28u)});
    call(rt, ctx, 0x08A17D50u, {self, obj, frame.at(0u), frame.at(1u)});
    call(rt, ctx, 0x08A17E90u, {self, obj, frame.at(2u), frame.at(3u)});
    const auto integer = [&](u32 offset) { return signed_of(word(rt, frame.at(offset))); };
    const auto slot = [&](u32 offset) { return float_at(rt, frame.at(offset)); };
    const s32 i14 = integer(0x14u);
    const s32 i1c = integer(0x1Cu);
    const s32 i20 = integer(0x20u);
    const float width = static_cast<float>(i14 + integer(0x18u));
    const float height = static_cast<float>(i1c + i20);
    const float f21 = height + slot(0x10u);
    float f20 = width + slot(0xCu);
    const u32 child = word(rt, self);
    if (u8_at(rt, child + 4u) != 0u) {
        f20 = float_at(rt, child + 0x10u);
        put_float(rt, frame.at(0xCu), f20 - width);
    }
    if (u8_at(rt, frame.at(0u)) != 0u) f20 = f20 + float_at(rt, self + 4u);
    const u32 kind = call(rt, ctx, 0x08A17B38u, {self, obj});
    const u32 child2 = word(rt, self);
    if (kind == 2u) {
        const float edge_far = float_at(rt, self + 0xCu);
        put_float(rt, frame.at(4u), (edge_far - f20) + static_cast<float>(i14));
        put_float(rt, self + 0xCu, edge_far - (f20 + static_cast<float>(signed_of(word(rt, child2 + 8u)))));
    } else {
        const float edge_near = float_at(rt, self + 8u);
        put_float(rt, frame.at(4u), edge_near + static_cast<float>(i14));
        put_float(rt, self + 8u, edge_near + (f20 + static_cast<float>(signed_of(word(rt, child2 + 8u)))));
    }
    if (u8_at(rt, frame.at(0u)) != 0u) {
        if (u8_at(rt, frame.at(2u)) != 0u) {
            put_float(rt, frame.at(0xCu), float_at(rt, self + 4u) + slot(0xCu));
        } else {
            put_float(rt, frame.at(4u), psp_mul(float_at(rt, self + 4u), slot(0x24u)) + slot(4u));
        }
    }
    if (u8_at(rt, frame.at(1u)) != 0u) {
        const float top = float_at(rt, self + 0x10u);
        const float g = (float_at(rt, self + 0x14u) - top) - f21;
        if (u8_at(rt, frame.at(3u)) != 0u) {
            put_float(rt, frame.at(0x10u), g + slot(0x10u));
            put_float(rt, frame.at(8u), top + static_cast<float>(i1c));
        } else {
            put_float(rt, frame.at(8u), (top + static_cast<float>(i1c)) + psp_mul(g, slot(0x28u)));
        }
    } else {
        const float bottom = float_at(rt, self + 0x14u);
        const float top = float_at(rt, self + 0x10u);
        if (0.0f < (bottom - top) - f21) {
            const float floor_y = top + static_cast<float>(i1c);
            if (slot(8u) < floor_y) {
                put_float(rt, frame.at(8u), floor_y);
            } else {
                const float ceiling_y = (bottom - static_cast<float>(i20)) - slot(0x10u);
                if (ceiling_y < slot(8u)) put_float(rt, frame.at(8u), ceiling_y);
            }
        } else {
            put_float(rt, frame.at(8u), top + static_cast<float>(i1c));
        }
    }
    const float x = slot(4u);
    const float y = slot(8u);
    const float w = slot(0xCu);
    const float h = slot(0x10u);
    call(rt, ctx, 0x08A1845Cu, {self, obj}, {x, y, w, h});
}

// Builds a list with one object per string that 0x08B36284 lists (0x08B36278 gives their number) and stores it in the
// holder `output`.
void func_08A4A960(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), output);
    const u32 scratch = frame.at(0u), parser_scratch = frame.at(1u), text = frame.at(4u);
    const u32 item = frame.at(8u), list = frame.at(0xCu);
    const u32 count = call(rt, ctx, 0x08B36278u);
    const u32 names = call(rt, ctx, 0x08B36284u);
    call(rt, ctx, 0x08A98C1Cu, {list, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 elements = word(rt, word(rt, list) + 0x14u);
            const u32 name = word(rt, names + index * 4u);
            const u32 destination = elements + index * 4u;
            call(rt, ctx, 0x08B85EB8u, {text, name, parser_scratch});
            call(rt, ctx, 0x08A6D2D4u, {item, text});
            ++index;
            if (destination != item) call(rt, ctx, guest::holder_reset, {destination, word(rt, item)});
            call(rt, ctx, guest::holder_destroy, {item});
            release_string_r162(rt, ctx, word(rt, text), scratch);
        } while (count != index);
    }
    give(ctx, output);
    if (output != list) call(rt, ctx, guest::holder_reset, {output, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// Builds one record per item of the list that the source object (*holder_slot) provides: a header text, a label chosen by
// the item's kind, and its two numbers; each record is pushed into a vector, then stored in `destination`. (count <= 0: nothing.)
void func_08A4BCF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (count <= 0) return;
    put(rt, frame.at(0x58u), destination);

    const u32 source = word(rt, holder_slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    const u32 list = frame.at(0x40u);
    call_virtual(rt, ctx, source, 0x0Cu, {list, source});

    const u32 total = call(rt, ctx, 0x08B0F82Cu, {word(rt, list)});
    if (signed_of(total) > 0) {
        put(rt, frame.at(0x54u), total);
        // The size is read back from the stack slot where the count was just stored.
        const u32 entries = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(word(rt, frame.at(0x54u))) * 0x40u});
        call(rt, ctx, 0x08B0F838u, {word(rt, list), entries, word(rt, frame.at(0x54u))});
        put(rt, frame.at(0x50u), entries);
        const u32 result = frame.at(0x44u);
        call(rt, ctx, 0x08A98A70u, {result});

        const u32 record = frame.at(0x48u);
        const u32 label = frame.at(0x4Cu);
        u32 entry = entries;
        for (u32 index = 0u; index != word(rt, frame.at(0x54u)); ++index, entry += 0x40u) {
            call(rt, ctx, 0x08A6BA44u, {record});
            const u32 name_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAF034u});
            const u32 name_text = frame.at(0x38u);
            call(rt, ctx, 0x08B85EB8u, {name_text, entry + 0x0Cu, frame.at(0x0Au)});
            const u32 name = frame.at(0x3Cu);
            call(rt, ctx, 0x08A6D2D4u, {name, name_text});
            if (name_field != name) call(rt, ctx, guest::holder_reset, {name_field, word(rt, name)});
            call(rt, ctx, guest::holder_destroy, {name});
            release_string_r162(rt, ctx, word(rt, name_text), frame.at(0x05u));

            call(rt, ctx, 0x08A6D2D4u, {label, 0x08CFF348u});
            u32 kind_string, literal_allocator, text, value, allocator;
            switch (word(rt, entry)) {
            case 2u:
                kind_string = 0x08CAF044u;
                literal_allocator = frame.at(0x08u);
                text = frame.at(0x28u);
                value = frame.at(0x2Cu);
                allocator = frame.at(0x03u);
                break;
            case 3u:
                kind_string = 0x08CAF050u;
                literal_allocator = frame.at(0x07u);
                text = frame.at(0x20u);
                value = frame.at(0x24u);
                allocator = frame.at(0x02u);
                break;
            case 1u:
                kind_string = 0x08CAF03Cu;
                literal_allocator = frame.at(0x09u);
                text = frame.at(0x30u);
                value = frame.at(0x34u);
                allocator = frame.at(0x04u);
                break;
            default:
                kind_string = 0x08CAF05Cu;
                literal_allocator = frame.at(0x06u);
                text = frame.at(0x18u);
                value = frame.at(0x1Cu);
                allocator = frame.at(0x01u);
                break;
            }
            call(rt, ctx, 0x08B85EB8u, {text, kind_string, literal_allocator});
            call(rt, ctx, 0x08A6D2D4u, {value, text});
            call(rt, ctx, guest::holder_reset, {label, word(rt, value)});
            call(rt, ctx, guest::holder_destroy, {value});
            release_string_r162(rt, ctx, word(rt, text), allocator);

            const u32 label_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAEFE0u});
            if (label_field != label) call(rt, ctx, guest::holder_reset, {label_field, word(rt, label)});

            // 0x08A83160 takes its 64-bit number in a2:a3.
            const u32 second_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAF004u});
            const u32 second_number = frame.at(0x14u);
            call(rt, ctx, 0x08A83160u, {second_number, 0u, word(rt, entry + 8u), 0u});
            if (second_field != second_number) {
                call(rt, ctx, guest::holder_reset, {second_field, word(rt, second_number)});
            }
            call(rt, ctx, guest::holder_destroy, {second_number});

            const u32 first_field = call(rt, ctx, 0x08A6BBE8u, {record, 0x08CAEFF4u});
            const u32 first_number = frame.at(0x10u);
            call(rt, ctx, 0x08A83160u, {first_number, 0u, word(rt, entry + 4u), 0u});
            if (first_field != first_number) {
                call(rt, ctx, guest::holder_reset, {first_field, word(rt, first_number)});
            }
            call(rt, ctx, guest::holder_destroy, {first_number});

            // Push a copy of the record into the vector at holder + 0x14 (end at +4, capacity at +8).
            const u32 holder = word(rt, result);
            if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF064u});
            const u32 vector = holder + 0x14u;
            const u32 element = frame.at(0x0Cu);
            call(rt, ctx, 0x08A76ABCu, {element, record});
            const u32 end = word(rt, vector + 4u);
            if (end == word(rt, vector + 8u)) {
                call(rt, ctx, 0x08B8A03Cu, {vector, word(rt, holder + 0x18u), element});
            } else if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, element});
                put(rt, vector + 4u, word(rt, vector + 4u) + 4u);
            } else {
                put(rt, vector + 4u, 4u);
            }
            call(rt, ctx, guest::holder_destroy, {element});
            call(rt, ctx, guest::holder_destroy, {label});
            call(rt, ctx, guest::holder_destroy, {record});
        }

        if (word(rt, frame.at(0x50u)) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, frame.at(0x50u))});
        give(ctx, result);
        if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
    }
    release_string_r162(rt, ctx, word(rt, list), frame.at(0x00u));
}

} // namespace st_08A18494
} // namespace gt::game

GT_DECOMP(0x08A18494u, gt::game::st_08A18494::func_08A18494, gt::ReturnKind::Word);
GT_DECOMP(0x08A4A960u, gt::game::st_08A18494::func_08A4A960, gt::ReturnKind::Word);
GT_DECOMP(0x08A4BCF0u, gt::game::st_08A18494::func_08A4BCF0, gt::ReturnKind::Word);
