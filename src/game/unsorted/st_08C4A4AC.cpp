// Structured rewrites of functions from 08C4A4AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4A4AC {

using namespace gt::game::structured;

namespace {

// Entry `index` of the table that `owner` points to (entries at +4, count at +8); 0 when out of range.
static u32 table_entry_r2186(Runtime &rt, u32 owner, u32 index) {
    const u32 table = word(rt, owner);
    if (index >= word(rt, table + 8u)) return 0u;
    return word(rt, word(rt, table + 4u) + index * 4u);
}

} // namespace

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end} a0: moves them to a new block
// and frees the old one. A negative count raises the length error 0x08B5ADDC and the code goes on with the arguments
// that callee left.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 0) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        vector = argument(ctx, 0);
        count = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, size * 2u);
        call(rt, ctx, guest::free, {old_block});
    }
    const u32 new_end = block + size * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity
// is below `wanted`; more than 0x0FFFFFFF elements raises the length error 0x08B5ADDC.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
        vector = argument(ctx, 0);
        wanted = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < wanted)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) {
        give(ctx, size * 16u);
        call(rt, ctx, guest::free, {old_storage});
    }
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

// Looks up three names in the registry of a1 and keeps the entries in the object a0 at +0x7C, +0x80 and +0x84
// (0 when missing). A name that is found but whose second lookup finds nothing raises through 0x08B5A9FC.
void func_08C548C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);

    u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D721D4u});
    if (table_entry_r2186(rt, owner, index) != 0u) {
        put(rt, object + 0x7Cu, call(rt, ctx, 0x08B64C80u, {owner}));
    } else {
        put(rt, object + 0x7Cu, 0u);
    }

    index = call(rt, ctx, 0x08B5C2B0u, {0x08D7747Cu});
    if (table_entry_r2186(rt, owner, index) != 0u) {
        index = call(rt, ctx, 0x08B5C2B0u, {0x08D7747Cu});
        const u32 entry = table_entry_r2186(rt, owner, index);
        if (entry == 0u) {
            give(ctx, 0u);
            call(rt, ctx, 0x08B5A9FCu, {0u, owner, index});
            give(ctx, 0xFFFFFFFFu);
            if (argument(ctx, 1) == 0xFFFFFFFFu) {
                call(rt, ctx, 0x08B63AF8u, {});
                return;
            }
            call(rt, ctx, 0x08B75710u, {});
            give(ctx, 0xFFFFFFFFu);
            call(rt, ctx, 0x08B63AF8u, {});
            return;
        }
        put(rt, object + 0x80u, entry);
    } else {
        put(rt, object + 0x80u, 0u);
    }

    index = call(rt, ctx, 0x08B5C2B0u, {0x08D77480u});
    if (table_entry_r2186(rt, owner, index) == 0u) {
        give(ctx, 0u);
        put(rt, object + 0x84u, 0u);
        return;
    }
    index = call(rt, ctx, 0x08B5C2B0u, {0x08D77480u});
    const u32 entry = table_entry_r2186(rt, owner, index);
    if (entry == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08B5A9FCu, {0u, owner, index});
        give(ctx, 0xFFFFFFFFu);
        if (argument(ctx, 1) == 0xFFFFFFFFu) {
            call(rt, ctx, 0x08B63AF8u, {});
            return;
        }
        call(rt, ctx, 0x08B75710u, {});
        give(ctx, 0xFFFFFFFFu);
        call(rt, ctx, 0x08B63AF8u, {});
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
    const u32 selector = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    const u32 fallback = static_cast<u32>(static_cast<s8>(argument(ctx, 2)));
    const u32 table = word(rt, argument(ctx, 0) + 0x7Cu);
    if (table == 0u) {
        give(ctx, selector);
        call(rt, ctx, 0x08B5A9FCu, {table, argument(ctx, 1), fallback});
        call(rt, ctx, 0x08C54E74u, {argument(ctx, 0), argument(ctx, 1)});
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

} // namespace st_08C4A4AC
} // namespace gt::game

GT_DECOMP(0x08C4A4ACu, gt::game::st_08C4A4AC::func_08C4A4AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08C4A4AC::func_08C4F32C, gt::ReturnKind::Word);
GT_DECOMP(0x08C548C4u, gt::game::st_08C4A4AC::func_08C548C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C54DE4u, gt::game::st_08C4A4AC::func_08C54DE4, gt::ReturnKind::Word);
