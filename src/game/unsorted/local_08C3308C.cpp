// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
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

constexpr u32 kEmptyStringChars = &g_empty_string_table;
constexpr u32 kNameObjectVtable = methods_of_hSymbol;
constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;

} // namespace

// Fills the container from the source reader, one named value per entry, then releases the container holder.
GT_FUNCTION(0x08C3308Cu, Class_08CD55C8_read_named_values_into_map, Word, (Game &game, u32, Ptr<Object_08AA8F38> source, u32 result_ref)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08AA1C2C_1, count_slot, 0x10u);
    GT_LOCAL(u32, container_ref, 0x14u);
    GT_LOCAL(Object_08AA1F40_1, name_string, 0x18u);
    const u32 value_ref = frame.at(0x1Cu);
    GT_LOCAL(Object_08A69654, key_ref, 4u);
    GT_LOCAL(u32, object_slot, 8u);
    GT_LOCAL(u32, holder_ref, 0xCu);

    put(game, frame.at(0x20u), result_ref);
    read_length_and_byte_buffer(game, pointer_cast<Object_08AA91F8>(source), &count_slot);
    hMap_new_object(game, &container_ref);
    const u32 count = count_slot.f0;
    if (count != 0u) {
        u32 index = 0u;
        do {
            const Ptr<Object_08A71B00> reader = source->stream;
            ++index;
            name_string.string = kEmptyStringChars;
            if (reader == 0u) gt_core_null_object_check(game);
            func_08C313B4(game, reader, &name_string);
            Holder_make_empty(game, value_ref);
            invoke_handler_and_return_self(game, source, value_ref);
            const Ptr<Object_08C3308C_container> container = container_ref;
            if (container == 0u) gt_core_null_object_check(game);
            const u32 slot_target = container->method_table->fA0;
            set_interned_name(game, &key_ref, address_of(name_string));
            const Ptr<Object_08C3308C_name_object> name_object = allocate_memory(game, 0x18u, 4u);
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(name_object));
            name_object->method_table = kNameObjectVtable;
            Symbol_copy(game, address_of(name_object->name_symbol), &key_ref.name);
            object_slot = name_object;
            Holder_copy(game, &holder_ref, address_of(object_slot));
            Symbol_release(game, &key_ref.name);
            call_pointer(game, slot_target, {container, address_of(holder_ref), value_ref});
            gt_core_holder_destroy(game, &holder_ref);
            gt_core_holder_destroy(game, value_ref);

            // The name's std::string release.
            const u32 chars = name_string.string;
            const u32 rep = chars - 0xCu;
            if (rep != kEmptyStringRep) {
                const u32 remaining = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(remaining) <= 0) String_free_block(game, rep);
            }
        } while (index < count_slot.f0);
    }
    if (word(game, frame.at(0x20u)) != address_of(container_ref)) {
        gt_core_holder_reset(game, word(game, frame.at(0x20u)), container_ref);
    }
    return gt_core_holder_destroy(game, &container_ref);
}

} // namespace gt::game
