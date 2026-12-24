// Structured rewrites of functions from 0888C750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888C750 {

using namespace gt::game::structured;

// self = manager, key, ids = u16 id list, count, mode, flag: when 0x088D4C50(word(self+4)+4) is zero, activates the listed
// objects (flag picks the second virtual slot); then for each id (stopping after the first report) resolves a code through
// 0x088D6204 and the 0x0889410C limits and posts a 0x0D record through 0x088936A4(word(self+0x18)).
void func_0888C750(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 ids = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 mode = argument(ctx, 4) & 0xFFu;
    const u32 flag = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0xE0u);
    put(rt, frame.at(0xA0u), key);
    put(rt, frame.at(0xA4u), static_cast<u32>(count));
    put(rt, frame.at(0xA8u), mode);
    const u32 checked = call(rt, ctx, 0x088D4C50u, {word(rt, self + 4u) + 4u});
    if (checked != 0u) {
        give(ctx, static_cast<u32>(count));
        if (count <= 0) return;
        u32 cursor = ids;
        s32 i = 0;
        do {
            const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 4u), u16_at(rt, cursor)});
            if (object != 0u) {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                if (flag != 0u) {
                    call_virtual(rt, ctx, object, 0x18u, {object, 1u, 0x50u});
                } else {
                    call_virtual(rt, ctx, object, 0x14u, {object, 1u});
                }
            }
            ++i;
            cursor += 2u;
        } while (i != count);
    } else {
        give(ctx, static_cast<u32>(count));
        if (count <= 0) return;
    }
    u32 cursor = ids;
    s32 done = 0;
    for (;;) {
        const u32 id = u16_at(rt, cursor);
        const u32 first_entry = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), id});
        const u32 entry = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), id});
        const u32 resolved = call(rt, ctx, 0x088D6204u, {key});
        u32 code = entry;
        bool report = false;
        u32 report_flag = 0u;
        if (resolved == 0u) {
            if (call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id}) != 0u) {
                report = true;
                code = 0xFFFFFFFFu;
                report_flag = 0u;
                if (mode == 0u) {
                    code = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), id});
                    const u32 limits = call(rt, ctx, 0x0889410Cu, {word(rt, self + 0xCu)});
                    const u32 kind = word(rt, limits);
                    report_flag = 1u;
                    if (kind == 1u) {
                        const u32 bound = word(rt, first_entry + 0x74u);
                        if (!(word(rt, limits + 4u) < bound)) code = 0x23u;
                        else if (!(word(rt, limits + 8u) < bound)) code = 0x24u;
                        else if (!(word(rt, limits + 0xCu) < bound)) code = 0x25u;
                    } else if (kind == 2u) {
                        const s32 bound = static_cast<s32>(call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), id})) + 1;
                        if (!(static_cast<s32>(word(rt, limits + 4u)) < bound)) code = 0x23u;
                        else if (!(static_cast<s32>(word(rt, limits + 8u)) < bound)) code = 0x24u;
                        else if (!(static_cast<s32>(word(rt, limits + 0xCu)) < bound)) code = 0x25u;
                    } else if (kind == 4u) {
                        s32 bound = 0;
                        const u32 source = word(rt, word(rt, self + 4u) + 0x628u);
                        if (source != 0u) bound = static_cast<s32>(call(rt, ctx, 0x088CEF68u, {source}));
                        if (!(bound < static_cast<s32>(word(rt, limits + 4u)))) code = 0x23u;
                        else if (!(bound < static_cast<s32>(word(rt, limits + 8u)))) code = 0x24u;
                        else if (!(bound < static_cast<s32>(word(rt, limits + 0xCu)))) code = 0x25u;
                    }
                }
            }
        } else if (resolved == 1u) {
            report = true;
            code = 0xFFFFFFFFu;
            report_flag = 0u;
            if (mode == 0u) {
                report_flag = 1u;
                code = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), id});
            }
        }
        if (report) {
            call(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
            const u32 owner = word(rt, self + 4u);
            const u32 value = call(rt, ctx, 0x088D5938u, {key});
            call(rt, ctx, 0x088D6FD4u, {owner, value, report_flag, code});
        }
        put(rt, frame.at(0u), 0xDu);
        ++done;
        put(rt, frame.at(0xCu), code);
        put(rt, frame.at(8u), id);
        put8(rt, frame.at(0x10u), mode);
        give(ctx, mode);
        const u32 status = call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id});
        put8(rt, frame.at(0x11u), status);
        call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
        if (count == done || report) return;
        cursor += 2u;
    }
}

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two companions
// to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, self) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    const u32 stream = self + 8u;
    call(rt, ctx, 0x0888F53Cu, {stream, word(rt, self), word(rt, self + 4u)});
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);  // variable-size stack array, released on return
    const u32 entries = array.at(0u);
    call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 entry = word(rt, entries + index * 4u);
            const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
            const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
            call(rt, ctx, 0x08896040u, {entry, first, second});
            ++index;
        } while (index != count);
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    give(ctx, 1u);
}

// Builds the car of entry a2 of the data a1 for the object a0 (a3 = context, t0 = car table, t1 = owner of the parts,
// t2 = mode): sets up its parameter, fills one part per 16-byte item of the entry, then applies the item values.
void func_088921E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 header = argument(ctx, 1);
    const u32 entry_offset = argument(ctx, 2) * 32u;
    const u32 context = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const u32 owner = argument(ctx, 5);
    const u32 mode = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    put(rt, frame.at(0x48u), header);
    put(rt, frame.at(0x44u), object);
    put(rt, frame.at(0x4Cu), table);
    const u32 parameter = frame.at(0x0u);
    const u32 item = frame.at(0x8u);
    const u32 entry = __builtin_bswap32(word(rt, header + 0xDCu)) + entry_offset;

    call(rt, ctx, 0x088A79ACu, {parameter, 0u, entry_offset});
    const u32 found = call(rt, ctx, 0x088DCD28u, {table, context});
    call(rt, ctx, 0x088A6DE4u, {parameter, __builtin_bswap32(word(rt, entry + 4u))});
    if (mode != 0u) {
        call(rt, ctx, guest::deep_copy, {found + 8u, parameter});
        call(rt, ctx, 0x088A1A3Cu, {word(rt, object + 0x90u), context, parameter, 0u});
    } else {
        call(rt, ctx, 0x088A4068u, {found, parameter});
    }

    const u32 items = __builtin_bswap32(word(rt, entry + 0x14u));
    u32 source = items;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        call(rt, ctx, 0x08897B8Cu, {item});
        const u32 value = word(rt, source);
        const u64 code = call_wide(rt, ctx, guest::car_code, {parameter});
        call(rt, ctx, 0x08897F60u, {item, __builtin_bswap32(value), static_cast<u32>(code), static_cast<u32>(code >> 32)});
        if (mode != 0u) {
            call(rt, ctx, 0x08897470u, {part + 0x20u, item});
        } else {
            call(rt, ctx, 0x088981E0u, {part, item});
        }
        call(rt, ctx, 0x088978B4u, {item});
        source += 0x10u;
    }

    if (mode == 1u) {
        const u32 value = __builtin_bswap32(word(rt, entry + 8u));
        call(rt, ctx, 0x088A13F4u, {word(rt, object + 0x90u), context, value});
        call(rt, ctx, 0x088DD714u, {table, context, context});
    }
    call(rt, ctx, 0x088A2240u, {word(rt, object + 0x90u), context, __builtin_bswap32(word(rt, entry + 8u))});
    if (word(rt, header + 0xE4u) != 0u) {
        const u32 flag = word(rt, header + 0x68u);
        const u32 value = __builtin_bswap32(word(rt, entry + 0xCu));
        call(rt, ctx, 0x088DA7ACu, {word(rt, object + 0x8Cu), context, value, flag != 0u ? 1u : 0u});
    }

    u32 record = items;
    s32 index = 0;
    for (; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        const u32 value = __builtin_bswap32(word(rt, record + 4u));
        call_virtual(rt, ctx, part, 0x70u, {part, context, value});
        record += 0x10u;
    }
    call(rt, ctx, 0x088A7548u, {parameter, context, static_cast<u32>(index)});
}

} // namespace st_0888C750
} // namespace gt::game

GT_DECOMP(0x0888C750u, gt::game::st_0888C750::func_0888C750, gt::ReturnKind::Word);
GT_DECOMP(0x08891F04u, gt::game::st_0888C750::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x088921E0u, gt::game::st_0888C750::func_088921E0, gt::ReturnKind::Word);
