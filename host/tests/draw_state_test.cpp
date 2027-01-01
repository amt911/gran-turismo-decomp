// The state of a draw with names (include/gt/render/draw_state.hpp) against the reader of numbers that the renderer had before it: the same commands, with
// random values, go to both, and after each one what the card gets is the same byte by byte. What is not for the card's descriptor (lights, material, the
// screen) is looked at against the numbers.
#include "draw/card_draw.hpp"
#include "ge_state_revision.hpp"
#include "gt/render/draw_state.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>

namespace before {
using lcs::GeGpuDrawDescriptor;
#include "draw_numbers_before.inc"
}  // namespace before

namespace {
using gt::render::Command;
using gt::render::DrawState;
int failures = 0;
void check(bool condition, const char *what, unsigned number = 0u) {
    if (condition || ++failures > 20) return;
    std::fprintf(stderr, "FAIL: %s (command %02X)\n", what, number);
}
template <typename T> bool same_bytes(const T &a, const T &b) { return std::memcmp(&a, &b, sizeof(T)) == 0; }

struct Both {
    std::array<std::uint32_t, 256> numbers{};
    DrawState state{};
    void write(std::uint32_t number, std::uint32_t value) {
        if (!of_state(static_cast<Command>(number))) {  // the executor does not ask for these
            const DrawState was = state;
            apply(state, static_cast<Command>(number), value);
            check(same_bytes(was, state), "of_state says that it changes nothing", number);
        }
        numbers[number] = value;
        apply(state, static_cast<Command>(number), value);
    }
    void compare(std::uint32_t number) const {
        lcs::GeGpuDrawDescriptor was, now;
        before::build_draw_state(numbers, (numbers[0x12u] & 0x800000u) != 0u, was);
        gt::draw::card_draw(state, now);
        check(same_bytes(was, now), "what the card draws with", number);

        const auto on = [this](std::uint32_t which) { return (numbers[which] & 1u) != 0u; };
        const auto floats = [this](const auto &named, std::uint32_t first) {  // some in a row
            for (std::size_t i = 0; i < named.size(); ++i)
                if (std::bit_cast<std::uint32_t>(named[i]) != numbers[first + i] << 8u) return false;
            return true;
        };
        const auto is = [this](std::uint32_t named, std::uint32_t which) { return named == numbers[which]; };
        const auto &m = state.material;
        check(state.lighting == on(0x17u) && m.from_vertex == (numbers[0x53u] & 7u) && is(m.emitted, 0x54u) && is(m.ambient, 0x55u) && is(m.diffuse, 0x56u) && is(m.specular, 0x57u) &&
                  m.alpha == (numbers[0x58u] & 0xFFu) && floats(std::array{m.shine}, 0x5Bu) && is(state.ambient, 0x5Cu) && state.ambient_alpha == (numbers[0x5Du] & 0xFFu), "the material", number);
        for (std::uint32_t i = 0; i < 4u; ++i) {
            const auto &light = state.lights[i];
            check(light.on == on(0x18u + i) && light.gives == (numbers[0x5Fu + i] & 3u) && light.kind == (numbers[0x5Fu + i] >> 8u & 3u) && floats(light.position, 0x63u + 3u * i) &&
                      floats(light.direction, 0x6Fu + 3u * i) && floats(light.weakens, 0x7Bu + 3u * i) && floats(std::array{light.exponent}, 0x87u + i) && floats(std::array{light.cutoff}, 0x8Bu + i) &&
                      is(light.ambient, 0x8Fu + 3u * i) && is(light.diffuse, 0x90u + 3u * i) && is(light.specular, 0x91u + 3u * i), "a light", number);
        }
        const auto &s = state.screen;
        check(floats(s.scale, 0x42u) && floats(s.centre, 0x45u) && s.offset[0] == (numbers[0x4Cu] & 0xFFFFu) / 16.0f && s.offset[1] == (numbers[0x4Du] & 0xFFFFu) / 16.0f &&
                  floats(state.texture.scale, 0x48u) && floats(state.texture.offset, 0x4Au), "from the space to the screen", number);
        check(s.depth_clip == on(0x1Cu) && s.cull == on(0x1Du) && s.counter_clockwise == on(0x9Bu) && s.flat == !on(0x50u) && state.normals_reversed == on(0x51u), "the switches", number);
        check(state.texture.mapping == (numbers[0xC0u] & 3u) && state.texture.mapping_from == (numbers[0xC0u] >> 8u & 3u) && state.texture.shade_lights[0] == (numbers[0xC1u] & 3u) &&
                  state.texture.shade_lights[1] == (numbers[0xC1u] >> 8u & 3u), "how the texture is laid", number);
        check(state.depth.address == (0x04000000u | (numbers[0x9Eu] & 0x1FFFF0u)) && state.depth.stride == (numbers[0x9Fu] & 0x7FCu), "where the depths are", number);
        const std::uint32_t end = numbers[0x16u];
        check(state.region.x0 == (numbers[0x15u] & 0x3FFu) && state.region.y0 == (numbers[0x15u] >> 10u & 0x3FFu) && state.region.x1 == (end == 0u ? 1023u : end & 0x3FFu) &&
                  state.region.y1 == (end == 0u ? 1023u : end >> 10u & 0x3FFu), "the region", number);
    }
};
} // namespace

int main() {
    std::mt19937 random(20270101u);
    Both both;
    both.compare(0u);  // nothing written yet
    // Every number that there is, also the ones that change no draw, from a state where everything else has any value.
    for (int round = 0; round < 40; ++round)
        for (std::uint32_t number = 0; number < 256u; ++number) {
            both.write(number, random() & 0xFFFFFFu);
            both.compare(number);
        }
    // In any order; half of them with few bits, as the game writes them.
    for (int i = 0; i < 200'000; ++i) {
        const std::uint32_t number = random() & 0xFFu, value = random() & 0xFFFFFFu;
        both.write(number, (random() & 1u) != 0u ? value : value & 0x010103u);
        both.compare(number);
    }
    both.write(0xD5u, 0u);  // the whole width of the picture, which can change after
    both.write(0x9Du, 480u);
    both.compare(0x9Du);

    // What the executor leaves at once when it says the same again: nothing else may look at it.
    unsigned quick = 0u;
    for (std::uint32_t number = 0; number < 256u; ++number) {
        if (!only_state(static_cast<Command>(number))) continue;
        ++quick;
        check(of_state(static_cast<Command>(number)), "only_state is of the state", number);
        check(!gt::GeStateRevision::per_draw_register(number) && !gt::GeStateRevision::matrix_stream_register(number), "only_state counts as a change", number);
        gt::GeStateRevision revision;
        const std::uint64_t was = revision.value();
        revision.on_command(number, 5u, 5u);
        check(revision.value() == was, "the same value again is no change", number);
        revision.on_command(number, 5u, 6u);
        check(revision.value() != was, "another value is a change", number);
    }
    check(quick > 100u, "most of the state's commands are only_state", quick);
    for (const Command which : {Command::TextureLevel, Command::PaletteLoad, Command::Draw, Command::WorldMatrix, Command::Offset, Command::CopyStart, Command::Finish})
        check(!only_state(which), "the executor does something more with it", static_cast<unsigned>(which));

    DrawState state{};  // not the one of before: random bits can be "not a number", which is not equal to itself
    for (const Command which : {Command::Vertices, Command::Draw, Command::Call, Command::End, Command::Base, Command::ViewMatrix, Command::CopyStart, Command::Dither0})
        apply(state, which, 0x123457u);
    check(state == DrawState{}, "what is not of the state changes nothing");
    if (failures == 0) std::puts("draw_state: all checks passed");
    return failures == 0 ? 0 : 1;
}
