// The host's answers for who calls by library and number: the arguments come from the registers and the result goes back to them.
// Generated from config/platform.tsv (tools/host_names.py).
#include "platform/by_number.hpp"

#include "platform/answers.hpp"

namespace gt::host {
namespace {

using psprecomp::Runtime;
using Registers = psprecomp::AllegrexContext;

u32 word(const Registers &registers, unsigned first) { return registers.gpr[first]; }
s32 number(const Registers &registers, unsigned first) { return static_cast<s32>(registers.gpr[first]); }
[[maybe_unused]] u64 wide_bits(const Registers &registers, unsigned first) { return registers.gpr[first] | static_cast<u64>(registers.gpr[first + 1]) << 32; }
s64 wide(const Registers &registers, unsigned first) { return static_cast<s64>(wide_bits(registers, first)); }

// To who called. The recompiled code does it only when no other thread had the turn during the answer; else it would ask again.
void go_back(Registers &registers) { registers.pc = registers.gpr[31]; }

template <class T>
void give(Registers &registers, T result) {
    registers.set_gpr(2, static_cast<u32>(result));
    if constexpr (sizeof(T) == 8) registers.set_gpr(3, static_cast<u32>(static_cast<u64>(result) >> 32));
    go_back(registers);
}

}  // namespace

void register_by_number(Runtime &runtime) {
    runtime.register_hle("InterruptManager", 0xCA04A2B9u,  // sceKernelRegisterSubIntrHandler
        [](Runtime &, Registers &registers) {
            give(registers, host::register_sub_intr_handler(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("InterruptManager", 0xD61E6961u,  // sceKernelReleaseSubIntrHandler
        [](Runtime &, Registers &registers) { give(registers, host::release_sub_intr_handler(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("InterruptManager", 0xFB8E22ECu,  // sceKernelEnableSubIntr
        [](Runtime &, Registers &registers) { give(registers, host::enable_sub_intr(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("IoFileMgrForUser", 0x06A70004u,  // sceIoMkdir
        [](Runtime &, Registers &registers) { give(registers, host::mkdir(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("IoFileMgrForUser", 0x42EC03ACu,  // sceIoWrite
        [](Runtime &, Registers &registers) { give(registers, host::write(number(registers, 4), word(registers, 5), number(registers, 6))); });
    runtime.register_hle("IoFileMgrForUser", 0x54F5FB11u,  // sceIoDevctl
        [](Runtime &, Registers &registers) {
            give(registers, host::devctl(word(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7), word(registers, 8),
                number(registers, 9)));
        });
    runtime.register_hle("IoFileMgrForUser", 0x63632449u,  // sceIoIoctl
        [](Runtime &, Registers &registers) {
            give(registers, host::ioctl(number(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7), word(registers, 8),
                number(registers, 9)));
        });
    runtime.register_hle("IoFileMgrForUser", 0x6A638D83u,  // sceIoRead
        [](Runtime &, Registers &registers) { give(registers, host::read(number(registers, 4), word(registers, 5), number(registers, 6))); });
    runtime.register_hle("IoFileMgrForUser", 0x779103A0u,  // sceIoRename
        [](Runtime &, Registers &registers) { give(registers, host::rename(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("IoFileMgrForUser", 0x810C4BC3u,  // sceIoClose
        [](Runtime &, Registers &registers) { give(registers, host::close(number(registers, 4))); });
    runtime.register_hle("IoFileMgrForUser", 0xACE946E8u,  // sceIoGetstat
        [](Runtime &, Registers &registers) { give(registers, host::getstat(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("IoFileMgrForUser", 0xB29DDF9Cu,  // sceIoDopen
        [](Runtime &, Registers &registers) { give(registers, host::dopen(word(registers, 4))); });
    runtime.register_hle("IoFileMgrForUser", 0xE3EB004Cu,  // sceIoDread
        [](Runtime &, Registers &registers) { give(registers, host::dread(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("IoFileMgrForUser", 0xEB092469u,  // sceIoDclose
        [](Runtime &, Registers &registers) { give(registers, host::dclose(number(registers, 4))); });
    runtime.register_hle("IoFileMgrForUser", 0xF27A9C51u,  // sceIoRemove
        [](Runtime &, Registers &registers) { give(registers, host::remove(word(registers, 4))); });
    runtime.register_hle("IoFileMgrForUser", 0x109F50BCu,  // sceIoOpen
        [](Runtime &, Registers &registers) { give(registers, host::open(word(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("IoFileMgrForUser", 0x1117C65Fu,  // sceIoRmdir
        [](Runtime &, Registers &registers) { give(registers, host::rmdir(word(registers, 4))); });
    runtime.register_hle("IoFileMgrForUser", 0x27EB27B8u,  // sceIoLseek
        [](Runtime &, Registers &registers) { give(registers, host::lseek(number(registers, 4), wide(registers, 6), number(registers, 8))); });
    runtime.register_hle("Kernel_Library", 0x092968F4u,  // sceKernelCpuSuspendIntr
        [](Runtime &, Registers &registers) { give(registers, host::cpu_suspend_intr()); });
    runtime.register_hle("Kernel_Library", 0xDC692EE3u,  // sceKernelTryLockLwMutex
        [](Runtime &, Registers &registers) { give(registers, host::try_lock_lw_mutex(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("Kernel_Library", 0x15B6446Bu,  // sceKernelUnlockLwMutex
        [](Runtime &, Registers &registers) { give(registers, host::unlock_lw_mutex(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("Kernel_Library", 0x1FC64E09u,  // sceKernelLockLwMutexCB
        [](Runtime &, Registers &registers) { give(registers, host::lock_lw_mutex_cb(word(registers, 4), number(registers, 5), word(registers, 6))); });
    runtime.register_hle("Kernel_Library", 0x5F10D406u,  // sceKernelCpuResumeIntr
        [](Runtime &, Registers &registers) { host::cpu_resume_intr(word(registers, 4)); go_back(registers); });
    runtime.register_hle("Kernel_Library", 0xBEA46419u,  // sceKernelLockLwMutex
        [](Runtime &, Registers &registers) { give(registers, host::lock_lw_mutex(word(registers, 4), number(registers, 5), word(registers, 6))); });
    runtime.register_hle("LoadExecForUser", 0x05572A5Fu,  // sceKernelExitGame
        [](Runtime &, Registers &registers) { host::exit_game(); go_back(registers); });
    runtime.register_hle("LoadExecForUser", 0x4AC57943u,  // sceKernelRegisterExitCallback
        [](Runtime &, Registers &registers) { give(registers, host::register_exit_callback(number(registers, 4))); });
    runtime.register_hle("ModuleMgrForUser", 0x2E0911AAu,  // sceKernelUnloadModule
        [](Runtime &, Registers &registers) { give(registers, host::unload_module(word(registers, 4))); });
    runtime.register_hle("ModuleMgrForUser", 0xD1FF982Au,  // sceKernelStopModule
        [](Runtime &, Registers &registers) {
            give(registers, host::stop_module(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("ModuleMgrForUser", 0xD8B73127u,  // sceKernelGetModuleIdByAddress
        [](Runtime &, Registers &registers) { give(registers, host::get_module_id_by_address(word(registers, 4))); });
    runtime.register_hle("ModuleMgrForUser", 0xF0A26395u,  // sceKernelGetModuleId
        [](Runtime &, Registers &registers) { give(registers, host::get_module_id()); });
    runtime.register_hle("ModuleMgrForUser", 0x50F0C1ECu,  // sceKernelStartModule
        [](Runtime &, Registers &registers) {
            give(registers, host::start_module(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("ModuleMgrForUser", 0x644395E2u,  // sceKernelGetModuleIdList
        [](Runtime &, Registers &registers) { give(registers, host::get_module_id_list(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("ModuleMgrForUser", 0x748CBED9u,  // sceKernelQueryModuleInfo
        [](Runtime &, Registers &registers) { give(registers, host::query_module_info(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("ModuleMgrForUser", 0x977DE386u,  // sceKernelLoadModule
        [](Runtime &, Registers &registers) { give(registers, host::load_module(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("ModuleMgrForUser", 0x8F2DF740u,  // sceKernelStopUnloadSelfModuleWithStatus
        [](Runtime &, Registers &registers) {
            give(registers, host::stop_unload_self_module_with_status(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7),
                word(registers, 8)));
        });
    runtime.register_hle("StdioForUser", 0x172D316Eu,  // sceKernelStdin
        [](Runtime &, Registers &registers) { give(registers, host::standard_input()); });
    runtime.register_hle("StdioForUser", 0xA6BAB2E9u,  // sceKernelStdout
        [](Runtime &, Registers &registers) { give(registers, host::standard_output()); });
    runtime.register_hle("StdioForUser", 0xF78BA90Au,  // sceKernelStderr
        [](Runtime &, Registers &registers) { give(registers, host::standard_error()); });
    runtime.register_hle("SysMemUserForUser", 0xF919F628u,  // sceKernelTotalFreeMemSize
        [](Runtime &, Registers &registers) { give(registers, host::total_free_mem_size()); });
    runtime.register_hle("SysMemUserForUser", 0xFE707FDFu,  // SysMemUserForUser_FE707FDF
        [](Runtime &, Registers &registers) {
            give(registers, host::alloc_memory_block(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("SysMemUserForUser", 0x50F61D8Au,  // SysMemUserForUser_50F61D8A
        [](Runtime &, Registers &registers) { give(registers, host::free_memory_block(word(registers, 4))); });
    runtime.register_hle("SysMemUserForUser", 0x91DE343Cu,  // sceKernelSetCompiledSdkVersion500_505
        [](Runtime &, Registers &registers) { give(registers, host::set_compiled_sdk_version(number(registers, 4))); });
    runtime.register_hle("SysMemUserForUser", 0xA291F107u,  // sceKernelMaxFreeMemSize
        [](Runtime &, Registers &registers) { give(registers, host::max_free_mem_size()); });
    runtime.register_hle("SysMemUserForUser", 0xDB83A952u,  // SysMemUserForUser_DB83A952
        [](Runtime &, Registers &registers) { give(registers, host::get_memory_block_address(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("SysMemUserForUser", 0xF77D77CBu,  // sceKernelSetCompilerVersion
        [](Runtime &, Registers &registers) { give(registers, host::set_compiler_version(number(registers, 4))); });
    runtime.register_hle("SysMemUserForUser", 0x13A5ABEFu,  // sceKernelPrintf
        [](Runtime &, Registers &registers) { give(registers, host::print(word(registers, 4))); });
    runtime.register_hle("SysMemUserForUser", 0x237DBD4Fu,  // sceKernelAllocPartitionMemory
        [](Runtime &, Registers &registers) {
            give(registers, host::alloc_partition_memory(number(registers, 4), word(registers, 5), number(registers, 6), word(registers, 7), word(registers,
                8)));
        });
    runtime.register_hle("SysMemUserForUser", 0x9D9A5BA1u,  // sceKernelGetBlockHeadAddr
        [](Runtime &, Registers &registers) { give(registers, host::get_block_head_addr(number(registers, 4))); });
    runtime.register_hle("SysMemUserForUser", 0xB6D61D02u,  // sceKernelFreePartitionMemory
        [](Runtime &, Registers &registers) { give(registers, host::free_partition_memory(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xC07BB470u,  // sceKernelCreateFpl
        [](Runtime &, Registers &registers) {
            give(registers, host::create_fixed_pool(word(registers, 4), number(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8),
                word(registers, 9)));
        });
    runtime.register_hle("ThreadManForUser", 0xCEADEB47u,  // sceKernelDelayThread
        [](Runtime &, Registers &registers) { give(registers, host::delay_thread(word(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xD59EAD2Fu,  // sceKernelWakeupThread
        [](Runtime &, Registers &registers) { give(registers, host::wakeup_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xD6DA4BA1u,  // sceKernelCreateSema
        [](Runtime &, Registers &registers) {
            give(registers, host::create_semaphore(word(registers, 4), word(registers, 5), number(registers, 6), number(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("ThreadManForUser", 0x1FB15A32u,  // sceKernelSetEventFlag
        [](Runtime &, Registers &registers) { give(registers, host::set_event_flag(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0xE81CAF8Fu,  // sceKernelCreateCallback
        [](Runtime &, Registers &registers) { give(registers, host::create_callback(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("ThreadManForUser", 0xEA748E31u,  // sceKernelChangeCurrentThreadAttr
        [](Runtime &, Registers &registers) { give(registers, host::change_current_thread_attr(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0xED1410E0u,  // sceKernelDeleteFpl
        [](Runtime &, Registers &registers) { give(registers, host::delete_fixed_pool(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xEDBA5844u,  // sceKernelDeleteCallback
        [](Runtime &, Registers &registers) { give(registers, host::delete_callback(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xEF9E4C70u,  // sceKernelDeleteEventFlag
        [](Runtime &, Registers &registers) { give(registers, host::delete_event_flag(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xF475845Du,  // sceKernelStartThread
        [](Runtime &, Registers &registers) { give(registers, host::start_thread(number(registers, 4), number(registers, 5), word(registers, 6))); });
    runtime.register_hle("ThreadManForUser", 0x278C0DF5u,  // sceKernelWaitThreadEnd
        [](Runtime &, Registers &registers) { give(registers, host::wait_thread_end(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0x28B6489Cu,  // sceKernelDeleteSema
        [](Runtime &, Registers &registers) { give(registers, host::delete_semaphore(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x293B45B8u,  // sceKernelGetThreadId
        [](Runtime &, Registers &registers) { give(registers, host::get_thread_id()); });
    runtime.register_hle("ThreadManForUser", 0x349D6D6Cu,  // sceKernelCheckCallback
        [](Runtime &, Registers &registers) { give(registers, host::check_callback()); });
    runtime.register_hle("ThreadManForUser", 0x369ED59Du,  // sceKernelGetSystemTimeLow
        [](Runtime &, Registers &registers) { give(registers, host::get_system_time_low()); });
    runtime.register_hle("ThreadManForUser", 0x383F7BCCu,  // sceKernelTerminateDeleteThread
        [](Runtime &, Registers &registers) { give(registers, host::terminate_delete_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x3F53E640u,  // sceKernelSignalSema
        [](Runtime &, Registers &registers) { give(registers, host::signal_semaphore(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0x402FCF22u,  // sceKernelWaitEventFlag
        [](Runtime &, Registers &registers) {
            give(registers, host::wait_event_flag(number(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("ThreadManForUser", 0x446D8DE6u,  // sceKernelCreateThread
        [](Runtime &, Registers &registers) {
            give(registers, host::create_thread(word(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7), word(registers, 8),
                word(registers, 9)));
        });
    runtime.register_hle("ThreadManForUser", 0x4E3A1105u,  // sceKernelWaitSema
        [](Runtime &, Registers &registers) { give(registers, host::wait_semaphore(number(registers, 4), number(registers, 5), word(registers, 6))); });
    runtime.register_hle("ThreadManForUser", 0x52089CA1u,  // sceKernelGetThreadStackFreeSize
        [](Runtime &, Registers &registers) { give(registers, host::get_thread_stack_free_size(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x55C20A00u,  // sceKernelCreateEventFlag
        [](Runtime &, Registers &registers) {
            give(registers, host::create_event_flag(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("ThreadManForUser", 0x60107536u,  // sceKernelDeleteLwMutex
        [](Runtime &, Registers &registers) { give(registers, host::delete_lw_mutex(word(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x623AE665u,  // sceKernelTryAllocateFpl
        [](Runtime &, Registers &registers) { give(registers, host::try_allocate_from_fixed_pool(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0x6652B8CAu,  // sceKernelSetAlarm
        [](Runtime &, Registers &registers) { give(registers, host::set_alarm(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("ThreadManForUser", 0x71BC9871u,  // sceKernelChangeThreadPriority
        [](Runtime &, Registers &registers) { give(registers, host::change_thread_priority(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0x75156E8Fu,  // sceKernelResumeThread
        [](Runtime &, Registers &registers) { give(registers, host::resume_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x7E65B999u,  // sceKernelCancelAlarm
        [](Runtime &, Registers &registers) { give(registers, host::cancel_alarm(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x809CE29Bu,  // sceKernelExitDeleteThread
        [](Runtime &, Registers &registers) { give(registers, host::exit_delete_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x82826F70u,  // sceKernelSleepThreadCB
        [](Runtime &, Registers &registers) { give(registers, host::sleep_thread_cb()); });
    runtime.register_hle("ThreadManForUser", 0x82BC5777u,  // sceKernelGetSystemTimeWide
        [](Runtime &, Registers &registers) { give(registers, host::get_system_time_wide()); });
    runtime.register_hle("ThreadManForUser", 0x17C1684Eu,  // sceKernelReferThreadStatus
        [](Runtime &, Registers &registers) { give(registers, host::refer_thread_status(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0x94AA61EEu,  // sceKernelGetThreadCurrentPriority
        [](Runtime &, Registers &registers) { give(registers, host::get_thread_current_priority()); });
    runtime.register_hle("ThreadManForUser", 0x9944F31Fu,  // sceKernelSuspendThread
        [](Runtime &, Registers &registers) { give(registers, host::suspend_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x9ACE131Eu,  // sceKernelSleepThread
        [](Runtime &, Registers &registers) { give(registers, host::sleep_thread()); });
    runtime.register_hle("ThreadManForUser", 0x9FA03CD3u,  // sceKernelDeleteThread
        [](Runtime &, Registers &registers) { give(registers, host::delete_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0xAA73C935u,  // sceKernelExitThread
        [](Runtime &, Registers &registers) { give(registers, host::exit_thread(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x19CFF145u,  // sceKernelCreateLwMutex
        [](Runtime &, Registers &registers) {
            give(registers, host::create_lw_mutex(word(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("ThreadManForUser", 0xF8170FBEu,  // sceKernelDeleteMutex
        [](Runtime &, Registers &registers) { give(registers, host::delete_mutex(number(registers, 4))); });
    runtime.register_hle("ThreadManForUser", 0x6B30100Fu,  // sceKernelUnlockMutex
        [](Runtime &, Registers &registers) { give(registers, host::unlock_mutex(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("ThreadManForUser", 0xB011B11Fu,  // sceKernelLockMutex
        [](Runtime &, Registers &registers) { give(registers, host::lock_mutex(number(registers, 4), number(registers, 5), word(registers, 6))); });
    runtime.register_hle("ThreadManForUser", 0xB7D098C6u,  // sceKernelCreateMutex
        [](Runtime &, Registers &registers) {
            give(registers, host::create_mutex(word(registers, 4), word(registers, 5), number(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("UtilsForUser", 0x79D1C3FAu,  // sceKernelDcacheWritebackAll
        [](Runtime &, Registers &registers) { host::dcache_writeback_all(); go_back(registers); });
    runtime.register_hle("UtilsForUser", 0xB435DEC5u,  // sceKernelDcacheWritebackInvalidateAll
        [](Runtime &, Registers &registers) { host::dcache_writeback_invalidate_all(); go_back(registers); });
    runtime.register_hle("UtilsForUser", 0xBFA98062u,  // sceKernelDcacheInvalidateRange
        [](Runtime &, Registers &registers) { host::dcache_invalidate_range(word(registers, 4), word(registers, 5)); go_back(registers); });
    runtime.register_hle("UtilsForUser", 0x34B9FA9Eu,  // sceKernelDcacheWritebackInvalidateRange
        [](Runtime &, Registers &registers) { host::dcache_writeback_invalidate_range(word(registers, 4), word(registers, 5)); go_back(registers); });
    runtime.register_hle("UtilsForUser", 0x3EE30821u,  // sceKernelDcacheWritebackRange
        [](Runtime &, Registers &registers) { host::dcache_writeback_range(word(registers, 4), word(registers, 5)); go_back(registers); });
    runtime.register_hle("UtilsForUser", 0x71EC4271u,  // sceKernelLibcGettimeofday
        [](Runtime &, Registers &registers) { give(registers, host::libc_gettimeofday(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("UtilsForUser", 0x91E4F6A7u,  // sceKernelLibcClock
        [](Runtime &, Registers &registers) { give(registers, host::libc_clock()); });
    runtime.register_hle("UtilsForUser", 0x27CC57F0u,  // sceKernelLibcTime
        [](Runtime &, Registers &registers) { give(registers, host::libc_time(word(registers, 4))); });
    runtime.register_hle("sceAtrac3plus", 0x0E2A73ABu,  // sceAtracSetData
        [](Runtime &, Registers &registers) { give(registers, host::atrac_set_data(number(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceAtrac3plus", 0x132F1ECAu,  // sceAtracReinit
        [](Runtime &, Registers &registers) { give(registers, host::atrac_reinit(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0x36FAABFBu,  // sceAtracGetNextSample
        [](Runtime &, Registers &registers) { give(registers, host::atrac_get_next_sample(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0x5D268707u,  // sceAtracGetStreamDataInfo
        [](Runtime &, Registers &registers) {
            give(registers, host::atrac_get_stream_data_info(number(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceAtrac3plus", 0x61EB33F5u,  // sceAtracReleaseAtracID
        [](Runtime &, Registers &registers) { give(registers, host::atrac_release_atrac_id(number(registers, 4))); });
    runtime.register_hle("sceAtrac3plus", 0x6A8C3CD5u,  // sceAtracDecodeData
        [](Runtime &, Registers &registers) {
            give(registers, host::atrac_decode_data(number(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("sceAtrac3plus", 0x780F88D1u,  // sceAtracGetAtracID
        [](Runtime &, Registers &registers) { give(registers, host::atrac_get_atrac_id(word(registers, 4))); });
    runtime.register_hle("sceAtrac3plus", 0x7A20E7AFu,  // sceAtracSetDataAndGetID
        [](Runtime &, Registers &registers) { give(registers, host::atrac_set_data_and_get_id(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0x7DB31251u,  // sceAtracAddStreamData
        [](Runtime &, Registers &registers) { give(registers, host::atrac_add_stream_data(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0x868120B5u,  // sceAtracSetLoopNum
        [](Runtime &, Registers &registers) { give(registers, host::atrac_set_loop_num(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0x9AE849A7u,  // sceAtracGetRemainFrame
        [](Runtime &, Registers &registers) { give(registers, host::atrac_get_remain_frame(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0xA2BBA8BEu,  // sceAtracGetSoundSample
        [](Runtime &, Registers &registers) {
            give(registers, host::atrac_get_sound_sample(number(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceAtrac3plus", 0xD6A5F2F7u,  // sceAtracGetMaxSample
        [](Runtime &, Registers &registers) { give(registers, host::atrac_get_max_sample(number(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceAtrac3plus", 0xECA32A99u,  // sceAtracIsSecondBufferNeeded
        [](Runtime &, Registers &registers) { give(registers, host::atrac_is_second_buffer_needed(number(registers, 4))); });
    runtime.register_hle("sceAudio", 0x01562BA3u,  // sceAudioOutput2Reserve
        [](Runtime &, Registers &registers) { give(registers, host::audio_output2_reserve(number(registers, 4))); });
    runtime.register_hle("sceAudio", 0x2D53F36Eu,  // sceAudioOutput2OutputBlocking
        [](Runtime &, Registers &registers) { give(registers, host::audio_output2_output_blocking(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceAudio", 0x43196845u,  // sceAudioOutput2Release
        [](Runtime &, Registers &registers) { give(registers, host::audio_output2_release()); });
    runtime.register_hle("sceAudio", 0x136CAF51u,  // sceAudioOutputBlocking
        [](Runtime &, Registers &registers) { give(registers, host::audio_output_blocking(number(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceAudio", 0x13F592BCu,  // sceAudioOutputPannedBlocking
        [](Runtime &, Registers &registers) {
            give(registers, host::audio_output_panned_blocking(number(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceAudio", 0x5EC81C55u,  // sceAudioChReserve
        [](Runtime &, Registers &registers) { give(registers, host::audio_ch_reserve(number(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceAudio", 0x6FC46853u,  // sceAudioChRelease
        [](Runtime &, Registers &registers) { give(registers, host::audio_ch_release(number(registers, 4))); });
    runtime.register_hle("sceAudio", 0x95FD0C2Du,  // sceAudioChangeChannelConfig
        [](Runtime &, Registers &registers) { give(registers, host::audio_change_channel_config(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceAudio", 0xB011922Fu,  // sceAudioGetChannelRestLength
        [](Runtime &, Registers &registers) { give(registers, host::audio_get_channel_rest_length(number(registers, 4))); });
    runtime.register_hle("sceAudio", 0xB7E1D8E7u,  // sceAudioChangeChannelVolume
        [](Runtime &, Registers &registers) {
            give(registers, host::audio_change_channel_volume(number(registers, 4), word(registers, 5), word(registers, 6)));
        });
    runtime.register_hle("sceAudio", 0xCB2E439Eu,  // sceAudioSetChannelDataLen
        [](Runtime &, Registers &registers) { give(registers, host::audio_set_channel_data_len(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceAudio", 0xE2D56B2Du,  // sceAudioOutputPanned
        [](Runtime &, Registers &registers) {
            give(registers, host::audio_output_panned(number(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceCtrl", 0x1F4011E6u,  // sceCtrlSetSamplingMode
        [](Runtime &, Registers &registers) { give(registers, host::ctrl_set_sampling_mode(word(registers, 4))); });
    runtime.register_hle("sceCtrl", 0x1F803938u,  // sceCtrlReadBufferPositive
        [](Runtime &, Registers &registers) { give(registers, host::ctrl_read_buffer_positive(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceCtrl", 0x6A2774F3u,  // sceCtrlSetSamplingCycle
        [](Runtime &, Registers &registers) { give(registers, host::ctrl_set_sampling_cycle(word(registers, 4))); });
    runtime.register_hle("sceDisplay", 0x0E20F177u,  // sceDisplaySetMode
        [](Runtime &, Registers &registers) { give(registers, host::display_set_mode(number(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceDisplay", 0x289D82FEu,  // sceDisplaySetFrameBuf
        [](Runtime &, Registers &registers) {
            give(registers, host::display_set_frame_buf(word(registers, 4), number(registers, 5), number(registers, 6), number(registers, 7)));
        });
    runtime.register_hle("sceDisplay", 0x36CDFADEu,  // sceDisplayWaitVblank
        [](Runtime &, Registers &registers) { give(registers, host::display_wait_vblank()); });
    runtime.register_hle("sceDisplay", 0x46F186C3u,  // sceDisplayWaitVblankStartCB
        [](Runtime &, Registers &registers) { give(registers, host::display_wait_vblank_start_cb()); });
    runtime.register_hle("sceGe_user", 0x03444EB4u,  // sceGeListSync
        [](Runtime &, Registers &registers) { give(registers, host::ge_list_sync(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceGe_user", 0x05DB22CEu,  // sceGeUnsetCallback
        [](Runtime &, Registers &registers) { give(registers, host::ge_unset_callback(word(registers, 4))); });
    runtime.register_hle("sceGe_user", 0x1F6752ADu,  // sceGeEdramGetSize
        [](Runtime &, Registers &registers) { give(registers, host::ge_edram_get_size()); });
    runtime.register_hle("sceGe_user", 0xA4FC06A4u,  // sceGeSetCallback
        [](Runtime &, Registers &registers) { give(registers, host::ge_set_callback(word(registers, 4))); });
    runtime.register_hle("sceGe_user", 0xAB49E76Au,  // sceGeListEnQueue
        [](Runtime &, Registers &registers) {
            give(registers, host::ge_list_enqueue(word(registers, 4), word(registers, 5), number(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceGe_user", 0xB287BD61u,  // sceGeDrawSync
        [](Runtime &, Registers &registers) { give(registers, host::ge_draw_sync(word(registers, 4))); });
    runtime.register_hle("sceGe_user", 0xE47E40E4u,  // sceGeEdramGetAddr
        [](Runtime &, Registers &registers) { give(registers, host::ge_edram_get_addr()); });
    runtime.register_hle("sceHprm", 0x7E69EDA4u,  // sceHprmIsHeadphoneExist
        [](Runtime &, Registers &registers) { give(registers, host::hprm_is_headphone_exist()); });
    runtime.register_hle("sceImpose", 0x36AA6E91u,  // sceImposeSetLanguageMode
        [](Runtime &, Registers &registers) { give(registers, host::impose_set_language_mode(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceLibFont", 0x02D7F94Bu,  // sceFontFlush
        [](Runtime &, Registers &registers) { give(registers, host::font_flush(word(registers, 4))); });
    runtime.register_hle("sceLibFont", 0x099EF33Cu,  // sceFontFindOptimumFont
        [](Runtime &, Registers &registers) { give(registers, host::font_find_optimum_font(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceLibFont", 0x0DA7535Eu,  // sceFontGetFontInfo
        [](Runtime &, Registers &registers) { give(registers, host::font_get_font_info(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceLibFont", 0x3AEA8CB6u,  // sceFontClose
        [](Runtime &, Registers &registers) { give(registers, host::font_close(word(registers, 4))); });
    runtime.register_hle("sceLibFont", 0x574B6FBCu,  // sceFontDoneLib
        [](Runtime &, Registers &registers) { give(registers, host::font_done_lib(word(registers, 4))); });
    runtime.register_hle("sceLibFont", 0x57FCB733u,  // sceFontOpenUserFile
        [](Runtime &, Registers &registers) {
            give(registers, host::font_open_user_file(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceLibFont", 0x67F17ED7u,  // sceFontNewLib
        [](Runtime &, Registers &registers) { give(registers, host::font_new_lib(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceLibFont", 0xA834319Du,  // sceFontOpen
        [](Runtime &, Registers &registers) {
            give(registers, host::font_open(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceLibFont", 0xCA1E6945u,  // sceFontGetCharGlyphImage_Clip
        [](Runtime &, Registers &registers) {
            give(registers, host::font_get_char_glyph_image_clip(word(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7),
                number(registers, 8), number(registers, 9), number(registers, 10)));
        });
    runtime.register_hle("sceLibFont", 0xDCC80C2Fu,  // sceFontGetCharInfo
        [](Runtime &, Registers &registers) { give(registers, host::font_get_char_info(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceLibFont", 0xEE232411u,  // sceFontSetAltCharacterCode
        [](Runtime &, Registers &registers) { give(registers, host::font_set_alt_character_code(word(registers, 4), word(registers, 5))); });
    // sceMp3ReserveMp3Handle: this host does not have it (absent_answers.cpp)
    // sceMp3NotifyAddStreamData: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceMp3", 0x35750070u,  // sceMp3InitResource
        [](Runtime &, Registers &registers) { give(registers, host::mp3_init_resource()); });
    // sceMp3TermResource: this host does not have it (absent_answers.cpp)
    // sceMp3SetLoopNum: this host does not have it (absent_answers.cpp)
    // sceMp3Init: this host does not have it (absent_answers.cpp)
    // sceMp3GetMaxOutputSample: this host does not have it (absent_answers.cpp)
    // sceMp3GetSamplingRate: this host does not have it (absent_answers.cpp)
    // sceMp3GetInfoToAddStreamData: this host does not have it (absent_answers.cpp)
    // sceMp3Decode: this host does not have it (absent_answers.cpp)
    // sceMp3CheckStreamDataNeeded: this host does not have it (absent_answers.cpp)
    // sceMp3ReleaseMp3Handle: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceMpeg", 0x0E3C2E9Du,  // sceMpegAvcDecode
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_avc_decode(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("sceMpeg", 0x13407F13u,  // sceMpegRingbufferDestruct
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_ringbuffer_destruct(word(registers, 4))); });
    runtime.register_hle("sceMpeg", 0x167AFD9Eu,  // sceMpegInitAu
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_init_au(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceMpeg", 0x21FF80E4u,  // sceMpegQueryStreamOffset
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_query_stream_offset(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceMpeg", 0x37295ED8u,  // sceMpegRingbufferConstruct
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_ringbuffer_construct(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers,
                8), word(registers, 9)));
        });
    runtime.register_hle("sceMpeg", 0x42560F23u,  // sceMpegRegistStream
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_register_stream(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceMpeg", 0x4571CC64u,  // sceMpegAvcDecodeFlush
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_avc_decode_flush(word(registers, 4))); });
    runtime.register_hle("sceMpeg", 0x591A4AA2u,  // sceMpegUnRegistStream
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_unregister_stream(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceMpeg", 0x606A4649u,  // sceMpegDelete
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_delete(word(registers, 4))); });
    runtime.register_hle("sceMpeg", 0x611E9E11u,  // sceMpegQueryStreamSize
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_query_stream_size(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceMpeg", 0x682A619Bu,  // sceMpegInit
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_init()); });
    runtime.register_hle("sceMpeg", 0x800C44DFu,  // sceMpegAtracDecode
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_atrac_decode(word(registers, 4), word(registers, 5), word(registers, 6), number(registers, 7)));
        });
    runtime.register_hle("sceMpeg", 0x874624D6u,  // sceMpegFinish
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_finish()); });
    runtime.register_hle("sceMpeg", 0x8C1E027Du,  // sceMpegGetPcmAu
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_get_pcm_au(word(registers, 4), number(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceMpeg", 0xA11C7026u,  // sceMpegAvcDecodeMode
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_avc_decode_mode(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceMpeg", 0xA780CF7Eu,  // sceMpegMallocAvcEsBuf
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_malloc_avc_es_buf(word(registers, 4))); });
    runtime.register_hle("sceMpeg", 0xB240A59Eu,  // sceMpegRingbufferPut
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_ringbuffer_put(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceMpeg", 0xB5F6DC87u,  // sceMpegRingbufferAvailableSize
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_ringbuffer_available_size(word(registers, 4))); });
    runtime.register_hle("sceMpeg", 0xC02CF6B5u,  // sceMpegQueryPcmEsSize
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_query_pcm_es_size(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceMpeg", 0xC132E22Fu,  // sceMpegQueryMemSize
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_query_mem_size(number(registers, 4))); });
    runtime.register_hle("sceMpeg", 0xCEB870B1u,  // sceMpegFreeAvcEsBuf
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_free_avc_es_buf(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceMpeg", 0xD7A29F46u,  // sceMpegRingbufferQueryMemSize
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_ringbuffer_query_mem_size(number(registers, 4))); });
    runtime.register_hle("sceMpeg", 0xD8C5F121u,  // sceMpegCreate
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_create(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8),
                word(registers, 9), word(registers, 10)));
        });
    runtime.register_hle("sceMpeg", 0xE1CE83A7u,  // sceMpegGetAtracAu
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_get_atrac_au(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    runtime.register_hle("sceMpeg", 0xF8DCB679u,  // sceMpegQueryAtracEsSize
        [](Runtime &, Registers &registers) { give(registers, host::mpeg_query_atrac_es_size(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceMpeg", 0xFE246728u,  // sceMpegGetAvcAu
        [](Runtime &, Registers &registers) {
            give(registers, host::mpeg_get_avc_au(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7)));
        });
    // sceNetTerm: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceNet", 0x39AF39A6u,  // sceNetInit
        [](Runtime &, Registers &registers) {
            give(registers, host::net_init(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    // sceNetAdhocPtpClose: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPtpSend: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPdpCreate: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPollSocket: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPdpDelete: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPtpOpen: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPtpRecv: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPtpAccept: this host does not have it (absent_answers.cpp)
    // sceNetAdhocTerm: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPdpSend: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPdpRecv: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPtpListen: this host does not have it (absent_answers.cpp)
    // sceNetAdhocInit: this host does not have it (absent_answers.cpp)
    // sceNetAdhocPtpConnect: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingInit: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingStop: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingSelectTarget: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingTerm: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingCancelTargetWithOpt: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingStart: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingGetMembers: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingCreate: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingCancelTarget: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingDelete: this host does not have it (absent_answers.cpp)
    // sceNetAdhocMatchingSendData: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlScan: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlAddHandler: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlDisconnect: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlJoin: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlDelHandler: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlGetState: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlGetScanInfo: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlGetNameByAddr: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlTerm: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlGetParameter: this host does not have it (absent_answers.cpp)
    // sceNetAdhocctlInit: this host does not have it (absent_answers.cpp)
    // sceNetApctlGetInfo: this host does not have it (absent_answers.cpp)
    // sceNetApctlDelHandler: this host does not have it (absent_answers.cpp)
    // sceNetApctlGetState: this host does not have it (absent_answers.cpp)
    // sceNetApctlAddHandler: this host does not have it (absent_answers.cpp)
    // sceNetApctlTerm: this host does not have it (absent_answers.cpp)
    // sceNetApctlInit: this host does not have it (absent_answers.cpp)
    // sceNetInetInit: this host does not have it (absent_answers.cpp)
    // sceNetInetTerm: this host does not have it (absent_answers.cpp)
    runtime.register_hle("scePower", 0x04B7766Eu,  // scePowerRegisterCallback
        [](Runtime &, Registers &registers) { give(registers, host::power_register_callback(number(registers, 4), number(registers, 5))); });
    runtime.register_hle("scePower", 0xDFA8BAF8u,  // scePowerUnregisterCallback
        [](Runtime &, Registers &registers) { give(registers, host::power_unregister_callback(number(registers, 4))); });
    runtime.register_hle("scePower", 0xEBD177D6u,  // scePowerSetClockFrequency350
        [](Runtime &, Registers &registers) { give(registers, host::power_set_clock_frequency(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("scePower", 0xFDB5BFE9u,  // scePowerGetCpuClockFrequencyInt
        [](Runtime &, Registers &registers) { give(registers, host::power_get_cpu_clock_frequency_int()); });
    runtime.register_hle("scePsmf", 0x0BA514E5u,  // scePsmfGetVideoInfo
        [](Runtime &, Registers &registers) { give(registers, host::psmf_get_video_info(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("scePsmf", 0x2673646Bu,  // scePsmfVerifyPsmf
        [](Runtime &, Registers &registers) { give(registers, host::psmf_verify_psmf(word(registers, 4))); });
    runtime.register_hle("scePsmf", 0x4BC9BDE0u,  // scePsmfSpecifyStream
        [](Runtime &, Registers &registers) { give(registers, host::psmf_specify_stream(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("scePsmf", 0x5B70FCC1u,  // scePsmfQueryStreamOffset
        [](Runtime &, Registers &registers) { give(registers, host::psmf_query_stream_offset(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("scePsmf", 0x68D42328u,  // scePsmfGetNumberOfSpecificStreams
        [](Runtime &, Registers &registers) { give(registers, host::psmf_get_number_of_specific_streams(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("scePsmf", 0x76D3AEBAu,  // scePsmfGetPresentationStartTime
        [](Runtime &, Registers &registers) { give(registers, host::psmf_get_presentation_start_time(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("scePsmf", 0x7C0E7AC3u,  // scePsmfGetEPWithTimestamp
        [](Runtime &, Registers &registers) { give(registers, host::psmf_get_ep_with_timestamp(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("scePsmf", 0x9553CC91u,  // scePsmfQueryStreamSize
        [](Runtime &, Registers &registers) { give(registers, host::psmf_query_stream_size(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("scePsmf", 0x971A3A90u,  // scePsmfCheckEPmap
        [](Runtime &, Registers &registers) { give(registers, host::psmf_check_ep_map(word(registers, 4))); });
    runtime.register_hle("scePsmf", 0xBD8AE0D8u,  // scePsmfGetPresentationEndTime
        [](Runtime &, Registers &registers) { give(registers, host::psmf_get_presentation_end_time(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("scePsmf", 0xC22C8327u,  // scePsmfSetPsmf
        [](Runtime &, Registers &registers) { give(registers, host::psmf_set_psmf(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("scePsmf", 0xC7DB3A5Bu,  // scePsmfGetCurrentStreamType
        [](Runtime &, Registers &registers) {
            give(registers, host::psmf_get_current_stream_type(word(registers, 4), word(registers, 5), word(registers, 6)));
        });
    runtime.register_hle("scePsmf", 0xE1283895u,  // scePsmfGetPsmfVersion
        [](Runtime &, Registers &registers) { give(registers, host::psmf_get_psmf_version(word(registers, 4))); });
    // sceNpDrmEdataSetupKey: this host does not have it (absent_answers.cpp)
    runtime.register_hle("scePspNpDrm_user", 0xA1336091u,  // sceNpDrmSetLicenseeKey
        [](Runtime &, Registers &registers) { give(registers, host::np_drm_set_licensee_key(word(registers, 4))); });
    runtime.register_hle("sceRtc", 0x011F03C1u,  // sceRtcGetAccumulativeTime
        [](Runtime &, Registers &registers) { give(registers, host::rtc_get_accumulative_time()); });
    runtime.register_hle("sceRtc", 0x34885E0Du,  // sceRtcConvertUtcToLocalTime
        [](Runtime &, Registers &registers) { give(registers, host::rtc_convert_utc_to_local_time(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceRtc", 0x3F7AD767u,  // sceRtcGetCurrentTick
        [](Runtime &, Registers &registers) { give(registers, host::rtc_get_current_tick(word(registers, 4))); });
    runtime.register_hle("sceRtc", 0x7ED29E40u,  // sceRtcSetTick
        [](Runtime &, Registers &registers) { give(registers, host::rtc_set_tick(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceRtc", 0xE7C27D1Bu,  // sceRtcGetCurrentClockLocalTime
        [](Runtime &, Registers &registers) { give(registers, host::rtc_get_current_clock_local_time(word(registers, 4))); });
    runtime.register_hle("sceSasCore", 0x019B25EBu,  // __sceSasSetADSR
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_set_adsr(word(registers, 4), number(registers, 5), number(registers, 6), number(registers, 7), number(registers, 8),
                number(registers, 9), number(registers, 10)));
        });
    // __sceSasGetAllEnvelopeHeights: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceSasCore", 0x267A6DD2u,  // __sceSasRevParam
        [](Runtime &, Registers &registers) { give(registers, host::sas_rev_param(word(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceSasCore", 0x2C8E6AB3u,  // __sceSasGetPauseFlag
        [](Runtime &, Registers &registers) { give(registers, host::sas_get_pause_flag(word(registers, 4))); });
    runtime.register_hle("sceSasCore", 0x33D4AB37u,  // __sceSasRevType
        [](Runtime &, Registers &registers) { give(registers, host::sas_rev_type(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceSasCore", 0x42778A9Fu,  // __sceSasInit
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_init(word(registers, 4), word(registers, 5), word(registers, 6), word(registers, 7), word(registers, 8)));
        });
    runtime.register_hle("sceSasCore", 0x440CA7D8u,  // __sceSasSetVolume
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_set_volume(word(registers, 4), number(registers, 5), number(registers, 6), number(registers, 7), number(registers, 8),
                number(registers, 9)));
        });
    runtime.register_hle("sceSasCore", 0x50A14DFCu,  // __sceSasCoreWithMix
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_core_with_mix(word(registers, 4), word(registers, 5), number(registers, 6), number(registers, 7)));
        });
    runtime.register_hle("sceSasCore", 0x5F9529F6u,  // __sceSasSetSL
        [](Runtime &, Registers &registers) { give(registers, host::sas_set_sl(word(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceSasCore", 0x68A46B95u,  // __sceSasGetEndFlag
        [](Runtime &, Registers &registers) { give(registers, host::sas_get_end_flag(word(registers, 4))); });
    runtime.register_hle("sceSasCore", 0x74AE582Au,  // __sceSasGetEnvelopeHeight
        [](Runtime &, Registers &registers) { give(registers, host::sas_get_envelope_height(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceSasCore", 0x76F01ACAu,  // __sceSasSetKeyOn
        [](Runtime &, Registers &registers) { give(registers, host::sas_set_key_on(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceSasCore", 0x787D04D5u,  // __sceSasSetPause
        [](Runtime &, Registers &registers) { give(registers, host::sas_set_pause(word(registers, 4), word(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceSasCore", 0x99944089u,  // __sceSasSetVoice
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_set_voice(word(registers, 4), number(registers, 5), word(registers, 6), number(registers, 7), number(registers, 8)));
        });
    runtime.register_hle("sceSasCore", 0x9EC3676Au,  // __sceSasSetADSRmode
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_set_adsr_mode(word(registers, 4), number(registers, 5), number(registers, 6), number(registers, 7), number(registers,
                8), number(registers, 9), number(registers, 10)));
        });
    runtime.register_hle("sceSasCore", 0xA0CF2FA4u,  // __sceSasSetKeyOff
        [](Runtime &, Registers &registers) { give(registers, host::sas_set_key_off(word(registers, 4), number(registers, 5))); });
    runtime.register_hle("sceSasCore", 0xA3589D81u,  // __sceSasCore
        [](Runtime &, Registers &registers) { give(registers, host::sas_core(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceSasCore", 0xAD84D37Fu,  // __sceSasSetPitch
        [](Runtime &, Registers &registers) { give(registers, host::sas_set_pitch(word(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceSasCore", 0xB7660A23u,  // __sceSasSetNoise
        [](Runtime &, Registers &registers) { give(registers, host::sas_set_noise(word(registers, 4), number(registers, 5), number(registers, 6))); });
    // __sceSasGetGrain: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceSasCore", 0xCBCD4F79u,  // __sceSasSetSimpleADSR
        [](Runtime &, Registers &registers) {
            give(registers, host::sas_set_simple_adsr(word(registers, 4), number(registers, 5), word(registers, 6), word(registers, 7)));
        });
    // __sceSasSetGrain: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceSasCore", 0xD5A229C9u,  // __sceSasRevEVOL
        [](Runtime &, Registers &registers) { give(registers, host::sas_rev_evol(word(registers, 4), word(registers, 5), word(registers, 6))); });
    runtime.register_hle("sceSasCore", 0xE175EF66u,  // __sceSasGetOutputmode
        [](Runtime &, Registers &registers) { give(registers, host::sas_get_outputmode(word(registers, 4))); });
    // __sceSasSetVoicePCM: this host does not have it (absent_answers.cpp)
    // __sceSasSetOutputmode: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceSasCore", 0xF983B186u,  // __sceSasRevVON
        [](Runtime &, Registers &registers) { give(registers, host::sas_rev_von(word(registers, 4), number(registers, 5), number(registers, 6))); });
    runtime.register_hle("sceSuspendForUser", 0x090CCB3Fu,  // sceKernelPowerTick
        [](Runtime &, Registers &registers) { give(registers, host::power_tick(number(registers, 4))); });
    runtime.register_hle("sceUmdUser", 0x340B7686u,  // sceUmdGetDiscInfo
        [](Runtime &, Registers &registers) { give(registers, host::umd_get_disc_info(word(registers, 4))); });
    runtime.register_hle("sceUmdUser", 0x46EBB729u,  // sceUmdCheckMedium
        [](Runtime &, Registers &registers) { give(registers, host::umd_check_medium()); });
    runtime.register_hle("sceUmdUser", 0x6AF9B50Au,  // sceUmdCancelWaitDriveStat
        [](Runtime &, Registers &registers) { give(registers, host::umd_cancel_wait_drive_stat()); });
    runtime.register_hle("sceUmdUser", 0x6B4A146Cu,  // sceUmdGetDriveStat
        [](Runtime &, Registers &registers) { give(registers, host::umd_get_drive_stat()); });
    runtime.register_hle("sceUmdUser", 0x87533940u,  // sceUmdReplaceProhibit
        [](Runtime &, Registers &registers) { give(registers, host::umd_replace_prohibit()); });
    runtime.register_hle("sceUmdUser", 0x8EF08FCEu,  // sceUmdWaitDriveStat
        [](Runtime &, Registers &registers) { give(registers, host::umd_wait_drive_stat(word(registers, 4))); });
    runtime.register_hle("sceUmdUser", 0xAEE7404Du,  // sceUmdRegisterUMDCallBack
        [](Runtime &, Registers &registers) { give(registers, host::umd_register_callback(word(registers, 4))); });
    runtime.register_hle("sceUmdUser", 0xBD2BDE07u,  // sceUmdUnRegisterUMDCallBack
        [](Runtime &, Registers &registers) { give(registers, host::umd_unregister_callback(number(registers, 4))); });
    runtime.register_hle("sceUmdUser", 0xC6183D47u,  // sceUmdActivate
        [](Runtime &, Registers &registers) { give(registers, host::umd_activate(number(registers, 4), word(registers, 5))); });
    // sceUsbActivate: this host does not have it (absent_answers.cpp)
    // sceUsbStart: this host does not have it (absent_answers.cpp)
    // sceUsbStop: this host does not have it (absent_answers.cpp)
    // sceUsbDeactivate: this host does not have it (absent_answers.cpp)
    runtime.register_hle("sceUtility", 0x2A2B3DE0u,  // sceUtilityLoadModule
        [](Runtime &, Registers &registers) { give(registers, host::utility_load_module(word(registers, 4))); });
    runtime.register_hle("sceUtility", 0x2AD8E239u,  // sceUtilityMsgDialogInitStart
        [](Runtime &, Registers &registers) { give(registers, host::utility_msg_dialog_init_start(word(registers, 4))); });
    runtime.register_hle("sceUtility", 0x34B78343u,  // sceUtilityGetSystemParamString
        [](Runtime &, Registers &registers) {
            give(registers, host::utility_get_system_param_string(word(registers, 4), word(registers, 5), number(registers, 6)));
        });
    runtime.register_hle("sceUtility", 0x4928BD96u,  // sceUtilityMsgDialogAbort
        [](Runtime &, Registers &registers) { give(registers, host::utility_msg_dialog_abort()); });
    runtime.register_hle("sceUtility", 0x4DB1E739u,  // sceUtilityNetconfInitStart
        [](Runtime &, Registers &registers) { give(registers, host::utility_netconf_init_start(word(registers, 4))); });
    runtime.register_hle("sceUtility", 0x50C4CD57u,  // sceUtilitySavedataInitStart
        [](Runtime &, Registers &registers) { give(registers, host::utility_savedata_init_start(word(registers, 4))); });
    runtime.register_hle("sceUtility", 0x6332AA39u,  // sceUtilityNetconfGetStatus
        [](Runtime &, Registers &registers) { give(registers, host::utility_netconf_get_status()); });
    runtime.register_hle("sceUtility", 0x67AF3428u,  // sceUtilityMsgDialogShutdownStart
        [](Runtime &, Registers &registers) { give(registers, host::utility_msg_dialog_shutdown_start()); });
    runtime.register_hle("sceUtility", 0x8874DBE0u,  // sceUtilitySavedataGetStatus
        [](Runtime &, Registers &registers) { give(registers, host::utility_savedata_get_status()); });
    runtime.register_hle("sceUtility", 0x91E70E35u,  // sceUtilityNetconfUpdate
        [](Runtime &, Registers &registers) { give(registers, host::utility_netconf_update(number(registers, 4))); });
    runtime.register_hle("sceUtility", 0x95FC253Bu,  // sceUtilityMsgDialogUpdate
        [](Runtime &, Registers &registers) { give(registers, host::utility_msg_dialog_update(number(registers, 4))); });
    runtime.register_hle("sceUtility", 0x9790B33Cu,  // sceUtilitySavedataShutdownStart
        [](Runtime &, Registers &registers) { give(registers, host::utility_savedata_shutdown_start()); });
    runtime.register_hle("sceUtility", 0x9A1C91D7u,  // sceUtilityMsgDialogGetStatus
        [](Runtime &, Registers &registers) { give(registers, host::utility_msg_dialog_get_status()); });
    runtime.register_hle("sceUtility", 0xA5DA2406u,  // sceUtilityGetSystemParamInt
        [](Runtime &, Registers &registers) { give(registers, host::utility_get_system_param_int(word(registers, 4), word(registers, 5))); });
    runtime.register_hle("sceUtility", 0xD4B95FFBu,  // sceUtilitySavedataUpdate
        [](Runtime &, Registers &registers) { give(registers, host::utility_savedata_update(number(registers, 4))); });
    runtime.register_hle("sceUtility", 0xE49BFE92u,  // sceUtilityUnloadModule
        [](Runtime &, Registers &registers) { give(registers, host::utility_unload_module(word(registers, 4))); });
    runtime.register_hle("sceUtility", 0xF88155F6u,  // sceUtilityNetconfShutdownStart
        [](Runtime &, Registers &registers) { give(registers, host::utility_netconf_shutdown_start()); });
    runtime.register_hle("sceWlanDrv", 0x0C622081u,  // sceWlanGetEtherAddr
        [](Runtime &, Registers &registers) { give(registers, host::wlan_get_ether_addr(word(registers, 4))); });
    runtime.register_hle("sceWlanDrv", 0xD7763699u,  // sceWlanGetSwitchState
        [](Runtime &, Registers &registers) { give(registers, host::wlan_get_switch_state()); });
    // scesupPreAcc 049D3ECE: this host does not have it (absent_answers.cpp)
    // scesupPreAcc 110E318B: this host does not have it (absent_answers.cpp)
    // scesupPreAcc 2EC3F4D9: this host does not have it (absent_answers.cpp)
    // scesupPreAcc 7ADA3927: this host does not have it (absent_answers.cpp)
    // scesupPreAcc 86DEBD66: this host does not have it (absent_answers.cpp)
    // scesupPreAcc A0EAF444: this host does not have it (absent_answers.cpp)
    // scesupPreAcc AD639111: this host does not have it (absent_answers.cpp)
    // scesupPreAcc B03FF882: this host does not have it (absent_answers.cpp)
}

}  // namespace gt::host
