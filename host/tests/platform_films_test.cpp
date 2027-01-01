// Unit tests for the films: the ring that the game fills, the pictures and the sound, and what a PSMF file says of itself (host/platform/films.cpp).
// The film is made here (sample_header.hpp, sample_packets.hpp). Plain executable, run by CTest.
#include "platform/answers.hpp"
#include "platform/films.hpp"
#include "platform_stand_in.hpp"
#include "sample_header.hpp"
#include "sample_packets.hpp"
#include "test_runtime.hpp"

#include <array>
#include <cstdio>
#include <string>

extern "C" {
#include <libavutil/log.h>
}

namespace {

namespace host = gt::host;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr s32 error(u32 code) { return static_cast<s32>(code); }
constexpr s32 kWrongAddress = error(0x800200D3u), kWrongParameter = error(0x806101FEu), kWrongValue = error(0x80610103u), kNothingLeft = error(0x80618001u);
constexpr u32 kFilm = 0x08900000u, kRing = 0x08900100u, kUnit = 0x08900200u, kSaid = 0x08900300u, kRecord = 0x08900400u, kHeader = 0x08910000u, kOther = 0x08918000u,
              kWork = 0x08920000u, kPackets = 0x08940000u, kPicture = 0x08A00000u, kSound = 0x08B00000u, kNowhere = 0x10u;
constexpr u32 kFunction = 0x08804000u;

u32 word(u32 address) { return host::memory().load32(address); }
u32 said(u32 number = 0u) { return word(kSaid + number * 4u); }
void put(u32 address, const std::vector<std::uint8_t> &bytes) { host::memory().copy_in(address, bytes); }

void open_film(u32 packets) {
    host::start_films();
    check(host::mpeg_ringbuffer_construct(kRing, packets, kPackets, packets * 2152u, kFunction, 0x77u) == 0 && host::mpeg_create(kFilm, kWork, 0x10000u, kRing, 512u, 0u, 0u) == 0, "a film is opened");
    put(kHeader, sample_header());
}

void ring() {
    host::start_films();
    check(host::mpeg_init() == 0 && host::mpeg_finish() == 0 && host::mpeg_query_mem_size(0) == 0x10000, "the library itself");
    check(host::mpeg_ringbuffer_query_mem_size(4) == 8608u && host::mpeg_ringbuffer_query_mem_size(0) == 0u && host::mpeg_ringbuffer_query_mem_size(-1) == 0x80610103u, "the room for a ring");
    check(host::mpeg_ringbuffer_construct(kRing, ~0u, kPackets, 8608u, kFunction, 0x77u) == kWrongAddress && host::mpeg_ringbuffer_construct(kNowhere, 4u, kPackets, 8608u, kFunction, 0x77u) == kWrongAddress &&
              host::mpeg_ringbuffer_construct(kRing, 4u, kPackets, 8607u, kFunction, 0x77u) == kWrongValue && host::mpeg_ringbuffer_construct(kRing, 4u, kNowhere, 8608u, kFunction, 0x77u) == kWrongValue,
          "a ring that is not one");
    check(host::mpeg_ringbuffer_construct(kRing, 4u, kPackets, 8608u, kFunction, 0x77u) == 0, "a ring of four packets");
    constexpr std::array<u32, 11> kExpected{4u, 0u, 0u, 0u, 2048u, kPackets, kFunction, 0x77u, kPackets + 8192u, 0u, 0u};
    bool as_expected = true;
    for (u32 i = 0u; i < kExpected.size(); ++i) as_expected = word(kRing + i * 4u) == kExpected[i] && as_expected;
    check(as_expected, "its record");
    check(host::mpeg_ringbuffer_available_size(kRing) == 4 && host::mpeg_ringbuffer_available_size(kNowhere) == kWrongAddress, "all of it is free");

    const auto asks = [](s32 packets, s32 available) { return host::room_in_ring(kRing, packets, available).packets; };
    const host::RoomInRing room = host::room_in_ring(kRing, 10, 10);
    check(room.packets == 4 && room.data == kPackets && room.function == kFunction && room.argument == 0x77u && room.answer == 0, "what the game's function is asked for");
    check(asks(3, 10) == 3 && asks(10, 2) == 2 && asks(0, 10) == 0 && asks(10, -1) == 0, "as many as the game wants");
    check(host::room_in_ring(kNowhere, 1, 1).answer == kWrongValue && host::room_in_ring(kNowhere, 1, 1).packets == 0, "a ring that is nowhere");
    host::packets_brought(kRing, 3);
    check(word(kRing + 12u) == 3u && word(kRing + 8u) == 3u && host::mpeg_ringbuffer_available_size(kRing) == 1 && host::room_in_ring(kRing, 4, 4).data == kPackets + 6144u, "three are there");
    host::memory().store32(kRing + 12u, 1u);
    check(asks(4, 4) == 1, "never past the end of the ring in one go");
    host::packets_brought(kRing, 1);
    check(word(kRing + 12u) == 2u && word(kRing + 8u) == 0u && asks(4, 4) == 2, "and then from its start, as many as are free");
    host::packets_brought(kRing, 0), host::packets_brought(kRing, -5), host::packets_brought(kNowhere, 1);
    check(word(kRing + 12u) == 2u && word(kRing + 8u) == 0u, "nothing was brought");
    host::packets_brought(kRing, 4);
    check(word(kRing + 12u) == 4u && asks(4, 4) == 0, "it is full");
    host::memory().store32(kRing + 40u, kFilm);
    check(host::mpeg_ringbuffer_destruct(kRing) == 0 && word(kRing + 12u) == 0u && word(kRing + 40u) == 0u && word(kRing) == 4u && host::mpeg_ringbuffer_destruct(0u) == 0, "it is emptied");
    host::memory().store32(kRing + 24u, 0u);
    check(host::room_in_ring(kRing, 1, 1).answer == kWrongParameter, "a ring that nobody fills");
}

void film() {
    open_film(4u);
    check(word(kFilm) == kWork + 0x30u && word(kRing + 40u) == kFilm && word(kWork + 0x30u) == 0x4D42494Cu && word(kWork + 0x34u) == 0x00474550u && word(kWork + 0x38u) == 0x00313030u &&
              word(kWork + 0x3Cu) == ~0u && word(kWork + 0x40u) == kRing && word(kWork + 0x44u) == kPackets + 8192u,
          "its record");
    check(host::mpeg_create(kFilm, kWork, 0xFFFFu, kRing, 512u, 0u, 0u) == kWrongValue && host::mpeg_create(kNowhere, kWork, 0x10000u, kRing, 512u, 0u, 0u) == kWrongValue &&
              host::mpeg_create(kFilm, kNowhere, 0x10000u, kRing, 512u, 0u, 0u) == kWrongValue && host::mpeg_create(kFilm, kWork, 0x10000u, kNowhere, 512u, 0u, 0u) == kWrongValue,
          "a film that is not one");

    const s32 first = host::mpeg_register_stream(kFilm, 0u, 0u), second = host::mpeg_register_stream(kFilm, 1u, 0u);
    check(first == 1 && second == 2 && host::mpeg_register_stream(kOther, 0u, 0u) == kWrongParameter, "its streams have numbers");
    check(host::mpeg_unregister_stream(kFilm, first) == 0 && host::mpeg_unregister_stream(kFilm, first) == kWrongParameter && host::mpeg_unregister_stream(kOther, second) == kWrongParameter, "given back once");
    check(host::mpeg_malloc_avc_es_buf(kFilm) == 1 && host::mpeg_malloc_avc_es_buf(kFilm) == 2 && host::mpeg_malloc_avc_es_buf(kFilm) == 0 && host::mpeg_malloc_avc_es_buf(kOther) == kWrongParameter, "room for two pictures");
    check(host::mpeg_free_avc_es_buf(kFilm, 1) == 0 && host::mpeg_free_avc_es_buf(kFilm, 1) == kWrongParameter && host::mpeg_free_avc_es_buf(kFilm, 0) == kWrongParameter &&
              host::mpeg_free_avc_es_buf(kFilm, 3) == kWrongParameter && host::mpeg_free_avc_es_buf(kOther, 2) == kWrongParameter && host::mpeg_malloc_avc_es_buf(kFilm) == 1,
          "given back once");

    check(host::mpeg_query_stream_offset(kFilm, kHeader, kSaid) == 0 && said() == 0x800u && host::mpeg_query_stream_size(kHeader, kSaid) == 0 && said() == 0x123000u, "where its packets are, and how many");
    put(kOther, std::vector<std::uint8_t>(2048u, 1u));
    check(host::mpeg_query_stream_offset(kFilm, kOther, kSaid) == kWrongParameter && said() == 0u, "what is not a film");
    host::memory().store32(kSaid, 5u);
    check(host::mpeg_query_stream_size(kOther, kSaid) == kWrongParameter && said() == 0u, "nor has a size");
    auto uneven = sample_header();
    put_be32(uneven, 8u, 0x801u), put(kOther, uneven);
    check(host::mpeg_query_stream_offset(kFilm, kOther, kSaid) == kWrongParameter && host::mpeg_query_stream_size(kOther, kSaid) == kWrongParameter, "its packets start at the start of one");
    put_be32(uneven, 8u, 0u), put(kOther, uneven);
    check(host::mpeg_query_stream_offset(kFilm, kOther, kSaid) == kWrongParameter, "and after the header");
    check(host::mpeg_query_stream_offset(kOther, kHeader, kSaid) == kWrongValue && host::mpeg_query_stream_offset(kFilm, kNowhere, kSaid) == kWrongValue && host::mpeg_query_stream_offset(kFilm, kHeader, kNowhere) == kWrongValue &&
              host::mpeg_query_stream_size(kNowhere, kSaid) == kWrongValue && host::mpeg_query_stream_size(kHeader, kNowhere) == kWrongValue,
          "addresses that are not");

    check(host::mpeg_query_atrac_es_size(kFilm, kSaid, kSaid + 4u) == 0 && said() == 2112u && said(1) == 8192u && host::mpeg_query_atrac_es_size(kOther, kSaid, kSaid) == kWrongValue &&
              host::mpeg_query_atrac_es_size(kFilm, kNowhere, kSaid) == kWrongValue,
          "the bytes of a piece of sound");
    check(host::mpeg_query_pcm_es_size(kFilm, kSaid, kSaid + 4u) == 0 && said() == 2112u && said(1) == 320u && host::mpeg_get_pcm_au(kFilm, 1, kUnit, kSaid) == kNothingLeft, "there is no other sound");
    check(host::mpeg_init_au(kFilm, kWork, kUnit) == 0 && word(kUnit) == 0u && word(kUnit + 4u) == 0u && word(kUnit + 8u) == ~0u && word(kUnit + 12u) == ~0u && word(kUnit + 20u) == 0u &&
              host::mpeg_init_au(kOther, kWork, kUnit) == kWrongValue && host::mpeg_init_au(kFilm, kWork, kNowhere) == kWrongValue,
          "a unit without anything");
}

// The film of sample_header.hpp lasts (0xA0090 - 90,000) / 3,003 pictures.
void units() {
    open_film(4u);
    check(host::mpeg_query_stream_offset(kFilm, kHeader, kSaid) == 0, "its header");
    host::memory().store32(kSaid, 7u);
    check(host::mpeg_get_avc_au(kFilm, 9u, kUnit, kSaid) == 0 && said() == 1u && word(kUnit + 4u) == 0u && word(kUnit + 12u) == 0u && word(kUnit + 16u) == 9u && word(kUnit + 20u) == 2048u, "the first picture");
    check(host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == 0 && word(kUnit) == 0u && word(kUnit + 4u) == 3003u && word(kUnit + 8u) == 0u && word(kUnit + 12u) == 0u, "the second is shown a picture later");
    check(host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == 0 && word(kUnit + 4u) == 6006u && word(kUnit + 12u) == 3003u, "and is decoded one before");
    check(host::mpeg_get_avc_au(kOther, 9u, kUnit, 0u) == kWrongParameter && host::mpeg_get_avc_au(kFilm, 9u, kNowhere, 0u) == kWrongParameter, "wrong ones");
    int left = 0;
    while (left < 1000 && host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == 0) ++left;
    check(left == 186 && word(kUnit) == 0u && word(kUnit + 4u) == 0u && word(kUnit + 12u) == 0u && host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == kNothingLeft, "189 in all");

    check(host::mpeg_get_atrac_au(kFilm, 8u, kUnit, 0u) == 0 && word(kUnit + 4u) == 0u && word(kUnit + 16u) == 8u && word(kUnit + 20u) == 2048u && host::mpeg_get_atrac_au(kFilm, 8u, kUnit, 0u) == 0 &&
              word(kUnit + 4u) == 4180u && word(kUnit + 12u) == 4180u,
          "a piece of sound");
    check(host::mpeg_get_atrac_au(kOther, 8u, kUnit, 0u) == kWrongParameter && host::mpeg_get_atrac_au(kFilm, 8u, kNowhere, 0u) == kWrongParameter, "wrong ones");
    left = 0;
    while (left < 1000 && host::mpeg_get_atrac_au(kFilm, 8u, kUnit, 0u) == 0) ++left;
    check(left == 187 && word(kUnit + 4u) == 0u && host::mpeg_get_atrac_au(kFilm, 8u, kUnit, 0u) == kNothingLeft, "as many at most");

    check(host::mpeg_query_stream_offset(kFilm, kHeader, kSaid) == 0 && host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == kNothingLeft, "the same film goes on");
    auto other = sample_header();
    put_be32(other, 12u, 0x124000u), put(kOther, other);
    check(host::mpeg_query_stream_offset(kFilm, kOther, kSaid) == 0 && host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == 0 && word(kUnit + 4u) == 0u && host::mpeg_get_atrac_au(kFilm, 8u, kUnit, 0u) == 0, "another starts");
    check(host::mpeg_delete(kFilm) == 0 && host::mpeg_get_avc_au(kFilm, 9u, kUnit, 0u) == kWrongParameter && host::mpeg_delete(kNowhere) == kWrongAddress && host::mpeg_delete(0u) == kWrongAddress, "it is closed");
}

void pictures() {
    constexpr int kPictures = 40;
    constexpr u32 kPlace = kSaid + 32u, kWidth = 512u;
    open_film(4u);
    host::memory().store32(kPlace, kPicture);
    const auto decode = [](u32 width = kWidth) { return host::mpeg_avc_decode(kFilm, kUnit, width, kPlace, kSaid); };
    check(host::mpeg_avc_decode_mode(kFilm, 0u) == 0 && host::mpeg_avc_decode_flush(kFilm) == 0, "nothing to say");
    check(decode() == kWrongValue, "a film without its header");
    check(host::mpeg_query_stream_offset(kFilm, kHeader, kSaid) == 0 && decode(479u) == error(0x806201FEu) && host::mpeg_avc_decode(kOther, kUnit, kWidth, kPlace, kSaid) == kWrongValue &&
              host::mpeg_avc_decode(kFilm, kNowhere, kWidth, kPlace, kSaid) == kWrongValue && host::mpeg_avc_decode(kFilm, kUnit, kWidth, kNowhere, kSaid) == kWrongValue &&
              host::mpeg_avc_decode(kFilm, kUnit, kWidth, kPlace, kNowhere) == kWrongValue,
          "wrong ones");
    host::memory().store32(kPicture, 0x12345678u), host::memory().store32(kSaid, 0u);
    check(decode() == 0 && said() == 1u && word(kPicture) == 0x12345678u && pictures_written.empty(), "without packets, the picture that was there stays");
    host::memory().store32(kPlace, 0u);
    check(decode() == kWrongValue, "a picture that is nowhere");
    host::memory().store32(kPlace, kPicture);

    const auto packets = packetize(encode_pictures(480, 272, kPictures));
    if (packets.empty()) {
        std::puts("SKIP: no libx264 encoder in libavcodec");
        return;
    }
    host::memory().store32(kPicture + 480u * 4u, 0x55u);
    std::size_t brought = 0u;
    int seen = 0;
    bool right = true;
    for (int asked = 0; asked < 200; ++asked) {
        for (host::RoomInRing room; brought < packets.size() && (room = host::room_in_ring(kRing, 1, 1)).packets == 1;) {
            put(room.data, packets[brought++]);
            host::packets_brought(kRing, 1);
        }
        const std::size_t before = pictures_written.size();
        if (decode() != 0) break;
        if (pictures_written.size() == before) continue;
        // Grey, with the brightness that sample_packets.hpp says.
        const auto near = [&](u32 x, u32 y) {
            const u32 pixel = word(kPicture + (y * kWidth + x) * 4u), wanted = (x + y + static_cast<u32>(seen) * 3u) & 0xFFu;
            const int red = static_cast<int>(pixel & 0xFFu), green = static_cast<int>(pixel >> 8u & 0xFFu), blue = static_cast<int>(pixel >> 16u & 0xFFu);
            const int bright = (static_cast<int>(wanted) - 16) * 255 / 219;
            return std::abs(red - bright) < 24 && std::abs(green - red) < 12 && std::abs(blue - red) < 12;
        };
        right = near(60u, 40u) && near(30u, 70u) && pictures_written.back() == std::pair{kPicture, 272u * kWidth * 4u} && right;
        ++seen;
    }
    check(brought == packets.size() && brought > 4u && word(kRing + 12u) == 0u, "the ring is given back as the pictures come out");
    check(seen >= kPictures - 1 && right, "the pictures, one after another");
    check(word(kPicture + 480u * 4u) == 0x55u, "each row in its place");
}

void sound() {
    open_film(4u);
    host::memory().store32(kSound, 0x11111111u), host::memory().store32(kSound + 8188u, 0x11111111u), host::memory().store32(kSound + 8192u, 0x22222222u);
    check(host::mpeg_atrac_decode(kFilm, kUnit, kSound, 0) == 0 && word(kSound) == 0u && word(kSound + 8188u) == 0u && word(kSound + 8192u) == 0x22222222u, "silence while its packets do not come");
    check(host::mpeg_atrac_decode(kOther, kUnit, kSound, 0) == kWrongValue && host::mpeg_atrac_decode(kFilm, kNowhere, kSound, 0) == kWrongValue && host::mpeg_atrac_decode(kFilm, kUnit, kNowhere, 0) == kWrongValue, "wrong ones");
}

void description() {
    constexpr s32 kNotStarted = error(0x80615001u), kNotFound = error(0x80615025u), kWrongStream = error(0x80615100u), kWrongTime = error(0x80615500u), kNotAFilm = error(0x80615501u);
    host::start_films();
    put(kHeader, sample_header()), put(kOther, std::vector<std::uint8_t>(2048u, 1u));
    check(host::psmf_verify_psmf(kHeader) == 0 && host::psmf_verify_psmf(kOther) == kNotAFilm && host::psmf_verify_psmf(kNowhere) == kNotAFilm, "what is a film");
    check(host::psmf_query_stream_offset(kHeader, kSaid) == 0 && said() == 0x800u && host::psmf_query_stream_offset(kOther, kSaid) == kNotAFilm && host::psmf_query_stream_size(kHeader, kSaid) == 0 && said() == 0x123000u &&
              host::psmf_query_stream_size(kOther, kSaid) == kNotAFilm && host::psmf_query_stream_size(kHeader, kNowhere) == 0,
          "where its packets are");
    check(host::psmf_get_psmf_version(kRecord) == kNotStarted && host::psmf_specify_stream(kRecord, 0) == kNotStarted && host::psmf_get_presentation_end_time(kRecord, kSaid) == kNotStarted, "before it is said which");
    check(host::psmf_set_psmf(kRecord, kOther) == kNotAFilm && host::psmf_set_psmf(kNowhere, kHeader) == kNotAFilm && host::psmf_set_psmf(kRecord, kHeader) == 0, "which film");
    constexpr std::array<u32, 8> kExpected{0x35313030u, 2048u, kHeader, 0x123000u, 0u, ~0u, 0u, 0u};
    bool as_expected = true;
    for (u32 i = 0u; i < kExpected.size(); ++i) as_expected = word(kRecord + i * 4u) == kExpected[i] && as_expected;
    check(as_expected, "its record");
    check(host::psmf_get_psmf_version(kRecord) == 0x35313030 && host::psmf_get_presentation_start_time(kRecord, kSaid) == 0 && said() == 90'000u && host::psmf_get_presentation_end_time(kRecord, kSaid) == 0 && said() == 0xA0090u,
          "its version and its times");
    check(host::psmf_get_number_of_specific_streams(kRecord, 0) == 1 && host::psmf_get_number_of_specific_streams(kRecord, 1) == 1 && host::psmf_get_number_of_specific_streams(kRecord, 2) == 0 &&
              host::psmf_get_number_of_specific_streams(kRecord, 15) == 1,
          "its streams");

    check(host::psmf_get_current_stream_type(kRecord, kSaid, kSaid + 4u) == kNotFound && host::psmf_get_video_info(kRecord, kSaid) == kWrongStream && host::psmf_check_ep_map(kRecord) == kNotFound &&
              host::psmf_get_ep_with_timestamp(kRecord, 90'000u, kSaid) == kNotFound,
          "none is chosen yet");
    check(host::psmf_specify_stream(kRecord, 2) == kWrongStream && host::psmf_specify_stream(kRecord, -1) == kWrongStream && host::psmf_specify_stream(kRecord, 1) == 0 &&
              host::psmf_get_current_stream_type(kRecord, kSaid, kSaid + 4u) == 0 && said() == 1u && said(1) == 0u && host::psmf_get_video_info(kRecord, kSaid) == kWrongStream && host::psmf_check_ep_map(kRecord) == kNotFound,
          "the sound");
    check(host::psmf_specify_stream(kRecord, 0) == 0 && host::psmf_get_current_stream_type(kRecord, kSaid, kSaid + 4u) == 0 && said() == 0u && host::psmf_get_video_info(kRecord, kSaid) == 0 && said() == 480u && said(1) == 272u,
          "the pictures");
    check(host::psmf_check_ep_map(kRecord) == 0 && host::psmf_get_ep_with_timestamp(kRecord, 89'999u, kSaid) == kWrongTime && host::psmf_get_ep_with_timestamp(kRecord, 140'000u, kSaid) == 0 && said() == 135'000u &&
              said(1) == 0x800u && said(2) == 1u && said(3) == 0x11u,
          "where a picture is that needs no other");

    // The places of the pictures, after the first 2,048 bytes.
    auto longer = sample_header();
    longer.resize(4096u);
    std::copy_n(longer.begin() + 0x100, 30, longer.begin() + 0x900);
    put_be32(longer, 8u, 0x1000u), put_be32(longer, 0x86u, 0x900u), put(kOther, longer);
    check(host::psmf_set_psmf(kRecord, kOther) == 0 && host::psmf_specify_stream(kRecord, 0) == 0 && host::psmf_get_ep_with_timestamp(kRecord, 400'000u, kSaid) == 0 && said() == 180'000u && said(2) == 2u, "a long header");
}

}  // namespace

int main() {
    av_log_set_level(AV_LOG_QUIET);
    gt::TestRuntime runtime;
    host::start_console(runtime);
    ring();
    film();
    units();
    pictures();
    sound();
    description();
    if (failures == 0) std::puts("platform_films: ok");
    return failures == 0 ? 0 : 1;
}
