// MManager: the scripts' registry of native classes (MManager.registerClass(class)).
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

// MManager.registerClass(class): with exactly one argument, registers it. `self` is the script object of the manager.
GT_FUNCTION(0x089C7EC0u, MManager_registerClass, Void, (Game &game, u32, u32 self, u32 argc, u32 argument)) {
    if (argc != 1u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, manager_holder, 0u);
    GT_LOCAL(Object_089C7CD4_1, class_holder, 4u);
    mManager_holder_from(game, &manager_holder, self);
    hClass_holder_from_2(game, address_of(class_holder), argument);
    const Ptr<mManager> manager = manager_holder;
    if (manager == 0u) gt_core_null_object_check(game);  // and the registration goes on with the null manager
    define_and_register_class(game, manager, &class_holder);
    gt_core_holder_destroy(game, pointer_cast<u32>(&class_holder));
    gt_core_holder_destroy(game, &manager_holder);
}

} // namespace gt::game
