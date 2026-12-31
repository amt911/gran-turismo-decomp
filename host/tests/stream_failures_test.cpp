// What the C++ library's streams leave when something throws inside them, with the game's own code for all of it: the throw, the catch and the streams. No route
// makes a stream fail, and the gate stops at the throw, so this is the only thing that runs the handlers. What is expected is read from the original's handlers:
// the stream is bad; the exception goes on only when the stream's owner asked for that; a stream that keeps nothing back writes at the end, but not with an exception on its way.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"

#include <cstdio>
#include <functional>
#include <map>
#include <vector>

using gt::Game;
using std::uint32_t;
using namespace gt::game;

namespace {

constexpr uint32_t kStack = 0x09F00000u, kStream = 0x09000000u, kState = kStream + 0x40u, kMethods = 0x09001010u;  // the word before the methods: where the state is
constexpr uint32_t kBuffer = 0x09002000u, kBufferMethods = 0x09002100u, kFacet = 0x09003000u, kFacetMethods = 0x09003100u;
constexpr uint32_t kText = 0x09004000u, kPlace = 0x09005000u, kObject = 0x09006050u, kType = 0x09006100u, kOther = 0x09007000u;
constexpr uint32_t kThrows = 0x09100000u, kSyncs = 0x09100010u, kDeleted = 0x08B62450u;
constexpr uint32_t kBad = 1u, kEnd = 2u, kFailed = 4u, kAlwaysWrites = 0x2000u, kNone = 0xFFFFFFFFu;

int failures = 0;
unsigned thrown = 0, synced = 0, deleted = 0;

void throws(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ++thrown;
    Game game{rt, ctx};
    auto &memory = rt.memory();
    const uint32_t uncaught = get_exception_globals(game) + 4u;
    memory.store32(uncaught, memory.load32(uncaught) + 1u);  // as who makes the exception
    memory.store32(kObject - 0x50u + 0x14u, 0u);
    throw_exception(game, kObject, kType, 0u);
    std::fprintf(stderr, "FAIL: the throw came back\n"), std::exit(1);
}
void syncs(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ++synced, ctx.gpr[2] = 0u, ctx.pc = ctx.gpr[31]; }
void deletes(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ++deleted, ctx.pc = ctx.gpr[31]; }

// The library's own way to throw, std::bad_cast for a facet that the locale has not: what it takes from the program's memory comes from here.
constexpr uint32_t kMalloc = 0x08B35DA0u, kFreeCharacters = 0x08C74884u, kFloatReader = 0x08C69534u, kNumberCacheMethods = 0x08CDBAD8u, kUnfinished = 0x09100020u;
constexpr uint32_t kLocale = 0x09008000u, kSlots = 0x09008100u, kRoom = 0x09200000u;
uint32_t room = kRoom;
unsigned characters = 0, unfinished = 0;
void gives_room(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const uint32_t bytes = ctx.gpr[4];
    ctx.gpr[2] = room, room += (bytes + 15u) & ~15u, ctx.pc = ctx.gpr[31];
}
void answers(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = 0u, ctx.pc = ctx.gpr[31]; }
void frees_characters(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ++characters, ctx.pc = ctx.gpr[31]; }
void deletes_unfinished(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ++unfinished, ctx.pc = ctx.gpr[31]; }
void by_address(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static const auto functions = [] {
        std::map<uint32_t, gt::DecompiledFn> all;
        for (const auto &function : gt::decompiled_functions()) all.emplace(function.address, function.fn);
        return all;
    }();
    const uint32_t address = ctx.pc;
    gt::run_decompiled(rt, ctx, functions.at(address), address);
}

struct Case {
    const char *name;
    std::function<uint32_t(Game &)> call;
    uint32_t gives = kStream, bits = kBad;  // when it goes on: what it gives back and the state that it leaves
    bool writes = false;                    // it closes a sentry, which writes
    bool sync_throws = false;               // what fails is the writing itself
    uint32_t fails_with = kBad;             // the bit that the handler sets, and that the owner may ask to hear about
};

} // namespace

int main() {
    psprecomp::Runtime rt;
    gt::use_memory(rt.memory());
    gt::exceptions_in_cpp = true;
    for (const auto &function : gt::decompiled_functions()) {
        gt::allow_direct_calls(function.address);
        rt.register_function(function.address, &by_address, function.name);
    }
    for (const uint32_t ours : {kMalloc, kFreeCharacters}) gt::hold_direct_calls(ours, true);
    rt.register_function(kMalloc, &gives_room, "gives_room"), rt.register_function(kFreeCharacters, &frees_characters, "frees_characters");
    rt.register_function(kUnfinished, &deletes_unfinished, "deletes_unfinished");
    for (const uint32_t interrupts : {0x08C7A888u, 0x08C7A8A8u}) rt.register_function(interrupts, &answers, "interrupts");  // off and on again
    rt.register_function(kThrows, &throws, "throws"), rt.register_function(kSyncs, &syncs, "syncs"), rt.register_function(kDeleted, &deletes, "deletes");
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = kStack;
    Game game{rt, ctx};
    auto &memory = rt.memory();
    memory.store32(kType + 4u, kType + 8u), memory.store32(kType + 8u, 0x00633361u);

    const std::vector<Case> cases{
        {"write_integer_to_stream", [](Game &g) { return write_integer_to_stream(g, kStream, 5u); }, kStream, kBad, true},
        {"write_unsigned_long_to_stream", [](Game &g) { return write_unsigned_long_to_stream(g, kStream, 5u); }, kStream, kBad, true},
        {"write_bool_to_stream", [](Game &g) { return write_bool_to_stream(g, kStream, 1u); }, kStream, kBad, true},
        {"write_int64_to_stream", [](Game &g) { return write_int64_to_stream(g, kStream, 0u, 5u, 0u); }, kStream, kBad, true},
        {"write_unsigned_int64_to_stream", [](Game &g) { return write_unsigned_int64_to_stream(g, kStream, 0u, 5u, 0u); }, kStream, kBad, true},
        {"write_double_to_stream", [](Game &g) { return write_double_to_stream(g, kStream, 0u, 5u, 0u); }, kStream, kBad, true},
        {"write_long_double_to_stream", [](Game &g) { return write_long_double_to_stream(g, kStream, 0u, 5u, 0u); }, kStream, kBad, true},
        {"write_pointer_to_stream", [](Game &g) { return write_pointer_to_stream(g, kStream, 5u); }, kStream, kBad, true},
        {"insert_stream_buffer", [](Game &g) { return insert_stream_buffer(g, kStream, kOther); }, kStream, kBad, true},
        {"put_character_2", [](Game &g) { return put_character_2(g, kStream, 'a'); }, kStream, kBad, true},
        {"write_characters_2", [](Game &g) { return write_characters_2(g, kStream, kText, 3u); }, kStream, kBad, true},
        {"insert_character_2", [](Game &g) { return insert_character_2(g, kStream, 'a'); }, kStream, kBad, true},
        {"insert_c_string", [](Game &g) { return insert_c_string(g, kStream, kText); }, kStream, kBad, true},
        {"flush_stream", [](Game &g) { return flush_stream(g, kStream); }, kStream, kBad, false, true},
        {"flush_stream_buffer", [](Game &g) { return flush_stream_buffer(g, kStream); }, kNone, kBad, false, true},
        {"get_stream_position", [](Game &g) { return get_stream_position(g, kPlace, kStream); }, kPlace},
        {"get_stream_position_2", [](Game &g) { return get_stream_position_2(g, kPlace, kStream); }, kPlace},
        {"read_pointer_from_stream", [](Game &g) { return read_pointer_from_stream(g, kStream, kPlace); }},
        {"read_long_double_from_stream", [](Game &g) { return read_long_double_from_stream(g, kStream, kPlace); }},
        {"read_double_from_stream", [](Game &g) { return read_double_from_stream(g, kStream, kPlace); }},
        {"read_float_from_stream", [](Game &g) { return read_float_from_stream(g, kStream, kPlace); }},
        {"read_unsigned_int64_from_stream", [](Game &g) { return read_unsigned_int64_from_stream(g, kStream, kPlace); }},
        {"read_int64_from_stream", [](Game &g) { return read_int64_from_stream(g, kStream, kPlace); }},
        {"read_unsigned_long_from_stream", [](Game &g) { return read_unsigned_long_from_stream(g, kStream, kPlace); }},
        {"read_long_from_stream", [](Game &g) { return read_long_from_stream(g, kStream, kPlace); }},
        {"read_unsigned_int_from_stream", [](Game &g) { return read_unsigned_int_from_stream(g, kStream, kPlace); }},
        {"read_int_from_stream", [](Game &g) { return read_int_from_stream(g, kStream, kPlace); }},
        {"read_short_from_stream", [](Game &g) { return read_short_from_stream(g, kStream, kPlace); }},
        {"read_unsigned_short_from_stream", [](Game &g) { return read_unsigned_short_from_stream(g, kStream, kPlace); }},
        {"read_bool_from_stream", [](Game &g) { return read_bool_from_stream(g, kStream, kPlace); }},
        {"read_character", [](Game &g) { return read_character(g, kStream, kPlace); }},
        {"read_character_2", [](Game &g) { return read_character_2(g, kStream, kPlace); }, kStream, kBad | kFailed},
        {"write_characters", [](Game &g) { return write_characters(g, kStream, kText, 3u); }},
        {"read_available_characters", [](Game &g) { return read_available_characters(g, kStream, kPlace, 3u); }, 0u},
        {"putback_character", [](Game &g) { return putback_character(g, kStream, 'a'); }},
        {"unget_character", [](Game &g) { return unget_character(g, kStream); }},
        {"peek_character_2", [](Game &g) { return peek_character_2(g, kStream); }, kNone},
        {"read_stream_byte_and_set_flags", [](Game &g) { return read_stream_byte_and_set_flags(g, kStream); }, kNone, kBad | kFailed},
        {"ignore_character", [](Game &g) { return ignore_character(g, kStream); }},
        {"ignore_characters", [](Game &g) { return ignore_characters(g, kStream, 3u); }},
        {"ignore_until_delimiter", [](Game &g) { return ignore_until_delimiter(g, kStream, 3u, 'a'); }},
        {"read_until_delimiter", [](Game &g) { return read_until_delimiter(g, kStream, kPlace, 3, 'a'); }, kStream, kBad | kFailed},
        {"get_line", [](Game &g) { return get_line(g, kStream, kPlace, 3, 'a'); }, kStream, kBad | kFailed},
        {"read_into_sink_until_delimiter", [](Game &g) { return read_into_sink_until_delimiter(g, kStream, kOther, 'a'); }, kStream, kBad | kFailed},
        {"write_stream_buffer", [](Game &g) { return write_stream_buffer(g, kStream, kOther); }, kStream, kFailed, false, false, kFailed},
    };

    for (const Case &one : cases) {
        for (const bool goes_on : {false, true}) {
            for (uint32_t at = kStream; at < kStream + 0x200u; at += 4u) memory.store32(at, 0u);
            for (uint32_t at = 0u; at < 0x100u; at += 4u) {
                memory.store32(kBufferMethods + at, kThrows), memory.store32(kFacetMethods + at, kThrows), memory.store32(kPlace + at, 0u);
                memory.store32(kBuffer + at, 0u), memory.store32(kOther + at, 0u);
            }
            if (!one.sync_throws) memory.store32(kBufferMethods + 0x18u, kSyncs);
            memory.store32(kStream, kMethods), memory.store32(kMethods - 0xCu, kState - kStream);
            memory.store32(kState + 0xCu, one.writes ? kAlwaysWrites : 0u);
            memory.store32(kState + 0x10u, goes_on ? one.fails_with : 0u);
            memory.store32(kState + 0x74u, 0x0120u), memory.store32(kState + 0x78u, kBuffer);
            memory.store32(kState + 0x80u, kFacet), memory.store32(kState + 0x84u, kFacet);
            memory.store32(kBuffer, kBufferMethods), memory.store32(kFacet, kFacetMethods), memory.store32(kOther, kBufferMethods);
            memory.store32(kText, 0x00636261u);
            thrown = synced = deleted = 0u;
            const uint32_t globals = get_exception_globals(game);
            uint32_t gave = 0u, seen = 0u, object = 0u;
            unsigned synced_on_the_way = 0u;
            const auto call = [&] {
                try {
                    gave = one.call(game);
                } catch (const std::exception &error) {
                    std::fprintf(stderr, "FAIL: %s: %s: %s\n", one.name, error.what(), rt.stop_reason().c_str()), std::exit(1);
                }
            };
            gt::catching(game, call, [&](uint32_t exception) {
                seen = exception, synced_on_the_way = synced;
                object = begin_catch(game, exception);
                end_catch(game);
            });
            const uint32_t state = memory.load32(kState + 0x14u);
            const auto check = [&](bool condition, const char *what, uint32_t is) {
                if (condition) return;
                std::fprintf(stderr, "FAIL: %s, %s: %s (0x%X)\n", one.name, goes_on ? "goes on" : "stays", what, is);
                ++failures;
            };
            check(thrown == 1u, "throws once", thrown);
            check(memory.load32(globals) == 0u && memory.load32(globals + 4u) == 0u, "no exception is left open", memory.load32(globals + 4u));
            check(deleted == 1u, "the exception is given back once", deleted);
            check(ctx.gpr[29] == kStack && gt::call_place.depth == 0u && !rt.stopped(), "nothing is left on the stack", ctx.gpr[29]);
            if (goes_on) {
                check(seen == kObject - 0x20u && object == kObject, "the owner hears the same exception, and gets its object", object);
                check(state == one.fails_with, "the state", state);
                check(synced_on_the_way == 0u, "nothing is written with an exception on its way", synced_on_the_way);
            } else {
                check(seen == 0u && gave == one.gives, "what it gives back", gave);
                check(state == one.bits, "the state", state);
                check(synced == (one.writes ? 1u : 0u), "the writes at the end", synced);
            }
        }
    }
    // A float, read by the game's own reader in a locale without the facet that says how numbers are written.
    for (uint32_t at = kStream; at < kStream + 0x200u; at += 4u) memory.store32(at, 0u);
    memory.store32(kStream, kMethods), memory.store32(kState + 0x78u, kBuffer), memory.store32(kState + 0x84u, kFacet), memory.store32(kState + 0x6Cu, kLocale);
    memory.store32(kLocale + 0xCu, kSlots), memory.store32(kFacetMethods + 0x24u, kFloatReader), memory.store32(kNumberCacheMethods + 4u, kUnfinished);
    deleted = 0u;
    uint32_t gave = 0u;
    try {
        gave = read_float_from_stream(game, kStream, kPlace);
    } catch (const std::exception &error) {
        std::fprintf(stderr, "FAIL: a float without its facet: %s: %s\n", error.what(), rt.stop_reason().c_str());
        return 1;
    }
    const uint32_t globals = get_exception_globals(game), state = memory.load32(kState + 0x14u);
    if (gave != kStream || state != kBad || deleted != 1u || characters != 1u || unfinished != 1u || memory.load32(globals) != 0u || memory.load32(globals + 4u) != 0u ||
        ctx.gpr[29] != kStack || rt.stopped()) {
        std::fprintf(stderr, "FAIL: a float without its facet: gave 0x%X, state %u, exceptions %u, strings %u, caches %u, open %u, stack 0x%X %s\n", gave, state, deleted, characters,
                     unfinished, memory.load32(globals + 4u), ctx.gpr[29], rt.stopped() ? rt.stop_reason().c_str() : "");
        ++failures;
    }
    if (failures == 0) std::printf("stream_failures: ok, %zu functions\n", cases.size());
    return failures == 0 ? 0 : 1;
}
