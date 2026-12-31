// The films. Codes and layouts: PPSSPP v1.20.4, Core/HLE/{sceMpeg,scePsmf}.cpp, checked against its log of the original game. The pictures are H.264
// (movie_decoder.hpp) and the sound ATRAC3+ (ps_demux.hpp takes it out of the packets, atrac_decoder.hpp decodes it).
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/films.hpp"
#include "platform/scheduler.hpp"

#include "atrac_decoder.hpp"
#include "ge_gpu_backend.hpp"
#include "movie_decoder.hpp"
#include "ps_demux.hpp"
#include "psmf.hpp"
#include "texture_dump.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <vector>

namespace gt {
namespace {

using host::load;
using host::memory;
using host::store;
using host::u64;

constexpr u32 kPacket = 2048u;
constexpr u32 kPacketRoom = kPacket + 104u;  // the console keeps something of its own for each packet
constexpr u32 kAnyMemory = 0x10000u;         // what a film asks for, whatever it is
constexpr u32 kSoundBytes = 8192u;           // of a piece of sound: 2,048 samples of two sides

constexpr s32 kWrongAddress = static_cast<s32>(0x800200D3u), kWrongParameter = static_cast<s32>(0x806101FEu), kWrongValue = static_cast<s32>(0x80610103u);
constexpr s32 kNothingLeft = static_cast<s32>(0x80618001u), kWrongPicture = static_cast<s32>(0x806201FEu);

// GT_MPEG_LOG=1: whether the pictures of each film come out.
bool logged() {
    static const bool wanted = std::getenv("GT_MPEG_LOG") != nullptr;
    return wanted;
}

// ---- The records in the game's memory

struct Ring {
    s32 packets{};
    s32 read_at{};
    s32 write_at{};
    s32 used{};
    u32 packet_bytes{};
    u32 data{};
    u32 function{};  // of the game, which brings packets
    u32 argument{};
    u32 data_end{};
    u32 semaphore{};
    u32 film{};
    u32 global_pointer{};
};
static_assert(sizeof(Ring) == 48u);

struct FilmData {
    std::array<char, 8> name{'L', 'I', 'B', 'M', 'P', 'E', 'G', '\0'};
    std::array<char, 4> version{'0', '0', '1', '\0'};
    u32 unused{~0u};
    u32 ring{};
    u32 ring_end{};
};
static_assert(sizeof(FilmData) == 24u);

// A time in a record has its high half first.
struct Time {
    u32 high{};
    u32 low{};

    static Time of(u64 ticks) { return {static_cast<u32>(ticks >> 32u), static_cast<u32>(ticks)}; }
};

// A picture or a piece of sound, before it is decoded.
struct Unit {
    Time shown{};
    Time decoded{};
    u32 stream{};
    u32 bytes{};
};
static_assert(sizeof(Unit) == 24u);

struct Psmf {
    u32 version{};
    u32 header_bytes{};
    u32 header{};
    u32 stream_bytes{};
    u32 unused_a{};
    s32 stream{-1};
    u32 unused_b[2]{};
};
static_assert(sizeof(Psmf) == 32u);

struct EntryPoint {
    u32 time{};
    u32 offset{};
    u32 number{};
    u32 picture_offset{};
};

// ---- A film that is being played

constexpr u64 kPictureTicks = 3003u, kSoundTicks = 4180u;  // of the film's clock, which has 90,000 in a second

struct Film {
    u32 ring{};
    std::set<s32> streams;
    std::array<bool, 2> buffers{};
    u32 pictures{};  // asked for so far
    u32 sounds{};
    std::optional<psmf::Header> header;
    MovieDecoder picture;
    Atrac3pFramer sound_frames;
    AtracFrameDecoder sound;

    // How many pictures it has, and as many pieces of sound at most.
    u32 length() const { return header && header->end_time > header->start_time ? static_cast<u32>((header->end_time - header->start_time) / kPictureTicks) + 1u : ~0u; }

    void add(std::span<const std::uint8_t> packet) {
        picture.push_packet(packet);
        std::vector<std::uint8_t> bytes;
        demux_audio_packet(packet, bytes);
        sound_frames.push(bytes);
    }

    // Empty when its packets have not come yet.
    std::vector<std::int16_t> next_sound() {
        std::vector<std::uint8_t> frame;
        if (!sound_frames.next(frame)) return {};
        if (!sound.is_open() && !sound.open(2u, 44'100u, static_cast<u32>(sound_frames.frame_size() - Atrac3pFramer::kHeaderSize))) return {};
        return sound.decode(frame);
    }
};

std::map<u32, Film> films;  // by where the game keeps its handle
s32 next_stream{1};

Film *film_at(u32 mpeg) {
    const auto film = films.find(mpeg);
    return film != films.end() ? &film->second : nullptr;
}

std::optional<psmf::Header> header_at(u32 address) {
    if (!memory().contains(address, psmf::kHeaderSize)) return std::nullopt;
    std::vector<std::uint8_t> bytes(psmf::kHeaderSize);
    memory().copy_out(address, bytes);
    auto header = psmf::parse(bytes);
    if (header && header->stream_offset % kPacket != 0u) return std::nullopt;
    return header;
}

s32 nothing_left(u32 unit) {
    store(unit, Time{});
    store(unit + sizeof(Time), Time{});
    return kNothingLeft;
}

}  // namespace

// ---- The ring

s32 host::mpeg_init() { return 0; }
s32 host::mpeg_finish() { return 0; }
s32 host::mpeg_query_mem_size(s32) { return static_cast<s32>(kAnyMemory); }

u32 host::mpeg_ringbuffer_query_mem_size(s32 packets) { return packets < 0 ? static_cast<u32>(kWrongValue) : static_cast<u32>(packets) * kPacketRoom; }

s32 host::mpeg_ringbuffer_construct(u32 ring, u32 packets, u32 data, u32 bytes, u32 callback, u32 callback_argument) {
    if (static_cast<s32>(packets) < 0 || !memory().contains(ring, sizeof(Ring))) return kWrongAddress;
    if (static_cast<u64>(packets) * kPacketRoom > bytes || !memory().contains(data, packets * kPacket)) return kWrongValue;
    store(ring, Ring{.packets = static_cast<s32>(packets), .packet_bytes = kPacket, .data = data, .function = callback, .argument = callback_argument,
                     .data_end = data + packets * kPacket, .global_pointer = console().cpu().gpr[28]});
    return 0;
}

s32 host::mpeg_ringbuffer_destruct(u32 ring) {
    if (ring == 0u || !memory().contains(ring, sizeof(Ring))) return 0;
    Ring empty = load<Ring>(ring);
    empty.used = 0, empty.film = 0u;
    store(ring, empty);
    return 0;
}

s32 host::mpeg_ringbuffer_available_size(u32 ring) {
    if (!memory().contains(ring, sizeof(Ring))) return kWrongAddress;
    const Ring now = load<Ring>(ring);
    return std::max(0, now.packets - now.used);
}

host::RoomInRing host::room_in_ring(u32 ring, s32 packets, s32 available) {
    if (!memory().contains(ring, sizeof(Ring))) return {.answer = kWrongValue};
    const Ring now = load<Ring>(ring);
    if (now.packets <= 0 || now.function == 0u) return {.answer = kWrongParameter};
    const s32 room = std::min({packets, available, now.packets - now.used, now.packets - now.write_at});
    if (room <= 0) return {};
    return {.packets = room, .data = now.data + static_cast<u32>(now.write_at) * kPacket, .function = now.function, .argument = now.argument};
}

void host::packets_brought(u32 ring, s32 packets) {
    if (packets <= 0 || !memory().contains(ring, sizeof(Ring))) return;
    Ring now = load<Ring>(ring);
    if (now.packets <= 0) return;
    const s32 count = std::min(packets, now.packets - now.write_at);
    const u32 first = now.data + static_cast<u32>(now.write_at) * kPacket;
    if (now.write_at >= 0 && memory().contains(first, static_cast<u32>(count) * kPacket)) {
        std::array<std::uint8_t, kPacket> packet;
        for (s32 i = 0; i < count; ++i) {
            memory().copy_out(first + static_cast<u32>(i) * kPacket, packet);
            for (auto &[_, film] : films)
                if (film.ring == ring) film.add(packet);
        }
    }
    now.used = std::min(now.packets, now.used + packets);
    now.write_at = (now.write_at + packets) % now.packets;
    store(ring, now);
}

// The game's own function brings the packets, and its answer is this one's.
s32 host::mpeg_ringbuffer_put(u32 ring, u32 packets, u32 available) {
    const RoomInRing room = room_in_ring(ring, static_cast<s32>(packets), static_cast<s32>(available));
    if (room.packets == 0) return room.answer;
    if (threads::in_handler()) return 0;
    const s32 brought = static_cast<s32>(threads::call_game(threads::Handler::Film, room.function, {room.data, static_cast<u32>(room.packets), room.argument}));
    packets_brought(ring, brought);
    return std::max(0, brought);
}

// ---- A film

s32 host::mpeg_create(u32 mpeg, u32 data, u32 bytes, u32 ring, u32, u32, u32) {
    if (bytes < kAnyMemory || !memory().contains(mpeg, 4u) || !memory().contains(data, bytes) || !memory().contains(ring, sizeof(Ring))) return kWrongValue;
    const u32 handle = data + 0x30u;
    Ring its_ring = load<Ring>(ring);
    memory().store32(mpeg, handle);
    store(handle, FilmData{.ring = ring, .ring_end = its_ring.data_end});
    its_ring.film = mpeg;
    store(ring, its_ring);
    films.erase(mpeg);
    films[mpeg].ring = ring;
    return 0;
}

s32 host::mpeg_delete(u32 mpeg) {
    if (mpeg == 0u || !memory().contains(mpeg, 4u)) return kWrongAddress;
    films.erase(mpeg);
    return 0;
}

s32 host::mpeg_query_stream_offset(u32 mpeg, u32 header, u32 offset) {
    Film *film = film_at(mpeg);
    if (!film || !memory().contains(header, psmf::kHeaderSize) || !memory().contains(offset, 4u)) return kWrongValue;
    const auto read = header_at(header);
    memory().store32(offset, read ? read->stream_offset : 0u);
    if (!read || read->stream_offset == 0u) return kWrongParameter;
    const auto same = [&](const psmf::Header &before) {
        return before.stream_offset == read->stream_offset && before.stream_size == read->stream_size && before.start_time == read->start_time && before.end_time == read->end_time;
    };
    if (film->header && !same(*film->header)) film->pictures = film->sounds = 0u;
    film->header = read;
    return 0;
}

s32 host::mpeg_query_stream_size(u32 header, u32 bytes) {
    if (!memory().contains(header, psmf::kHeaderSize) || !memory().contains(bytes, 4u)) return kWrongValue;
    const auto read = header_at(header);
    memory().store32(bytes, read ? read->stream_size : 0u);
    return read ? 0 : kWrongParameter;
}

s32 host::mpeg_register_stream(u32 mpeg, u32, u32) {
    Film *film = film_at(mpeg);
    if (!film) return kWrongParameter;
    film->streams.insert(next_stream);
    return next_stream++;
}

s32 host::mpeg_unregister_stream(u32 mpeg, s32 stream) {
    Film *film = film_at(mpeg);
    return film && film->streams.erase(stream) == 1u ? 0 : kWrongParameter;
}

// Room for a picture before it is decoded: there are two, 1 and 2. 0 when both are taken.
s32 host::mpeg_malloc_avc_es_buf(u32 mpeg) {
    Film *film = film_at(mpeg);
    if (!film) return kWrongParameter;
    const auto free = std::ranges::find(film->buffers, false);
    if (free == film->buffers.end()) return 0;
    *free = true;
    return static_cast<s32>(free - film->buffers.begin()) + 1;
}

s32 host::mpeg_free_avc_es_buf(u32 mpeg, s32 buffer) {
    Film *film = film_at(mpeg);
    if (!film || buffer < 1 || buffer > 2 || !film->buffers[static_cast<std::size_t>(buffer) - 1u]) return kWrongParameter;
    film->buffers[static_cast<std::size_t>(buffer) - 1u] = false;
    return 0;
}

s32 host::mpeg_init_au(u32 mpeg, u32, u32 unit) {
    if (!film_at(mpeg) || !memory().contains(unit, sizeof(Unit))) return kWrongValue;
    store(unit, Unit{.decoded = Time{~0u, ~0u}});
    return 0;
}

// ---- Its pictures

s32 host::mpeg_get_avc_au(u32 mpeg, u32 stream, u32 unit, u32 attributes) {
    Film *film = film_at(mpeg);
    if (!film || !memory().contains(unit, sizeof(Unit))) return kWrongParameter;
    if (film->pictures >= film->length()) return nothing_left(unit);
    const u64 shown = film->pictures * kPictureTicks;
    store(unit, Unit{Time::of(shown), Time::of(shown - std::min(shown, kPictureTicks)), stream, kPacket});
    if (attributes != 0u && memory().contains(attributes, 4u)) memory().store32(attributes, 1u);
    ++film->pictures;
    return 0;
}

s32 host::mpeg_avc_decode_mode(u32, u32) { return 0; }
s32 host::mpeg_avc_decode_flush(u32) { return 0; }

s32 host::mpeg_avc_decode(u32 mpeg, u32 unit, u32 frame_width, u32 buffer, u32 init) {
    Film *film = film_at(mpeg);
    if (!film || !film->header || !memory().contains(unit, sizeof(Unit)) || !memory().contains(buffer, 4u) || !memory().contains(init, 4u)) return kWrongValue;
    const u32 width = film->header->streams.empty() ? 0u : film->header->streams[0].width, height = film->header->streams.empty() ? 0u : film->header->streams[0].height;
    if (frame_width == 0u) frame_width = width;
    if (width == 0u || height == 0u || frame_width < width) return kWrongPicture;
    const u32 picture = memory().load32(buffer), row = frame_width * 4u;
    if (picture == 0u || !memory().contains(picture, static_cast<std::size_t>(row) * height)) return kWrongValue;
    // GT_TEXTURE_DUMP leaves the pictures of a film out, as PPSSPP does (NotifyWriteFormattedFromMemory / IsVideo).
    if (texture_dump::enabled()) texture_dump::note_video(picture, static_cast<std::size_t>(row) * height);

    std::vector<std::uint8_t> pixels;
    u32 its_width = 0u, its_height = 0u, used = 0u;
    const bool whole = film->picture.next_frame(pixels, its_width, its_height, used);
    if (used != 0u && memory().contains(film->ring, sizeof(Ring))) {
        Ring ring = load<Ring>(film->ring);
        ring.used = std::max(0, ring.used - static_cast<s32>(used));
        store(film->ring, ring);
    }
    if (whole) {
        const u32 rows = std::min(its_height, height), bytes = std::min(its_width, width) * 4u;
        for (u32 y = 0u; y < rows; ++y) memory().copy_in(picture + y * row, std::span<const std::uint8_t>(pixels).subspan(static_cast<std::size_t>(y) * its_width * 4u, bytes));
        lcs::ge_gpu_backend_note_guest_write(picture, rows * row);  // the game draws it as a texture
    } else if (logged()) {
        std::cerr << "[mpeg] no picture yet (" << film->picture.queued_packets() << " packets queued)\n";
    }
    memory().store32(init, 1u);  // when its packets have not come yet, the picture before this one stays
    return 0;
}

// ---- Its sound

s32 host::mpeg_query_atrac_es_size(u32 mpeg, u32 elementary_bytes, u32 output_bytes) {
    if (!film_at(mpeg) || !memory().contains(elementary_bytes, 4u) || !memory().contains(output_bytes, 4u)) return kWrongValue;
    memory().store32(elementary_bytes, 2112u);
    memory().store32(output_bytes, kSoundBytes);
    return 0;
}

s32 host::mpeg_get_atrac_au(u32 mpeg, u32 stream, u32 unit, u32) {
    Film *film = film_at(mpeg);
    if (!film || !memory().contains(unit, sizeof(Unit))) return kWrongParameter;
    if (film->sounds >= film->length()) return nothing_left(unit);
    const Time shown = Time::of(film->sounds * kSoundTicks);
    store(unit, Unit{shown, shown, stream, kPacket});
    ++film->sounds;
    return 0;
}

s32 host::mpeg_atrac_decode(u32 mpeg, u32 unit, u32 buffer, s32) {
    Film *film = film_at(mpeg);
    if (!film || !memory().contains(unit, sizeof(Unit)) || !memory().contains(buffer, kSoundBytes)) return kWrongValue;
    auto sound = film->next_sound();
    sound.resize(kSoundBytes / sizeof(std::int16_t));  // silence when its packets have not come yet
    memory().copy_in(buffer, {reinterpret_cast<const std::uint8_t *>(sound.data()), kSoundBytes});
    return 0;
}

// Sound that is not compressed: the films of this game have none.
s32 host::mpeg_query_pcm_es_size(u32, u32 elementary_bytes, u32 output_bytes) {
    if (memory().contains(elementary_bytes, 4u)) memory().store32(elementary_bytes, 2112u);
    if (memory().contains(output_bytes, 4u)) memory().store32(output_bytes, 320u);
    return 0;
}

s32 host::mpeg_get_pcm_au(u32, s32, u32, u32) { return kNothingLeft; }

// ---- What a PSMF file says of itself

namespace {

constexpr s32 kNotStarted = static_cast<s32>(0x80615001u), kNotFound = static_cast<s32>(0x80615025u), kWrongStream = static_cast<s32>(0x80615100u);
constexpr s32 kWrongTime = static_cast<s32>(0x80615500u), kNotAFilm = static_cast<s32>(0x80615501u);

struct Description {
    std::vector<std::uint8_t> bytes;
    psmf::Header header;
    s32 stream{-1};  // the one that the game has chosen

    const psmf::Stream *chosen() const { return stream >= 0 && static_cast<std::size_t>(stream) < header.streams.size() ? &header.streams[static_cast<std::size_t>(stream)] : nullptr; }
};

std::map<u32, Description> descriptions;  // by the game's record of each

// Its first bytes. They go on until where the streams begin: where each picture is may be after the first 2,048.
std::optional<Description> describe(u32 address) {
    if (!memory().contains(address, psmf::kHeaderSize)) return std::nullopt;
    Description film;
    film.bytes.resize(psmf::kHeaderSize);
    memory().copy_out(address, film.bytes);
    auto header = psmf::parse(film.bytes);
    if (header && header->stream_offset > psmf::kHeaderSize && header->stream_offset <= 0x100000u && memory().contains(address, header->stream_offset)) {
        film.bytes.resize(header->stream_offset);
        memory().copy_out(address, film.bytes);
        header = psmf::parse(film.bytes);
    }
    if (!header) return std::nullopt;
    film.header = std::move(*header);
    return film;
}

void put(u32 address, u32 value) {
    if (memory().contains(address, 4u)) memory().store32(address, value);
}

template <class Answer>
s32 with_film(u32 record, Answer &&answer) {
    const auto film = descriptions.find(record);
    return film != descriptions.end() ? answer(film->second) : kNotStarted;
}

}  // namespace

void host::start_films() {
    films.clear();
    descriptions.clear();
    next_stream = 1;
}

s32 host::psmf_verify_psmf(u32 header) { return describe(header) ? 0 : kNotAFilm; }

s32 host::psmf_query_stream_offset(u32 header, u32 offset) {
    const auto film = describe(header);
    if (!film) return kNotAFilm;
    put(offset, film->header.stream_offset);
    return 0;
}

s32 host::psmf_query_stream_size(u32 header, u32 bytes) {
    const auto film = describe(header);
    if (!film) return kNotAFilm;
    put(bytes, film->header.stream_size);
    return 0;
}

s32 host::psmf_set_psmf(u32 record, u32 header) {
    auto film = describe(header);
    if (!film || !memory().contains(record, sizeof(Psmf))) return kNotAFilm;
    store(record, Psmf{.version = film->header.raw_version, .header_bytes = psmf::kHeaderSize, .header = header, .stream_bytes = film->header.stream_size});
    descriptions[record] = std::move(*film);
    return 0;
}

s32 host::psmf_get_psmf_version(u32 record) {
    return with_film(record, [](const Description &film) { return static_cast<s32>(film.header.raw_version); });
}

s32 host::psmf_get_presentation_start_time(u32 record, u32 time) {
    return with_film(record, [&](const Description &film) { return put(time, film.header.start_time), 0; });
}

s32 host::psmf_get_presentation_end_time(u32 record, u32 time) {
    return with_film(record, [&](const Description &film) { return put(time, film.header.end_time), 0; });
}

s32 host::psmf_get_number_of_specific_streams(u32 record, s32 type) {
    return with_film(record, [&](const Description &film) { return static_cast<s32>(psmf::count_streams(film.header, type)); });
}

s32 host::psmf_specify_stream(u32 record, s32 stream) {
    return with_film(record, [&](Description &film) {
        if (stream < 0 || static_cast<std::size_t>(stream) >= film.header.streams.size()) return kWrongStream;
        film.stream = stream;
        return 0;
    });
}

s32 host::psmf_get_current_stream_type(u32 record, u32 type, u32 channel) {
    return with_film(record, [&](const Description &film) {
        const psmf::Stream *stream = film.chosen();
        if (!stream) return kNotFound;
        put(type, static_cast<u32>(stream->type)), put(channel, stream->channel);
        return 0;
    });
}

s32 host::psmf_get_video_info(u32 record, u32 info) {
    return with_film(record, [&](const Description &film) {
        const psmf::Stream *stream = film.chosen();
        if (!stream || stream->type != psmf::kAvc) return kWrongStream;
        put(info, stream->width), put(info + 4u, stream->height);
        return 0;
    });
}

s32 host::psmf_check_ep_map(u32 record) {
    return with_film(record, [](const Description &film) {
        const psmf::Stream *stream = film.chosen();
        return stream && !psmf::ep_map(film.bytes, *stream).empty() ? 0 : kNotFound;
    });
}

s32 host::psmf_get_ep_with_timestamp(u32 record, u32 time, u32 entry) {
    return with_film(record, [&](const Description &film) {
        if (time < film.header.start_time) return kWrongTime;
        const psmf::Stream *stream = film.chosen();
        const auto found = stream ? psmf::find_ep(psmf::ep_map(film.bytes, *stream), time) : std::nullopt;
        if (!found) return kNotFound;
        if (memory().contains(entry, sizeof(EntryPoint))) store(entry, EntryPoint{found->pts, found->offset, found->index, found->pic_offset});
        return 0;
    });
}

}  // namespace gt
