// Functions that share the helpers of this file.
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float add_floats(float a, float b) {
    if (b != b) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    if (a != a) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    return a + b;
}

float div_floats(float a, float b) {
    if (a != a) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (b != b) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return a / b;
}

u32 vcall(Game &game, u32 object, u32 offset, u32 argument) {
    return call_address(game, word(game, word(game, object) + offset), {object, argument}).v0;
}

} // namespace

GT_FUNCTION(0x088C22C8u, func_088C22C8, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    const Ptr<Object_088BC9A8> inner = address_of(self->f4);
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    func_088BCA5C(game, self);
    const Ptr<Object_088BB57C> state = self->f24;
    const u32 mode = state->fA5;
    if (mode == 7u || mode == 9u) {
        func_088BD0C4(game, self, 0.0f);
        return;
    }
    const s32 ending = static_cast<s8>(u8(inner->f4->f3));
    if (ending != 0) {
        if (ending == 2) func_088C4BB0(game, self);
    } else if (mode == 0u) {
        if (state->f10 != 7u) {
            const Ptr<Object_088BBED4> member = self->f1C;
            const u32 answer = vcall(game, member, 0x24u, 7u);
            if (answer != state->f10) func_088BF94C(game, answer, self);
        }
    } else if (mode == 1u || mode == 2u || mode == 4u || mode == 5u) {
        const u32 countdown = state->f52;
        if (countdown != 0u) state->f52 = countdown - 1u;
        const Ptr<Object_088C22C8_entry> entry = func_088DF13C(game, inner->f8, inner->fC);
        const u32 flags = state->f2;
        if (entry->f25 != 0u && (flags & 2u) == 0u) {
            state->f2 = flags | 2u;
            state->f52 = 0x78u;
            const Ptr<Object_088BBED4> member = self->f1C;
            const u32 answer = func_088BF760(game, member, inner);
            const u32 reported = vcall(game, member, 0x24u, answer);
            func_088BF94C(game, reported, self);
        } else {
            const u32 kind = self->f24->f10;
            const Ptr<Object_088BBED4> member = self->f1C;
            if (kind == 7u) {
                u32 answer;
                if (mode == 2u || mode == 4u) {
                    const u32 asked = vcall(game, member, 0x18u, 3u);
                    answer = vcall(game, member, 0x24u, asked != 0u ? 3u : 6u);
                    if (answer == 0xFFFFFFFFu) answer = 6u;
                } else {
                    const u32 index = func_088BF760(game, member, inner);
                    answer = vcall(game, member, 0x24u, index);
                }
                func_088BF94C(game, answer, self);
                if (answer != 3u) func_088BF978(game, 6u, 0u, self);
            } else if (vcall(game, member, 0x18u, 7u) == 0u && vcall(game, member, 0x18u, 3u) != 0u) {
                if (inner->f4->f69E == 4u && kind - 3u >= 2u)
                    func_088BF978(game, 3u, 1u, self);
            }
        }
    }
    const float answer_2 = func_088BEC3C(game, self);
    const float kept = answer_2;
    if (self->f24->f12 != 0u) {
        const Ptr<Object_088B8F38_1> counter = self->f2C;
        counter->f0 &= ~1u;
    }
    func_088BC21C(game, self);
    float total = 0.0f;
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Object_088C22C8_record> record = address_of(inner->f4->f70[lane]);
        const Ptr<float> element = func_0894268C(game, inner->f0, lane, record->fE9);
        total = add_floats(total, *element);
    }
    float ratio = div_floats(inner->f4->f720, hot::psp_mul(total, 0.25f));
    if (ratio < 0.0f) ratio = -ratio;
    GT_LOCAL(Object_088C12B0_1, buffer, 4u);
    buffer.f14 = ratio;
    buffer.f18 = 0u;
    const u32 first = func_088BFE70(game, self, pointer_cast<Object_088BC574_2>(&buffer));
    func_088C0738(game, self, pointer_cast<Object_088C0738_1>(&buffer));
    const s32 tail = static_cast<s8>(u8(inner->f4->f3));
    if (tail != 0) {
        if (tail == 4) return;
    } else if (mode == 0u) {
        return;
    }
    const u32 value = func_088B1A0C(game, self->f0);
    u32 both = 0u;
    if (value - 2u < 2u) {
        const Ptr<Object_088C22C8_found> found = func_088B29FC(game, self->f0, inner->fC);
        const u32 step = (found->f3FC ^ 1u) != 0u ? 2u : 0u;
        const u32 base = inner->f4 + step * 0x118u;
        if (((1u << (u8_at(game, base + 0x159u) & 31u)) & 0x2Cu) != 0u &&
            ((1u << (u8_at(game, base + 0x271u) & 31u)) & 0x2Cu) != 0u)
            both = 1u;
    }
    buffer.f1C = both;
    func_088C10B0(game, self, pointer_cast<Object_088C10B0_1>(&buffer));
    bits(local_0) = 0u;
    const float answer_3 = func_088BE248(game, self, pointer_cast<Vector4>(&buffer), &local_0);
    const float scaled = answer_3;
    func_088BC000(game, self, scaled);
    func_088C12B0(game, self, &buffer, first, kept, local_0);
}

} // namespace gt::game
