// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

using CopyOwner = void (*)(Game &game, u32 result, u32 member, u32 holder);

// Builds an owner object from self[0xC] and, as far as the level in host allows (8 or more, 7 or more), resets the pointer at +8 of each
// 12-byte entry of two of its vectors from the array the host gives. Then hands the host's result to the owner and to `finish`.
static u32 build_owner(Game &game, u32 self, u32 host, CopyOwner finish) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    const u32 source = word(game, self + 0xCu);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 block = allocate_memory(game, 0x34u, 4u);
    hCode_construct(game, block, source);
    local_0 = block;
    func_08A90470(game, &holder, address_of(local_0));
    const struct {
        u32 threshold;
        u32 vector;
    } passes[2] = {{8u, 0x24u}, {7u, 0x18u}};
    for (const auto &pass : passes) {
        const u32 object = word(game, word(game, host + 0x34u) + 0x30u);
        if (object == 0u) gt_core_null_object_check(game);
        if (signed_of(word(game, object + 0x34u)) < signed_of(pass.threshold)) continue;
        const u32 owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 vector = owner + pass.vector;
        const u32 count = static_cast<u32>(signed_of(word(game, vector + 4u) - word(game, vector)) >> 2) * 0xAAAAAAABu;
        u32 cursor = func_08A6159C(game, host, count);
        u32 begin = word(game, vector);
        u32 end = word(game, vector + 4u);
        u32 offset = 0u;
        for (u32 index = 0u; index < static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu; ++index) {
            const u32 entry = offset + begin + 8u;
            offset += 0xCu;
            if (cursor != entry) {
                gt_core_holder_reset(game, entry, word(game, cursor));
                end = word(game, vector + 4u);
                begin = word(game, vector);
            }
            cursor += 4u;
        }
    }
    const u32 result = func_08A61624(game, host);
    const u32 owner = holder;
    if (owner == 0u) gt_core_null_object_check(game);
    set_weak_smart_pointer(game, owner, result);
    finish(game, result, self + 8u, address_of(holder));
    return gt_core_holder_destroy(game, &holder);
}

} // namespace

// Builds the owner object for self from host; call_method_with_built_value receives the host's result.
GT_FUNCTION(0x08C233D0u, Class_08CD2A20_build_built_value_owner, Word, (Game &game, Ptr<Object_08A635E0> self, Ptr<Object_08A61584> host)) {
    return build_owner(game, self, host, with_words<call_method_with_built_value>);
}

// As Class_08CD2A20_build_built_value_owner, with call_method_with_temporary_value receiving the host's result.
GT_FUNCTION(0x08C23660u, Class_08CD2BB0_build_temporary_value_owner, Word, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08A61584> host)) {
    return build_owner(game, self, host, with_words<call_method_with_temporary_value>);
}

} // namespace gt::game
