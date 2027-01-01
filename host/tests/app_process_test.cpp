// The game as another program (host/app/process.hpp). This same program is the child: with arguments it says what it was given.
#include "app/process.hpp"

#include <chrono>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <thread>

namespace {

int failures = 0;
void check(bool good, const char *what, int line) {
    if (!good) ++failures, std::cerr << "line " << line << ": " << what << "\n";
}
#define CHECK(x) check((x), #x, __LINE__)

int child(int argc, char **argv) {
    const std::string does = argv[1];
    if (does == "signal") std::raise(SIGKILL);
    if (does == "slow") std::this_thread::sleep_for(std::chrono::milliseconds(300));
    std::ofstream out(std::getenv("GT_TEST_OUT"));
    for (int i = 1; i < argc; ++i) out << "<" << argv[i] << ">";
    out << std::getenv("GT_TEST_WORD") << "|" << (std::getenv("GT_TEST_KEPT") != nullptr ? std::getenv("GT_TEST_KEPT") : "");
    return 7;
}

int wait(gt::app::Process &process) {
    for (int i = 0; i < 5000; ++i) {
        if (const auto code = process.ended()) return *code;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return -1;
}

}  // namespace

int main(int argc, char **argv) {
    if (argc > 1) return child(argc, argv);
    std::string folder = (std::filesystem::temp_directory_path() / "gt-process-XXXXXX").string();
    if (mkdtemp(folder.data()) == nullptr) return 2;
    const std::string out = folder + "/out";
    const std::filesystem::path self = std::filesystem::read_symlink("/proc/self/exe");
    setenv("GT_TEST_WORD", "old", 1), setenv("GT_TEST_KEPT", "kept", 1);

    gt::app::Process process;
    CHECK(!process.running() && !process.ended());
    process.start(self, {"slow", "two words", "\"quoted\" $HOME `id`", "", "ñ.iso"}, {{"GT_TEST_OUT", out}, {"GT_TEST_WORD", "new; = word"}});
    CHECK(process.running() && !process.ended());
    try {
        process.start(self, {"x"}, {});
        CHECK(false);
    } catch (const std::runtime_error &) {
    }
    CHECK(wait(process) == 7);
    CHECK(!process.running() && !process.ended());
    std::ifstream file(out);
    CHECK(std::string(std::istreambuf_iterator<char>(file), {}) == "<slow><two words><\"quoted\" $HOME `id`><><ñ.iso>new; = word|kept");
    process.start(self, {"signal"}, {});
    CHECK(wait(process) == 128 + SIGKILL);
    try {
        process.start(folder + "/not there", {}, {});
        CHECK(false);
    } catch (const std::runtime_error &error) {
        CHECK(std::string(error.what()).find("not there") != std::string::npos);
    }
    CHECK(!process.running());
    std::filesystem::remove_all(folder);
    std::cout << (failures == 0 ? "app_process tests passed\n" : "app_process tests FAILED\n");
    return failures == 0 ? 0 : 1;
}
