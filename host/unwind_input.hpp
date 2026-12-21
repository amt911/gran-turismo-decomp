// What the guest unwinder reads at a throw (docs/superpowers/specs/2026-12-21-synth-exceptions-design.md, stage 2). A synthetic
// case's two runs stop at entry to _Unwind_RaiseException; each captures the registers the unwinder takes and, frame by frame
// along the saved return addresses, the slots the FDE's CFI says it restores from. Equal input, same unwinder, same result.
// Pure: no Runtime, unit-tested in host/tests/unwind_input_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace gt {

constexpr std::uint32_t kUnwindRaise = 0x08B758A4u;  // _Unwind_RaiseException (the only entry the harness stops at)

struct EhRow {
    std::uint32_t start{}, size{}, frame_size{};
    bool variable{};                                           // the CFA is not sp-based
    std::vector<std::pair<unsigned, std::uint32_t>> slots;     // DWARF register, offset from the frame's sp
};

class EhTable {
public:
    static EhTable parse(std::string_view tsv);  // tools.eh_frames.rows_tsv
    const EhRow *find(std::uint32_t pc) const;
    std::size_t size() const noexcept { return rows_.size(); }

private:
    std::map<std::uint32_t, EhRow> rows_;
};

struct UnwindRegisters {
    std::array<std::uint32_t, 32> gpr{};
    std::array<std::uint32_t, 32> fpr{};
    std::array<std::uint32_t, 128> vfpu{};  // the unwinder leaves it to the catcher, so it is compared too
    std::array<std::uint32_t, 16> vfpu_ctrl{};
};

struct UnwindFrame {
    std::uint32_t pc{}, cfa{};
    std::vector<std::pair<unsigned, std::uint32_t>> slots;  // DWARF register, saved value
};

struct UnwindInput {
    UnwindRegisters regs;
    std::vector<UnwindFrame> frames;
    bool variable{};  // the chain reached a frame whose size is not fixed: the walk stopped there
    std::uint32_t end_pc{};  // the return address with no FDE where the walk stopped (0: a frame that saves none)
};

using WordReader = std::function<std::uint32_t(std::uint32_t)>;

UnwindInput capture_unwind_input(const EhTable &table, const UnwindRegisters &regs, const WordReader &read);

// Whether the original's exception can leave the function under test: its walk reaches the case's ra. When it cannot, the
// original itself terminates, no register is ever restored, and there is nothing to compare.
bool unwind_can_leave(const UnwindInput &original, std::uint32_t entry_ra);

struct UnwindVerdict {
    enum class Kind { Equal, Mismatch, NotComparable };
    Kind kind{Kind::Equal};
    std::string text;
};
// `call_sentinel` is the ra gt::call_guest gives a callee: in a frame above the throw it means the throw crossed a decompiled
// body's ordinary call, which the unwinder cannot walk through (a known limit of every decompiled body): not comparable.
// `entry_ra` is the case's ra: unless the original's walk gets there, the exception cannot leave the function under test (the
// original itself terminates), no register is ever restored, and the case is not comparable.
UnwindVerdict judge_unwind(const UnwindInput &original, const UnwindInput &decompiled, std::uint32_t call_sentinel,
                           std::uint32_t entry_ra);

} // namespace gt
