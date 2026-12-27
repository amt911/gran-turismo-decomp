// Functions that share the helpers of this file.
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool start_objects(Game &game) {
    constexpr u32 kLogFlag = 0x08CDFB3Cu;
    constexpr u32 kLogger = 0x08CDFB40u;
    constexpr u32 kSourceFile = 0x08C91F50u;
    constexpr u32 kState = 0x08D41AD0u;
    const auto log = [&](u32 line, u32 message) {
        if ((word(game, kLogFlag) & 1u) != 0u) (void)func_08AD83B8(game, word(game, kLogger), kSourceFile, line, message);
    };
    const auto failed = [](u32 handle) { return static_cast<s32>(handle) < 0; };

    u32 handle = call_address(game, 0x08C7A998u, {0x08C923CCu, 0u, 0u, word(game, kState + 0x504u) + 1u, 0u}).v0;
    put(game, kState + 0x4F0u, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    const u32 slots = word(game, kState + 0x504u);
    handle = call_address(game, 0x08C7A998u, {0x08C923E4u, 0u, slots, slots, 0u}).v0;
    put(game, kState + 0x4F4u, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    handle = call_address(game, 0x08C7A998u, {0x08C923FCu, 0u, 1u, 1u, 0u}).v0;
    put(game, kState + 0x4F8u, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    handle = call_address(game, 0x08C7AA30u, {0x08C92414u, 0x200u, 0u, 0u}).v0;
    put(game, kState + 0x4FCu, handle);
    if (failed(handle)) {
        log(0xB37u, 0x08C92490u);
        return false;
    }
    handle = call_address(game, 0x08C7AA18u, {0x08C9242Cu, 0x08AEEB08u, word(game, kState + 0x4E0u), word(game, kState + 0x4E4u), 0u, 0u}).v0;
    put(game, kState + 0x4ECu, handle);
    if (failed(handle)) {
        log(0xB3Fu, 0x08C92468u);
        return false;
    }
    if (failed(call_address(game, 0x08C7A9D0u, {handle, 0u, 0u}).v0)) {
        log(0xB45u, 0x08C92440u);
        return false;
    }
    return true;
}

} // namespace

GT_FUNCTION(0x08AEE144u, func_08AEE144, Word, (Game &game, Ptr<s8> owner, u32 count)) {
    constexpr u32 kTables = 0x08D41FB0u;
    constexpr u32 kState = 0x08D41AD0u;
    constexpr u32 kLogFlag = 0x08CDFB3Cu;
    constexpr u32 kLogger = 0x08CDFB40u;
    constexpr u32 kSourceFile = 0x08C91F50u;
    constexpr u32 kDeleteThread = 0x08C7AAA0u;
    constexpr u32 kDeleteFlag = 0x08C7A9C8u;
    constexpr u32 kDeleteSema = 0x08C7A9E0u;
    Frame frame(game, 0x10u);
    func_08AD8960(game, owner, 0x08C92378u, kTables, 0x10u);
    func_08AD8960(game, owner, 0x08C9238Cu, kTables + 4u, 0x4000u);

    const Ptr<Object_08AEE144_record> record = kState + 0x514u;  // the last-event record, addressed from its own base
    record->f1C = 0u;
    put(game, kState + 0x518u, 0xFFFFFFFFu);
    put(game, kState + 0x4E8u, 1u);
    for (u32 offset = 0x4ECu; offset <= 0x4FCu; offset += 4u) put(game, kState + offset, 0xFFFFFFFFu);
    put(game, kState + 0x500u, 0u);
    put(game, kState + 0x504u, count);
    put(game, kState + 0x508u, 0u);
    put(game, kState + 0x50Cu, 0u);
    put(game, kState + 0x510u, 0u);
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(game, record + offset, 0u);
    record->f0 = 0xFFFFFFFFu;
    const u32 ring = func_08AD84B4(game, count << 5, 1u);
    put(game, kState + 0x500u, ring);

    if (ring != 0u) {
        if (start_objects(game)) {
            put(game, kState + 0x4DCu, 1u);
            return 1u;
        }
    } else {
        if ((word(game, kLogFlag) & 1u) != 0u) {
            func_08AD83B8(game, word(game, kLogger), kSourceFile, 0xB2Cu, 0x08C923A0u, word(game, kState + 0x504u));
        }
    }

    // Cleanup: each live handle is deleted and reset to -1 (which v1 keeps).
    const auto drop = [&](u32 offset, u32 destroy) {
        const u32 handle = word(game, kState + offset);
        if (static_cast<s32>(handle) < 0) return;
        call_address(game, destroy, {handle});
        put(game, kState + offset, 0xFFFFFFFFu);
    };
    drop(0x4ECu, kDeleteThread);
    drop(0x4FCu, kDeleteFlag);
    drop(0x4F8u, kDeleteSema);
    drop(0x4F4u, kDeleteSema);
    drop(0x4F0u, kDeleteSema);
    const u32 pool = word(game, kState + 0x500u);
    if (pool != 0u) {
        func_08AD85C8(game, pool);
        put(game, kState + 0x500u, 0u);
    }
    return 0u;
}

} // namespace gt::game
