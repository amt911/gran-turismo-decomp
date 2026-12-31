// Functions that share the helpers of this file.
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct GuardedInit {
    u32 base;           // base constructor called with self (0 = none)
    u32 vtable;         // word stored at self
    u32 size;           // allocation size (a0 of the allocator)
    u32 inner;          // call on the block (or block + inner_adjust)
    u32 inner_adjust;
    u32 block_offset;   // the block is stored at self + block_offset, the slot at block_offset + 4
    u32 guard;
    u32 slot;
    u32 slot_vtable;
    bool zero_second;   // self + 4 is cleared before the allocation
};

u32 guarded_init(Game &game, u32 self, const GuardedInit &spec) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    if (spec.base != 0u) call_address(game, spec.base, {self});
    put(game, self, spec.vtable);
    if (spec.zero_second) put(game, self + 4u, 0u);
    const u32 block = static_cast<u32>(operator_new(game, spec.size));
    call_address(game, spec.inner, {block + spec.inner_adjust});
    put(game, self + spec.block_offset, block);
    if (s8_at(game, spec.guard) != 0) {
        result = spec.slot & 0xFFFF0000u;  // lui half of the slot address, left in v0
    } else if ((result = static_cast<u32>(cxa_guard_acquire(game, spec.guard))) != 0u) {
                 // lui + addiu leave the vtable in v0
        put(game, spec.slot, spec.slot_vtable);
        result = static_cast<u32>(cxa_guard_release(game, spec.guard));
    }
    put(game, self + spec.block_offset + 4u, spec.slot);
    return result;
}

struct SingletonSpec {
    u32 slot;
    u32 size;
    u32 inner;
    u32 assertion;
    u32 argument;
};

u32 singleton_join(Game &game, u32 self, const SingletonSpec &spec) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (word(game, spec.slot) == 0u) {
        const u32 block = allocate_memory(game, spec.size, 4u);
        call_address(game, spec.inner, {block});
        put(game, spec.slot, block);
        gt_core_object_retain(game, block);
        acquire_initialized_instance(game, address_of(local_0));
        const u32 created = local_0;
        if (created == 0u) gt_core_null_object_check(game);
        append_node_locked(game, created, spec.argument);
        gt_core_holder_destroy(game, &local_0);
    }
    put(game, frame.at(4u), word(game, spec.slot));
    return Holder_copy(game, self, frame.at(4u));
}

} // namespace

// 0x0881A504: guarded init, 0x39E4-byte block (its inner call takes block + 4), slot 0x08D75120.
GT_FUNCTION(0x0881A504u, func_0881A504, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mCalendar, 0x39E4u, 0x08B89CD4u, 4u, 0x14u, &g_calendar_is_ready, &g_calendar_methods, methods_08CBE310, false});
}

// 0x0883A194: guarded init, 0x20-byte block, slot 0x08D75178.
GT_FUNCTION(0x0883A194u, func_0883A194, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mRaceSpec, 0x20u, 0x08931B74u, 0u, 0x14u, &g_race_spec_is_ready, &g_race_spec_methods, methods_08CBEBA8, false});
}

// 0x08843180: guarded init, 8-byte block, slot 0x08D75188.
GT_FUNCTION(0x08843180u, func_08843180, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mReplayInfo, 8u, 0x0888EC10u, 0u, 0x14u, table_replay_info_is_ready, table_replay_info_instance, methods_08CBEBD8, false});
}

// 0x088443C8: guarded init, 0x88-byte block, slot 0x08D75198.
GT_FUNCTION(0x088443C8u, func_088443C8, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mRaceBuildParameter, 0x88u, 0x088D441Cu, 0u, 0x14u, &g_race_build_parameter_is_ready, &g_race_build_parameter_methods, methods_08CBEC08, false});
}

// 0x08845524: guarded init, 8-byte block, slot 0x08D751A8.
GT_FUNCTION(0x08845524u, func_08845524, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mGadgetCondition, 8u, 0x08893F7Cu, 0u, 0x14u, &g_gadget_condition_is_ready, &g_gadget_condition_methods, methods_08CBEC38, false});
}

// 0x088462C4: guarded init, 8-byte block, slot 0x08D751B8.
GT_FUNCTION(0x088462C4u, func_088462C4, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mGameCondition, 8u, 0x08894444u, 0u, 0x14u, &g_game_condition_is_ready, &g_game_condition_methods, methods_08CBED68, false});
}

// 0x08848C50: guarded init, 8-byte block, slot 0x08D751C8.
GT_FUNCTION(0x08848C50u, func_08848C50, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mRaceParameter, 8u, 0x088D65DCu, 0u, 0x14u, &g_race_parameter_is_ready, &g_race_parameter_methods, methods_08CBED98, false});
}

// 0x0884F50C: guarded init, 0x30-byte block, slot 0x08D751D8.
GT_FUNCTION(0x0884F50Cu, func_0884F50C, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mCarDriverParameter, 0x30u, 0x08897B8Cu, 0u, 0x14u, &g_car_driver_parameter_is_ready, &g_car_driver_parameter_methods, methods_08CBEDC8, false});
}

// 0x088745AC: guarded init on the 0x0887E1E0 base, 0x1C-byte block stored at +0xC, slot 0x08D753D0.
GT_FUNCTION(0x088745ACu, func_088745AC, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x0887E1E0u, methods_08CBFA98, 0x1Cu, 0x08874338u, 0u, 0xCu, &g_guarded_object_is_ready, &g_guarded_object_methods, methods_08CBFAC0, false});
}

// 0x088812F8: guarded init on the 0x0887E1E0 base, 0x40-byte block stored at +0xC, slot 0x08D75E20.
GT_FUNCTION(0x088812F8u, guarded_init_member_block, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x0887E1E0u, methods_08CC12A0, 0x40u, 0x088811F8u, 0u, 0xCu, table_member_block_is_ready, table_member_block_instance, methods_08CC1378, false});
}

// 0x088F2678: no base constructor; self + 4 cleared before the 0x9D0-byte block (stored at +8), slot 0x08D76010 at +0xC.
GT_FUNCTION(0x088F2678u, func_088F2678, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0u, methods_08CC3B48, 0x9D0u, 0x088F1BB8u, 0u, 8u, data_08D76008, data_guarded_target_handler, methods_08CC3B78, true});
}

// func_088F2678 with other constants:
GT_FUNCTION(0x088F2A48u, func_088F2A48, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0u, methods_08CC3BF8, 0x1C0u, 0x088F2C60u, 0u, 8u, data_guarded_object_guard, data_guarded_object_field, methods_08CC3C28, true});
}

// 0x089C9B84: get-or-create singleton at 0x08D76DA4 (0x80 bytes).
GT_FUNCTION(0x089C9B84u, join_manager_singleton, Word, (Game &game, u32 self)) {
    return singleton_join(game, self, SingletonSpec{table_manager_singleton, 0x80u, 0x089C99DCu, text_08CA6398, 0x08C01CE4u});
}

// 0x08A250A8: the guarded singleton at 0x08D77138 owning an 0x8C-byte block (0x08CD06F8 vtable at the object).
GT_FUNCTION(0x08A250A8u, init_guarded_singleton, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mEngineSound, 0x8Cu, 0x08A24D04u, 0u, 0x14u, table_engine_sound_is_ready, table_engine_sound_object, methods_08CD0DE8, false});
}

// 0x08A2DB78: guarded init, 0x28-byte block, slot 0x08D77150.
GT_FUNCTION(0x08A2DB78u, func_08A2DB78, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mPDINetworkUserId, 0x28u, 0x08B09F98u, 0u, 0x14u, &g_pdi_user_is_ready, table_pdi_network_user_id, methods_08CD1E00, false});
}

// 0x08A30968: get-or-create singleton at 0x08D77154 (0x14 bytes).
GT_FUNCTION(0x08A30968u, get_or_create_singleton, Word, (Game &game, u32 self)) {
    return singleton_join(game, self, SingletonSpec{&g_pdi_network_instance, 0x14u, 0x08A2DED0u, text_08CAC388, 0x08C1A988u});
}

// 0x08A36B8C: get-or-create singleton at 0x08D7715C (0x28 bytes).
GT_FUNCTION(0x08A36B8Cu, get_or_create_singleton_2, Word, (Game &game, u32 self)) {
    return singleton_join(game, self, SingletonSpec{table_shared_instance_singleton, 0x28u, 0x08A35594u, text_08CACEFC, 0x08C1B2BCu});
}

// 0x08A3E74C: guarded init, 0x1C-byte block, slot 0x08D77178.
GT_FUNCTION(0x08A3E74Cu, func_08A3E74C, Word, (Game &game, u32 self)) {
    return guarded_init(game, self, GuardedInit{0x08A76ACCu, methods_of_mGpb, 0x1Cu, 0x08B0B06Cu, 0u, 0x14u, &g_m_gpb_is_ready, &g_m_gpb_methods, methods_08CD1E80, false});
}

} // namespace gt::game
