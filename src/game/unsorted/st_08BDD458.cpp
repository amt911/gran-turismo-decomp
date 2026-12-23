// Structured rewrites of functions from 08BDD458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDD458 {

using namespace gt::game::structured;

namespace {

// Destroys three 0x2C-byte members starting at `first`, last one first, through the first entry of each one's vtable.
static void destroy_members_660(Runtime &rt, AllegrexContext &ctx, u32 first) {
    for (u32 index = 3u; index != 0u; --index) {
        const u32 member = first + (index - 1u) * 0x2Cu;
        const u32 vtable = word(rt, member);
        give(ctx, vtable);
        call(rt, ctx, word(rt, vtable), {member});
    }
}

// The destructor part 08BDD458 and 08BDD558 share: both member arrays go and ten vtable words drop to the base one.
static void destroy_arrays_660(Runtime &rt, AllegrexContext &ctx, u32 object) {
    put(rt, object, 0x08CC5FC0u);
    give(ctx, 0x08CC5FC0u);
    if (object + 0x264u != 0u) destroy_members_660(rt, ctx, object + 0x264u);
    give(ctx, object + 0x1E0u);
    if (object + 0x1E0u != 0u) destroy_members_660(rt, ctx, object + 0x1E0u);
    const u32 base_vtable = 0x08CC6130u;
    give(ctx, base_vtable);
    for (const u32 offset : {0x10u, 0x1A0u, 0x174u, 0x144u, 0x118u, 0xECu, 0xC0u, 0x94u, 0x68u, 0x3Cu}) {
        put(rt, object + offset, base_vtable);
    }
}

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy` moves the elements.
static void copy_vector_660(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    give(ctx, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

// Fills `count` records of 0x1C bytes with copies of `source`: a word and two vectors at +4 and +0x10.
static void fill_records_660(Runtime &rt, AllegrexContext &ctx, u32 record, u32 count, u32 source, u32 scratch) {
    for (u32 index = 0u; index != count; ++index, record += 0x1Cu) {
        if (record != 0u) {
            put(rt, record, word(rt, source));
            copy_vector_660(rt, ctx, record + 4u, source + 4u, 0x08BDD8D8u, scratch + 1u);
            copy_vector_660(rt, ctx, record + 0x10u, source + 0x10u, 0x08BDD910u, scratch);
        }
        give(ctx, count);
    }
}

// Releases the shared blocks at +0x10 and +8 of `object`. Returns the second block when its destroy call is still due (the caller makes it).
static u32 release_children_660(Runtime &rt, AllegrexContext &ctx, u32 object) {
    release_block(rt, ctx, word(rt, object + 0x10u));
    const u32 block = word(rt, object + 8u);
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return 0u;
    call_virtual(rt, ctx, block, 8u, {block});
    return count_down(rt, ctx, block + 8u) ? block : 0u;
}

} // namespace

// Destructor of `object` (a0): destroys its two arrays of three members, resets the vtable words and ends in 0x08925F98(object).
void func_08BDD458(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        destroy_arrays_660(rt, ctx, object);
    }
    tail_call(ctx, 0x08925F98u, {object});
}

// Deleting form of the destructor of `object` (a0): as 08BDD458, then hands the object to 0x08B64654.
void func_08BDD558(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        destroy_arrays_660(rt, ctx, object);
        call(rt, ctx, 0x08925F98u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Walks the 16-byte records of [first, end): passes words +4 and +8 to 0x08BDD7D8, then frees the block at +4 if there is one.
void func_08BDDC68(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (u32 record = first; record != end; record += 0x10u) {
        call(rt, ctx, 0x08BDD7D8u, {word(rt, record + 4u), word(rt, record + 8u), frame.at(0u)});
        const u32 block = word(rt, record + 4u);
        give(ctx, block);
        if (block != 0u) call(rt, ctx, guest::free, {block});
    }
}

// Constructs `count` (a1) records at a0 as copies of the record at a2 (a word and two vectors of 2-byte elements).
void func_08BDE2F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    fill_records_660(rt, ctx, records, count, source, frame.at(0u));
}

// Constructs `count` (a1) records at a0 as copies of the record at a2; the same code as 08BDE2F0.
void func_08BDE5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    fill_records_660(rt, ctx, records, count, source, frame.at(0u));
}

// Destructor of `object` (a0): releases what is at +0x18 (0x08B28DC4) and the shared blocks at +0x10 and +8.
void func_08BE0010(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 last_block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC6838u);
        give(ctx, 0x08CC6838u);
        call(rt, ctx, 0x08B28DC4u, {object + 0x18u});
        last_block = release_children_660(rt, ctx, object);
    }
    if (last_block != 0u) {
        const u32 vtable = word(rt, last_block);
        give(ctx, vtable);
        tail_call(ctx, word(rt, vtable + 0xCu), {last_block});
    }
}

// Deleting destructor of `object` (a0): releases +0x18 and the shared blocks at +0x10 and +8, then hands the object to 0x08B64654.
void func_08BE0128(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC6838u);
        give(ctx, 0x08CC6838u);
        call(rt, ctx, 0x08B28DC4u, {object + 0x18u});
        release_block(rt, ctx, word(rt, object + 0x10u));
        release_block(rt, ctx, word(rt, object + 8u));
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Destructor of a derived `object` (a0): releases the shared block at +0x44, then does what 08BE0010 does.
void func_08BE03BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 last_block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 extra_block = word(rt, object + 0x44u);
        put(rt, object, 0x08CC6850u);
        release_block(rt, ctx, extra_block);
        put(rt, object, 0x08CC6838u);
        give(ctx, 0x08CC6838u);
        call(rt, ctx, 0x08B28DC4u, {object + 0x18u});
        last_block = release_children_660(rt, ctx, object);
    }
    if (last_block != 0u) {
        const u32 vtable = word(rt, last_block);
        give(ctx, vtable);
        tail_call(ctx, word(rt, vtable + 0xCu), {last_block});
    }
}

// Deleting destructor of `object` (a0): runs the pointer-to-member at +0xC/+0x10 on the sub-object at +8, then hands the object to 0x08B64654.
void func_08BE0724(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 flags = word(rt, object + 0x10u);
        put(rt, object, 0x08CC68C0u);
        const u32 adjustment = static_cast<u32>(signed_of(flags) >> 1);
        const u32 target = word(rt, object + 8u) + adjustment;
        u32 method = 0u;
        if ((flags & 1u) != 0u) {
            const u32 vtable = word(rt, target);
            method = word(rt, vtable + word(rt, object + 0xCu));
        } else {
            method = word(rt, object + 0xCu);
        }
        call_pointer(rt, ctx, method, {target, adjustment});
        put(rt, object, 0x08CC52E0u);
        give(ctx, 0x08CC52E0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08BDD458
} // namespace gt::game

GT_DECOMP(0x08BDD458u, gt::game::st_08BDD458::func_08BDD458, gt::ReturnKind::Word);
GT_DECOMP(0x08BDD558u, gt::game::st_08BDD458::func_08BDD558, gt::ReturnKind::Word);
GT_DECOMP(0x08BDDC68u, gt::game::st_08BDD458::func_08BDDC68, gt::ReturnKind::Word);
GT_DECOMP(0x08BDE2F0u, gt::game::st_08BDD458::func_08BDE2F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BDE5B0u, gt::game::st_08BDD458::func_08BDE5B0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE0010u, gt::game::st_08BDD458::func_08BE0010, gt::ReturnKind::Word);
GT_DECOMP(0x08BE0128u, gt::game::st_08BDD458::func_08BE0128, gt::ReturnKind::Word);
GT_DECOMP(0x08BE03BCu, gt::game::st_08BDD458::func_08BE03BC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE0724u, gt::game::st_08BDD458::func_08BE0724, gt::ReturnKind::Word);
