// Structured rewrites of functions from 088797F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = object): like set_node_rotation_from_text with the shared float parse and the node's other setter (0x08870448).
GT_FUNCTION(0x088797F8u, set_node_floats_from_text, Void, (Game &game, Ptr<Object_088756F0> self, u32 source_text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float[3], local_4, 4u);
    GT_LOCAL(Object_08AB85F0, text, 0x10u);
    Tokenizer_start(game, &text, source_text);
    parse_float_list(game, self, &local_4[0], pointer_cast<Object_088755E4_2>(&text), 3u);
    const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    if (signed_of(text.count) >= 3) {
        const u32 found = find_by_name_and_qualifier(game, self, 0u, name);
        if (found != 0u) {
            const u32 converted = get_child(game, found, 4u);
            const Ptr<Object_08870448> target = cast_to_static_type_2(game, converted);
            if (target != 0u) {
                set_held_three_floats(game, target, local_4[0], local_4[1], local_4[2]);
            }
        }
    }
    const u32 data = text.f0;
    const u32 header = data - 0xCu;
      // the shared empty header, which is never released
    if (header != data_shared_empty_cell && signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        free_memory_3(game, header);
    }
}

// Object method (a0 = object): calls virtual +0x20 of object->field_0 for each of the +0x364 entries of 12 bytes at
// +0xC, clears +0x364, then for each of the +0x366 records at +0x128 runs the object's virtual +0x10, +0x14, +0x24
// and +0x14 again, and clears +0x366.
GT_FUNCTION(0x0887C3ACu, flush_queued_entries, Word, (Game &game, Ptr<Object_0887C3AC> object)) {
    GT_FRAME(0x20u);
    if (object->entry_count > 0) {
        u32 entry = object + 0xCu;
        for (s32 done = 0; done < object->entry_count; ++done) {
            const Ptr<Object_0887C3AC_owner> owner = object->owner;
            const u32 target = owner->f0->f20;
            call_pointer(game, target, {owner, entry});
            entry += 0xCu;
        }
    }
    const s32 span_count = object->span_count;
    object->entry_count = 0u;
    u32 returned = static_cast<u32>(span_count);
    if (span_count > 0) {
        u32 record = object;
        u32 span = object + 0x12Cu;
        for (s32 done = 0; done < object->span_count; ++done) {
            const u32 first = word(game, record + 0x128u);
            const u32 result = call_virtual(game, first, 0x10u, {first}).v0;
            const u32 second = word(game, record + 0x128u);
            call_virtual(game, second, 0x14u, {second, word(game, record + 0x124u)});
            const Ptr<Object_0887C3AC_owner> owner = object->owner;
            call_virtual(game, owner, 0x24u, {owner, word(game, record + 0x128u), span});
            span += 0xCu;
            const u32 third = word(game, record + 0x128u);
            call_virtual(game, third, 0x14u, {third, result});
            record += 0xCu;
        }
        returned = 0u;  // the failed `done < count` test
    }
    object->span_count = 0u;
    return returned;
}

} // namespace gt::game
