// Functions that share the helpers of this file.
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 teardown_block(Game &game) {
    constexpr u32 kBlock = 0x08D41AD0u;
    put(game, kBlock + 0x90u, 0u);
    func_08AEBCB8(game, kBlock + 0x64u);
    func_08AEBCB8(game, kBlock + 0x3Cu);
    func_08AE94DC(game);
    func_08AECD60(game);
    if (word(game, kBlock + 0x498u) != 0u) (void)func_08AEC1A4(game);
    func_08AEFF5C(game);
    func_08AEE490(game);
    func_08B82FFC(game);
    call_address(game, 0x08C7AA38u, {kBlock + 0x10u});
    const u32 sema = word(game, kBlock + 0xCu);
    if (!(static_cast<s32>(sema) < 0)) (void)call_address(game, 0x08C7A9E0u, {sema});
    return 0u;
}

} // namespace

GT_FUNCTION(0x08AEAD38u, func_08AEAD38, Word, (Game &game, Ptr<s8> handle)) {
    constexpr u32 kBlock = 0x08D41AD0u;
    constexpr u32 kDebugFlags = 0x08CDFB3Cu;
    constexpr u32 kDebugContext = 0x08CDFB40u;
    constexpr u32 kDebugFile = 0x08C91F50u;
    Frame frame(game, 0x50u);
    // Setting slots in the frame.
    const u32 list_count = frame.at(0x0u);
    const u32 stream_count = frame.at(0x4u);
    const u32 voices_a = frame.at(0x8u);
    const u32 voices_b = frame.at(0xCu);
    const u32 extra_count = frame.at(0x10u);
    const u32 list_size = frame.at(0x14u);
    const u32 first_size = frame.at(0x18u);
    const u32 second_size = frame.at(0x1Cu);
    const u32 two_lists = frame.at(0x20u);
    const u32 second_rate = frame.at(0x24u);

    put(game, stream_count, 0x100u);
    put(game, list_size, 0x10u);
    put(game, second_rate, 0x3E8u);
    put(game, list_count, 0u);
    put(game, extra_count, 0u);
    put(game, two_lists, 1u);
    gt_libc_memset(game, kBlock, 0u, 0x568u);
    put(game, kBlock + 0x4BCu, 1u);
    put(game, kBlock + 0xCu, 0xFFFFFFFFu);

    const auto setting = [&](Ptr<u8> name, Ptr<Object_08AD8960_2> destination, u32 fallback) {
        func_08AD8960(game, handle, name, destination, fallback);
    };
    setting(0x08C91DECu, kBlock + 0x4u, 1u);
    setting(0x08C91E00u, kBlock + 0x498u, 1u);
    setting(0x08C91E10u, list_count, 0x20u);
    setting(0x08C91E24u, stream_count, 0x100u);
    setting(0x08C91E38u, voices_a, 2u);
    setting(0x08C91E4Cu, voices_b, 2u);
    setting(0x08C91E60u, extra_count, word(game, voices_a) + word(game, voices_b));
    setting(0x08C91E74u, kBlock + 0x46Cu, 0x10u);
    setting(0x08C91E84u, kBlock + 0x468u, 1u);
    setting(0x08C91E94u, kBlock + 0x470u, 0xC000u);
    setting(0x08C91EA8u, kBlock + 0x4D8u, 0u);
    setting(0x08C91EB8u, list_size, 0x10u);
    setting(0x08C91EC8u, first_size, 0u);
    setting(0x08C91ED8u, second_size, 1u);
    setting(0x08C91EE8u, two_lists, 0u);
    setting(0x08C91EFCu, second_rate, 0x3E8u);
    setting(0x08C91F10u, kBlock + 0x94u, 0x4000u);
    setting(0x08C91F24u, kBlock + 0x30u, 1u);

    const s32 wanted = static_cast<s32>(word(game, list_count));
    put(game, list_count, wanted < 0 ? 0u : static_cast<u32>(wanted < 0x20 ? wanted : 0x20));

    const s32 mode = static_cast<s32>(word(game, kBlock + 0x30u));
    if (mode == 0) {
        put(game, kBlock + 0x38u, 0x08AEB734u);
        put(game, kBlock + 0x34u, 0x08AEB6ECu);
    } else if (mode == 1) {
        put(game, kBlock + 0x38u, 0x08AEB798u);
        put(game, kBlock + 0x34u, 0x08AEB770u);
    } else if (mode == 2) {
        put(game, kBlock + 0x38u, 0x08AEB7E4u);
        put(game, kBlock + 0x34u, 0x08AEB7BCu);
    }

    const u32 sema = call_address(game, 0x08C7A998u, {0x08C91F34u, 0u, 1u, 1u, 0u}).v0;
    put(game, kBlock + 0xCu, sema);
    if ((static_cast<s32>(sema) < 0)) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        func_08AD83B8(game, word(game, kDebugContext), kDebugFile, 0x20Fu, 0x08C91F90u);
    }
        return teardown_block(game);
    }
    if ((static_cast<s32>(call_address(game, 0x08C7AAB0u, {kBlock + 0x10u, 0x08C91F40u, 0u, 0u, 0u}).v0) < 0)) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        func_08AD83B8(game, word(game, kDebugContext), kDebugFile, 0x21Cu, 0x08C91F70u);
    }
        return teardown_block(game);
    }
    if (func_08B82420(game) != 0u) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        func_08AD83B8(game, word(game, kDebugContext), kDebugFile, 0x224u, 0x08C91F5Cu);
    }
        return teardown_block(game);
    }
    if (func_08AEE144(game, handle, word(game, extra_count)) == 0u ||
        func_08AEFE28(game, handle) == 0u) {
        return teardown_block(game);
    }
    if (word(game, kBlock + 0x498u) != 0u &&
        func_08AEC030(game, word(game, list_count), word(game, stream_count)) == 0u) {
        return teardown_block(game);
    }
    if (word(game, kBlock + 0x468u) != 0u &&
        func_08AEC8C0(game, word(game, extra_count), word(game, voices_a), word(game, voices_b)) == 0u) {
        return teardown_block(game);
    }
    if (func_08AE942C(game, word(game, list_count) + word(game, extra_count)) == 0u) {
        return teardown_block(game);
    }

    const u32 first_end = func_08AE9540(game, 0u, 0u, 0u);
    const u32 second_end = first_end + func_08AE9540(game, 1u, first_end, word(game, list_count));
    func_08AE9540(game, 2u, second_end, word(game, extra_count));
    put(game, kBlock + 0x9Cu, func_08AE9528(game));
    put(game, kBlock + 0xA0u, func_08AE9534(game));
    for (s32 index = 0; index < static_cast<s32>(word(game, list_count)); ++index) {
        const Ptr<Object_08AEAD38_entry> entry = static_cast<u32>(index) * 0x38u + word(game, kBlock + 0x9Cu);
        entry->f1C = static_cast<u32>(index);
    }
    put(game, kBlock + 0x90u, 1u);

    if (word(game, two_lists) != 0u) {
        if (func_08AEBB0C(game, kBlock + 0x3Cu, 1u, word(game, list_size), word(game, first_size), word(game, stream_count), 0u, 0u) == 0u ||
            func_08AEBB0C(game, kBlock + 0x64u, 2u, word(game, list_size), word(game, second_size), 0x400u, 1u, word(game, second_rate)) == 0u) {
            return teardown_block(game);
        }
        put(game, kBlock + 0x8Cu, 2u);
    } else {
        if (func_08AEBB0C(game, kBlock + 0x3Cu, 0u, word(game, list_size), word(game, first_size), word(game, stream_count), 0u, 0u) == 0u) {
            return teardown_block(game);
        }
        put(game, kBlock + 0x8Cu, 1u);
    }
    put(game, kBlock, 1u);
    return 1u;
}

} // namespace gt::game
