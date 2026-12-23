// Structured rewrites of functions from 0880C578 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880C578 {

using namespace gt::game::structured;

// Hands the object held by the global at 0x08CE2994 to 0x0880C3A8.
void func_0880C578(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);  // high half of the global's address, still in v0 when the callee starts
    tail_call(ctx, 0x0880C3A8u, {word(rt, 0x08CE2994u)});
}

// Calls 0x0880D6E8(1, 0xFFFF).
void func_0880D738(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880D6E8u, {1u, 0xFFFFu});
}

// Hands the object held by the global at 0x08CE29CC to 0x0880DA5C.
void func_0880DB3C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);  // high half of the global's address, still in v0 when the callee starts
    tail_call(ctx, 0x0880DA5Cu, {word(rt, 0x08CE29CCu)});
}

// (table, index < 10): sets flag 0x4000 at +0xE0 of the entry's object; then, if the float at +0x90 of the first object of its
// group of three is <= 0 or its virtual 0x1A4 returns non-zero, calls virtual 0x1A8 and 0x08A0F0CC on each of the three.
void func_0880DC94(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    u32 last_object;
    {
        GuestFrame frame(ctx, 0x10u);
        if (index >= 10) {
            give(ctx, 0u);
            return;
        }
        u32 first_of_group = 0u;
        u32 entry = 0x2Eu;
        if (index >= 0) {
            first_of_group = static_cast<u32>(index) * 3u;
            entry = static_cast<u32>(index) + 0x2Eu;
        }
        const u32 flagged = word(rt, table + entry * 4u + 0x24u);
        const u32 group = table + (first_of_group + 5u) * 4u + 0x180u;
        const u32 flags = word(rt, flagged + 0xE0u) | 0x4000u;
        put(rt, flagged + 0xE0u, flags);
        const u32 leader = word(rt, group);
        if (!(float_at(rt, leader + 0x90u) <= 0.0f) && call_virtual(rt, ctx, leader, 0x1A4u, {leader}) == 0u) return;
        for (u32 member = 0u;; ++member) {
            const u32 slot = group + member * 4u;
            const u32 object = word(rt, slot);
            call_virtual(rt, ctx, object, 0x1A8u, {object, 0u});
            last_object = word(rt, slot);
            if (member == 2u) break;
            call(rt, ctx, 0x08A0F0CCu, {last_object});
        }
    }
    tail_call(ctx, 0x08A0F0CCu, {last_object});
}

// Calls 0x0880DDC0(1, 0xFFFF).
void func_0880DE34(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880DDC0u, {1u, 0xFFFFu});
}

// Hands the object held by the global at 0x08CE29E8 to 0x0880FA20.
void func_0880FBF4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);  // high half of the global's address, still in v0 when the callee starts
    tail_call(ctx, 0x0880FA20u, {word(rt, 0x08CE29E8u)});
}

// Returns the entry of the four-word table at 0x08CDC5FC selected by the object's byte at +4, or 0 when it is out of range.
void func_08817934(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = u8_at(rt, object + 4u);
    u32 value = 0u;
    if (kind < 4u) value = word(rt, 0x08CDC5FCu + kind * 4u);
    give(ctx, value);
}

// Calls 0x08817A68(1, 0xFFFF).
void func_08817AFC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08817A68u, {1u, 0xFFFFu});
}

// Calls 0x08817A54, then virtual 0xDC(object, 0) of the object held at argument 1, and hands both results to 0x08817C2C.
void func_08817EBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    u32 first, second;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call(rt, ctx, 0x08817A54u, {argument(ctx, 0), holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u});
        second = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    }
    tail_call(ctx, 0x08817C2Cu, {first, second});
}

// Appends the 0x94-byte record at argument 1 to the array of the container at argument 0 + 4 (count at +4, records from +0x10),
// after calling 0x08B89DAC when the word at +0xC is 0x64; ends in 0x08B89DD4(container, 1).
void func_08818168(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0) + 4u;
    const u32 source = argument(ctx, 1);
    u32 final_word;
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, container + 0xCu) == 0x64u) call(rt, ctx, 0x08B89DACu, {container, 1u});
        const u32 count = word(rt, container + 4u);
        const u32 record = container + count * 0x94u + 0x10u;
        for (u32 offset = 0u; offset != 0x90u; offset += 0x10u) {
            const u32 word0 = word(rt, source + offset);
            const u32 word1 = word(rt, source + offset + 4u);
            const u32 word2 = word(rt, source + offset + 8u);
            const u32 word3 = word(rt, source + offset + 0xCu);
            put(rt, record + offset, word0);
            put(rt, record + offset + 4u, word1);
            put(rt, record + offset + 8u, word2);
            put(rt, record + offset + 0xCu, word3);
        }
        final_word = word(rt, source + 0x90u);
        put(rt, record + 0x90u, final_word);
    }
    give(ctx, final_word);
    tail_call(ctx, 0x08B89DD4u, {container, 1u});
}

// Hands the object held by the global at 0x08CE2A94 to 0x08818A04.
void func_08818C2C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);  // high half of the global's address, still in v0 when the callee starts
    tail_call(ctx, 0x08818A04u, {word(rt, 0x08CE2A94u)});
}

// Calls 0x0881AB64 with the object and its member at +0x1C4.
void func_0881AC30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0881AB64u, {object, object + 0x1C4u});
}

} // namespace st_0880C578
} // namespace gt::game

GT_DECOMP(0x0880C578u, gt::game::st_0880C578::func_0880C578, gt::ReturnKind::Word);
GT_DECOMP(0x0880D738u, gt::game::st_0880C578::func_0880D738, gt::ReturnKind::Word);
GT_DECOMP(0x0880DB3Cu, gt::game::st_0880C578::func_0880DB3C, gt::ReturnKind::Word);
GT_DECOMP(0x0880DC94u, gt::game::st_0880C578::func_0880DC94, gt::ReturnKind::Word);
GT_DECOMP(0x0880DE34u, gt::game::st_0880C578::func_0880DE34, gt::ReturnKind::Word);
GT_DECOMP(0x0880FBF4u, gt::game::st_0880C578::func_0880FBF4, gt::ReturnKind::Word);
GT_DECOMP(0x08817934u, gt::game::st_0880C578::func_08817934, gt::ReturnKind::Word);
GT_DECOMP(0x08817AFCu, gt::game::st_0880C578::func_08817AFC, gt::ReturnKind::Word);
GT_DECOMP(0x08817EBCu, gt::game::st_0880C578::func_08817EBC, gt::ReturnKind::Word);
GT_DECOMP(0x08818168u, gt::game::st_0880C578::func_08818168, gt::ReturnKind::Word);
GT_DECOMP(0x08818C2Cu, gt::game::st_0880C578::func_08818C2C, gt::ReturnKind::Word);
GT_DECOMP(0x0881AC30u, gt::game::st_0880C578::func_0881AC30, gt::ReturnKind::Word);
