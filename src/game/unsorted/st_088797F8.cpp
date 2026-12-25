// Structured rewrites of functions from 088797F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088797F8 {

using namespace gt::game::structured;

// Object method (a0 = object): like func_08879720 with the shared float parse and the node's other setter (0x08870448).
void func_088797F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x10u);
    call(rt, ctx, 0x08AB85F0u, {text});
    call(rt, ctx, 0x088755E4u, {self, frame.at(4u), text, 3u});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {text});
    if (signed_of(word(rt, frame.at(0x18u))) >= 3) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0u, name});
        if (found != 0u) {
            const u32 converted = call(rt, ctx, 0x0886A9A0u, {found, 4u});
            const u32 target = call(rt, ctx, 0x08B93734u, {converted});
            if (target != 0u) {
                call(rt, ctx, 0x08870448u, {target}, {float_at(rt, frame.at(4u)), float_at(rt, frame.at(8u)), float_at(rt, frame.at(0xCu))});
            }
        }
    }
    const u32 data = word(rt, frame.at(0x10u));
    const u32 header = data - 0xCu;
    give(ctx, 0x08D75298u);  // the shared empty header, which is never released
    if (header != 0x08D75298u && signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
    }
}

// Object method (a0 = object): calls virtual +0x20 of object->field_0 for each of the +0x364 entries of 12 bytes at
// +0xC, clears +0x364, then for each of the +0x366 records at +0x128 runs the object's virtual +0x10, +0x14, +0x24
// and +0x14 again, and clears +0x366.
void func_0887C3AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (s16_at(rt, object + 0x364u) > 0) {
        u32 entry = object + 0xCu;
        for (s32 done = 0; done < s16_at(rt, object + 0x364u); ++done) {
            const u32 owner = word(rt, object);
            const u32 target = word(rt, word(rt, owner) + 0x20u);
            call_pointer(rt, ctx, target, {owner, entry});
            entry += 0xCu;
        }
    }
    const s32 span_count = s16_at(rt, object + 0x366u);
    put16(rt, object + 0x364u, 0u);
    give(ctx, static_cast<u32>(span_count));
    if (span_count > 0) {
        u32 record = object;
        u32 span = object + 0x12Cu;
        for (s32 done = 0; done < s16_at(rt, object + 0x366u); ++done) {
            const u32 first = word(rt, record + 0x128u);
            const u32 result = call_virtual(rt, ctx, first, 0x10u, {first});
            const u32 second = word(rt, record + 0x128u);
            call_virtual(rt, ctx, second, 0x14u, {second, word(rt, record + 0x124u)});
            const u32 owner = word(rt, object);
            call_virtual(rt, ctx, owner, 0x24u, {owner, word(rt, record + 0x128u), span});
            span += 0xCu;
            const u32 third = word(rt, record + 0x128u);
            call_virtual(rt, ctx, third, 0x14u, {third, result});
            record += 0xCu;
        }
        give(ctx, 0u);  // the failed `done < count` test
    }
    put16(rt, object + 0x366u, 0u);
}

} // namespace st_088797F8
} // namespace gt::game

GT_DECOMP(0x088797F8u, gt::game::st_088797F8::func_088797F8, gt::ReturnKind::Word);
GT_DECOMP(0x0887C3ACu, gt::game::st_088797F8::func_0887C3AC, gt::ReturnKind::Word);
