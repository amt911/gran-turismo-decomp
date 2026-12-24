// Structured rewrites of functions from 08B14E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B14E34_r2091 {

using namespace gt::game::structured;

namespace {

static void copy_words_r2091(Runtime &rt, u32 target, u32 source, u32 count) {
    for (u32 i = 0u; i != count; ++i) put(rt, target + i * 4u, word(rt, source + i * 4u));
}

} // namespace

// Builds a 0x3C-byte record in the frame with 0x08B18534(name, entries, capacity, flag) (arguments 2 to 5) and copies it to target. Returns target.
void func_08B14E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 name = argument(ctx, 2);
    const u32 entries = argument(ctx, 3);
    const u32 capacity = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B18534u, {frame.at(0u), name, entries, capacity, flag});
    copy_words_r2091(rt, target, frame.at(0u), 15u);
    give(ctx, target);
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xC0 when record+0x7C is 0xA else
// virtual +0xC4 (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the +0xA0 result.
void func_08B16824(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 handle;
    {
        GuestFrame frame(ctx, 0x10u);
        handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        const u32 second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 0xAu) {
            answer = call_virtual(rt, ctx, self, 0xC0u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xC4u, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {handle});
}

// Reads the directory `name` (argument 1) into up to `capacity` (argument 3) 64-byte entries at argument 2 (null: only counts);
// argument 4 set also parses the value of each entry that is not type 3. Error at +0 and count at +0x10 of argument 0.
void func_08B18534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 entries = argument(ctx, 2);
    const u32 capacity = argument(ctx, 3);
    const u32 parse_values = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x330u);
    const u32 result = frame.at(0u);      // copy of the parse result
    const u32 builder = frame.at(0x40u);  // {buffer, capacity, length}, the 0x100-byte buffer follows
    const u32 record = frame.at(0x150u);  // type at +0, value at +8, name at +0x58
    const u32 entry_name = frame.at(0x1A8u);
    const u32 parsed = frame.at(0x2B0u);

    put(rt, frame.at(0x2F0u), parse_values);
    call(rt, ctx, 0x08B0CE58u, {self});
    const u32 handle = call(rt, ctx, 0x08C7A850u, {name});
    if (signed_of(handle) < 0) {
        put(rt, self, call(rt, ctx, 0x08B1830Cu, {handle}));
        give(ctx, self);
        return;
    }
    const u32 count = entries != 0u ? capacity : 0xFFFFFFFFu;
    put(rt, self + 0x10u, count);
    put(rt, self + 0x14u, 0u);
    if (count != 0u) {
        u32 index = 0u;
        do {
            put(rt, frame.at(0x2A8u), 0u);
            const u32 status = call(rt, ctx, 0x08C7A858u, {handle, record});
            if (signed_of(status) < 0) {
                put(rt, self, call(rt, ctx, 0x08B1830Cu, {status}));
                break;
            }
            if (status == 0u) {
                put(rt, self + 0x10u, index);
                put(rt, self + 0x14u, 0u);
                break;
            }
            // Two names are skipped: they take no index.
            if (call(rt, ctx, 0x08B35FD8u, {entry_name, 0x08CB4C0Cu}) == 0u) {
                continue;
            }
            if (call(rt, ctx, 0x08B35FD8u, {entry_name, 0x08CB4C10u}) == 0u) {
                continue;
            }
            if (entries != 0u) {
                const u32 entry = entries + index * 64u;
                const u32 type = word(rt, record) & 0xF000u;
                put(rt, entry, 0u);
                if (type == 0x1000u) {
                    put(rt, entry, 3u);
                } else if (type == 0x2000u) {
                    put(rt, entry, 1u);
                }
                const u32 size = word(rt, frame.at(0x158u));
                put(rt, entry + 8u, size);
                put(rt, entry + 4u, size);
                call(rt, ctx, 0x08B7C830u, {entry + 0xCu, entry_name, 0x33u});
                if (word(rt, frame.at(0x2F0u)) != 0u && word(rt, entry) != 3u) {
                    put(rt, builder + 4u, 0x100u);
                    put(rt, builder, frame.at(0x4Cu));
                    put(rt, builder + 8u, 0u);
                    put8(rt, frame.at(0x4Cu), 0u);
                    call(rt, ctx, 0x08B1CBFCu, {builder, name});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, 0x08CB4C14u});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, entry + 0xCu});
                    call(rt, ctx, 0x08B1837Cu, {parsed, word(rt, builder)});
                    copy_words_r2091(rt, result, parsed, 15u);
                    if (word(rt, result) != 0u) {
                        put(rt, entry + 8u, 0u);
                        put(rt, entry, 0u);
                        put(rt, entry + 4u, 0u);
                    } else {
                        const u32 attributes = word(rt, result + 8u);
                        const u32 parsed_size = word(rt, result + 0x10u);
                        put(rt, entry, 1u);
                        put(rt, entry + 8u, parsed_size);
                        if ((attributes & 1u) != 0u) {
                            const u32 parsed_value = word(rt, result + 0x18u);
                            put(rt, entry, 2u);
                            put(rt, entry + 4u, parsed_value);
                        }
                    }
                }
            }
            ++index;
        } while (index < count);
    }
    call(rt, ctx, 0x08C7A860u, {handle});
    give(ctx, self);
}

// Finds the object's entry in the list at 0x08D688FC (next at +4, text at +8): the result of 0x08B18FA8(self) when it is not
// zero, otherwise the entry whose text matches self (equal, or a prefix followed by ':') by 0x08B35F60 / 0x08B35FD8, or 0.
void func_08B19030(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08B18FA8u, {self});
    if (found != 0u) {
        give(ctx, found);
        return;
    }
    u32 node = word(rt, 0x08D688FCu);
    const u32 key = call(rt, ctx, guest::strlen, {self});
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const u32 text = word(rt, node + 8u);
        const u32 length = call(rt, ctx, guest::strlen, {text});
        if (length >= key) {
            if (length == key) {
                if (call(rt, ctx, guest::strcmp, {text, self}) == 0u) break;
            } else if (s8_at(rt, text + (length - key) - 1u) == 0x3A) {
                if (call(rt, ctx, guest::strcmp, {text + (length - key), self}) == 0u) break;
            }
        }
        node = word(rt, node + 4u);
        if (node == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, node);
}

// Dispatches on selector (a1) for the object self (a0) with first (a2), second (a3), third (t0): 2 checks the step
// (byte +6 clear requires second == 8 and third == *(self+0x10000+0x9638..0x963C) with the high word non-negative,
// else tail-calls 0x08B2FBEC; byte +7 set runs 0x08B2FE44 and returns if it is still set,
// otherwise tail-calls 0x08B30A6C);
// 3, 8, 10 run 0x08B2F5D0 and 0x08B31150 then tail-call 0x08B3120C;
// 7 runs 0x08B2FA04, 0x08B3120C, 0x08B31328 then tail-calls 0x08B30A6C; 9 tail-calls 0x08B2F70C(self, 8); the rest
// tail-call 0x08B30A6C.
void func_08B3141C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (selector >= 0xBu) {
        give(ctx, 0u);
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    }
    give(ctx, 0x08C93B08u + selector * 4u);  // the jump table entry
    switch (selector) {
    case 2u: {
        if (u8_at(rt, self + 6u) == 0u) {
            const u32 base = self + 0x10000u;
            const u32 high = word(rt, base + 0x963Cu);
            const u32 low = word(rt, base + 0x9638u);
            // v0 is the last value the checks loaded.
            u32 checked = base;
            bool matches = false;
            if (signed_of(high) >= 0) {
                checked = 8u;
                if (second == 8u) {
                    checked = word(rt, third);
                    if (checked == low) {
                        checked = word(rt, third + 4u);
                        matches = checked == high;
                    }
                }
            }
            if (!matches) {
                give(ctx, checked);
                tail_call(ctx, 0x08B2FBECu, {self, first, 0u, 0u});
                return;
            }
        }
        if (u8_at(rt, self + 7u) != 0u) {
            call(rt, ctx, 0x08B2FE44u, {self, first, 0u, 0u});
            const u32 flag = u8_at(rt, self + 7u);
            if (flag != 0u) {
                give(ctx, flag);
                return;
            }
        }
        give(ctx, 0u);
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    }
    case 3u:
    case 8u:
    case 10u:
        call(rt, ctx, 0x08B2F5D0u, {self, first});
        call(rt, ctx, 0x08B31150u, {self, first});
        tail_call(ctx, 0x08B3120Cu, {self});
        return;
    case 7u:
        call(rt, ctx, 0x08B2FA04u, {self, first});
        call(rt, ctx, 0x08B3120Cu, {self});
        call(rt, ctx, 0x08B31328u, {self, first});
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    case 9u:
        tail_call(ctx, 0x08B2F70Cu, {self, 8u});
        return;
    default:
        tail_call(ctx, 0x08B30A6Cu, {self, selector, first, second, third});
        return;
    }
}

// Walks the list that 0x08C7AEF8 returns for the record at a0 (whose word +4 must be 2) and copies up to a2 entries of
// 0x14 bytes into the output at a1: word +4 to +0, words +8..+0xF to +4, and the six bytes at +0x10 to +0xC. Returns
// -1 when the record is not of type 2, 0 for an empty or failed list, else the number of entries copied.
void func_08B31FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1F0u);
    u32 written = 0xFFFFFFFFu;
    if (word(rt, record + 4u) == 2u) {
        put(rt, frame.at(0u), 0u);
        const s32 status = signed_of(call(rt, ctx, 0x08C7AEF8u, {frame.at(0u), 0u}));
        if (status >= 0) {
            if (word(rt, frame.at(0u)) == 0u) {
                written = 0u;
            } else {
                const s32 second_status = signed_of(call(rt, ctx, 0x08C7AEF8u, {frame.at(0u), frame.at(4u)}));
                if (second_status >= 0 && word(rt, frame.at(0u)) != 0u) {
                    u32 node = frame.at(4u);  // the first entry is in the buffer itself
                    u32 dest = out;
                    u32 copied = 0u;
                    for (;;) {
                        put(rt, dest, word(rt, node + 4u));
                        call(rt, ctx, 0x08B7C830u, {dest + 4u, node + 8u, 8u});
                        put_unaligned(rt, dest + 0xCu, unaligned_word(rt, node + 0x10u));
                        put8(rt, dest + 0x10u, u8_at(rt, node + 0x14u));
                        put8(rt, dest + 0x11u, u8_at(rt, node + 0x15u));
                        ++copied;
                        dest += 0x14u;
                        if (copied == count) break;
                        node = word(rt, node);
                        if (node == 0u) break;
                    }
                    written = copied;
                } else if (second_status >= 0) {
                    written = 0u;
                }
            }
        }
    }
    give(ctx, written);
}

} // namespace st_08B14E34_r2091
} // namespace gt::game

GT_DECOMP(0x08B14E34u, gt::game::st_08B14E34_r2091::func_08B14E34, gt::ReturnKind::Word);
GT_DECOMP(0x08B16824u, gt::game::st_08B14E34_r2091::func_08B16824, gt::ReturnKind::Word);
GT_DECOMP(0x08B18534u, gt::game::st_08B14E34_r2091::func_08B18534, gt::ReturnKind::Word);
GT_DECOMP(0x08B19030u, gt::game::st_08B14E34_r2091::func_08B19030, gt::ReturnKind::Word);
GT_DECOMP(0x08B3141Cu, gt::game::st_08B14E34_r2091::func_08B3141C, gt::ReturnKind::Word);
GT_DECOMP(0x08B31FACu, gt::game::st_08B14E34_r2091::func_08B31FAC, gt::ReturnKind::Word);
