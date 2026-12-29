// Unit test for the ring-buffer movie decoder (host/movie_decoder.cpp). The H.264 stream is synthetic: encoded
// here with libx264 through libavcodec, wrapped in 2048-byte MPEG program-stream packets as GT's ring buffer
// holds them — no game data. Small pictures put several frames in one packet, which is the case the decoder
// must not drop frames in. Skipped (exit 0) when libavcodec has no H.264 encoder.
#include "movie_decoder.hpp"
#include "sample_packets.hpp"

#include <cstdint>
#include <cstdio>
#include <vector>

namespace {

constexpr int kFrames = 60;
constexpr int kSize = 64;

} // namespace

int main() {
    av_log_set_level(AV_LOG_QUIET);
    const std::vector<std::uint8_t> es = encode_pictures(kSize, kSize, kFrames);
    if (es.empty()) {
        std::puts("SKIP: no libx264 encoder in libavcodec");
        return 0;
    }
    const auto packets = packetize(es);
    gt::MovieDecoder decoder;
    for (const auto &p : packets) decoder.push_packet(p);
    int decoded = 0;
    std::uint32_t consumed_total = 0u;
    std::vector<std::uint8_t> rgba;
    std::uint32_t width = 0u, height = 0u, consumed = 0u;
    while (decoder.next_frame(rgba, width, height, consumed)) {
        consumed_total += consumed;
        ++decoded;
        if (width != kSize || height != kSize || rgba.size() != kSize * kSize * 4u) {
            std::fprintf(stderr, "FAIL: picture %d is %ux%u\n", decoded, width, height);
            return 1;
        }
    }
    consumed_total += consumed;
    // The parser keeps the last picture until a later start code arrives, so it may stay undecoded.
    if (decoded < kFrames - 1) {
        std::fprintf(stderr, "FAIL: %d of %d pictures decoded from %zu packets (%zu bytes)\n", decoded, kFrames,
                     packets.size(), es.size());
        return 1;
    }
    if (consumed_total != packets.size()) {
        std::fprintf(stderr, "FAIL: %u of %zu packets consumed\n", consumed_total, packets.size());
        return 1;
    }
    std::printf("ok: %d of %d pictures from %zu packets\n", decoded, kFrames, packets.size());
    return 0;
}
