// Structured rewrites of functions from 0881C3E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881C3E8_zr901 {

using namespace gt::game::structured;

// Sets up a script object (argument 0): runs its virtual +0x108 on the string at 0x08C98F48, keeps a weak reference in
// +0x38 to what 0x08A76A94 returns, then registers its names and callbacks.
void func_0881C3E8(Runtime &rt, AllegrexContext &ctx) {
    struct Entry {
        u32 name, callback;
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
    const u32 script = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 build = word(rt, word(rt, script) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08C98F48u, frame.at(1u), argument(ctx, 3)});
    call(rt, ctx, build, {script, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 object = call(rt, ctx, 0x08A76A94u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 previous = word(rt, script + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, script + 0x38u, object);
    call(rt, ctx, 0x08B8850Cu, {script, 0x08CF6F14u, 0x0881CD84u});
    call(rt, ctx, 0x08B8A004u, {script, 0x08CF6F24u, 0x0881BE7Cu});
    for (const Entry &entry : methods) call(rt, ctx, 0x08B87108u, {script, entry.name, entry.callback});
    for (const Entry &entry : paired_methods) call(rt, ctx, 0x08B878E8u, {script, entry.name, entry.callback, entry.callback});
}

} // namespace st_0881C3E8_zr901
} // namespace gt::game

GT_DECOMP(0x0881C3E8u, gt::game::st_0881C3E8_zr901::func_0881C3E8, gt::ReturnKind::Word);
