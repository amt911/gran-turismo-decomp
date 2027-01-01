// In place of the recompiler's header, for the program that is played (GT_OWN_RUNTIME, docs/superpowers/plans/2026-12-31-no-emulated-memory.md).
//
// The recompiler's runtime owns an emulated memory and goes from one piece of generated code to the next. Without generated code what is left is
// this: where the memory is, which function of ours is at each address, who answers each of the system's functions, and why the program stopped.
// The names are the same, so the host is written once for the two programs.
#pragma once

#include "psprecomp/allegrex_context.hpp"
#include "psprecomp/common.hpp"
#include "psprecomp/guest_memory.hpp"
#include "psprecomp/nid_registry.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace psprecomp {

// Which thread of the game runs, and how many times that has changed.
struct RuntimeExecutionContextToken {
    std::int32_t thread_uid{-1};
    std::uint64_t switch_generation{};
};
void set_runtime_thread_identity(std::int32_t uid, const std::string &name) noexcept;
[[nodiscard]] RuntimeExecutionContextToken capture_runtime_execution_context() noexcept;
[[nodiscard]] bool runtime_execution_context_matches(RuntimeExecutionContextToken token) noexcept;
[[nodiscard]] std::uint64_t runtime_thread_switch_generation() noexcept;
[[nodiscard]] bool runtime_thread_switch_generation_matches(std::uint64_t generation) noexcept;

using RuntimeImportObserver = void (*)(std::string_view library, std::uint32_t nid);
void set_runtime_import_observer(RuntimeImportObserver observer) noexcept;

class Runtime {
public:
    using RecompiledFunction = void (*)(Runtime &, AllegrexContext &);  // the name is the recompiler's; here they are all ours
    using HleFunction = std::function<void(Runtime &, AllegrexContext &)>;

    // Over the memory of a gt::GameWindow, which outlives this.
    Runtime(std::span<std::uint8_t> ram, std::span<std::uint8_t> video);

    GuestMemory &memory() noexcept { return memory_; }
    const GuestMemory &memory() const noexcept { return memory_; }
    NidRegistry &nids() noexcept { return nids_; }
    AllegrexContext &cpu() noexcept { return cpu_; }  // what a thread starts with

    void register_function(std::uint32_t address, RecompiledFunction function, std::string name);
    [[nodiscard]] RecompiledFunction function_at(std::uint32_t address) const noexcept;
    [[nodiscard]] RecompiledFunction dispatch_function_at(std::uint32_t address) const noexcept { return function_at(address); }
    [[nodiscard]] std::size_t function_count() const noexcept { return count_; }

    void register_hle(std::string library, std::uint32_t nid, HleFunction function);
    void invoke_import(std::string_view library, std::uint32_t nid, AllegrexContext &ctx);
    // `slot` is where the answer is kept once it has been found.
    void invoke_import_cached(std::uint32_t slot, std::string_view library, std::uint32_t nid, AllegrexContext &ctx);

    // One more call for the clock that is made of calls. False when another thread had its turn in between.
    bool dispatch_boundary(AllegrexContext &ctx);
    // Generated code counted how deep its calls were. Nobody does here.
    std::uint32_t exchange_chain_depth(std::uint32_t) noexcept { return 0u; }
    void chain_again() noexcept {}

    void set_game_root(std::filesystem::path root) { game_root_ = std::filesystem::weakly_canonical(std::move(root)), other_letters_.clear(); }
    [[nodiscard]] const std::filesystem::path &game_root() const noexcept { return game_root_; }

    // Where a file of the disc is. The disc does not tell capitals from small letters. What is not there gets the path it would have.
    [[nodiscard]] std::filesystem::path translate_path(const std::string &name) const;

    void stop(std::string reason) { stopped_ = true, stop_reason_ = std::move(reason); }
    void clear_stop() noexcept { stopped_ = false, stop_reason_.clear(); }
    [[nodiscard]] bool stopped() const noexcept { return stopped_; }
    [[nodiscard]] const std::string &stop_reason() const noexcept { return stop_reason_; }
    void unsupported(std::uint32_t pc, std::uint32_t instruction, const std::string &reason);

private:
    // The program's code is in one row; what is registered elsewhere (the places a call returns to) is looked for by its address.
    static constexpr std::uint32_t kCode = 0x08800000u, kCodeEnd = 0x08D00000u;
    [[nodiscard]] const HleFunction *answer(std::string_view library, std::uint32_t nid);

    GuestMemory memory_;
    NidRegistry nids_;
    AllegrexContext cpu_;
    std::vector<RecompiledFunction> code_;
    std::unordered_map<std::uint32_t, RecompiledFunction> elsewhere_;
    std::size_t count_{};
    std::map<std::string, std::unordered_map<std::uint32_t, HleFunction>, std::less<>> answers_;
    std::vector<const HleFunction *> found_;
    std::uint64_t calls_{};
    std::filesystem::path game_root_;
    mutable std::unordered_map<std::string, std::filesystem::path> other_letters_;  // found once by looking at the whole directory
    bool stopped_{};
    std::string stop_reason_;
};

// Called each `interval` calls: the clock ticks and another thread may have its turn.
using RuntimeStarvationHook = void (*)(Runtime &, AllegrexContext &);
void set_runtime_starvation_hook(RuntimeStarvationHook hook, std::uint64_t interval) noexcept;

}  // namespace psprecomp
