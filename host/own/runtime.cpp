#include "psprecomp/runtime.hpp"

#include <algorithm>
#include <utility>

namespace psprecomp {
namespace {

RuntimeExecutionContextToken now;
RuntimeImportObserver observer = nullptr;
RuntimeStarvationHook tick = nullptr;
std::uint64_t calls_per_tick = 0u;

bool same_letters(const std::string &one, const std::string &other) {
    const auto small = [](char letter) { return letter >= 'A' && letter <= 'Z' ? static_cast<char>(letter - 'A' + 'a') : letter; };
    return std::ranges::equal(one, other, {}, small, small);
}

}  // namespace

void set_runtime_thread_identity(std::int32_t uid, const std::string &) noexcept {
    if (uid != now.thread_uid) ++now.switch_generation;
    now.thread_uid = uid;
}
RuntimeExecutionContextToken capture_runtime_execution_context() noexcept { return now; }
bool runtime_execution_context_matches(RuntimeExecutionContextToken token) noexcept {
    return token.thread_uid == now.thread_uid && token.switch_generation == now.switch_generation;
}
std::uint64_t runtime_thread_switch_generation() noexcept { return now.switch_generation; }
bool runtime_thread_switch_generation_matches(std::uint64_t generation) noexcept { return generation == now.switch_generation; }
void set_runtime_import_observer(RuntimeImportObserver who) noexcept { observer = who; }
void set_runtime_starvation_hook(RuntimeStarvationHook hook, std::uint64_t interval) noexcept {
    tick = interval != 0u ? hook : nullptr;
    calls_per_tick = tick != nullptr ? interval : 0u;
}

// The window has the main memory at its place, so its first byte says where address 0 would be.
Runtime::Runtime(std::span<std::uint8_t> ram, std::span<std::uint8_t> video)
    : memory_(reinterpret_cast<std::uint8_t *>(reinterpret_cast<std::uintptr_t>(ram.data()) - GuestMemory::kMain), static_cast<std::uint32_t>(ram.size())),
      code_((kCodeEnd - kCode) / 4u) {
    if (video.data() != memory_.vram_bytes().data() || video.size() != GuestMemory::kVideoSize) throw Error("The video memory is not at its place");
}

void Runtime::register_function(std::uint32_t address, RecompiledFunction function, std::string) {
    if (function == nullptr) throw Error("No function to register at " + hex32(address));
    const std::uint32_t at = GuestMemory::canonical(address);
    RecompiledFunction &place = at >= kCode && at < kCodeEnd && at % 4u == 0u ? code_[(at - kCode) / 4u] : elsewhere_[address];
    count_ += place == nullptr;
    place = function;
}

Runtime::RecompiledFunction Runtime::function_at(std::uint32_t address) const noexcept {
    const std::uint32_t at = GuestMemory::canonical(address);
    if (at >= kCode && at < kCodeEnd && at % 4u == 0u) return code_[(at - kCode) / 4u];
    const auto found = elsewhere_.find(address);
    return found != elsewhere_.end() ? found->second : nullptr;
}

void Runtime::register_hle(std::string library, std::uint32_t nid, HleFunction function) { answers_[std::move(library)][nid] = std::move(function); }

const Runtime::HleFunction *Runtime::answer(std::string_view library, std::uint32_t nid) {
    if (const auto of = answers_.find(library); of != answers_.end()) {
        if (const auto found = of->second.find(nid); found != of->second.end()) return &found->second;
    }
    stop("Nobody answers " + std::string(library) + "::" + nids_.resolve(std::string(library), nid).value_or(hex32(nid)));
    return nullptr;
}

void Runtime::invoke_import(std::string_view library, std::uint32_t nid, AllegrexContext &ctx) {
    if (observer != nullptr) observer(library, nid);
    if (const HleFunction *function = answer(library, nid)) (*function)(*this, ctx);
}

void Runtime::invoke_import_cached(std::uint32_t slot, std::string_view library, std::uint32_t nid, AllegrexContext &ctx) {
    if (observer != nullptr) observer(library, nid);
    if (slot >= found_.size()) found_.resize(slot + 1u);
    if (found_[slot] == nullptr) found_[slot] = answer(library, nid);
    if (const HleFunction *function = found_[slot]) (*function)(*this, ctx);
}

std::filesystem::path Runtime::translate_path(const std::string &name) const {
    namespace fs = std::filesystem;
    std::string inside = name.substr(name.find(':') + 1u);  // without "disc0:"
    std::ranges::replace(inside, '\\', '/');
    fs::path wanted;
    for (const fs::path &part : fs::path(inside).relative_path()) {
        if (part == "..") throw Error("A path that leaves the disc: " + name);
        if (part != ".") wanted /= part;
    }
    if (const auto known = other_letters_.find(wanted.generic_string()); known != other_letters_.end()) return known->second;
    fs::path at = game_root_;
    bool other = false;
    for (const fs::path &part : wanted) {
        std::error_code error;
        fs::path next = at / part;
        if (!fs::exists(next, error)) {
            for (fs::directory_iterator entry(at, error), end; !error && entry != end; entry.increment(error)) {
                if (!same_letters(entry->path().filename().string(), part.string())) continue;
                next = entry->path(), other = true;
                break;
            }
        }
        at = std::move(next);
    }
    if (other) other_letters_.emplace(wanted.generic_string(), at);
    return at;
}

bool Runtime::dispatch_boundary(AllegrexContext &ctx) {
    if (calls_per_tick == 0u || ++calls_ < calls_per_tick) return true;
    calls_ -= calls_per_tick;
    const RuntimeExecutionContextToken before = now;
    tick(*this, ctx);
    return runtime_execution_context_matches(before);
}

void Runtime::unsupported(std::uint32_t pc, std::uint32_t instruction, const std::string &reason) {
    stop("Instruction " + hex32(instruction) + " at " + hex32(pc) + ": " + reason);
}

}  // namespace psprecomp
