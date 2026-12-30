// Threads, what they wait for (semaphores, flags, mutexes) and interrupts. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 register_sub_intr_handler = 0x08C7A7F8u;
inline constexpr u32 release_sub_intr_handler = 0x08C7A800u;
inline constexpr u32 enable_sub_intr = 0x08C7A808u;
inline constexpr u32 cpu_suspend_intr = 0x08C7A888u;
inline constexpr u32 try_lock_lw_mutex = 0x08C7A890u;
inline constexpr u32 unlock_lw_mutex = 0x08C7A898u;
inline constexpr u32 lock_lw_mutex_cb = 0x08C7A8A0u;
inline constexpr u32 cpu_resume_intr = 0x08C7A8A8u;
inline constexpr u32 lock_lw_mutex = 0x08C7A8B0u;
inline constexpr u32 create_fixed_pool = 0x08C7A980u;
inline constexpr u32 delay_thread = 0x08C7A988u;
inline constexpr u32 wakeup_thread = 0x08C7A990u;
inline constexpr u32 create_semaphore = 0x08C7A998u;
inline constexpr u32 set_event_flag = 0x08C7A9A0u;
inline constexpr u32 create_callback = 0x08C7A9A8u;
inline constexpr u32 change_current_thread_attr = 0x08C7A9B0u;
inline constexpr u32 delete_fixed_pool = 0x08C7A9B8u;
inline constexpr u32 delete_callback = 0x08C7A9C0u;
inline constexpr u32 delete_event_flag = 0x08C7A9C8u;
inline constexpr u32 start_thread = 0x08C7A9D0u;
inline constexpr u32 wait_thread_end = 0x08C7A9D8u;
inline constexpr u32 delete_semaphore = 0x08C7A9E0u;
inline constexpr u32 get_thread_id = 0x08C7A9E8u;
inline constexpr u32 check_callback = 0x08C7A9F0u;
inline constexpr u32 terminate_delete_thread = 0x08C7AA00u;
inline constexpr u32 signal_semaphore = 0x08C7AA08u;
inline constexpr u32 wait_event_flag = 0x08C7AA10u;
inline constexpr u32 create_thread = 0x08C7AA18u;
inline constexpr u32 wait_semaphore = 0x08C7AA20u;
inline constexpr u32 get_thread_stack_free_size = 0x08C7AA28u;
inline constexpr u32 create_event_flag = 0x08C7AA30u;
inline constexpr u32 delete_lw_mutex = 0x08C7AA38u;
inline constexpr u32 try_allocate_from_fixed_pool = 0x08C7AA40u;
inline constexpr u32 change_thread_priority = 0x08C7AA50u;
inline constexpr u32 resume_thread = 0x08C7AA58u;
inline constexpr u32 exit_delete_thread = 0x08C7AA68u;
inline constexpr u32 sleep_thread_cb = 0x08C7AA70u;
inline constexpr u32 refer_thread_status = 0x08C7AA80u;
inline constexpr u32 get_thread_current_priority = 0x08C7AA88u;
inline constexpr u32 suspend_thread = 0x08C7AA90u;
inline constexpr u32 sleep_thread = 0x08C7AA98u;
inline constexpr u32 delete_thread = 0x08C7AAA0u;
inline constexpr u32 exit_thread = 0x08C7AAA8u;
inline constexpr u32 create_lw_mutex = 0x08C7AAB0u;
inline constexpr u32 delete_mutex = 0x08C7AAB8u;
inline constexpr u32 unlock_mutex = 0x08C7AAC0u;
inline constexpr u32 lock_mutex = 0x08C7AAC8u;
inline constexpr u32 create_mutex = 0x08C7AAD0u;
}  // namespace stub

// sceKernelRegisterSubIntrHandler
inline s32 register_sub_intr_handler(Game &game, u32 interrupt, u32 slot, u32 handler, u32 argument) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::register_sub_intr_handler, &host::register_sub_intr_handler, interrupt, slot, handler,
        argument);
    return signed_of(call_address(game, stub::register_sub_intr_handler, {interrupt, slot, handler, argument}).v0);
}

// sceKernelReleaseSubIntrHandler
inline s32 release_sub_intr_handler(Game &game, u32 interrupt, u32 slot) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::release_sub_intr_handler, &host::release_sub_intr_handler, interrupt, slot);
    return signed_of(call_address(game, stub::release_sub_intr_handler, {interrupt, slot}).v0);
}

// sceKernelEnableSubIntr
inline s32 enable_sub_intr(Game &game, u32 interrupt, u32 slot) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::enable_sub_intr, &host::enable_sub_intr, interrupt, slot);
    return signed_of(call_address(game, stub::enable_sub_intr, {interrupt, slot}).v0);
}

// sceKernelCpuSuspendIntr
inline s32 cpu_suspend_intr(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::cpu_suspend_intr, &host::cpu_suspend_intr);
    return signed_of(call_address(game, stub::cpu_suspend_intr, {}).v0);
}

// sceKernelTryLockLwMutex
inline s32 try_lock_lw_mutex(Game &game, u32 mutex, s32 count) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::try_lock_lw_mutex, &host::try_lock_lw_mutex, mutex, count);
    return signed_of(call_address(game, stub::try_lock_lw_mutex, {mutex, static_cast<u32>(count)}).v0);
}

// sceKernelUnlockLwMutex
inline s32 unlock_lw_mutex(Game &game, u32 mutex, s32 count) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::unlock_lw_mutex, &host::unlock_lw_mutex, mutex, count);
    return signed_of(call_address(game, stub::unlock_lw_mutex, {mutex, static_cast<u32>(count)}).v0);
}

// sceKernelLockLwMutexCB
inline s32 lock_lw_mutex_cb(Game &game, u32 mutex, s32 count, u32 timeout) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::lock_lw_mutex_cb, &host::lock_lw_mutex_cb, mutex, count, timeout);
    return signed_of(call_address(game, stub::lock_lw_mutex_cb, {mutex, static_cast<u32>(count), timeout}).v0);
}

// sceKernelCpuResumeIntr
inline void cpu_resume_intr(Game &game, u32 state) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::cpu_resume_intr, &host::cpu_resume_intr, state);
    call_address(game, stub::cpu_resume_intr, {state});
}

// sceKernelLockLwMutex
inline s32 lock_lw_mutex(Game &game, u32 mutex, s32 count, u32 timeout) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::lock_lw_mutex, &host::lock_lw_mutex, mutex, count, timeout);
    return signed_of(call_address(game, stub::lock_lw_mutex, {mutex, static_cast<u32>(count), timeout}).v0);
}

// sceKernelCreateFpl
inline s32 create_fixed_pool(Game &game, u32 name, s32 partition, u32 attributes, u32 block_bytes, u32 blocks, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_fixed_pool, &host::create_fixed_pool, name, partition, attributes, block_bytes,
        blocks, options);
    return signed_of(call_address(game, stub::create_fixed_pool, {name, static_cast<u32>(partition), attributes, block_bytes, blocks, options}).v0);
}

// sceKernelDelayThread
inline s32 delay_thread(Game &game, u32 microseconds) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delay_thread, &host::delay_thread, microseconds);
    return signed_of(call_address(game, stub::delay_thread, {microseconds}).v0);
}

// sceKernelWakeupThread
inline s32 wakeup_thread(Game &game, s32 thread) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::wakeup_thread, &host::wakeup_thread, thread);
    return signed_of(call_address(game, stub::wakeup_thread, {static_cast<u32>(thread)}).v0);
}

// sceKernelCreateSema
inline s32 create_semaphore(Game &game, u32 name, u32 attributes, s32 count, s32 max_count, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_semaphore, &host::create_semaphore, name, attributes, count, max_count, options);
    return signed_of(call_address(game, stub::create_semaphore, {name, attributes, static_cast<u32>(count), static_cast<u32>(max_count), options}).v0);
}

// sceKernelSetEventFlag
inline s32 set_event_flag(Game &game, s32 flag, u32 bits) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::set_event_flag, &host::set_event_flag, flag, bits);
    return signed_of(call_address(game, stub::set_event_flag, {static_cast<u32>(flag), bits}).v0);
}

// sceKernelCreateCallback
inline s32 create_callback(Game &game, u32 name, u32 function, u32 argument) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_callback, &host::create_callback, name, function, argument);
    return signed_of(call_address(game, stub::create_callback, {name, function, argument}).v0);
}

// sceKernelChangeCurrentThreadAttr
inline s32 change_current_thread_attr(Game &game, u32 clear, u32 set) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::change_current_thread_attr, &host::change_current_thread_attr, clear, set);
    return signed_of(call_address(game, stub::change_current_thread_attr, {clear, set}).v0);
}

// sceKernelDeleteFpl
inline s32 delete_fixed_pool(Game &game, s32 pool) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_fixed_pool, &host::delete_fixed_pool, pool);
    return signed_of(call_address(game, stub::delete_fixed_pool, {static_cast<u32>(pool)}).v0);
}

// sceKernelDeleteCallback
inline s32 delete_callback(Game &game, s32 callback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_callback, &host::delete_callback, callback);
    return signed_of(call_address(game, stub::delete_callback, {static_cast<u32>(callback)}).v0);
}

// sceKernelDeleteEventFlag
inline s32 delete_event_flag(Game &game, s32 flag) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_event_flag, &host::delete_event_flag, flag);
    return signed_of(call_address(game, stub::delete_event_flag, {static_cast<u32>(flag)}).v0);
}

// sceKernelStartThread
inline s32 start_thread(Game &game, s32 thread, s32 argument_bytes, u32 argument) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::start_thread, &host::start_thread, thread, argument_bytes, argument);
    return signed_of(call_address(game, stub::start_thread, {static_cast<u32>(thread), static_cast<u32>(argument_bytes), argument}).v0);
}

// sceKernelWaitThreadEnd
inline s32 wait_thread_end(Game &game, s32 thread, u32 timeout) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::wait_thread_end, &host::wait_thread_end, thread, timeout);
    return signed_of(call_address(game, stub::wait_thread_end, {static_cast<u32>(thread), timeout}).v0);
}

// sceKernelDeleteSema
inline s32 delete_semaphore(Game &game, s32 semaphore) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_semaphore, &host::delete_semaphore, semaphore);
    return signed_of(call_address(game, stub::delete_semaphore, {static_cast<u32>(semaphore)}).v0);
}

// sceKernelGetThreadId
inline s32 get_thread_id(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_thread_id, &host::get_thread_id);
    return signed_of(call_address(game, stub::get_thread_id, {}).v0);
}

// sceKernelCheckCallback
inline s32 check_callback(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::check_callback, &host::check_callback);
    return signed_of(call_address(game, stub::check_callback, {}).v0);
}

// sceKernelTerminateDeleteThread
inline s32 terminate_delete_thread(Game &game, s32 thread) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::terminate_delete_thread, &host::terminate_delete_thread, thread);
    return signed_of(call_address(game, stub::terminate_delete_thread, {static_cast<u32>(thread)}).v0);
}

// sceKernelSignalSema
inline s32 signal_semaphore(Game &game, s32 semaphore, s32 count) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::signal_semaphore, &host::signal_semaphore, semaphore, count);
    return signed_of(call_address(game, stub::signal_semaphore, {static_cast<u32>(semaphore), static_cast<u32>(count)}).v0);
}

// sceKernelWaitEventFlag
inline s32 wait_event_flag(Game &game, s32 flag, u32 bits, u32 mode, u32 found, u32 timeout) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::wait_event_flag, &host::wait_event_flag, flag, bits, mode, found, timeout);
    return signed_of(call_address(game, stub::wait_event_flag, {static_cast<u32>(flag), bits, mode, found, timeout}).v0);
}

// sceKernelCreateThread
inline s32 create_thread(Game &game, u32 name, u32 entry, u32 priority, s32 stack_bytes, u32 attributes, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_thread, &host::create_thread, name, entry, priority, stack_bytes, attributes,
        options);
    return signed_of(call_address(game, stub::create_thread, {name, entry, priority, static_cast<u32>(stack_bytes), attributes, options}).v0);
}

// sceKernelWaitSema
inline s32 wait_semaphore(Game &game, s32 semaphore, s32 count, u32 timeout) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::wait_semaphore, &host::wait_semaphore, semaphore, count, timeout);
    return signed_of(call_address(game, stub::wait_semaphore, {static_cast<u32>(semaphore), static_cast<u32>(count), timeout}).v0);
}

// sceKernelGetThreadStackFreeSize
inline s32 get_thread_stack_free_size(Game &game, s32 thread) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_thread_stack_free_size, &host::get_thread_stack_free_size, thread);
    return signed_of(call_address(game, stub::get_thread_stack_free_size, {static_cast<u32>(thread)}).v0);
}

// sceKernelCreateEventFlag
inline s32 create_event_flag(Game &game, u32 name, u32 attributes, u32 bits, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_event_flag, &host::create_event_flag, name, attributes, bits, options);
    return signed_of(call_address(game, stub::create_event_flag, {name, attributes, bits, options}).v0);
}

// sceKernelDeleteLwMutex
inline s32 delete_lw_mutex(Game &game, u32 mutex) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_lw_mutex, &host::delete_lw_mutex, mutex);
    return signed_of(call_address(game, stub::delete_lw_mutex, {mutex}).v0);
}

// sceKernelTryAllocateFpl
inline s32 try_allocate_from_fixed_pool(Game &game, s32 pool, u32 block) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::try_allocate_from_fixed_pool, &host::try_allocate_from_fixed_pool, pool, block);
    return signed_of(call_address(game, stub::try_allocate_from_fixed_pool, {static_cast<u32>(pool), block}).v0);
}

// sceKernelChangeThreadPriority
inline s32 change_thread_priority(Game &game, s32 thread, s32 priority) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::change_thread_priority, &host::change_thread_priority, thread, priority);
    return signed_of(call_address(game, stub::change_thread_priority, {static_cast<u32>(thread), static_cast<u32>(priority)}).v0);
}

// sceKernelResumeThread
inline s32 resume_thread(Game &game, s32 thread) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::resume_thread, &host::resume_thread, thread);
    return signed_of(call_address(game, stub::resume_thread, {static_cast<u32>(thread)}).v0);
}

// sceKernelExitDeleteThread
inline s32 exit_delete_thread(Game &game, s32 status) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::exit_delete_thread, &host::exit_delete_thread, status);
    return signed_of(call_address(game, stub::exit_delete_thread, {static_cast<u32>(status)}).v0);
}

// sceKernelSleepThreadCB
inline s32 sleep_thread_cb(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sleep_thread_cb, &host::sleep_thread_cb);
    return signed_of(call_address(game, stub::sleep_thread_cb, {}).v0);
}

// sceKernelReferThreadStatus
inline s32 refer_thread_status(Game &game, u32 thread, u32 status) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::refer_thread_status, &host::refer_thread_status, thread, status);
    return signed_of(call_address(game, stub::refer_thread_status, {thread, status}).v0);
}

// sceKernelGetThreadCurrentPriority
inline s32 get_thread_current_priority(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_thread_current_priority, &host::get_thread_current_priority);
    return signed_of(call_address(game, stub::get_thread_current_priority, {}).v0);
}

// sceKernelSuspendThread
inline s32 suspend_thread(Game &game, s32 thread) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::suspend_thread, &host::suspend_thread, thread);
    return signed_of(call_address(game, stub::suspend_thread, {static_cast<u32>(thread)}).v0);
}

// sceKernelSleepThread
inline s32 sleep_thread(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sleep_thread, &host::sleep_thread);
    return signed_of(call_address(game, stub::sleep_thread, {}).v0);
}

// sceKernelDeleteThread
inline s32 delete_thread(Game &game, s32 thread) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_thread, &host::delete_thread, thread);
    return signed_of(call_address(game, stub::delete_thread, {static_cast<u32>(thread)}).v0);
}

// sceKernelExitThread
inline s32 exit_thread(Game &game, s32 status) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::exit_thread, &host::exit_thread, status);
    return signed_of(call_address(game, stub::exit_thread, {static_cast<u32>(status)}).v0);
}

// sceKernelCreateLwMutex
inline s32 create_lw_mutex(Game &game, u32 mutex, u32 name, u32 attributes, s32 count, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_lw_mutex, &host::create_lw_mutex, mutex, name, attributes, count, options);
    return signed_of(call_address(game, stub::create_lw_mutex, {mutex, name, attributes, static_cast<u32>(count), options}).v0);
}

// sceKernelDeleteMutex
inline s32 delete_mutex(Game &game, s32 mutex) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::delete_mutex, &host::delete_mutex, mutex);
    return signed_of(call_address(game, stub::delete_mutex, {static_cast<u32>(mutex)}).v0);
}

// sceKernelUnlockMutex
inline s32 unlock_mutex(Game &game, s32 mutex, s32 count) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::unlock_mutex, &host::unlock_mutex, mutex, count);
    return signed_of(call_address(game, stub::unlock_mutex, {static_cast<u32>(mutex), static_cast<u32>(count)}).v0);
}

// sceKernelLockMutex
inline s32 lock_mutex(Game &game, s32 mutex, s32 count, u32 timeout) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::lock_mutex, &host::lock_mutex, mutex, count, timeout);
    return signed_of(call_address(game, stub::lock_mutex, {static_cast<u32>(mutex), static_cast<u32>(count), timeout}).v0);
}

// sceKernelCreateMutex
inline s32 create_mutex(Game &game, u32 name, u32 attributes, s32 count, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::create_mutex, &host::create_mutex, name, attributes, count, options);
    return signed_of(call_address(game, stub::create_mutex, {name, attributes, static_cast<u32>(count), options}).v0);
}

}  // namespace gt::platform
