// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Destructor: sets the vtable, destroys the member at +0x68, then the base.
GT_FUNCTION(0x08A1A968u, destroy_light_mutex_and_base, Void, (Game &game, Ptr<Object_08A1A8C0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD0698;
    LightMutex_delete_mutex(game, self + 0x68u);
    frame.close();
    func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
}

// Destructor: sets the vtable, destroys the holders at +0x1C and +0x18, then the base.
GT_FUNCTION(0x08A8A650u, hElementVariable_destroy_2, Word, (Game &game, Ptr<hElementVariable> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_hElementVariable;
    gt_core_holder_destroy(game, self + 0x1Cu);
    gt_core_holder_destroy(game, address_of(self->f18));
    frame.close();
    return hVariable_destroy_2(game, pointer_cast<hVariable>(self));
}

// Destructor: sets the vtable, destroys the member at +4, then releases through func_08C4C3E0 with the part at +0x2C.
GT_FUNCTION(0x08B083A8u, destroy_member_and_release_part, Void, (Game &game, Ptr<Object_088A10B4> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_088A0EB4>(methods_08CD79E0);
    LightMutex_create(game, address_of(self->mutex));
    frame.close();
    func_08C4C3E0(game, self + 0x2Cu, self);
}

// Destructor: sets the vtable, destroys the members, then the base.
GT_FUNCTION(0x08B24158u, destroy_with_two_member_cleanups, Word, (Game &game, Ptr<Object_08B240C0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD9600;
    func_08B28BE0(game);
    func_08B28BE0(game);
    LightMutex_delete_mutex(game, self + 0x1Cu);
    frame.close();
    return func_08B24A0C(game, address_of(self->method_table));
}

// Copies the 0x60-byte elements [first, last) to `destination`, with vtable 0x08CCFF88 and the two sub-blocks copied through copy_vec4_over_default_2.
GT_FUNCTION(0x08C10EE8u, copy_96_byte_element_range, Void, (Game &game, Ptr<Object_08C10EE8> first, Ptr<Object_089F7908> last, Ptr<Object_08C10EE8_2> destination)) {
    GT_FRAME(0x30u);
    for (u32 element = first; element != last; element += 0x60u, ++destination) {
        if (destination == 0u) continue;
        u32 fields[7];
        for (u32 i = 0u; i < 7u; ++i) fields[i] = word(game, element + 4u + 4u * i);
        for (u32 i = 0u; i < 7u; ++i) destination->color_record[0u].f4[i] = fields[i];
        destination->color_record[0u].f0 = methods_08CCFF88;
        copy_vec4_over_default_2(game, destination + 0x20u, element + 0x20u);
        destination->color_record[0u].f30 = word(game, element + 0x30u);
        copy_vec4_over_default_2(game, destination + 0x40u, element + 0x40u);
        destination->color_record[0u].f50 = word(game, element + 0x50u);
    }
}

} // namespace gt::game
