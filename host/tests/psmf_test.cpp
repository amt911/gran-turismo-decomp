// Unit tests for the PSMF header parser (host/psmf.cpp). The headers are synthetic, built here
// field by field — no game data. Plain executable, run by CTest.
#include "psmf.hpp"
#include "sample_header.hpp"

#include <cstdio>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

} // namespace

int main() {
    const auto bytes = sample_header();
    {
        const auto header = gt::psmf::parse(bytes);
        check(header.has_value(), "valid header parses");
        if (header) {
            check(header->raw_version == 0x35313030u, "version is the raw little-endian '0015'");
            check(header->stream_offset == 0x800u && header->stream_size == 0x123000u, "stream offset/size");
            check(header->start_time == 90000u, "presentation start time");
            check(header->end_time == 0x0A0090u, "presentation end time");
            check(header->streams.size() == 2u, "two streams");
            check(gt::psmf::count_streams(*header, gt::psmf::kAvc) == 1, "one AVC stream");
            check(gt::psmf::count_streams(*header, gt::psmf::kAtrac) == 1, "one ATRAC stream");
            check(gt::psmf::count_streams(*header, gt::psmf::kPcm) == 0, "no PCM stream");
            check(gt::psmf::count_streams(*header, gt::psmf::kAnyAudio) == 1, "type 15 counts any audio");
            const auto &video = header->streams[0];
            check(video.type == gt::psmf::kAvc && video.width == 480u && video.height == 272u, "video info");
            check(header->streams[1].type == gt::psmf::kAtrac && header->streams[1].channel == 0u,
                  "audio stream type/channel");
            const auto map = gt::psmf::ep_map(bytes, video);
            check(map.size() == 3u, "three EP entries");
            if (map.size() == 3u)
                check(map[2].pts == 180000u && map[2].offset == 0x1000u && map[2].pic_offset == 0x12u,
                      "EP entry fields");
            const auto at_start = gt::psmf::find_ep(map, 90000u);
            check(at_start && at_start->index == 0u, "EP at the first pts");
            const auto between = gt::psmf::find_ep(map, 150000u);
            check(between && between->index == 1u, "EP is the last entry at or before pts");
            check(!gt::psmf::find_ep(map, 1000u), "no EP before the first entry");
        }
    }
    {
        auto bad = bytes;
        bad[0] = 'X';
        check(!gt::psmf::parse(bad).has_value(), "wrong magic is rejected");
        auto unknown = bytes;
        unknown[7] = '9';
        check(!gt::psmf::parse(unknown).has_value(), "unknown version is rejected");
        check(!gt::psmf::parse(std::span<const std::uint8_t>(bytes.data(), 0x40u)).has_value(),
              "short buffer is rejected");
    }
    if (failures == 0) std::puts("psmf: all tests passed");
    return failures == 0 ? 0 : 1;
}
