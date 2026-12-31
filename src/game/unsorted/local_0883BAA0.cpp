// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// Calls `convert` with the registers as they stand; its answer is turned into a temporary string at frame + 4 (0x08B85EB8 with the
// scratch byte at frame + 1), copied into the one at frame + 8 (0x08A6D2D4), assigned to a0 unless a0 is that one (0x08A5BAD8),
// and both temporaries are released (0x08A5B9EC, then the string representation unless it is the shared empty one at 0x08D74FD0,
// where 0x08B60804 drops a reference and 0x08B8542C frees it at zero).
void convert_and_assign_string(Game &game, u32 destination, u32 convert) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 8u);
    {
        const u32 result = call_address(game, convert, {destination}).v0;
        answer = result;
    }
    GT_LOCAL(u32, text, 4u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), answer, frame.at(1u));
    StringObject_make(game, &temp, &text);
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    const u32 data = text;
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
}

// Destructor body of an object that shares a counted object at `offset`: the vtable becomes `first`, the use count (+4) drops,
// at zero its virtual +8 runs and the weak count (+8) drops, at zero its virtual `offset` runs; the vtable then becomes `last`.
u32 release_shared_member(Game &game, u32 self, u32 offset, u32 first, u32 last) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 shared = word(game, self + offset);
    put(game, self, first);
    if (shared != 0u) {
        const u32 uses = word(game, shared + 4u);
        put(game, shared + 4u, uses - 1u);
        if (uses == 1u) {
            call_pointer(game, word(game, word(game, shared) + 8u), {shared});
            const u32 weak = word(game, shared + 8u);
            put(game, shared + 8u, weak - 1u);
            if (weak == 1u) call_pointer(game, word(game, word(game, shared) + 0xCu), {shared});
        }
    }
    result = last;
    put(game, self, last);
    return result;
}

// `string = <text>` (0x08B85EB8 writes the text at frame + 4 from `make_arg`, scratch byte at frame + 1; `copy` copies it to the
// temporary at frame + 8). a0 (the destination) takes the temporary unless it is that one (0x08A5BAD8 releases the old text);
// the temporary is released (0x08A5B9EC), and the text's representation too unless it is the shared empty one at 0x08D74FD0.
void assign_string_from(Game &game, u32 destination, u32 make_arg, u32 copy) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    GT_LOCAL(u32, temp, 8u);
    String_from_text(game, text, make_arg, frame.at(1u));
    call_address(game, copy, {address_of(temp), text});
    if (destination != address_of(temp)) gt_core_holder_reset(game, destination, temp);
    gt_core_holder_destroy(game, &temp);
    const u32 data = word(game, text);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
}

} // namespace

GT_FUNCTION(0x0883BAA0u, MSpecDB_getVersionDir, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x089311CCu);
}

// Assigns a0 the string made by 0x08B85EB8 from 0x08CAB280 (copied by 0x08A6D2D4), releasing the old text.
GT_FUNCTION(0x08A26340u, MUnit_GetUnitOfMass, Void, (Game &game, u32 destination)) {
    assign_string_from(game, destination, text_08CAB280, 0x08A6D2D4u);
}

// Assigns a0 the string made by 0x08B85EB8 from 0x08CAB500 (copied by 0x08A6D2D4), releasing the old text.
GT_FUNCTION(0x08A27808u, MSystemPatch_systemPatch, Void, (Game &game, u32 destination)) {
    assign_string_from(game, destination, text_08CAB500, 0x08A6D2D4u);
}

GT_FUNCTION(0x08A281F4u, MProductInformation_GetPspProductNumberShort, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD5A8u);
}

GT_FUNCTION(0x08A2829Cu, MProductInformation_GetBuildMode, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD820u);
}

GT_FUNCTION(0x08A28344u, MProductInformation_GetVersionUser, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD864u);
}

GT_FUNCTION(0x08A283ECu, MProductInformation_GetVersionBuild, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD8A8u);
}

GT_FUNCTION(0x08A28494u, MProductInformation_GetVersionEnvironment, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD8ECu);
}

GT_FUNCTION(0x08A2853Cu, MProductInformation_GetVersionTarget, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD930u);
}

GT_FUNCTION(0x08A285E4u, MProductInformation_GetVersionRegion, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD974u);
}

GT_FUNCTION(0x08A28734u, MProductInformation_GetVersionApplication, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABD9FCu);
}

GT_FUNCTION(0x08A287DCu, MProductInformation_GetProductMcKey, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDA40u);
}

GT_FUNCTION(0x08A2899Cu, MProductInformation_GetServiceID, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDAD4u);
}

GT_FUNCTION(0x08A28A44u, MProductInformation_GetNPTitleID, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDB18u);
}

GT_FUNCTION(0x08A28AECu, MProductInformation_GetNPCommunicationID, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDB5Cu);
}

GT_FUNCTION(0x08A28B94u, MProductInformation_GetMusicRegionCode, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDBA0u);
}

GT_FUNCTION(0x08A28C3Cu, MProductInformation_GetGrimURL, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDBE4u);
}

GT_FUNCTION(0x08A28EC0u, MProductInformation_GetGameProductNumber, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDCF8u);
}

GT_FUNCTION(0x08A28F68u, MProductInformation_GetDiscProductNumberShort, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDD54u);
}

GT_FUNCTION(0x08A29010u, MProductInformation_GetDiscProductNumber, Void, (Game &game, u32 destination)) {
    convert_and_assign_string(game, destination, 0x08ABDDB0u);
}

// Assigns a0 the string made by 0x08B85EB8 from 0x08C8E67C (copied by 0x08A6D2D4), releasing the old text.
GT_FUNCTION(0x08A3119Cu, MNetworkInterface_getConfig, Void, (Game &game, u32 destination)) {
    assign_string_from(game, destination, table_network_interface_default_text, 0x08A6D2D4u);
}

// Quantises the float at self+0x40, truncated to an int n (result in v0): n >= 601 to a multiple of 60, 61..600 to a
// multiple of 10, 31..60 to a multiple of 5, below 31 unchanged. Each divide is the asm's mult/mfhi/sra with the sign fix.
GT_FUNCTION(0x08A38B2Cu, round_down_remaining_seconds, Word, (Game &game, Ptr<Object_08A38B2C> self)) {
    const float seconds = self->remaining_seconds;
    const s32 n = trunc_w_s(seconds);
    const u32 sign = static_cast<u32>(n >> 31);
    const auto mulhi = [](s32 a, u32 magic) -> u32 {
        return static_cast<u32>(static_cast<s32>((static_cast<s64>(a) * static_cast<s32>(magic)) >> 32));
    };
    u32 result = static_cast<u32>(n);
    if (n >= 0x259) {
        const u32 q = static_cast<u32>(static_cast<s32>((mulhi(n, 0x88888889u) + static_cast<u32>(n))) >> 5u) - sign;
        result = (q << 6) - (q << 2);
    } else if (n >= 0x3D) {
        const u32 q = static_cast<u32>(static_cast<s32>(mulhi(n, 0x66666667u)) >> 2u) - sign;
        result = (q << 3) + (q << 1);
    } else if (n >= 0x1F) {
        const u32 q = static_cast<u32>(static_cast<s32>(mulhi(n, 0x66666667u)) >> 1u) - sign;
        result = (q << 2) + q;
    }
    return result;
}

// Assigns a0 the string made by 0x08B85EB8 from 0x08C8EDC4 (copied by 0x08A6B5E0), releasing the old text.
GT_FUNCTION(0x08A6B640u, assign_constant_string, Void, (Game &game, u32 destination)) {
    assign_string_from(game, destination, table_constant_string_default_text, 0x08A6B5E0u);
}

// Assigns a0 the string made by 0x08B85EB8 from 0x08C8F614 (copied by 0x08A89DA8), releasing the old text.
GT_FUNCTION(0x08A89E08u, assign_global_string, Void, (Game &game, u32 destination)) {
    assign_string_from(game, destination, table_global_string_text, 0x08A89DA8u);
}

GT_FUNCTION(0x08BAD614u, Class_08CC2530_destroy, Word, (Game &game, Ptr<Object_08BAD540> self)) {
    return release_shared_member(game, self, 0xCu, methods_08CC2530, methods_08CC2548);
}

// Destructor body: vtable -> 0x08CC2FA8; releases the shared object at +0x14 (virtual +8, then virtual +0x14 at zero counts); vtable -> 0x08CBF488.
GT_FUNCTION(0x08BB0360u, Class_08CC2FA8_destroy, Word, (Game &game, Ptr<Object_08BAED0C> self)) {
    return release_shared_member(game, self, 0x14u, methods_08CC2FA8, methods_08CBF488);
}

// Destructor body: vtable -> 0x08CC2F90; releases the shared object at +0x14 (virtual +8, then virtual +0x14 at zero counts); vtable -> 0x08CBF488.
GT_FUNCTION(0x08BB04B4u, Class_08CC2F90_destroy, Word, (Game &game, Ptr<Object_08BAEEBC> self)) {
    return release_shared_member(game, self, 0x14u, methods_08CC2F90, methods_08CBF488);
}

// Destructor body: vtable -> 0x08CC51D0; releases the shared object at +0x8 (virtual +8, then virtual +0x8 at zero counts); vtable -> 0x08CC2548.
GT_FUNCTION(0x08BC0554u, Class_08CC51D0_destroy, Word, (Game &game, Ptr<Object_08BBD154> self)) {
    return release_shared_member(game, self, 0x8u, methods_08CC51D0, methods_08CC2548);
}

// Destructor body: vtable -> 0x08CC4388; releases the shared object at +0x8 (virtual +8, then virtual +0x8 at zero counts); vtable -> 0x08CC2548.
GT_FUNCTION(0x08BC06A8u, Class_08CC4388_destroy, Word, (Game &game, Ptr<Object_08BBD210> self)) {
    return release_shared_member(game, self, 0x8u, methods_08CC4388, methods_08CC2548);
}

// Destructor body: vtable -> 0x08CC52B8; releases the shared object at +0x14 (virtual +8, then virtual +0x14 at zero counts); vtable -> 0x08CBF488.
GT_FUNCTION(0x08BC7138u, Class_08CC52B8_destroy, Word, (Game &game, Ptr<Object_08BC1FE8> self)) {
    return release_shared_member(game, self, 0x14u, methods_08CC52B8, methods_08CBF488);
}

GT_FUNCTION(0x08BC77F4u, Class_08CC5258_destroy, Word, (Game &game, Ptr<Object_08BC207C> self)) {
    return release_shared_member(game, self, 0x14u, methods_08CC5258, methods_08CBF488);
}

} // namespace gt::game
