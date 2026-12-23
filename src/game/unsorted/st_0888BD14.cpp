// Structured rewrites of functions from 0888BD14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888BD14 {

using namespace gt::game::structured;

// self = manager, key, ids = u16 id list, count, flag_a, flag_b. When 0x088D4C50(word(self+4)+4) is zero, activates each object 0x088DA588
// returns; then scans the ids until one reports through 0x088D6204/0x088DB2C8; finally posts a 0x25 record per id.
void func_0888BD14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 ids = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 flag_a = argument(ctx, 4) & 0xFFu;
    const u32 flag_b = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0xE0u);
    const u32 found = call(rt, ctx, 0x088D4C50u, {word(rt, self + 4u) + 4u});
    if (found == 0u) {
        if (count <= 0) return;
        for (s32 i = 0; i < count; ++i) {
            const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 4u), u16_at(rt, ids + static_cast<u32>(i) * 2u)});
            if (object == 0u) continue;
            if (flag_b != 0u) {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                call_virtual(rt, ctx, object, 0x18u, {object, 1u, 0x50u});
            } else {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                call_virtual(rt, ctx, object, 0x14u, {object, 0u});
            }
        }
    } else if (count <= 0) {
        give(ctx, flag_a ^ 1u);
        return;
    }
    const u32 posted_flag = flag_a ^ 1u;
    u32 matched = 0u;
    u32 visited = 0u;
    u32 cursor = ids;
    do {
        const u32 id = u16_at(rt, cursor);
        const u32 slot = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), id});
        call(rt, ctx, 0x088D0918u, {slot});
        const u32 kind = call(rt, ctx, 0x088D6204u, {key});
        if (kind == 0u) {
            if (call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id}) != 0u) {
                call(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
                matched = 1u;
                const u32 value = call(rt, ctx, 0x088D5938u, {key});
                call(rt, ctx, 0x088D6FD4u, {word(rt, self + 4u), value, posted_flag & 0xFFu, 0x22u});
            }
        } else if (kind == 1u) {
            call(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
            matched = 1u;
            const u32 value = call(rt, ctx, 0x088D5938u, {key});
            call(rt, ctx, 0x088D6FD4u, {word(rt, self + 4u), value, posted_flag & 0xFFu, 0x22u});
        }
        ++visited;
        cursor += 2u;
    } while (visited != static_cast<u32>(count) && matched == 0u);
    cursor = ids;
    for (s32 i = 0; i < count; ++i) {
        const u32 id = u16_at(rt, cursor);
        put(rt, frame.at(0u), 0x25u);
        put(rt, frame.at(8u), id);
        cursor += 2u;
        put(rt, frame.at(0xCu), 0x22u);
        put8(rt, frame.at(0x10u), flag_a);
        give(ctx, id);
        const u32 status = call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id});
        put8(rt, frame.at(0x11u), status);
        call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
    }
}

// self = manager, key, ids = u16 id list, count, mode, flag: activates the listed objects when 0x088D4C50(word(self+4)+4) is zero; then for each
// id (stopping after the first report) resolves a code through 0x088D6204 and the 0x0889410C limits, and posts a 0x0D record through
// 0x088936A4(word(self+0x18)).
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
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    if (checked == 0u) {
        for (s32 i = 0; i < count; ++i) {
            const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 4u), u16_at(rt, ids + static_cast<u32>(i) * 2u)});
            if (object == 0u) continue;
            if (flag != 0u) {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                call_virtual(rt, ctx, object, 0x18u, {object, 1u, 0x50u});
            } else {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                call_virtual(rt, ctx, object, 0x14u, {object, 1u});
            }
        }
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

// self, index, key, limit, wanted: fetches the limits entry 0x0889410C(self->0xC), tests the limit by its kind (1: unsigned word; 2:
// 0x088DA1C8(self->4, key)+1 signed; 4: 0x088CEF68 of self->4->0x628 signed) and calls the virtual +0x70 (t1 = 0) or +0x6C (t1 = wanted) of
// self with (index, &key, 1, 0, t1).
void func_0888D088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    const u32 wanted = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 entry = call(rt, ctx, 0x0889410Cu, {word(rt, self + 0xCu)});
    put16(rt, frame.at(0u), key);
    const u32 kind = word(rt, entry);
    bool use_seventieth = false;
    if (kind == 1u) {
        u32 bound = word(rt, entry + 0xCu);
        if (bound == 0u) bound = word(rt, entry + 8u);
        if (bound == 0u) bound = word(rt, entry + 4u);
        use_seventieth = bound != 0u && bound < limit;
    } else if (kind == 2u) {
        const u32 count = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 4u), key}) + 1u;
        u32 bound = word(rt, entry + 0xCu);
        if (bound == 0u) bound = word(rt, entry + 8u);
        if (bound == 0u) bound = word(rt, entry + 4u);
        use_seventieth = static_cast<s32>(bound) > 0 && static_cast<s32>(bound) < static_cast<s32>(count);
    } else if (kind == 4u) {
        const u32 inner = word(rt, word(rt, self + 4u) + 0x628u);
        u32 count = 0u;
        if (inner != 0u) count = call(rt, ctx, 0x088CEF68u, {inner});
        u32 bound = word(rt, entry + 0xCu);
        if (bound == 0u) bound = word(rt, entry + 8u);
        if (bound == 0u) bound = word(rt, entry + 4u);
        use_seventieth = static_cast<s32>(bound) > 0 && static_cast<s32>(count) < static_cast<s32>(bound);
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + (use_seventieth ? 0x70u : 0x6Cu));
    const u32 last = use_seventieth ? 0u : wanted;
    give(ctx, table);
    call(rt, ctx, method, {self, index, frame.at(0u), 1u, 0u, last});
}

} // namespace st_0888BD14
} // namespace gt::game

GT_DECOMP(0x0888BD14u, gt::game::st_0888BD14::func_0888BD14, gt::ReturnKind::Word);
GT_DECOMP(0x0888C750u, gt::game::st_0888BD14::func_0888C750, gt::ReturnKind::Word);
GT_DECOMP(0x0888D088u, gt::game::st_0888BD14::func_0888D088, gt::ReturnKind::Word);
