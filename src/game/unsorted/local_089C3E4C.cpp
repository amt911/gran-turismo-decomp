// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 data, u32 allocator) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    if (data - 0xCu == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, data - 0xCu);
    }
}

} // namespace

// ---- 0x089C3E4C ----
GT_FUNCTION(0x089C3E4Cu, parse_matrix_if_named, Void, (Game &game, Ptr<Object_089C3E4C> self, Ptr<Object_08970758_1> stream)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kDefaults = data_default_matrix;
    GT_FRAME(0x70u);
    const u32 name_at = frame.at(8u);
    const u32 literal_at = frame.at(4u);
    String_copy(game, name_at, address_of(self->matrix_name));
    String_from_text(game, literal_at, text_08CA62FC, frame.at(3u));
    u32 name = word(game, name_at);
    const Ptr<Object_08838DA8_1> literal = word(game, literal_at);
    const u32 name_length = word(game, name - 0xCu);
    put(game, frame.at(0xCu), name_length);
    const u32 literal_length = word(game, literal - 0xCu);
    put(game, frame.at(0x10u), literal_length);
    const u32 shortest = word(game, literal_length < name_length ? frame.at(0x10u) : frame.at(0xCu));
    u32 difference = name_length - literal_length;
    const u32 order = gt_libc_memcmp(game, name, literal, shortest);
    if (order != 0u) difference = order;
    release_string(game, literal, frame.at(2u));
    name = word(game, name_at);
    release_string(game, name, frame.at(1u));
    if (difference != 0u) return;

    const u32 token_at = frame.at(0x14u);
    const u32 values = frame.at(0x18u);
    put(game, token_at, kEmptyStringRep + 0xCu);
    read_and_store_token(game, stream, token_at);
    for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(game, values + offset, word(game, kDefaults + offset));
    Ptr<u32> cursor = values;
    for (;;) {
        const u32 token = read_and_store_token(game, stream, token_at);
        if (token == 0xFFFFFFFFu) {
            skip_brace_block(game, stream, 1u);
            break;
        }
        if (token == '}') break;
        const u64 parsed = func_08B77BF4(game, word(game, token_at));
        const float answer = double_to_float(game, static_cast<u32>(parsed), static_cast<u32>(parsed >> 32));
        *cursor = std::bit_cast<u32>(answer);
        ++cursor;
        if (cursor == frame.at(0x3Cu)) {
            skip_brace_block(game, stream, 1u);
            break;
        }
    }
    // The nine values go transposed into the matrix the object points at (+0xC).
    for (u32 row = 0u; row < 3u; ++row) {
        for (u32 column = 0u; column < 3u; ++column) {
            Ptr<u32> destination = self->matrix_data + row * 4u + column * 0xCu;
            *destination = word(game, values + (row * 3u + column) * 4u);
        }
    }
    high_word_before(game, frame.at(0x3Cu));
    release_string(game, word(game, token_at), frame.at(0u));
}

// ---- 0x089C9F24 ----
GT_FUNCTION(0x089C9F24u, load_project_from_file, Word, (Game &game, Ptr<Object_089C4FD4> self, Ptr<Object_089C9F24_1> holder, u32 source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    // The holder's word, asserting when it is null.
    const auto target = [&]() {
        const u32 object = holder->object_handle;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    String_from_text(game, frame.at(4u), text_08CA6680, frame.at(2u));
    build_full_path_with_suffix(game, address_of(local_8), source, frame.at(4u));
    release_string(game, word(game, frame.at(4u)), frame.at(1u));
    func_08B2E05C(game);
    u32 result = 0u;
    push_tree_pair(game, self);
    if (load_object_from_file(game, &local_8, pointer_cast<Object_089C9CE4_1>(holder)) != 0u) {
        const Ptr<Object_08808D54> owner = self->f30.fC;
        if (owner == 0u) gt_core_null_object_check(game);
        define_holder_by_name(game, owner, pointer_cast<Object_08A7CE50_1>(holder));
        func_089B47EC(game, target(), &local_8);
        u32 object = target();
        call_virtual(game, object, 0x12Cu, {object});
        object = target();
        result = 1u;
        call_virtual(game, object, 0x130u, {object});
        if (flag != 0u) {
            object = target();
            call_virtual(game, object, 0x150u, {object, self});
        }
    }
    pop_tree_pair(game, self);
    func_08B2E05C(game);
    release_string(game, local_8, frame.at(0u));
    return result;
}

} // namespace gt::game
