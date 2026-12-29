// The songs, in Sony's ATRAC3+ format. The game reads a song from the disc a piece at a time and leaves each piece in a buffer that it shares with the
// console; the console gives back the sound, a frame at a time. Here the pieces are kept in their places of the file and the frames decoded by FFmpeg
// (atrac_decoder.hpp). Codes: PPSSPP v1.20.4, Core/HLE/ErrorCodes.h.
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/sound.hpp"

#include "atrac_decoder.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace gt {
namespace {

using host::memory;
using host::store;
using host::u64;
using Bytes = std::vector<std::uint8_t>;

constexpr s32 kNoFreeSong = static_cast<s32>(0x80630003u), kNoSuchSong = static_cast<s32>(0x80630005u), kUnknownFormat = static_cast<s32>(0x80630006u);
constexpr s32 kNothingMoreToGive = static_cast<s32>(0x80630009u), kTooMany = static_cast<s32>(0x80630013u), kWrongAddress = static_cast<s32>(0x800200D3u);
constexpr u32 kNewCodec = 0x1000u;       // ATRAC3+; the old one, ATRAC3, is not decoded and gives silence
constexpr u32 kLastPieceGiven = ~0u;     // as frames that remain
constexpr std::size_t kStereoSample = 4u;  // bytes

// ---- What the first bytes of the file say: a RIFF file, made of pieces with a name of four letters and a size

struct Description {
    bool new_codec{};
    u32 file_bytes{};
    u32 sound_at{};  // where the frames begin
    u32 sound_bytes{};
    u32 channels{};
    u32 rate{};
    u32 frame_bytes{};
    u32 samples{};
    s32 loop_start{-1};
    s32 loop_end{-1};

    u32 frame_samples() const { return new_codec ? 2048u : 1024u; }
};

std::optional<Description> describe(std::span<const std::uint8_t> file) {
    const auto word = [&](std::size_t at) { u32 value; std::memcpy(&value, file.data() + at, sizeof value); return value; };
    const auto half = [&](std::size_t at) { return word(at - 2u) >> 16u; };
    const auto called = [&](std::size_t at, std::string_view name) { return std::memcmp(file.data() + at, name.data(), name.size()) == 0; };
    if (file.size() < 12u || !called(0u, "RIFF") || !called(8u, "WAVE") || word(4u) > ~0u - 8u) return std::nullopt;
    Description song;
    song.file_bytes = word(4u) + 8u;
    bool format_found = false, sound_found = false;
    for (u64 at = 12u, next; at + 8u <= file.size(); at = next) {
        const u32 bytes = word(at + 4u);
        const u64 inside = at + 8u;
        next = inside + bytes + bytes % 2u;
        if (called(at, "data")) {  // usually only its beginning is here yet
            song.sound_at = static_cast<u32>(inside);
            song.sound_bytes = bytes;
            sound_found = true;
        }
        if (next > file.size()) break;
        if (called(at, "fmt ") && bytes >= 16u) {
            const u32 codec = half(inside);
            if (codec != 0xFFFEu && codec != 0x0270u) return std::nullopt;
            song.new_codec = codec == 0xFFFEu;
            song.channels = half(inside + 2u);
            song.rate = word(inside + 4u);
            song.frame_bytes = half(inside + 12u);
            format_found = true;
        } else if (called(at, "fact") && bytes >= 4u) {
            song.samples = word(inside);
        } else if (called(at, "smpl") && bytes >= 60u && word(inside + 28u) != 0u) {
            song.loop_start = static_cast<s32>(word(inside + 44u));
            song.loop_end = static_cast<s32>(word(inside + 48u));
        }
    }
    if (!format_found || !sound_found || song.channels == 0u || song.channels > 2u || song.rate == 0u || song.frame_bytes == 0u) return std::nullopt;
    if (song.samples == 0u) song.samples = song.sound_bytes / song.frame_bytes * song.frame_samples();
    return song;
}

// ---- The file, as far as it has arrived, and its sound

class Sound {
  public:
    explicit Sound(const Description &song) : song_(song), file_(song.new_codec ? song.file_bytes : 0u), here_(file_.size()) {}

    void add(u32 at, std::span<const std::uint8_t> piece) {
        if (at >= file_.size()) return;
        piece = piece.first(std::min<std::size_t>(piece.size(), file_.size() - at));
        std::ranges::copy(piece, file_.begin() + at);
        std::fill_n(here_.begin() + at, piece.size(), true);
    }

    std::vector<std::int16_t> samples(u64 first, std::size_t count) {
        std::vector<std::int16_t> sound(count * 2u);
        if (file_.empty()) return sound;
        for (std::size_t done = 0u; done < count;) {
            const u64 within = (first + done) % song_.frame_samples();
            const std::size_t taken = std::min<std::size_t>(song_.frame_samples() - within, count - done);
            std::copy_n(frame((first + done) / song_.frame_samples()).begin() + static_cast<std::ptrdiff_t>(within * 2u), taken * 2u, sound.begin() + static_cast<std::ptrdiff_t>(done * 2u));
            done += taken;
        }
        return sound;
    }

  private:
    // Silence when some of its bytes have not arrived.
    const std::vector<std::int16_t> &frame(u64 number) {
        if (kept_number_ == number) return kept_;
        kept_number_ = number;
        kept_.assign(song_.frame_samples() * 2u, 0);
        const u64 at = song_.sound_at + number * song_.frame_bytes, end = at + song_.frame_bytes;
        if (end > file_.size() || std::find(here_.begin() + static_cast<std::ptrdiff_t>(at), here_.begin() + static_cast<std::ptrdiff_t>(end), false) != here_.begin() + static_cast<std::ptrdiff_t>(end)) {
            next_.reset();
            return kept_;
        }
        if (!decoder_.is_open() && !decoder_.open(song_.channels, song_.rate, song_.frame_bytes)) return kept_;
        if (next_ != number) decoder_.reset();  // each frame leans on the one before
        next_ = number + 1u;
        const auto sound = decoder_.decode({file_.data() + at, song_.frame_bytes});
        std::copy_n(sound.begin(), std::min(sound.size(), kept_.size()), kept_.begin());
        return kept_;
    }

    Description song_;
    Bytes file_;
    std::vector<bool> here_;
    AtracFrameDecoder decoder_;
    std::optional<u64> next_;  // the frame that follows the last one decoded
    std::optional<u64> kept_number_;
    std::vector<std::int16_t> kept_;
};

struct Song {
    explicit Song(const Description &from = {}) : description(from), sound(from) {}

    Description description;
    Sound sound;
    u32 buffer{};
    u32 buffer_bytes{};
    u32 waiting{};  // bytes of the buffer that have not sounded yet
    u32 next_byte{};  // of the file, for the game to bring
    u32 write_at{};  // in the buffer
    u32 offered{};   // how many bytes the game was told that it could bring
    u64 position{};  // samples
    s32 loops{};     // left; negative, for ever
};

std::array<std::optional<Song>, 6> songs;

Song *song_of(s32 number) { return number >= 0 && number < static_cast<s32>(songs.size()) && songs[static_cast<std::size_t>(number)] ? &*songs[static_cast<std::size_t>(number)] : nullptr; }

s32 free_place() {
    const auto place = std::ranges::find_if(songs, [](const auto &song) { return !song; });
    return place == songs.end() ? kNoFreeSong : static_cast<s32>(place - songs.begin());
}

// The song whose beginning is in `buffer`. The game will bring the rest to the same buffer, round and round.
s32 load_song(s32 number, u32 buffer, u32 bytes) {
    if (bytes < 12u || !memory().contains(buffer, bytes)) return kUnknownFormat;
    Bytes beginning(bytes);
    memory().copy_out(buffer, beginning);
    const auto description = describe(beginning);
    if (!description) return kUnknownFormat;
    if (number < 0) number = free_place();
    if (number < 0) return number;
    Song &song = songs[static_cast<std::size_t>(number)].emplace(*description);
    song.sound.add(0u, beginning);
    song.buffer = buffer;
    song.buffer_bytes = bytes;
    song.waiting = std::min(bytes > description->sound_at ? bytes - description->sound_at : 0u, description->sound_bytes);
    song.next_byte = std::min(bytes, description->file_bytes);
    return number;
}

bool writable(std::initializer_list<u32> addresses) { return std::ranges::all_of(addresses, [](u32 address) { return address == 0u || memory().contains(address, 4u); }); }

void put(u32 address, u32 value) {
    if (address != 0u) memory().store32(address, value);
}

bool go_back(Song &song) {
    if (song.loops == 0 || song.description.loop_start < 0) return false;
    if (song.loops > 0) --song.loops;
    song.position = static_cast<u32>(song.description.loop_start);
    return true;
}

}  // namespace

void host::start_songs() { songs = {}; }

s32 host::atrac_reinit(s32, s32) { return 0; }

s32 host::atrac_get_atrac_id(u32 codec) {
    const s32 number = free_place();
    if (number >= 0) songs[static_cast<std::size_t>(number)].emplace(Description{.new_codec = codec == kNewCodec});
    return number;
}

s32 host::atrac_set_data_and_get_id(u32 buffer, u32 bytes) { return load_song(-1, buffer, bytes); }

s32 host::atrac_set_data(s32 atrac, u32 buffer, u32 bytes) { return !song_of(atrac) ? kNoSuchSong : std::min(load_song(atrac, buffer, bytes), 0); }

s32 host::atrac_release_atrac_id(s32 atrac) {
    if (!song_of(atrac)) return kNoSuchSong;
    songs[static_cast<std::size_t>(atrac)].reset();
    return 0;
}

// Only for songs with more sound after their loop.
s32 host::atrac_is_second_buffer_needed(s32 atrac) { return song_of(atrac) ? 0 : kNoSuchSong; }

s32 host::atrac_get_stream_data_info(s32 atrac, u32 write_position, u32 writable_bytes, u32 read_offset) {
    Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    if (!writable({write_position, writable_bytes, read_offset})) return kWrongAddress;
    song->offered = std::min({song->description.file_bytes - song->next_byte, song->buffer_bytes - song->waiting, song->buffer_bytes - song->write_at});
    put(write_position, song->buffer + song->write_at);
    put(writable_bytes, song->offered);
    put(read_offset, song->next_byte);
    return 0;
}

s32 host::atrac_add_stream_data(s32 atrac, u32 bytes) {
    Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    if (song->next_byte >= song->description.file_bytes) return bytes == 0u ? 0 : kNothingMoreToGive;
    if (bytes > song->offered) return kTooMany;
    if (memory().contains(song->buffer + song->write_at, bytes)) {
        Bytes piece(bytes);
        memory().copy_out(song->buffer + song->write_at, piece);
        song->sound.add(song->next_byte, piece);
    }
    song->waiting += bytes;
    song->next_byte += bytes;
    song->write_at = (song->write_at + bytes) % song->buffer_bytes;
    song->offered = 0u;
    return 0;
}

s32 host::atrac_decode_data(s32 atrac, u32 out, u32 samples, u32 end, u32 remaining_frames) {
    Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    const Description &about = song->description;
    if (!writable({samples, end, remaining_frames}) || (out != 0u && !memory().contains(out, about.frame_samples() * kStereoSample))) return kWrongAddress;
    if (song->position >= about.samples && !go_back(*song)) {
        put(samples, 0u), put(end, 1u), put(remaining_frames, 0u);
        return 0;
    }
    const u32 count = static_cast<u32>(std::min<u64>(about.frame_samples(), about.samples - song->position));
    const auto sound = song->sound.samples(song->position, count);
    if (out != 0u) memory().copy_in(out, {reinterpret_cast<const std::uint8_t *>(sound.data()), count * kStereoSample});
    song->position += count;
    song->waiting -= std::min(song->waiting, about.frame_bytes);
    put(samples, count);
    put(end, count == 0u || (song->position >= about.samples && song->loops == 0) ? 1u : 0u);  // no samples: a loop with nothing in it
    put(remaining_frames, song->waiting / about.frame_bytes);
    return 0;
}

s32 host::atrac_get_remain_frame(s32 atrac, u32 remaining_frames) {
    const Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    if (!memory().contains(remaining_frames, 4u)) return kWrongAddress;
    put(remaining_frames, song->next_byte >= song->description.file_bytes ? kLastPieceGiven : song->waiting / song->description.frame_bytes);
    return 0;
}

s32 host::atrac_get_next_sample(s32 atrac, u32 samples) {
    const Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    if (!memory().contains(samples, 4u)) return kWrongAddress;
    const Description &about = song->description;
    put(samples, about.samples > song->position ? static_cast<u32>(std::min<u64>(about.samples - song->position, about.frame_samples())) : 0u);
    return 0;
}

s32 host::atrac_get_max_sample(s32 atrac, u32 samples) {
    const Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    if (!memory().contains(samples, 4u)) return kWrongAddress;
    put(samples, song->description.frame_samples());
    return 0;
}

s32 host::atrac_get_sound_sample(s32 atrac, u32 end_sample, u32 loop_start, u32 loop_end) {
    const Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    if (!writable({end_sample, loop_start, loop_end})) return kWrongAddress;
    const Description &about = song->description;
    put(end_sample, about.samples == 0u ? 0u : about.samples - 1u);
    put(loop_start, static_cast<u32>(about.loop_start));
    put(loop_end, static_cast<u32>(about.loop_end));
    return 0;
}

s32 host::atrac_set_loop_num(s32 atrac, s32 loops) {
    Song *song = song_of(atrac);
    if (!song) return kNoSuchSong;
    song->loops = loops;
    return 0;
}

}  // namespace gt
