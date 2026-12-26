// Functions from 08C08000 on, in address order.
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C08004u, func_08C08004, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089DFA40(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C08028u, func_08C08028, Word, (Game &)) {
    return 0x08C8D43Cu;
}

GT_FUNCTION(0x08C08034u, func_08C08034, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0803Cu, func_08C0803C, Word, (Game &)) {
    return 0x08C8D43Cu;
}

GT_FUNCTION(0x08C08048u, func_08C08048, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C08050u, func_08C08050, Word, (Game &)) {
    return 0x08C8D43Cu;
}

GT_FUNCTION(0x08C0805Cu, func_08C0805C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C08064u, func_08C08064, Word, (Game &)) {
    return 0x08C8D43Cu;
}

GT_FUNCTION(0x08C08070u, func_08C08070, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C08150u, func_08C08150, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C08714u, func_08C08714, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8D540u + 4u), static_lo = word(game, 0x08C8D540u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C0860C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C0875Cu, func_08C0875C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0876Cu, func_08C0876C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C087A8u, func_08C087A8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C087B8u, func_08C087B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE210u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C087F4u, func_08C087F4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C08804u, func_08C08804, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C08840u, func_08C08840, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C08850u, func_08C08850, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C08F6Cu, func_08C08F6C, Word, (Game &game, u32 a0)) {
    return func_089E2548(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C08F74u, func_08C08F74, Void, (Game &game, u32 a0)) {
    func_089E2660(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0921Cu, func_08C0921C, Word, (Game &game, u32 a0)) {
    return func_089E2EE4(game, a0 + 0xFFFFFFC8u);
}

// Resizes a list of 8-byte entries to match the object's count, telling the listener about each one.
GT_FUNCTION(0x08C09224u, func_08C09224, Void, (Game &game, u32 self, u32 listener)) {
    Frame frame(game, 0x60u);
    const s32 count = static_cast<s32>(word(game, self + 8u));
    if (count > 0) {
        const u32 list = word(game, self + 0xCu);
        const u32 end = word(game, list + 4u);
        const u32 begin = word(game, list);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        if (static_cast<u32>(count) < size) {
            func_08BF1080(game, list, begin + (static_cast<u32>(count) << 3), end);
        } else {
            func_08BF1768(game, list, end, static_cast<u32>(count) - size, frame.at(0xC));
        }
        s32 index = 0;
        do {
            const u32 entries = word(game, self + 0xCu);
            const u32 table = word(game, listener);
            const u32 offset = static_cast<u32>(index) << 3;
            const u32 data = word(game, entries);
            put(game, frame.at(0x18), 0x08D74FDCu);
            put(game, frame.at(0x20), data + offset);
            put(game, frame.at(0x1C), 0xFFFFFFFFu);
            put(game, frame.at(0x14), 0x08CCDA08u);
            const u32 method = word(game, table + 8u);
            ++index;
            call_pointer(game, method, {listener, frame.at(0x14), table});
            const u32 text = word(game, frame.at(0x18));
            put(game, frame.at(0x14), 0x08CCD990u);
            const u32 rep = text - 0xCu;
            if (rep != 0x08D74FD0u) {
                const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
                if (left <= 0) func_08B8542C(game, rep);
            }
        } while (count != index);
        return;
    }
    u32 list = word(game, self + 0xCu);
    const u32 end = word(game, list + 4u);
    const u32 begin = word(game, list);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (size >= 2u) {
        func_08BF1080(game, list, begin + 8u, end);
    } else {
        func_08BF1768(game, list, end, 1u - size, frame.at(4));
    }
    list = word(game, self + 0xCu);
    const u32 data = word(game, list);
    put(game, frame.at(0x18), 0x08D74FDCu);
    put(game, frame.at(0x14), 0x08CCDA08u);
    put(game, frame.at(0x1C), 0xFFFFFFFFu);
    put(game, frame.at(0x20), data);
    func_089765C0(game, frame.at(0x14), listener);
    const u32 text = word(game, frame.at(0x18));
    const u32 rep = text - 0xCu;
    put(game, frame.at(0x14), 0x08CCD990u);
    if (rep != 0x08D74FD0u) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
}

GT_FUNCTION(0x08C09434u, func_08C09434, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08C09498: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C09498u, func_08C09498, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08C0950Cu, func_08C0950C, Word, (Game &)) {
    return 0x08C8D608u;
}

GT_FUNCTION(0x08C09518u, func_08C09518, Word, (Game &)) {
    return 32u;
}

// func_08C09520(this) -> whether the virtual +0x20 returns nonzero.
GT_FUNCTION(0x08C09520u, func_08C09520, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, word(game, self) + 32u), {self}).v0 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C09548u, func_08C09548, Word, (Game &game, u32 self)) {
    return word(game, self + 300u);
}

GT_FUNCTION(0x08C09550u, func_08C09550, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 300u, value);
}

GT_FUNCTION(0x08C09558u, func_08C09558, Word, (Game &game, u32 self)) {
    return word(game, self + 304u);
}

GT_FUNCTION(0x08C09560u, func_08C09560, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 304u, value);
}

GT_FUNCTION(0x08C09568u, func_08C09568, Float, (Game &game, u32 self)) {
    return float_at(game, self + 308u);
}

GT_FUNCTION(0x08C09570u, func_08C09570, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000134u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C09578u, func_08C09578, Float, (Game &game, u32 self)) {
    return float_at(game, self + 312u);
}

GT_FUNCTION(0x08C09580u, func_08C09580, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000138u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C09588u, func_08C09588, Float, (Game &game, u32 self)) {
    return float_at(game, self + 316u);
}

GT_FUNCTION(0x08C09590u, func_08C09590, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000013Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C09598u, func_08C09598, Float, (Game &game, u32 self)) {
    return float_at(game, self + 320u);
}

GT_FUNCTION(0x08C095A0u, func_08C095A0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000140u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C095A8u, func_08C095A8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 324u);
}

GT_FUNCTION(0x08C095B0u, func_08C095B0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000144u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C095B8u, func_08C095B8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 328u);
}

GT_FUNCTION(0x08C095C0u, func_08C095C0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000148u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C095C8u, func_08C095C8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 332u);
}

GT_FUNCTION(0x08C095D0u, func_08C095D0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000014Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C095D8u, func_08C095D8, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x150u) & 1u;
}

GT_FUNCTION(0x08C095E4u, func_08C095E4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x150u) & ~(1u << 0)) | (bit << 0);
    put(game, self + 0x150u, value);
    return value;
}

GT_FUNCTION(0x08C095F8u, func_08C095F8, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x150u) >> 1) & 1u;
}

GT_FUNCTION(0x08C09604u, func_08C09604, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x150u) & ~(1u << 1)) | (bit << 1);
    put(game, self + 0x150u, value);
    return value;
}

GT_FUNCTION(0x08C09618u, func_08C09618, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x150u);
    return (flags >> 2u) & 0x1u;
}

GT_FUNCTION(0x08C09624u, func_08C09624, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x150u) & ~(1u << 2u)) | ((a1 & 1u) << 2u);
    put(game, self + 0x150u, flags);
    return flags;
}

GT_FUNCTION(0x08C09638u, func_08C09638, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x150u) >> 3) & 1u;
}

GT_FUNCTION(0x08C09644u, func_08C09644, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x150u) & ~(1u << 3u)) | ((a1 & 1u) << 3u);
    put(game, self + 0x150u, flags);
    return flags;
}

GT_FUNCTION(0x08C09658u, func_08C09658, Word, (Game &game, u32 self)) {
    return word(game, self + 412u);
}

GT_FUNCTION(0x08C09660u, func_08C09660, Word, (Game &game, u32 self)) {
    return word(game, self + 420u);
}

GT_FUNCTION(0x08C09668u, func_08C09668, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 420u, value);
}

GT_FUNCTION(0x08C09670u, func_08C09670, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76EA0u));
        put(game, 0x08D76EA0u, node);
    }
    return word(game, 0x08D76EA0u);
}

GT_FUNCTION(0x08C0968Cu, func_08C0968C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089E5084(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_08C02440 with other constants:
GT_FUNCTION(0x08C096B0u, func_08C096B0, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, other);
    const u32 id = call_pointer(game, word(game, table + 0x114u), {other}).v0;
    const u32 kept = word(game, self + 0x1Cu);
    return id == kept ? 1u : 0u;
}

GT_FUNCTION(0x08C096ECu, func_08C096EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCF8E8u);
    func_089FD82C(game, self);
}

GT_FUNCTION(0x08C096FCu, func_08C096FC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCF8E8u);
    {
        Frame frame(game, 0x10u);
        func_089FD82C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C09730u, func_08C09730, Word, (Game &game, u32 ptmf, u32 self, u32 argument)) {
    const u32 tagged = word(game, ptmf + 8u);
    const u32 target_this = self + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    u32 function;
    if ((tagged & 1u) != 0u) {
        const u32 offset = word(game, ptmf + 4u);
        function = word(game, word(game, target_this) + offset);
    } else {
        function = word(game, ptmf + 4u);
    }
    Frame frame(game, 0x10u);
    return call_address(game, function, {target_this, argument}).v0;
}

GT_FUNCTION(0x08C0977Cu, func_08C0977C, Word, (Game &)) {
    return 0x08C8D60Cu;
}

GT_FUNCTION(0x08C09788u, func_08C09788, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C09790u, func_08C09790, Word, (Game &)) {
    return 0x08C8D60Cu;
}

GT_FUNCTION(0x08C0979Cu, func_08C0979C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C097A4u, func_08C097A4, Word, (Game &)) {
    return 0x08C8D60Cu;
}

GT_FUNCTION(0x08C097B0u, func_08C097B0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C097B8u, func_08C097B8, Word, (Game &)) {
    return 0x08C8D60Cu;
}

GT_FUNCTION(0x08C097C4u, func_08C097C4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C09864u, func_08C09864, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C098ACu, func_08C098AC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CCEAA0u);
    return 0x08CCEAA0u;
}

GT_FUNCTION(0x08C098BCu, func_08C098BC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCEAA0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C098CCu, func_08C098CC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76E98u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76E98u)) != 0u) {
            put(game, 0x08D76EA4u + 16u, 0x08D76EA4u + 4u);
            put(game, 0x08D76EA4u + 20u, 0u);
            put(game, 0x08D76EA4u + 4u, 0u);
            put(game, 0x08D76EA4u + 8u, 0u);
            put(game, 0x08D76EA4u + 12u, 0x08D76EA4u + 4u);
            (void)func_08B64494(game, 0x08D76E98u);
            (void)func_08B77B1C(game, 0x089E6748u);
        }
    }
    return 0x08D76EA4u;
}

GT_FUNCTION(0x08C0994Cu, func_08C0994C, Word, (Game &game, u32 a0)) {
    return func_089E6758(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C09954u, func_08C09954, Word, (Game &game, u32 a0)) {
    return func_089E68F8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0995Cu, func_08C0995C, Void, (Game &game, u32 a0)) {
    func_089E69F4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C09DD8u, func_08C09DD8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C09DE8u, func_08C09DE8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C09E24u, func_08C09E24, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C09E34u, func_08C09E34, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C09E70u, func_08C09E70, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C09E80u, func_08C09E80, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C09EBCu, func_08C09EBC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C09ECCu, func_08C09ECC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0A010u, func_08C0A010, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8D6C0u + 4u), static_lo = word(game, 0x08C8D6C0u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C09F08(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C0A850u, func_08C0A850, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C0A860u, func_08C0A860, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// func_08C0A8A0(vector = a0, position = a1, value = a2): a vector of words: insert *value before `position`. Room left (finish != end of storage): a non-null finish first receives the last element (finish[0] = finish[-1]), vector[4] = finish + 4, func_08B79BAC(finish - bytes, position, bytes) with bytes = ((finish - 4) - position) rounded down to words moves the tail up, position[0] = the value (read before the move). No room: the new capacity is 1 element (empty), twice the size, or the maximum when that overflows (a size of 0x3FFFFFFF reports through func_08B5ADDC(0x08CA7CD8) first); func_08A5BC20(capacity * 4, 4) allocates, func_08C0A870 copies the head [start, position) (the answer is where the new element goes: it gets *value when not null) and the tail [position, finish) behind it, func_08C0A860(start, finish, sp) ends the old range, func_08A5BC54(start, capacity bytes, 4) frees it when not null, and vector = (new start, new finish, new start + capacity bytes). v0 = the last callee's, or the new end of storage.
// Branches the routes do not take (checked against the asm by hand): room left in the vector (the in-place insert and the memmove), a non-empty vector growing (doubling) and the free of the old storage; every compared case grew an empty vector.
GT_FUNCTION(0x08C0A8A0u, func_08C0A8A0, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30);
    u32 finish = word(game, vector + 4u);
    const u32 storage_end = word(game, vector + 8u);
    if (finish != storage_end) {
        u32 top = finish;
        if (finish != 0u) {
            put(game, finish, word(game, finish - 4u));
            finish = word(game, vector + 4u);
            top = finish;
        }
        const u32 bytes = ((top - 4u) - position) & ~3u;
        put(game, vector + 4u, finish + 4u);
        const u32 moved = word(game, value);
        gt_libc_memmove(game, top - bytes, position, bytes);
        put(game, position, moved);
        return;
    }
    const s32 size = signed_of(finish - word(game, vector)) >> 2;
    if (size == 0x3FFFFFFF) (void)func_08B5ADDC(game, 0x08CA7CD8u);
    u32 capacity_bytes;
    if (size == 0) {
        capacity_bytes = 4u;
    } else {
        const u32 doubled = static_cast<u32>(size) << 1;
        capacity_bytes = doubled < static_cast<u32>(size) ? 0xFFFFFFFCu : doubled << 2;
    }
    const u32 fresh = func_08A5BC20(game, capacity_bytes, 4u);
    const u32 end_of_head = func_08C0A870(game, word(game, vector), position, fresh);
    if (end_of_head != 0u) put(game, end_of_head, word(game, value));
    const u32 new_finish = func_08C0A870(game, position, word(game, vector + 4u), end_of_head + 4u);
    func_08C0A860(game, word(game, vector), word(game, vector + 4u));
    const u32 old_start = word(game, vector);
    if (old_start != 0u) (void)func_08A5BC54(game, old_start);
    const u32 new_end = fresh + capacity_bytes;
    put(game, vector + 8u, new_end);
    put(game, vector + 4u, new_finish);
    put(game, vector, fresh);
}

GT_FUNCTION(0x08C0AA00u, func_08C0AA00, Word, (Game &game, u32 a0)) {
    return func_089ED370(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA08u, func_08C0AA08, Void, (Game &game, u32 a0)) {
    func_089ED38C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA10u, func_08C0AA10, Word, (Game &game, u32 a0)) {
    return func_089ED894(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA18u, func_08C0AA18, Void, (Game &game, u32 a0)) {
    func_089ED8B0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA20u, func_08C0AA20, Float, (Game &game, u32 self)) {
    return float_at(game, self + 584u);
}

GT_FUNCTION(0x08C0AA28u, func_08C0AA28, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000248u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0AA30u, func_08C0AA30, Float, (Game &game, u32 self)) {
    return float_at(game, self + 588u);
}

GT_FUNCTION(0x08C0AA38u, func_08C0AA38, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000024Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0AA40u, func_08C0AA40, Float, (Game &game, u32 self)) {
    return float_at(game, self + 592u);
}

GT_FUNCTION(0x08C0AA48u, func_08C0AA48, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000250u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0AA50u, func_08C0AA50, Float, (Game &game, u32 self)) {
    return float_at(game, self + 596u);
}

GT_FUNCTION(0x08C0AA58u, func_08C0AA58, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000254u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0AA60u, func_08C0AA60, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 608u);
}

GT_FUNCTION(0x08C0AA68u, func_08C0AA68, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 608u, value);
}

GT_FUNCTION(0x08C0AA70u, func_08C0AA70, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 609u);
}

GT_FUNCTION(0x08C0AA78u, func_08C0AA78, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 609u, value);
}

GT_FUNCTION(0x08C0AA80u, func_08C0AA80, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 610u);
}

GT_FUNCTION(0x08C0AA88u, func_08C0AA88, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 610u, value);
}

GT_FUNCTION(0x08C0AA90u, func_08C0AA90, Word, (Game &game, u32 self)) {
    return word(game, self + 3692u);
}

GT_FUNCTION(0x08C0AA98u, func_08C0AA98, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 3692u, value);
}

GT_FUNCTION(0x08C0AAA0u, func_08C0AAA0, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76EC8u));
        put(game, 0x08D76EC8u, node);
    }
    return word(game, 0x08D76EC8u);
}

GT_FUNCTION(0x08C0AABCu, func_08C0AABC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089EDBFC(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0AAC4u, func_08C0AAC4, Void, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    func_08C0AAA0(game, self);
}

GT_FUNCTION(0x08C0ABB0u, func_08C0ABB0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D840u + 0x4u);
    const u32 first = word(game, 0x08C8D840u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AAE0(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0ABE4u, func_08C0ABE4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D848u + 0x4u);
    const u32 first = word(game, 0x08C8D848u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AAE0(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AC18u, func_08C0AC18, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D850u + 0x4u);
    const u32 first = word(game, 0x08C8D850u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AAE0(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AD1Cu, func_08C0AD1C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D858u + 0x4u);
    const u32 first = word(game, 0x08C8D858u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AC4C(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AD50u, func_08C0AD50, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D860u + 0x4u);
    const u32 first = word(game, 0x08C8D860u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AC4C(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AD84u, func_08C0AD84, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D868u + 0x4u);
    const u32 first = word(game, 0x08C8D868u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AC4C(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0ADB8u, func_08C0ADB8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D870u + 0x4u);
    const u32 first = word(game, 0x08C8D870u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AC4C(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0ADECu, func_08C0ADEC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D878u + 0x4u);
    const u32 first = word(game, 0x08C8D878u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AC4C(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AEF0u, func_08C0AEF0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8D880u + 0x4u);
    const u32 first = word(game, 0x08C8D880u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08C0AE20(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AFC4u, func_08C0AFC4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8A0u + 0x4u);
    const u32 first = word(game, 0x08C8D8A0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0AF24(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AFF8u, func_08C0AFF8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8A8u + 0x4u);
    const u32 first = word(game, 0x08C8D8A8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0AF24(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B02Cu, func_08C0B02C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8B0u + 0x4u);
    const u32 first = word(game, 0x08C8D8B0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0AF24(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B100u, func_08C0B100, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8B8u + 0x4u);
    const u32 first = word(game, 0x08C8D8B8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0B060(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B134u, func_08C0B134, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8C0u + 0x4u);
    const u32 first = word(game, 0x08C8D8C0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0B060(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B168u, func_08C0B168, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8C8u + 0x4u);
    const u32 first = word(game, 0x08C8D8C8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0B060(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B19Cu, func_08C0B19C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8D0u + 0x4u);
    const u32 first = word(game, 0x08C8D8D0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0B060(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B1D0u, func_08C0B1D0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8D8u + 0x4u);
    const u32 first = word(game, 0x08C8D8D8u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0B060(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B2A4u, func_08C0B2A4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8D8E0u + 0x4u);
    const u32 first = word(game, 0x08C8D8E0u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08C0B204(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B2D8u, func_08C0B2D8, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76EC0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76EC0u)) != 0u) {
            put(game, 0x08D76ECCu + 16u, 0x08D76ECCu + 4u);
            put(game, 0x08D76ECCu + 20u, 0u);
            put(game, 0x08D76ECCu + 4u, 0u);
            put(game, 0x08D76ECCu + 8u, 0u);
            put(game, 0x08D76ECCu + 12u, 0x08D76ECCu + 4u);
            (void)func_08B64494(game, 0x08D76EC0u);
            (void)func_08B77B1C(game, 0x089EF1E4u);
        }
    }
    return 0x08D76ECCu;
}

GT_FUNCTION(0x08C0B358u, func_08C0B358, Word, (Game &game, u32 a0)) {
    return func_089EF1F4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B360u, func_08C0B360, Void, (Game &game, u32 a0)) {
    func_089EF8A8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B368u, func_08C0B368, Word, (Game &game, u32 a0)) {
    return func_089EF980(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B370u, func_08C0B370, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089EFBF0(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08C0B3B0u, func_08C0B3B0, Word, (Game &)) {
    return 0x08C8D8E8u;
}

GT_FUNCTION(0x08C0B3BCu, func_08C0B3BC, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C0B3C4u, func_08C0B3C4, Word, (Game &)) {
    return 0x08C8D8ECu;
}

GT_FUNCTION(0x08C0B3D0u, func_08C0B3D0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C0B3D8u, func_08C0B3D8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C0B3E0u, func_08C0B3E0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C0B3E8u, func_08C0B3E8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x14u;
    if (member == a1) return member;
    return gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x08C0B404u, func_08C0B404, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C0B40Cu, func_08C0B40C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A803C8(game);
    return value;
}

GT_FUNCTION(0x08C0B428u, func_08C0B428, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76EF0u));
        put(game, 0x08D76EF0u, node);
    }
    return word(game, 0x08D76EF0u);
}

GT_FUNCTION(0x08C0B444u, func_08C0B444, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089F17B0(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0B468u, func_08C0B468, Word, (Game &game, u32 a0)) {
    return func_089F3F30(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B470u, func_08C0B470, Void, (Game &game, u32 a0)) {
    func_089F4140(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B4F8u, func_08C0B4F8, Word, (Game &game, u32 a0)) {
    return func_089F4640(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B500u, func_08C0B500, Word, (Game &)) {
    return 0x08C8D974u;
}

GT_FUNCTION(0x08C0B50Cu, func_08C0B50C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0B514u, func_08C0B514, Float, (Game &game, u32 self)) {
    return float_at(game, self + 140u);
}

GT_FUNCTION(0x08C0B51Cu, func_08C0B51C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x0000008Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0B524u, func_08C0B524, Float, (Game &game, u32 self)) {
    return float_at(game, self + 144u);
}

GT_FUNCTION(0x08C0B52Cu, func_08C0B52C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000090u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0B534u, func_08C0B534, Float, (Game &game, u32 self)) {
    return float_at(game, self + 148u);
}

GT_FUNCTION(0x08C0B53Cu, func_08C0B53C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000094u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C0B544u, func_08C0B544, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 153u);
}

GT_FUNCTION(0x08C0B54Cu, func_08C0B54C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 153u, value);
}

// Sets both floats at a0+0x90 and a0+0x94.
GT_FUNCTION(0x08C0B554u, func_08C0B554, Void, (Game &game, u32 object, float f0)) {
    put_float(game, object + 0x90u, f0);
    put_float(game, object + 0x94u, f0);
}

GT_FUNCTION(0x08C0B560u, func_08C0B560, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76F18u));
        put(game, 0x08D76F18u, node);
    }
    return word(game, 0x08D76F18u);
}

GT_FUNCTION(0x08C0B57Cu, func_08C0B57C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089F6300(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C0B584u, func_08C0B584, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0B560(game, self);
}

GT_FUNCTION(0x08C0B5A0u, func_08C0B5A0, Word, (Game &)) {
    return 0x08C8D990u;
}

GT_FUNCTION(0x08C0B5ACu, func_08C0B5AC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0B5B4u, func_08C0B5B4, Word, (Game &)) {
    return 0x08C8D990u;
}

GT_FUNCTION(0x08C0B5C0u, func_08C0B5C0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0B5C8u, func_08C0B5C8, Word, (Game &)) {
    return 0x08C8D990u;
}

GT_FUNCTION(0x08C0B5D4u, func_08C0B5D4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0B674u, func_08C0B674, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0B9B4u, func_08C0B9B4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0B9C4u, func_08C0B9C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// Calls a member-function pointer to get an object, then a second one on it with the float.
GT_FUNCTION(0x08C0BABCu, func_08C0BABC, Word, (Game &game, u32 self, u32 object, float amount)) {
    u32 method = 0u;
    u32 receiver = 0u;
    u32 value = 0u;
    {
        const Frame frame(game, 0x20u);
        const u32 flags = word(game, self + 0x18u);
        const u32 adjusted = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
        const u32 pointer = word(game, self + 0x14u);
        u32 getter = pointer;
        if ((flags & 1u) != 0u) getter = word(game, word(game, adjusted) + pointer);
        value = call_pointer(game, getter, {adjusted, object, pointer}).v0;
        const u32 second_flags = word(game, self + 0x20u);
        receiver = value + static_cast<u32>(static_cast<s32>(second_flags) >> 1);
        if ((second_flags & 1u) != 0u) {
            const u32 slot = word(game, receiver) + word(game, self + 0x1Cu);
            method = word(game, slot);
            low_word_before(game, slot); low_word_before(game, slot);
        } else {
            method = word(game, self + 0x1Cu);
            low_word_before(game, 0u); low_word_before(game, 0u);
        }
    }
    return call_address(game, method, {receiver, value}, {amount}).v0;
}

} // namespace gt::game
