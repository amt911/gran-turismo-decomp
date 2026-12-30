// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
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
    return func_08B09A04(game, g_pdi_network);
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

// Passes the flag and the value on to the object's inner object, if there is one.
GT_FUNCTION(0x08905E90u, advance_inner_entries, Void, (Game &game, Ptr<Object_08905E90> self, u32 flag, float value)) {
    const Ptr<Object_08AF7A70> inner = inner_object(game, self);
    if (inner != 0u) advance_entries_by_kind(game, inner, flag, value);
}

GT_FUNCTION(0x08905F30u, visit_inner_entries, Void, (Game &game, Ptr<Object_08905E90> self, u32 value)) {
    const Ptr<Object_08AF70C4> inner = inner_object(game, self);
    if (inner != 0u) visit_entries_of_kind(game, inner, value);
}

GT_FUNCTION(0x08905FB4u, reset_inner_records, Void, (Game &game, Ptr<Object_08905E90> self, u32 value)) {
    const Ptr<Object_0890153C> inner = inner_object(game, self);
    if (inner != 0u) reset_records_by_kind(game, inner, value);
}

GT_FUNCTION(0x089060A4u, apply_inner_keyframes, Void, (Game &game, Ptr<Object_08905E90> self)) {
    const Ptr<Object_0890153C> inner = inner_object(game, self);
    if (inner != 0u) apply_blended_keyframes(game, inner);
}

GT_FUNCTION(0x08A2DF3Cu, MPDINetwork_stopAdHocMatching, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = global_object(game);
    }
    return func_08B3027C(game, object);
}

GT_FUNCTION(0x08A2DF60u, MPDINetwork_openAdHocMatchingEntry, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = global_object(game);
    }
    return reset_key_if_active(game, object);
}

GT_FUNCTION(0x08A2DF84u, MPDINetwork_closeAdHocMatchingEntry, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = global_object(game);
    }
    return send_current_time(game, object);
}

GT_FUNCTION(0x08A2DFA8u, MPDINetwork_resetAdHocMatchingKey, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = global_object(game);
    }
    return reset_matching_key(game, object);
}

// `time` times the object's factor times `weight`, as a truncated integer
GT_FUNCTION(0x08AE4120u, scale_time_by_factor, Word, (Game &game, Ptr<Object_08AE3678> self, u32 time, float weight)) {
    const float factor = self->time_scale;
    const float scaled = hot::psp_mul(hot::psp_mul(static_cast<float>(static_cast<s32>(time)), factor), weight);
    return static_cast<u32>(trunc_w_s(scaled));
}

} // namespace gt::game
