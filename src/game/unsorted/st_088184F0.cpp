// Structured rewrites of functions from 088184F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088184F0 {

using namespace gt::game::structured;

namespace {

// The teardown that 0x088184F0 and 0x0881C378 share apart from the vtable: the member at +0x18, if any, is handed the word
// at +0x14 through its vtable[0] and both are cleared; then 0x08A780B0 runs and 0x08A5BC54(object, 0x1C, 4) finishes.
static void destroy_with_member_302(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, vtable);
        give(ctx, vtable);
        const u32 member = word(rt, object + 0x18u);
        if (member != 0u) {
            call_virtual(rt, ctx, member, 0u, {member, word(rt, object + 0x14u)});
            put(rt, object + 0x18u, 0u);
            put(rt, object + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0x1Cu, 4u});
}

} // namespace

// Destructor of the object in a0 (vtable 0x08CBE1F0): detaches the member at +0x18, then runs the base teardown.
void func_088184F0(Runtime &rt, AllegrexContext &ctx) {
    destroy_with_member_302(rt, ctx, 0x08CBE1F0u);
}

// Builds a string into the holder a0: for a mode a1 below 3, the one made from 0x08CF6ED8; otherwise 0x08B1B2F4 of what the
// virtual +0x3C of the three objects held at a2 answers. The temporary holder is released.
void func_08818680(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 1));
    const u32 holders = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (mode < 3) {
        const u32 temporary = frame.at(0u);
        call(rt, ctx, 0x08A76AACu, {temporary, 0x08CF6ED8u});
        if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
        return;
    }
    u32 answers[3];
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 object = word(rt, holders + i * 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
        answers[i] = call_virtual(rt, ctx, object, 0x3Cu, {object});
    }
    const u32 temporary = frame.at(4u);
    const u32 built = call(rt, ctx, 0x08B1B2F4u, {answers[0], answers[1], answers[2]});
    call(rt, ctx, 0x08A5FA8Cu, {temporary, built});
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Initialises the object a0 for a1 entries of 34 bytes: clears its two 0x190-byte tables at +0x34 and +0x1C4, allocates the
// entries (kept at +0x30) and clears them.
void func_0881A7AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 bytes = count * 34u;
    u32 entries = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object + 0x14u, 0xFFFFFFFFu);
        put(rt, object, count);
        put(rt, object + 0x10u, 0xFFFFFFFFu);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        call(rt, ctx, guest::memset, {object + 0x34u, 0u, 0x190u});
        call(rt, ctx, guest::memset, {object + 0x1C4u, 0u, 0x190u});
        entries = call(rt, ctx, 0x08B2B4D8u, {0x10u, bytes});
        put(rt, object + 0x30u, entries);
    }
    tail_call(ctx, guest::memset, {entries, 0u, bytes});
}

// Address of the 34-byte entry of the table at a0+0x30 whose index 0x089301C4(a2, a3) gives.
void func_0881A880(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x089301C4u, {argument(ctx, 2), argument(ctx, 3)});
    give(ctx, word(rt, object + 0x30u) + index * 34u);
}

// Bit t1 of the high nibble of byte 2 + t0 of the entry that 0x0881A840 finds with the same arguments.
void func_0881A9CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 offset = argument(ctx, 4);
    const u32 bit = argument(ctx, 5);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x0881A840u,
                           {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), offset, bit});
    const u32 flags = u8_at(rt, entry + offset + 2u) >> 4;
    give(ctx, flags >> (bit & 31u) & 1u);
}

// Counts the cars of the 30 slots (8 bytes each, from a0+0x354) up to the first whose 64-bit car code is all ones.
void func_0881AF30(Runtime &rt, AllegrexContext &ctx) {
    const u32 slots = argument(ctx, 0) + 0x354u;
    GuestFrame frame(ctx, 0x20u);
    u32 count = 0u;
    for (; count < 30u; ++count) {
        if (call_wide(rt, ctx, guest::car_code, {slots + count * 8u}) == ~u64{0}) break;
    }
    give(ctx, count);
}

// Asks 0x0881B820 about the pair (a0, a1) in both orders and stores the answers at a2 and a3.
void func_0881B950(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 first_result = argument(ctx, 2);
    const u32 second_result = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    put(rt, first_result, call(rt, ctx, 0x0881B820u, {first, second, 1u}));
    put(rt, second_result, call(rt, ctx, 0x0881B820u, {second, first, 1u}));
}

// Destructor of the object in a0 (vtable 0x08CBE450): same teardown as 0x088184F0.
void func_0881C378(Runtime &rt, AllegrexContext &ctx) {
    destroy_with_member_302(rt, ctx, 0x08CBE450u);
}

// With a count a2 above 0, formats into the holder a0 the favourite of the object at *a3, picked by the number that the text
// of 0x0881BD98 stands for.
void func_0881E8E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 text_holder = frame.at(4u);
    call(rt, ctx, 0x0881BD98u, {text_holder});
    const u32 text = word(rt, text_holder);
    if (text == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 number = call(rt, ctx, 0x0881B068u, {text});
    call(rt, ctx, guest::holder_destroy, {text_holder});
    const u32 object = word(rt, object_pointer);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
    const u32 collection = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 favorite = call(rt, ctx, guest::get_favorite_by_index, {number, collection});
    const u32 result = frame.at(0u);
    call(rt, ctx, 0x08857EE4u, {result, favorite, 0u});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Static init / exit of the globals at 0x08CE2AD8: (1, 0xFFFF) sets up 0x08CE2AE0 and clears the two pointers; (0, 0xFFFF)
// drops their weak references and tears 0x08CE2AE0 down. Anything else does nothing.
void func_088209A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode == 1u) {
            give(ctx, 0xFFFFu);
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08B28DCCu, {0x08CE2AE0u});
            put(rt, 0x08CE2ADCu, 0u);
            put(rt, 0x08CE2AD8u, 0u);
            give(ctx, 0x08CE0000u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (mode != 0u || priority != 0xFFFFu) return;
        for (u32 slot = 0x08CE2AD8u; slot <= 0x08CE2ADCu; slot += 4u) {
            give(ctx, 0x08CE0000u);
            const u32 block = word(rt, slot);
            if (block != 0u) call(rt, ctx, guest::object_release_weak, {block});
        }
    }
    tail_call(ctx, 0x08B28DC4u, {0x08CE2AE0u});
}

// Looks up the two objects for (a0, a1) and, when both exist, has 0x0899C764 build a value from them and a string made from
// a0, hands it to the first and releases the temporaries.
void func_08820D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 target = call(rt, ctx, 0x08820B14u, {owner, key});
    const u32 source = call(rt, ctx, 0x08820AC0u);  // the asm sets no argument here
    if (target == 0u || source == 0u) return;
    const u32 name = frame.at(4u);
    const u32 value = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {name, owner, frame.at(1u)});
    call(rt, ctx, 0x0899C764u, {value, target, source, name, key});
    call(rt, ctx, 0x089A9324u, {target, value});
    call(rt, ctx, guest::holder_destroy, {value});
    // The string's header is 12 bytes before its text; the shared empty one is not counted.
    const u32 text = word(rt, name);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 previous = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (previous <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Resizes the 2-byte range a0 (begin, end at +0 / +4) around the position 0x088212D0(a1) gives, below the middle through
// 0x08B8A828 and otherwise through 0x08B8AB38, then moves the range's length in bytes from a1 to its start.
void func_088219F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 range = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 position = call(rt, ctx, 0x088212D0u, {source});
    const u32 begin = word(rt, range);
    const u32 end = word(rt, range + 4u);
    const u32 half = static_cast<u32>(signed_of(end - begin) >> 1);
    const u32 tag = frame.at(0u);
    put16(rt, tag, 0u);
    if (position < half) {
        call(rt, ctx, 0x08B8A828u, {range, begin + position * 2u, end, tag});
    } else {
        call(rt, ctx, 0x08B8AB38u, {range, end, position - half, tag});
    }
    const u32 first = word(rt, range);
    const u32 bytes = (word(rt, range + 4u) - first) & ~1u;
    call(rt, ctx, guest::memmove, {first, source, bytes});
}

} // namespace st_088184F0
} // namespace gt::game

GT_DECOMP(0x088184F0u, gt::game::st_088184F0::func_088184F0, gt::ReturnKind::Word);
GT_DECOMP(0x08818680u, gt::game::st_088184F0::func_08818680, gt::ReturnKind::Word);
GT_DECOMP(0x0881A7ACu, gt::game::st_088184F0::func_0881A7AC, gt::ReturnKind::Word);
GT_DECOMP(0x0881A880u, gt::game::st_088184F0::func_0881A880, gt::ReturnKind::Word);
GT_DECOMP(0x0881A9CCu, gt::game::st_088184F0::func_0881A9CC, gt::ReturnKind::Word);
GT_DECOMP(0x0881AF30u, gt::game::st_088184F0::func_0881AF30, gt::ReturnKind::Word);
GT_DECOMP(0x0881B950u, gt::game::st_088184F0::func_0881B950, gt::ReturnKind::Word);
GT_DECOMP(0x0881C378u, gt::game::st_088184F0::func_0881C378, gt::ReturnKind::Word);
GT_DECOMP(0x0881E8E4u, gt::game::st_088184F0::func_0881E8E4, gt::ReturnKind::Word);
GT_DECOMP(0x088209A0u, gt::game::st_088184F0::func_088209A0, gt::ReturnKind::Word);
GT_DECOMP(0x08820D1Cu, gt::game::st_088184F0::func_08820D1C, gt::ReturnKind::Word);
GT_DECOMP(0x088219F8u, gt::game::st_088184F0::func_088219F8, gt::ReturnKind::Word);
