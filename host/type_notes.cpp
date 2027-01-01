#include "gt/memory_access.hpp"
#include "type_notes.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <ostream>
#include <tuple>

namespace gt::type_notes {
namespace {

using Note = std::tuple<std::uint32_t, unsigned, std::uint32_t>;  // function, parameter, table

std::map<Note, std::uint64_t> &notes() {
    static std::map<Note, std::uint64_t> all;
    return all;
}

const char *path() {
    static const char *const text = std::getenv("GT_TYPE_NOTES");
    return text;
}

} // namespace

bool enabled() { return path() != nullptr && *path() != '\0'; }

void note(const gt::Memory &memory, std::uint32_t function, const std::array<std::uint32_t, 8> &arguments) {
    for (unsigned parameter = 0u; parameter < arguments.size(); ++parameter) {
        const std::uint32_t object = arguments[parameter];
        if (object == 0u || (object & 3u) != 0u || !memory.contains(object, 4u)) continue;
        const std::uint32_t table = memory.load32(object);
        if ((table & 3u) == 0u && table >= kTablesStart && table < kTablesEnd) ++notes()[{function, parameter, table}];
    }
}

void write(std::ostream &out) {
    for (const auto &[what, count] : notes()) {
        char line[64];
        std::snprintf(line, sizeof line, "%08X %u %08X %llu\n", std::get<0>(what), std::get<1>(what), std::get<2>(what), static_cast<unsigned long long>(count));
        out << line;
    }
}

void save() {
    if (!enabled()) return;
    std::ofstream out(path());
    write(out);
}

} // namespace gt::type_notes
