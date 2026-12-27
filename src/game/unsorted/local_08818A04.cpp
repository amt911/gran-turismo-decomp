// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The start every script object's registration shares: builds the string `text` in the frame, has the object's virtual +0x108 take it,
// drops it, and keeps a new handle (func_08A76A94) at +0x38 of the object in place of the old one.
static void open_script_object(Game &game, Frame &frame, u32 object, u32 text) {
    const u32 slot = frame.at(4u);
    const u32 take_name = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, slot, text, frame.at(1u));
    call_address(game, take_name, {object, slot});
    const u32 data = word(game, slot);
    if (data - 0xCu != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, data - 0xCu);
    }
    const u32 handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
}

} // namespace

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08818A04u, func_08818A04, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08C98D6Cu);
    func_08B8850C(game, object, 0x08CF6F14u, 0x0881A6C4u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08818064u);
    func_08B878E8(game, object, 0x08C98DD4u, 0x0881A208u, 0x0881A208u);
    func_08B87108(game, object, 0x08C98DDCu, 0x08818560u);
    func_08B87108(game, object, 0x08C98DE8u, 0x088193E8u);
    func_08B87108(game, object, 0x08C98DF4u, 0x088185F4u);
    func_08B87108(game, object, 0x08C98E04u, 0x08819170u);
    func_08B87108(game, object, 0x08C98E14u, 0x0881829Cu);
    func_08B87108(game, object, 0x08C98E28u, 0x08818F28u);
    func_08B87108(game, object, 0x08C98E3Cu, 0x0881800Cu);
    func_08B86FB0(game, object, 0x08C98E44u, 0x08818680u);
    func_08B86FB0(game, object, 0x08C98E50u, 0x08818C38u);
    func_08B86FB0(game, object, 0x08C98E5Cu, 0x088187ACu);
    func_08B86FB0(game, object, 0x08C98E6Cu, 0x0881888Cu);
    return func_08B86FB0(game, object, 0x08C98E7Cu, 0x08818948u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08837BECu, func_08837BEC, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08C9BAB4u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08837A2Cu);
    func_08B87108(game, object, 0x08C9BAC0u, 0x08838990u);
    func_08B87108(game, object, 0x08C9BAC8u, 0x088387DCu);
    func_08B87108(game, object, 0x08C9BAD4u, 0x088381F8u);
    func_08B86FB0(game, object, 0x08C9BAE0u, 0x08837A6Cu);
    func_08B86FB0(game, object, 0x08C9BAF0u, 0x088375E0u);
    func_08B86FB0(game, object, 0x08C9BB00u, 0x08837AECu);
    func_08B86FB0(game, object, 0x08C9BB0Cu, 0x0883768Cu);
    func_08B86FB0(game, object, 0x08C9BB18u, 0x08837B6Cu);
    return func_08B86FB0(game, object, 0x08C9BB28u, 0x08837738u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08839D78u, func_08839D78, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08C9BBF8u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x0883A344u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08839FDCu);
    func_08B87108(game, object, 0x08C9BC3Cu, 0x08839FDCu);
    func_08B8D51C(game, object, 0x08C9BC48u, 0x0883916Cu, 0u);
    func_08B8D51C(game, object, 0x08C9BC50u, 0x08839204u, 0u);
    func_08B8D51C(game, object, 0x08C9BC5Cu, 0x08839298u, 0u);
    func_08B8D51C(game, object, 0x08C9BC6Cu, 0x0883932Cu, 0u);
    func_08B8D51C(game, object, 0x08C9BC74u, 0x08839440u, 0u);
    func_08B8D51C(game, object, 0x08C9BC7Cu, 0x088394D4u, 0u);
    func_08B8D51C(game, object, 0x08C9BC8Cu, 0x08839568u, 0u);
    func_08B8D51C(game, object, 0x08C9BC98u, 0x088395FCu, 0u);
    func_08B87108(game, object, 0x08C9BCA8u, 0x08839690u);
    func_08B87108(game, object, 0x08C9BCB4u, 0x0883976Cu);
    func_08B87108(game, object, 0x08C9BCC8u, 0x088398D4u);
    func_08B87108(game, object, 0x08C9BCDCu, 0x08839968u);
    return func_08B87108(game, object, 0x08C9BCF0u, 0x08839A44u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x088429A0u, func_088429A0, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08C9C584u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08843330u);
    func_08B87108(game, object, 0x08C9C5A8u, 0x08841AD0u);
    func_08B87108(game, object, 0x08C9C5B4u, 0x08841BD4u);
    func_08B8D51C(game, object, 0x08C9C5C4u, 0x08841C70u, 0u);
    func_08B8D51C(game, object, 0x08C9C5D0u, 0x08841D04u, 0u);
    func_08B8D51C(game, object, 0x08C9C5DCu, 0x08841D9Cu, 0u);
    func_08B8D51C(game, object, 0x08C9C5ECu, 0x0884308Cu, 0u);
    func_08B8D51C(game, object, 0x08C9C5FCu, 0x08841E34u, 0u);
    func_08B8D51C(game, object, 0x08C9C604u, 0x08841ECCu, 0u);
    func_08B8D51C(game, object, 0x08C9C618u, 0x08841F80u, 0u);
    func_08B8D51C(game, object, 0x08C9C624u, 0x08842018u, 0u);
    func_08B8D51C(game, object, 0x08C9C634u, 0x088420B0u, 0u);
    func_08B8D51C(game, object, 0x08C9C644u, 0x08842148u, 0u);
    func_08B87108(game, object, 0x08C9C658u, 0x088421FCu);
    func_08B87108(game, object, 0x08C9C66Cu, 0x08842290u);
    func_08B87108(game, object, 0x08C9C680u, 0x08842324u);
    func_08B87108(game, object, 0x08C9C694u, 0x088423B8u);
    func_08B87108(game, object, 0x08C9C6A4u, 0x088424D8u);
    func_08B87108(game, object, 0x08C9C6B8u, 0x08842604u);
    func_08B87108(game, object, 0x08C9C6C8u, 0x08842704u);
    func_08B87108(game, object, 0x08C9C6D4u, 0x08842804u);
    func_08B87108(game, object, 0x08C9C6E4u, 0x08842908u);
    return func_08B87108(game, object, 0x08C9C6F0u, 0x08842CB8u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x0884CDB8u, func_0884CDB8, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x30u);
    open_script_object(game, frame, object, 0x08C9D094u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x0884CB58u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x0884D1C8u);
    func_08B87108(game, object, 0x08C9D0CCu, 0x0884D1E0u);
    func_08B87108(game, object, 0x08C9D0D8u, 0x0884CF78u);
    func_08B87108(game, object, 0x08C9D0E4u, 0x0884CF78u);
    func_08B878E8(game, object, 0x08C9D0F0u, 0x0884CF78u, 0x0884CF78u);
    func_08B878E8(game, object, 0x08C9D0F8u, 0x0884C9D0u, 0x0884C9D0u);
    func_08B878E8(game, object, 0x08C9D100u, 0x0884D1E0u, 0x0884D1E0u);
    return func_08B878E8(game, object, 0x08C9D108u, 0x0884C8E8u, 0x0884C8E8u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x0884E9D4u, func_0884E9D4, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08C9D198u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x0884F47Cu);
    func_08B8A004(game, object, 0x08CF6F24u, 0x0884DB04u);
    func_08B87108(game, object, 0x08C9D1D8u, 0x0884DA48u);
    func_08B87108(game, object, 0x08C9D1E4u, 0x0884D9F0u);
    func_08B87108(game, object, 0x08C9D1F0u, 0x0884D950u);
    func_08B87108(game, object, 0x08C9D1FCu, 0x0884DD14u);
    func_08B878E8(game, object, 0x08C9D210u, 0x0884DDA8u, 0x0884DDA8u);
    func_08B878E8(game, object, 0x08C9D218u, 0x0884DEA0u, 0x0884DEA0u);
    func_08B878E8(game, object, 0x08C9D224u, 0x0884F138u, 0x0884F138u);
    func_08B878E8(game, object, 0x08C9D234u, 0x0884EFACu, 0x0884EFACu);
    func_08B878E8(game, object, 0x08C9D23Cu, 0x0884DF90u, 0x0884DF90u);
    func_08B878E8(game, object, 0x08C9D244u, 0x0884E088u, 0x0884E088u);
    func_08B878E8(game, object, 0x08C9D250u, 0x0884E180u, 0x0884E180u);
    func_08B878E8(game, object, 0x08C9D25Cu, 0x0884E278u, 0x0884E278u);
    func_08B878E8(game, object, 0x08C9D268u, 0x0884E370u, 0x0884E370u);
    func_08B87108(game, object, 0x08C9D27Cu, 0x0884E468u);
    func_08B87108(game, object, 0x08C9D290u, 0x0884D8B0u);
    func_08B878E8(game, object, 0x08C9D2A4u, 0x0884E4FCu, 0x0884E4FCu);
    func_08B878E8(game, object, 0x08C9D2B0u, 0x0884E5F4u, 0x0884E5F4u);
    func_08B878E8(game, object, 0x08C9D2C8u, 0x0884E6ECu, 0x0884E6ECu);
    func_08B878E8(game, object, 0x08C9D2D8u, 0x0884E7E4u, 0x0884E7E4u);
    func_08B87108(game, object, 0x08C9D2E8u, 0x0884ED44u);
    func_08B878E8(game, object, 0x08C9D2FCu, 0x0884E8DCu, 0x0884E8DCu);
    func_08B87108(game, object, 0x08C9D31Cu, 0x0884D81Cu);
    func_08B87108(game, object, 0x08C9D324u, 0x0884D77Cu);
    return func_08B87108(game, object, 0x08C9D330u, 0x0884D6A0u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x089C7710u, func_089C7710, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08CA63A0u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089CA680u);
    func_08B87108(game, object, 0x08CA64A8u, 0x089C7EC0u);
    func_08B87108(game, object, 0x08CA64B8u, 0x089C80DCu);
    func_08B87108(game, object, 0x08CA64CCu, 0x089C80DCu);
    func_08B87108(game, object, 0x08CA64E0u, 0x089C40E4u);
    func_08B87108(game, object, 0x08CA64F4u, 0x089CA474u);
    func_08B87108(game, object, 0x08CA6500u, 0x089CA474u);
    func_08B87108(game, object, 0x08CA6510u, 0x089CA118u);
    func_08B87108(game, object, 0x08CA651Cu, 0x089C5D80u);
    func_08B87108(game, object, 0x08CA652Cu, 0x089C7314u);
    func_08B878E8(game, object, 0x08CA653Cu, 0x089C6CB0u, 0x089C6CB0u);
    func_08B878E8(game, object, 0x08CA6548u, 0x089C6DA4u, 0x089C6DA4u);
    func_08B878E8(game, object, 0x08CA6554u, 0x089C6E98u, 0x089C6E98u);
    func_08B878E8(game, object, 0x08CA6560u, 0x089C6F94u, 0x089C6F94u);
    func_08B87108(game, object, 0x08CA6570u, 0x089C7090u);
    func_08B87108(game, object, 0x08CA6584u, 0x089C5CB8u);
    func_08B87108(game, object, 0x08CA6594u, 0x089C8EE0u);
    func_08B87108(game, object, 0x08CA659Cu, 0x089C7418u);
    func_08B87108(game, object, 0x08CA65ACu, 0x089C7508u);
    func_08B87108(game, object, 0x08CA65BCu, 0x089C7610u);
    func_08B87108(game, object, 0x08CA65CCu, 0x089C9238u);
    return func_08B87108(game, object, 0x08CA65D8u, 0x089C40ECu);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A24038u, func_08A24038, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08CAACE0u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A25258u);
    func_08B86FB0(game, object, 0x08CAAD4Cu, 0x08A243FCu);
    func_08B86FB0(game, object, 0x08CAAD58u, 0x08A242F8u);
    func_08B87108(game, object, 0x08CAAD68u, 0x08A23E10u);
    func_08B87108(game, object, 0x08CAAD74u, 0x08A2505Cu);
    func_08B87108(game, object, 0x08CAAD7Cu, 0x08A23DC4u);
    func_08B87108(game, object, 0x08CAAD84u, 0x08A23D78u);
    func_08B87108(game, object, 0x08CAAD8Cu, 0x08A24B0Cu);
    func_08B87108(game, object, 0x08CAADA0u, 0x08A24A54u);
    func_08B878E8(game, object, 0x08CAADB4u, 0x08C19B74u, 0x08C197F8u);
    func_08B878E8(game, object, 0x08CAADC8u, 0x08C19B40u, 0x08C197C4u);
    func_08B878E8(game, object, 0x08CAADDCu, 0x08C19A24u, 0x08C196C0u);
    func_08B878E8(game, object, 0x08CAADE8u, 0x08C199F0u, 0x08C1968Cu);
    func_08B878E8(game, object, 0x08CAADF8u, 0x08C199BCu, 0x08C19658u);
    func_08B878E8(game, object, 0x08CAAE08u, 0x08C19988u, 0x08C19624u);
    func_08B878E8(game, object, 0x08CAAE14u, 0x08C19954u, 0x08C195F0u);
    func_08B878E8(game, object, 0x08CAAE20u, 0x08C19920u, 0x08C195BCu);
    return func_08B878E8(game, object, 0x08CAAE30u, 0x08C198ECu, 0x08C19588u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A33D28u, func_08A33D28, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08CACCECu);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08C1B03Cu);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A33140u);
    func_08B878E8(game, object, 0x08CACD5Cu, 0x08C1B288u, 0x08C1B008u);
    func_08B878E8(game, object, 0x08CACD6Cu, 0x08C1B254u, 0x08C1AFD4u);
    func_08B878E8(game, object, 0x08CACD74u, 0x08C1B220u, 0x08C1AFA0u);
    func_08B878E8(game, object, 0x08CACD7Cu, 0x08C1B1ECu, 0x08C1AF6Cu);
    func_08B878E8(game, object, 0x08CACD80u, 0x08C1B1B8u, 0x08C1AF38u);
    func_08B878E8(game, object, 0x08CACD88u, 0x08C1B184u, 0x08C1AF04u);
    func_08B878E8(game, object, 0x08CACD90u, 0x08C1B150u, 0x08C1AED0u);
    func_08B87108(game, object, 0x08CACD98u, 0x08A33FACu);
    func_08B87108(game, object, 0x08CACDA0u, 0x08A3397Cu);
    func_08B87108(game, object, 0x08CACDA8u, 0x08A33AA8u);
    func_08B87108(game, object, 0x08CACDB0u, 0x08A33BD4u);
    func_08B87108(game, object, 0x08CACDBCu, 0x08A33644u);
    func_08B86FB0(game, object, 0x08CACDC8u, 0x08A33C70u);
    return func_08B8D51C(game, object, 0x08CACDD8u, 0x08C1B11Cu, 0u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A35C30u, func_08A35C30, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08CACF04u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A36CECu);
    func_08B87108(game, object, 0x08CACF68u, 0x08A3676Cu);
    func_08B87108(game, object, 0x08CACF70u, 0x08A355FCu);
    func_08B87108(game, object, 0x08CACF78u, 0x08A36608u);
    func_08B87108(game, object, 0x08CACF80u, 0x08A3650Cu);
    func_08B87108(game, object, 0x08CACF8Cu, 0x08A36438u);
    func_08B87108(game, object, 0x08CACF98u, 0x08A36364u);
    func_08B87108(game, object, 0x08CACFA4u, 0x08A35648u);
    func_08B87108(game, object, 0x08CACFB0u, 0x08A35B8Cu);
    func_08B87108(game, object, 0x08CACFC0u, 0x08A36240u);
    func_08B87108(game, object, 0x08CACFCCu, 0x08A36104u);
    func_08B87108(game, object, 0x08CACFD8u, 0x08A368A4u);
    func_08B87108(game, object, 0x08CACFE8u, 0x08A35694u);
    func_08B87108(game, object, 0x08CACFF4u, 0x08A356E0u);
    func_08B87108(game, object, 0x08CAD000u, 0x08A358F0u);
    func_08B87108(game, object, 0x08CAD010u, 0x08A35EECu);
    func_08B8D51C(game, object, 0x08CAD024u, 0x08A35978u, 0u);
    func_08B8D51C(game, object, 0x08CAD02Cu, 0x08A359DCu, 0u);
    func_08B878E8(game, object, 0x08CAD034u, 0x08A35A40u, 0x08A35774u);
    return func_08B878E8(game, object, 0x08CAD03Cu, 0x08A35AA4u, 0x08A35AA4u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A3D1D0u, func_08A3D1D0, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08CAD754u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A3D0A4u);
    func_08B87108(game, object, 0x08CAD760u, 0x08A3D018u);
    func_08B87108(game, object, 0x08CAD768u, 0x08A3CFCCu);
    func_08B87108(game, object, 0x08CAD770u, 0x08A3CF80u);
    func_08B87108(game, object, 0x08CAD778u, 0x08A3CF34u);
    func_08B87108(game, object, 0x08CAD780u, 0x08A3CEE8u);
    func_08B87108(game, object, 0x08CAD788u, 0x08A3CE9Cu);
    func_08B87108(game, object, 0x08CAD790u, 0x08A3CE50u);
    func_08B87108(game, object, 0x08CAD798u, 0x08A3CE04u);
    return func_08B87108(game, object, 0x08CAD7A0u, 0x08A3CDB8u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A42028u, func_08A42028, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, 0x08CADBFCu);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A43248u);
    func_08B87108(game, object, 0x08CADC74u, 0x08A41BA8u);
    func_08B87108(game, object, 0x08CADC84u, 0x08A41CB0u);
    func_08B87108(game, object, 0x08CADC94u, 0x08A41B28u);
    func_08B87108(game, object, 0x08CADCA4u, 0x08A41E4Cu);
    func_08B87108(game, object, 0x08CADCB4u, 0x08A43724u);
    func_08B87108(game, object, 0x08CADCBCu, 0x08A43398u);
    func_08B87108(game, object, 0x08CADCCCu, 0x08A42E10u);
    func_08B87108(game, object, 0x08CADCD4u, 0x08A42E10u);
    func_08B8D51C(game, object, 0x08CADCE0u, 0x08A417A4u, 0u);
    func_08B8D51C(game, object, 0x08CADCE8u, 0x08A4163Cu, 0u);
    return func_08B878E8(game, object, 0x08CADCF0u, 0x08A41F4Cu, 0x08A41824u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A45188u, func_08A45188, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x30u);
    open_script_object(game, frame, object, 0x08CADE28u);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A4509Cu);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A449F8u);
    func_08B8D51C(game, object, 0x08CADE5Cu, 0x08A44ADCu, 0u);
    func_08B87108(game, object, 0x08CADE64u, 0x08A44B64u);
    func_08B87108(game, object, 0x08CADE6Cu, 0x08A45330u);
    put(game, frame.at(0x10u), word(game, 0x08C8E86Cu));
    put(game, frame.at(0x14u), word(game, 0x08C8E870u));
    func_08C1C854(game, object, 0x08CF6FC0u, frame.at(0x10u));
    put(game, frame.at(0x8u), word(game, 0x08C8E864u));
    put(game, frame.at(0xCu), word(game, 0x08C8E868u));
    return func_08C1C854(game, object, 0x08CF6F9Cu, frame.at(0x8u));
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A58118u, func_08A58118, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x30u);
    open_script_object(game, frame, object, 0x08CAF7ECu);
    func_08B87108(game, object, 0x08CAF810u, 0x08A57BD4u);
    func_08B87108(game, object, 0x08CAF81Cu, 0x08A57930u);
    func_08B87108(game, object, 0x08CAF828u, 0x08A57CB0u);
    func_08B87108(game, object, 0x08CAF834u, 0x08A57894u);
    func_08B878E8(game, object, 0x08CAF840u, 0x08A57D74u, 0x08A57D74u);
    func_08B878E8(game, object, 0x08CAF848u, 0x08A57D74u, 0x08A57D74u);
    func_08B8D51C(game, object, 0x08CAF850u, 0x08A57E50u, 0u);
    put(game, frame.at(0x8u), word(game, 0x08C8EA10u));
    put(game, frame.at(0xCu), word(game, 0x08C8EA14u));
    return func_08C1E370(game, object, 0x08CAF858u, frame.at(0x8u));
}

} // namespace gt::game
