// gt_native — headless boot of Gran Turismo (PSP, UCES-01245) recompiled by the lcs-recomp framework.
//
// Phase 2a scaffolding for the decomp: load the user's decrypted EBOOT at the measured load base,
// register the generated code and the kernel HLE, and run from the module entry. No graphics, audio
// or input; see docs/superpowers/specs/2026-10-09-phase2a-recomp-boot-design.md.

#include "pad_record.hpp"
#include "diff_harness.hpp"
#include "direct_call.hpp"
#include "first_start.hpp"
#include "frontend.hpp"
#include "game_window.hpp"
#include "import_lists.hpp"
#include "iso_disc.hpp"
#include "lcs_profile.hpp"
#include "own_functions.hpp"
#include "platform/files.hpp"
#include "platform/modules.hpp"
#include "platform/scheduler.hpp"
#include "platform/turns.hpp"
#include "probes.hpp"
#include "psprecomp/common.hpp"
#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"
#include "gt/memory.hpp"
#include "texture_extract.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <limits>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <utility>

namespace psprecomp {
void register_generated_functions(Runtime &runtime);
} // namespace psprecomp

namespace {

constexpr std::uint32_t kLoadBase = 0x08804000u;  // measured in PPSSPP, docs/FACTS.md § Runtime

struct Options {
    std::filesystem::path game_root;  // --game: the image of the disc, or a folder with its files
    std::filesystem::path elf;        // --elf: the executable without the PSP's cipher; an image does not need it
    double max_seconds = 0.0;
    std::filesystem::path trace;  // import-call trace for tools/trace_compare.py; empty = off
    std::uint64_t trace_limit = 200'000u;  // lines written; later calls are only counted
#ifdef GT_WITHOUT_RECOMPILED
    gt::DecompMode decomp = gt::DecompMode::On;   // there is nothing else to run
#else
    gt::DecompMode decomp = gt::DecompMode::Off;  // --decomp off|on|diff (docs/agents/decomp-workflow.md)
#endif
    unsigned decomp_cases = 32u;                   // diff cases per decompiled function
    std::uint32_t memory_mb = 32u;  // --memory 32|64: the PSP's main memory, or what the later models had; the game's heap takes what is free
};

// Import trace: one line per import call, "<index> 0x<stub address>", in call order. The stub
// address is what PPSSPP's "Importing NAME : STUB" log lines name, so both traces can be compared
// without an external NID database. Plain globals because the observer is a function pointer.
std::FILE *g_trace = nullptr;
std::uint64_t g_trace_index = 0u;
bool g_abnormal_stop = false;  // the runtime stopped for a reason other than an expected end
std::uint64_t g_trace_limit = 0u;
std::map<std::pair<std::string, std::uint32_t>, std::uint32_t, std::less<>> g_stub_by_import;

void trace_call(std::uint32_t stub) {
    if (g_trace == nullptr) return;
    if (g_trace_index < g_trace_limit)
        std::fprintf(g_trace, "%llu 0x%08x\n", static_cast<unsigned long long>(g_trace_index), stub);
    ++g_trace_index;
}

void trace_import(std::string_view library, std::uint32_t nid) {
    gt::note_import();
    if (g_trace == nullptr) return;
    const auto it = g_stub_by_import.find(std::pair<std::string, std::uint32_t>(std::string(library), nid));
    trace_call(it != g_stub_by_import.end() ? it->second : 0u);
}

Options parse_options(int argc, char **argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        const bool has_value = i + 1 < argc;
        if (arg == "--game" && has_value) options.game_root = argv[++i];
        else if (arg == "--elf" && has_value) options.elf = argv[++i];
        else if (arg == "--max-seconds" && has_value) options.max_seconds = std::strtod(argv[++i], nullptr);
        else if (arg == "--trace" && has_value) options.trace = argv[++i];
        else if (arg == "--trace-limit" && has_value) options.trace_limit = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--decomp" && has_value) {
            if (!gt::parse_decomp_mode(argv[++i], options.decomp)) std::cerr << "gt_native: --decomp expects off|on|diff\n";
        }
        else if (arg == "--memory" && has_value) {
            const std::string_view size = argv[++i];
            if (size == "32" || size == "64") options.memory_mb = size == "64" ? 64u : 32u;
            else {
                std::cerr << "gt_native: --memory expects 32 or 64 (megabytes)\n";
                std::exit(2);
            }
        }
        else if (arg == "--decomp-cases" && has_value) options.decomp_cases = static_cast<unsigned>(std::strtoul(argv[++i], nullptr, 0));
        else std::cerr << "gt_native: ignoring argument \"" << arg << "\"\n";
    }
    return options;
}

// The disc and the executable. Without --game: the folder of tools/extract.py, and then the image of the last start.
void find_game(Options &options, const std::filesystem::path &program) {
    namespace fs = std::filesystem;
    const fs::path extracted = "extracted";
    std::error_code error;
    if (options.game_root.empty()) {
        options.game_root = extracted / "iso";
        if (!fs::is_directory(options.game_root, error)) {
            options.game_root = gt::first_start::last_disc(gt::first_start::data_folder());
            if (options.game_root.empty()) throw std::runtime_error("which game? --game FILE.iso, the image of your Gran Turismo disc");
        }
    }
    if (fs::is_directory(options.game_root, error)) {
        if (options.elf.empty()) options.elf = extracted / "EBOOT.elf";
        return;
    }
    const auto disc = std::make_shared<const gt::IsoDisc>(options.game_root);
    gt::host::play_from(disc);
    if (!options.elf.empty()) return;
    fs::path decrypter = program.parent_path() / "pspdecrypt";
    if (!fs::exists(decrypter, error)) decrypter = "tools/bin/pspdecrypt";
    int shown = -1;
    options.elf = gt::first_start::ready(*disc, gt::first_start::data_folder(), decrypter, [&](std::uint64_t done, std::uint64_t all) {
        const int part = static_cast<int>(done * 100u / std::max<std::uint64_t>(all, 1u));
        if (part / 10 != shown / 10 || shown < 0) std::cout << "Checking the disc: " << part << " %\n" << std::flush;
        shown = part;
    });
}

std::uint32_t user_arena_start(const psprecomp::Elf32Image &elf) {
    std::uint64_t image_end = 0u;
    for (std::size_t index = 0; index < elf.segments().size(); ++index) {
        const auto &segment = elf.segments()[index];
        if (segment.type != 1u) continue;  // PT_LOAD
        image_end = std::max<std::uint64_t>(image_end, std::uint64_t{elf.segment_runtime_address(index, kLoadBase)} + segment.memory_size);
    }
    return static_cast<std::uint32_t>((image_end + 0xFFu) & ~0xFFull);
}

} // namespace

int main(int argc, char **argv) {
    // Not a game run: names and writes the textures of GT.VOL's files (host/texture_extract.hpp).
    if (argc >= 2 && std::string_view(argv[1]) == "--texture-extract") return gt::texture_extract::run(argc - 1, argv + 1);
    Options options = parse_options(argc, argv);
    if (const char *record = std::getenv("GT_PAD_RECORD"); record != nullptr && *record != '\0') {
        // A recording becomes a gate route, and gate routes run without mods and with only the player's input
        // (pad route recorder spec § 1, § 4).
        const char *no_mods = std::getenv("GT_NO_MODS");
        if (no_mods == nullptr || std::string(no_mods) != "1") {
            std::cerr << "GT_PAD_RECORD needs GT_NO_MODS=1: gate routes run without mods (tools/record_route.sh sets it)\n";
            return 2;
        }
        const char *pad = std::getenv("GT_PAD"), *pad_file = std::getenv("GT_PAD_FILE"), *allow = std::getenv("GT_PAD_RECORD_ALLOW_SCRIPT");
        if (((pad != nullptr && *pad != '\0') || (pad_file != nullptr && *pad_file != '\0')) &&
            (allow == nullptr || std::string(allow) != "1")) {
            std::cerr << "GT_PAD_RECORD records the player's input: unset GT_PAD / GT_PAD_FILE (GT_PAD_RECORD_ALLOW_SCRIPT=1 for tests)\n";
            return 2;
        }
        gt::pad_record_start(options.decomp == gt::DecompMode::On ? "on" : options.decomp == gt::DecompMode::Diff ? "diff" : "off");
    }
    // Idle software-rasterizer workers park after a short spin instead of lcs-recomp's 262,144 pauses:
    // same frame times, half the CPU, and fewer late vblanks on a power-limited CPU (docs/FINDINGS.md).
    setenv("PSPRECOMP_RASTER_SPINS", "2048", 0);
    // lcs-recomp's static vertex cache hashes every cached draw's vertex bytes on the GE thread each frame to
    // reuse their decode; in GT's races that costs more than decoding them again (race, GPU mode: 77 -> 83
    // vblanks/s without it; docs/FINDINGS.md). PSPRECOMP_GE_VERTEX_CACHE=1 turns it back on.
    setenv("PSPRECOMP_GE_VERTEX_CACHE", "0", 0);
#ifdef GT_PLAIN_MEMORY
    std::optional<gt::GameWindow> window;  // until the end: the reports below look at the stacks in it
#endif
    try {
#ifdef GT_WITHOUT_RECOMPILED
        if (options.decomp != gt::DecompMode::On) throw std::runtime_error("this build has no recompiled code: only --decomp on");
#endif
        std::error_code program_error;
        find_game(options, argc > 0 ? std::filesystem::absolute(argv[0], program_error) : std::filesystem::path());
        auto elf = psprecomp::Elf32Image::from_file(options.elf);
#ifdef GT_PLAIN_MEMORY
        // The comparison runs copies of the process (fork), and the copies would share this memory.
        if (options.decomp == gt::DecompMode::Diff) throw std::runtime_error("this build is for playing: --decomp diff needs one without GT_PLAIN_MEMORY");
        window.emplace(options.memory_mb * 1024u * 1024u);
        psprecomp::Runtime runtime(window->ram(), window->video());
        // The local variables of the decompiled functions are in the threads' own stacks: where the game's addresses reach, and known to GuestMemory.
        runtime.memory().give(gt::GameWindow::kStacks, window->stacks());
        gt::turns::stacks_from(window->stacks());
#else
        if (options.decomp == gt::DecompMode::Diff && options.memory_mb != 32u) throw std::runtime_error("--decomp diff compares with the PSP's own memory: not with --memory");
        psprecomp::Runtime runtime(options.memory_mb * 1024u * 1024u);
#endif
        gt::use_memory(runtime.memory());
        runtime.set_game_root(options.game_root);

        const auto stats = elf.load_and_relocate(runtime.memory(), kLoadBase);
        std::cout << "Loaded " << options.elf.string() << " (" << stats.total << " relocations)\n";

        const auto module = elf.find_module_info(runtime.memory(), kLoadBase);
        if (!module) throw psprecomp::Error("PSP module info not found after relocation");
        const auto imports = elf.scan_imports(runtime.memory(), *module);
#ifdef GT_WITHOUT_RECOMPILED
        gt::register_own_functions(runtime, imports);
        std::cout << "Without recompiled code: " << runtime.function_count() << " functions of ours and imports\n";
#else
        psprecomp::register_generated_functions(runtime);
        std::cout << "Registered " << runtime.function_count() << " generated functions\n";
#endif

        std::error_code exe_error;
        gt::frontend_init(argc > 0 ? std::filesystem::absolute(argv[0], exe_error).parent_path()
                                   : std::filesystem::current_path());
        lcs::install_profile(runtime, user_arena_start(elf));
        gt::frontend_attach();
        lcs::set_wall_clock_limit(options.max_seconds);

        runtime.cpu().set_gpr(28, module->gp);
        gt::host::set_program(gt::own_module::describe(elf, *module, kLoadBase));

        // Which imports run in both runs of a case, which are recorded: host/import_lists.hpp.
        const auto &kReplaySafeNids = gt::replay_safe_nids();
        const auto &kRecordableNids = gt::recordable_nids();
        std::vector<gt::ImportStub> import_stubs;
        std::ofstream trace_names;
        if (!options.trace.empty()) trace_names.open(options.trace.string() + ".names", std::ios::trunc);
        for (const auto &import : imports) {
            g_stub_by_import[{import.library, import.nid}] = import.stub_address;
            gt::ImportStub stub;
            stub.address = import.stub_address;
            stub.name = import.library + "::" +
                        runtime.nids().resolve(import.library, import.nid).value_or(psprecomp::hex32(import.nid));
            if (!options.trace.empty()) {  // <trace>.names: what each stub address of the trace is
                trace_names << psprecomp::hex32(import.stub_address) << " " << stub.name << "\n";
            }
            stub.replay_safe = kReplaySafeNids.contains(import.nid);
            if (const auto recordable = kRecordableNids.find(import.nid); recordable != kRecordableNids.end()) {
                stub.recordable = true;
                stub.arg_mask = recordable->second;
            }
            if (const auto scripted = gt::scripted_nids().find(import.nid); scripted != gt::scripted_nids().end())
                stub.scripted = &scripted->second;
            if (const auto fallback = gt::scripted_fallback_nids().find(import.nid); fallback != gt::scripted_fallback_nids().end())
                stub.scripted_fallback = &fallback->second;
            import_stubs.push_back(std::move(stub));
        }
        gt::set_imports(std::move(import_stubs));
        if (!options.trace.empty()) {
            g_trace = std::fopen(options.trace.c_str(), "w");
            if (g_trace == nullptr) throw psprecomp::Error("cannot open trace file " + options.trace.string());
            g_trace_limit = options.trace_limit;
        }
        // One observer for both: the trace (when enabled) and the harness's import counter.
        psprecomp::set_runtime_import_observer(&trace_import);
        gt::watch_system_calls(&trace_call);  // and the calls that the decompiled code makes to the host's answers by name
        gt::install_probes(runtime);  // GT_PROBE=addr,... (debugging aid)
        gt::install_decompiled(runtime, options.decomp, options.decomp_cases);
        {  // native mods (gt_play only; the call is a no-op in gt_native). After install_decompiled so mod hooks wrap decompiled functions too.
            gt::frontend_load_mods(runtime, argc > 0 ? argv[0] : "",
                                   options.decomp != gt::DecompMode::Diff && !gt::synthetic_mode());
        }
        runtime.cpu().set_gpr(31, 0u);
        runtime.cpu().set_gpr(4, 0u);
        runtime.cpu().set_gpr(5, 0u);

        const std::uint32_t entry = elf.runtime_entry(kLoadBase);
        std::cout << "Running from entry " << psprecomp::hex32(entry) << "\n" << std::flush;
        gt::threads::run_threads(runtime, entry);
        lcs::ge_worker_shutdown();
        if (runtime.stopped()) {
            std::cout << "Runtime stopped: " << runtime.stop_reason() << "\n";
            // Only the wall-clock bound and the game ending itself or its threads are expected ends; any other
            // stop (a decompiled call to a non-function, a deadlock...) cut the run short, and a
            // diff run that stopped early has not compared what it should have.
            const std::string &reason = runtime.stop_reason();
            g_abnormal_stop = !reason.starts_with("Wall-clock limit reached") && reason != "All PSP threads completed" &&
                              reason != gt::own_module::kEnded &&
                              reason != "Display window closed" &&  // the player: gt_native has no window
                              reason != "Pad script done" &&  // GT_PAD_EXIT_AFTER
                              reason != "Synthetic cases done";  // GT_SYNTH
        }
        gt::frontend_shutdown();
        psprecomp::set_runtime_import_observer(nullptr);
        if (g_trace != nullptr) {
            std::fclose(g_trace);
            std::cout << "Traced " << g_trace_index << " import calls to " << options.trace.string() << "\n";
        }
    } catch (const std::exception &ex) {
        std::cerr << "gt_native error: " << ex.what() << "\n";
        gt::probe_report();
        const int decomp_status = gt::decomp_report();  // a mismatch (2) wins over the crash (1)
        return decomp_status != 0 ? decomp_status : 1;
    }
    gt::probe_report();
    const int decomp_status = gt::decomp_report();  // a mismatch (2) wins over an early stop (3)
    return decomp_status != 0 ? decomp_status : (g_abnormal_stop ? 3 : 0);
}
