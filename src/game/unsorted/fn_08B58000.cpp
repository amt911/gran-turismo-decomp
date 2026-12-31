// Functions from 08B58000 on, in address order.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/threads.hpp"
#include "gt/vfpu.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B5B3DCu, IosFailure_what, Word, (Game &game, Ptr<Object_08B5B3DC> self)) {
    return self->message;
}

GT_FUNCTION(0x08B5B48Cu, IosFailure_construct, Word, (Game &game, Ptr<Object_08B5B3DC> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAE40;
    return share_counted_buffer_3(game, self + 4u, source);
}

GT_FUNCTION(0x08B5B4F4u, IosFailure_construct_2, Word, (Game &game, Ptr<Object_08B5B3DC> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAE40;
    return share_counted_buffer_3(game, self + 4u, source);
}

GT_FUNCTION(0x08B5B55Cu, func_08B5B55C, Word, (Game &game, Ptr<Object_08B5B3DC> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5B3DC> self = value;
        const u32 characters = self->message;
        const u32 rep = characters - 0xCu;
        self->method_table = methods_08CDAE40;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->method_table));
    }
}

GT_FUNCTION(0x08B5B5FCu, IosFailure_destroy, Word, (Game &game, Ptr<Object_08B5B3DC> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5B3DC> self = value;
        const u32 characters = self->message;
        const u32 rep = characters - 0xCu;
        self->method_table = methods_08CDAE40;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->method_table));
    }
}

// 0x08B5B69C: drops the count at 0x08D72B90 by one (0x08B60804(0x08D72B90, -1)); when the count it returns is 2 the
// three records 0x08D72A70, 0x08D729E4 and 0x08D72958 are released with 0x08C70238 in that order.
GT_FUNCTION(0x08B5B69Cu, flush_streams_on_last_release, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = exchange_and_add(game, &g_flush_reference_count, 0xFFFFFFFFu);
    if (count != 2u) return count;
    return catching(game, [&]() -> u32 {
        flush_stream(game, &g_flush_stream_3);
        flush_stream(game, &g_flush_stream_2);
        return flush_stream(game, &g_flush_stream_1);
    }, [&](u32 exception) -> u32 {
        begin_catch(game, exception);
        end_catch(game);
        return 0;
    });
}

// 0x08B5B714: the same release as 0x08B5B69C without a tail call — 0x08B60804(0x08D72B90, -1) drops the count and,
// when it returns 2, 0x08C70238 releases 0x08D72A70, 0x08D729E4 and 0x08D72958 in that order.
GT_FUNCTION(0x08B5B714u, flush_streams_on_last_release_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = exchange_and_add(game, &g_flush_reference_count, 0xFFFFFFFFu);
    if (count != 2u) return count;
    return catching(game, [&]() -> u32 {
        flush_stream(game, &g_flush_stream_3);
        flush_stream(game, &g_flush_stream_2);
        return flush_stream(game, &g_flush_stream_1);
    }, [&](u32 exception) -> u32 {
        begin_catch(game, exception);
        end_catch(game);
        return 0;
    });
}

// --- 0x08B5B78C: the module initializer ----------------------------------------------------------------------------
//
// The guard call counts one; when it was already done the function returns its non-zero answer. Otherwise it installs
// five objects in the runtime's global block: each gets its constructor called, a vtable word, six zero words, two
// members read out of the runtime's tables (0x08B796C4 answers them), and a state block cleared at +0x70. Four of them
// get their view table (0x08C54A7C) and their table word (0x08D72A70, 0x08D72B04, 0x08D729E4). Ends in a tail call of
// the same guard routine that started it (0x08B6085C -> 0x08B60804).
GT_FUNCTION(0x08B5B78Cu, initialize_standard_streams_2, Word, (Game &game)) {
    u32 result = 0u;
    const u32 module = g_standard_stream_module;
    {
        GT_FRAME(0x30u);
        if ((result = exchange_and_add(game, module, 1u)) != 0u) return result;

        g_streams_initializing = 1u;  // the "initializing" flag (the first table read's delay slot)
        const Ptr<Object_08B5B78C_table_a> table_a = libc_reent(game);
        const Ptr<Object_08B6197C_1> member_a = table_a->f8;

        // The three objects whose constructor is 0x08B5E0EC and that get two member words at +0x20/+0x24.
        const Ptr<Object_08C6F458> member_object_a = pointer_cast<Object_08C6F458>(&g_first_stream_record);  // constructor argument 0x08D7294C
        const Ptr<Object_08C6F458> member_object_b = pointer_cast<Object_08C6F458>(&g_second_stream_record);  // constructor argument 0x08D72924
        const Ptr<Object_08C6F458> member_object_c = pointer_cast<Object_08C6F458>(&g_third_stream_record);  // constructor argument 0x08D728FC
        // The four objects whose constructor is 0x08B65660 and that get a view table (0x08C54A7C) and a zero block.
        const Ptr<Object_08C709A4> view_object_a = &g_view_object_a;
        const Ptr<Object_08C55D38> view_object_b = pointer_cast<Object_08C55D38>(&g_view_object_b);
        const Ptr<Object_08C709A4> view_object_c = &g_view_object_c;
        const Ptr<Object_08C709A4> view_object_d = &g_view_object_d;

        // 0x08D72930: six zero words, vtable 0x08CDBDF0 while the constructor runs, then the members and 0x08CDBD28.
        for (u32 at = 4u; at <= 0x18u; at += 4u) put(game, member_object_a + at, 0u);
        member_object_a->method_table[0u] = methods_08CDBDF0;
        retain_global_object_reference(game, &g_member_object_a_reference);
        member_object_a->stream = member_a;
        member_object_a->current_char = 0xFFFFFFFFu;
        member_object_a->method_table[0u] = methods_08CDBD28;
        const Ptr<Object_08B5B78C_table_b> table_b = libc_reent(game);
        const Ptr<Object_08B6197C_1> member_b = table_b->f4;

        // 0x08D72908, the same install with 0x08D72924 as its constructor argument.
        for (u32 at = 4u; at <= 0x18u; at += 4u) put(game, member_object_b + at, 0u);
        member_object_b->method_table[0u] = methods_08CDBDF0;
        retain_global_object_reference(game, &g_member_object_b_reference);
        member_object_b->stream = member_b;
        member_object_b->current_char = 0xFFFFFFFFu;
        member_object_b->method_table[0u] = methods_08CDBD28;
        const Ptr<Object_08B5B78C_table_c> table_c = libc_reent(game);
        const Ptr<Object_08B6197C_1> member_c = table_c->fC;

        // 0x08D728E0, constructor argument 0x08D728FC: -1 is stored before the member word here.
        for (u32 at = 4u; at <= 0x18u; at += 4u) put(game, member_object_c + at, 0u);
        member_object_c->method_table[0u] = methods_08CDBDF0;
        retain_global_object_reference(game, &g_member_object_c_reference);
        member_object_c->current_char = 0xFFFFFFFFu;
        member_object_c->stream = member_c;
        member_object_c->method_table[0u] = methods_08CDBD28;

        // 0x08D72A74: constructor 0x08B65660, vtable 0x08CDBDA8, view table paired with the 0x08D72930 object, and the
        // separate table word at 0x08D72A70 (0x08CDBD94, the same value 0x08D729E4 and 0x08D72958 hold).
        IosBase_construct(game, pointer_cast<Object_08B6534C>(view_object_a));
        g_flush_stream_3 = methods_08CDBD94;
        view_object_a->f70 = 0u;
        view_object_a->f74 = 0u;
        view_object_a->f75 = 0u;
        view_object_a->f78 = 0u;
        view_object_a->f7C = 0u;
        view_object_a->f80 = 0u;
        view_object_a->f84 = 0u;
        view_object_a->method_table = methods_08CDBDA8;
        Ios_init(game, pointer_cast<Object_08B658FC>(view_object_a), member_object_a);

        // 0x08D72B04 (vtable 0x08CDB188, view table paired with 0x08D72908) and its neighbour 0x08D72AFC (0x08CDB174,
        // a zero word at +4). The constructor runs before the vtable word here, as the original's order has it.
        IosBase_construct(game, pointer_cast<Object_08B6534C>(view_object_b));
        view_object_b->method_table = methods_08CDB188;
        g_stream_method_table = methods_08CDB174;
        g_08D72B00 = 0u;
        view_object_b->f70 = 0u;
        view_object_b->f74 = 0u;
        view_object_b->f75 = 0u;
        view_object_b->f78 = 0u;
        view_object_b->f7C = 0u;
        view_object_b->f80 = 0u;
        view_object_b->f84 = 0u;
        Ios_init(game, pointer_cast<Object_08B658FC>(view_object_b), member_object_b);

        // 0x08D729E8 (vtable 0x08CDBDA8, view table paired with 0x08D728E0) and its neighbour 0x08D729E4.
        IosBase_construct(game, pointer_cast<Object_08B6534C>(view_object_c));
        view_object_c->method_table = methods_08CDBDA8;
        g_flush_stream_2 = methods_08CDBD94;
        view_object_c->f70 = 0u;
        view_object_c->f74 = 0u;
        view_object_c->f75 = 0u;
        view_object_c->f78 = 0u;
        view_object_c->f7C = 0u;
        view_object_c->f80 = 0u;
        view_object_c->f84 = 0u;
        Ios_init(game, pointer_cast<Object_08B658FC>(view_object_c), member_object_c);

        // 0x08D7295C (vtable 0x08CDBDA8 in the view-table call's delay slot, view table paired with 0x08D728E0) and
        // its neighbour 0x08D72958.
        IosBase_construct(game, pointer_cast<Object_08B6534C>(view_object_d));
        g_flush_stream_1 = methods_08CDBD94;
        view_object_d->f70 = 0u;
        view_object_d->f74 = 0u;
        view_object_d->f75 = 0u;
        view_object_d->f78 = 0u;
        view_object_d->f7C = 0u;
        view_object_d->f80 = 0u;
        view_object_d->f84 = 0u;
        view_object_d->method_table = methods_08CDBDA8;
        Ios_init(game, pointer_cast<Object_08B658FC>(view_object_d), member_object_c);

        // The last two state words: 0x08D72AFC's +0x78 gets the 0x08D72A70 table word, and the 0x08D729E8 object's
        // +0xC gets 0x2000 (0x08D729E4's +0x10).
        g_flush_stream_3_reference = &g_flush_stream_3;
        g_08D729F4 = 0x2000u;
    }
    // The tail call hands the freshly read module word and the two table words on, as the original's a0-a3 do.
    return func_08B6085C(game, g_standard_stream_module, 1u);
}

// initialize_standard_streams_3(): one-time initialisation of five static record groups, a no-op (it returns that answer) when exchange_and_add([0x08CB6260], 1) is non-zero.
// Otherwise [0x08CE0E0C] = 1 and, for the records
// A = 0x08D72930, B = 0x08D72908, C = 0x08D728E0 (words +4 .. +0x18 zeroed, +0x20 = the word libc_reent() answers at +8 / +4 / +0xC, +0x24 = -1, vtable
// words 0x08CDBDF0 then 0x08CDBD28 around
// retain_global_object_reference(0x08D7294C / 0x08D72924 / 0x08D728FC)) and the buffers D = 0x08D72A74 (vtable 0x08CDBDA8, [0x08D72A70] = 0x08CDBD94), E = 0x08D72B04
// (0x08CDB188), F = 0x08D72AFC (0x08CDB174),
// G = 0x08D729E8 (0x08CDBDA8, [0x08D729E4] = 0x08CDBD94) and H = 0x08D7295C (0x08CDBDA8, [0x08D72958] = 0x08CDBD94): IosBase_construct(buffer), its seven
// zeroed words (+0x70 .. +0x84, the two at
// +0x74 / +0x75 bytes) and Ios_init(buffer, its owner record). Last, [0x08D72B74] = 0x08D72A70, [0x08D729F4] = 0x2000 and the tail call
// func_08B6085C([0x08CB6260], 1).
// Branches the compared cases do not take: none (the coverage run of the fast gate ran every branch and region).
GT_FUNCTION(0x08B5BB0Cu, initialize_standard_streams_3, Word, (Game &game)) {
    GT_FRAME(0x30u);
    constexpr u32 kLock = &g_standard_stream_lock;
    const u32 already_done = exchange_and_add(game, word(game, kLock), 1u);
    if (already_done != 0u) return already_done;
    g_streams_initializing = 1u;
    const Ptr<Object_08B5BB0C_s7> first_record = &g_first_stream_record;
    const Ptr<Object_08B5BB0C_s0> second_record = &g_second_stream_record;
    const Ptr<Object_08B5BB0C_s1> third_record = &g_third_stream_record;
    const Ptr<Object_08C709A4> first_buffer = &g_view_object_a;
    const u32 initial_methods = methods_08CDBDF0;
    const u32 record_methods = methods_08CDBD28;
    const u32 minus_one = 0xFFFFFFFFu;
    const Ptr<Object_08B5BB0C_g0> first_answer = libc_reent(game);
    const u32 first_value = first_answer->f8;
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, first_record + offset, 0u);
    first_record->method_table = initial_methods;
    retain_global_object_reference(game, &g_member_object_a_reference);
    first_record->f20 = first_value;
    first_record->f24 = minus_one;
    first_record->method_table = record_methods;
    const u32 second_value = Ptr<Object_08B5BB0C_given_v3>(libc_reent(game))->f4;
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, second_record + offset, 0u);
    second_record->method_table = initial_methods;
    retain_global_object_reference(game, &g_member_object_b_reference);
    second_record->f20 = second_value;
    second_record->f24 = minus_one;
    second_record->method_table = record_methods;
    const u32 third_value = Ptr<Object_08B5BB0C_given>(libc_reent(game))->fC;
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, third_record + offset, 0u);
    third_record->method_table = initial_methods;
    retain_global_object_reference(game, &g_member_object_c_reference);
    third_record->minus_one = minus_one;
    third_record->f20 = third_value;
    third_record->method_table = record_methods;
    IosBase_construct(game, pointer_cast<Object_08B6534C>(first_buffer));
    const auto clear = [&](Ptr<Object_08C709A4> buffer) {
        buffer->f70 = 0u;
        buffer->f74 = 0u;
        buffer->f75 = 0u;
        buffer->f78 = 0u;
        buffer->f7C = 0u;
        buffer->f80 = 0u;
        buffer->f84 = 0u;
    };
    g_flush_stream_3 = methods_08CDBD94;
    clear(first_buffer);
    first_buffer->method_table = methods_08CDBDA8;
    Ios_init(game, pointer_cast<Object_08B658FC>(first_buffer), first_record);
    constexpr u32 kSecondBuffer = &g_view_object_b;
    IosBase_construct(game, kSecondBuffer);
    put(game, kSecondBuffer, methods_08CDB188);
    g_stream_method_table = methods_08CDB174;
    g_08D72B00 = 0u;
    clear(kSecondBuffer);
    Ios_init(game, kSecondBuffer, second_record);
    constexpr u32 kThirdBuffer = &g_view_object_c;
    IosBase_construct(game, kThirdBuffer);
    put(game, kThirdBuffer, methods_08CDBDA8);
    g_flush_stream_2 = methods_08CDBD94;
    clear(kThirdBuffer);
    Ios_init(game, kThirdBuffer, third_record);
    constexpr u32 kFourthBuffer = &g_view_object_d;
    IosBase_construct(game, kFourthBuffer);
    g_flush_stream_1 = methods_08CDBD94;
    clear(kFourthBuffer);
    put(game, kFourthBuffer, methods_08CDBDA8);
    Ios_init(game, kFourthBuffer, third_record);
    g_flush_stream_3_reference = &g_flush_stream_3;
    g_08D729F4 = 0x2000u;
    return func_08B6085C(game, word(game, kLock), 1u);
}

// 0x08B5BE8C (force_word = a force flag): the byte at 0x08CE0E0C says the three streams are still to be set up; a set flag or a clear
// byte answers the byte. Otherwise 0x08B5BB0C(frame) runs, the byte is cleared, three vtable words at 0x08D72930 / 0x08D72908 /
// 0x08D728E0 are set to 0x08CDBDF0 and the members at +0x1C are initialised with 0x08B5D34C, three buffers are filled from the
// words 8 / 4 / 0xC of the object 0x08B796C4 answers (0x08C54438), four stream pairs are joined with 0x08C54D44 and
// 0x08B5B714(frame) closes. v0 = the byte.
GT_FUNCTION(0x08B5BE8Cu, sync_with_stdio, Word, (Game &game, u32 force_word)) {
    const u32 force = force_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 pending = g_streams_initializing;
    if (force != 0u || pending == 0u) {
        return pending;
    }
    initialize_standard_streams_3(game);
    g_first_stream_record->method_table = methods_08CDBDF0;
    g_streams_initializing = 0u;
    release_reference_3(game, &g_member_object_a_reference);
    g_second_stream_record->method_table = methods_08CDBDF0;
    release_reference_3(game, &g_member_object_b_reference);
    g_third_stream_record->method_table = methods_08CDBDF0;
    release_reference_3(game, &g_member_object_c_reference);
    u32 object = libc_reent(game);
    construct_standard_stream_buffer(game, &g_stream_buffer_a, Ptr<Object_08B5BE8C_object>(object)->f8, 0x10u, 0x400u);
    object = libc_reent(game);
    construct_standard_stream_buffer(game, &g_stream_buffer_b, Ptr<Object_08B5BE8C_object_v2>(object)->f4, 8u, 0x400u);
    object = libc_reent(game);
    construct_standard_stream_buffer(game, &g_stream_buffer_c, Ptr<Object_08B5BE8C_object_v3>(object)->fC, 0x10u, 0x400u);
    set_stream_buffer(game, pointer_cast<Object_08C54D44>(&g_view_object_a), &g_stream_buffer_a);
    set_stream_buffer(game, pointer_cast<Object_08C54D44>(&g_view_object_b), &g_stream_buffer_b);
    set_stream_buffer(game, pointer_cast<Object_08C54D44>(&g_view_object_c), &g_stream_buffer_c);
    set_stream_buffer(game, pointer_cast<Object_08C54D44>(&g_view_object_d), &g_stream_buffer_c);
    flush_streams_on_last_release_2(game);
    return pending;
}

} // namespace gt::game
