#include "first_start.hpp"

#include <openssl/evp.h>

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <spawn.h>
#include <stdexcept>
#include <sys/wait.h>
#include <vector>

extern char **environ;

namespace gt::first_start {
namespace {

namespace fs = std::filesystem;
constexpr const char *kExecutable = "PSP_GAME/SYSDIR/EBOOT.BIN";
constexpr std::size_t kRead = 1u << 20u;

// What the last good start knew of its image. The size and the date say whether it is still the same file, without reading a gigabyte.
struct Known {
    std::string sha1, path;
    std::uint64_t bytes{};
    std::int64_t written{};
    bool operator==(const Known &) const = default;
};

Known seen_now(const fs::path &image) {
    return {"", fs::absolute(image).string(), fs::file_size(image), static_cast<std::int64_t>(fs::last_write_time(image).time_since_epoch().count())};
}

Known remembered(const fs::path &data) {
    Known known;
    std::ifstream file(data / "disc.txt");
    file >> known.sha1 >> known.bytes >> known.written >> std::ws;
    std::getline(file, known.path);
    return file ? known : Known{};
}

// Under another name first: a start that is cut in the middle leaves nothing that looks good.
void remember(const fs::path &data, const Known &known) {
    const fs::path part = data / "disc.txt.part";
    if (!(std::ofstream(part) << known.sha1 << ' ' << known.bytes << ' ' << known.written << '\n' << known.path << '\n')) throw std::runtime_error("cannot write in " + data.string());
    fs::rename(part, data / "disc.txt");
}

std::string sha1_of_file(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return file ? sha1_of(file) : std::string();
}

void copy_out(const IsoDisc &disc, const IsoDisc::Entry &entry, const fs::path &to) {
    std::vector<char> data(entry.bytes);
    std::ifstream image(disc.image(), std::ios::binary);
    image.seekg(static_cast<std::streamoff>(entry.start));
    if (!image.read(data.data(), static_cast<std::streamsize>(data.size()))) throw std::runtime_error(disc.image().string() + ": cannot be read");
    std::ofstream file(to, std::ios::binary);
    if (!file.write(data.data(), static_cast<std::streamsize>(data.size())) || !file.flush()) throw std::runtime_error("cannot write in " + to.parent_path().string());
}

void run(const fs::path &program, const fs::path &output, const fs::path &input) {
    const std::string name = program.string(), to = output.string(), from = input.string(), flag = "-o";
    char *const arguments[] = {const_cast<char *>(name.c_str()), const_cast<char *>(flag.c_str()), const_cast<char *>(to.c_str()), const_cast<char *>(from.c_str()), nullptr};
    pid_t child = 0;
    int status = 0;
    if (posix_spawn(&child, name.c_str(), nullptr, nullptr, arguments, environ) != 0) throw std::runtime_error("cannot run " + name);
    if (waitpid(child, &status, 0) != child || !WIFEXITED(status) || WEXITSTATUS(status) != 0) throw std::runtime_error(name + " could not read the game's executable");
}

}  // namespace

std::string sha1_of(std::istream &data, const std::function<void(std::uint64_t)> &progress) {
    const std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> sum(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    if (sum == nullptr || EVP_DigestInit_ex(sum.get(), EVP_sha1(), nullptr) != 1) throw std::runtime_error("no SHA1 in this system");
    std::vector<char> piece(kRead);
    std::uint64_t done = 0u;
    while (data.read(piece.data(), static_cast<std::streamsize>(piece.size())), data.gcount() > 0) {
        EVP_DigestUpdate(sum.get(), piece.data(), static_cast<std::size_t>(data.gcount()));
        done += static_cast<std::uint64_t>(data.gcount());
        if (progress) progress(done);
    }
    if (data.bad()) throw std::runtime_error("it could not be read to its end");  // the disk went away: it says nothing of what the file is
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned length = 0u;
    EVP_DigestFinal_ex(sum.get(), digest, &length);
    std::string text;
    for (unsigned i = 0u; i < length; ++i) text += "0123456789abcdef"[digest[i] >> 4u], text += "0123456789abcdef"[digest[i] & 15u];
    return text;
}

fs::path data_folder() {
    if (const char *data = std::getenv("XDG_DATA_HOME"); data != nullptr && *data == '/') return fs::path(data) / "turismo-pc";
    const char *home = std::getenv("HOME");
    if (home == nullptr || *home == '\0') throw std::runtime_error("no folder for the player's data: HOME is not set");
    return fs::path(home) / ".local/share/turismo-pc";
}

fs::path ready(const IsoDisc &disc, const fs::path &data, const fs::path &decrypter, const Progress &progress, const Hashes &hashes) {
    fs::create_directories(data);
    Known now = seen_now(disc.image());
    now.sha1 = hashes.image;
    if (now != remembered(data)) {
        std::ifstream image(disc.image(), std::ios::binary);
        if (!image) throw std::runtime_error(disc.image().string() + ": cannot be read");
        std::uint64_t read = 0u;
        const std::string found = sha1_of(image, [&](std::uint64_t done) { if (read = done; progress) progress(done, now.bytes); });
        if (read != now.bytes) throw std::runtime_error(disc.image().string() + ": it could not be read to its end");
        if (found != hashes.image)
            throw std::runtime_error(disc.image().string() + " is not the game that this program knows: Gran Turismo for PSP, European version 2.00 (UCES-01245), SHA1 " + hashes.image +
                                     ". This one has " + found);
    }
    const fs::path elf = data / "EBOOT.elf";
    if (sha1_of_file(elf) != hashes.elf) {
        const IsoDisc::Entry *executable = disc.find(kExecutable);
        if (executable == nullptr || executable->directory) throw std::runtime_error(disc.image().string() + " has no " + kExecutable);
        const fs::path closed = data / "EBOOT.BIN.part", open = data / "EBOOT.elf.part";
        const auto clean = [&] {
            std::error_code error;
            fs::remove(closed, error), fs::remove(open, error);
        };
        clean();
        try {
            copy_out(disc, *executable, closed);
            run(decrypter, open, closed);
            if (sha1_of_file(open) != hashes.elf) throw std::runtime_error(decrypter.string() + " gave an executable that is not the game's");
            fs::rename(open, elf);
        } catch (...) {
            clean();
            throw;
        }
        clean();
    }
    remember(data, now);
    return elf;
}

fs::path remembered_disc(const fs::path &data) { return remembered(data).path; }

fs::path last_disc(const fs::path &data) {
    const fs::path image = remembered_disc(data);
    std::error_code error;
    return !image.empty() && fs::is_regular_file(image, error) ? image : fs::path();
}

}  // namespace gt::first_start
