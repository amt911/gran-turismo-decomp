// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 static_guard(Game &game, u32 flag, u32 slot, u32 ctor) {
    Frame frame(game, 0x10u);
    const u32 answer = slot;
    const s32 guard = s8_at(game, flag);
    if (guard == 0) {
        if (static_cast<u32>(func_08B6441C(game, flag)) != 0u) {
            put(game, slot, ctor);
            func_08B64494(game, flag);
        }
    }
    return answer;
}

} // namespace

// func_08BAD4C8 with other constants:
GT_FUNCTION(0x08B88464u, func_08B88464, Word, (Game &game)) {
    return static_guard(game, 0x08D74FE0u, 0x08D74FE8u, 0x08CBBCD0u);
}

GT_FUNCTION(0x08B8A2C0u, func_08B8A2C0, Word, (Game &game)) {
    return static_guard(game, 0x08D75128u, 0x08D75130u, 0x08CBE560u);
}

GT_FUNCTION(0x08B8C324u, func_08B8C324, Word, (Game &game)) {
    return static_guard(game, 0x08D75160u, 0x08D75168u, 0x08CBE908u);
}

GT_FUNCTION(0x08B8D9ECu, func_08B8D9EC, Word, (Game &game)) {
    return static_guard(game, 0x08D75180u, 0x08D75188u, 0x08CBEBD8u);
}

GT_FUNCTION(0x08B93900u, func_08B93900, Word, (Game &game)) {
    return static_guard(game, 0x08D752D0u, 0x08D752D8u, 0x08CBF690u);
}

GT_FUNCTION(0x08B95660u, func_08B95660, Word, (Game &game)) {
    return static_guard(game, 0x08D752F0u, 0x08D752F8u, 0x08CBF810u);
}

GT_FUNCTION(0x08B964ECu, func_08B964EC, Word, (Game &game)) {
    return static_guard(game, 0x08D75360u, 0x08D75368u, 0x08CBF970u);
}

GT_FUNCTION(0x08B9A8C0u, func_08B9A8C0, Word, (Game &game)) {
    return static_guard(game, 0x08D753E8u, 0x08D753F0u, 0x08CBFE28u);
}

GT_FUNCTION(0x08B9ABF0u, func_08B9ABF0, Word, (Game &game)) {
    return static_guard(game, 0x08D753F8u, 0x08D75400u, 0x08CBFED8u);
}

GT_FUNCTION(0x08BA4D50u, func_08BA4D50, Word, (Game &game)) {
    return static_guard(game, 0x08D75E18u, 0x08D75E20u, 0x08CC1378u);
}

GT_FUNCTION(0x08BABB10u, func_08BABB10, Word, (Game &game)) {
    return static_guard(game, 0x08D75EB8u, 0x08D75EC0u, 0x08CC1DA8u);
}

GT_FUNCTION(0x08BABBD0u, func_08BABBD0, Word, (Game &game)) {
    return static_guard(game, 0x08D75EC8u, 0x08D75ED0u, 0x08CC1DD8u);
}

GT_FUNCTION(0x08BABD8Cu, func_08BABD8C, Word, (Game &game)) {
    return static_guard(game, 0x08D75ED8u, 0x08D75EE0u, 0x08CC1F30u);
}

GT_FUNCTION(0x08BABE5Cu, func_08BABE5C, Word, (Game &game)) {
    return static_guard(game, 0x08D75EE8u, 0x08D75EF0u, 0x08CC1FF0u);
}

GT_FUNCTION(0x08BAD4C8u, func_08BAD4C8, Word, (Game &game)) {
    return static_guard(game, 0x08D75F08u, 0x08D75F10u, 0x08CC2560u);
}

GT_FUNCTION(0x08BADDD4u, func_08BADDD4, Word, (Game &game)) {
    return static_guard(game, 0x08D75F18u, 0x08D75F20u, 0x08CC28B0u);
}

GT_FUNCTION(0x08BAE140u, func_08BAE140, Word, (Game &game)) {
    return static_guard(game, 0x08D75F28u, 0x08D75F30u, 0x08CC2C00u);
}

GT_FUNCTION(0x08BAE848u, func_08BAE848, Word, (Game &game)) {
    return static_guard(game, 0x08D75F38u, 0x08D75F40u, 0x08CC2EA8u);
}

GT_FUNCTION(0x08BB8508u, func_08BB8508, Word, (Game &game)) {
    return static_guard(game, 0x08D75FD8u, 0x08D75FE0u, 0x08CC36F8u);
}

GT_FUNCTION(0x08BB8624u, func_08BB8624, Word, (Game &game)) {
    return static_guard(game, 0x08D75FE8u, 0x08D75FF0u, 0x08CC3748u);
}

GT_FUNCTION(0x08BB8BE4u, func_08BB8BE4, Word, (Game &game)) {
    return static_guard(game, 0x08D75FF8u, 0x08D76000u, 0x08CC3B00u);
}

GT_FUNCTION(0x08BB9078u, func_08BB9078, Word, (Game &game)) {
    return static_guard(game, 0x08D76008u, 0x08D76010u, 0x08CC3B78u);
}

GT_FUNCTION(0x08BB92DCu, func_08BB92DC, Word, (Game &game)) {
    return static_guard(game, 0x08D76018u, 0x08D76074u, 0x08CC3C28u);
}

GT_FUNCTION(0x08BBA388u, func_08BBA388, Word, (Game &game)) {
    return static_guard(game, 0x08D76128u, 0x08D76130u, 0x08CC3E20u);
}

GT_FUNCTION(0x08BBA984u, func_08BBA984, Word, (Game &game)) {
    return static_guard(game, 0x08D76138u, 0x08D76148u, 0x08CC4060u);
}

GT_FUNCTION(0x08BBA9FCu, func_08BBA9FC, Word, (Game &game)) {
    return static_guard(game, 0x08D76140u, 0x08D7614Cu, 0x08CC4090u);
}

GT_FUNCTION(0x08BBB880u, func_08BBB880, Word, (Game &game)) {
    return static_guard(game, 0x08D76150u, 0x08D76158u, 0x08CC40E0u);
}

GT_FUNCTION(0x08BBCFBCu, func_08BBCFBC, Word, (Game &game)) {
    return static_guard(game, 0x08D761B0u, 0x08D76448u, 0x08CC43A0u);
}

GT_FUNCTION(0x08BBD704u, func_08BBD704, Word, (Game &game)) {
    return static_guard(game, 0x08D761B8u, 0x08D76498u, 0x08CC51E8u);
}

GT_FUNCTION(0x08BCF75Cu, func_08BCF75C, Word, (Game &game)) {
    return static_guard(game, 0x08D76988u, 0x08D76990u, 0x08CC5370u);
}

GT_FUNCTION(0x08BDA3ECu, func_08BDA3EC, Word, (Game &game)) {
    return static_guard(game, 0x08D769D0u, 0x08D769D8u, 0x08CC5660u);
}

GT_FUNCTION(0x08BDB0DCu, func_08BDB0DC, Word, (Game &game)) {
    return static_guard(game, 0x08D769E8u, 0x08D769F0u, 0x08CC56D8u);
}

GT_FUNCTION(0x08BDB154u, func_08BDB154, Word, (Game &game)) {
    return static_guard(game, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
}

GT_FUNCTION(0x08BDBD30u, func_08BDBD30, Word, (Game &game)) {
    return static_guard(game, 0x08D769F8u, 0x08D76A00u, 0x08CC57C8u);
}

GT_FUNCTION(0x08BDBE2Cu, func_08BDBE2C, Word, (Game &game)) {
    return static_guard(game, 0x08D76A08u, 0x08D76A10u, 0x08CC5810u);
}

GT_FUNCTION(0x08BDFF18u, func_08BDFF18, Word, (Game &game)) {
    return static_guard(game, 0x08D76A18u, 0x08D76A20u, 0x08CC6768u);
}

GT_FUNCTION(0x08C190E4u, func_08C190E4, Word, (Game &game)) {
    return static_guard(game, 0x08D77108u, 0x08D77110u, 0x08CD0D58u);
}

GT_FUNCTION(0x08C191B4u, func_08C191B4, Word, (Game &game)) {
    return static_guard(game, 0x08D77118u, 0x08D77120u, 0x08CD0D88u);
}

GT_FUNCTION(0x08C192B0u, func_08C192B0, Word, (Game &game)) {
    return static_guard(game, 0x08D77128u, 0x08D77130u, 0x08CD0DB8u);
}

GT_FUNCTION(0x08C19440u, func_08C19440, Word, (Game &game)) {
    return static_guard(game, 0x08D77138u, 0x08D77140u, 0x08CD0DE8u);
}

GT_FUNCTION(0x08C1A8F0u, func_08C1A8F0, Word, (Game &game)) {
    return static_guard(game, 0x08D77148u, 0x08D77150u, 0x08CD1E00u);
}

GT_FUNCTION(0x08C1B39Cu, func_08C1B39C, Word, (Game &game)) {
    return static_guard(game, 0x08D77160u, 0x08D77168u, 0x08CD1E30u);
}

GT_FUNCTION(0x08C1B714u, func_08C1B714, Word, (Game &game)) {
    return static_guard(game, 0x08D77170u, 0x08D77178u, 0x08CD1E80u);
}

GT_FUNCTION(0x08C3CB88u, func_08C3CB88, Word, (Game &game)) {
    return static_guard(game, 0x08D77198u, 0x08D771A0u, 0x08CD6660u);
}

GT_FUNCTION(0x08C3D510u, func_08C3D510, Word, (Game &game)) {
    return static_guard(game, 0x08D771A8u, 0x08D771B0u, 0x08CD6940u);
}

GT_FUNCTION(0x08C3D748u, func_08C3D748, Word, (Game &game)) {
    return static_guard(game, 0x08D771C8u, 0x08D77238u, 0x08CD69E8u);
}

GT_FUNCTION(0x08C3D898u, func_08C3D898, Word, (Game &game)) {
    return static_guard(game, 0x08D77240u, 0x08D77248u, 0x08CD6A70u);
}

GT_FUNCTION(0x08C3D9E8u, func_08C3D9E8, Word, (Game &game)) {
    return static_guard(game, 0x08D77250u, 0x08D77258u, 0x08CD6AF8u);
}

GT_FUNCTION(0x08C3DC4Cu, func_08C3DC4C, Word, (Game &game)) {
    return static_guard(game, 0x08D77260u, 0x08D77268u, 0x08CD6CF0u);
}

GT_FUNCTION(0x08C3F108u, func_08C3F108, Word, (Game &game)) {
    return static_guard(game, 0x08D77270u, 0x08D77278u, 0x08CD7018u);
}

GT_FUNCTION(0x08C3F844u, func_08C3F844, Word, (Game &game)) {
    return static_guard(game, 0x08D77280u, 0x08D77288u, 0x08CD7138u);
}

GT_FUNCTION(0x08C49BB0u, func_08C49BB0, Word, (Game &game)) {
    return static_guard(game, 0x08D77330u, 0x08D77338u, 0x08CD79B0u);
}

GT_FUNCTION(0x08C4C62Cu, func_08C4C62C, Word, (Game &game)) {
    return static_guard(game, 0x08D77340u, 0x08D77348u, 0x08CD7B20u);
}

} // namespace gt::game
