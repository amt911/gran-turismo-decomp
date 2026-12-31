#include "gt/memory_access.hpp"
#include "platform/console.hpp"

#include "platform/answers.hpp"
#include "platform/scheduler.hpp"

namespace gt {
namespace {
psprecomp::Runtime *running = nullptr;
s32 next_number = 0;
}  // namespace

void host::start_console(psprecomp::Runtime &runtime) {
    running = &runtime;
    next_number = 0x400;
}

psprecomp::Runtime &host::console() { return *running; }
gt::Memory &host::memory() { return running->memory(); }
std::string host::text_at(u32 address) { return memory().read_c_string(address); }
s32 host::new_number() { return next_number++; }

// ---- The machine itself: 333 MHz, no headphones, and it never goes to sleep

s32 host::power_get_cpu_clock_frequency_int() { return 333; }
s32 host::power_register_callback(s32, s32) { return 0; }
s32 host::power_unregister_callback(s32) { return 0; }
// Who asks sleeps for about 150 ms meanwhile, and the others run (measured in PPSSPP).
s32 host::power_set_clock_frequency(u32, u32, u32) { return static_cast<s32>(threads::pause(150'000u)); }
s32 host::power_tick(s32) { return 0; }
u32 host::hprm_is_headphone_exist() { return 0u; }
s32 host::impose_set_language_mode(s32, s32) { return 0; }

}  // namespace gt
