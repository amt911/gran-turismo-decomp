// MManager: the scripts' registry of native classes (MManager.registerClass(class)).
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
    Frame frame(game, 0x20u);
    const u32 manager_holder = frame.at(0x0u);
    const u32 class_holder = frame.at(0x4u);
    func_089C5850(game, manager_holder, self);
    func_08A92548(game, class_holder, argument);
    const Ptr<Object_089C72A0> manager = word(game, manager_holder);
    if (manager == 0u) gt_core_null_object_check(game);  // and the registration goes on with the null manager
    func_089C7CD4(game, manager, class_holder);
    gt_core_holder_destroy(game, class_holder);
    gt_core_holder_destroy(game, manager_holder);
}

} // namespace gt::game
