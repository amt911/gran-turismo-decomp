// Unit tests for gt::type_notes (host/type_notes.cpp). Plain executable, run by CTest.
#include "gt/memory_access.hpp"
#include "type_notes.hpp"

#include <cstdio>
#include <sstream>

int main() {
    using gt::type_notes::note;
    gt::Memory memory;
    constexpr std::uint32_t kFirst = 0x09000000u, kSecond = 0x09000100u, kPlain = 0x09000200u;
    memory.store32(kFirst, 0x08CC1F60u);
    memory.store32(kSecond, 0x08CC2000u);
    memory.store32(kPlain, 0x12345678u);

    note(memory, 0x08940000u, {kFirst, 7u, 0u, 0u, 0u, 0u, 0u, 0u});
    note(memory, 0x08940000u, {kSecond, kPlain, 0x08CC1F60u, 0u, 0u, 0u, 0u, 0u});  // a number, an object without a table, a table itself
    note(memory, 0x08940000u, {kFirst, 0xFFFFFFFFu, kFirst + 2u, 0u, 0u, 0u, 0u, 0u});  // no address, and one that is not aligned
    note(memory, 0x08940100u, {0u, 0u, 0u, 0u, 0u, 0u, 0u, kSecond});
    std::ostringstream text;
    gt::type_notes::write(text);
    const char *expected = "08940000 0 08CC1F60 2\n08940000 0 08CC2000 1\n08940100 7 08CC2000 1\n";
    if (text.str() != expected) {
        std::fprintf(stderr, "FAIL: got\n%sexpected\n%s", text.str().c_str(), expected);
        return 1;
    }
    std::puts("type_notes: ok");
    return 0;
}
