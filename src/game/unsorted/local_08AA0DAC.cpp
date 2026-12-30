// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 owner_of(Game &game, u32 self) {
    const u32 owner = word(game, self);
    if (owner == 0u) gt_core_null_object_check(game);
    return owner;
}

void release_string(Game &game, u32 slot, u32 scratch) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    const u32 data = word(game, slot);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(count) <= 0) String_free_block(game, rep);
}

} // namespace

// Sets up one named entry: a string built from a literal (a1 of the builder), then the owner's lookup with it.
// 0x08AA0DAC (a0 = result object, which is returned): fills a table of 38 callee results at 0x08CFF710 once (a guard byte at 0x08CFF708),
// registers each with the owner of a0, then makes a series of string-keyed registrations on the owner of a0.
GT_FUNCTION(0x08AA0DACu, build_builtin_module, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, text_a, 0x3Cu);
    GT_LOCAL(u32, text_b, 0x40u);

    acquire_initialized_instance(game, address_of(text_a));
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, table_builtin_module);
    put(game, frame.at(8u), object);
    Holder_copy(game, self, frame.at(8u));

    // first name: 0x08A9BB40(out, text_a's data) -> 0x08C3055C(owner, 0x08CF7054, out)
    {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        const u32 data = text_a;
        if (data == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, out, 0x38u);
        copy_first_value_locked(game, &out, data);
        define_converted_value(game, owner, table_08CF7054, address_of(out));
        gt_core_holder_destroy(game, &out);
    }
    {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        const u32 data = text_a;
        if (data == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, out, 0x34u);
        copy_second_value_locked(game, &out, data);
        define_converted_value(game, owner, table_module_value, address_of(out));
        gt_core_holder_destroy(game, &out);
    }
    // two strings built from the literal at 0x08CB294C (1 byte at sp+5) and released, then registered
    {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        GT_LOCAL(Object_08B85EB8, built, 0x2Cu);
        GT_LOCAL(u32, out, 0x30u);
        String_from_text(game, &built, text_08CB294C, frame.at(5u));
        StringObject_make(game, &out, pointer_cast<u32>(&built));
        define_value_by_name_2(game, owner, text_08CB2950, address_of(out));
        gt_core_holder_destroy(game, &out);
        release_string(game, address_of(built), frame.at(3u));
    }
    {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        GT_LOCAL(Object_08B85EB8, built, 0x24u);
        GT_LOCAL(u32, out, 0x28u);
        String_from_text(game, &built, text_08CB295C, frame.at(4u));
        StringObject_make(game, &out, pointer_cast<u32>(&built));
        define_value_by_name_2(game, owner, text_08CB2968, address_of(out));
        gt_core_holder_destroy(game, &out);
        release_string(game, address_of(built), frame.at(2u));
    }
    {
        GT_LOCAL(Object_08B85EB8, built, 0x20u);
        String_from_text(game, &built, table_builtin_module_text, frame.at(1u));
        StringObject_make(game, &text_b, pointer_cast<u32>(&built));
        release_string(game, address_of(built), frame.at(0u));
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        GT_LOCAL(u32, out, 0x1Cu);
        func_08A6C358(game, address_of(out), address_of(text_b));
        define_value_by_name_2(game, owner, text_08CB2974, address_of(out));
        gt_core_holder_destroy(game, &out);
    }

    // the once-only table (a function-local static: guard byte, acquire, fill, release)
    constexpr u32 kGuard = &g_builtin_module_guard;
    constexpr u32 kTable = &g_builtin_module_table;
    static const u32 kProviders[] = {
        0x08A98330u, 0x08A97338u, 0x08A95A28u, 0x08A94454u, 0x08A9219Cu, 0x08A8A7F4u, 0x08A898C8u, 0x08A87684u, 0x08A86D80u, 0x08A85448u,
        0x08A82A5Cu, 0x08A80ED0u, 0x08A7BC7Cu, 0x08A76A94u, 0x08AB3D48u, 0x08A72CB4u, 0x08A6BF34u, 0x08A6ACA8u, 0x08A69514u, 0x08A61578u,
        0x08AB12F8u, 0x08A5F374u, 0x08A5D70Cu, 0x08AAFB74u, 0x08A5A484u, 0x08AAC464u, 0x08A59FBCu, 0x08A59AF4u, 0x08A59630u, 0x08A59160u,
        0x08A588CCu, 0x08A55878u, 0x08A55140u, 0x08A53074u, 0x08AABF9Cu, 0x08A52158u, 0x08A51C88u, 0x08AABAD4u,
    };
    constexpr unsigned kProviderCount = sizeof(kProviders) / sizeof(kProviders[0]);
    if (s8_at(game, kGuard) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
            // each result is stored in the delay slot of the NEXT call, before it runs
            u32 result = call_address(game, kProviders[0], {}).v0;
            for (unsigned i = 1u; i < kProviderCount; ++i) {
                put(game, kTable + 4u * (i - 1u), result);
                result = call_address(game, kProviders[i], {}).v0;
            }
            put(game, kTable + 4u * (kProviderCount - 1u), result);
            cxa_guard_release(game, kGuard);
        }
    }
    const u32 answer = word(game, kTable);
    if (answer != 0u) {
        Ptr<u32> entry = kTable;
        Ptr<Object_08A8220C> owner = *self;
        while (true) {
            if (owner == 0u) gt_core_null_object_check(game);
            const u32 current = entry;
            ++entry;
            define_object_by_name(game, pointer_cast<Object_08808D54>(owner), word(game, current));
            const u32 answer_2 = word(game, current + 4u);
            if (answer_2 == 0u) break;
            owner = *self;
        }
    }
    {
        Ptr<Object_08A8220C> owner = *self;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 value = hByteData_the_class(game);
        define_word_value_by_name(game, pointer_cast<Object_08808D54>(owner), text_08CB297C, value);
    }
    // four objects built in place and handed to the owner
    static const u32 kBuilders[][2] = {
        {0x08AB69B0u, 0x18u}, {0x08AA30ECu, 0x14u}, {0x08AA5944u, 0x10u}, {0x08AA6D68u, 0x0Cu},
    };
    for (const auto &builder : kBuilders) {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        const u32 out = frame.at(builder[1]);
        call_address(game, builder[0], {out});
        define_holder_by_name(game, owner, out);
        gt_core_holder_destroy(game, out);
    }
    // string-keyed registrations on the owner: 0x08BE6154(owner, key, 0, handler) and 0x08B86FB0(owner, key, handler)
    static const u32 kWithZero[][2] = {
        {text_08CB2988, 0x08AA0C74u}, {text_08CB299C, 0x08AA0C7Cu}, {text_08CB29B0, 0x08AA0C84u},
    };
    for (const auto &entry : kWithZero) {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        register_method(game, owner, entry[0], 0u, entry[1]);
    }
    static const u32 kPlain[][2] = {
        {text_08CB29C4, 0x08AA0C8Cu}, {text_08CB29DC, 0x08AA0C94u}, {text_08CB29F4, 0x08AA0C9Cu}, {text_08CB2A04, 0x08AA0CA4u}, {text_08CB2A14, 0x08AA17F8u},
        {text_08CB2A20, 0x08AA0CACu}, {text_08CB2A28, 0x08AA0D0Cu}, {text_08CB2A30, 0x08AA0D94u}, {text_08CB2A38, 0x08AA15C0u},
    };
    for (const auto &entry : kPlain) {
        const Ptr<Object_08808D54> owner = owner_of(game, self);
        register_named_method(game, owner, entry[0], entry[1]);
    }
    gt_core_holder_destroy(game, &text_b);
    gt_core_holder_destroy(game, &text_a);
}

} // namespace gt::game
