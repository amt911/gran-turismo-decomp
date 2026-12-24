// Structured rewrites of functions from 0884100C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884100C {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (header 0xC below); the empty string is left alone.
static void release_string_r147(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, header);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// With `count` above 0, gathers the ids of the car labels that equal the name the object in `*source` gives, resizes a new
// list to the ids kept and assigns it to the holder `output`.
void func_0884100C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    put(rt, frame.at(0x60u), output);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u), filler = frame.at(4u), item = frame.at(8u), name = frame.at(0xCu);
    const u32 list = frame.at(0x10u), value = frame.at(0x14u), key = frame.at(0x18u);
    const u32 provider = word(rt, source);
    if (provider == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, provider, 0xCu, {name, provider});
    const u32 labels = call(rt, ctx, guest::get_car_label_count);
    call(rt, ctx, 0x08A98C1Cu, {list, labels});
    u32 collected = 0u;
    if (signed_of(labels) > 0) {
        u32 index = 0u;
        do {
            const s32 found = signed_of(call(rt, ctx, 0x0893119Cu, {index, key, 0x40u}));
            ++index;
            if (found >= 0) {
                const u64 id = call_wide(rt, ctx, 0x08930170u, {key});
                const u32 low = static_cast<u32>(id), high = static_cast<u32>(id >> 32);
                call(rt, ctx, guest::new_long_object, {value, 0u, low, high});
                const u32 label = call(rt, ctx, 0x0883B820u, {1u, value});
                const u32 difference = call(rt, ctx, guest::strcmp, {word(rt, name), label});
                const u32 table = word(rt, list);
                if (difference == 0u) {
                    if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
                    call(rt, ctx, guest::new_long_object, {item, 0u, low, high});
                    const u32 slot = word(rt, table + 0x14u) + collected * 4u;
                    ++collected;
                    if (slot != item) call(rt, ctx, guest::holder_reset, {slot, word(rt, item)});
                    call(rt, ctx, guest::holder_destroy, {item});
                }
                call(rt, ctx, guest::holder_destroy, {value});
            }
        } while (labels != index);
    }
    const u32 table = word(rt, list);
    if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
    call(rt, ctx, 0x08A76AA0u, {filler});
    const u32 elements = table + 0x14u;
    const u32 end = word(rt, elements + 4u);
    const u32 begin = word(rt, table + 0x14u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (collected < size) {
        call(rt, ctx, 0x08B85798u, {elements, begin + collected * 4u, word(rt, table + 0x18u)});
    } else {
        call(rt, ctx, 0x08B85F30u, {elements, word(rt, table + 0x18u), collected - size, filler});
    }
    call(rt, ctx, guest::holder_destroy, {filler});
    const u32 holder = word(rt, frame.at(0x60u));
    if (holder != list) call(rt, ctx, guest::holder_reset, {holder, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
    release_string_r147(rt, ctx, word(rt, name), scratch);
}

// Calls 0x0885D950 with the 0x188-byte record a1 of the array at word(word(a0)), passing a2 and a3 on.
void func_0885C250(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, owner);
    const u32 record = word(rt, table) + index * 0x188u;
    give(ctx, index * 0x38u);
    call(rt, ctx, 0x0885D950u, {record, second, third, third, table});
}

// Looks up the object at a0->[0x5AC] through 0x088DA588; when one is found it asks 0x088DB6E4 (object, a1) and
// tail-calls the vtable +0x34 method of the found object with that result; otherwise it returns 0.
void func_0885F66C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    u32 found = 0u;
    u32 extra = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, word(rt, self) + 0x5ACu);
        found = call(rt, ctx, 0x088DA588u, {object, key});
        if (found == 0u) return;
        extra = call(rt, ctx, 0x088DB6E4u, {object, key});
        target = word(rt, word(rt, found) + 0x34u);
    }
    tail_call(ctx, target, {found, extra});
}

// For two 0x30-byte records from a2: applies the count from 0x088D698C, and for a used record sets it up (bytes t1, sign of
// t0) and passes it to 0x0885DF24 with a3 and a flag (t2 or from the table). Tail-calls 0x088F8A84(a0->[0x5B4], a1, t0 >= 0).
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
    u32 final_count = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), value);
        put(rt, frame.at(0u), count);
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
                call(rt, ctx, 0x0885DF24u, {self, index, word(rt, frame.at(4u)), record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(rt, frame.at(0u));
    }
    tail_call(ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, final_count});
}

// Sets the busy byte +0x3FDB of *a0, rebuilds the list (0x08860080, flags a3), hands it to 0x088D7DFC with a1 and a2,
// then clears the byte.
void func_08860500(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2) & 0xFFu;
    const u32 flags = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, self);
    put8(rt, data + 0x3FDBu, 1u);
    const u32 rebuilt = word(rt, self);
    const u32 handle = word(rt, data + 0x5ACu);
    give(ctx, 1u);
    call(rt, ctx, 0x08860080u, {rebuilt, flags, argument(ctx, 2), argument(ctx, 3)});
    call(rt, ctx, 0x088D7DFCu, {handle, first, second, word(rt, self) + 0x3E7Cu});
    put8(rt, word(rt, self) + 0x3FDBu, 0u);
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
        call(rt, ctx, 0x0885DD1Cu, {entry, request, 2u, 2u});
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
            if ((flags & 1u) == 0u) gate = 1u;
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
            give(ctx, 1u);
            if (call(rt, ctx, 0x088DA0BCu, {word(rt, engine + 0x5ACu)}) != 0u) {
                const u32 table = word(rt, engine + 0x3E78u) * 0x1C38u + engine + 0x608u;
                call(rt, ctx, 0x0888A9B8u, {table, index, record + 6u, 0u, word(rt, record + 0x30u),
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

} // namespace st_0884100C
} // namespace gt::game

GT_DECOMP(0x0884100Cu, gt::game::st_0884100C::func_0884100C, gt::ReturnKind::Word);
GT_DECOMP(0x0885C250u, gt::game::st_0884100C::func_0885C250, gt::ReturnKind::Word);
GT_DECOMP(0x0885F66Cu, gt::game::st_0884100C::func_0885F66C, gt::ReturnKind::Word);
GT_DECOMP(0x0885F938u, gt::game::st_0884100C::func_0885F938, gt::ReturnKind::Word);
GT_DECOMP(0x08860500u, gt::game::st_0884100C::func_08860500, gt::ReturnKind::Word);
GT_DECOMP(0x08860C80u, gt::game::st_0884100C::func_08860C80, gt::ReturnKind::Word);
