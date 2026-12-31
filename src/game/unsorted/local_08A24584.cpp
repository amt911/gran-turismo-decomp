// Functions that share the helpers of this file.
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls gt_core_null_object_check when the pointer is null; the caller goes on either way.
void check_record_pointer(Game &game, u32 pointer) {
    if (pointer == 0u) gt_core_null_object_check(game);
}

// Sets one integer field of the object held at `node_slot`, through its virtual function at +0xA0, with the field's name and value.
// The slots are frame addresses for the name string, its converted form and the integer object.
void send_record_field(Game &game, const Frame &frame, u32 node_slot, u32 empty, u32 name, u32 name_slot, u32 converted_slot,
                       u32 value_slot, u32 name_scratch, u32 value_address, bool is_word) {
    const u32 node = word(game, node_slot);
    check_record_pointer(game, node);
    const u32 handler = word(game, word(game, node) + 0xA0u);
    String_from_text(game, frame.at(name_slot), name, frame.at(name_scratch));
    StringObject_make(game, frame.at(converted_slot), frame.at(name_slot));
    const u32 value = is_word ? word(game, value_address) : static_cast<u32>(s16_at(game, value_address));
    adhoc_new_integer_object(game, frame.at(value_slot), value);
    call_pointer(game, handler, {node, frame.at(converted_slot), frame.at(value_slot)});
    gt_core_holder_destroy(game, frame.at(value_slot));
    gt_core_holder_destroy(game, frame.at(converted_slot));
    const u32 data = word(game, frame.at(name_slot));
    const u32 rep = data - 0xCu;
    if (rep == empty) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
}

// Appends the object held at `item_slot` to the vector at +0x14 of `owner`, then destroys the holder.
void push_record_node(Game &game, u32 owner, u32 item_slot) {
    check_record_pointer(game, owner);
    const u32 vector = owner + 0x14u;
    u32 finish = word(game, vector + 4u);
    if (finish == word(game, vector + 8u)) {
        insert_into_holder_vector(game, vector, word(game, owner + 0x18u), item_slot);
    } else {
        if (finish != 0u) {
            Holder_copy_3(game, finish, item_slot);
            finish = word(game, vector + 4u);
        }
        put(game, vector + 4u, finish + 4u);
    }
    gt_core_holder_destroy(game, item_slot);
}

} // namespace

// Serializes two record arrays (count at +0xC, pointer at +0x10 of each 8-byte-apart header from `table`) into the object held at `self`.
// Each 16-byte record becomes a node with four halfword fields and one word field.
GT_FUNCTION(0x08A24584u, serialize_record_arrays, Void, (Game &game, u32 self, u32 table)) {
    Frame frame(game, 0x90u);
    const u32 inner = frame.at(0x4Cu);
    const u32 outer = frame.at(0x48u);
    put(game, frame.at(0x54u), self);
    put(game, frame.at(0x50u), 0u);
    u32 pass = 0u;
    do {
        hArray_new_object(game, outer);
        if (s32_at(game, table + 0xCu) > 0) {
            const u32 empty = g_empty_record;
            s32 index = 0;
            do {
                const Ptr<Object_08A24584_record> record = word(game, table + 0x10u) + (static_cast<u32>(index) << 4);
                hMap_new_object(game, inner);
                send_record_field(game, frame, inner, empty, text_08CAAE4C, 0x40u, 0x44u, 0x3Cu, 9u, record, false);
                send_record_field(game, frame, inner, empty, text_08CAAE58, 0x34u, 0x38u, 0x30u, 8u, record + 2u, false);
                send_record_field(game, frame, inner, empty, text_08CAAE60, 0x28u, 0x2Cu, 0x24u, 7u, record + 4u, false);
                send_record_field(game, frame, inner, empty, text_08CAAE68, 0x1Cu, 0x20u, 0x18u, 6u, record + 6u, false);
                send_record_field(game, frame, inner, empty, text_08CAAE70, 0x10u, 0x14u, 0x0Cu, 5u, record + 8u, true);
                push_record_node(game, word(game, outer), inner);
                ++index;
            } while (index < s32_at(game, table + 0xCu));
        }
        push_record_node(game, word(game, word(game, frame.at(0x54u))), outer);
        table += 8u;
        pass = word(game, frame.at(0x50u)) + 1u;
        put(game, frame.at(0x50u), pass);
    } while (pass != 2u);
}

} // namespace gt::game
