// Structured rewrites of functions from 0881C3E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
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
GT_FUNCTION(0x0881C3E8u, mCarCollection_register_members, Word, (Game &game, Ptr<Object_08808D54> script)) {
    struct Entry {
        u32 name;
        u32 callback;
    };
    static constexpr Entry methods[] = {
        {text_08C98F94, 0x0881CDC4u},
        {text_08C98F9C, 0x0881CEF4u},
        {text_08C98FA8, 0x0881D004u},
        {text_08C98FB0, 0x0881D18Cu},
        {text_08C98FB8, 0x0881D2ECu},
        {text_08C98FC0, 0x0881D450u},
        {text_08C98FD0, 0x0881D538u},
        {text_08C98FD8, 0x0881D674u},
        {text_08C98FE4, 0x0881DF14u},
        {text_08C98FF8, 0x0881D7ACu},
        {text_08C99008, 0x0881D7F0u},
        {text_08C9901C, 0x0881D87Cu},
        {text_08C99030, 0x0881D908u},
        {text_08C99044, 0x0881DAD8u},
        {text_08C99058, 0x0881DCA8u},
        {text_08C9906C, 0x0881E0ACu},
        {text_08C9907C, 0x0881E35Cu},
        {text_08C99084, 0x0881E458u},
        {text_08C99090, 0x0881F9E4u},
        {text_08C99098, 0x0881F8A8u},
        {text_08C990A8, 0x0881E5B0u},
        {text_08C990B8, 0x0881E6C0u},
        {text_08C990C4, 0x0881E7D0u},
        {text_08C990D0, 0x0881E8E4u},
        {text_08C990E4, 0x0881E9C4u},
        {text_08C990F8, 0x0881EAD0u},
        {text_08C99108, 0x0881EBE0u},
        {text_08C99118, 0x0881ECECu},
        {text_08C99128, 0x0881ED80u},
        {text_08C9913C, 0x0881EE14u},
        {text_08C99154, 0x0881EF0Cu},
        {text_08C99170, 0x0881BDD8u},
        {text_08C9918C, 0x0881EFB8u},
        {text_08C991A8, 0x0881F048u},
    };
    static constexpr Entry paired_methods[] = {
        {text_08C991C0, 0x0881F0D8u},
        {text_08C991C8, 0x0881F1DCu},
        {text_08C991D0, 0x0881F2D8u},
        {text_08C991E0, 0x0881F3D4u},
        {text_08C991F0, 0x0881F4D0u},
    };
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 build = script->method_table->registration_method;
    String_from_text(game, text, text_08C98F48, frame.at(1u));
    call_address(game, build, {script, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> object = hObject_the_class(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = word(game, script + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, script + 0x38u, object);
    register_method_by_symbol(game, script, &g_method_symbol, 0x0881CD84u);
    u32 result = register_value_member_with_pair(game, script, table_member_registrations, 0x0881BE7Cu);
    for (const Entry &entry : methods) result = register_native_method(game, script, entry.name, entry.callback);
    for (const Entry &entry : paired_methods) result = register_attribute(game, script, entry.name, entry.callback, entry.callback);
    return result;
}

} // namespace gt::game
