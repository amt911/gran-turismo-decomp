// Unit tests for the diff harness's import record & replay log (host/import_replay.cpp). Synthetic data
// only. Plain executable, run by CTest.
#include "import_replay.hpp"

#include <array>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

std::array<std::uint32_t, 8> args(std::uint32_t a0, std::uint32_t a1 = 0u, std::uint32_t a2 = 0u) {
    return {a0, a1, a2, 0u, 0u, 0u, 0u, 0u};
}

gt::ImportRecord record(std::uint32_t stub, unsigned mask, std::array<std::uint32_t, 8> a) {
    gt::ImportRecord r;
    r.stub = stub;
    r.arg_mask = static_cast<std::uint8_t>(mask);
    r.args = a;
    return r;
}

} // namespace

// Guest memory for the scripted tests: a map of address -> bytes; unmapped addresses throw.
std::uint8_t guest_byte(const std::vector<std::uint8_t> &memory, std::uint32_t base, std::uint32_t address) {
    if (address < base || address - base >= memory.size()) throw std::runtime_error("unmapped");
    return memory[address - base];
}

void scripted_tests() {
    using gt::ImportLog;
    const auto &table = gt::scripted_nids();
    std::vector<std::uint8_t> memory{'a', 'b', 'c', 0, 'x', 'y'};
    const std::uint32_t base = 0x08900000u;
    const gt::ByteReader read = [&](std::uint32_t address) { return guest_byte(memory, base, address); };
    // sceIoWrite(fd=5, buf, size=3)
    const auto &write = table.at(0x42EC03ACu);
    const auto write_args = args(5u, base, 3u);
    const auto original = gt::plan_scripted_call(0x08C70000u, write, write_args, read, std::nullopt);
    check(original.scripted && original.reads.size() == 1u && original.reads[0].length == 3u, "IoWrite reads size bytes at a1");
    check(original.gprs.size() == 2u && original.gprs[0] == std::make_pair(2u, 3u), "IoWrite answers its size");
    {
        ImportLog log;
        log.append(original);
        const auto reads = gt::read_ranges(write, write_args, read);
        check(log.next(0x08C70000u, write_args, &reads).record != nullptr, "same call, same bytes: matches");
        check(!log.leftover(), "nothing left over");
        check(log.next(0x08C70000u, write_args, &reads).record == nullptr, "an extra call is a mismatch");
    }
    {
        ImportLog log;
        log.append(original);
        memory[1] = 'Z';
        const auto reads = gt::read_ranges(write, write_args, read);
        const auto match = log.next(0x08C70000u, write_args, &reads);
        check(match.record == nullptr && match.error.find("bytes at 0x08900001 differ") != std::string::npos, "one byte different: bytes at ... differ");
        memory[1] = 'b';
    }
    {
        ImportLog log;
        log.append(original);
        const auto other = args(5u, base, 2u);
        const auto reads = gt::read_ranges(write, other, read);
        check(log.next(0x08C70000u, other, &reads).record == nullptr, "a different size is a mismatch");
        check(log.leftover().has_value(), "a missing call is leftover");
    }
    {   // a different file descriptor: a0 is in the mask
        ImportLog log;
        log.append(original);
        const auto other = args(6u, base, 3u);
        const auto reads = gt::read_ranges(write, other, read);
        check(log.next(0x08C70000u, other, &reads).record == nullptr, "a different fd is a mismatch");
    }
    // reply override
    check(gt::plan_scripted_call(0x08C70000u, write, write_args, read, 0x80010001u).gprs[0].second == 0x80010001u, "a reply override wins");
    // sceIoRead(fd, buf, size): zero bytes, answer = count, cap 4096
    const auto &io_read = table.at(0x6A638D83u);
    const auto got = gt::plan_scripted_call(0x08C70010u, io_read, args(5u, base, 10000u), read, std::nullopt);
    check(got.ram.size() == 1u && got.ram[0].bytes.size() == 4096u && got.gprs[0].second == 4096u, "IoRead writes min(size, 4096) bytes, answers the count");
    check(gt::plan_scripted_call(0x08C70010u, io_read, args(5u, base, 0u), read, std::nullopt).ram.empty(), "IoRead of 0 bytes writes nothing");
    // delay: no reads, only a0 compared
    const auto &delay = table.at(0xCEADEB47u);
    ImportLog log;
    log.append(gt::plan_scripted_call(0x08C7A988u, delay, args(2000u), read, std::nullopt));
    check(log.next(0x08C7A988u, args(1999u)).record == nullptr, "a different delay is a mismatch");
    {   // WaitSema(a), WaitSema(b), SignalSema(a): the three orders a sabotaged body could make
        const gt::ScriptedImport wait_like{0x03u, gt::ScriptedReply::Fixed, 0u, 0u, {}, 0u, {}};
        const auto make = [&] {
            ImportLog l;
            l.append(gt::plan_scripted_call(0x08C7AA20u, wait_like, args(10u, 1u), read, std::nullopt));
            l.append(gt::plan_scripted_call(0x08C7AA20u, wait_like, args(11u, 1u), read, std::nullopt));
            l.append(gt::plan_scripted_call(0x08C7AA08u, wait_like, args(10u, 1u), read, std::nullopt));
            return l;
        };
        ImportLog ok = make();
        check(ok.next(0x08C7AA20u, args(10u, 1u)).record && ok.next(0x08C7AA20u, args(11u, 1u)).record &&
                  ok.next(0x08C7AA08u, args(10u, 1u)).record && !ok.leftover(), "the original's order replays");
        ImportLog swapped = make();
        check(swapped.next(0x08C7AA20u, args(11u, 1u)).record == nullptr, "the two waits swapped: mismatch");
        ImportLog wrong_stub = make();
        check(wrong_stub.next(0x08C7AA08u, args(10u, 1u)).record == nullptr, "a signal before the waits: mismatch");
        ImportLog dropped = make();
        (void)dropped.next(0x08C7AA20u, args(10u, 1u));
        (void)dropped.next(0x08C7AA08u, args(10u, 1u));  // the second wait dropped: rejected here already
        check(dropped.leftover().has_value(), "a dropped call leaves the original's call unmatched");
        ImportLog count_changed = make();
        check(count_changed.next(0x08C7AA20u, args(10u, 2u)).record == nullptr, "a changed count (a1) is a mismatch");
    }
    // unreadable and oversize ranges throw
    bool threw = false;
    try { gt::read_ranges(write, args(5u, 0x10u, 3u), read); } catch (const std::runtime_error &) { threw = true; }
    check(threw, "an unreadable range throws");
    threw = false;
    try { gt::read_ranges(write, args(5u, base, 0x7FFFFFFFu), read); } catch (const std::runtime_error &) { threw = true; }
    check(threw, "a range over the cap throws");
    // a C string read stops at its NUL and includes it
    gt::ScriptedImport open_like;
    open_like.arg_mask = 0x01u;
    open_like.read_count = 1u;
    open_like.reads[0] = {0u, gt::ReadLength::CString, 0u, 0u};
    check(gt::read_ranges(open_like, args(base), read)[0].length == 4u, "a C string includes its NUL");
}

int main() {
    using gt::ImportLog;
    scripted_tests();
    {
        std::vector<std::uint8_t> before(3u * 4096u, 0u), after = before;
        after[10] = 1u;
        after[11] = 2u;
        after[4096u * 2u + 5u] = 9u;
        const auto runs = gt::ram_changes(before, after, 0x08000000u);
        check(runs.size() == 2u, "two separate changed runs");
        check(runs.size() == 2u && runs[0].address == 0x0800000Au && runs[0].bytes == std::vector<std::uint8_t>({1, 2}),
              "first run: address and the changed bytes only");
        check(runs.size() == 2u && runs[1].address == 0x08002005u && runs[1].bytes.size() == 1u,
              "second run, in a later page");
        std::vector<std::uint8_t> target = before;
        gt::apply_ram(target, 0x08000000u, runs);
        check(target == after, "applying the runs reproduces the after image");
        check(gt::ram_changes(before, before, 0x08000000u).empty(), "identical images: no runs");
    }
    {
        std::array<std::uint32_t, 32> before{}, after{};
        before[2] = 5u;
        after = before;
        after[2] = 7u;
        after[3] = 1u;
        const auto changed = gt::changed_registers(before, after);
        check(changed.size() == 2u && changed[0].first == 2u && changed[0].second == 7u && changed[1].first == 3u,
              "changed registers: index and new value, in order");
        std::array<std::uint32_t, 32> target{};
        target[4] = 42u;
        gt::apply_registers(target, changed);
        check(target[2] == 7u && target[3] == 1u && target[4] == 42u, "apply sets only the changed registers");
    }
    {
        ImportLog log;
        log.append(record(0x08C7AA18u, 0x03u, args(0x1000u, 0x20u, 0xDEADu)));
        log.append(record(0x08C7A9E8u, 0x00u, args(0u)));
        auto first = log.next(0x08C7AA18u, args(0x1000u, 0x20u, 0x1234u));
        check(first.record != nullptr && first.error.empty(), "same stub and same masked arguments match");
        auto second = log.next(0x08C7A9E8u, args(0x77u));
        check(second.record != nullptr, "an import without arguments ignores the argument registers");
        check(!log.leftover(), "all records consumed: no leftover");
        auto extra = log.next(0x08C7A9E8u, args(0u));
        check(extra.record == nullptr && !extra.error.empty(), "a call past the end is an error");
    }
    {
        ImportLog log;
        log.append(record(0x08C7AA18u, 0x01u, args(0x1000u)));
        auto wrong_stub = log.next(0x08C7A9E8u, args(0x1000u));
        check(wrong_stub.record == nullptr && !wrong_stub.error.empty(), "another import is an error");
        ImportLog log2;
        log2.append(record(0x08C7AA18u, 0x01u, args(0x1000u)));
        auto wrong_arg = log2.next(0x08C7AA18u, args(0x1004u));
        check(wrong_arg.record == nullptr && !wrong_arg.error.empty(), "a different argument is an error");
        ImportLog log3;
        log3.append(record(0x08C7AA18u, 0x01u, args(0x1000u)));
        check(log3.leftover().has_value(), "an unconsumed record is reported as leftover");
        log3.clear();
        check(!log3.leftover() && log3.size() == 0u, "clear empties the log");
    }
    {
        ImportLog log;  // sceIoLseek(fd, <padding>, offset lo, offset hi, whence): a1 is not compared
        log.append(record(0x08C7A880u, 0x1Du, {3u, 0xAAAAu, 0x100u, 0u, 0u, 0u, 0u, 0u}));
        check(log.next(0x08C7A880u, {3u, 0xBBBBu, 0x100u, 0u, 0u, 0u, 0u, 0u}).record != nullptr,
              "registers outside the mask are not compared");
        ImportLog log2;
        log2.append(record(0x08C7A880u, 0x1Du, {3u, 0u, 0x100u, 0u, 0u, 0u, 0u, 0u}));
        check(log2.next(0x08C7A880u, {3u, 0u, 0x100u, 0u, 1u, 0u, 0u, 0u}).record == nullptr,
              "a register inside the mask (t0) is compared");
    }
    {
        gt::KernelReplayState before, after, current;
        before.next_stack_top = 0x0A000000u;
        before.next_uid = 7;
        before.thread_priorities = {{1, 0x20u}};
        after = before;
        after.next_stack_top = 0x09FF0000u;               // the import changed these two fields
        after.thread_priorities = {{1, 0x20u}, {9, 0x30u}};
        current = before;
        current.next_uid = 8;                             // the decompiled run differs here: kept
        gt::KernelReplayState result = current;
        check(gt::apply_kernel_delta(result, before, after), "a delta without conflicts applies");
        check(result.next_stack_top == 0x09FF0000u && result.thread_priorities == after.thread_priorities,
              "fields and entries the import changed take its result");
        check(result.next_uid == 8, "fields it didn't change keep the current value");

        gt::KernelReplayState already = before;            // the host thread table kept the original's
        already.thread_priorities = {{1, 0x20u}, {9, 0x30u}};  // created thread: same value, no conflict
        check(gt::apply_kernel_delta(already, before, after) && already.thread_priorities == after.thread_priorities,
              "an added entry already present with the same value is no conflict");

        gt::KernelReplayState other = before;              // the decompiled run changed an entry the
        other.thread_priorities = {{1, 0x40u}};            // import didn't touch
        check(gt::apply_kernel_delta(other, before, after) && other.thread_priorities ==
                  std::vector<std::pair<std::int32_t, std::uint32_t>>({{1, 0x40u}, {9, 0x30u}}),
              "entries the import didn't touch keep the decompiled run's value (the final comparison sees it)");

        gt::KernelReplayState clash = before;
        clash.next_stack_top = 0x09000000u;                // neither the before nor the after value
        check(!gt::apply_kernel_delta(clash, before, after), "a field the import changed but that differs is a conflict");
        gt::KernelReplayState clash2 = before;
        clash2.thread_priorities = {{1, 0x20u}, {9, 0x31u}};  // the added entry with another value
        check(!gt::apply_kernel_delta(clash2, before, after), "an entry the import set but that differs is a conflict");
    }
    if (failures == 0) std::puts("import_replay: all tests passed");
    return failures == 0 ? 0 : 1;
}
