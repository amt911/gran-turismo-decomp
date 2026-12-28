// The console's synthesizer: 32 voices that play recordings (Sony's ADPCM, "VAG") or noise, each with an envelope, and an echo for all of them. The
// game asks for a piece of the mix at a time.
//
// The arithmetic comes from lcs-recomp's lcs/host/lcs_sas.cpp at commit ab91e87fe38f3efc5e4443069e7ce6b5a43e615b (https://github.com/elmasas/lcs-recomp),
// MIT License, reproduced below as required.
//
// MIT License
//
// Copyright (c) 2026 PSPRecomp contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/sound.hpp"

#include <algorithm>
#include <array>
#include <optional>
#include <vector>

namespace gt {
namespace {

using host::memory;
using host::s64;
using host::u64;

// PPSSPP v1.20.4, Core/HLE/ErrorCodes.h
constexpr s32 error(u32 code) { return static_cast<s32>(code); }
constexpr s32 kWrongPiece = error(0x80420001u), kWrongVoices = error(0x80420002u), kWrongOutput = error(0x80420003u), kWrongRate = error(0x80420004u);
constexpr s32 kWrongAddress = error(0x80420005u), kNoSuchVoice = error(0x80420010u), kWrongNoise = error(0x80420011u), kWrongPitch = error(0x80420012u);
constexpr s32 kWrongCurve = error(0x80420013u), kWrongArgument = error(0x80420014u), kWrongLoop = error(0x80420015u), kWrongMoment = error(0x80420016u);
constexpr s32 kWrongVolume = error(0x80420018u), kWrongStep = error(0x80420019u), kWrongEcho = error(0x80420020u), kWrongFeedback = error(0x80420021u);
constexpr s32 kWrongDelay = error(0x80420022u), kWrongEchoVolume = error(0x80420023u), kNotStarted = error(0x80420100u), kNotWhenSeparate = error(0x800001FFu);

constexpr s32 kFullVolume = 0x1000;

// ---- The envelope: how loud a voice is from the moment its key goes down until it ends

class Envelope {
  public:
    enum Part { kAttack, kDecay, kSustain, kRelease, kParts };
    static constexpr s64 kLoudest = 0x40000000;

    std::array<s32, kParts> step{};
    std::array<s32, kParts> curve{0, 1, 1, 1};
    s32 sustain{};  // where the decay ends
    bool given{};   // the game has said something of it; without that, it rises in 8 samples and falls in 32

    u32 height() const { return static_cast<u32>(height_); }
    bool over() const { return part_ == kParts; }

    void key_on(u32 delay) { height_ = 0, part_ = kAttack, delay_ = given ? delay : 0u; }
    void key_off() { part_ = kRelease; }
    void silence() { height_ = 0; }

    // One sample more.
    void advance(bool key) {
        if (!given) {
            height_ = key ? std::min(kLoudest, height_ + kLoudest / 8) : std::max<s64>(0, height_ - kLoudest / 32);
            if (!key && height_ == 0) part_ = kParts;
            return;
        }
        if (delay_ != 0u) {
            --delay_;
            height_ = 0;
            return;
        }
        if (part_ == kParts) {
            height_ = 0;
            return;
        }
        if (!key) part_ = kRelease;
        height_ = along(curve[part_], step[part_]);
        if (part_ == kAttack && (height_ >= kLoudest || height_ < 0)) height_ = kLoudest, part_ = kDecay;
        else if (part_ == kDecay && height_ <= sustain) height_ = std::max(0, sustain), part_ = kSustain;
        else if (part_ == kSustain && height_ <= 0) part_ = kRelease;
        else if (part_ == kRelease && height_ <= 0) part_ = kParts;
        height_ = std::clamp<s64>(height_, 0, kLoudest);
    }

  private:
    s64 along(s32 curve_now, s32 step_now) const {
        const s64 by = std::max(0, step_now), from_top = height_ - kLoudest;
        switch (curve_now) {
            case 0: return height_ + by;
            case 1: return height_ - by;
            case 2: return height_ + (height_ <= kLoudest / 4 * 3 ? by : by / 4);
            case 3: return height_ + ((-from_top * by) >> 32) - (by + 3) / 4;
            case 4: return height_ + ((-from_top * by) >> 32) + 0x4000;
            case 5: return by;
            default: return height_;
        }
    }

    s64 height_{};
    int part_{kParts};
    u32 delay_{};
};

// The short form of an envelope: two numbers of 16 bits, as in the first PlayStation.
void unpack(Envelope &envelope, u32 first, u32 second) {
    const auto rate = [](u32 value, u32 scale) {
        value &= 0x7Fu;
        return value == 0x7Fu ? 0 : static_cast<s32>(std::max(1u, ((7u - value % 4u) << scale) >> (value / 4u)));
    };
    const auto halving = [](u32 times) { return times == 0u ? 0x7FFFFFFF : static_cast<s32>(0x80000000u >> times); };
    envelope.step[Envelope::kAttack] = rate(first >> 8u, 26u);
    envelope.curve[Envelope::kAttack] = (first & 0x8000u) == 0u ? 0 : 2;
    envelope.step[Envelope::kDecay] = halving((first >> 4u) & 0xFu);
    envelope.curve[Envelope::kDecay] = 3;
    envelope.sustain = static_cast<s32>(((first & 0xFu) + 1u) << 26u);
    const s32 sustain_curve = static_cast<s32>(second >> 14u);
    envelope.curve[Envelope::kSustain] = sustain_curve;
    envelope.step[Envelope::kSustain] = rate(second >> 6u, sustain_curve == 3 ? 24u : 26u);
    const u32 release = second & 0x1Fu;
    const bool straight = (second & 0x20u) == 0u;
    envelope.curve[Envelope::kRelease] = straight ? 1 : 3;
    envelope.step[Envelope::kRelease] = release == 31u ? 0 : !straight ? halving(release) : release == 30u ? 0x40000000 : release == 29u ? 1 : static_cast<s32>(0x10000000u >> release);
    envelope.given = true;
}

// ---- What a voice plays

// Blocks of 16 bytes with 28 samples each: how to guess a sample from the two before it, what to do at the end of the block, and the errors of the guesses.
class Recording {
  public:
    static constexpr u32 kBlock = 16u;

    Recording() = default;
    Recording(u32 data, s32 bytes, bool loops) : data_(data), bytes_(static_cast<u32>(bytes)), loops_(loops) {}

    // From the beginning again.
    void rewind() { *this = Recording(data_, static_cast<s32>(bytes_), loops_); }

    std::optional<s32> next() {
        if (in_block_ == samples_.size() && !decode()) return std::nullopt;
        return samples_[in_block_++];
    }

  private:
    enum Mark : u32 { kLast = 1u, kRepeat = 3u, kLoopStart = 6u, kNothing = 7u };

    bool decode() {
        static constexpr std::array<s32, 16> kFromLast{0, 60, 115, 98, 122, 0, 0, 52, 55, 60, 0, 0, 0, 2, 125, 0};
        static constexpr std::array<s32, 16> kFromOneBefore{0, 0, -52, -55, -60, 0, 0, 0, -2, -125, 0, -91, 0, -216, -6, -151};
        if (data_ == 0u || bytes_ == 0u || ended_) return false;
        if (at_ + kBlock > bytes_) {
            if (!loops_) return false;
            at_ = loop_start_;
        }
        if (!memory().contains(data_ + at_, kBlock)) return false;
        std::array<std::uint8_t, kBlock> block;
        memory().copy_out(data_ + at_, block);
        const u32 mark = block[1];
        if (mark == kNothing) {
            ended_ = true;
            return false;
        }
        const u32 guess = block[0] >> 4u, scale = block[0] & 0xFu;
        for (u32 i = 0u; i < samples_.size(); ++i) {
            const u32 half = i % 2u != 0u ? block[2u + i / 2u] >> 4u : block[2u + i / 2u] & 0xFu;
            const s32 off = static_cast<std::int16_t>(half << 12u) >> scale;
            const s32 sample = std::clamp(off + (last_ * kFromLast[guess] + one_before_ * kFromOneBefore[guess] + 32) / 64, -32768, 32767);
            samples_[i] = static_cast<std::int16_t>(sample);
            one_before_ = last_;
            last_ = sample;
        }
        if (mark == kLoopStart) loop_start_ = at_;
        at_ += kBlock;
        in_block_ = 0u;
        if (mark == kRepeat && loops_) at_ = loop_start_;
        else if (mark == kRepeat || mark == kLast) ended_ = true;
        return true;
    }

    u32 data_{};
    u32 bytes_{};
    bool loops_{};
    bool ended_{};
    u32 at_{};
    u32 loop_start_{};
    std::array<std::int16_t, 28> samples_{};
    std::size_t in_block_{28u};
    s32 last_{};
    s32 one_before_{};
};

// Up or down, as the last bit of a number that is always shifting says.
struct Noise {
    s32 frequency{};
    u32 bits{0x13579BDFu};
    u32 phase{};
    s32 sample{};

    s32 next() {
        for (phase += static_cast<u32>(frequency) + 1u; phase >= 64u; phase -= 64u) {
            bits = bits >> 1u | ((bits ^ bits >> 1u ^ bits >> 21u ^ bits >> 31u) & 1u) << 31u;
            sample = (bits & 1u) != 0u ? 12288 : -12288;
        }
        return sample;
    }
};

struct Volumes {
    s32 left{};
    s32 right{};
};

class Voice {
  public:
    static constexpr u32 kSameSpeed = 0x1000u;

    Envelope envelope;
    Volumes volume;
    Volumes to_echo;
    u32 pitch{kSameSpeed};
    bool paused{};

    bool key() const { return key_; }
    bool playing() const { return playing_; }

    void use(Recording recording) { recording_ = recording, plays_ = Plays::kRecording, begin(); }
    void use(Noise noise) { noise_ = noise, plays_ = Plays::kNoise, begin(); }

    void key_on() {
        key_ = true;
        begin();
        playing_ = plays_ != Plays::kNothing;
        envelope.key_on(plays_ == Plays::kRecording ? 33u : 32u);
    }

    void key_off() {
        key_ = false;
        envelope.key_off();
    }

    // Adds its sound to both mixes.
    void play(std::vector<s32> &mix, std::vector<s32> &echo) {
        if (paused) return;
        for (std::size_t i = 0u; i < mix.size() && playing_; i += 2u) {
            envelope.advance(key_);
            if (envelope.over()) playing_ = false;
            const s64 height = envelope.height();
            if (!playing_ || height == 0) continue;
            const s64 sample = plays_ == Plays::kRecording ? recorded() : noise_.next();
            const auto add = [&](s32 &to, s32 loud) { to += static_cast<s32>((sample * ((loud * height) >> 30)) >> 12); };
            add(mix[i], volume.left), add(mix[i + 1u], volume.right), add(echo[i], to_echo.left), add(echo[i + 1u], to_echo.right);
        }
    }

  private:
    enum class Plays { kNothing, kRecording, kNoise };

    void begin() {
        recording_.rewind();
        noise_ = Noise{.frequency = noise_.frequency};
        now_ = after_ = std::nullopt;
        between_ = 0u;
        if (key_) playing_ = true;
    }

    void stop() {
        playing_ = key_ = false;
        envelope.silence();
    }

    // At another speed than its own, a sample falls between two of the recording.
    s32 recorded() {
        if (!now_) now_ = recording_.next();
        if (now_ && !after_) after_ = recording_.next();
        if (!now_) {
            stop();
            return 0;
        }
        const s32 sample = *now_ + (after_.value_or(*now_) - *now_) * static_cast<s32>(between_) / static_cast<s32>(kSameSpeed);
        for (between_ += pitch; between_ >= kSameSpeed; between_ -= kSameSpeed) {
            if (!after_) {
                stop();
                break;
            }
            now_ = after_;
            after_ = recording_.next();
        }
        return sample;
    }

    Plays plays_{};
    Recording recording_;
    Noise noise_;
    bool key_{};
    bool playing_{};
    std::optional<s32> now_, after_;
    u32 between_{};  // of `now_` and `after_`, in parts of kSameSpeed
};

// ---- The echo

class Echo {
  public:
    s32 delay{};
    s32 feedback{};
    Volumes volume;

    void set_type(s32 type) {
        if (type == type_) return;
        type_ = type;
        past_.clear();
        at_ = 0u;
    }

    // Turns what the voices sent into what is heard.
    void apply(std::vector<s32> &sound) {
        if (type_ >= 0 && past_.empty()) past_.assign(kPast, {});
        const std::size_t back = 64u + static_cast<std::size_t>(type_) * 73u + static_cast<std::size_t>(delay) * 24u;
        for (std::size_t i = 0u; i < sound.size(); i += 2u) {
            std::array<s32, 2> before{};
            if (type_ >= 0) {
                before = past_[(at_ + kPast - back) % kPast];
                for (std::size_t side = 0u; side < 2u; ++side)
                    past_[at_][side] = static_cast<s32>(std::clamp<s64>(sound[i + side] + static_cast<s64>(before[side]) * feedback / 128, -0x7FFFFF, 0x7FFFFF));
                at_ = (at_ + 1u) % kPast;
            }
            sound[i] = static_cast<s32>(((static_cast<s64>(sound[i]) + before[0]) * volume.left) >> 12);
            sound[i + 1u] = static_cast<s32>(((static_cast<s64>(sound[i + 1u]) + before[1]) * volume.right) >> 12);
        }
    }

  private:
    static constexpr std::size_t kPast = 16384u;  // samples

    s32 type_{-1};  // none: what is sent is heard as it is
    std::vector<std::array<s32, 2>> past_;
    std::size_t at_{};
};

// ---- The whole of it. The game keeps 64 bytes for it, which are its name for the synthesizer

struct Synthesizer {
    u32 core{};
    u32 piece{};         // samples of each mix
    bool separate{};     // the voices and what goes to the echo, for the game to mix
    std::array<Voice, 32> voices;
    Echo echo;
    bool dry{true};  // the voices are heard
    bool wet{};      // their echo is heard
};
std::optional<Synthesizer> synthesizer;

template <class Change>
s32 with_synthesizer(u32 core, Change &&change) {
    if (!synthesizer || synthesizer->core != core) return kNotStarted;
    return change(*synthesizer);
}

template <class Change>
s32 with_voice(u32 core, s32 voice, Change &&change) {
    return with_synthesizer(core, [&](Synthesizer &all) { return voice < 0 || voice >= 32 ? kNoSuchVoice : change(all.voices[static_cast<std::size_t>(voice)]); });
}

// One bit for each voice.
template <class Asked>
u32 which_voices(u32 core, Asked &&asked) {
    return static_cast<u32>(with_synthesizer(core, [&](Synthesizer &all) {
        u32 voices = 0u;
        for (std::size_t i = 0u; i < all.voices.size(); ++i) voices |= asked(all.voices[i]) ? 1u << i : 0u;
        return static_cast<s32>(voices);
    }));
}

std::int16_t sound_of(s64 value) { return static_cast<std::int16_t>(std::clamp<s64>(value, -32768, 32767)); }

struct Mixes {
    std::vector<s32> voices, echo;
};

Mixes play(Synthesizer &all) {
    Mixes mixes{std::vector<s32>(all.piece * 2u), std::vector<s32>(all.piece * 2u)};
    for (Voice &voice : all.voices) voice.play(mixes.voices, mixes.echo);
    return mixes;
}

void write(u32 out, const std::vector<std::int16_t> &sound) { memory().copy_in(out, {reinterpret_cast<const std::uint8_t *>(sound.data()), sound.size() * sizeof(std::int16_t)}); }

// Left and right, one after the other. `before`: what the game had there, with the volume that it asks for.
void mix(Synthesizer &all, u32 out, Volumes before) {
    Mixes mixes = play(all);
    std::vector<std::int16_t> sound(all.piece * 2u);
    if (before.left != 0 || before.right != 0) memory().copy_out(out, {reinterpret_cast<std::uint8_t *>(sound.data()), sound.size() * sizeof(std::int16_t)});
    if (all.wet) all.echo.apply(mixes.echo);
    for (std::size_t i = 0u; i < sound.size(); ++i) {
        const s64 had = (static_cast<s64>(sound[i]) * (i % 2u == 0u ? before.left : before.right)) >> 12;
        sound[i] = sound_of(had + (all.dry ? mixes.voices[i] : 0) + (all.wet ? mixes.echo[i] : 0));
    }
    write(out, sound);
}

// The left of the voices, their right, the left of what goes to the echo and its right.
void mix_separate(Synthesizer &all, u32 out) {
    const Mixes mixes = play(all);
    std::vector<std::int16_t> sound(all.piece * 4u);
    for (std::size_t i = 0u; i < all.piece; ++i) {
        sound[i] = sound_of(mixes.voices[i * 2u]);
        sound[all.piece + i] = sound_of(mixes.voices[i * 2u + 1u]);
        sound[all.piece * 2u + i] = sound_of(mixes.echo[i * 2u]);
        sound[all.piece * 3u + i] = sound_of(mixes.echo[i * 2u + 1u]);
    }
    write(out, sound);
}

// The parts of the envelope that a call changes: bit 0 the attack, bit 3 the release.
bool asks_for(s32 flags, std::size_t part) { return (static_cast<u32>(flags) >> part & 1u) != 0u; }

}  // namespace

void host::start_voices() { synthesizer.reset(); }

s32 host::sas_init(u32 core, u32 grain, u32 max_voices, u32 output_mode, u32 sample_rate) {
    if (core % 64u != 0u || !memory().contains(core, 64u)) return kWrongAddress;
    if (max_voices == 0u || max_voices > 32u) return kWrongVoices;
    if (grain < 64u || grain > 2048u || grain % 32u != 0u) return kWrongPiece;
    if (output_mode > 1u) return kWrongOutput;
    if (sample_rate != 44'100u) return kWrongRate;
    synthesizer.emplace();
    synthesizer->core = core, synthesizer->piece = grain, synthesizer->separate = output_mode == 1u;
    memory().zero(core, 64u);
    return 0;
}

s32 host::sas_set_voice(u32 core, s32 voice, u32 data, s32 bytes, s32 loop) {
    return with_voice(core, voice, [&](Voice &it) {
        if (bytes == 0 || static_cast<u32>(bytes) % Recording::kBlock != 0u) return kWrongArgument;
        if (loop != 0 && loop != 1) return kWrongLoop;
        const s32 good = std::max(bytes, 0);
        if (memory().contains(data, static_cast<std::size_t>(good)) || good == 0) it.use(Recording(data, good, loop == 1));
        return 0;
    });
}

s32 host::sas_set_noise(u32 core, s32 voice, s32 frequency) {
    return with_voice(core, voice, [&](Voice &it) {
        if (frequency < 0 || frequency >= 64) return kWrongNoise;
        it.use(Noise{.frequency = frequency});
        return 0;
    });
}

s32 host::sas_set_pitch(u32 core, s32 voice, s32 pitch) {
    return with_voice(core, voice, [&](Voice &it) {
        if (pitch < 0 || pitch > 0x4000) return kWrongPitch;
        it.pitch = static_cast<u32>(pitch);
        return 0;
    });
}

s32 host::sas_set_volume(u32 core, s32 voice, s32 left, s32 right, s32 effect_left, s32 effect_right) {
    return with_voice(core, voice, [&](Voice &it) {
        for (const s32 volume : {left, right, effect_left, effect_right})
            if (volume < -kFullVolume || volume > kFullVolume) return kWrongVolume;
        it.volume = {left, right}, it.to_echo = {effect_left, effect_right};
        return 0;
    });
}

s32 host::sas_set_adsr(u32 core, s32 voice, s32 flags, s32 attack, s32 decay, s32 sustain, s32 release) {
    return with_voice(core, voice, [&](Voice &it) {
        const std::array<s32, Envelope::kParts> step{attack, decay, sustain, release};
        for (std::size_t i = 0u; i < step.size(); ++i)
            if (asks_for(flags, i) && step[i] < 0) return kWrongStep;
        for (std::size_t i = 0u; i < step.size(); ++i)
            if (asks_for(flags, i)) it.envelope.step[i] = step[i], it.envelope.given = true;
        return 0;
    });
}

s32 host::sas_set_adsr_mode(u32 core, s32 voice, s32 flags, s32 attack, s32 decay, s32 sustain, s32 release) {
    return with_voice(core, voice, [&](Voice &it) {
        // The curves that go up are even and those that go down odd; the sustain may go either way.
        const std::array<s32, Envelope::kParts> curve{attack & 0x7FFFFFFF, decay & 0x7FFFFFFF, sustain & 0x7FFFFFFF, release & 0x7FFFFFFF};
        const std::array<bool, Envelope::kParts> wrong{curve[0] > 5 || curve[0] % 2 != 0, curve[1] > 5 || curve[1] % 2 == 0, curve[2] > 5, curve[3] > 5 || curve[3] % 2 == 0};
        for (std::size_t i = 0u; i < curve.size(); ++i)
            if (asks_for(flags, i) && wrong[i]) return kWrongCurve;
        for (std::size_t i = 0u; i < curve.size(); ++i)
            if (asks_for(flags, i)) it.envelope.curve[i] = curve[i], it.envelope.given = true;
        return 0;
    });
}

s32 host::sas_set_sl(u32 core, s32 voice, s32 level) {
    return with_voice(core, voice, [&](Voice &it) {
        it.envelope.sustain = level, it.envelope.given = true;
        return 0;
    });
}

s32 host::sas_set_simple_adsr(u32 core, s32 voice, u32 first, u32 second) {
    return with_voice(core, voice, [&](Voice &it) {
        if ((second & 0x2000u) != 0u) return kWrongCurve;
        unpack(it.envelope, first & 0xFFFFu, second & 0xFFFFu);
        return 0;
    });
}

s32 host::sas_set_key_on(u32 core, s32 voice) {
    return with_voice(core, voice, [](Voice &it) {
        if (it.paused || it.key()) return kWrongMoment;
        it.key_on();
        return 0;
    });
}

s32 host::sas_set_key_off(u32 core, s32 voice) {
    return with_voice(core, voice, [](Voice &it) {
        if (it.paused || !it.key()) return kWrongMoment;
        it.key_off();
        return 0;
    });
}

s32 host::sas_set_pause(u32 core, u32 voices, s32 pause) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        for (std::size_t i = 0u; i < all.voices.size(); ++i)
            if ((voices >> i & 1u) != 0u) all.voices[i].paused = pause != 0;
        return 0;
    });
}

u32 host::sas_get_pause_flag(u32 core) {
    return which_voices(core, [](const Voice &voice) { return voice.paused; });
}

u32 host::sas_get_end_flag(u32 core) {
    return which_voices(core, [](const Voice &voice) { return !voice.playing(); });
}

s32 host::sas_get_envelope_height(u32 core, s32 voice) {
    return with_voice(core, voice, [](const Voice &it) { return static_cast<s32>(it.envelope.height()); });
}

s32 host::sas_get_outputmode(u32 core) {
    return with_synthesizer(core, [](const Synthesizer &all) { return all.separate ? 1 : 0; });
}

s32 host::sas_rev_type(u32 core, s32 type) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        if (type < -1 || type > 8) return kWrongEcho;
        all.echo.set_type(type);
        return 0;
    });
}

s32 host::sas_rev_param(u32 core, s32 delay, s32 feedback) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        if (delay < 0 || delay >= 128) return kWrongDelay;
        if (feedback < 0 || feedback >= 128) return kWrongFeedback;
        all.echo.delay = delay, all.echo.feedback = feedback;
        return 0;
    });
}

s32 host::sas_rev_evol(u32 core, u32 left, u32 right) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        if (left > kFullVolume || right > kFullVolume) return kWrongEchoVolume;
        all.echo.volume = {static_cast<s32>(left), static_cast<s32>(right)};
        return 0;
    });
}

s32 host::sas_rev_von(u32 core, s32 dry, s32 wet) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        all.dry = dry != 0, all.wet = wet != 0;
        return 0;
    });
}

s32 host::sas_core(u32 core, u32 out) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        if (!memory().contains(out, all.piece * (all.separate ? 8u : 4u))) return kWrongArgument;
        if (all.separate) mix_separate(all, out);
        else mix(all, out, {});
        return 0;
    });
}

s32 host::sas_core_with_mix(u32 core, u32 in_out, s32 left, s32 right) {
    return with_synthesizer(core, [&](Synthesizer &all) {
        if (all.separate) return kNotWhenSeparate;
        if (!memory().contains(in_out, all.piece * 4u)) return kWrongArgument;
        if (left < 0 || left > kFullVolume || right < 0 || right > kFullVolume) return kWrongVolume;
        mix(all, in_out, {left, right});
        return 0;
    });
}

}  // namespace gt
