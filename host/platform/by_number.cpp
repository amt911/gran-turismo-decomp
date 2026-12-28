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

template <class T>
void give(Registers &registers, T result) {
    registers.set_gpr(2, static_cast<u32>(result));
    if constexpr (sizeof(T) == 8) registers.set_gpr(3, static_cast<u32>(static_cast<u64>(result) >> 32));
}

}  // namespace

void register_by_number(Runtime &runtime) {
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
    // sceIoRead: after a read of the disc it gives the turn to another thread (gt_kernel.cpp)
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
    runtime.register_hle("StdioForUser", 0x172D316Eu,  // sceKernelStdin
        [](Runtime &, Registers &registers) { give(registers, host::standard_input()); });
    runtime.register_hle("StdioForUser", 0xA6BAB2E9u,  // sceKernelStdout
        [](Runtime &, Registers &registers) { give(registers, host::standard_output()); });
    runtime.register_hle("StdioForUser", 0xF78BA90Au,  // sceKernelStderr
        [](Runtime &, Registers &registers) { give(registers, host::standard_error()); });
    runtime.register_hle("SysMemUserForUser", 0x13A5ABEFu,  // sceKernelPrintf
        [](Runtime &, Registers &registers) { give(registers, host::print(word(registers, 4))); });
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
}

}  // namespace gt::host
