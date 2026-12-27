// Structured rewrites of functions from 0882C2A8 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x0882C2A8u, func_0882C2A8, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 result = 0u;
    struct Registration {
        u32 name;
        u32 handler;
        u32 second_handler;  // second_handler 0: the name has one handler only
    };
    static constexpr Registration registrations[] = {
        {0x08C9A37Cu, 0x0882A638u, 0u},
        {0x08C9A388u, 0x0882A5E0u, 0u},
        {0x08C9A394u, 0x0882D9F8u, 0u},
        {0x08C9A3A0u, 0x0882DB2Cu, 0u},
        {0x08C9A3ACu, 0x0882DC08u, 0u},
        {0x08C9A3C4u, 0x0882A6D0u, 0u},
        {0x08C9A3DCu, 0x0882DCE4u, 0u},
        {0x08C9A3ECu, 0x0882DDC0u, 0u},
        {0x08C9A400u, 0x0882DE9Cu, 0u},
        {0x08C9A40Cu, 0x0882A7ACu, 0u},
        {0x08C9A418u, 0x0882A588u, 0u},
        {0x08C9A430u, 0x0882DF7Cu, 0u},
        {0x08C9A448u, 0x0882E058u, 0u},
        {0x08C9A458u, 0x0882E134u, 0u},
        {0x08C9A464u, 0x0882E25Cu, 0u},
        {0x08C9A470u, 0x0882E390u, 0u},
        {0x08C9A480u, 0x0882E46Cu, 0u},
        {0x08C9A490u, 0x0882A84Cu, 0u},
        {0x08C9A4B0u, 0x0882A530u, 0u},
        {0x08C9A4C4u, 0x0882A4D8u, 0u},
        {0x08C9A4D8u, 0x0882A480u, 0u},
        {0x08C9A4ECu, 0x0882A428u, 0u},
        {0x08C9A500u, 0x0882A3D0u, 0u},
        {0x08C9A518u, 0x0882A378u, 0u},
        {0x08C9A52Cu, 0x0882A320u, 0u},
        {0x08C9A540u, 0x0882A954u, 0u},
        {0x08C9A54Cu, 0x0882AA38u, 0u},
        {0x08C9A560u, 0x0882A2D8u, 0u},
        {0x08C9A570u, 0x0882A278u, 0u},
        {0x08C9A584u, 0x08829358u, 0u},
        {0x08C9A59Cu, 0x08829360u, 0u},
        {0x08C9A5B0u, 0x08829368u, 0u},
        {0x08C9A5C8u, 0x0882AB54u, 0u},
        {0x08C9A5DCu, 0x0882E548u, 0u},
        {0x08C9A5F8u, 0x0882E624u, 0u},
        {0x08C9A60Cu, 0x0882E7D4u, 0u},
        {0x08C9A624u, 0x0882AC68u, 0u},
        {0x08C9A630u, 0x0882E8B0u, 0u},
        {0x08C9A648u, 0x0882E98Cu, 0u},
        {0x08C9A658u, 0x0882AD6Cu, 0u},
        {0x08C9A670u, 0x0882AE18u, 0u},
        {0x08C9A684u, 0x0882AEB8u, 0u},
        {0x08C9A698u, 0x0882EA2Cu, 0u},
        {0x08C9A6ACu, 0x0882AF64u, 0u},
        {0x08C9A6C0u, 0x0882EA74u, 0u},
        {0x08C9A6D0u, 0x0882AFB4u, 0u},
        {0x08C9A6E0u, 0x0882B090u, 0u},
        {0x08C9A6F4u, 0x0882B13Cu, 0u},
        {0x08C9A70Cu, 0x0882EB50u, 0x0882EB50u},
        {0x08C9A718u, 0x0882EC60u, 0x0882EC60u},
        {0x08C9A730u, 0x0882ED78u, 0x0882ED78u},
        {0x08C9A73Cu, 0x0882B240u, 0u},
        {0x08C9A75Cu, 0x0882D66Cu, 0u},
        {0x08C9A770u, 0x0882D580u, 0u},
        {0x08C9A788u, 0x0882EE14u, 0u},
        {0x08C9A7A4u, 0x0882EF30u, 0u},
        {0x08C9A7C0u, 0x0882F04Cu, 0u},
        {0x08C9A7D4u, 0x0882A220u, 0u},
        {0x08C9A7ECu, 0x0882F1B8u, 0u},
        {0x08C9A800u, 0x0882F294u, 0u},
        {0x08C9A814u, 0x0882F370u, 0u},
        {0x08C9A82Cu, 0x0882B31Cu, 0u},
        {0x08C9A848u, 0x0882A1C8u, 0u},
        {0x08C9A860u, 0x0882A170u, 0u},
        {0x08C9A870u, 0x0882F404u, 0u},
        {0x08C9A884u, 0x0882A118u, 0u},
        {0x08C9A890u, 0x0882F498u, 0u},
        {0x08C9A8A0u, 0x0882A0C0u, 0u},
        {0x08C9A8ACu, 0x0882A068u, 0u},
        {0x08C9A8B8u, 0x0882F52Cu, 0u},
        {0x08C9A8C4u, 0x0882F5C0u, 0u},
        {0x08C9A8DCu, 0x0882B3C0u, 0u},
        {0x08C9A8FCu, 0x0882B460u, 0u},
        {0x08C9A924u, 0x0882B50Cu, 0u},
        {0x08C9A93Cu, 0x0882A010u, 0u},
        {0x08C9A950u, 0x0882F674u, 0u},
        {0x08C9A964u, 0x0882F708u, 0u},
        {0x08C9A97Cu, 0x0882F7A0u, 0u},
        {0x08C9A98Cu, 0x0882F97Cu, 0u},
        {0x08C9A9A0u, 0x0882FA68u, 0u},
        {0x08C9A9B4u, 0x0882FB48u, 0u},
        {0x08C9A9C8u, 0x08829FB8u, 0u},
        {0x08C9A9D8u, 0x08829F60u, 0u},
        {0x08C9A9E8u, 0x08829F08u, 0u},
        {0x08C9A9FCu, 0x0882FBDCu, 0u},
        {0x08C9AA10u, 0x0882B5ACu, 0u},
        {0x08C9AA28u, 0x08829EB0u, 0u},
        {0x08C9AA3Cu, 0x08829E58u, 0u},
        {0x08C9AA48u, 0x0882FCF4u, 0u},
        {0x08C9AA54u, 0x0882FD88u, 0u},
        {0x08C9AA60u, 0x0882FE1Cu, 0u},
        {0x08C9AA7Cu, 0x0882FEB0u, 0u},
        {0x08C9AA90u, 0x0882FF98u, 0u},
        {0x08C9AAA0u, 0x08830100u, 0u},
        {0x08C9AAB0u, 0x0882B698u, 0u},
        {0x08C9AAC4u, 0x08830268u, 0u},
        {0x08C9AADCu, 0x08830350u, 0u},
        {0x08C9AAF0u, 0x0883046Cu, 0u},
        {0x08C9AB00u, 0x08829DF8u, 0u},
        {0x08C9AB10u, 0x08830554u, 0u},
        {0x08C9AB28u, 0x0883074Cu, 0u},
        {0x08C9AB40u, 0x0882B744u, 0u},
        {0x08C9AB70u, 0x0882B834u, 0u},
        {0x08C9AB94u, 0x0882B924u, 0u},
        {0x08C9ABB8u, 0x08830874u, 0u},
        {0x08C9ABD4u, 0x0882B9C4u, 0u},
        {0x08C9AC08u, 0x08830998u, 0u},
        {0x08C9AC20u, 0x0882BAD4u, 0u},
        {0x08C9AC38u, 0x08830A78u, 0u},
        {0x08C9AC4Cu, 0x08830BA4u, 0u},
        {0x08C9AC6Cu, 0x08829320u, 0u},
        {0x08C9AC88u, 0x08830BFCu, 0u},
        {0x08C9AC9Cu, 0x08830D6Cu, 0u},
        {0x08C9ACACu, 0x08830EF0u, 0u},
        {0x08C9ACC0u, 0x08830FCCu, 0u},
        {0x08C9ACD0u, 0x0882BBBCu, 0u},
        {0x08C9ACE4u, 0x08829D98u, 0u},
        {0x08C9ACF8u, 0x088312C0u, 0u},
        {0x08C9AD0Cu, 0x088313DCu, 0u},
        {0x08C9AD20u, 0x088314BCu, 0u},
        {0x08C9AD38u, 0x088315ACu, 0u},
        {0x08C9AD4Cu, 0x08829CC4u, 0u},
        {0x08C9AD60u, 0x08829C4Cu, 0u},
        {0x08C9AD74u, 0x08832BB4u, 0u},
        {0x08C9AD88u, 0x08829B94u, 0u},
        {0x08C9AD9Cu, 0x08829B34u, 0u},
        {0x08C9ADB0u, 0x08832C48u, 0u},
        {0x08C9ADC8u, 0x08832E2Cu, 0u},
        {0x08C9ADDCu, 0x08832FC4u, 0u},
        {0x08C9ADECu, 0x088330DCu, 0u},
        {0x08C9AE00u, 0x088331F4u, 0x088331F4u},
        {0x08C9AE1Cu, 0x0883332Cu, 0u},
        {0x08C9AE34u, 0x088333C0u, 0u},
        {0x08C9AE4Cu, 0x08829A78u, 0u},
        {0x08C9AE64u, 0x08833454u, 0u},
        {0x08C9AE88u, 0x088334D8u, 0u},
        {0x08C9AE98u, 0x08833574u, 0u},
        {0x08C9AEACu, 0x0883365Cu, 0u},
        {0x08C9AEBCu, 0x08833754u, 0u},
        {0x08C9AED0u, 0x088299A4u, 0u},
        {0x08C9AEE8u, 0x08833850u, 0u},
        {0x08C9AEFCu, 0x08833954u, 0u},
        {0x08C9AF14u, 0x088339F8u, 0u},
        {0x08C9AF30u, 0x0882994Cu, 0u},
        {0x08C9AF48u, 0x08833AFCu, 0u},
        {0x08C9AF68u, 0x08833B90u, 0u},
        {0x08C9AF84u, 0x088298E8u, 0u},
        {0x08C9AF9Cu, 0x08829868u, 0u},
        {0x08C9AFACu, 0x088297E8u, 0u},
        {0x08C9AFBCu, 0x08833C24u, 0u},
        {0x08C9AFCCu, 0x08833CACu, 0u},
        {0x08C9AFD8u, 0x08833D44u, 0u},
        {0x08C9AFE4u, 0x08833E1Cu, 0x08833E1Cu},
        {0x08C9AFECu, 0x08833EB8u, 0x08833EB8u},
        {0x08C9B000u, 0x0882BC68u, 0u},
        {0x08C9B020u, 0x0882BD10u, 0u},
        {0x08C9B040u, 0x0882BDB8u, 0u},
        {0x08C9B064u, 0x08833FCCu, 0u},
        {0x08C9B078u, 0x0882BE60u, 0u},
        {0x08C9B08Cu, 0x08833FCCu, 0x0882BE60u},
        {0x08C9B09Cu, 0x08834068u, 0u},
        {0x08C9B0B0u, 0x0882BF00u, 0u},
        {0x08C9B0C4u, 0x08834068u, 0x0882BF00u},
        {0x08C9B0D0u, 0x08834104u, 0u},
        {0x08C9B0E8u, 0x0882BFA0u, 0u},
        {0x08C9B100u, 0x08834104u, 0x0882BFA0u},
        {0x08C9B110u, 0x088341ECu, 0x088341ECu},
        {0x08C9B128u, 0x088342F4u, 0x088342F4u},
        {0x08C9B138u, 0x088343FCu, 0x088343FCu},
        {0x08C9B144u, 0x088344F4u, 0u},
        {0x08C9B15Cu, 0x0882C07Cu, 0u},
        {0x08C9B170u, 0x088345D4u, 0u},
        {0x08C9B180u, 0x0882D3E4u, 0u},
    };
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);

    const u32 fill = self->f0->f108;
    func_08B85EB8(game, text, 0x08C9A2F8u, frame.at(1u));
    call_pointer(game, fill, {self, text});

    const u32 chars = word(game, text);
    const u32 header = chars - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
    }

    const Ptr<Object_08808D54> created = func_08A2A110(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);

    result = func_08B8850C(game, self, 0x08CF6F14u, 0x0882D9B8u);
    for (const Registration &entry : registrations) {
        if (entry.second_handler != 0u)
            result = func_08B878E8(game, self, entry.name, entry.handler, entry.second_handler);
        else
            result = func_08B87108(game, self, entry.name, entry.handler);
    }
    return result;
}

} // namespace gt::game
