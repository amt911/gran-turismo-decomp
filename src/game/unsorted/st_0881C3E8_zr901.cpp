// Structured rewrites of functions from 0881C3E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets up a script object (argument 0): runs its virtual +0x108 on the string at 0x08C98F48, keeps a weak reference in
// +0x38 to what 0x08A76A94 returns, then registers its names and callbacks.
GT_FUNCTION(0x0881C3E8u, func_0881C3E8, Word, (Game &game, Ptr<Object_08808D54> script)) {
    u32 result = 0u;
    struct Entry {
        u32 name;
        u32 callback;
    };
    static constexpr Entry methods[] = {
        {0x08C98F94u, 0x0881CDC4u},
        {0x08C98F9Cu, 0x0881CEF4u},
        {0x08C98FA8u, 0x0881D004u},
        {0x08C98FB0u, 0x0881D18Cu},
        {0x08C98FB8u, 0x0881D2ECu},
        {0x08C98FC0u, 0x0881D450u},
        {0x08C98FD0u, 0x0881D538u},
        {0x08C98FD8u, 0x0881D674u},
        {0x08C98FE4u, 0x0881DF14u},
        {0x08C98FF8u, 0x0881D7ACu},
        {0x08C99008u, 0x0881D7F0u},
        {0x08C9901Cu, 0x0881D87Cu},
        {0x08C99030u, 0x0881D908u},
        {0x08C99044u, 0x0881DAD8u},
        {0x08C99058u, 0x0881DCA8u},
        {0x08C9906Cu, 0x0881E0ACu},
        {0x08C9907Cu, 0x0881E35Cu},
        {0x08C99084u, 0x0881E458u},
        {0x08C99090u, 0x0881F9E4u},
        {0x08C99098u, 0x0881F8A8u},
        {0x08C990A8u, 0x0881E5B0u},
        {0x08C990B8u, 0x0881E6C0u},
        {0x08C990C4u, 0x0881E7D0u},
        {0x08C990D0u, 0x0881E8E4u},
        {0x08C990E4u, 0x0881E9C4u},
        {0x08C990F8u, 0x0881EAD0u},
        {0x08C99108u, 0x0881EBE0u},
        {0x08C99118u, 0x0881ECECu},
        {0x08C99128u, 0x0881ED80u},
        {0x08C9913Cu, 0x0881EE14u},
        {0x08C99154u, 0x0881EF0Cu},
        {0x08C99170u, 0x0881BDD8u},
        {0x08C9918Cu, 0x0881EFB8u},
        {0x08C991A8u, 0x0881F048u},
    };
    static constexpr Entry paired_methods[] = {
        {0x08C991C0u, 0x0881F0D8u},
        {0x08C991C8u, 0x0881F1DCu},
        {0x08C991D0u, 0x0881F2D8u},
        {0x08C991E0u, 0x0881F3D4u},
        {0x08C991F0u, 0x0881F4D0u},
    };
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 build = script->f0->f108;
    func_08B85EB8(game, text, 0x08C98F48u, frame.at(1u));
    call_address(game, build, {script, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    const Ptr<Object_08808D54> object = func_08A76A94(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = word(game, script + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, script + 0x38u, object);
    func_08B8850C(game, script, 0x08CF6F14u, 0x0881CD84u);
    result = func_08B8A004(game, script, 0x08CF6F24u, 0x0881BE7Cu);
    for (const Entry &entry : methods) result = func_08B87108(game, script, entry.name, entry.callback);
    for (const Entry &entry : paired_methods) result = func_08B878E8(game, script, entry.name, entry.callback, entry.callback);
    return result;
}

} // namespace gt::game
