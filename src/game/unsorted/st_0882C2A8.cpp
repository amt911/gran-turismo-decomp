// Structured rewrites of functions from 0882C2A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Set-up of the object in argument 0: it asks its virtual at table +0x108 to fill a temporary string, replaces the weak
// reference at +0x38 with a new object and registers its handlers by name (some names with a pair of handlers).
GT_FUNCTION(0x0882C2A8u, mOrganizer_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    struct Registration {
        u32 name;
        u32 handler;
        u32 second_handler;  // second_handler 0: the name has one handler only
    };
    static constexpr Registration registrations[] = {
        {text_08C9A37C, 0x0882A638u, 0u},
        {text_08C9A388, 0x0882A5E0u, 0u},
        {text_08C9A394, 0x0882D9F8u, 0u},
        {text_08C9A3A0, 0x0882DB2Cu, 0u},
        {text_08C9A3AC, 0x0882DC08u, 0u},
        {text_08C9A3C4, 0x0882A6D0u, 0u},
        {text_08C9A3DC, 0x0882DCE4u, 0u},
        {text_08C9A3EC, 0x0882DDC0u, 0u},
        {text_08C9A400, 0x0882DE9Cu, 0u},
        {text_08C9A40C, 0x0882A7ACu, 0u},
        {text_08C9A418, 0x0882A588u, 0u},
        {text_08C9A430, 0x0882DF7Cu, 0u},
        {text_08C9A448, 0x0882E058u, 0u},
        {text_08C9A458, 0x0882E134u, 0u},
        {text_08C9A464, 0x0882E25Cu, 0u},
        {text_08C9A470, 0x0882E390u, 0u},
        {text_08C9A480, 0x0882E46Cu, 0u},
        {text_08C9A490, 0x0882A84Cu, 0u},
        {text_08C9A4B0, 0x0882A530u, 0u},
        {text_08C9A4C4, 0x0882A4D8u, 0u},
        {text_08C9A4D8, 0x0882A480u, 0u},
        {text_08C9A4EC, 0x0882A428u, 0u},
        {text_08C9A500, 0x0882A3D0u, 0u},
        {text_08C9A518, 0x0882A378u, 0u},
        {text_08C9A52C, 0x0882A320u, 0u},
        {text_08C9A540, 0x0882A954u, 0u},
        {text_08C9A54C, 0x0882AA38u, 0u},
        {text_08C9A560, 0x0882A2D8u, 0u},
        {text_08C9A570, 0x0882A278u, 0u},
        {text_08C9A584, 0x08829358u, 0u},
        {text_08C9A59C, 0x08829360u, 0u},
        {text_08C9A5B0, 0x08829368u, 0u},
        {text_08C9A5C8, 0x0882AB54u, 0u},
        {text_08C9A5DC, 0x0882E548u, 0u},
        {text_08C9A5F8, 0x0882E624u, 0u},
        {text_08C9A60C, 0x0882E7D4u, 0u},
        {text_08C9A624, 0x0882AC68u, 0u},
        {text_08C9A630, 0x0882E8B0u, 0u},
        {text_08C9A648, 0x0882E98Cu, 0u},
        {text_08C9A658, 0x0882AD6Cu, 0u},
        {text_08C9A670, 0x0882AE18u, 0u},
        {text_08C9A684, 0x0882AEB8u, 0u},
        {text_08C9A698, 0x0882EA2Cu, 0u},
        {text_08C9A6AC, 0x0882AF64u, 0u},
        {text_08C9A6C0, 0x0882EA74u, 0u},
        {text_08C9A6D0, 0x0882AFB4u, 0u},
        {text_08C9A6E0, 0x0882B090u, 0u},
        {text_08C9A6F4, 0x0882B13Cu, 0u},
        {text_08C9A70C, 0x0882EB50u, 0x0882EB50u},
        {text_08C9A718, 0x0882EC60u, 0x0882EC60u},
        {text_08C9A730, 0x0882ED78u, 0x0882ED78u},
        {text_08C9A73C, 0x0882B240u, 0u},
        {text_08C9A75C, 0x0882D66Cu, 0u},
        {text_08C9A770, 0x0882D580u, 0u},
        {text_08C9A788, 0x0882EE14u, 0u},
        {text_08C9A7A4, 0x0882EF30u, 0u},
        {text_08C9A7C0, 0x0882F04Cu, 0u},
        {text_08C9A7D4, 0x0882A220u, 0u},
        {text_08C9A7EC, 0x0882F1B8u, 0u},
        {text_08C9A800, 0x0882F294u, 0u},
        {text_08C9A814, 0x0882F370u, 0u},
        {text_08C9A82C, 0x0882B31Cu, 0u},
        {text_08C9A848, 0x0882A1C8u, 0u},
        {text_08C9A860, 0x0882A170u, 0u},
        {text_08C9A870, 0x0882F404u, 0u},
        {text_08C9A884, 0x0882A118u, 0u},
        {text_08C9A890, 0x0882F498u, 0u},
        {text_08C9A8A0, 0x0882A0C0u, 0u},
        {text_08C9A8AC, 0x0882A068u, 0u},
        {text_08C9A8B8, 0x0882F52Cu, 0u},
        {text_08C9A8C4, 0x0882F5C0u, 0u},
        {text_08C9A8DC, 0x0882B3C0u, 0u},
        {text_08C9A8FC, 0x0882B460u, 0u},
        {text_08C9A924, 0x0882B50Cu, 0u},
        {text_08C9A93C, 0x0882A010u, 0u},
        {text_08C9A950, 0x0882F674u, 0u},
        {text_08C9A964, 0x0882F708u, 0u},
        {text_08C9A97C, 0x0882F7A0u, 0u},
        {text_08C9A98C, 0x0882F97Cu, 0u},
        {text_08C9A9A0, 0x0882FA68u, 0u},
        {text_08C9A9B4, 0x0882FB48u, 0u},
        {text_08C9A9C8, 0x08829FB8u, 0u},
        {text_08C9A9D8, 0x08829F60u, 0u},
        {text_08C9A9E8, 0x08829F08u, 0u},
        {text_08C9A9FC, 0x0882FBDCu, 0u},
        {text_08C9AA10, 0x0882B5ACu, 0u},
        {text_08C9AA28, 0x08829EB0u, 0u},
        {text_08C9AA3C, 0x08829E58u, 0u},
        {text_08C9AA48, 0x0882FCF4u, 0u},
        {text_08C9AA54, 0x0882FD88u, 0u},
        {text_08C9AA60, 0x0882FE1Cu, 0u},
        {text_08C9AA7C, 0x0882FEB0u, 0u},
        {text_08C9AA90, 0x0882FF98u, 0u},
        {text_08C9AAA0, 0x08830100u, 0u},
        {text_08C9AAB0, 0x0882B698u, 0u},
        {text_08C9AAC4, 0x08830268u, 0u},
        {text_08C9AADC, 0x08830350u, 0u},
        {text_08C9AAF0, 0x0883046Cu, 0u},
        {text_08C9AB00, 0x08829DF8u, 0u},
        {text_08C9AB10, 0x08830554u, 0u},
        {text_08C9AB28, 0x0883074Cu, 0u},
        {text_08C9AB40, 0x0882B744u, 0u},
        {text_08C9AB70, 0x0882B834u, 0u},
        {text_08C9AB94, 0x0882B924u, 0u},
        {text_08C9ABB8, 0x08830874u, 0u},
        {text_08C9ABD4, 0x0882B9C4u, 0u},
        {text_08C9AC08, 0x08830998u, 0u},
        {text_08C9AC20, 0x0882BAD4u, 0u},
        {text_08C9AC38, 0x08830A78u, 0u},
        {text_08C9AC4C, 0x08830BA4u, 0u},
        {text_08C9AC6C, 0x08829320u, 0u},
        {text_08C9AC88, 0x08830BFCu, 0u},
        {text_08C9AC9C, 0x08830D6Cu, 0u},
        {text_08C9ACAC, 0x08830EF0u, 0u},
        {text_08C9ACC0, 0x08830FCCu, 0u},
        {text_08C9ACD0, 0x0882BBBCu, 0u},
        {text_08C9ACE4, 0x08829D98u, 0u},
        {text_08C9ACF8, 0x088312C0u, 0u},
        {text_08C9AD0C, 0x088313DCu, 0u},
        {text_08C9AD20, 0x088314BCu, 0u},
        {text_08C9AD38, 0x088315ACu, 0u},
        {text_08C9AD4C, 0x08829CC4u, 0u},
        {text_08C9AD60, 0x08829C4Cu, 0u},
        {text_08C9AD74, 0x08832BB4u, 0u},
        {text_08C9AD88, 0x08829B94u, 0u},
        {text_08C9AD9C, 0x08829B34u, 0u},
        {text_08C9ADB0, 0x08832C48u, 0u},
        {text_08C9ADC8, 0x08832E2Cu, 0u},
        {text_08C9ADDC, 0x08832FC4u, 0u},
        {text_08C9ADEC, 0x088330DCu, 0u},
        {text_08C9AE00, 0x088331F4u, 0x088331F4u},
        {text_08C9AE1C, 0x0883332Cu, 0u},
        {text_08C9AE34, 0x088333C0u, 0u},
        {text_08C9AE4C, 0x08829A78u, 0u},
        {text_08C9AE64, 0x08833454u, 0u},
        {text_08C9AE88, 0x088334D8u, 0u},
        {text_08C9AE98, 0x08833574u, 0u},
        {text_08C9AEAC, 0x0883365Cu, 0u},
        {text_08C9AEBC, 0x08833754u, 0u},
        {text_08C9AED0, 0x088299A4u, 0u},
        {text_08C9AEE8, 0x08833850u, 0u},
        {text_08C9AEFC, 0x08833954u, 0u},
        {text_08C9AF14, 0x088339F8u, 0u},
        {text_08C9AF30, 0x0882994Cu, 0u},
        {text_08C9AF48, 0x08833AFCu, 0u},
        {text_08C9AF68, 0x08833B90u, 0u},
        {text_08C9AF84, 0x088298E8u, 0u},
        {text_08C9AF9C, 0x08829868u, 0u},
        {text_08C9AFAC, 0x088297E8u, 0u},
        {text_08C9AFBC, 0x08833C24u, 0u},
        {text_08C9AFCC, 0x08833CACu, 0u},
        {text_08C9AFD8, 0x08833D44u, 0u},
        {text_08C9AFE4, 0x08833E1Cu, 0x08833E1Cu},
        {text_08C9AFEC, 0x08833EB8u, 0x08833EB8u},
        {text_08C9B000, 0x0882BC68u, 0u},
        {text_08C9B020, 0x0882BD10u, 0u},
        {text_08C9B040, 0x0882BDB8u, 0u},
        {text_08C9B064, 0x08833FCCu, 0u},
        {text_08C9B078, 0x0882BE60u, 0u},
        {text_08C9B08C, 0x08833FCCu, 0x0882BE60u},
        {text_08C9B09C, 0x08834068u, 0u},
        {text_08C9B0B0, 0x0882BF00u, 0u},
        {text_08C9B0C4, 0x08834068u, 0x0882BF00u},
        {text_08C9B0D0, 0x08834104u, 0u},
        {text_08C9B0E8, 0x0882BFA0u, 0u},
        {text_08C9B100, 0x08834104u, 0x0882BFA0u},
        {text_08C9B110, 0x088341ECu, 0x088341ECu},
        {text_08C9B128, 0x088342F4u, 0x088342F4u},
        {text_08C9B138, 0x088343FCu, 0x088343FCu},
        {text_08C9B144, 0x088344F4u, 0u},
        {text_08C9B15C, 0x0882C07Cu, 0u},
        {text_08C9B170, 0x088345D4u, 0u},
        {text_08C9B180, 0x0882D3E4u, 0u},
    };
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);

    const u32 fill = self->method_table->registration_method;
    String_from_text(game, text, text_08C9A2F8, frame.at(1u));
    call_pointer(game, fill, {self, text});

    const u32 chars = word(game, text);
    const u32 header = chars - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }

    const Ptr<Object_08808D54> created = mGameObjectManager_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);

    u32 result = register_method_by_symbol(game, self, &g_method_symbol, 0x0882D9B8u);
    for (const Registration &entry : registrations) {
        if (entry.second_handler != 0u)
            result = register_attribute(game, self, entry.name, entry.handler, entry.second_handler);
        else
            result = register_native_method(game, self, entry.name, entry.handler);
    }
    return result;
}

} // namespace gt::game
