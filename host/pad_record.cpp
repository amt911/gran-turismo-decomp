// GT_PAD_RECORD: see pad_record.hpp.
#include "pad_record.hpp"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>

namespace gt {

PadRecorder::PadRecorder(std::ostream &out, const std::string &header) : out_(out) {
    out_ << "# gt-pad-record 1 " << header << '\n' << std::flush;
}

void PadRecorder::pad(std::uint64_t vblank, std::uint32_t buttons, std::uint8_t x, std::uint8_t y) {
    if (any_ && buttons == buttons_ && x == x_ && y == y_) return;
    any_ = true;
    buttons_ = buttons;
    x_ = x;
    y_ = y;
    char hex[9];
    std::snprintf(hex, sizeof hex, "%08x", buttons);
    out_ << "P " << vblank << ' ' << hex << ' ' << static_cast<unsigned>(x) << ' ' << static_cast<unsigned>(y) << '\n'
         << std::flush;
}

void PadRecorder::seek(std::uint64_t vblank, std::uint64_t offset) {
    char hex[24];
    std::snprintf(hex, sizeof hex, "0x%llx", static_cast<unsigned long long>(offset));
    out_ << "S " << vblank << ' ' << hex << '\n' << std::flush;
}

namespace {
std::mutex g_mutex;  // the pad read (main thread) and seeks (I/O HLEs) can come from different threads
std::unique_ptr<std::ofstream> g_file;
std::unique_ptr<PadRecorder> g_recorder;

std::string env_or(const char *name, const char *fallback) {
    const char *value = std::getenv(name);
    return value != nullptr && *value != '\0' ? value : fallback;
}
}  // namespace

bool pad_record_start(const std::string &decomp) {
    const char *path = std::getenv("GT_PAD_RECORD");
    if (path == nullptr || *path == '\0') return false;
    std::lock_guard lock(g_mutex);
    g_file = std::make_unique<std::ofstream>(path);
    if (!*g_file) {
        std::fprintf(stderr, "GT_PAD_RECORD: cannot write %s\n", path);
        std::fflush(stderr);
        std::_Exit(2);
    }
#ifdef GT_GIT_DESCRIBE
    const std::string git = GT_GIT_DESCRIBE;
#else
    const std::string git = "unknown";
#endif
    // save=user: the session started from the user's save (a save_* route); empty / none: a fresh boot.
    const std::string dir = env_or("GT_SAVEDATA_DIR", "");
    std::error_code error;
    const std::string save = dir.empty() ? "none"
                             : std::filesystem::exists(std::filesystem::path(dir) / "UCES01245-GAMEDAT", error) ? "user"
                                                                                                                   : "empty";
    const std::string header = "git=" + git + " save=" + save + " clock=" + env_or("GT_FIXED_CLOCK", "none") +
                               " decomp=" + decomp;
    g_recorder = std::make_unique<PadRecorder>(*g_file, header);
    return true;
}

void pad_record_pad(std::uint64_t vblank, std::uint32_t buttons, std::uint8_t x, std::uint8_t y) {
    std::lock_guard lock(g_mutex);
    if (g_recorder) g_recorder->pad(vblank, buttons, x, y);
}

void pad_record_seek(std::uint64_t vblank, std::uint64_t offset) {
    std::lock_guard lock(g_mutex);
    if (g_recorder) g_recorder->seek(vblank, offset);
}

}  // namespace gt
