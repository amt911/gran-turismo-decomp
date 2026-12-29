#include "own_module.hpp"

#include <algorithm>
#include <utility>

namespace gt::own_module {
namespace {

constexpr std::uint32_t kUnknownModule = 0x8002012Eu;  // PPSSPP v1.20.4, Core/HLE/ErrorCodes.h
constexpr std::size_t kMostParts = 4u;

// SceKernelModuleInfo (PPSSPP, Core/HLE/sceKernelModule.cpp:147). The name and what goes with it came later: only a record
// that says it is this long has room for them.
constexpr std::uint32_t kInfoBytes = 0x60u;
constexpr std::uint32_t kNameBytes = 28u;

void write_info(psprecomp::GuestMemory &memory, std::uint32_t at, const Module &module) {
    memory.store8(at + 4u, static_cast<std::uint8_t>(module.parts.size()));
    for (std::size_t i = 0u; i < kMostParts; ++i) {
        const Part part = i < module.parts.size() ? module.parts[i] : Part{};
        memory.store32(at + 0x08u + 4u * static_cast<std::uint32_t>(i), part.address);
        memory.store32(at + 0x18u + 4u * static_cast<std::uint32_t>(i), part.size);
    }
    memory.store32(at + 0x28u, module.entry);
    memory.store32(at + 0x2Cu, module.gp);
    memory.store32(at + 0x30u, module.parts.empty() ? 0u : module.parts.front().address);
    memory.store32(at + 0x34u, module.code_bytes);
    memory.store32(at + 0x38u, module.data_bytes);
    memory.store32(at + 0x3Cu, module.zero_bytes);
    if (memory.load32(at) != kInfoBytes) return;
    memory.store16(at + 0x40u, module.attributes);
    memory.store8(at + 0x42u, module.version[0]);
    memory.store8(at + 0x43u, module.version[1]);
    for (std::uint32_t i = 0u; i < kNameBytes; ++i)
        memory.store8(at + 0x44u + i, i < module.name.size() ? static_cast<std::uint8_t>(module.name[i]) : std::uint8_t{0u});
}

} // namespace

Module describe(const psprecomp::Elf32Image &program, const psprecomp::PspModuleInfo &info, std::uint32_t load_base) {
    constexpr std::uint32_t kLoaded = 1u, kNoBytes = 8u, kInMemory = 2u, kCode = 4u;  // PT_LOAD, SHT_NOBITS, SHF_ALLOC, SHF_EXECINSTR
    Module module{info.name, info.attributes, {info.minor_version, info.major_version}, program.runtime_entry(load_base), info.gp, {}, 0u, 0u, 0u};
    for (std::size_t i = 0u; i < program.segments().size() && module.parts.size() < kMostParts; ++i) {
        if (program.segments()[i].type == kLoaded) module.parts.push_back({program.segment_runtime_address(i, load_base), program.segments()[i].memory_size});
    }
    for (const auto &section : program.sections()) {
        if ((section.flags & kInMemory) == 0u) continue;
        (section.type == kNoBytes ? module.zero_bytes : (section.flags & kCode) != 0u ? module.code_bytes : module.data_bytes) += section.size;
    }
    return module;
}

void install(psprecomp::Runtime &runtime, Module module) {
    // sceKernelGetModuleIdList(ids, bytes, *how_many)
    runtime.register_hle("ModuleMgrForUser", 0x644395E2u, [](psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
        const std::uint32_t ids = ctx.gpr[4], bytes = ctx.gpr[5], how_many = ctx.gpr[6];
        if (bytes >= 4u && rt.memory().contains(ids, 4u)) rt.memory().store32(ids, kId);
        if (rt.memory().contains(how_many, 4u)) rt.memory().store32(how_many, 1u);
        ctx.set_gpr(2, 0u);
    });
    // sceKernelQueryModuleInfo(id, *info)
    runtime.register_hle("ModuleMgrForUser", 0x748CBED9u, [module = std::move(module)](psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
        const std::uint32_t id = ctx.gpr[4], info = ctx.gpr[5];
        if (id != kId) {
            ctx.set_gpr(2, kUnknownModule);
        } else if (!rt.memory().contains(info, kInfoBytes)) {
            ctx.set_gpr(2, 0xFFFFFFFFu);
        } else {
            write_info(rt.memory(), info, module);
            ctx.set_gpr(2, 0u);
        }
    });
    const auto end = [](psprecomp::Runtime &rt, psprecomp::AllegrexContext &) { rt.stop(std::string(kEnded)); };
    runtime.register_hle("LoadExecForUser", 0x05572A5Fu, end);   // sceKernelExitGame
    runtime.register_hle("ModuleMgrForUser", 0x8F2DF740u, end);  // sceKernelStopUnloadSelfModuleWithStatus
}

} // namespace gt::own_module
