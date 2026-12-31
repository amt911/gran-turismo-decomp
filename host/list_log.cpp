#include "gt/memory_access.hpp"
#include "list_log.hpp"

#include "list_walk.hpp"

#include <cinttypes>
#include <cstdlib>
#include <optional>

namespace gt {

void ListLog::add(const gt::Memory &memory, std::uint32_t list, std::uint64_t vblank) {
    std::uint64_t hash = 0xCBF29CE484222325u;  // FNV-1a, a word at a time
    const ListWalk walk = walk_list(memory, list, [&](std::uint32_t, std::uint32_t word) { hash = (hash ^ word) * 0x100000001B3u; });
    static const char *const kEnds[] = {"finished", "too long", "outside the memory"};
    std::fprintf(file_, "%lld vblank %" PRIu64 " list %08X words %u hash %016" PRIX64 " %s", lists_, vblank, list, walk.words, hash,
                 kEnds[static_cast<int>(walk.end)]);
    if (walk.without_base != 0u) std::fprintf(file_, ", %u without a base", walk.without_base);
    std::fputc('\n', file_);
    if (lists_++ == words_)
        walk_list(memory, list, [&](std::uint32_t address, std::uint32_t word) { std::fprintf(file_, "    %08X %08X\n", address, word); });
    std::fflush(file_);  // a run that is stopped leaves what it had
}

void log_list(const gt::Memory &memory, std::uint32_t list, std::uint64_t vblank) {
    static std::optional<ListLog> log = []() -> std::optional<ListLog> {
        const char *path = std::getenv("GT_LIST_LOG"), *words = std::getenv("GT_LIST_WORDS");
        if (path == nullptr || *path == '\0') return std::nullopt;
        std::FILE *file = std::fopen(path, "w");
        if (file == nullptr) {
            std::fprintf(stderr, "[ge] GT_LIST_LOG: cannot write %s\n", path);
            std::exit(2);  // a comparison without its record must not pass
        }
        return ListLog(file, words != nullptr ? std::strtoll(words, nullptr, 0) : -1ll);
    }();
    if (log) log->add(memory, list, vblank);
}

} // namespace gt
