// Functions that share the helpers of this file.
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

} // namespace

// Reads a versioned record from the stream at self + 4 into self's map or string vector.
// Handles versions below 13 (map entries), 13 (drops one number), and 14+ (string vector).
// self is the record object; out is passed to invoke_handler_by_name before clear_all_containers(self).
GT_FUNCTION(0x08AAB0B4u, deserialize_from_stream, Void, (Game &game, Ptr<Object_08AA8F38> self, u32 out)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_24, 0x24u);
    local_24 = out;
    const auto stream = [&] {
        const Ptr<Object_08A71B00> object = self->stream;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const auto number = [&] { return read_variable_length_number(game, stream()); };
    const auto virtual_call = [&](u32 object, u32 slot, std::initializer_list<u32> args) {
        return call_virtual(game, object, slot, args).v0;
    };
    const u32 version = number();
    put(game, self + 0x44u, version);
    if (version < 0xDu) {
        u32 count;
        if (version < 0xCu) {
            register_named_entries(game, self);
            count = word(game, self + 0x44u);
        } else {
            register_all_named_entries(game, self);
            count = number();
        }
        const Ptr<Object_0896BF44> map = address_of(self->map);
        const Ptr<Object_08AA97D4_node> end = self + 0xCu;
        GT_LOCAL(u32[3], key, 0xCu);
        if (count != 0u) put(game, frame.at(0x28u), end);
        for (u32 i = 0; i < count; ++i) {
            const Ptr<Object_08A71B00> source = stream();
            construct_from_stream(game, &key[0], source);
            const u32 value = number();
            const Ptr<Object_08B5F174> found = find_by_string_key_3(game, map, pointer_cast<Object_08C316C8_1>(&key[0]));
            if (found == word(game, frame.at(0x28u))) {
                const Ptr<Object_08C312D4> node = static_cast<u32>(operator_new(game, 0xCu));
                put(game, frame.at(0x20u), node);
                node->f8 = value;
                node->f4 = 0u;
                node->method_table = methods_08CD5368;
                const Ptr<Object_08B5F174> position = write_name_index_lower_bound(game, map, &key[0]);
                Ptr<Object_08B5F174> entry = position;
                bool insert = position == found;
                if (!insert) {
                    const Ptr<Object_08838DA8_1> mine = key[0];
                    const Ptr<Object_08838DA8_1> theirs = position->entry.f0;
                    const u32 my_length = word(game, mine - 0xCu);
                    const u32 their_length = word(game, theirs - 0xCu);
                    key[1] = my_length;
                    key[2] = their_length;
                    const u32 shorter = their_length < my_length ? their_length : my_length;
                    const u32 compared = gt_libc_memcmp(game, mine, theirs, shorter);
                    const u32 order = compared != 0u ? compared : my_length - their_length;
                    insert = static_cast<s32>(order) < 0;
                }
                if (insert) {
                    String_copy(game, frame.at(0x18u), &key[0]);
                    put(game, frame.at(0x1Cu), 0u);
                    entry = write_name_index_hinted_insert(game, map, position, frame.at(0x18u));
                    release_string(game, frame.at(0x18u));
                }
                entry->entry.key = word(game, frame.at(0x20u));
            }
            release_string(game, address_of(key[0]));
        }
    } else if (version < 0xEu) {
        register_all_named_entries(game, self);
        number();
    } else {
        register_all_named_entries(game, self);
        const u32 target = get_filled_word(game, stream());
        u32 object = stream();
        const u32 saved = virtual_call(object, 0x118u, {object});
        object = stream();
        virtual_call(object, 0x114u, {object, target});
        const u32 count = number();
        const Ptr<Object_08C30F28> vector = address_of(self->vector);
        const Ptr<Object_08AA6178_1> begin = vector->begin;
        const u32 size = (vector->end - begin) >> 2u;
        local_4 = &g_empty_string_table;
        if (count < size)
            erase_string_range(game, vector, begin + count * 4u, self->vector.end);
        else
            fill_insert_strings(game, vector, self->vector.end, count - size, &local_4);
        release_string(game, address_of(local_4));
        for (u32 i = 0; i < count; ++i) {
            const u32 slot = self->vector.begin + i * 4u;
            const Ptr<Object_08A71B00> source = stream();
            construct_from_stream(game, &local_8, source);
            String_assign(game, slot, &local_8);
            release_string(game, address_of(local_8));
        }
        object = stream();
        virtual_call(object, 0x114u, {object, saved});
    }
    invoke_handler_by_name(game, self, local_24);
    clear_all_containers(game, self);
}

} // namespace gt::game
