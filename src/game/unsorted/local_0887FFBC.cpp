// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool guard_acquire(Game &game, u32 guard) {
    return u8_at(game, guard) == 0u && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u;
}

// 0x0887FFBC.
void construct_pair_holder(Game &game, u32 self, u32 name, u32 index) {
    GT_FRAME(0x20u);
    constexpr u32 kGuard = &g_08D75E08;
    constexpr u32 kInstance = &g_08D75E10;
    func_0886AD04(game, self, name, index);
    put(game, self, methods_08CC11C8);
    put(game, self + 0x70u, methods_08CC1204);
    const u32 block = static_cast<u32>(operator_new(game, 0x78u));
    func_08886A60(game, block + 4u);
    func_0886FA58(game, block + 0x14u);
    func_08884AC8(game, block + 0x28u);
    const u32 inner = block + 0x50u;
    func_088710DC(game, block + 0x3Cu);
    func_0886FC04(game, inner);
    func_0886FDB0(game, block + 0x64u);
    func_0886F8BC(game);
    put(game, self + 0x74u, block);
    if (guard_acquire(game, kGuard)) {
        put(game, kInstance, methods_08CC1270);
        cxa_guard_release(game, kGuard);
    }
    u32 member = word(game, self + 0x74u);
    put(game, self + 0x78u, kInstance);
    func_0886AAA4(game, self, member + 4u);
    member = word(game, self + 0x74u);
    func_0886AAA4(game, self, member + 0x14u);
    member = word(game, self + 0x74u);
    func_0886AAA4(game, self, member + 0x28u);
    member = word(game, self + 0x74u);
    frame.close();
    func_0886AAA4(game, self, member + 0x3Cu);
}

} // namespace

GT_FUNCTION(0x0887FFBCu, func_0887FFBC, Void, (Game &game, Ptr<Object_0887F704> self, Ptr<u8> name, Ptr<Object_0886AF24> object)) {
    construct_pair_holder(game, self, name, object);
}

} // namespace gt::game
