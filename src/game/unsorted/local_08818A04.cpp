// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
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
// drops it, and keeps a new handle (hObject_the_class) at +0x38 of the object in place of the old one.
static void open_script_object(Game &game, Frame &frame, u32 object, u32 text) {
    const u32 slot = frame.at(4u);
    const u32 take_name = word(game, word(game, object) + 0x108u);
    String_from_text(game, slot, text, frame.at(1u));
    call_address(game, take_name, {object, slot});
    const u32 data = word(game, slot);
    if (data - 0xCu != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, data - 0xCu);
    }
    const u32 handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
}

} // namespace

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08818A04u, mCalendar_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08C98D6C);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0881A6C4u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08818064u);
    register_attribute(game, object, text_08C98DD4, 0x0881A208u, 0x0881A208u);
    register_native_method(game, object, text_08C98DDC, 0x08818560u);
    register_native_method(game, object, text_08C98DE8, 0x088193E8u);
    register_native_method(game, object, text_08C98DF4, 0x088185F4u);
    register_native_method(game, object, text_08C98E04, 0x08819170u);
    register_native_method(game, object, text_08C98E14, 0x0881829Cu);
    register_native_method(game, object, text_08C98E28, 0x08818F28u);
    register_native_method(game, object, text_08C98E3C, 0x0881800Cu);
    register_named_method(game, object, text_08C98E44, 0x08818680u);
    register_named_method(game, object, text_08C98E50, 0x08818C38u);
    register_named_method(game, object, text_08C98E5C, 0x088187ACu);
    register_named_method(game, object, text_08C98E6C, 0x0881888Cu);
    return register_named_method(game, object, text_08C98E7C, 0x08818948u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08837BECu, mController_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08C9BAB4);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08837A2Cu);
    register_native_method(game, object, text_08C9BAC0, 0x08838990u);
    register_native_method(game, object, text_08C9BAC8, 0x088387DCu);
    register_native_method(game, object, text_08C9BAD4, 0x088381F8u);
    register_named_method(game, object, text_08C9BAE0, 0x08837A6Cu);
    register_named_method(game, object, text_08C9BAF0, 0x088375E0u);
    register_named_method(game, object, text_08C9BB00, 0x08837AECu);
    register_named_method(game, object, text_08C9BB0C, 0x0883768Cu);
    register_named_method(game, object, text_08C9BB18, 0x08837B6Cu);
    return register_named_method(game, object, text_08C9BB28, 0x08837738u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08839D78u, mRaceSpec_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08C9BBF8);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0883A344u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08839FDCu);
    register_native_method(game, object, text_08C9BC3C, 0x08839FDCu);
    register_attribute_with_one_handler(game, object, text_08C9BC48, 0x0883916Cu, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC50, 0x08839204u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC5C, 0x08839298u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC6C, 0x0883932Cu, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC74, 0x08839440u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC7C, 0x088394D4u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC8C, 0x08839568u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9BC98, 0x088395FCu, 0u);
    register_native_method(game, object, text_08C9BCA8, 0x08839690u);
    register_native_method(game, object, text_08C9BCB4, 0x0883976Cu);
    register_native_method(game, object, text_08C9BCC8, 0x088398D4u);
    register_native_method(game, object, text_08C9BCDC, 0x08839968u);
    return register_native_method(game, object, text_08C9BCF0, 0x08839A44u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x088429A0u, mReplayInfo_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08C9C584);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08843330u);
    register_native_method(game, object, text_08C9C5A8, 0x08841AD0u);
    register_native_method(game, object, text_08C9C5B4, 0x08841BD4u);
    register_attribute_with_one_handler(game, object, text_08C9C5C4, 0x08841C70u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C5D0, 0x08841D04u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C5DC, 0x08841D9Cu, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C5EC, 0x0884308Cu, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C5FC, 0x08841E34u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C604, 0x08841ECCu, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C618, 0x08841F80u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C624, 0x08842018u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C634, 0x088420B0u, 0u);
    register_attribute_with_one_handler(game, object, text_08C9C644, 0x08842148u, 0u);
    register_native_method(game, object, text_08C9C658, 0x088421FCu);
    register_native_method(game, object, text_08C9C66C, 0x08842290u);
    register_native_method(game, object, text_08C9C680, 0x08842324u);
    register_native_method(game, object, text_08C9C694, 0x088423B8u);
    register_native_method(game, object, text_08C9C6A4, 0x088424D8u);
    register_native_method(game, object, text_08C9C6B8, 0x08842604u);
    register_native_method(game, object, text_08C9C6C8, 0x08842704u);
    register_native_method(game, object, text_08C9C6D4, 0x08842804u);
    register_native_method(game, object, text_08C9C6E4, 0x08842908u);
    return register_native_method(game, object, text_08C9C6F0, 0x08842CB8u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x0884CDB8u, mCarThin_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x30u);
    open_script_object(game, frame, object, text_08C9D094);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0884CB58u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x0884D1C8u);
    register_native_method(game, object, text_08C9D0CC, 0x0884D1E0u);
    register_native_method(game, object, text_08C9D0D8, 0x0884CF78u);
    register_native_method(game, object, text_08C9D0E4, 0x0884CF78u);
    register_attribute(game, object, text_08C9D0F0, 0x0884CF78u, 0x0884CF78u);
    register_attribute(game, object, text_08C9D0F8, 0x0884C9D0u, 0x0884C9D0u);
    register_attribute(game, object, text_08C9D100, 0x0884D1E0u, 0x0884D1E0u);
    return register_attribute(game, object, text_08C9D108, 0x0884C8E8u, 0x0884C8E8u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x0884E9D4u, mCarDriverParameter_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08C9D198);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0884F47Cu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x0884DB04u);
    register_native_method(game, object, text_08C9D1D8, 0x0884DA48u);
    register_native_method(game, object, text_08C9D1E4, 0x0884D9F0u);
    register_native_method(game, object, text_08C9D1F0, 0x0884D950u);
    register_native_method(game, object, text_08C9D1FC, 0x0884DD14u);
    register_attribute(game, object, text_08C9D210, 0x0884DDA8u, 0x0884DDA8u);
    register_attribute(game, object, text_08C9D218, 0x0884DEA0u, 0x0884DEA0u);
    register_attribute(game, object, text_08C9D224, 0x0884F138u, 0x0884F138u);
    register_attribute(game, object, text_08C9D234, 0x0884EFACu, 0x0884EFACu);
    register_attribute(game, object, text_08C9D23C, 0x0884DF90u, 0x0884DF90u);
    register_attribute(game, object, text_08C9D244, 0x0884E088u, 0x0884E088u);
    register_attribute(game, object, text_08C9D250, 0x0884E180u, 0x0884E180u);
    register_attribute(game, object, text_08C9D25C, 0x0884E278u, 0x0884E278u);
    register_attribute(game, object, text_08C9D268, 0x0884E370u, 0x0884E370u);
    register_native_method(game, object, text_08C9D27C, 0x0884E468u);
    register_native_method(game, object, text_08C9D290, 0x0884D8B0u);
    register_attribute(game, object, text_08C9D2A4, 0x0884E4FCu, 0x0884E4FCu);
    register_attribute(game, object, text_08C9D2B0, 0x0884E5F4u, 0x0884E5F4u);
    register_attribute(game, object, text_08C9D2C8, 0x0884E6ECu, 0x0884E6ECu);
    register_attribute(game, object, text_08C9D2D8, 0x0884E7E4u, 0x0884E7E4u);
    register_native_method(game, object, text_08C9D2E8, 0x0884ED44u);
    register_attribute(game, object, text_08C9D2FC, 0x0884E8DCu, 0x0884E8DCu);
    register_native_method(game, object, text_08C9D31C, 0x0884D81Cu);
    register_native_method(game, object, text_08C9D324, 0x0884D77Cu);
    return register_native_method(game, object, text_08C9D330, 0x0884D6A0u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x089C7710u, mManager_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08CA63A0);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089CA680u);
    register_native_method(game, object, text_08CA64A8, 0x089C7EC0u);
    register_native_method(game, object, text_08CA64B8, 0x089C80DCu);
    register_native_method(game, object, text_08CA64CC, 0x089C80DCu);
    register_native_method(game, object, text_08CA64E0, 0x089C40E4u);
    register_native_method(game, object, text_08CA64F4, 0x089CA474u);
    register_native_method(game, object, text_08CA6500, 0x089CA474u);
    register_native_method(game, object, text_08CA6510, 0x089CA118u);
    register_native_method(game, object, text_08CA651C, 0x089C5D80u);
    register_native_method(game, object, text_08CA652C, 0x089C7314u);
    register_attribute(game, object, text_08CA653C, 0x089C6CB0u, 0x089C6CB0u);
    register_attribute(game, object, text_08CA6548, 0x089C6DA4u, 0x089C6DA4u);
    register_attribute(game, object, text_08CA6554, 0x089C6E98u, 0x089C6E98u);
    register_attribute(game, object, text_08CA6560, 0x089C6F94u, 0x089C6F94u);
    register_native_method(game, object, text_08CA6570, 0x089C7090u);
    register_native_method(game, object, text_08CA6584, 0x089C5CB8u);
    register_native_method(game, object, text_08CA6594, 0x089C8EE0u);
    register_native_method(game, object, text_08CA659C, 0x089C7418u);
    register_native_method(game, object, text_08CA65AC, 0x089C7508u);
    register_native_method(game, object, text_08CA65BC, 0x089C7610u);
    register_native_method(game, object, text_08CA65CC, 0x089C9238u);
    return register_native_method(game, object, text_08CA65D8, 0x089C40ECu);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A24038u, mEngineSound_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08CAACE0);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A25258u);
    register_named_method(game, object, text_08CAAD4C, 0x08A243FCu);
    register_named_method(game, object, text_08CAAD58, 0x08A242F8u);
    register_native_method(game, object, text_08CAAD68, 0x08A23E10u);
    register_native_method(game, object, text_08CAAD74, 0x08A2505Cu);
    register_native_method(game, object, text_08CAAD7C, 0x08A23DC4u);
    register_native_method(game, object, text_08CAAD84, 0x08A23D78u);
    register_native_method(game, object, text_08CAAD8C, 0x08A24B0Cu);
    register_native_method(game, object, text_08CAADA0, 0x08A24A54u);
    register_attribute(game, object, text_08CAADB4, 0x08C19B74u, 0x08C197F8u);
    register_attribute(game, object, text_08CAADC8, 0x08C19B40u, 0x08C197C4u);
    register_attribute(game, object, text_08CAADDC, 0x08C19A24u, 0x08C196C0u);
    register_attribute(game, object, text_08CAADE8, 0x08C199F0u, 0x08C1968Cu);
    register_attribute(game, object, text_08CAADF8, 0x08C199BCu, 0x08C19658u);
    register_attribute(game, object, text_08CAAE08, 0x08C19988u, 0x08C19624u);
    register_attribute(game, object, text_08CAAE14, 0x08C19954u, 0x08C195F0u);
    register_attribute(game, object, text_08CAAE20, 0x08C19920u, 0x08C195BCu);
    return register_attribute(game, object, text_08CAAE30, 0x08C198ECu, 0x08C19588u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A33D28u, mTime_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08CACCEC);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08C1B03Cu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A33140u);
    register_attribute(game, object, text_08CACD5C, 0x08C1B288u, 0x08C1B008u);
    register_attribute(game, object, text_08CACD6C, 0x08C1B254u, 0x08C1AFD4u);
    register_attribute(game, object, text_08CACD74, 0x08C1B220u, 0x08C1AFA0u);
    register_attribute(game, object, text_08CACD7C, 0x08C1B1ECu, 0x08C1AF6Cu);
    register_attribute(game, object, text_08CACD80, 0x08C1B1B8u, 0x08C1AF38u);
    register_attribute(game, object, text_08CACD88, 0x08C1B184u, 0x08C1AF04u);
    register_attribute(game, object, text_08CACD90, 0x08C1B150u, 0x08C1AED0u);
    register_native_method(game, object, text_08CACD98, 0x08A33FACu);
    register_native_method(game, object, text_08CACDA0, 0x08A3397Cu);
    register_native_method(game, object, text_08CACDA8, 0x08A33AA8u);
    register_native_method(game, object, text_08CACDB0, 0x08A33BD4u);
    register_native_method(game, object, text_08CACDBC, 0x08A33644u);
    register_named_method(game, object, text_08CACDC8, 0x08A33C70u);
    return register_attribute_with_one_handler(game, object, text_08CACDD8, 0x08C1B11Cu, 0u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A35C30u, mSound_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08CACF04);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A36CECu);
    register_native_method(game, object, text_08CACF68, 0x08A3676Cu);
    register_native_method(game, object, text_08CACF70, 0x08A355FCu);
    register_native_method(game, object, text_08CACF78, 0x08A36608u);
    register_native_method(game, object, text_08CACF80, 0x08A3650Cu);
    register_native_method(game, object, text_08CACF8C, 0x08A36438u);
    register_native_method(game, object, text_08CACF98, 0x08A36364u);
    register_native_method(game, object, text_08CACFA4, 0x08A35648u);
    register_native_method(game, object, text_08CACFB0, 0x08A35B8Cu);
    register_native_method(game, object, text_08CACFC0, 0x08A36240u);
    register_native_method(game, object, text_08CACFCC, 0x08A36104u);
    register_native_method(game, object, text_08CACFD8, 0x08A368A4u);
    register_native_method(game, object, text_08CACFE8, 0x08A35694u);
    register_native_method(game, object, text_08CACFF4, 0x08A356E0u);
    register_native_method(game, object, text_08CAD000, 0x08A358F0u);
    register_native_method(game, object, text_08CAD010, 0x08A35EECu);
    register_attribute_with_one_handler(game, object, text_08CAD024, 0x08A35978u, 0u);
    register_attribute_with_one_handler(game, object, text_08CAD02C, 0x08A359DCu, 0u);
    register_attribute(game, object, text_08CAD034, 0x08A35A40u, 0x08A35774u);
    return register_attribute(game, object, text_08CAD03C, 0x08A35AA4u, 0x08A35AA4u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A3D1D0u, mMonitor_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08CAD754);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A3D0A4u);
    register_native_method(game, object, text_08CAD760, 0x08A3D018u);
    register_native_method(game, object, text_08CAD768, 0x08A3CFCCu);
    register_native_method(game, object, text_08CAD770, 0x08A3CF80u);
    register_native_method(game, object, text_08CAD778, 0x08A3CF34u);
    register_native_method(game, object, text_08CAD780, 0x08A3CEE8u);
    register_native_method(game, object, text_08CAD788, 0x08A3CE9Cu);
    register_native_method(game, object, text_08CAD790, 0x08A3CE50u);
    register_native_method(game, object, text_08CAD798, 0x08A3CE04u);
    return register_native_method(game, object, text_08CAD7A0, 0x08A3CDB8u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A42028u, mDomNode_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    open_script_object(game, frame, object, text_08CADBFC);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A43248u);
    register_native_method(game, object, text_08CADC74, 0x08A41BA8u);
    register_native_method(game, object, text_08CADC84, 0x08A41CB0u);
    register_native_method(game, object, text_08CADC94, 0x08A41B28u);
    register_native_method(game, object, text_08CADCA4, 0x08A41E4Cu);
    register_native_method(game, object, text_08CADCB4, 0x08A43724u);
    register_native_method(game, object, text_08CADCBC, 0x08A43398u);
    register_native_method(game, object, text_08CADCCC, 0x08A42E10u);
    register_native_method(game, object, text_08CADCD4, 0x08A42E10u);
    register_attribute_with_one_handler(game, object, text_08CADCE0, 0x08A417A4u, 0u);
    register_attribute_with_one_handler(game, object, text_08CADCE8, 0x08A4163Cu, 0u);
    return register_attribute(game, object, text_08CADCF0, 0x08A41F4Cu, 0x08A41824u);
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A45188u, mBlob_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x30u);
    open_script_object(game, frame, object, text_08CADE28);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A4509Cu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A449F8u);
    register_attribute_with_one_handler(game, object, text_08CADE5C, 0x08A44ADCu, 0u);
    register_native_method(game, object, text_08CADE64, 0x08A44B64u);
    register_native_method(game, object, text_08CADE6C, 0x08A45330u);
    put(game, frame.at(0x10u), method_08C8E86C[0u]);
    put(game, frame.at(0x14u), g_08C8E870);
    register_u32_member(game, object, table_08CF6FC0, frame.at(0x10u));
    put(game, frame.at(0x8u), method_08C8E864[0u]);
    put(game, frame.at(0xCu), g_08C8E868);
    return register_u32_member(game, object, table_08CF6F9C, frame.at(0x8u));
}

// Constructor of a script object: names it, then registers its callbacks on it. Returns what the last registration returns.
GT_FUNCTION(0x08A58118u, stRecord_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x30u);
    open_script_object(game, frame, object, text_08CAF7EC);
    register_native_method(game, object, text_08CAF810, 0x08A57BD4u);
    register_native_method(game, object, text_08CAF81C, 0x08A57930u);
    register_native_method(game, object, text_08CAF828, 0x08A57CB0u);
    register_native_method(game, object, text_08CAF834, 0x08A57894u);
    register_attribute(game, object, text_08CAF840, 0x08A57D74u, 0x08A57D74u);
    register_attribute(game, object, text_08CAF848, 0x08A57D74u, 0x08A57D74u);
    register_attribute_with_one_handler(game, object, text_08CAF850, 0x08A57E50u, 0u);
    put(game, frame.at(0x8u), method_08C8EA10[0u]);
    put(game, frame.at(0xCu), g_08C8EA14);
    return register_st_record_callback(game, object, text_08CAF858, frame.at(0x8u));
}

} // namespace gt::game
