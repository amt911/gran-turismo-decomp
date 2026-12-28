// The packets of a film made for the tests, as the game leaves them in the ring: no game data.
#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include <algorithm>
#include <cstdint>
#include <vector>

// H.264, encoded here with libx264 through libavcodec: each picture is its columns plus its rows plus three times its number. Empty when libavcodec has
// no encoder for it.
inline std::vector<std::uint8_t> encode_pictures(int width, int height, int pictures) {
    std::vector<std::uint8_t> es;
    const AVCodec *codec = avcodec_find_encoder_by_name("libx264");
    if (codec == nullptr) return es;
    AVCodecContext *context = avcodec_alloc_context3(codec);
    context->width = width;
    context->height = height;
    context->pix_fmt = AV_PIX_FMT_YUV420P;
    context->time_base = {1, 30};
    context->gop_size = 30;
    context->max_b_frames = 0;
    if (avcodec_open2(context, codec, nullptr) < 0) {
        avcodec_free_context(&context);
        return es;
    }
    AVFrame *frame = av_frame_alloc();
    frame->format = context->pix_fmt;
    frame->width = width;
    frame->height = height;
    av_frame_get_buffer(frame, 0);
    AVPacket *packet = av_packet_alloc();
    const auto drain = [&] {
        while (avcodec_receive_packet(context, packet) == 0) {
            es.insert(es.end(), packet->data, packet->data + packet->size);
            av_packet_unref(packet);
        }
    };
    for (int i = 0; i < pictures; ++i) {
        av_frame_make_writable(frame);
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x) frame->data[0][y * frame->linesize[0] + x] = static_cast<std::uint8_t>(x + y + i * 3);
        for (int p = 1; p < 3; ++p)
            for (int y = 0; y < height / 2; ++y)
                for (int x = 0; x < width / 2; ++x) frame->data[p][y * frame->linesize[p] + x] = 128;
        frame->pts = i;
        avcodec_send_frame(context, frame);
        drain();
    }
    avcodec_send_frame(context, nullptr);
    drain();
    av_packet_free(&packet);
    av_frame_free(&frame);
    avcodec_free_context(&context);
    return es;
}

// 2048-byte packets: an MPEG-2 pack header, one PES packet of stream 0xE0 with as much of `es` as fits, and
// a padding stream for the rest of the last one.
inline std::vector<std::vector<std::uint8_t>> packetize(const std::vector<std::uint8_t> &es) {
    std::vector<std::vector<std::uint8_t>> packets;
    constexpr std::size_t kPack = 14u, kPes = 9u, kPayload = 2048u - kPack - kPes;
    for (std::size_t at = 0; at < es.size(); at += kPayload) {
        const std::size_t n = std::min(kPayload, es.size() - at);
        std::vector<std::uint8_t> p = {0x00, 0x00, 0x01, 0xBA, 0x44, 0x00, 0x04, 0x00, 0x04, 0x01, 0x01, 0x89, 0xC3, 0xF8};
        const std::size_t pes_length = 3u + n;
        p.insert(p.end(), {0x00, 0x00, 0x01, 0xE0, static_cast<std::uint8_t>(pes_length >> 8u),
                           static_cast<std::uint8_t>(pes_length & 0xFFu), 0x81, 0x00, 0x00});
        p.insert(p.end(), es.begin() + static_cast<std::ptrdiff_t>(at), es.begin() + static_cast<std::ptrdiff_t>(at + n));
        if (p.size() + 6u <= 2048u) {
            const std::size_t pad = 2048u - p.size() - 6u;
            p.insert(p.end(), {0x00, 0x00, 0x01, 0xBE, static_cast<std::uint8_t>(pad >> 8u), static_cast<std::uint8_t>(pad & 0xFFu)});
        }
        p.resize(2048u, 0xFFu);
        packets.push_back(std::move(p));
    }
    return packets;
}
