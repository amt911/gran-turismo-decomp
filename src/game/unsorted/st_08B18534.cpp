// Structured rewrites of functions from 08B18534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18534 {

using namespace gt::game::structured;

namespace {

// Copies `count` words (rounded up to a pair of words, 16 bytes at a time) from `source` to `destination`.
static void copy_words_r411(Runtime &rt, u32 destination, u32 source, u32 count) {
    u32 offset = 0u;
    while (offset < count) {
        put(rt, destination + offset * 4u, word(rt, source + offset * 4u));
        put(rt, destination + offset * 4u + 4u, word(rt, source + offset * 4u + 4u));
        offset += 2u;
    }
}

} // namespace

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
                give(ctx, self);
                return;
            }
            if (status == 0u) {
                put(rt, self + 0x10u, index);
                put(rt, self + 0x14u, 0u);
                break;
            }
            // Two names are skipped without counting.
            if (call(rt, ctx, 0x08B35FD8u, {entry_name, 0x08CB4C0Cu}) == 0u) {
                ++index;
                continue;
            }
            if (call(rt, ctx, 0x08B35FD8u, {entry_name, 0x08CB4C10u}) == 0u) {
                ++index;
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
                if (parse_values != 0u && word(rt, entry) != 3u) {
                    put(rt, builder + 4u, 0x100u);
                    put(rt, builder, frame.at(0x4Cu));
                    put(rt, builder + 8u, 0u);
                    put8(rt, frame.at(0x4Cu), 0u);
                    call(rt, ctx, 0x08B1CBFCu, {builder, name});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, 0x08CB4C14u});
                    call(rt, ctx, 0x08B1CD8Cu, {builder, entry + 0xCu});
                    call(rt, ctx, 0x08B1837Cu, {parsed, word(rt, builder)});
                    copy_words_r411(rt, result, parsed, 15u);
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
    const u32 key = call(rt, ctx, guest::strlen, {self});
    u32 node = word(rt, 0x08D688FCu);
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

// Reads the console's MAC address into the 6-byte buffer `out` (a1) when `length` (a2) is at least 6: calls
// sceWlanGetEtherAddr (0x08C7B1F0) into a stack buffer and copies the six bytes on success. Returns 1 on success, 0 otherwise.
void func_08B31C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    if (length >= 6u) {
        if (call(rt, ctx, 0x08C7B1F0u, {frame.at(0u)}) == 0u) {
            put_unaligned(rt, out, unaligned_word(rt, frame.at(0u)));
            put8(rt, out + 4u, u8_at(rt, frame.at(4u)));
            put8(rt, out + 5u, u8_at(rt, frame.at(5u)));
            result = 1u;
        }
    }
    give(ctx, result);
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
                u32 node = word(rt, frame.at(0u));
                if (second_status >= 0 && node != 0u) {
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
                } else {
                    written = 0u;
                }
            }
        }
    }
    give(ctx, written);
}

// Polls 0x08B2DE00 (a0 = 100000 on every call) and calls 0x08B2E2B8 while it answers non-zero.
void func_08B33AF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 busy = call(rt, ctx, 0x08B2DE00u, {100000u});
    while (busy != 0u) {
        call(rt, ctx, 0x08B2E2B8u, {100000u});
        busy = call(rt, ctx, 0x08B2DE00u, {100000u});
    }
}

// Parses a value through 0x08B38A84/0x08B38A14 into the out-word at a1, cleared along with a2 first; returns 5 for a
// closing 0x7D token, 0xE otherwise.
void func_08B38B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_a = argument(ctx, 1);
    const u32 out_b = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out_a, 0u);
    put(rt, out_b, 0u);
    if (call(rt, ctx, 0x08B38A84u, {self}) == 0u) {
        give(ctx, 0xEu);
        return;
    }
    const u32 token = call(rt, ctx, 0x08B38A14u, {self});
    if (token == 0xFFFFFFFFu) {
        give(ctx, 0xEu);
        return;
    }
    if (token == 0x2Cu) {
        if (call(rt, ctx, 0x08B38A84u, {self}) == 0u) {
            give(ctx, 0xEu);
            return;
        }
    } else {
        const u32 value = word(rt, out_a);
        call(rt, ctx, 0x08B388FCu, {self, value, out_b});
    }
    const u32 kind = call(rt, ctx, 0x08B38A14u, {self});
    if (kind == 0xFFFFFFFFu) {
        give(ctx, 0xEu);
        return;
    }
    give(ctx, kind == 0x7Du ? 5u : 0xEu);
}

} // namespace st_08B18534
} // namespace gt::game

GT_DECOMP(0x08B18534u, gt::game::st_08B18534::func_08B18534, gt::ReturnKind::Word);
GT_DECOMP(0x08B19030u, gt::game::st_08B18534::func_08B19030, gt::ReturnKind::Word);
GT_DECOMP(0x08B31C14u, gt::game::st_08B18534::func_08B31C14, gt::ReturnKind::Word);
GT_DECOMP(0x08B31FACu, gt::game::st_08B18534::func_08B31FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33AF4u, gt::game::st_08B18534::func_08B33AF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B38B40u, gt::game::st_08B18534::func_08B38B40, gt::ReturnKind::Word);
