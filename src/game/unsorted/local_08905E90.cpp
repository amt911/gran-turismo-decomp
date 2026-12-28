// Functions that share the helpers of this file.
#include "gt/types/08AE.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 global_object(Game &game) {
    return func_08B09A04(game, word(game, 0x08CF6648u));
}

u32 inner_object(Game &game, u32 self) {
    u32 answer = 0u;
    if (self == 0u) return 0u;
    answer = word(game, self + 0x48u);
    return answer;
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x08905E90u, func_08905E90, Void, (Game &game, Ptr<Object_08905E90> a0, u32 a1, float f0)) {
    const Ptr<Object_08AF7A70> inner = inner_object(game, a0);
    if (inner != 0u) func_08AF7A70(game, inner, a1, f0);
}

GT_FUNCTION(0x08905F30u, func_08905F30, Void, (Game &game, Ptr<Object_08905E90> a0, u32 a1)) {
    const Ptr<Object_08AF70C4> inner = inner_object(game, a0);
    if (inner != 0u) func_08AF70C4(game, inner, a1);
}

GT_FUNCTION(0x08905FB4u, func_08905FB4, Void, (Game &game, Ptr<Object_08905E90> a0, u32 a1)) {
    const Ptr<Object_0890153C> inner = inner_object(game, a0);
    if (inner != 0u) func_08AF7030(game, inner, a1);
}

GT_FUNCTION(0x089060A4u, func_089060A4, Void, (Game &game, Ptr<Object_08905E90> a0)) {
    const Ptr<Object_0890153C> inner = inner_object(game, a0);
    if (inner != 0u) func_08AF7214(game, inner);
}

GT_FUNCTION(0x08A2DF3Cu, MPDINetwork_stopAdHocMatching, Word, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = global_object(game);
    }
    return func_08B3027C(game, object);
}

GT_FUNCTION(0x08A2DF60u, MPDINetwork_openAdHocMatchingEntry, Word, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = global_object(game);
    }
    return func_08B2FE7C(game, object);
}

GT_FUNCTION(0x08A2DF84u, MPDINetwork_closeAdHocMatchingEntry, Word, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = global_object(game);
    }
    return func_08B30F84(game, object);
}

GT_FUNCTION(0x08A2DFA8u, MPDINetwork_resetAdHocMatchingKey, Word, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = global_object(game);
    }
    return func_08B2F44C(game, object);
}

GT_FUNCTION(0x08AE4120u, func_08AE4120, Word, (Game &game, Ptr<Object_08AE3678> a0, u32 a1, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    kept_f2 = a0->f50;
    kept_f0 = static_cast<float>(static_cast<s32>(a1));
    kept_f0 = hot::psp_mul(kept_f0, kept_f2);
    kept_f0 = hot::psp_mul(kept_f0, f0);
    return static_cast<u32>(trunc_w_s(kept_f0));
}

} // namespace gt::game
