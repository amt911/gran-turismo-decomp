// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct ScriptEntry {
    u32 name;
    u32 data;
    u32 label;
};

constexpr ScriptEntry kScriptEntries1[] = {
    {0x08CF50F4u, 0x08C8CD90u, 0x08CA67CCu},
    {0x08CF50E4u, 0x08C8CD88u, 0x08CA67D8u},
    {0x08CF50D4u, 0x08C8CD80u, 0x08CA67E4u},
    {0x08CF50C4u, 0x08C8CD78u, 0x08CA67F8u},
    {0x08CF50B4u, 0x08C8CD70u, 0x08CA6804u},
    {0x08CF50A4u, 0x08C8CD68u, 0x08CA6810u},
    {0x08CF5094u, 0x08C8CD60u, 0x08CA6820u},
    {0x08CF5084u, 0x08C8CD58u, 0x08CA682Cu},
    {0x08CF5074u, 0x08C8CD50u, 0x08CA6838u},
    {0x08CF5064u, 0x08C8CD48u, 0x08CA6848u},
    {0x08CF5054u, 0x08C8CD40u, 0x08CA6850u},
    {0x08CF5044u, 0x08C8CD38u, 0x08CA6858u},
    {0x08CF5034u, 0x08C8CD30u, 0x08CA686Cu},
    {0x08CF5024u, 0x08C8CD28u, 0x08CA687Cu},
    {0x08CF5014u, 0x08C8CD20u, 0x08CA6890u},
    {0x08CF5004u, 0x08C8CD18u, 0x08CA68A4u},
    {0x08CF4FF4u, 0x08C8CD10u, 0x08CA68B4u},
    {0x08CF4FE4u, 0x08C8CD08u, 0x08CA68C4u},
    {0x08CF4FD4u, 0x08C8CD00u, 0x08CA68D0u},
    {0x08CF4FC4u, 0x08C8CCF8u, 0x08CA68DCu},
    {0x08CF4FB4u, 0x08C8CCF0u, 0x08CA68ECu},
    {0x08CF4FA4u, 0x08C8CCE8u, 0x08CA68FCu},
    {0x08CF4F94u, 0x08C8CCE0u, 0x08CA690Cu},
};

constexpr ScriptEntry kScriptEntries2[] = {
    {0x08CF55DCu, 0x08C8D4F8u, 0x08CA761Cu},
    {0x08CF55CCu, 0x08C8D4F0u, 0x08CA7628u},
    {0x08CF55BCu, 0x08C8D4E8u, 0x08CA7644u},
    {0x08CF55ACu, 0x08C8D4E0u, 0x08CA765Cu},
    {0x08CF559Cu, 0x08C8D4D8u, 0x08CA7664u},
    {0x08CF558Cu, 0x08C8D4D0u, 0x08CA766Cu},
    {0x08CF557Cu, 0x08C8D4C8u, 0x08CA7678u},
    {0x08CF556Cu, 0x08C8D4C0u, 0x08CA7688u},
    {0x08CF555Cu, 0x08C8D4B8u, 0x08CA7694u},
    {0x08CF554Cu, 0x08C8D4B0u, 0x08CA76A8u},
    {0x08CF553Cu, 0x08C8D4A8u, 0x08CA76BCu},
    {0x08CF552Cu, 0x08C8D4A0u, 0x08CA76CCu},
    {0x08CF551Cu, 0x08C8D498u, 0x08CA76DCu},
    {0x08CF550Cu, 0x08C8D490u, 0x08CA76ECu},
    {0x08CF54FCu, 0x08C8D488u, 0x08CA76FCu},
    {0x08CF54ECu, 0x08C8D480u, 0x08CA7708u},
    {0x08CF54DCu, 0x08C8D478u, 0x08CA7714u},
    {0x08CF54CCu, 0x08C8D470u, 0x08CA771Cu},
    {0x08CF54BCu, 0x08C8D468u, 0x08CA7724u},
    {0x08CF54ACu, 0x08C8D460u, 0x08CA7734u},
    {0x08CF549Cu, 0x08C8D458u, 0x08CA7744u},
    {0x08CF548Cu, 0x08C8D450u, 0x08CA7750u},
    {0x08CF547Cu, 0x08C8D448u, 0x08CA7760u},
};

u32 registration_mode(u32 mode, u32 tag, bool &unregistering) {
    unregistering = false;
    if (mode == 1u) {
        if (tag == 0xFFFFu) return 1u;
    } else if (mode == 0u) {
        if (tag == 0xFFFFu) {
            unregistering = true;
            return 1u;
        }
    }
    return 0xFFFFu;
}

u32 register_scripts(Game &game, Frame &frame, u32 (*registrar)(Game &, u32, u32, u32), u32 first_slot,
                     const ScriptEntry *entries, unsigned count) {
    u32 last = 0u;
    for (unsigned i = 0u; i < count; ++i) {
        const u32 descriptor = frame.at(first_slot - 8u * i);
        const u32 low = word(game, entries[i].data);
        const u32 high = word(game, entries[i].data + 4u);
        put(game, descriptor, low);
        put(game, descriptor + 4u, high);
        last = registrar(game, entries[i].name, entries[i].label, descriptor);
    }
    return last;
}

} // namespace

// Registers a class when (mode, tag) is (1, 0xFFFF): locks 0x08CF5134 and 0x08CF510C, sets up the class table,
// registers 23 natives; (0, 0xFFFF) unlocks and tail-calls 0x08B28DC4; other pairs answer 0xFFFF.
GT_FUNCTION(0x089CCAA4u, func_089CCAA4, Word, (Game &game, u32 mode, u32 tag)) {
    bool unregistering = false;
    const u32 answer = registration_mode(mode, tag, unregistering);
    if (answer == 0xFFFFu) return answer;
    Frame frame(game, 0xD0u);
    if (unregistering) {
        func_08B28DC4(game, 0x08CF510Cu);
        frame.close();
        return func_08B28DC4(game, 0x08CF5134u);
    }
    func_08B28DCC(game, 0x08CF5134u);
    func_08B28DCC(game, 0x08CF510Cu);
    func_08A92114(game, 0x08CF4F78u, 0x08CA67C0u, 0x1D0u, 0x089CC8A4u, 0x089D3CB0u, 0x089CC8C8u);
    func_08B2095C(game, 0x08CF5104u, 0x08C8CCC4u, 2u);
    func_0897D534(game, 0x08CF4F68u, 0x08CA67C0u, 0x089D0B80u, 0x089D0398u);
    return register_scripts(game, frame, with_words<func_08C02424>, 0xB0u, kScriptEntries1, 23u);
}

// Registers a second class for (1, 0xFFFF): locks 0x08CF55FC, sets up the class table and 23 natives;
// (0, 0xFFFF) unlocks and tail-calls 0x08B28DC4; other pairs answer 0xFFFF.
GT_FUNCTION(0x089DFAD4u, func_089DFAD4, Word, (Game &game, u32 mode, u32 tag)) {
    bool unregistering = false;
    const u32 answer = registration_mode(mode, tag, unregistering);
    if (answer == 0xFFFFu) return answer;
    Frame frame(game, 0xD0u);
    if (unregistering) {
        frame.close();
        return func_08B28DC4(game, 0x08CF55FCu);
    }
    func_08B28DCC(game, 0x08CF55FCu);
    func_08A92114(game, 0x08CF5460u, 0x08CA7610u, 0x230u, 0x089DF9F8u, 0x089E2DA4u, 0x089DFA1Cu);
    func_08B2095C(game, 0x08CF55F4u, 0x08C8D42Cu, 2u);
    func_08B2095C(game, 0x08CF55ECu, 0x08C8D41Cu, 2u);
    func_0897D534(game, 0x08CF5450u, 0x08CA7610u, 0x089E2F68u, 0x089E2F24u);
    return register_scripts(game, frame, with_words<func_08C0800C>, 0xB0u, kScriptEntries2, 23u);
}

} // namespace gt::game
