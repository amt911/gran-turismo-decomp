// Structured rewrites of functions from 08B15EBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B15EBC {

using namespace gt::game::structured;

// Allocates a 0x138-byte object (0x08B62344), builds it (0x08B15C84) and initialises it with self (0x08B0EA48); on success
// its +0x30 is 0x08B15AC8, byte +0x68 is 1 and +0x34 is 0, otherwise the object is released through virtual +4. v0 = the object or 0.
void func_08B15EBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x138u});
    call(rt, ctx, 0x08B15C84u, {object});
    const u32 ok = call(rt, ctx, 0x08B0EA48u, {object, self});
    if (ok != 0u) {
        put(rt, object + 0x30u, 0x08B15AC8u);
        put8(rt, object + 0x68u, 1u);
        put(rt, object + 0x34u, 0u);
        give(ctx, object);
    } else {
        if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
        give(ctx, 0u);
    }
}

// Constructor of the 0xA8-byte object self: runs the base 0x08B11830 with the same arguments, then stores the vtable
// 0x08CD90B8, a3 at +0x10 and a1 / a2 at +0xA0 / +0xA4. Returns the vtable address in v0.
void func_08B165AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B11830u, {self, first, second, third});
    put(rt, self + 0x10u, third);
    put(rt, self, 0x08CD90B8u);
    put(rt, self + 0xA0u, first);
    put(rt, self + 0xA4u, second);
    give(ctx, 0x08CD90B8u);
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xC0 when record+0x7C is 0xA else
// virtual +0xC4 (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the 0x08B17A98 result.
void func_08B16824(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 second;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 0xAu) {
            answer = call_virtual(rt, ctx, self, 0xC0u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xC4u, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {second});
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xB8 when record+0x7C is 8 else
// virtual +0xBC (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the 0x08B17A98 result.
void func_08B16B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    u32 second;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 handle = call_virtual(rt, ctx, self, 0xA0u, {self});
        second = call(rt, ctx, 0x08B17A98u, {handle});
        const u32 kind = word(rt, record + 0x7Cu);
        u32 answer;
        if (kind == 8u) {
            answer = call_virtual(rt, ctx, self, 0xB8u, {self, second, second});
        } else {
            answer = call_virtual(rt, ctx, self, 0xBCu, {self, second, second});
        }
        put(rt, record + 0xA8u, answer);
    }
    tail_call(ctx, 0x08B17AA8u, {second});
}

// Runs the base constructor 0x08B11830 on self, stores the vtable 0x08CD91C8 and tail-calls 0x08C4C82C on self+0xA0.
void func_08B17C44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B11830u, {self});
        put(rt, self, 0x08CD91C8u);
    }
    tail_call(ctx, 0x08C4C82Cu, {self + 0xA0u});
}

// Zeroes the 24-byte record at a0 (three 8-byte entries); v0 = self+4, v1 = self+0xC, a1 = self+0x14, a2 = self+8, a3 = self+0x10.
void func_08B17E18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (u32 offset = 0u; offset < 24u; offset += 4u) put(rt, self + offset, 0u);
    give(ctx, self + 4u);
}

// Zeroes the 24-byte record at a0 (three 8-byte entries); v0 = self+4, v1 = self+0xC, a1 = self+0x14, a2 = self+8, a3 = self+0x10.
void func_08B17E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (u32 offset = 0u; offset < 24u; offset += 4u) put(rt, self + offset, 0u);
    give(ctx, self + 4u);
}

// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34), copies
// source+0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, sets byte +0x28, zeroes +0x1874, derives
// +0x1868/+0x1870 (the word at +0x1860 halved) and +0x186C (the base plus the second entry's); v0 ends as that sum.
void func_08B17F30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B26AD4u, {self});
    put(rt, self, 0x08CD9270u);
    call(rt, ctx, 0x08B28D34u, {self + 0x182Cu});
    put(rt, self + 0x1858u, 0u);
    const u32 entries = self + 0x1864u;
    put(rt, self + 0x1860u, word(rt, source + 4u));
    put(rt, self + 0x185Cu, word(rt, source));
    u32 cursor = entries;
    for (u32 remaining = 2u; remaining != 0u; --remaining) {
        put(rt, cursor, 0u);
        put(rt, cursor + 4u, 0u);
        cursor += 8u;
    }
    const u32 half = word(rt, self + 0x1860u) >> 1;
    put8(rt, self + 0x28u, 1u);
    put(rt, self + 0x1874u, 0u);
    put(rt, self + 0x1868u, half);
    put(rt, self + 0x1870u, half);
    const u32 base = word(rt, self + 0x185Cu);
    const u32 sum = base + word(rt, entries + 4u);
    put(rt, self + 0x186Cu, sum);
    put(rt, self + 0x1864u, base);
    give(ctx, sum);
}

// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34), copies
// source+0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, sets byte +0x28, zeroes +0x1874, derives
// +0x1868/+0x1870 (the word at +0x1860 halved) and +0x186C (the base plus the second entry's); v0 ends as that sum.
void func_08B18264(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B26AD4u, {self});
    put(rt, self, 0x08CD9270u);
    call(rt, ctx, 0x08B28D34u, {self + 0x182Cu});
    put(rt, self + 0x1858u, 0u);
    const u32 entries = self + 0x1864u;
    put(rt, self + 0x1860u, word(rt, source + 4u));
    put(rt, self + 0x185Cu, word(rt, source));
    u32 cursor = entries;
    for (u32 remaining = 2u; remaining != 0u; --remaining) {
        put(rt, cursor, 0u);
        put(rt, cursor + 4u, 0u);
        cursor += 8u;
    }
    const u32 half = word(rt, self + 0x1860u) >> 1;
    put8(rt, self + 0x28u, 1u);
    put(rt, self + 0x1874u, 0u);
    put(rt, self + 0x1868u, half);
    put(rt, self + 0x1870u, half);
    const u32 base = word(rt, self + 0x185Cu);
    const u32 sum = base + word(rt, entries + 4u);
    put(rt, self + 0x186Cu, sum);
    put(rt, self + 0x1864u, base);
    give(ctx, sum);
}

// Fills the 0x20-byte record a0 for the path a1: after 0x08B0CE58, 0x08C7A848 stats the path into a frame block (mode at +0,
// 64-bit size at +8/+0xC). A negative status stores 0x08B1830C(status) at +0 and ends. Otherwise the record gets kind at +4
// (0 on an error, 3 for a FIFO, 1 for a directory or a short file, 2 for a recognised header), flag at +8 (1 for a header),
// value at +0x10 (negated second header word), 0 at +0x14, size at +0x18/+0x1C and 0 at +0. v0 = the record.
void func_08B1837C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    call(rt, ctx, 0x08B0CE58u, {record, path});
    const u32 status = call(rt, ctx, 0x08C7A848u, {path, frame.at(0u)});
    u32 size_low = word(rt, frame.at(8u));
    u32 size_high = word(rt, frame.at(0xCu));
    u32 value = size_low;
    u32 kind;
    u32 flag;
    if (status != 0u) {
        if (static_cast<s32>(status) < 0) {
            const u32 error = call(rt, ctx, 0x08B1830Cu, {status});
            put(rt, record, error);
            give(ctx, record);
            return;
        }
        kind = 0u;
        flag = 0u;
    } else if ((word(rt, frame.at(0u)) & 0xF000u) == 0x1000u) {
        kind = 3u;
        flag = 0u;
    } else if ((static_cast<s32>(size_high) <= 0 && size_high != 0u) || (size_high == 0u && size_low < 9u)) {
        kind = 1u;
        flag = 0u;
    } else {
        kind = 1u;
        flag = 0u;
        const u32 descriptor = call(rt, ctx, 0x08B33C0Cu, {path, 1u, 0u});
        const u32 buffer = (frame.at(0x97u)) & ~0x3Fu;
        if (static_cast<s32>(descriptor) < 0) {
            size_low = word(rt, frame.at(8u));
            size_high = word(rt, frame.at(0xCu));
        } else {
            bool recognised = false;
            if (call(rt, ctx, 0x08B33D3Cu, {descriptor, buffer, 8u}) == 8u) {
                const u32 first = unaligned_word(rt, buffer);
                if (first == 0xFFF7EEC5u || first == 0xFEFDDB45u) {
                    const u32 second = unaligned_word(rt, buffer + 4u);
                    value = 0u - second;
                    recognised = true;
                }
            }
            call(rt, ctx, 0x08B33A24u, {descriptor});
            size_low = word(rt, frame.at(8u));
            if (recognised) {
                kind = 2u;
                flag = 1u;
            }
            size_high = word(rt, frame.at(0xCu));
        }
    }
    put(rt, record + 4u, kind);
    put(rt, record + 8u, flag);
    put(rt, record + 0x10u, value);
    put(rt, record + 0x14u, 0u);
    put(rt, record + 0x18u, size_low);
    put(rt, record + 0x1Cu, size_high);
    put(rt, record, 0u);
    give(ctx, record);
}

// Finds the object's entry in the list at 0x08D688FC (next at +4, text at +8): the result of 0x08B18FA8(self) when it is not
// zero, otherwise the entry whose text matches self (equal, or a prefix followed by ':') by 0x08B35F60 / 0x08B35FD8, or 0.
void func_08B19030(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08B18FA8u, {self});
    if (found != 0u) return;
    const u32 key = call(rt, ctx, guest::strlen, {self});
    const u32 head = word(rt, 0x08D688FCu);
    if (head != 0u) {
        u32 node = head;
        for (;;) {
            const u32 text = word(rt, node + 8u);
            const u32 length = call(rt, ctx, guest::strlen, {text});
            bool match = false;
            if (length >= key) {
                if (length == key) {
                    match = call(rt, ctx, guest::strcmp, {text, self}) == 0u;
                } else {
                    const u32 suffix = text + (length - key);
                    if (s8_at(rt, suffix - 1u) == 0x3A) match = call(rt, ctx, guest::strcmp, {suffix, self}) == 0u;
                }
            }
            if (match) {
                give(ctx, node);
                return;
            }
            node = word(rt, node + 4u);
            if (node == 0u) break;
        }
    }
    give(ctx, 0u);
}

} // namespace st_08B15EBC
} // namespace gt::game

GT_DECOMP(0x08B15EBCu, gt::game::st_08B15EBC::func_08B15EBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B165ACu, gt::game::st_08B15EBC::func_08B165AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B16824u, gt::game::st_08B15EBC::func_08B16824, gt::ReturnKind::Word);
GT_DECOMP(0x08B16B1Cu, gt::game::st_08B15EBC::func_08B16B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B17C44u, gt::game::st_08B15EBC::func_08B17C44, gt::ReturnKind::Word);
GT_DECOMP(0x08B17E18u, gt::game::st_08B15EBC::func_08B17E18, gt::ReturnKind::Void);
GT_DECOMP(0x08B17E84u, gt::game::st_08B15EBC::func_08B17E84, gt::ReturnKind::Void);
GT_DECOMP(0x08B17F30u, gt::game::st_08B15EBC::func_08B17F30, gt::ReturnKind::Word);
GT_DECOMP(0x08B18264u, gt::game::st_08B15EBC::func_08B18264, gt::ReturnKind::Word);
GT_DECOMP(0x08B1837Cu, gt::game::st_08B15EBC::func_08B1837C, gt::ReturnKind::Word);
GT_DECOMP(0x08B19030u, gt::game::st_08B15EBC::func_08B19030, gt::ReturnKind::Word);
