// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CAB.hpp"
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
        result = register_named_method(game, object, method[0], method[1]);
    }
    return result;
}
// Makes a script class named by the symbol `name` and hands it to the holder. The two words are scratch space in the caller's frame.
void make_script_class(Game &game, u32 holder, u32 name, u32 name_slot, u32 object_slot) {
    Symbol_from_text(game, name_slot, name);
    const u32 object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, name_slot);
    put(game, object_slot, object);
    Holder_copy(game, holder, object_slot);
    Symbol_release(game, name_slot);
}
// Adds a 64-bit integer constant to the class in *holder; `value` is scratch space for the object made of it.
void add_long_constant(Game &game, u32 holder, u32 value, u32 name, u32 high) {
    const u32 target = word(game, holder);
    if (target == 0u) gt_core_null_object_check(game);
    adhoc_new_long_object(game, value, 0u, 0xFFFFFFFFu, high);
    call_named_method_with_argument_2(game, target, name, value);
    gt_core_holder_destroy(game, value);
}

} // namespace

// Makes the script class of MSpecDB in `holder`, adds two integer constants and its methods. Gives the holder.
GT_FUNCTION(0x0883A4D8u, define_spec_db_class, Word, (Game &game, Ptr<Object_0883A4D8> holder)) {
    static constexpr u32 kMethods[][2] = {
        {text_08C9BD9C, 0x0883BA58u}, {text_08C9BDAC, 0x0883BB48u}, {text_08C9BDB8, 0x0883BAA0u},
        {text_08C9BDC8, 0x0883B600u}, {text_08C9BDD4, 0x0883A3D4u}, {text_08C9BDE0, 0x0883BB54u},
        {text_08C9BDEC, 0x0883F9A8u}, {text_08C9BDFC, 0x0883FB1Cu}, {text_08C9BE18, 0x0883BBD8u},
        {text_08C9BE24, 0x0883BD04u}, {text_08C9BE38, 0x0883BD4Cu}, {text_08C9BE4C, 0x0883BE74u},
        {text_08C9BE5C, 0x0883BF90u}, {text_08C9BE68, 0x0883BFE8u}, {text_08C9BE7C, 0x0883C0BCu},
        {text_08C9BE88, 0x0883C1C8u}, {text_08C9BE98, 0x0883C2FCu}, {text_08C9BEA8, 0x0883C390u},
        {text_08C9BEB8, 0x0883C4B4u}, {text_08C9BEC8, 0x0883C5BCu}, {text_08C9BEDC, 0x0883C758u},
        {text_08C9BEF0, 0x0883C7ECu}, {text_08C9BF00, 0x0883C988u}, {text_08C9BF14, 0x0883CB34u},
        {text_08C9BF24, 0x0883CCC8u}, {text_08C9BF38, 0x0883CE74u}, {text_08C9BF48, 0x0883CFFCu},
        {text_08C9BF5C, 0x0883D184u}, {text_08C9BF70, 0x0883D30Cu}, {text_08C9BF84, 0x0883D494u},
        {text_08C9BFA0, 0x0883D648u}, {text_08C9BFB0, 0x0883D73Cu}, {text_08C9BFC4, 0x0883D800u},
        {text_08C9BFD4, 0x0883D8C8u}, {text_08C9BFE0, 0x0883D928u}, {text_08C9BFEC, 0x0883D988u},
        {text_08C9BFFC, 0x0883D9E8u}, {text_08C9C00C, 0x0883DA48u}, {text_08C9C024, 0x0883DACCu},
        {text_08C9C038, 0x0883DB94u}, {text_08C9C04C, 0x0883DC54u}, {text_08C9C064, 0x0883DCD8u},
        {text_08C9C074, 0x0883DDB8u}, {text_08C9C084, 0x0883DE98u}, {text_08C9C094, 0x0883DF78u},
        {text_08C9C0A4, 0x0883E058u}, {text_08C9C0B8, 0x0883E228u}, {text_08C9C0CC, 0x0883E3E0u},
        {text_08C9C0E0, 0x0883E534u}, {text_08C9C0F0, 0x0883E6B0u}, {text_08C9C104, 0x0883E7CCu},
        {text_08C9C114, 0x0883E924u}, {text_08C9C130, 0x0883E9A8u}, {text_08C9C13C, 0x0883EB00u},
        {text_08C9C14C, 0x0883EC3Cu}, {text_08C9C158, 0x0883F654u}, {text_08C9C16C, 0x0883ED54u},
        {text_08C9C180, 0x0883F10Cu}, {text_08C9C194, 0x0883F1FCu}, {text_08C9C1B0, 0x0883F2E8u},
        {text_08C9C1C4, 0x0883F40Cu}, {text_08C9C1D8, 0x0883F73Cu}, {text_08C9C1E8, 0x0883F8E8u},
        {text_08C9C1FC, 0x0883F948u}, {text_08C9C210, 0x0883FD7Cu}, {text_08C9C22C, 0x0883A45Cu},
        {text_08C9C23C, 0x0883A49Cu}, {text_08C9C24C, 0x0883FF50u}, {text_08C9C260, 0x088400B4u},
        {text_08C9C278, 0x08840278u}, {text_08C9C288, 0x088402C8u}, {text_08C9C294, 0x08840390u},
        {text_08C9C2A8, 0x088404F4u}, {text_08C9C2C0, 0x088406B8u}, {text_08C9C2D0, 0x08840780u},
        {text_08C9C2E0, 0x088407D0u}, {text_08C9C2EC, 0x0884085Cu}, {text_08C9C300, 0x08840A0Cu},
        {text_08C9C318, 0x08840C7Cu}, {text_08C9C32C, 0x08840D00u}, {text_08C9C338, 0x0884100Cu},
        {text_08C9C34C, 0x0884125Cu}, {text_08C9C360, 0x088414ACu}, {text_08C9C378, 0x08840D84u},
        {text_08C9C390, 0x08840F04u}, {text_08C9C398, 0x08840FA8u},
    };
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    make_script_class(game, holder, text_08C9BD74, frame.at(0u), frame.at(4u));
    add_long_constant(game, holder, address_of(local_C), text_08C9BD84, 0xFFFFFFFFu);
    add_long_constant(game, holder, address_of(local_8), text_08C9BD90, 0u);
    register_methods(game, holder, kMethods);
    return holder;
}

// Registers on the class in *holder 11 methods, one integer constant (0x481907FF) and 7 more methods.
GT_FUNCTION(0x08A1ED68u, register_methods_and_constant, Word, (Game &game, Ptr<Object_08858E20> holder)) {
    static constexpr u32 kFirst[][2] = {
        {text_08CAA490, 0x08A1EBE4u}, {text_08CAA4A4, 0x08A1EBECu}, {text_08CAA4B8, 0x08A1EBF4u},
        {text_08CAA4C8, 0x08A1EBFCu}, {text_08CAA4E0, 0x08A1EC04u}, {text_08CAA4F8, 0x08A1FE40u},
        {text_08CAA50C, 0x08A1FCECu}, {text_08CAA520, 0x08A1FBA0u}, {text_08CAA534, 0x08A1FA54u},
        {text_08CAA54C, 0x08A1F8FCu}, {text_08CAA55C, 0x08A1F7C0u},
    };
    static constexpr u32 kSecond[][2] = {
        {text_08CAA57C, 0x08A1ED00u}, {text_08CAA588, 0x08A1F130u}, {text_08CAA598, 0x08A1EC0Cu},
        {text_08CAA5A8, 0x08A1F5D4u}, {text_08CAA5B8, 0x08A1F520u}, {text_08CAA5C8, 0x08A1F174u},
        {text_08CAA5DC, 0x08A1F328u},
    };
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    register_methods(game, holder, kFirst);
    const Ptr<Object_08808D54> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_0), 0x481907FFu);
    call_named_method_with_argument(game, object, text_08CAA56C, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return register_methods(game, holder, kSecond);
}

// Makes the script class of MSystemBGM in `holder` and registers its 13 methods.
GT_FUNCTION(0x08A20010u, register_script_class, Void, (Game &game, u32 holder)) {
    static constexpr u32 kMethods[][2] = {
        {text_08CAA6D0, 0x08A2041Cu}, {text_08CAA6D8, 0x08A20414u}, {text_08CAA6E0, 0x08A2040Cu},
        {text_08CAA6E8, 0x08A20404u}, {text_08CAA6F0, 0x08A203FCu}, {text_08CAA6F8, 0x08A20360u},
        {text_08CAA700, 0x08A1FF94u}, {text_08CAA70C, 0x08A206E8u}, {text_08CAA718, 0x08A20424u},
        {text_08CAA724, 0x08A20514u}, {text_08CAA734, 0x08A2055Cu}, {text_08CAA740, 0x08A205ACu},
        {text_08CAA74C, 0x08A205FCu},
    };
    GT_FRAME(0x20u);
    make_script_class(game, holder, text_08CAA6BC, frame.at(0u), frame.at(4u));
    register_methods(game, holder, kMethods);
}

// Makes the script class of MSystemPatch in `holder` and registers its 16 methods.
GT_FUNCTION(0x08A270ACu, register_script_class_2, Void, (Game &game, u32 holder)) {
    static constexpr u32 kMethods[][2] = {
        {text_08CAB3F0, 0x08A26E98u}, {text_08CAB3F8, 0x08A26EA0u}, {text_08CAB3FC, 0x08A26EA8u},
        {text_08CAB404, 0x08A2741Cu}, {text_08CAB410, 0x08A27460u}, {text_08CAB420, 0x08A27808u},
        {text_08CAB42C, 0x08A274A8u}, {text_08CAB438, 0x08A274F0u}, {text_08CAB444, 0x08A26EB0u},
        {text_08CAB454, 0x08A26F30u}, {text_08CAB460, 0x08A27538u}, {text_08CAB470, 0x08A26EC4u},
        {text_08CAB480, 0x08A27610u}, {text_08CAB490, 0x08A26E28u}, {text_08CAB4A0, 0x08A276E8u},
        {text_08CAB4B0, 0x08A277C0u},
    };
    GT_FRAME(0x20u);
    make_script_class(game, holder, text_08CAB3D8, frame.at(0u), frame.at(4u));
    register_methods(game, holder, kMethods);
}

} // namespace gt::game
