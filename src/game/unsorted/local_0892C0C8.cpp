// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct ByteRun {
    u8 destination;
    u8 source;
    u8 count;
    u8 kind;
};

constexpr ByteRun kByteRuns[] = {
    {0, 1, 1, 0}, {2, 10, 1, 0}, {8, 8, 1, 1}, {1, 0, 1, 0}, {16, 11, 15, 0}, {9, 6, 1, 1}, {31, 26, 1, 0}, {32, 39, 6, 0}, {48, 45, 6, 0}, {64, 57, 5, 0}, {10, 6, 1, 1}, {69, 62, 1, 0}, {40, 63, 6, 0}, {56, 69, 6, 0}, {72, 81, 5, 0}, {11, 4, 1, 1}, {77, 86, 1, 0}, {92, 2, 7, 0}, {12, 6, 1, 1}, {99, 9, 1, 0}, {80, 27, 12, 0}, {3, 87, 2, 0}, {15, 8, 1, 1}, {5, 89, 2, 0}, {148, 91, 16, 0}, {164, 115, 8, 0}, {100, 0, 10, 2}, {110, 13, 5, 2}, {120, 10, 1, 2}, {121, 12, 1, 2}, {122, 11, 1, 2}
};

u32 convert_record(Game &game, u32 destination, u32 first_source, u32 second_source) {
    u32 last_read = 0u;
    for (const ByteRun &run : kByteRuns) {
        for (u32 index = 0u; index < run.count; ++index) {
            if (run.kind == 1u) {
                put8(game, destination + run.destination + index, run.source);
            } else {
                last_read = u8_at(game, (run.kind == 0u ? first_source : second_source) + run.source + index);
                put8(game, destination + run.destination + index, last_read);
            }
        }
    }
    return last_read;
}

} // namespace

// 0x0892C0C8(dest, source, second source) and 0x0892DD3C(object, dest, source, second source).
GT_FUNCTION(0x0892C0C8u, convert_record_2, Void, (Game &game, u32 destination, u32 first_source, u32 second_source)) {
    (void)(convert_record(game, destination, first_source, second_source));
}

GT_FUNCTION(0x0892DD3Cu, convert_record_3, Void, (Game &game, u32, u32 destination, u32 first_source, u32 second_source)) {
    (void)(convert_record(game, destination, first_source, second_source));
}

} // namespace gt::game
