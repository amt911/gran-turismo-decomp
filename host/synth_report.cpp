#include "synth_report.hpp"

#include <sstream>

namespace gt {

std::string strip_progress(const std::string &output, Progress &progress) {
    std::string rest;
    std::size_t at = 0;
    while (at < output.size()) {
        const std::size_t end = output.find('\n', at);
        const bool complete = end != std::string::npos;
        const std::string line = output.substr(at, complete ? end - at : std::string::npos);
        at = complete ? end + 1u : output.size();
        if (line.rfind("[p]", 0) == 0 || (!complete && std::string("[p] ").rfind(line, 0) == 0 && !line.empty())) {
            if (!complete) break;  // cut by the kill
            progress.seen = true;
            std::istringstream in(line.substr(line.size() > 4u ? 4u : line.size()));
            std::string word;
            in >> word;
            unsigned ordinal = 0u;
            if (word == "start" && (in >> ordinal)) {
                progress.in_flight = true;
                progress.in_decompiled = false;
                progress.ordinal = ordinal;
            } else if (word == "dec" && (in >> ordinal)) {
                progress.in_decompiled = true;
            } else if (word == "done") {
                unsigned c, e, m, s, i, vc, ve;
                if (in >> ordinal >> c >> e >> m >> s >> i >> vc >> ve) {
                    progress.in_flight = false;
                    progress.in_decompiled = false;
                    progress.any_done = true;
                    progress.last_done = ordinal;
                    progress.compared = c;
                    progress.equal = e;
                    progress.mismatched = m;
                    progress.skipped = s;
                    progress.informative = i;
                    progress.v2_compared = vc;
                    progress.v2_equal = ve;
                    unsigned uc = 0u, ue = 0u;
                    if (in >> uc >> ue) {
                        progress.unwound_cases = uc;
                        progress.unwound_equal = ue;
                    }
                    unsigned tc = 0u, te = 0u;
                    if (in >> tc >> te) {
                        progress.terminal_cases = tc;
                        progress.terminal_equal = te;
                    }
                }
            } else if (word == "mm") {
                progress.first_mismatch = line.size() > 7u ? line.substr(7) : "";
            } else if (word == "sk") {
                progress.first_skip = line.size() > 7u ? line.substr(7) : "";
            } else if (word == "case") {
                progress.case_lines.push_back(line.size() > 9u ? line.substr(9) : "");
            }
            continue;
        }
        rest += line;
        if (complete) rest += '\n';
    }
    return rest;
}
namespace {
// `[scripted] CALLS CASES EQUAL`: true when `line` was one (and its numbers are stored).
bool take_scripted(const std::string &line, ChildReport &report) {
    if (line.rfind("[scripted] ", 0) != 0) return false;
    std::istringstream numbers(line.substr(11));
    unsigned calls = 0, cases = 0, equal = 0;
    if (numbers >> calls >> cases >> equal) {
        report.scripted_calls = calls;
        report.scripted_cases = cases;
        report.scripted_equal = equal;
    }
    return true;
}
// `[unwound] CASES EQUAL`: true when `line` was one.
bool take_unwound(const std::string &line, ChildReport &report) {
    if (line.rfind("[unwound] ", 0) != 0) return false;
    std::istringstream numbers(line.substr(10));
    unsigned cases = 0, equal = 0;
    if (numbers >> cases >> equal) {
        report.unwound_cases = cases;
        report.unwound_equal = equal;
    }
    return true;
}
// `[terminal] CASES EQUAL`: true when `line` was one.
bool take_terminal(const std::string &line, ChildReport &report) {
    if (line.rfind("[terminal] ", 0) != 0) return false;
    std::istringstream numbers(line.substr(11));
    unsigned cases = 0, equal = 0;
    if (numbers >> cases >> equal) {
        report.terminal_cases = cases;
        report.terminal_equal = equal;
    }
    return true;
}
bool take_counts(const std::string &line, ChildReport &report) {
    if (line.rfind("[excused] ", 0) == 0) {
        std::istringstream text(line.substr(10));
        text >> report.excused_cases;
        return true;
    }
    return take_scripted(line, report) || take_unwound(line, report) || take_terminal(line, report);
}
}  // namespace

ChildReport parse_child_report(const std::string &output, bool killed, bool with_v2) {
    ChildReport report;
    const std::string marker = "\n[v1-end]\n";
    const std::size_t at = output.find(marker);
    const bool v1_complete = with_v2 && at != std::string::npos;
    if (killed && !v1_complete) return report;  // killed during the v1 cases: nothing usable, as it always was
    std::istringstream in(v1_complete ? output.substr(0, at + 1u) : output);
    if (!(in >> report.compared >> report.equal >> report.mismatched >> report.skipped >> report.informative)) return report;
    report.ok = true;
    std::string line;
    std::getline(in, line);
    std::getline(in, report.first_mismatch);
    std::getline(in, report.first_skip);
    while (std::getline(in, line))
        if (!line.empty() && !take_counts(line, report)) report.other_lines.push_back(line);
    if (!v1_complete) return report;
    std::istringstream tail(output.substr(at + marker.size()));
    bool saw_v2 = false;
    while (std::getline(tail, line)) {
        if (line.rfind("[v2] ", 0) == 0) {
            std::istringstream numbers(line.substr(5));
            unsigned c = 0, e = 0, m = 0, s = 0, i = 0;
            if (!(numbers >> c >> e >> m >> s >> i)) continue;
            saw_v2 = true;
            report.v2_compared = c;
            report.v2_equal = e;
            report.compared += c;
            report.equal += e;
            report.mismatched += m;
            report.skipped += s;
            report.informative += i;
        } else if (line.rfind("[v2-mismatch] ", 0) == 0) {
            if (report.first_mismatch.empty()) report.first_mismatch = line.substr(14);
        } else if (line.rfind("[v2-skip] ", 0) == 0) {
            report.first_skip = line.substr(10);  // the child sends it when the v1 cases gave none, or for the function's own shape
        } else if (!line.empty() && !take_counts(line, report)) {
            report.other_lines.push_back(line);
        }
    }
    report.v2_lost = !saw_v2;
    return report;
}

} // namespace gt
