#include "unwind_input.hpp"

#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace gt {
namespace {

constexpr std::size_t kMaxFrames = 64u;
constexpr unsigned kRa = 31u;
// The registers _Unwind_RaiseException takes into its context: the arguments, the callee-saved ones, gp, sp, fp, ra.
constexpr unsigned kGprs[] = {4u, 5u, 6u, 7u, 16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 28u, 29u, 30u, 31u};

std::string hex(std::uint32_t value) {
    char text[16];
    std::snprintf(text, sizeof text, "0x%08X", value);
    return text;
}

std::string register_name(unsigned reg) {
    if (reg >= 16u && reg <= 23u) return "s" + std::to_string(reg - 16u);
    if (reg >= 4u && reg <= 7u) return "a" + std::to_string(reg - 4u);
    switch (reg) {
    case 28u: return "gp";
    case 29u: return "sp";
    case 30u: return "fp";
    case 31u: return "ra";
    default: return reg >= 32u ? "f" + std::to_string(reg - 32u) : "r" + std::to_string(reg);
    }
}

std::string differs(const std::string &what, std::uint32_t original, std::uint32_t decompiled) {
    return "unwinder input: " + what + ": original " + hex(original) + ", decompiled " + hex(decompiled);
}

} // namespace

EhTable EhTable::parse(std::string_view tsv) {
    EhTable table;
    std::istringstream lines{std::string(tsv)};
    std::string line;
    while (std::getline(lines, line)) {
        std::istringstream in(line);
        std::string start, slots;
        EhRow row;
        unsigned variable = 0u;
        if (!(in >> start >> row.size >> row.frame_size >> variable)) continue;
        row.start = static_cast<std::uint32_t>(std::strtoul(start.c_str(), nullptr, 0));
        row.variable = variable != 0u;
        if (in >> slots) {
            std::istringstream list(slots);
            std::string item;
            while (std::getline(list, item, ',')) {
                const std::size_t colon = item.find(':');
                if (colon == std::string::npos) continue;
                row.slots.emplace_back(static_cast<unsigned>(std::strtoul(item.c_str(), nullptr, 10)),
                                       static_cast<std::uint32_t>(std::strtoul(item.c_str() + colon + 1u, nullptr, 10)));
            }
        }
        table.rows_[row.start] = std::move(row);
    }
    return table;
}

const EhRow *EhTable::find(std::uint32_t pc) const {
    auto it = rows_.upper_bound(pc);
    if (it == rows_.begin()) return nullptr;
    --it;
    return pc - it->first < it->second.size ? &it->second : nullptr;
}

UnwindInput capture_unwind_input(const EhTable &table, const UnwindRegisters &regs, const WordReader &read) {
    UnwindInput input;
    input.regs = regs;
    std::uint32_t pc = regs.gpr[31], sp = regs.gpr[29];
    while (input.frames.size() < kMaxFrames) {
        const EhRow *row = table.find(pc - 1u);  // a return address is just past its call, maybe past its function
        if (row == nullptr) break;
        if (row->variable) {
            input.variable = true;
            break;
        }
        UnwindFrame frame{pc, sp + row->frame_size, {}};
        bool has_ra = false;
        for (const auto &[reg, offset] : row->slots) {
            const std::uint32_t value = read(sp + offset);
            frame.slots.emplace_back(reg, value);
            if (reg == kRa) {
                pc = value;
                has_ra = true;
            }
        }
        sp = frame.cfa;
        input.frames.push_back(std::move(frame));
        if (!has_ra) {
            pc = 0u;
            break;
        }
    }
    input.end_pc = pc;
    return input;
}

bool unwind_can_leave(const UnwindInput &original, std::uint32_t entry_ra) {
    return !original.variable && original.end_pc == entry_ra;
}

UnwindVerdict judge_unwind(const UnwindInput &original, const UnwindInput &decompiled, std::uint32_t call_sentinel,
                           std::uint32_t entry_ra) {
    using Kind = UnwindVerdict::Kind;
    if (original.variable || decompiled.variable) return {Kind::NotComparable, "unwinder stop: a variable frame on the chain"};
    if (!unwind_can_leave(original, entry_ra))
        return {Kind::NotComparable, "unwinder stop: no handler can be reached, the original's stack ends at " + hex(original.end_pc)};
    // Frame 0 is __cxa_throw's: a sentinel there is a throw made with an ordinary call, a bug of the body under test.
    for (std::size_t i = 1u; i < decompiled.frames.size(); ++i)
        for (const auto &[reg, value] : decompiled.frames[i].slots)
            if (reg == kRa && value == call_sentinel)
                return {Kind::NotComparable, "unwinder stop: the throw crossed an ordinary call of a decompiled body (known limit)"};
    for (const unsigned reg : kGprs)
        if (original.regs.gpr[reg] != decompiled.regs.gpr[reg])
            return {Kind::Mismatch, differs(register_name(reg), original.regs.gpr[reg], decompiled.regs.gpr[reg])};
    for (unsigned reg = 20u; reg < 32u; ++reg)
        if (original.regs.fpr[reg] != decompiled.regs.fpr[reg])
            return {Kind::Mismatch, differs(register_name(32u + reg), original.regs.fpr[reg], decompiled.regs.fpr[reg])};
    if (original.regs.vfpu != decompiled.regs.vfpu || original.regs.vfpu_ctrl != decompiled.regs.vfpu_ctrl)
        return {Kind::Mismatch, "unwinder input: VFPU state differs"};
    for (std::size_t i = 0u; i < original.frames.size() && i < decompiled.frames.size(); ++i) {
        const UnwindFrame &a = original.frames[i], &b = decompiled.frames[i];
        const std::string where = "frame " + std::to_string(i) + " (in " + hex(a.pc) + ")";
        if (a.cfa != b.cfa) return {Kind::Mismatch, differs(where + " CFA", a.cfa, b.cfa)};
        for (std::size_t s = 0u; s < a.slots.size() && s < b.slots.size(); ++s)
            if (a.slots[s] != b.slots[s])
                return {Kind::Mismatch, differs(where + " saved " + register_name(a.slots[s].first), a.slots[s].second, b.slots[s].second)};
        if (a.slots.size() != b.slots.size()) return {Kind::Mismatch, "unwinder input: " + where + " is a different function's frame"};
    }
    if (original.frames.size() != decompiled.frames.size())
        return {Kind::Mismatch, "unwinder input: " + std::to_string(original.frames.size()) + " frames in the original, " +
                                    std::to_string(decompiled.frames.size()) + " in the decompiled run"};
    return {};
}

} // namespace gt
