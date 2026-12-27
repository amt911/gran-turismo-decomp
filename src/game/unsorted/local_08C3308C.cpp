// Functions that share the helpers of this file.
#include "gt/types/08AA.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringChars = 0x08D74FDCu;
constexpr u32 kNameObjectVtable = 0x08CB6B88u;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

} // namespace

// Fills the container from the source reader, one named value per entry, then releases the container holder.
GT_FUNCTION(0x08C3308Cu, func_08C3308C, Word, (Game &game, u32, Ptr<Object_08AA8F38> source, u32 result_ref)) {
    Frame frame(game, 0x60u);
    const u32 count_slot = frame.at(0x10u);
    const u32 container_ref = frame.at(0x14u);
    const u32 name_string = frame.at(0x18u);
    const u32 value_ref = frame.at(0x1Cu);
    const u32 key_ref = frame.at(0x4u);
    const u32 object_slot = frame.at(0x8u);
    const u32 holder_ref = frame.at(0xCu);

    put(game, frame.at(0x20u), result_ref);
    func_08C319D8(game, pointer_cast<Object_08AA91F8>(source), count_slot);
    func_08A813F4(game, container_ref);
    const u32 count = word(game, count_slot);
    if (count != 0u) {
        u32 index = 0u;
        do {
            const Ptr<Object_08A71B00> reader = source->f4;
            ++index;
            put(game, name_string, kEmptyStringChars);
            if (reader == 0u) gt_core_null_object_check(game);
            func_08C313B4(game, reader, name_string);
            func_08A76AA0(game, value_ref);
            func_08C32AD4(game, source, value_ref);
            const Ptr<Object_08C3308C_container> container = word(game, container_ref);
            if (container == 0u) gt_core_null_object_check(game);
            const u32 slot_target = container->f0->fA0;
            func_08A69654(game, key_ref, name_string);
            const Ptr<Object_08C3308C_name_object> name_object = func_08A5BC20(game, 0x18u, 4u);
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(name_object));
            name_object->f0 = kNameObjectVtable;
            func_08A6972C(game, address_of(name_object->f14), key_ref);
            put(game, object_slot, name_object);
            func_08A76AB4(game, holder_ref, object_slot);
            func_08A69D68(game, key_ref);
            call_pointer(game, slot_target, {container, holder_ref, value_ref});
            gt_core_holder_destroy(game, holder_ref);
            gt_core_holder_destroy(game, value_ref);

            // The name's std::string release.
            const u32 chars = word(game, name_string);
            const u32 rep = chars - 0xCu;
            if (rep != kEmptyStringRep) {
                const u32 remaining = func_08B60804(game, chars - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, rep);
            }
        } while (index < word(game, count_slot));
    }
    if (word(game, frame.at(0x20u)) != container_ref) {
        gt_core_holder_reset(game, word(game, frame.at(0x20u)), word(game, container_ref));
    }
    return gt_core_holder_destroy(game, container_ref);
}

} // namespace gt::game
