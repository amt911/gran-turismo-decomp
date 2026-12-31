// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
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
    constexpr u32 kEmptyStreamText = &g_empty_string_sentinel;
    const u32 representation = data - 0xCu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) String_free_block(game, representation);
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
void apply_member_string_void(Game &game, u32 out, u32 source, u32 mode, u32 holder, const MemberString &p) {
    u32 answer = 0u;
    u32 vtable = 0u;
    Frame frame(game, 0x30u);
    if (p.gate_on_mode_one) {
        if (mode != 1u) return;
    } else if (static_cast<s32>(mode) <= 0) {
        return;
    }
    const u32 object_slot = frame.at(p.object_slot);
    const u32 string_slot = frame.at(4u);
    const u32 target_slot = frame.at(p.target_slot);
    call_address(game, p.fill_handle, {object_slot, source});
    const u32 object = word(game, object_slot);
    if (object == 0u) {
                          u32 message = p.null_object_message; gt_core_null_object_check(game);
                      }
    const u32 member = word(game, holder);
    if (member == 0u) {
                          u32 message = p.null_holder_message; gt_core_null_object_check(game);
                      }
    vtable = word(game, member);
    answer = word(game, vtable + 0xCu);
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
    GT_FRAME(0x10u);
    auto flag_clear = [&](u32 flag) { return s8_at(game, flag) == 0; };
    auto build_record = [&](u32 record, u32 vtable) {
        put(game, record + 8u, vtable);
        put(game, record + 4u, record + 0xCu);
        put(game, record, 0u);
    };
    if (flag_clear(p.first_flag)) {
        if (static_cast<u32>(cxa_guard_acquire(game, p.first_flag)) != 0u) {
            if (flag_clear(p.shared_flag)) {
                if (static_cast<u32>(cxa_guard_acquire(game, p.shared_flag)) != 0u) {
                    build_record(p.shared_record, p.shared_vtable);
                    cxa_guard_release(game, p.shared_flag);
                }
            }
            put(game, p.second_record + 0xCu, p.shared_record);
            cxa_guard_release(game, p.first_flag);
        }
    }
    if (flag_clear(p.second_flag)) {
        if (static_cast<u32>(cxa_guard_acquire(game, p.second_flag)) != 0u) {
            build_record(p.second_record, p.second_vtable);
            cxa_guard_release(game, p.second_flag);
        }
    }
    return p.second_record;
}

} // namespace

GT_FUNCTION(0x0897A7BCu, MUpdateContext_getGpbBinary, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    apply_member_string_void(game, out, a1, mode, holder, {false, 0x8u, 0xCu, 0x089C9C34u, text_08CA3268, text_08CA2F84, 0x089C66F4u});
}

GT_FUNCTION(0x089C7610u, MManager_getGpbBinary, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    apply_member_string_void(game, out, a1, mode, holder, {false, 0x8u, 0xCu, 0x089C5850u, text_08CA63A0, text_08CA6304, 0x089C66F4u});
}

GT_FUNCTION(0x08A41E4Cu, MDomNode_getFirstNode, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    apply_member_string_void(game, out, a1, mode, holder, {false, 0x8u, 0xCu, 0x08A40E90u, text_08CADBFC, text_08CADB98, 0x08A41348u});
}

// func_08B95FB4 with other constants:
GT_FUNCTION(0x08B95A60u, func_08B95A60, Word, (Game &game)) {
    return guard_static_pair(game, {data_08D75028, data_08D75020, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, data_08D752FC, data_08CBF928});
}

GT_FUNCTION(0x08B95FB4u, func_08B95FB4, Word, (Game &game)) {
    return guard_static_pair(game, {data_08D75028, data_08D75020, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, data_08D752FC, data_08CBF928});
}

GT_FUNCTION(0x08B96658u, func_08B96658, Word, (Game &game)) {
    return guard_static_pair(game, {&g_static_node_family_is_ready_b, &g_static_node_family_is_ready_a, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, &g_08D752B8, data_static_type_info_table});
}

GT_FUNCTION(0x08B96D3Cu, func_08B96D3C, Word, (Game &game)) {
    return guard_static_pair(game, {data_08D75078, data_08D75070, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, data_08D75380, data_08CBF9F0});
}

GT_FUNCTION(0x08B981C8u, func_08B981C8, Word, (Game &game)) {
    return guard_static_pair(game, {data_08D750B8, data_08D750B0, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, data_08D753D4, data_static_pair_descriptor});
}

GT_FUNCTION(0x08BA5D8Cu, initialize_static_pair, Word, (Game &game)) {
    return guard_static_pair(game, {data_08D750D8, data_08D750D0, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, data_08D75DD4, data_08CC0FD8});
}

GT_FUNCTION(0x08BA706Cu, initialize_static_pair_2, Word, (Game &game)) {
    return guard_static_pair(game, {data_08D750E8, data_08D750E0, &g_static_type_info_is_ready, &g_static_type_info_record, data_static_type_info_table, data_08D75E58, data_08CC1850});
}

// Two guarded one-time initialisers: each tests a flag byte, calls 0x08B6441C when it is zero, and on success writes a 3-word record and calls 0x08B64494. Returns 0x08D772AC.
GT_FUNCTION(0x08C44A58u, get_linked_type_info_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (sext(g_linked_type_info_is_ready_b->is_initialized, 8u) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_b))) != 0u) {
            if (sext(g_linked_type_info_is_ready_c->is_initialized, 8u) == 0u) {
                if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_c))) != 0u) {
                    g_08D772A4 = data_08CD7988;
                    g_08D772A0 = data_08D772A8;
                    g_linked_type_info_leaf = 0u;
                    cxa_guard_release(game, &g_linked_type_info_is_ready_c);
                }
            }
            g_linked_type_info_node = &g_linked_type_info_leaf;
            cxa_guard_release(game, &g_linked_type_info_is_ready_b);
        }
    }
    if (sext(g_linked_type_info_is_ready_a->is_initialized, 8u) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_type_info_is_ready_a))) != 0u) {
            g_08D772B4 = data_08CD7988;
            g_linked_type_info_head = &g_linked_type_info_node;
            g_08D772AC = 0u;
            cxa_guard_release(game, &g_linked_type_info_is_ready_a);
        }
    }
    return &g_08D772AC;
}

} // namespace gt::game
