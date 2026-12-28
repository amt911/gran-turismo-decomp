// Functions that share the helpers of this file.
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Frees a reference-counted string block unless it is the shared empty string.
void release_string_018(Game &game, u32 text) {
    const u32 characters = word(game, text);
    const u32 block = characters - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, block);
}

} // namespace

// Script binding setup of the class object: names it, keeps a weak reference to the class at +0x38 and registers
// its attributes and methods.
GT_FUNCTION(0x08854EB4u, func_08854EB4, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, name, 4u);
    const u32 set_name = object->f0->f108;
    func_08B85EB8(game, &name, 0x08C9E188u, frame.at(1u));
    call_pointer(game, set_name, {object, address_of(name)});
    release_string_018(game, address_of(name));

    const Ptr<Object_08808D54> parent = func_08A76A94(game);
    if (parent != 0u) gt_core_object_retain_weak(game, parent);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, parent);

    const auto method = [&](u32 label, u32 handler) { func_08B87108(game, object, label, handler); };
    const auto accessor = [&](u32 label, u32 handler) { func_08B878E8(game, object, label, handler, handler); };

    func_08B8850C(game, object, 0x08CF6F14u, 0x08855698u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08858090u);
    method(0x08C9E1C4u, 0x088556D8u);
    method(0x08C9E1D0u, 0x088548B0u);
    func_08B86FB0(game, object, 0x08C9E1D8u, 0x0885576Cu);
    method(0x08C9E1E0u, 0x08854908u);
    method(0x08C9E1ECu, 0x088549C4u);
    method(0x08C9E200u, 0x088557B4u);
    method(0x08C9E20Cu, 0x088558F8u);
    method(0x08C9E218u, 0x08855990u);
    method(0x08C9E224u, 0x08855B74u);
    method(0x08C9E234u, 0x08854A78u);
    method(0x08C9E248u, 0x08854ACCu);
    method(0x08C9E258u, 0x08855C68u);
    method(0x08C9E26Cu, 0x08855D78u);
    method(0x08C9E284u, 0x08855E54u);
    method(0x08C9E298u, 0x08855F30u);
    method(0x08C9E2A8u, 0x088554D8u);
    method(0x08C9E2BCu, 0x0885600Cu);
    accessor(0x08C9E2CCu, 0x088560B8u);
    accessor(0x08C9E2D4u, 0x088561B0u);
    accessor(0x08C9E2DCu, 0x088562A8u);
    accessor(0x08C9E2ECu, 0x088563A0u);
    method(0x08C9E2F4u, 0x088564B0u);
    func_08B8D51C(game, object, 0x08C9E300u, 0x08856544u, 0u);
    accessor(0x08C9E310u, 0x088565D8u);
    method(0x08C9E320u, 0x08854B20u);
    method(0x08C9E338u, 0x08854B74u);
    method(0x08C9E344u, 0x08854BC8u);
    method(0x08C9E34Cu, 0x088566E8u);
    method(0x08C9E358u, 0x088567F4u);
    method(0x08C9E368u, 0x088569CCu);
    method(0x08C9E374u, 0x08856AD8u);
    method(0x08C9E384u, 0x08856CB0u);
    method(0x08C9E390u, 0x08856D40u);
    method(0x08C9E3A0u, 0x08856E5Cu);
    accessor(0x08C9E3A8u, 0x08856EF8u);
    accessor(0x08C9E3B8u, 0x08856FF8u);
    accessor(0x08C9E3CCu, 0x088570F8u);
    accessor(0x08C9E3E0u, 0x088571F8u);
    accessor(0x08C9E3F0u, 0x088572F8u);
    method(0x08C9E410u, 0x08854C1Cu);
    accessor(0x08C9E420u, 0x088573F8u);
    method(0x08C9E42Cu, 0x088574F0u);
    method(0x08C9E438u, 0x08857584u);
    method(0x08C9E448u, 0x08857618u);
    method(0x08C9E45Cu, 0x0885765Cu);
    method(0x08C9E46Cu, 0x08857704u);
    method(0x08C9E480u, 0x08857798u);
    method(0x08C9E48Cu, 0x088578B0u);
    method(0x08C9E494u, 0x0885794Cu);
    method(0x08C9E4A0u, 0x088579E8u);
    method(0x08C9E4B8u, 0x088579E8u);
    method(0x08C9E4C0u, 0x08857A78u);
    func_0884F808(game, object);
    return func_08B87108(game, object, 0x08C9E4CCu, 0x0885468Cu);
}

} // namespace gt::game
