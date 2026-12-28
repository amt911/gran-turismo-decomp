// Unit tests for what the game asks about its own program (host/own_module.hpp) and about its stacks (host/thread_stack.hpp).
// Plain executable, run by CTest. With a path, it also describes that program: the user's own EBOOT.
#include "own_module.hpp"
#include "thread_stack.hpp"

#include <cstdio>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string &what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

void word(std::vector<std::uint8_t> &file, std::size_t at, std::uint32_t value, unsigned bytes = 4u) {
    for (unsigned i = 0u; i < bytes; ++i) file[at + i] = static_cast<std::uint8_t>(value >> (8u * i));
}

// A program of two parts, code and variables, with the sections .text, .rodata, .data and .bss.
std::vector<std::uint8_t> small_program() {
    std::vector<std::uint8_t> file(0x400u);
    const std::uint8_t start[] = {0x7F, 'E', 'L', 'F', 1, 1, 1};
    std::copy(std::begin(start), std::end(start), file.begin());
    word(file, 0x10, 0xFFA0u, 2u), word(file, 0x12, 8u, 2u), word(file, 0x14, 1u), word(file, 0x18, 0x10Cu);
    word(file, 0x1C, 0x34u), word(file, 0x20, 0x100u), word(file, 0x28, 0x34u, 2u);
    word(file, 0x2A, 0x20u, 2u), word(file, 0x2C, 2u, 2u), word(file, 0x2E, 0x28u, 2u), word(file, 0x30, 6u, 2u), word(file, 0x32, 5u, 2u);
    const auto part = [&](unsigned n, std::uint32_t offset, std::uint32_t address, std::uint32_t in_file, std::uint32_t in_memory, std::uint32_t flags) {
        const std::size_t at = 0x34u + 0x20u * n;
        word(file, at, 1u), word(file, at + 4, offset), word(file, at + 8, address), word(file, at + 16, in_file), word(file, at + 20, in_memory);
        word(file, at + 24, flags), word(file, at + 28, 0x10u);
    };
    part(0u, 0x200u, 0u, 0x60u, 0x60u, 5u);
    part(1u, 0x260u, 0x80u, 0x20u, 0x120u, 6u);
    const auto section = [&](unsigned n, std::uint32_t type, std::uint32_t flags, std::uint32_t address, std::uint32_t offset, std::uint32_t size) {
        const std::size_t at = 0x100u + 0x28u * n;
        word(file, at + 4, type), word(file, at + 8, flags), word(file, at + 12, address), word(file, at + 16, offset), word(file, at + 20, size);
    };
    section(1u, 1u, 6u, 0u, 0x200u, 0x40u);        // .text
    section(2u, 1u, 2u, 0x40u, 0x240u, 0x20u);     // .rodata
    section(3u, 1u, 3u, 0x80u, 0x260u, 0x20u);     // .data
    section(4u, 8u, 3u, 0xA0u, 0x280u, 0x100u);    // .bss
    section(5u, 3u, 0u, 0u, 0x300u, 1u);           // the names of the sections: not in memory
    return file;
}

} // namespace

int main(int argc, char **argv) {
    using namespace gt::own_module;
    constexpr std::uint32_t kBase = 0x08804000u, kIds = 0x08900000u, kCount = 0x08900100u, kInfo = 0x08900200u;

    psprecomp::PspModuleInfo info;
    info.name = "SMALL";
    info.attributes = 0x200u;
    info.minor_version = 1u;
    info.major_version = 2u;
    info.gp = 0x08804ABCu;
    const Module module = describe(psprecomp::Elf32Image::from_bytes(small_program()), info, kBase);
    check(module.name == "SMALL" && module.entry == kBase + 0x10Cu && module.gp == 0x08804ABCu, "the name, where it starts and gp");
    check(module.parts.size() == 2u && module.parts[0].address == kBase && module.parts[0].size == 0x60u && module.parts[1].address == kBase + 0x80u &&
              module.parts[1].size == 0x120u,
          "its two parts in memory");
    check(module.code_bytes == 0x40u && module.data_bytes == 0x40u && module.zero_bytes == 0x100u, "the bytes of code, of data and of variables that start at 0");

    psprecomp::Runtime rt;
    auto &memory = rt.memory();
    install(rt, module);
    const auto call = [&](std::uint32_t number, std::uint32_t a0, std::uint32_t a1 = 0u, std::uint32_t a2 = 0u, const char *library = "ModuleMgrForUser") {
        auto ctx = rt.cpu();
        ctx.set_gpr(4, a0);
        ctx.set_gpr(5, a1);
        ctx.set_gpr(6, a2);
        rt.invoke_import(library, number, ctx);
        return ctx.gpr[2];
    };
    constexpr std::uint32_t kIdList = 0x644395E2u, kQuery = 0x748CBED9u;

    memory.store32(kIds, 0xAAAAAAAAu), memory.store32(kIds + 4u, 0xBBBBBBBBu);
    check(call(kIdList, kIds, 0x40u, kCount) == 0u && memory.load32(kCount) == 1u && memory.load32(kIds) == kId, "one module");
    check(memory.load32(kIds + 4u) == 0xBBBBBBBBu, "nothing after it");
    memory.store32(kIds, 0xAAAAAAAAu);
    check(call(kIdList, kIds, 0u, kCount) == 0u && memory.load32(kCount) == 1u && memory.load32(kIds) == 0xAAAAAAAAu, "without room, only how many");

    memory.zero(kInfo, 0x80u);
    memory.store32(kInfo, 0x60u);
    check(call(kQuery, kId, kInfo) == 0u, "what the module is");
    check(memory.load32(kInfo) == 0x60u && memory.load8(kInfo + 4u) == 2u, "the number of parts");
    check(memory.load32(kInfo + 8u) == kBase && memory.load32(kInfo + 12u) == kBase + 0x80u && memory.load32(kInfo + 16u) == 0u, "where they are");
    check(memory.load32(kInfo + 0x18u) == 0x60u && memory.load32(kInfo + 0x1Cu) == 0x120u && memory.load32(kInfo + 0x20u) == 0u, "how long");
    check(memory.load32(kInfo + 0x28u) == kBase + 0x10Cu && memory.load32(kInfo + 0x2Cu) == 0x08804ABCu, "where it starts, and gp");
    check(memory.load32(kInfo + 0x30u) == kBase && memory.load32(kInfo + 0x34u) == 0x40u && memory.load32(kInfo + 0x38u) == 0x40u &&
              memory.load32(kInfo + 0x3Cu) == 0x100u,
          "the sizes");
    check(memory.load16(kInfo + 0x40u) == 0x200u && memory.load8(kInfo + 0x42u) == 1u && memory.load8(kInfo + 0x43u) == 2u &&
              memory.read_c_string(kInfo + 0x44u, 28u) == "SMALL",
          "attributes, version and name");
    memory.zero(kInfo, 0x80u);
    memory.store32(kInfo, 0x40u);
    check(call(kQuery, kId, kInfo) == 0u && memory.load32(kInfo + 0x40u) == 0u && memory.load32(kInfo + 0x44u) == 0u, "the older record has no name");
    check(call(kQuery, 0x113u, kInfo) == 0x8002012Eu, "another module is not there");
    check(call(kQuery, kId, 0u) == 0xFFFFFFFFu, "no record to fill in");

    check(!rt.stopped(), "the game still runs");
    call(0x05572A5Fu, 0u, 0u, 0u, "LoadExecForUser");
    check(rt.stopped() && rt.stop_reason() == kEnded, "sceKernelExitGame ends it");
    psprecomp::Runtime other;
    install(other, module);
    auto ctx = other.cpu();
    other.invoke_import("ModuleMgrForUser", 0x8F2DF740u, ctx);
    check(other.stopped() && other.stop_reason() == kEnded, "sceKernelStopUnloadSelfModuleWithStatus ends it");

    // The stacks: this host fills a new one with 0, and writes the thread's number at its bottom.
    constexpr std::uint32_t kBottom = 0x08A00000u, kTop = 0x08A01000u;
    memory.zero(kBottom, kTop - kBottom);
    memory.store32(kBottom, 7u);
    check(gt::untouched_stack(memory, kBottom, kTop) == 0xFF0u, "a new stack, without its first 16 bytes");
    memory.store32(kTop - 0x100u, 1u);
    check(gt::untouched_stack(memory, kBottom, kTop) == 0xEF0u, "up to the deepest thing written");
    memory.store8(kBottom + 0x25u, 1u);
    check(gt::untouched_stack(memory, kBottom, kTop) == 0x14u, "in whole words");
    memory.store8(kBottom + 0x10u, 1u);
    check(gt::untouched_stack(memory, kBottom, kTop) == 0u, "a stack that was used up");

    if (argc > 1) {  // docs/FACTS.md: the sizes of the game's own program
        const auto game = psprecomp::Elf32Image::from_file(argv[1]);
        const Module eboot = describe(game, info, kBase);
        std::printf("%zu parts, code %#x, data %#x, zero %#x\n", eboot.parts.size(), eboot.code_bytes, eboot.data_bytes, eboot.zero_bytes);
    }
    if (failures == 0) std::puts("own_module: ok");
    return failures == 0 ? 0 : 1;
}
