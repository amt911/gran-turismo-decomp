// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

void drop_string_reference(Game &game, Frame &frame, u32 data) {
    constexpr u32 kEmptyStreamText = 0x08D74FD0u;
    const u32 representation = data - 0xCu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) func_08B8542C(game, representation);
}

struct MemberString {
    bool gate_on_mode_one;   // true: mode == 1 (v0 = 1 otherwise); false: mode > 0 (v0 untouched otherwise)
    u32 object_slot;         // frame offset of the handle slot
    u32 target_slot;         // frame offset of the slot the apply step fills
    u32 fill_handle;
    u32 null_object_message;
    u32 null_holder_message;
    u32 apply;               // a0 = target slot, a1 = object, a2 = string slot
};

// Script setters of one string-valued property (a0 the output slot, a2 the mode, a3 a holder): the holder's virtual member (+0xC) writes a
// string into the slot at sp + 4, `apply` turns object + string into the target slot, the target is copied to *a0 when it is another
// slot (0x08A5BAD8), released, the string's reference dropped and the handle slot released (0x08A5B9EC).
void apply_member_string_void(Game &game, u32 out, u32 a1, u32 mode, u32 holder, const MemberString &p) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    if (p.gate_on_mode_one) {
        if (mode != 1u) return;
    } else if (static_cast<s32>(mode) <= 0) {
        return;
    }
    const u32 object_slot = frame.at(p.object_slot);
    const u32 string_slot = frame.at(4u);
    const u32 target_slot = frame.at(p.target_slot);
    call_address(game, p.fill_handle, {object_slot, a1});
    const u32 object = word(game, object_slot);
    if (object == 0u) {
                          u32 message = p.null_object_message; gt_core_null_object_check(game);
                      }
    const u32 member = word(game, holder);
    if (member == 0u) {
                          u32 message = p.null_holder_message; gt_core_null_object_check(game);
                      }
    kept_v1 = word(game, member);
    answer = word(game, kept_v1 + 0xCu);
    call_pointer(game, answer, {string_slot, member});
    call_address(game, p.apply, {target_slot, object, string_slot});
    const u32 produced = word(game, target_slot);
    if (out != target_slot) gt_core_holder_reset(game, out, produced);
    gt_core_holder_destroy(game, target_slot);
    drop_string_reference(game, frame, word(game, string_slot));
    gt_core_holder_destroy(game, object_slot);
}

struct StaticPair {
    u32 first_flag;
    u32 second_flag;
    u32 shared_flag;
    u32 shared_record;
    u32 shared_vtable;
    u32 second_record;
    u32 second_vtable;
};

u32 guard_static_pair(Game &game, const StaticPair &p) {
    Frame frame(game, 0x10u);
    auto flag_clear = [&](u32 flag) { return s8_at(game, flag) == 0; };
    auto build_record = [&](u32 record, u32 vtable) {
        put(game, record + 8u, vtable);
        put(game, record + 4u, record + 0xCu);
        put(game, record, 0u);
    };
    if (flag_clear(p.first_flag)) {
        if (static_cast<u32>(func_08B6441C(game, p.first_flag)) != 0u) {
            if (flag_clear(p.shared_flag)) {
                if (static_cast<u32>(func_08B6441C(game, p.shared_flag)) != 0u) {
                    build_record(p.shared_record, p.shared_vtable);
                    func_08B64494(game, p.shared_flag);
                }
            }
            put(game, p.second_record + 0xCu, p.shared_record);
            func_08B64494(game, p.first_flag);
        }
    }
    if (flag_clear(p.second_flag)) {
        if (static_cast<u32>(func_08B6441C(game, p.second_flag)) != 0u) {
            build_record(p.second_record, p.second_vtable);
            func_08B64494(game, p.second_flag);
        }
    }
    return p.second_record;
}

} // namespace

GT_FUNCTION(0x0897A7BCu, MUpdateContext_getGpbBinary, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    apply_member_string_void(game, out, a1, mode, holder, {false, 0x8u, 0xCu, 0x089C9C34u, 0x08CA3268u, 0x08CA2F84u, 0x089C66F4u});
}

GT_FUNCTION(0x089C7610u, MManager_getGpbBinary, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    apply_member_string_void(game, out, a1, mode, holder, {false, 0x8u, 0xCu, 0x089C5850u, 0x08CA63A0u, 0x08CA6304u, 0x089C66F4u});
}

GT_FUNCTION(0x08A41E4Cu, MDomNode_getFirstNode, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    apply_member_string_void(game, out, a1, mode, holder, {false, 0x8u, 0xCu, 0x08A40E90u, 0x08CADBFCu, 0x08CADB98u, 0x08A41348u});
}

// func_08B95FB4 with other constants:
GT_FUNCTION(0x08B95A60u, func_08B95A60, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D75028u, 0x08D75020u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D752FCu, 0x08CBF928u});
}

GT_FUNCTION(0x08B95FB4u, func_08B95FB4, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D75028u, 0x08D75020u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D752FCu, 0x08CBF928u});
}

GT_FUNCTION(0x08B96658u, func_08B96658, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D75068u, 0x08D75060u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D752B8u, 0x08CBF670u});
}

GT_FUNCTION(0x08B96D3Cu, func_08B96D3C, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D75078u, 0x08D75070u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D75380u, 0x08CBF9F0u});
}

GT_FUNCTION(0x08B981C8u, func_08B981C8, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D750B8u, 0x08D750B0u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D753D4u, 0x08CBFCD0u});
}

GT_FUNCTION(0x08BA5D8Cu, func_08BA5D8C, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D750D8u, 0x08D750D0u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D75DD4u, 0x08CC0FD8u});
}

GT_FUNCTION(0x08BA706Cu, func_08BA706C, Word, (Game &game)) {
    return guard_static_pair(game, {0x08D750E8u, 0x08D750E0u, 0x08D750F0u, 0x08D752A8u, 0x08CBF670u, 0x08D75E58u, 0x08CC1850u});
}

// Two guarded one-time initialisers: each tests a flag byte, calls 0x08B6441C when it is zero, and on success writes a 3-word record and calls 0x08B64494. Returns 0x08D772AC.
GT_FUNCTION(0x08C44A58u, func_08C44A58, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (sext(u8_at(game, 0x08D74FA8u), 8u) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
            if (sext(u8_at(game, 0x08D74FC8u), 8u) == 0u) {
                if (static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                    put(game, 0x08D7729Cu + 8u, 0x08CD7988u);
                    put(game, 0x08D7729Cu + 4u, 0x08D772A8u);
                    put(game, 0x08D7729Cu, 0u);
                    func_08B64494(game, 0x08D74FC8u);
                }
            }
            put(game, 0x08D772B8u, 0x08D7729Cu);
            func_08B64494(game, 0x08D74FA8u);
        }
    }
    if (sext(u8_at(game, 0x08D74FA0u), 8u) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
            put(game, 0x08D772ACu + 8u, 0x08CD7988u);
            put(game, 0x08D772ACu + 4u, 0x08D772B8u);
            put(game, 0x08D772ACu, 0u);
            func_08B64494(game, 0x08D74FA0u);
        }
    }
    return 0x08D772ACu;
}

} // namespace gt::game
