// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Fills the object's three slots (+0x138, +0x13C, +0x140) with the entries of its list (+0xF4), other than `skip`,
// whose record matches the slot's name, then updates the first one according to the flag at +0x120.
GT_FUNCTION(0x089939D4u, func_089939D4, Void, (Game &game, Ptr<Object_089939D4> object, u32 skip)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x30u);
    const u32 first_name = frame.at(0u);
    const u32 second_name = frame.at(4u);
    const u32 third_name = frame.at(8u);
    visible.set(1u, object);
    visible.set(2u, skip);
    visible.set(3u, third_name);
    visible.set(4u, second_name);
    object->f138 = 0u;
    object->f13C = 0u;
    object->f140 = 0u;
    func_08A69B3C(game, first_name, 0x08CA4140u);
    func_08A69B3C(game, second_name, 0x08CA4148u);
    func_08A69B3C(game, third_name, 0x08CA4154u);
    Ptr<Object_08808D54> entry = object->fF4;
    visible.set(0u, entry);
    for (; entry != 0u; entry = func_08968A38(game, entry), visible.set(0u, entry)) {
        if (entry == skip) continue;
        if (object->f138 == 0u) {
            const Ptr<u32> record = func_08A7BCC0(game, entry);
            if (*record == word(game, first_name)) {
                object->f138 = entry;
                continue;
            }
        }
        if (object->f13C == 0u) {
            const Ptr<u32> record = func_08A7BCC0(game, entry);
            if (*record == word(game, second_name)) {
                object->f13C = entry;
                continue;
            }
        }
        if (object->f140 == 0u) {
            const Ptr<u32> record = func_08A7BCC0(game, entry);
            if (*record == word(game, third_name)) object->f140 = entry;
        }
    }
    const Ptr<Object_08808D54> first = object->f138;
    if (first != 0u) {
        func_0896A7B0(game, first, 1u);
        const u32 flag = object->f120;
        const Ptr<Object_08808D54> chosen = object->f138;
        if (flag != 0u) {
            func_089662F8(game, chosen, 1u);
        } else {
            func_089663BC(game, chosen, 1u);
        }
    }
    func_08A69D68(game, third_name);
    func_08A69D68(game, second_name);
    func_08A69D68(game, first_name);
}

// With a target (+0x130), sets the two scroll bars' windows from the sizes of the object and target and the target's
// position, keeps the remaining offset at +0x144 / +0x148; then 0x08A00C58(object, value).
GT_FUNCTION(0x08995DB0u, func_08995DB0, Void, (Game &game, Ptr<Object_089699D8> object, Ptr<Object_08809BB0_1> value)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x30u);
    visible.set(0u, object);
    visible.set(1u, value);
    if (object->f130 != 0u) {
        const u32 view_width = frame.at(0u);
        const u32 view_height = frame.at(4u);
        const u32 content_width = frame.at(8u);
        const u32 content_height = frame.at(0xCu);
        const u32 position_x = frame.at(0x10u);
        const u32 position_y = frame.at(0x14u);
        func_0896A35C(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, view_width, view_height);
        func_0896A35C(game, pointer_cast<Object_08965BE0>(object->f130), content_width, content_height, 0u, 0u);
        func_0896B7AC(game, pointer_cast<Object_08965BE0>(object->f130), position_x, position_y);
        const Ptr<Object_08A0E918> horizontal = func_08994810(game, object);
        if (horizontal != 0u) {
            func_08A0E918(game, horizontal, -float_at(game, content_width), float_at(game, view_width), float_at(game, position_x), object->f13C);
        }
        const Ptr<Object_08A0E918> vertical = func_089948A8(game, object);
        if (vertical != 0u) {
            func_08A0E918(game, vertical, -float_at(game, content_height), float_at(game, view_height), float_at(game, position_y), object->f140);
        }
        const float offset_x = float_at(game, view_width) - float_at(game, position_x);
        const float offset_y = float_at(game, view_height) - float_at(game, position_y);
        object->f144 = offset_x;
        object->f148 = offset_y;
    }
    func_08A00C58(game, object, value);
}

// When mode == 2, builds an object with 0x089DB3B4 into the frame, feeds it source and source + 4 (0x089DEBD4, 0x089DE324),
// runs 0x089DB14C on it with (1, 1, 0) and destroys the temporary. Returns the last callee's v0, else 2.
GT_FUNCTION(0x089DEE70u, MImageShape_updateVT, Word, (Game &game, u32, u32 input, u32 mode, Ptr<Object_089DCE68_1> source)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    if (mode != 2u) return 2u;
    visible.set(1u, source);
    func_089DB3B4(game, holder, input);
    const auto checked = [&] {
        const u32 object = word(game, holder);
        visible.set(0u, object);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const Ptr<Object_089DCE68> first = checked();
    func_089DEBD4(game, first, source);
    const Ptr<Object_089DE324> second = checked();
    func_089DE324(game, second, address_of(source->f4));
    const Ptr<Object_089DB14C> third = checked();
    func_089DB14C(game, third, 1u, 1u, 0u);
    return gt_core_holder_destroy(game, holder);
}

// Destructor of the object: resets its two vtables, releases the string at +0x1E0, destroys the holders at +0x190,
// +0x18C, +0x188 and +0x184, then the two arrays of triples at +0x168 (last first), +0x15C and the base 0x0899AFCC.
GT_FUNCTION(0x089E67FCu, func_089E67FC, Word, (Game &game, Ptr<Object_0899AFCC> self)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x20u);
    visible.set(1u, self);
    const u32 text = self->f1E0.f0[0u];
    self->f0 = 0x08CC93B0u;
    const u32 header = text - 0xCu;
    visible.set(0u, header);
    self->f38 = 0x08CC9608u;
    if (header != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
    }
    gt_core_holder_destroy(game, self + 0x190u);
    gt_core_holder_destroy(game, address_of(self->f18C));
    gt_core_holder_destroy(game, self + 0x188u);
    const Ptr<Object_089E8408_current> arrays = self + 0x168u;
    visible.set(2u, arrays);
    gt_core_holder_destroy(game, self + 0x184u);
    if (arrays != 0u) {
        for (u32 cursor = self + 0x180u; cursor != arrays;) {
            cursor -= 0xCu;
            visible.set(0u, cursor);
            func_08C02614(game, Ptr<Object_089E67FC_cursor>(cursor)->f0, Ptr<Object_089E67FC_cursor>(cursor)->f4, frame.at(0u));
            const u32 data = Ptr<Object_089E67FC_cursor>(cursor)->f0;
            if (data != 0u) func_08A5BC54(game, data);
        }
        visible.set(0u, arrays - 0xCu);  // the exit branch's delay slot steps once more
    }
    gt_core_holder_destroy(game, address_of(self->f15C));
    return func_0899AFCC(game, self);
}

} // namespace gt::game
