// Synthetic-case inputs (docs/superpowers/specs/2026-10-25-synthetic-cases-design.md): what a harness case of a function
// no route reaches starts from — the argument registers and an arena of guest memory — generated deterministically.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace gt {

struct SynthLayout {
    std::uint32_t arena_base{};
    std::uint32_t arena_bytes{};
    std::vector<std::uint32_t> leaf_functions;  // trivial real functions a virtual call may land on
    std::vector<std::uint32_t> live_objects;    // the game's objects (first word a vtable), for pointer inputs
    // function -> live objects of its class (a0 of that function is one of them; see class_instances).
    std::map<std::uint32_t, std::vector<std::uint32_t>> class_instances;
};

// Class-matched a0 (spec 2026-11-10-recorded-arguments-design.md, option B). A vtable run is >= 2 consecutive words in
// [begin, end) that are function addresses; an object belongs to the run when its first word (vptr) lies inside it.
struct VtableRun {
    std::uint32_t start{};
    std::vector<std::uint32_t> functions;
};
std::vector<VtableRun> find_vtable_runs(std::uint32_t begin, std::uint32_t end,
                                        const std::function<std::uint32_t(std::uint32_t)> &load32,
                                        const std::function<bool(std::uint32_t)> &is_function);
// {object, vptr} pairs -> for every function of a run, the objects whose vptr lies in that run (sorted, distinct).
std::map<std::uint32_t, std::vector<std::uint32_t>> class_instances(
    const std::vector<VtableRun> &runs, const std::vector<std::pair<std::uint32_t, std::uint32_t>> &objects);

// A guest word set before a case runs and put back after it: `value` at `address`.
struct ScenePoke {
    std::uint32_t address;
    std::uint32_t value;
};

struct SynthInputs {
    std::array<std::uint32_t, 8> gpr{};   // a0-a3, t0-t3
    std::array<std::uint32_t, 8> fpr{};   // f12-f19 (bits)
    std::vector<std::uint32_t> arena;     // arena_bytes / 4 words, written at arena_base
    std::map<std::uint32_t, std::uint32_t> replies;  // scripted-import replies by call number (recipe `reply:`)
    std::vector<ScenePoke> pokes;         // global holders a v2 shape sets (empty for v1 cases and shapes without globals)
};

// Global words a function's odd-numbered cases set before they run (even ones keep the scene as it is): the paths a flag in
// game data selects, which no route and no generated input ever sets (update_ground_height_and_tilt: the flag at 0x08CF2F08, FINDINGS).
std::vector<ScenePoke> scene_pokes(std::uint32_t function, unsigned index);

// Recipes (spec 2026-11-11-coverage-guided-synthetic-inputs-design.md): a generated case (index, seed) plus mutations, as one text line
// `ADDRESS INDEX SEED [reg:R=V] [word:OFFSET=V] [block:INDEX=SEED] [reply:K=imm:V]...` with V = imm:N | arena:OFFSET | live:K | class:K. Values are
// arena-relative or indices, never absolute addresses, so a recipe replays in any scene (the arena sits below the thread's stack).
// Global: `where` is a .data/.bss address, poked before both runs of the case.
// Reply: `reply:K=imm:V` (spec 2026-12-21-synth-blocking-imports-design.md): the K-th scripted import call of the case (counted from 0)
// answers V in v0, instead of its table's reply. Hand-written; the coverage search does not draw it.
enum class MutationKind { Reg, Word, Block, Reply, Global };
enum class ValueKind { Imm, Arena, Live, Class };
struct MutationValue {
    ValueKind kind{ValueKind::Imm};
    std::uint32_t number{};
    bool operator==(const MutationValue &) const = default;
};
struct Mutation {
    MutationKind kind{MutationKind::Reg};
    std::uint32_t where{};   // register 0-7 (a0-a3, t0-t3), byte offset in the arena, or 1 KiB block index
    MutationValue value;     // Block: kind Imm, number = the block's seed
    bool operator==(const Mutation &) const = default;
};
struct Recipe {
    unsigned index{};
    std::uint64_t seed{};
    std::vector<Mutation> mutations;
};
std::string format_recipe(std::uint32_t function, const Recipe &recipe);
// `global:0xADDR=V` (spec 2026-12-21-synth-small-gate-features-design.md B2) sets the word at ADDR (4-aligned, in [globals_begin, globals_end), once
// per recipe, at most 4) to V before both runs and puts it back after; with no range given a `global:` field is an error.
bool parse_recipe(const std::string &line, std::uint32_t &function, Recipe &recipe, std::uint32_t globals_begin = 0u,
                  std::uint32_t globals_end = 0u);
SynthInputs make_recipe_case(std::uint32_t function, const Recipe &recipe, const SynthLayout &layout);
struct MutationRandom {  // splitmix64, the generator's own
    std::uint64_t state;
    std::uint32_t next();
    std::uint32_t below(std::uint32_t n) { return next() % n; }
};
// `hot`: byte offsets of arena words the case's registers point at (see hot_offsets); most word mutations land there, because a
// random word of a 64 KiB arena is almost never one the function reads.
Recipe mutate_recipe(std::uint32_t function, const Recipe &parent, MutationRandom &random, const SynthLayout &layout,
                     const std::vector<std::uint32_t> &hot = {});
// Offsets of the arena words reachable from the argument registers: the first 0x100 bytes at each register that is an arena
// pointer, and the same range at every arena pointer found in those words (one more level).
std::vector<std::uint32_t> hot_offsets(const SynthInputs &inputs, const SynthLayout &layout);

SynthInputs make_synth_case(std::uint32_t function, unsigned index, std::uint64_t seed, const SynthLayout &layout);

// Generator v2 (spec 2026-11-19-synthetic-pointer-graphs-design.md): cases appended after the v1 ones, drawn from their own random stream
// so v1 inputs and corpus recipes replay unchanged. Every arena word is zero, a small int, a float, a table start (leaf functions) or a
// 16-byte-aligned pointer into the arena, so a chain of dereferences stays inside valid memory.
// `word:` (addendum 2026-11-20): a literal 32-bit word written as it is in every v2 case — the address of the game's real
// vtable in .rodata/.data, so a virtual call through the holder runs real code; a vtable pointer in the pointer-closed
// arena faults. VALUE must lie in the ELF image [0x08804000, 0x08DF74AC) or be 0.
enum class ShapeFieldKind { Pointer, Integer, Word, Bytes, SelfPointer, ObjectPointer };
struct ShapeField {
    std::uint32_t offset{};
    ShapeFieldKind kind{ShapeFieldKind::Pointer};  // Pointer: a pointer-closed arena slot; Integer: [low, high]; Word: value
    std::uint32_t low{}, high{};                   // Integer: the drawn range (span at most 65535)
    std::uint32_t value{};                         // Word: the literal written at `offset`; SelfPointer, ObjectPointer: the offset in the slot pointed at
    bool rest{false};                              // `rest=`: every word of the slot no other field covers (the parser expands it)
    std::string text;                              // Bytes: ASCII (1..64 characters, no spaces) written at `offset`, NUL-terminated;
                                                   // ObjectPointer: the object's name
};
// A global holder (addendum 2026-11-20): the 4-byte guest word at `address` (.data/.bss) points at an arena slot of `size`
// bytes, with `fields` laid out in it, so a function that first dereferences a null holder compares. Evidence next to the
// `global:` line, as for every shape.
struct GlobalShape {
    std::uint32_t address{};
    std::uint32_t size{};    // bytes of the arena slot the word points at
    std::vector<ShapeField> fields;
};
// One more slot with known contents that fields point at by name (spec 2026-12-23-two-level-shapes-design.md): an object one level down, a
// list node that points back at its head.
struct ObjectShape {
    std::string name;
    std::uint32_t size{};
    std::vector<ShapeField> fields;
};
struct RegisterShape {
    unsigned reg{};          // 0-7: a0-a3, t0-t3
    std::uint32_t size{};    // bytes of the arena slot the register points at
    std::vector<ShapeField> fields;
    std::string object;      // not empty: the register holds this object's address + offset instead of a slot of its own
    std::uint32_t offset{};
};
struct Shape {
    std::vector<RegisterShape> regs;   // at most 4, each register once; none: the line sets globals only
    std::vector<GlobalShape> globals;  // at most 4
    std::vector<ObjectShape> objects;  // at most 6, each named by at least one field
};
// `ADDRESS [reg:aX=struct:SIZE|obj:NAME[+OFF]]... [global:0xADDR=struct:SIZE]... [obj:NAME=struct:SIZE]... [field:+OFFSET=ptr|int:LOW..HIGH|word:VALUE|
// self:+OFF|obj:NAME[+OFF]|bytes:TEXT]... [rest=KIND]` per line, `#` comments: a `field:` belongs to the `reg:`/`global:`/`obj:` before it. A global address must lie in [globals_begin, globals_end)
// (the ELF's .data/.bss at run time); with no range given a `global:` word is an error. A `word:` VALUE must lie in the ELF
// image [0x08804000, 0x08DF74AC) or be 0. An error line is described in *error.
// A case count from the environment: decimal digits only (error otherwise), clamped to `maximum`.
bool parse_case_count(const char *text, unsigned maximum, unsigned &out);
std::map<std::uint32_t, Shape> parse_shapes(const std::string &text, std::string *error,
                                            std::uint32_t globals_begin = 0u, std::uint32_t globals_end = 0u);
SynthInputs make_synth_case_v2(std::uint32_t function, unsigned index, std::uint64_t seed, const SynthLayout &layout,
                               const std::map<std::uint32_t, Shape> *shapes);

} // namespace gt
