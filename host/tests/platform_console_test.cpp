// Unit tests for the host's answers about memory, time, modules, buttons and the console itself (host/platform/). Plain executable, run by CTest.
#include "platform/answers.hpp"
#include "platform/by_number.hpp"
#include "platform/controls.hpp"
#include "platform/user_memory.hpp"
#include "platform_stand_in.hpp"
#include "test_runtime.hpp"

#include <cstdio>
#include <ctime>

namespace {

namespace host = gt::host;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr u32 kText = 0x08900000u, kData = 0x08900400u, kOther = 0x08900800u;
constexpr s32 kNoRoom = static_cast<s32>(0x80020190u), kNoBlock = static_cast<s32>(0x800200CBu), kBadPointer = static_cast<s32>(0x80000103u);
constexpr s32 kNoModule = static_cast<s32>(0x8002012Eu);
constexpr u32 kLow = 0, kHigh = 1;

u32 place(s32 block) {
    host::memory().store32(kData, 0u);
    return host::get_memory_block_address(static_cast<u32>(block), kData) == 0 ? host::memory().load32(kData) : 0u;
}

void memory_blocks() {
    host::start_user_memory(0x08A00001u, 0x08B00000u);
    check(host::max_free_mem_size() == 0xFFF00u && host::total_free_mem_size() == 0xFFF00u, "the free memory starts at a multiple of 256");
    host::memory().store32(0x08AFFF00u, 0xFFFFFFFFu);
    const s32 high = host::alloc_memory_block(kText, kHigh, 0x101u, 0u), low = host::alloc_memory_block(kText, kLow, 0x100u, 0u);
    check(place(high) == 0x08AFFE00u && place(low) == 0x08A00100u, "from the high end and from the low one, in pieces of 256");
    check(host::memory().load32(0x08AFFF00u) == 0u, "full of zeros");
    const s32 second = host::alloc_memory_block(kText, kHigh, 0x200u, 0u), third = host::alloc_memory_block(kText, kHigh, 0x100u, 0u);
    check(high > 0 && low == high + 1 && third == second + 1, "each with its number");
    check(host::free_memory_block(static_cast<u32>(second)) == 0 && host::free_memory_block(static_cast<u32>(second)) == kNoBlock && place(second) == 0u, "given back once");
    check(host::max_free_mem_size() == 0xFF900u && host::total_free_mem_size() == 0xFFB00u, "a hole is free memory too");
    const s32 inside = host::alloc_memory_block(kText, kHigh, 0x100u, 0u);
    check(place(inside) == 0x08AFFD00u, "the hole is used again, from its high part");
    const s32 lower = host::alloc_memory_block(kText, kLow, 0x100u, 0u);
    check(place(lower) == 0x08AFFC00u && host::user_memory().holes.empty(), "whoever asks for it");
    host::free_memory_block(static_cast<u32>(inside)), host::free_memory_block(static_cast<u32>(third)), host::free_memory_block(static_cast<u32>(lower));
    check(host::user_memory().holes.empty() && host::user_memory().high == 0x08AFFE00u, "holes that touch are one, and the last ones go back to the end");
    host::free_memory_block(static_cast<u32>(high)), host::free_memory_block(static_cast<u32>(low));
    check(host::max_free_mem_size() == 0xFFF00u && host::user_memory().blocks.empty(), "all is free again");
    check(host::alloc_memory_block(kText, kHigh, 0x100000u, 0u) == kNoRoom && host::alloc_memory_block(kText, kLow, 0u, 0u) == kNoRoom, "more than there is, or nothing");
    check(host::alloc_memory_block(kText, kLow, 0x100000u, 0u) == kNoRoom && host::max_free_mem_size() == 0xFFF00u, "and a refusal takes nothing");
    check(host::get_memory_block_address(static_cast<u32>(host::alloc_memory_block(kText, kLow, 1u, 0u)), 0u) == 0, "nobody has to want the address");
}

void partitions() {
    host::start_user_memory(0x08A00000u, 0x08B00000u);
    const s32 first = host::alloc_partition_memory(2, kText, 3, 0x180u, 0x1000u);
    check(host::get_block_head_addr(first) == 0x08A00000u && host::user_memory().low == 0x08A00200u, "from the low end");
    check(host::free_partition_memory(first) == 0 && host::free_partition_memory(first) == kNoBlock && host::get_block_head_addr(first) == 0u, "given back once");
    check(host::user_memory().low == 0x08A00200u, "but its place is not used again");
    check(host::alloc_partition_memory(2, 0u, 3, 0u, 0u) == kNoRoom, "nothing is not a piece");
    check(host::take_from_the_low_end(0x100u) == 0x08A00200u && !host::take_from_the_low_end(0x00100000u), "the host takes from there too");
    host::dcache_writeback_all(), host::dcache_writeback_invalidate_all(), host::dcache_invalidate_range(0u, 4u);
    host::dcache_writeback_range(0u, 4u), host::dcache_writeback_invalidate_range(0u, 4u);
}

void dates() {
    auto &memory = host::memory();
    const auto date = [&](u32 at) {
        static char text[64];
        std::snprintf(text, sizeof text, "%u-%u-%u %u:%u:%u.%u", memory.load16(at), memory.load16(at + 2u), memory.load16(at + 4u), memory.load16(at + 6u), memory.load16(at + 8u),
                      memory.load16(at + 10u), memory.load32(at + 12u));
        return std::string(text);
    };
    now = 0x1'0000'0005u;
    check(host::get_system_time_low() == 5u && host::get_system_time_wide() == now && host::libc_clock() == 5u, "the time since the start");
    now = 3'600'000'007u;
    check(host::rtc_get_current_clock_local_time(kData) == 0 && date(kData) == "2009-10-1 1:0:0.7", "the console starts on the first of October of 2009");
    check(host::rtc_get_current_tick(kOther) == 0 && (memory.load32(kOther) | std::uint64_t{memory.load32(kOther + 4u)} << 32) == host::rtc_get_accumulative_time(), "the same moment as a number");
    check(host::rtc_convert_utc_to_local_time(kOther, kOther + 8u) == 0 && memory.load32(kOther + 8u) == memory.load32(kOther) && memory.load32(kOther + 12u) == memory.load32(kOther + 4u),
          "the console lives in Greenwich");
    memory.zero(kData, 16u);
    check(host::rtc_set_tick(kData, kOther) == 0 && date(kData) == "2009-10-1 1:0:0.7", "and back to a date");
    const auto of = [&](std::uint64_t ticks) {
        host::store64(kOther, ticks);
        host::rtc_set_tick(kData, kOther);
        return date(kData);
    };
    check(of(0u) == "1-1-1 0:0:0.0" && of(63'087'465'599'999'999u) == "2000-2-29 23:59:59.999999", "the first day of all, and the last second of a day that is only there every four years");
    check(host::rtc_get_current_tick(0x10u) == kBadPointer && host::rtc_get_current_clock_local_time(0x10u) == kBadPointer && host::rtc_convert_utc_to_local_time(kOther, 0x10u) == kBadPointer &&
              host::rtc_convert_utc_to_local_time(0x10u, kOther) == kBadPointer && host::rtc_set_tick(0x10u, kOther) == kBadPointer && host::rtc_set_tick(kData, 0x10u) == kBadPointer,
          "no memory for the answer");
    const s32 seconds = host::libc_time(kData);
    check(static_cast<u32>(seconds) == memory.load32(kData) && static_cast<std::uint64_t>(std::time(nullptr)) - static_cast<u32>(seconds) < 5u && host::libc_time(0u) >= seconds, "the date of the computer");
    memory.store32(kOther, 9u);
    check(host::libc_gettimeofday(kData, kOther) == 0 && memory.load32(kData) - static_cast<u32>(seconds) < 5u && memory.load32(kData + 4u) < 1'000'000u && memory.load32(kOther) == 0u, "with its microseconds");
    check(host::libc_gettimeofday(0u, 0u) == 0, "nobody has to want them");
    const s32 alarm = host::set_alarm(100u, 0x08804000u, 0u);
    check(alarm > 0 && host::set_alarm(100u, 0x08804000u, 0u) != alarm && host::cancel_alarm(alarm) == 0, "an alarm has a number");
}

void modules() {
    const s32 module = host::load_module(kText, 0u, 0u);
    check(module > 0 && host::load_module(kText, 0u, 0u) != module, "a library has a number");
    check(host::stop_module(0x9999u, 0u, 0u, 0u, 0u) == kNoModule && host::unload_module(0x9999u) == kNoModule && host::start_module(0x9999u, 0u, 0u, 0u, 0u) == kNoModule, "one that nobody loaded");
    check(host::get_module_id() == 0x112 && host::get_module_id_by_address(0x08804000u) == 0x112, "the program of the game");
    check(host::set_compiled_sdk_version(0x05050010) == 0 && host::set_compiler_version(0x30306) == 0 && host::register_exit_callback(1) == 0 && host::np_drm_set_licensee_key(kText) == 0, "what it says about itself");
}

void controls() {
    check(host::ctrl_set_sampling_mode(1u) == 0 && host::ctrl_set_sampling_mode(0u) == 1 && host::ctrl_set_sampling_mode(2u) == static_cast<s32>(0x80000107u) && host::ctrl_set_sampling_mode(1u) == 0,
          "with the stick or without it: the answer is how it was");
    check(host::ctrl_set_sampling_cycle(5555u) == 0 && host::ctrl_set_sampling_cycle(0u) == 5555, "every how long");
    now = 0x1'0000'1234u;
    const host::Buttons held{0x4008u, 200u, 10u};
    host::memory().store32(kData + 32u, 0xAAAAAAAAu);
    check(host::write_buttons(kData, 2u, held) == 2, "two samples");
    for (const u32 at : {kData, kData + 16u})
        check(host::memory().load32(at) == 0x1234u && host::memory().load32(at + 4u) == 0x4008u && host::memory().load32(at + 8u) == 0x80800AC8u && host::memory().load32(at + 12u) == 0u, "when, which and the stick");
    check(host::memory().load32(kData + 32u) == 0xAAAAAAAAu, "and nothing after them");
    check(host::write_buttons(kData, 0u, held) == 0 && host::write_buttons(kData, 65u, held) == kBadPointer && host::write_buttons(0x10u, 1u, held) == kBadPointer, "none, too many, no memory");
}

void machine() {
    check(host::power_get_cpu_clock_frequency_int() == 333 && host::hprm_is_headphone_exist() == 0u && host::power_tick(0) == 0 && host::power_register_callback(0, 1) == 0 && host::power_unregister_callback(0) == 0 &&
              host::impose_set_language_mode(1, 1) == 0,
          "the machine");
}

void from_the_registers(psprecomp::Runtime &runtime) {
    host::register_by_number(runtime);
    now = 0x5'0000'0009u;
    auto registers = runtime.cpu();
    runtime.invoke_import("ThreadManForUser", 0x82BC5777u, registers);
    check(registers.gpr[2] == 9u && registers.gpr[3] == 5u, "a time of 64 bits in two registers");
    registers.set_gpr(2, 77u);
    runtime.invoke_import("UtilsForUser", 0x79D1C3FAu, registers);
    check(registers.gpr[2] == 77u, "what has no result leaves the register");
}

}  // namespace

int main() {
    gt::TestRuntime runtime;
    host::start_console(runtime);
    memory_blocks();
    partitions();
    dates();
    modules();
    controls();
    machine();
    if (failures == 0) from_the_registers(runtime);
    if (failures == 0) std::puts("platform_console: ok");
    return failures == 0 ? 0 : 1;
}
