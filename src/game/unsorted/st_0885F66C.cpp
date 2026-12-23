// Structured rewrites of functions from 0885F66C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885F66C {

using namespace gt::game::structured;

// Looks up the object at a0->[0x5AC] through 0x088DA588; when one is found it asks 0x088DB6E4 (object, key) and
// tail-calls the vtable +0x34 method of that object (object, result); otherwise it returns 0x088DA588's result.
void func_0885F66C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    u32 target = 0u;
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, word(rt, self) + 0x5ACu);
        found = call(rt, ctx, 0x088DA588u, {object});
        if (found != 0u) {
            const u32 extra = call(rt, ctx, 0x088DB6E4u, {object, key});
            const u32 table = word(rt, found);
            target = word(rt, table + 0x34u);
            if (target != 0u) tail_call(ctx, target, {found, extra});
        }
    }
    if (target == 0u) give(ctx, found);
}

// For two 0x30-byte records (a2, a2+0x30): 0x088D698C(this->[0x5AC]) is called, and if positive 0x08897130(record, n);
// unless 0x088977D4(record) == -1, 0x0889715C(record, t1 byte) and 0x088975B4(record, t0 < 0 ? 0 : t0) run, then
// 0x0885DF24(this, index, a3, record, i, flag) with the flag from a2/out-of-line selection table. Tail-calls 0x088F8A84.
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const s32 count_input = static_cast<s32>(argument(ctx, 4));
    const u32 first_flag = argument(ctx, 5) & 0xFFu;
    const u32 second_flag = argument(ctx, 6) & 0xFFu;
    const s32 negative = count_input < 0 ? 1 : 0;
    const u32 count = negative != 0 ? 0u : static_cast<u32>(count_input);
    {
        GuestFrame frame(ctx, 0x40u);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            if (static_cast<s32>(found) > 0) call(rt, ctx, 0x08897130u, {record, found});
            if (call(rt, ctx, 0x088977D4u, {record}) != 0xFFFFFFFFu) {
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, static_cast<u32>(negative)});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = s8_at(rt, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(rt, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, value, record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        tail_call(ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, count});
    }
}

// Replaces a0 by a0->[0] and tail-calls the method at vtable slot 0x1C (v0 holds the vtable, as the asm leaves it).
void func_08860058(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1Cu);
    give(ctx, table);
    tail_call(ctx, target, {object});
}

// If block (a2) exists and its signed byte +3 is not -1, calls 0x08860AD0(self, a1, code); then tail-calls
// 0x088D7560(self->[0]->[0x5AC], a1, block).
void func_08860AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        if (block != 0u) {
            const s32 code = s8_at(rt, block + 3u);
            if (code != -1) call(rt, ctx, 0x08860AD0u, {self, arg, static_cast<u32>(code)});
        }
        tail_call(ctx, 0x088D7560u, {word(rt, word(rt, self) + 0x5ACu), arg, block});
    }
}

// Rebuilds the request/part records for entry `index` of engine a0 from `source` (a2) under `mode` (a3): fills the
// request with 0x08866510, merges the source, copies or resolves the entry, rebuilds/registers it, stores the entry
// through 0x088A26E0 and reports to the 0x0888A9B8 informer when allowed. Returns the stored value (0 if none).
void func_08860C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 engine = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    GuestFrame frame(ctx, 0xE0u);
    const u32 record = engine + index * 0x50u + 0x4120u;
    const u32 request = frame.at(0u);
    const u32 pair = frame.at(0x18u);
    const u32 parts = frame.at(0x50u);

    call(rt, ctx, 0x088A79ACu, {request, 0u});
    for (u32 part = parts; part != parts + 0x60u; part += 0x30u) call(rt, ctx, 0x08897B8Cu, {part});

    put(rt, request + 8u, 0u);
    put(rt, request + 0xCu, 0u);
    put8(rt, request + 0x10u, 0u);
    put8(rt, request + 0x11u, 0u);
    call(rt, ctx, 0x08866510u, {word(rt, record + 0x44u), word(rt, record + 0x48u), pair, request, parts});
    if (source != 0u) call(rt, ctx, 0x088A6C18u, {request, source});

    if (u8_at(rt, record + 0x18u) != 0u) {
        put(rt, record + 0x24u, static_cast<u32>(s8_at(rt, request + 0x23u)));
        for (u32 k = 0u; k < 2u; ++k) put8(rt, record + 4u + k, u8_at(rt, request + 0x38u + k));
    } else {
        const u32 entry = word(rt, word(rt, engine + 0x3F50u)) + static_cast<u32>(s16_at(rt, record + 0x1Eu)) * 0x188u;
        put8(rt, request + 0x23u, word(rt, record + 0x24u) & 0xFFu);
        for (u32 k = 0u; k < 2u; ++k) {
            const u32 value = u8_at(rt, entry + 0x44u + k * 4u);
            put8(rt, pair + 0x20u + k, value);
            put8(rt, record + 4u + k, value);
        }
        call(rt, ctx, 0x0885DD1Cu, {entry, request});
        put8(rt, entry + 0x15u, 0u);
    }
    put8(rt, request + 0x20u, 1u);
    put(rt, request + 0x1Cu, 0u);

    if (mode == 0xFFFFFFFFu) {
        call(rt, ctx, 0x088661B8u, {word(rt, record + 0x44u), word(rt, record + 0x48u), pair, request,
                                    static_cast<u32>(s8_at(rt, request + 0x22u)), parts});
        const u32 usable = call(rt, ctx, 0x0885F77Cu, {engine, index});
        put8(rt, record + 0x1Bu, usable);
        const u32 ok = call(rt, ctx, 0x088A5928u, {request});
        u32 gate = 0u;
        if (ok != 0u) {
            const u32 flags = word(rt, word(rt, engine + 0x5ACu) + 0x638u);
            if (static_cast<s32>(flags << 7) < 0) gate = 1u;
        }
        put8(rt, record + 0x1Bu, usable & gate);
    } else {
        put8(rt, record + 0x1Bu, 0u);
    }

    const u32 usable_byte = u8_at(rt, record + 0x1Bu);
    put(rt, request + 8u, word(rt, record + 0x28u));
    call(rt, ctx, 0x088A5974u, {request, usable_byte == 0u ? 0u : 2u});
    call(rt, ctx, 0x088A5990u, {request, u8_at(rt, record + 0x18u)});

    u32 result = 0u;
    put(rt, request + 0xCu, request);
    const u32 found = call(rt, ctx, 0x088A26E0u, {word(rt, engine + 0x5B0u), index, request + 8u});
    if (found != 0u) {
        const u32 manager = word(rt, engine + 0x5ACu);
        const u32 request_ok = call(rt, ctx, 0x088A5928u, {request});
        const u32 handed = call(rt, ctx, 0x088D7B04u, {manager, index, found, request_ok});
        if (handed == 0u) {
            call(rt, ctx, 0x088A23ECu, {word(rt, engine + 0x5B0u), index});
        } else {
            if (call(rt, ctx, 0x088A5928u, {request}) != 0u) {
                const u32 refused = call(rt, ctx, 0x088DC858u, {word(rt, engine + 0x5ACu), index});
                if (refused == 0u && mode == 0xFFFFFFFFu) put8(rt, record + 0x1Cu, 1u);
            }
            call(rt, ctx, 0x088A5EE0u, {request});
            put(rt, record + 0x30u, given(ctx));
            put(rt, record + 0x34u, given_high(ctx));
            put8(rt, record + 0x1Au, 1u);
            if (call(rt, ctx, 0x088DA0BCu, {word(rt, engine + 0x5ACu)}) != 0u) {
                const u32 table = word(rt, engine + 0x3E78u) * 0x1C38u + engine + 0x608u;
                call(rt, ctx, 0x0888A9B8u, {table, index, record + 6u, request_ok, word(rt, record + 0x30u),
                                            word(rt, record + 0x34u), 0u});
            }
            call(rt, ctx, 0x0885FAA4u, {engine, index, mode});
            result = handed;
        }
    }

    for (u32 part = parts + 0x60u - 0x30u;; part -= 0x30u) {
        call(rt, ctx, 0x088978B4u, {part});
        if (part == parts) break;
    }
    call(rt, ctx, 0x088A7548u, {request});
    give(ctx, result);
}

// Builds an object of 0x120 bytes with 0x08896A08(object, self->[0x5F4], index) and hands it to 0x08895E74: with the
// port base (self + first*0x268 + 0xD8, first from 0x0889779C(name)) when `slot` matches an entry of the list at
// self->[0x3F50] and name's 0x0889717C is 0 and exclusive (t0) is 0; with a null base otherwise. Returns the object.
void func_08861168(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 slot = argument(ctx, 3);
    const u32 exclusive = argument(ctx, 4) & 0xFFu;
    u32 flag = exclusive ^ 1u;
    if (slot != 0u) {
        const u32 list = word(rt, self + 0x3F50u);
        const s32 wanted = s8_at(rt, self + index * 0x50u + 0x4120u + slot + 4u);
        const s32 count = static_cast<s32>(word(rt, list + 4u));
        flag = 0u;
        u32 record = word(rt, list);
        for (s32 position = 1; position <= count; ++position, record += 0x188u) {
            const u32 primary = word(rt, record + 0x2Cu);
            const u32 secondary = word(rt, record + 0x1Cu);
            const u32 chosen = primary != 0xFFFFFFFFu ? primary : secondary;
            if ((primary != 0xFFFFFFFFu || secondary != 0xFFFFFFFFu) && chosen == index &&
                static_cast<u32>(wanted) == secondary) {
                flag = 1u;
                break;
            }
        }
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x120u});
    call(rt, ctx, 0x08896A08u, {object, word(rt, self + 0x5F4u), index});
    if (flag != 0u) {
        const u32 first = call(rt, ctx, 0x0889779Cu, {name});
        const u32 second = call(rt, ctx, 0x0889717Cu, {name});
        u32 base = 0u;
        if (second == 0u && exclusive == 0u) base = self + first * 0x268u + 0xD8u;
        call(rt, ctx, 0x08895E74u, {object, word(rt, self + 0x5B8u), base, first});
    } else {
        call(rt, ctx, 0x08895E74u, {object, 0u, 0u, 0xFFFFFFFFu});
    }
    give(ctx, object);
}

// Tail-calls 0x08861168 with the fifth argument cut to a byte.
void func_088612B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08861168u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                                  argument(ctx, 4) & 0xFFu});
}

// Copies the derived table of `base` into `out` (returns 0): if base+0x1C34 is set, marks out+0x1C34, runs 0x0888AF70 for
// each of the base+0xD70 words at base+0xD20, then for each of 0x088D9F80(self->[0x5AC]) rows: 0x0888A878 when the
// base row has byte +0x11 and the out row not, 0x0888AD94(out, row, base+0x12B8+0xA8*row), adds the two halfwords at
// base/out+0x1560+0x1B0*row and copies the 100 words at +0x1C.
void func_08861538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (u8_at(rt, base + 0x1C34u) == 0u) {
        give(ctx, 0u);
        return;
    }
    put8(rt, out + 0x1C34u, 1u);
    if (s32_at(rt, base + 0xD70u) > 0) {
        u32 index = 0u;
        do {
            const u32 value = word(rt, base + 0xD20u + 4u * index);
            call(rt, ctx, 0x0888AF70u, {out, base + value * 168u});
            index += 1u;
        } while (static_cast<s32>(index) < s32_at(rt, base + 0xD70u));
    }
    u32 row = 0u;
    u32 src_row = base + 0x1018u;
    u32 dst_row = out + 0x1018u;
    u32 aux = base + 0x12B8u;
    u32 offset = 0x1560u;
    for (;;) {
        const u32 rows = call(rt, ctx, 0x088D9F80u, {word(rt, self + 0x5ACu)});
        if (static_cast<s32>(row) >= static_cast<s32>(rows)) {
            give(ctx, 0u);
            return;
        }
        if (u8_at(rt, src_row + 0x11u) != 0u && u8_at(rt, dst_row + 0x11u) == 0u) {
            call(rt, ctx, 0x0888A878u, {dst_row, src_row});
        }
        call(rt, ctx, 0x0888AD94u, {out, row, aux});
        const u32 dst = out + offset;
        const u32 src = base + offset;
        put16(rt, dst, u16_at(rt, dst) + u16_at(rt, src));
        put16(rt, dst + 2u, u16_at(rt, dst + 2u) + u16_at(rt, src + 2u));
        for (u32 i = 0u; i < 100u; ++i) put(rt, dst + 0x1Cu + 4u * i, word(rt, src + 0x1Cu + 4u * i));
        row += 1u;
        src_row += 0xA8u;
        dst_row += 0xA8u;
        aux += 0xA8u;
        offset += 0x1B0u;
    }
}

// Takes the try-lock at self->[0]->[0x3FD4] (returns 1 when already held) and rebuilds the view state: stores the four
// byte flags (a2..t1) at +0x3FD8..+0x3FDA, updates the region/panel, redraws through the helpers, notifies and
// releases the lock. Returns 0x088D78EC's answer (1 when skipped).
void func_08861CB0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = argument(ctx, 0);
    const u32 rect = argument(ctx, 1);
    const u32 flag_a = argument(ctx, 2) & 0xFFu;
    const u32 flag_b = argument(ctx, 3) & 0xFFu;
    u32 flag_c = argument(ctx, 4) & 0xFFu;
    const u32 flag_d = argument(ctx, 5) & 0xFFu;
    u32 result = 1u;
    {
        const u32 lock = word(rt, self) + 0x3FD4u;
        const u32 held = word(rt, lock);
        if (held != 0u) {
            give(ctx, result);
            return;
        }
        put(rt, lock, 1u);
    }
    const u32 view = word(rt, word(rt, self) + 0x5ACu);
    call(rt, ctx, 0x088D65DCu, {frame.at(0u)});
    u32 region;
    if (flag_a != 0u) {
        const u32 first = call(rt, ctx, 0x0885EE70u, {self});
        const u32 second = call(rt, ctx, 0x088915C8u, {first});
        call(rt, ctx, 0x08890478u, {second, frame.at(0u)});
        region = frame.at(0u);
    } else {
        region = rect != 0u ? rect : view + 0xCu;
    }
    if (flag_d == 0u) {
        call(rt, ctx, 0x088D776Cu, {view, 1u});
        call(rt, ctx, 0x08B1C3E4u, {0xFFFFFFFFu, 0xFFFFFFFFu});
    }
    call(rt, ctx, 0x0889365Cu, {word(rt, self) + 0x600u});
    put8(rt, word(rt, self) + 0x3FD8u, flag_a);
    put8(rt, word(rt, self) + 0x3FD9u, flag_b);
    put8(rt, word(rt, self) + 0x3FDAu, flag_c);
    u32 object;
    if (flag_c != 0u) {
        call(rt, ctx, 0x08918298u, {word(rt, self) + 0x5CCu, 0u, 1u, 1u});
        call(rt, ctx, 0x08917AB0u, {word(rt, self) + 0x5CCu});
        object = word(rt, self);
    } else {
        object = word(rt, self);
        if (u8_at(rt, object + 0x5A9u) != 0u || u8_at(rt, object + 0x5AAu) == 0u) {
            call(rt, ctx, 0x08918298u, {object + 0x5CCu, flag_a, flag_b, 0u});
            object = word(rt, self);
        }
    }
    const u32 width = call(rt, ctx, 0x088D6358u, {region});
    const u32 panel = object + 0x5CCu;
    const u32 height = call(rt, ctx, 0x088D4C9Cu, {region});
    call(rt, ctx, 0x08918170u, {panel, width, height});
    if (call(rt, ctx, 0x088D4C9Cu, {region}) != 0u) {
        put(rt, word(rt, word(rt, self) + 0x5B8u) + 0x1Cu, 0u);
    } else {
        const u32 owner = word(rt, self);
        const u32 table = word(rt, owner + 0x5B8u);
        const u32 value = flag_a == 0u ? (flag_c == 0u ? 1u : 0u) : 2u;
        put(rt, table + 0x1Cu, value);
    }
    const u32 shown = call(rt, ctx, 0x088D4C9Cu, {region});
    put8(rt, view + 0x624u, shown);
    const u32 mode = (flag_c != 0u || flag_a != 0u || flag_b != 0u) ? 1u : 0u;
    const u32 owner = word(rt, self);
    flag_c = 1u;
    result = 1u;
    if (u8_at(rt, owner + 0x5A9u) != 0u || u8_at(rt, owner + 0x5AAu) == 0u) {
        const u32 answer = call(rt, ctx, 0x088D78ECu, {view, region, mode});
        result = answer;
        flag_c = answer;
    }
    call(rt, ctx, 0x088D776Cu, {view, 0u});
    call(rt, ctx, 0x088D7744u, {view, 0u});
    call(rt, ctx, 0x088D6910u, {view, 0u, 0u});
    const u32 hook = word(rt, word(rt, self) + 0x3F9Cu);
    if (hook != 0u) call(rt, ctx, 0x0890F878u, {hook});
    const u32 result_cbfd4 = call(rt, ctx, 0x088CBFD4u);
    const u32 result_edbc = call(rt, ctx, 0x0885EDBCu, {self});
    const u32 result_edd4 = call(rt, ctx, 0x0885EDD4u, {self});
    call(rt, ctx, 0x088CB958u, {result_cbfd4, result_edbc, result_edd4});
    const u32 result_ca548 = call(rt, ctx, 0x088CA548u);
    const u32 result_da4b0 = call(rt, ctx, 0x088DA4B0u, {view});
    const u32 result_edbc_2 = call(rt, ctx, 0x0885EDBCu, {self});
    call(rt, ctx, 0x088CA2B0u, {result_ca548, result_da4b0, result_edbc_2});
    const u32 camera = call(rt, ctx, 0x08916474u);
    call(rt, ctx, 0x08916188u, {camera, word(rt, view + 0x61Cu)});
    const u32 sky = call(rt, ctx, 0x088C7F64u);
    call(rt, ctx, 0x088C95C4u, {sky, word(rt, view + 0x61Cu), region});
    if (flag_c != 0u) put8(rt, word(rt, self) + 0x5A9u, 0u);
    call(rt, ctx, 0x088D5CF0u, {frame.at(0u)});
    give(ctx, result);
}

// Computes the two remaining extents (a0+0x68 - a0+0x6C*a1, a0+0x78 - a1*a0+0x7C) and tail-calls 0x08863348 with
// (self, first, second, a0+0x68) and t0 = a0+0x7C, t1 = a0+0x6C.
void func_08863600(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 extent_a = word(rt, self + 0x68u);
    const u32 step_a = word(rt, self + 0x6Cu);
    const u32 extent_b = word(rt, self + 0x78u);
    const u32 step_b = word(rt, self + 0x7Cu);
    tail_call(ctx, 0x08863348u, {self, extent_a - step_a * count, extent_b - count * step_b, extent_a, step_b, step_a});
}

} // namespace st_0885F66C
} // namespace gt::game

GT_DECOMP(0x0885F66Cu, gt::game::st_0885F66C::func_0885F66C, gt::ReturnKind::Word);
GT_DECOMP(0x0885F938u, gt::game::st_0885F66C::func_0885F938, gt::ReturnKind::Word);
GT_DECOMP(0x08860058u, gt::game::st_0885F66C::func_08860058, gt::ReturnKind::Word);
GT_DECOMP(0x08860AD8u, gt::game::st_0885F66C::func_08860AD8, gt::ReturnKind::Word);
GT_DECOMP(0x08860C80u, gt::game::st_0885F66C::func_08860C80, gt::ReturnKind::Word);
GT_DECOMP(0x08861168u, gt::game::st_0885F66C::func_08861168, gt::ReturnKind::Word);
GT_DECOMP(0x088612B8u, gt::game::st_0885F66C::func_088612B8, gt::ReturnKind::Word);
GT_DECOMP(0x08861538u, gt::game::st_0885F66C::func_08861538, gt::ReturnKind::Word);
GT_DECOMP(0x08861CB0u, gt::game::st_0885F66C::func_08861CB0, gt::ReturnKind::Word);
GT_DECOMP(0x08863600u, gt::game::st_0885F66C::func_08863600, gt::ReturnKind::Word);
