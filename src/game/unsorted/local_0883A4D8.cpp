// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Registers each {name, function} pair on the class in *holder; an empty holder is reported first (and registration goes on).
// Gives what the last registration returned.
template <std::size_t N> u32 register_methods(Game &game, u32 holder, const u32 (&methods)[N][2]) {
    u32 result = 0u;
    for (const auto &method : methods) {
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        result = func_08B86FB0(game, object, method[0], method[1]);
    }
    return result;
}
// Makes a script class named by the symbol `name` and hands it to the holder. The two words are scratch space in the caller's frame.
void make_script_class(Game &game, u32 holder, u32 name, u32 name_slot, u32 object_slot) {
    func_08A69B3C(game, name_slot, name);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, name_slot);
    put(game, object_slot, object);
    func_08A76AB4(game, holder, object_slot);
    func_08A69D68(game, name_slot);
}
// Adds a 64-bit integer constant to the class in *holder; `value` is scratch space for the object made of it.
void add_long_constant(Game &game, u32 holder, u32 value, u32 name, u32 high) {
    const u32 target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    adhoc_new_long_object(game, value, 0u, 0xFFFFFFFFu, high);
    func_08B8D810(game, target, name, value);
    gt_core_holder_destroy(game, value);
}

} // namespace

// Makes the script class of MSpecDB in `holder`, adds two integer constants and its methods. Gives the holder.
GT_FUNCTION(0x0883A4D8u, func_0883A4D8, Word, (Game &game, Ptr<Object_0883A4D8> holder)) {
    static constexpr u32 kMethods[][2] = {
        {0x08C9BD9Cu, 0x0883BA58u}, {0x08C9BDACu, 0x0883BB48u}, {0x08C9BDB8u, 0x0883BAA0u},
        {0x08C9BDC8u, 0x0883B600u}, {0x08C9BDD4u, 0x0883A3D4u}, {0x08C9BDE0u, 0x0883BB54u},
        {0x08C9BDECu, 0x0883F9A8u}, {0x08C9BDFCu, 0x0883FB1Cu}, {0x08C9BE18u, 0x0883BBD8u},
        {0x08C9BE24u, 0x0883BD04u}, {0x08C9BE38u, 0x0883BD4Cu}, {0x08C9BE4Cu, 0x0883BE74u},
        {0x08C9BE5Cu, 0x0883BF90u}, {0x08C9BE68u, 0x0883BFE8u}, {0x08C9BE7Cu, 0x0883C0BCu},
        {0x08C9BE88u, 0x0883C1C8u}, {0x08C9BE98u, 0x0883C2FCu}, {0x08C9BEA8u, 0x0883C390u},
        {0x08C9BEB8u, 0x0883C4B4u}, {0x08C9BEC8u, 0x0883C5BCu}, {0x08C9BEDCu, 0x0883C758u},
        {0x08C9BEF0u, 0x0883C7ECu}, {0x08C9BF00u, 0x0883C988u}, {0x08C9BF14u, 0x0883CB34u},
        {0x08C9BF24u, 0x0883CCC8u}, {0x08C9BF38u, 0x0883CE74u}, {0x08C9BF48u, 0x0883CFFCu},
        {0x08C9BF5Cu, 0x0883D184u}, {0x08C9BF70u, 0x0883D30Cu}, {0x08C9BF84u, 0x0883D494u},
        {0x08C9BFA0u, 0x0883D648u}, {0x08C9BFB0u, 0x0883D73Cu}, {0x08C9BFC4u, 0x0883D800u},
        {0x08C9BFD4u, 0x0883D8C8u}, {0x08C9BFE0u, 0x0883D928u}, {0x08C9BFECu, 0x0883D988u},
        {0x08C9BFFCu, 0x0883D9E8u}, {0x08C9C00Cu, 0x0883DA48u}, {0x08C9C024u, 0x0883DACCu},
        {0x08C9C038u, 0x0883DB94u}, {0x08C9C04Cu, 0x0883DC54u}, {0x08C9C064u, 0x0883DCD8u},
        {0x08C9C074u, 0x0883DDB8u}, {0x08C9C084u, 0x0883DE98u}, {0x08C9C094u, 0x0883DF78u},
        {0x08C9C0A4u, 0x0883E058u}, {0x08C9C0B8u, 0x0883E228u}, {0x08C9C0CCu, 0x0883E3E0u},
        {0x08C9C0E0u, 0x0883E534u}, {0x08C9C0F0u, 0x0883E6B0u}, {0x08C9C104u, 0x0883E7CCu},
        {0x08C9C114u, 0x0883E924u}, {0x08C9C130u, 0x0883E9A8u}, {0x08C9C13Cu, 0x0883EB00u},
        {0x08C9C14Cu, 0x0883EC3Cu}, {0x08C9C158u, 0x0883F654u}, {0x08C9C16Cu, 0x0883ED54u},
        {0x08C9C180u, 0x0883F10Cu}, {0x08C9C194u, 0x0883F1FCu}, {0x08C9C1B0u, 0x0883F2E8u},
        {0x08C9C1C4u, 0x0883F40Cu}, {0x08C9C1D8u, 0x0883F73Cu}, {0x08C9C1E8u, 0x0883F8E8u},
        {0x08C9C1FCu, 0x0883F948u}, {0x08C9C210u, 0x0883FD7Cu}, {0x08C9C22Cu, 0x0883A45Cu},
        {0x08C9C23Cu, 0x0883A49Cu}, {0x08C9C24Cu, 0x0883FF50u}, {0x08C9C260u, 0x088400B4u},
        {0x08C9C278u, 0x08840278u}, {0x08C9C288u, 0x088402C8u}, {0x08C9C294u, 0x08840390u},
        {0x08C9C2A8u, 0x088404F4u}, {0x08C9C2C0u, 0x088406B8u}, {0x08C9C2D0u, 0x08840780u},
        {0x08C9C2E0u, 0x088407D0u}, {0x08C9C2ECu, 0x0884085Cu}, {0x08C9C300u, 0x08840A0Cu},
        {0x08C9C318u, 0x08840C7Cu}, {0x08C9C32Cu, 0x08840D00u}, {0x08C9C338u, 0x0884100Cu},
        {0x08C9C34Cu, 0x0884125Cu}, {0x08C9C360u, 0x088414ACu}, {0x08C9C378u, 0x08840D84u},
        {0x08C9C390u, 0x08840F04u}, {0x08C9C398u, 0x08840FA8u},
    };
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    make_script_class(game, holder, 0x08C9BD74u, frame.at(0u), frame.at(4u));
    add_long_constant(game, holder, address_of(local_C), 0x08C9BD84u, 0xFFFFFFFFu);
    add_long_constant(game, holder, address_of(local_8), 0x08C9BD90u, 0u);
    register_methods(game, holder, kMethods);
    return holder;
}

// Registers on the class in *holder 11 methods, one integer constant (0x481907FF) and 7 more methods.
GT_FUNCTION(0x08A1ED68u, func_08A1ED68, Word, (Game &game, Ptr<Object_08858E20> holder)) {
    static constexpr u32 kFirst[][2] = {
        {0x08CAA490u, 0x08A1EBE4u}, {0x08CAA4A4u, 0x08A1EBECu}, {0x08CAA4B8u, 0x08A1EBF4u},
        {0x08CAA4C8u, 0x08A1EBFCu}, {0x08CAA4E0u, 0x08A1EC04u}, {0x08CAA4F8u, 0x08A1FE40u},
        {0x08CAA50Cu, 0x08A1FCECu}, {0x08CAA520u, 0x08A1FBA0u}, {0x08CAA534u, 0x08A1FA54u},
        {0x08CAA54Cu, 0x08A1F8FCu}, {0x08CAA55Cu, 0x08A1F7C0u},
    };
    static constexpr u32 kSecond[][2] = {
        {0x08CAA57Cu, 0x08A1ED00u}, {0x08CAA588u, 0x08A1F130u}, {0x08CAA598u, 0x08A1EC0Cu},
        {0x08CAA5A8u, 0x08A1F5D4u}, {0x08CAA5B8u, 0x08A1F520u}, {0x08CAA5C8u, 0x08A1F174u},
        {0x08CAA5DCu, 0x08A1F328u},
    };
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    register_methods(game, holder, kFirst);
    const Ptr<Object_08808D54> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_0), 0x481907FFu);
    func_08B86E98(game, object, 0x08CAA56Cu, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return register_methods(game, holder, kSecond);
}

// Makes the script class of MSystemBGM in `holder` and registers its 13 methods.
GT_FUNCTION(0x08A20010u, func_08A20010, Void, (Game &game, u32 holder)) {
    static constexpr u32 kMethods[][2] = {
        {0x08CAA6D0u, 0x08A2041Cu}, {0x08CAA6D8u, 0x08A20414u}, {0x08CAA6E0u, 0x08A2040Cu},
        {0x08CAA6E8u, 0x08A20404u}, {0x08CAA6F0u, 0x08A203FCu}, {0x08CAA6F8u, 0x08A20360u},
        {0x08CAA700u, 0x08A1FF94u}, {0x08CAA70Cu, 0x08A206E8u}, {0x08CAA718u, 0x08A20424u},
        {0x08CAA724u, 0x08A20514u}, {0x08CAA734u, 0x08A2055Cu}, {0x08CAA740u, 0x08A205ACu},
        {0x08CAA74Cu, 0x08A205FCu},
    };
    GT_FRAME(0x20u);
    make_script_class(game, holder, 0x08CAA6BCu, frame.at(0u), frame.at(4u));
    register_methods(game, holder, kMethods);
}

// Makes the script class of MSystemPatch in `holder` and registers its 16 methods.
GT_FUNCTION(0x08A270ACu, func_08A270AC, Void, (Game &game, u32 holder)) {
    static constexpr u32 kMethods[][2] = {
        {0x08CAB3F0u, 0x08A26E98u}, {0x08CAB3F8u, 0x08A26EA0u}, {0x08CAB3FCu, 0x08A26EA8u},
        {0x08CAB404u, 0x08A2741Cu}, {0x08CAB410u, 0x08A27460u}, {0x08CAB420u, 0x08A27808u},
        {0x08CAB42Cu, 0x08A274A8u}, {0x08CAB438u, 0x08A274F0u}, {0x08CAB444u, 0x08A26EB0u},
        {0x08CAB454u, 0x08A26F30u}, {0x08CAB460u, 0x08A27538u}, {0x08CAB470u, 0x08A26EC4u},
        {0x08CAB480u, 0x08A27610u}, {0x08CAB490u, 0x08A26E28u}, {0x08CAB4A0u, 0x08A276E8u},
        {0x08CAB4B0u, 0x08A277C0u},
    };
    GT_FRAME(0x20u);
    make_script_class(game, holder, 0x08CAB3D8u, frame.at(0u), frame.at(4u));
    register_methods(game, holder, kMethods);
}

} // namespace gt::game
