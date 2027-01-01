// What the host asks of the runtime, whichever it is: built with the recompiler's and with ours (host/own/), and the answers are these in both.
#include "game_window.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <unistd.h>

namespace {

using psprecomp::AllegrexContext;
using psprecomp::Runtime;
int failures = 0;

void check(bool condition, const char *what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}

void first(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 1u; }
void second(Runtime &, AllegrexContext &ctx) { ctx.gpr[2] = 2u; }

void functions(Runtime &runtime) {
    const std::vector<std::uint32_t> places{0x08804000u, 0x08B00004u, 0x08C7B200u, 0x08CFFFFCu, 0x08D00000u, 0x0A000000u, 0x00010000u};
    for (const auto at : places) check(runtime.function_at(at) == nullptr && runtime.dispatch_function_at(at) == nullptr, "nobody is there yet");
    for (const auto at : places) runtime.register_function(at, &first, "one");
    check(runtime.function_count() == places.size(), "each one counts");
    runtime.register_function(places[1], &second, "again");
    check(runtime.function_count() == places.size(), "to replace is not to add");
    for (const auto at : places) check(runtime.function_at(at) == (at == places[1] ? &second : &first) && runtime.dispatch_function_at(at) == runtime.function_at(at), "the last one registered");
    check(runtime.function_at(0x48B00004u) == &second, "the address without cache is the same function");
    check(runtime.function_at(0x08804002u) == nullptr && runtime.function_at(0x08804004u) == nullptr && runtime.function_at(0u) == nullptr, "only where it was registered");
    try {
        runtime.register_function(0x08804000u, nullptr, "nothing");
        check(false, "nothing is not a function");
    } catch (const std::exception &) {
    }
}

int seen = 0;

void imports(Runtime &runtime) {
    AllegrexContext ctx{};
    runtime.register_hle("sceOne", 0x10u, [](Runtime &, AllegrexContext &c) { c.gpr[2] += 7u; });
    runtime.register_hle("sceTwo", 0x10u, [](Runtime &, AllegrexContext &c) { c.gpr[2] += 100u; });
    psprecomp::set_runtime_import_observer([](std::string_view library, std::uint32_t nid) { seen += library == "sceOne" && nid == 0x10u ? 1 : 1000; });
    runtime.invoke_import("sceOne", 0x10u, ctx);
    for (int i = 0; i < 2; ++i) runtime.invoke_import_cached(700u, "sceOne", 0x10u, ctx);
    check(ctx.gpr[2] == 21u && seen == 3, "the answer of that library, and who looks sees each");
    psprecomp::set_runtime_import_observer(nullptr);
    runtime.invoke_import_cached(3u, "sceTwo", 0x10u, ctx);
    check(ctx.gpr[2] == 121u && seen == 3 && !runtime.stopped(), "another place, another answer");
    runtime.invoke_import_cached(4u, "sceTwo", 0x11u, ctx);
    check(runtime.stopped() && runtime.stop_reason().find("sceTwo") != std::string::npos && runtime.stop_reason().find("0x00000011") != std::string::npos, "a function nobody answers stops and says which");
    runtime.clear_stop();
    check(!runtime.stopped() && runtime.stop_reason().empty(), "and it can go on");
    runtime.register_hle("sceTwo", 0x11u, [](Runtime &, AllegrexContext &c) { c.gpr[2] = 5u; });
    runtime.invoke_import_cached(4u, "sceTwo", 0x11u, ctx);
    check(ctx.gpr[2] == 5u && !runtime.stopped(), "once somebody answers it is found");
    runtime.unsupported(0x08801234u, 0x1CDu, "divided by zero");
    check(runtime.stopped() && runtime.stop_reason().find("0x08801234") != std::string::npos && runtime.stop_reason().find("divided by zero") != std::string::npos, "an instruction that stops");
    runtime.clear_stop();
}

int ticks = 0;
bool change = false;

void clock(Runtime &runtime) {
    AllegrexContext ctx{};
    const auto count = [&](int calls) {
        int lost = 0;
        for (int i = 0; i < calls; ++i) lost += !runtime.dispatch_boundary(ctx), runtime.chain_again();
        return lost;
    };
    check(count(1000) == 0 && ticks == 0, "without a clock nothing happens");
    psprecomp::set_runtime_starvation_hook([](Runtime &, AllegrexContext &) {
        ++ticks;
        if (change) psprecomp::set_runtime_thread_identity(ticks, "another");
    }, 10u);
    check(count(9) == 0 && ticks == 0, "not before its time");
    check(count(1) == 0 && ticks == 1, "at its time");
    check(count(25) == 0 && ticks == 3, "and again");
    change = true;
    check(count(5) == 1 && ticks == 4, "another thread had its turn");
    check(count(20) == 2 && ticks == 6, "each time");
    psprecomp::set_runtime_starvation_hook(nullptr, 0u);
    check(count(50) == 0 && ticks == 6, "the clock is stopped");
}

void threads() {
    psprecomp::set_runtime_thread_identity(500, "main");
    const auto main_thread = psprecomp::capture_runtime_execution_context();
    const auto turns = psprecomp::runtime_thread_switch_generation();
    psprecomp::set_runtime_thread_identity(500, "main");
    check(psprecomp::runtime_execution_context_matches(main_thread) && psprecomp::runtime_thread_switch_generation_matches(turns), "the same thread is no change");
    psprecomp::set_runtime_thread_identity(501, "sound");
    psprecomp::set_runtime_thread_identity(500, "main");
    check(!psprecomp::runtime_execution_context_matches(main_thread) && !psprecomp::runtime_thread_switch_generation_matches(turns), "to come back is not to have stayed");
}

void files(Runtime &runtime) {
    namespace fs = std::filesystem;
    const fs::path root = fs::temp_directory_path() / ("gt_runtime_test_" + std::to_string(getpid()));
    fs::create_directories(root / "PSP_GAME" / "UsrDir");
    std::ofstream(root / "PSP_GAME" / "UsrDir" / "Gt.Vol") << "x";
    runtime.set_game_root(root);
    const fs::path disc = fs::weakly_canonical(root), file = disc / "PSP_GAME" / "UsrDir" / "Gt.Vol";
    for (int i = 0; i < 2; ++i) {
        for (const char *name : {"disc0:/PSP_GAME/UsrDir/Gt.Vol", "disc0:/PSP_GAME/USRDIR/GT.VOL", "disc0:PSP_GAME\\usrdir\\gt.vol", "/PSP_GAME/./USRDIR//gt.vol", "psp_game/usrdir/GT.vol"})
            check(runtime.translate_path(name) == file, name);
    }
    check(runtime.translate_path("disc0:/PSP_GAME/USRDIR/new/File.bin") == disc / "PSP_GAME" / "UsrDir" / "new" / "File.bin", "what is not there gets its path");
    check(runtime.translate_path("ms0:/nothing/at all") == disc / "nothing" / "at all", "nor its directory");
    try {
        (void)runtime.translate_path("disc0:/PSP_GAME/../../etc/passwd");
        check(false, "a path does not leave the disc");
    } catch (const std::exception &) {
    }
    fs::remove_all(root);
}

}  // namespace

int main() {
    gt::GameWindow window;
    Runtime runtime(window.ram(), window.video());
    runtime.memory().store32(0x08900000u, 0x12345678u);
    check(runtime.memory().load32(0x48900000u) == 0x12345678u && runtime.memory().size() == 32u << 20u, "its memory is the window's");
    functions(runtime);
    imports(runtime);
    clock(runtime);
    threads();
    files(runtime);
    if (failures == 0) std::puts("runtime: ok");
    return failures == 0 ? 0 : 1;
}
