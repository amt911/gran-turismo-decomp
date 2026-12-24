// Structured rewrites of functions from 08BC09EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC09EC {

using namespace gt::game::structured;

namespace {

// Copies count 2-byte elements, stepping both by 2 (nothing stored while destination is null); v0 is the last first byte read.
static void copy_pairs_r139(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 count, u32 source) {
    for (u32 index = 0u; index != count; ++index) {
        if (destination != 0u) {
            const u32 first = u8_at(rt, source);
            put8(rt, destination, first);
            put8(rt, destination + 1u, u8_at(rt, source + 1u));
            give(ctx, first);
        }
        destination += 2u;
    }
}

} // namespace

// Inserts an 8-byte value {word +0, shared-pointer block +4} into the vector at `position` (the libstdc++ _M_insert_aux).
// With room: the last element is copied one past the end (its block retained), end moves up, the value is copied to a frame
// element (block retained), [position, end-1) is shifted up one by one (word, then block: retain new, release old) and the
// value is stored at position the same way; the frame element's block is released last. Full: capacity doubles (at least 1,
// at most 0x1FFFFFFF; 0x08B5ADDC(0x08CA0DDC) throws past that), 0x08B35DA0 allocates, 0x08BC099C copies the prefix and the
// suffix around the retained value, 0x08BC08E4 destroys and guest::free frees the old range, begin/end/capacity update.
void func_08BC09EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            const u32 first = word(rt, end - 8u);
            const u32 shared = word(rt, end - 4u);
            put(rt, end, first);
            put(rt, end + 4u, shared);
            retain_block(rt, ctx, shared);
        }
        put(rt, vector + 4u, word(rt, vector + 4u) + 8u);
        const u32 block = word(rt, value + 4u);
        put(rt, frame.at(0x10u), word(rt, value));
        retain_block(rt, ctx, block);
        const u32 top = word(rt, vector + 4u);
        const u32 source_start = top - 0x10u;
        const s32 pairs = signed_of(source_start - position) >> 3;
        if (pairs > 0) {
            u32 source = source_start;
            u32 destination = top - 8u;
            for (s32 index = 0; index != pairs; ++index) {
                source -= 8u;
                destination -= 8u;
                const u32 moved = word(rt, source);
                const u32 old_block = word(rt, destination + 4u);
                put(rt, destination, moved);
                const u32 new_block = word(rt, source + 4u);
                if (new_block == old_block) continue;
                retain_block(rt, ctx, new_block);
                release_block(rt, ctx, word(rt, destination + 4u));
                put(rt, destination + 4u, new_block);
            }
        }
        const u32 saved = word(rt, frame.at(0x10u));
        const u32 current = word(rt, position + 4u);
        put(rt, position, saved);
        give(ctx, current);  // the result while no count below is touched
        if (block != current) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, position + 4u));
            put(rt, position + 4u, block);
        }
        release_block(rt, ctx, block);
        return;
    }
    const u32 begin = word(rt, vector);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count == 0x1FFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CA0DDCu});
    u32 slots;
    if (count == 0u) {
        slots = 1u;
    } else {
        slots = count << 1;
        if (slots < count) slots = 0x1FFFFFFFu;
    }
    u32 block = 0u;
    u32 bytes = 0u;
    if (slots != 0u) {
        bytes = slots << 3;
        block = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    const u32 front = call(rt, ctx, 0x08BC099Cu, {word(rt, vector), position, block, frame.at(0x2u)});
    if (front != 0u) {
        put(rt, front, word(rt, value));
        const u32 copied = word(rt, value + 4u);
        put(rt, front + 4u, copied);
        retain_block(rt, ctx, copied);
    }
    const u32 last = call(rt, ctx, 0x08BC099Cu, {position, word(rt, vector + 4u), front + 8u, frame.at(0x1u)});
    call(rt, ctx, 0x08BC08E4u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    if (old_begin != 0u) call(rt, ctx, 0x08B35254u, {old_begin});
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, last);
    put(rt, vector, block);
    give(ctx, block + bytes);
}

// Looks a name (a1 = pointer to a 12-byte header + characters string) up in the list at impl+0x98 of the registry at a0
// (impl = word(a0), 0: returns 0). Under 0x08B34888(impl+0x6C) .. 0x08BBCFA0(a0): compares entry names with 0x08B36170.
// A found entry with flag byte +0x14 != 0 gets a 0x14-byte handler (vtable 0x08CC52D0, object a3, function a2->+0,
// adjustment a2->+4, made by 0x08B62344) appended to its list at +0x18 (head, tail, count). Found without the flag: calls
// a2->+0 on object + (adjustment >> 1), directly or through the vtable at that object + function when adjustment bit 0
// is set. Returns 1 when found, else 0.
void func_08BC1AFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 registry = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 member = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 function = word(rt, member);
    put(rt, frame.at(0x10u), function);
    const u32 adjustment = word(rt, member + 4u);
    const u32 implementation = word(rt, registry);
    if (implementation == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B34888u, {implementation + 0x6Cu});
    const u32 impl = word(rt, registry);
    const u32 sentinel = impl + 0x98u;
    u32 entry = word(rt, impl + 0x98u);
    // The name is only read when the list has entries.
    const u32 key = entry != sentinel ? word(rt, name) : 0u;
    while (entry != sentinel) {
        const u32 entry_name = word(rt, entry + 8u);
        const u32 entry_length = word(rt, entry_name - 0xCu);
        put(rt, frame.at(0u), entry_length);
        const u32 key_length = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_length);
        const u32 common = key_length < entry_length ? key_length : entry_length;
        const u32 order = call(rt, ctx, 0x08B36170u, {entry_name, key, common});
        if (order == 0u && entry_length == key_length) break;
        entry = word(rt, entry);
    }
    u32 result = 0u;
    if (entry != sentinel) {
        if (u8_at(rt, entry + 0x14u) != 0u) {
            const u32 handler = call(rt, ctx, 0x08B62344u, {0x14u});
            put(rt, handler, 0x08CC52D0u);
            put(rt, handler + 8u, object);
            put(rt, handler + 0x10u, adjustment);
            put(rt, handler + 0xCu, word(rt, frame.at(0x10u)));
            put(rt, handler + 4u, 0u);
            const u32 list = entry + 0x18u;
            const u32 tail = word(rt, list + 4u);
            put(rt, list + 4u, handler);
            if (tail != 0u) put(rt, tail + 4u, handler);
            else put(rt, list, handler);
            put(rt, handler + 4u, 0u);
            put(rt, list + 8u, word(rt, list + 8u) + 1u);
            result = 1u;
        } else {
            const u32 target_object = object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
            u32 target;
            if ((adjustment & 1u) == 0u) {
                target = word(rt, frame.at(0x10u));
            } else {
                target = word(rt, word(rt, target_object) + word(rt, frame.at(0x10u)));
            }
            call_pointer(rt, ctx, target, {target_object});
            result = 1u;
        }
    }
    call(rt, ctx, 0x08BBCFA0u, {registry});
    give(ctx, result);
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
void func_08BDD948(Runtime &rt, AllegrexContext &ctx) {
    copy_pairs_r139(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2));
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
void func_08BDD9AC(Runtime &rt, AllegrexContext &ctx) {
    copy_pairs_r139(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2));
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
void func_08BDDB70(Runtime &rt, AllegrexContext &ctx) {
    copy_pairs_r139(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2));
}

// Copies argument 1 2-byte elements from argument 2 to argument 0 (every element copies the same source pair).
void func_08BDDC38(Runtime &rt, AllegrexContext &ctx) {
    copy_pairs_r139(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2));
}

} // namespace st_08BC09EC
} // namespace gt::game

GT_DECOMP(0x08BC09ECu, gt::game::st_08BC09EC::func_08BC09EC, gt::ReturnKind::Word);
GT_DECOMP(0x08BC1AFCu, gt::game::st_08BC09EC::func_08BC1AFC, gt::ReturnKind::Word);
GT_DECOMP(0x08BDD948u, gt::game::st_08BC09EC::func_08BDD948, gt::ReturnKind::Word);
GT_DECOMP(0x08BDD9ACu, gt::game::st_08BC09EC::func_08BDD9AC, gt::ReturnKind::Word);
GT_DECOMP(0x08BDDB70u, gt::game::st_08BC09EC::func_08BDDB70, gt::ReturnKind::Word);
GT_DECOMP(0x08BDDC38u, gt::game::st_08BC09EC::func_08BDDC38, gt::ReturnKind::Word);
