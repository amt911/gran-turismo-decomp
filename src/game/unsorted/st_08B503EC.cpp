// Structured rewrites of functions from 08B503EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B503EC {

using namespace gt::game::structured;

// Evaluates 0x08B503AC(index, a, b, d) for the two indices (a1, a2): a tail call when their sum is even, else the call
// with the float result negated.
void func_08B503EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index_a = argument(ctx, 1);
    const u32 index_b = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    give(ctx, (index_a + index_b) & 1u);
    if (((index_a + index_b) & 1u) == 0u) {
        tail_call(ctx, 0x08B503ACu, {argument(ctx, 0), index_a, index_b, other});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const float result = call_float(rt, ctx, 0x08B503ACu, {argument(ctx, 0), index_a, index_b, other});
    give_float(ctx, -result);
}

// Same as 0x08B503EC with worker 0x08B504F4.
void func_08B50660(Runtime &rt, AllegrexContext &ctx) {
    const u32 index_a = argument(ctx, 1);
    const u32 index_b = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    give(ctx, (index_a + index_b) & 1u);
    if (((index_a + index_b) & 1u) == 0u) {
        tail_call(ctx, 0x08B504F4u, {argument(ctx, 0), index_a, index_b, other});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const float result = call_float(rt, ctx, 0x08B504F4u, {argument(ctx, 0), index_a, index_b, other});
    give_float(ctx, -result);
}

// Same as 0x08B503EC with worker 0x08B507FC.
void func_08B50900(Runtime &rt, AllegrexContext &ctx) {
    const u32 index_a = argument(ctx, 1);
    const u32 index_b = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    give(ctx, (index_a + index_b) & 1u);
    if (((index_a + index_b) & 1u) == 0u) {
        tail_call(ctx, 0x08B507FCu, {argument(ctx, 0), index_a, index_b, other});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const float result = call_float(rt, ctx, 0x08B507FCu, {argument(ctx, 0), index_a, index_b, other});
    give_float(ctx, -result);
}

// Classifies the 16-bit value at a1: 0x3C00 -> 3, 0x003C -> 2, 0xFEFF -> 2, 0xFFFE -> 3, anything else -> 1.
void func_08B51508(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = u16_at(rt, argument(ctx, 1));
    if (value == 0x3C00u) {
        give(ctx, 3u);
        return;
    }
    if (value < 0x3C01u) {
        give(ctx, value == 0x3Cu ? 2u : 1u);
        return;
    }
    if (value == 0xFEFFu) {
        give(ctx, 2u);
        return;
    }
    give(ctx, value == 0xFFFEu ? 3u : 1u);
}

// Calls 0x08B52148 with the word at object+0xC20 and 0x3E; returns its result.
void func_08B51754(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B52148u, {word(rt, object + 0xC20u), 0x3Eu});
}

// Tail call to 0x08B51898(1, 0xFFFF).
void func_08B518DC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B51898u, {1u, 0xFFFFu});
}

// Tail call to 0x08B51898(0, 0xFFFF).
void func_08B518E8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B51898u, {0u, 0xFFFFu});
}

// Tokenises the command record (a0: text at +0x20, lengths at +0x1C/+0x14, kind at +0x18, context at +0x10, callbacks at +4/+8)
// with 0x08B52238/0x08B51F38 into records at fp+0x28, copies the prefix and the C-string table to stack allocations and
// invokes the callbacks the kind selects (1: +4, 2: +8, 3: both). Returns 1 if handled, 0 for kind 0.
void func_08B518F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 command = argument(ctx, 0);
    gt::GuestVarFrame frame(ctx, 0x880u);
    const u32 fp = frame.base();
    u32 records = 0u;
    u32 previous = 0u;
    u32 state = 0u;
    u32 counter = 0xFFFFFFFFu;
    u32 limit = 0u;
    u32 cursor = fp + 0x28u;
    u32 quoted = 0u;
    put(rt, fp + 0x834u, command + 0x20u);
    call(rt, ctx, 0x08B52238u, {fp, command + 0x20u, word(rt, command + 0x1Cu), word(rt, command + 0x14u)});
    const u32 flag = word(rt, command + 0x18u) == 2u ? 1u : 0u;
    put(rt, fp + 0x830u, flag);
    limit = word(rt, command + 0x1Cu) - 1u;
    for (;;) {
        const u32 token = call(rt, ctx, 0x08B51F38u, {fp});
        if (token == 0u) break;
        const u32 text = word(rt, fp + 0x20u);
        s32 first = 0;
        if (u8_at(rt, token + 0xCu) != 0u) first = s8_at(rt, token + 0x04u);
        const u32 toggle = quoted ^ 1u;
        if (state == 1u && first == 0x3D) {
            put(rt, cursor + 4u, previous);
            cursor += 8u;
            records += 1u;
            put(rt, cursor, text);
            state = 2u;
        }
        if ((static_cast<u32>(first) ^ 0x22u) == 0u) quoted = toggle;
        if (quoted != 0u) {
            counter += 1u;
            previous = text;
            continue;
        }
        if (first == 0x20 || first == 0x09 || first == 0x0D || first == 0x0A) {
            if (limit == word(rt, command + 0x1Cu) - 1u) limit = counter;
            if (state >= 2u) {
                put(rt, cursor + 4u, previous);
                records += 1u;
                cursor += 8u;
            }
            put(rt, cursor, text);
            state = 1u;
        }
        counter += 1u;
        previous = text;
    }
    if (state >= 2u) {
        put(rt, fp + 0x28u + records * 8u + 4u, previous);
        records += 1u;
    }
    const u32 length = limit - flag;
    const u32 prefix = frame.alloca_bytes(length, 0x20u, 4u);
    call(rt, ctx, guest::memset, {prefix, 0u, length + 2u});
    call(rt, ctx, guest::memcpy, {prefix, word(rt, fp + 0x834u) + flag, length + 1u});
    const u32 words = records * 4u;
    const u32 table = frame.alloca_bytes(words, 0x22u, 4u);
    put(rt, table + words, 0u);
    u32 pointer_cursor = table;
    u32 record_cursor = fp + 0x2Cu;
    for (u32 i = 0u; i < records; ++i) {
        const u32 start = word(rt, record_cursor - 4u);
        const u32 end = word(rt, record_cursor);
        const u32 span = end - start;
        const u32 entry = frame.alloca_bytes(span, 0x1Fu, 4u);
        put(rt, pointer_cursor, entry);
        u32 copy_length = span;
        u32 source = start;
        if (s8_at(rt, start) == 0x22) {
            copy_length = span - 2u;
            source = start + 1u;
        }
        call(rt, ctx, guest::memcpy, {entry, source, copy_length});
        record_cursor += 8u;
        pointer_cursor += 4u;
        put8(rt, entry + copy_length, 0u);
    }
    const u32 kind = word(rt, command + 0x18u);
    const u32 base = word(rt, command + 0x10u);
    const u32 first_callback = word(rt, command + 0x04u);
    const u32 second_callback = word(rt, command + 0x08u);
    u32 answer;
    if (kind == 1u) {
        if (first_callback != 0u) call_pointer(rt, ctx, first_callback, {base, prefix, table});
        answer = 1u;
    } else if (kind == 2u) {
        if (second_callback != 0u) call_pointer(rt, ctx, second_callback, {base, prefix, table});
        answer = 1u;
    } else if (kind == 3u) {
        if (first_callback != 0u) call_pointer(rt, ctx, first_callback, {base, prefix, table});
        if (second_callback != 0u) call_pointer(rt, ctx, second_callback, {base, prefix, table});
        answer = 1u;
    } else {
        answer = kind == 0u ? 0u : 1u;
    }
    call(rt, ctx, 0x08B52284u, {fp});
    give(ctx, answer);
}

// Runs the token loop over state[0xC20] (a0): returns 1 unless state[0x14] == 1; reports text between '<' tokens to
// state[0xC], dispatches '!' to 0x08B51774, '?' to 0x08B51754 and other tokens to 0x08B51BF8 (depth +-1, 0 -> 5) plus
// 0x08B518F4; codes 0 (no token), 2 (no token after '<'), 3, 4, 5 as noted.
void func_08B51D60(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, state + 0x14u) != 1u) {
        give(ctx, 1u);
        return;
    }
    u32 fresh = 1u;
    u32 position = 0u;
    s32 depth = 0;
    for (;;) {
        const u32 token = call(rt, ctx, 0x08B51F38u, {word(rt, state + 0xC20u)});
        if (token == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 text = word(rt, state + 0xC20u);
        const u32 last = word(rt, text + 0x20u) - 1u;
        s32 kind = 0;
        if (u8_at(rt, token + 0xCu) != 0u) kind = s8_at(rt, token + 0x04u);
        if (fresh != 0u) position = last;
        fresh = 0u;
        if (kind != 0x3C) continue;
        if (depth > 0 && position != last) {
            const u32 callback = word(rt, state + 0xCu);
            if (callback != 0u) call_pointer(rt, ctx, callback, {word(rt, state + 0x10u), position, last - position});
        }
        const u32 next = call(rt, ctx, 0x08B51F38u, {word(rt, state + 0xC20u)});
        if (next == 0u) {
            give(ctx, 2u);
            return;
        }
        s32 next_kind = 0;
        if (u8_at(rt, next + 0xCu) != 0u) next_kind = s8_at(rt, next + 0x04u);
        if (next_kind == 0x21) {
            if (call(rt, ctx, 0x08B51774u, {state}) == 0u) {
                give(ctx, 4u);
                return;
            }
        } else if (next_kind == 0x3F) {
            if (call(rt, ctx, 0x08B51754u, {state}) == 0u) {
                give(ctx, 3u);
                return;
            }
        } else {
            const u32 code = call(rt, ctx, 0x08B51BF8u, {state});
            if (code == 1u) {
                depth += 1;
            } else if (code == 2u) {
                depth -= 1;
            } else if (code == 0u) {
                give(ctx, 5u);
                return;
            }
            call(rt, ctx, 0x08B518F4u, {state});
        }
        fresh = 1u;
    }
}

} // namespace st_08B503EC
} // namespace gt::game

GT_DECOMP(0x08B503ECu, gt::game::st_08B503EC::func_08B503EC, gt::ReturnKind::Float);
GT_DECOMP(0x08B50660u, gt::game::st_08B503EC::func_08B50660, gt::ReturnKind::Float);
GT_DECOMP(0x08B50900u, gt::game::st_08B503EC::func_08B50900, gt::ReturnKind::Float);
GT_DECOMP(0x08B51508u, gt::game::st_08B503EC::func_08B51508, gt::ReturnKind::Word);
GT_DECOMP(0x08B51754u, gt::game::st_08B503EC::func_08B51754, gt::ReturnKind::Word);
GT_DECOMP(0x08B518DCu, gt::game::st_08B503EC::func_08B518DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B518E8u, gt::game::st_08B503EC::func_08B518E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B518F4u, gt::game::st_08B503EC::func_08B518F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B51D60u, gt::game::st_08B503EC::func_08B51D60, gt::ReturnKind::Word);
