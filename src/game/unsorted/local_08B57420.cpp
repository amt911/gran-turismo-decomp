// Functions that share the helpers of this file.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

u32 pack_floats(Game &game, u32 floats) {
    const u32 result = func_08B57E68(game, floats);
    return result;
}

} // namespace

GT_FUNCTION(0x08B57420u, func_08B57420, Word, (Game &game, u32 mode, u32 selector, Ptr<Object_08B57420_2> floats)) {
    constexpr u32 kJumpTable = methods_08C956C8;
    constexpr u32 kListPointer = &g_08D6CE5C;
    GT_FRAME(0x10u);
    if (mode == 2u) {
        return 2u;
    }
    if (selector >= 12u) {
        return 0u;
    }
    switch (selector) {
    case 0u: {
        const u32 packed = pack_floats(game, floats);
        {
            std::initializer_list<u32> words = {render::command(Command::MaterialAmbient, packed)};
            Ptr<u32> list = word(game, kListPointer);
            for (const u32 value : words) {
                *list = value;
                ++list;
            }
            put(game, kListPointer, list);
            return list;
        }
    }
    case 1u: {
        const u32 packed = pack_floats(game, floats);
        {
            std::initializer_list<u32> words = {render::command(Command::MaterialDiffuse, packed), render::command(Command::MaterialAlpha, packed >> 24)};
            Ptr<u32> list = word(game, kListPointer);
            for (const u32 value : words) {
                *list = value;
                ++list;
            }
            put(game, kListPointer, list);
            return list;
        }
    }
    case 2u: {
        const u32 packed = pack_floats(game, floats);
        {
            std::initializer_list<u32> words = {render::command(Command::MaterialAmbient, packed), render::command(Command::MaterialDiffuse, packed), render::command(Command::MaterialAlpha, packed >> 24)};
            Ptr<u32> list = word(game, kListPointer);
            for (const u32 value : words) {
                *list = value;
                ++list;
            }
            put(game, kListPointer, list);
            return list;
        }
    }
    case 3u: {
        const u32 packed = pack_floats(game, floats);
        {
            std::initializer_list<u32> words = {render::command(Command::MaterialEmitted, packed)};
            Ptr<u32> list = word(game, kListPointer);
            for (const u32 value : words) {
                *list = value;
                ++list;
            }
            put(game, kListPointer, list);
            return list;
        }
    }
    case 4u: {
        const u32 packed = pack_floats(game, floats);
        {
            std::initializer_list<u32> words = {render::command(Command::MaterialSpecular, packed)};
            Ptr<u32> list = word(game, kListPointer);
            for (const u32 value : words) {
                *list = value;
                ++list;
            }
            put(game, kListPointer, list);
            return list;
        }
    }
    case 11u: {
        const u32 raw = floats->f0;
        const u32 command = render::command(Command::MaterialShine, raw >> 8);
        Ptr<u32> list = word(game, kListPointer);
        *list = command;
        put(game, kListPointer, list + 4u);
        return command;
    }
    default:
        return kJumpTable + selector * 4u;
    }
}

} // namespace gt::game
