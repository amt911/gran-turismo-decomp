// Structured rewrites of functions from 08C548C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C548C4_r2207 {

using namespace gt::game::structured;

namespace {

// The entry `index` of the registry `owner` points at (count at +8, entry array at +4); 0 when out of range.
static u32 table_entry_r2207(Runtime &rt, u32 owner, u32 index) {
    const u32 registry = word(rt, owner);
    if (index >= word(rt, registry + 8u)) return 0u;
    return word(rt, word(rt, registry + 4u) + index * 4u);
}

} // namespace

// Looks up three names in the registry of a1 and keeps the entries in the object a0 at +0x7C, +0x80 and +0x84
// (0 when missing). A name that is found but whose second lookup finds nothing raises through 0x08B5A9FC; should that
// come back, the original code after the call runs.
void func_08C548C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});

    u32 index = call(rt, ctx, 0x08B5C2B0u, {&g_locale_facet_2});
    if (table_entry_r2207(rt, owner, index) != 0u) {
        put(rt, object + 0x7Cu, call(rt, ctx, 0x08B64C80u, {owner}));
    } else {
        put(rt, object + 0x7Cu, 0u);
    }

    index = call(rt, ctx, 0x08B5C2B0u, {&g_locale_facet_plain_b});
    if (table_entry_r2207(rt, owner, index) != 0u) {
        const GuestResult found = call_full(rt, ctx, 0x08B5C2B0u, {&g_locale_facet_plain_b});
        index = found.v0;
        const u32 entry = table_entry_r2207(rt, owner, index);
        if (entry == 0u) {
            give(ctx, 0u);
            throw_call(frame, ctx, 0x08B5A9FCu, 0x08C54A58u, {index, found.a1, argument(ctx, 2)});
            return;
        }
        put(rt, object + 0x80u, entry);
    } else {
        put(rt, object + 0x80u, 0u);
    }

    index = call(rt, ctx, 0x08B5C2B0u, {&g_locale_facet_plain_a});
    if (table_entry_r2207(rt, owner, index) == 0u) {
        give(ctx, 0u);
        put(rt, object + 0x84u, 0u);
        return;
    }
    const GuestResult found = call_full(rt, ctx, 0x08B5C2B0u, {&g_locale_facet_plain_a});
    index = found.v0;
    const u32 entry = table_entry_r2207(rt, owner, index);
    if (entry == 0u) {
        give(ctx, 0u);
        throw_call(frame, ctx, 0x08B5A9FCu, 0x08C54A58u, {argument(ctx, 0), found.a1, index});
        return;
    }
    put(rt, object + 0x84u, entry);
    give(ctx, entry);
}

// The signed byte setting a1 of the object a0, cached in the table at a0+0x7C (+0x11D); when it is 0 the table's virtual
// +0x20 is asked with the default a2 and an answer other than the default is cached. A missing table raises through
// 0x08B5A9FC with v0 = the setting, then runs on into 0x08C54E74.
void func_08C54DE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 selector = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    const u32 fallback = static_cast<u32>(static_cast<s8>(argument(ctx, 2)));
    const u32 table = word(rt, argument(ctx, 0) + 0x7Cu);
    if (table == 0u) {
        give(ctx, selector);
        throw_call(frame, ctx, 0x08B5A9FCu, 0x08C54E74u, {table, argument(ctx, 1), fallback});
        return;
    }
    const u32 slot = table + (selector & 0xFFu);
    const s32 stored = s8_at(rt, slot + 0x11Du);
    if (stored != 0) {
        give(ctx, static_cast<u32>(stored));
        return;
    }
    const u32 answer = call_virtual(rt, ctx, table, 0x20u, {table, selector, fallback});
    if (answer != fallback) put8(rt, slot + 0x11Du, answer);
    give(ctx, static_cast<u32>(static_cast<s8>(answer)));
}

// Stream extraction into *out through the handler at +0x84 of the base object (virtual +0xC), OR-ing the flags it
// reports into the state word; a missing handler sets the bad bit and rethrows if the exception mask asks. Returns the stream.
void func_08C581D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    Saved saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {31u, 0x48u}});
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    put(rt, frame.at(4u), 0u);  // the flags the handler reports
    const u32 offset = word(rt, word(rt, stream) - 0xCu);
    const u32 base = stream + offset;
    const u32 handler = word(rt, base + 0x84u);
    u32 flags;
    if (handler == 0u) {
        give(ctx, offset);
        call(rt, ctx, 0x08B5A9FCu);
        call(rt, ctx, 0x08B62198u);
        const u32 failed = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 state = word(rt, failed + 0x14u) | 1u;
        const u32 throws = word(rt, failed + 0x10u) & 1u;
        put(rt, failed + 0x14u, state);
        give(ctx, state);
        if (throws != 0u) {
            // The rest of this path (0x08C58304 on) hands a0 as the rethrow leaves it to the next calls: the original code runs it.
            throw_call(frame, ctx, 0x08B6250Cu, 0x08C58304u, {failed});
            return;
        }
        call(rt, ctx, 0x08B62260u, {failed});
        flags = word(rt, frame.at(4u));
    } else {
        const u32 table = word(rt, handler);
        put(rt, frame.at(0x1Cu), word(rt, base + 0x78u));
        put(rt, frame.at(0x18u), 0xFFFFFFFFu);
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), 0u);
        const u32 method = word(rt, table + 0xCu);
        give_pair(ctx, method, 0xFFFFFFFFu);
        const GuestResult parsed = call_full(rt, ctx, method,
                                             {handler, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u), table});
        put(rt, frame.at(0xCu), parsed.v0);
        put(rt, frame.at(0x10u), parsed.v1);
        put(rt, frame.at(0x30u), parsed.v0);
        put(rt, frame.at(0x34u), parsed.v1);
        flags = word(rt, frame.at(4u));
        if ((flags & 4u) == 0u) {
            put(rt, out, word(rt, frame.at(8u)));
        } else {
            flags |= 4u;
            put(rt, frame.at(4u), flags);
        }
    }
    if (flags == 0u) {
        give(ctx, stream);
        return;
    }
    const u32 object = stream + word(rt, word(rt, stream) - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {object, word(rt, object + 0x14u) | flags, flags});
    give(ctx, stream);
}

} // namespace st_08C548C4_r2207
} // namespace gt::game

GT_DECOMP(0x08C548C4u, gt::game::st_08C548C4_r2207::func_08C548C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C54DE4u, gt::game::st_08C548C4_r2207::func_08C54DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C581D0u, gt::game::st_08C548C4_r2207::func_08C581D0, gt::ReturnKind::Word);
