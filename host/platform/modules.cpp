// The programs of the console: the game's own, and Sony's libraries, which here are this host.
#include "platform/modules.hpp"

#include "platform/answers.hpp"
#include "platform/console.hpp"

#include <string>
#include <utility>

namespace gt {
namespace {
constexpr s32 kNoModule = static_cast<s32>(0x8002012Eu);  // PPSSPP v1.20.4, Core/HLE/ErrorCodes.h
own_module::Module program;

void end() { host::console().stop(std::string(own_module::kEnded)); }
}  // namespace

void host::set_program(own_module::Module module) { program = std::move(module); }

s32 host::get_module_id() { return static_cast<s32>(own_module::kId); }
s32 host::get_module_id_by_address(u32) { return static_cast<s32>(own_module::kId); }

s32 host::get_module_id_list(u32 list, u32 bytes, u32 count) {
    if (bytes >= 4u && memory().contains(list, 4u)) memory().store32(list, own_module::kId);
    if (memory().contains(count, 4u)) memory().store32(count, 1u);
    return 0;
}

s32 host::query_module_info(u32 module, u32 info) {
    if (module != own_module::kId) return kNoModule;
    if (!memory().contains(info, own_module::kInfoBytes)) return -1;
    own_module::write_info(memory(), info, program);
    return 0;
}

void host::exit_game() { end(); }

s32 host::stop_unload_self_module_with_status(u32, u32, u32, u32, u32) {
    end();
    return 0;
}

s32 host::load_module(u32, u32, u32) { return new_number(); }
s32 host::start_module(u32, u32, u32, u32, u32) { return kNoModule; }
s32 host::stop_module(u32, u32, u32, u32, u32) { return kNoModule; }
s32 host::unload_module(u32) { return kNoModule; }

s32 host::register_exit_callback(s32) { return 0; }
s32 host::set_compiled_sdk_version(s32) { return 0; }
s32 host::set_compiler_version(s32) { return 0; }
s32 host::np_drm_set_licensee_key(u32) { return 0; }

}  // namespace gt
