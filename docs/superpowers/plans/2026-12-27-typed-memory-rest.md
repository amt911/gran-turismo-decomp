# Typed memory, the rest of the game: plan

**Goal:** every function of the game reaches its objects by field, as the car's physics does since the pilot.

**Spec:** [typed memory](../specs/2026-12-27-typed-memory-design.md). The user said yes to the rest on 2026-12-27, after the pilot's results.

**Measured before writing this (2026-12-27):** the structs of the whole game cannot be computed as those of the pilot were. With all the functions at
once, one struct joined 717 method tables and held 37 % of the accesses: allocators, copies and list helpers take and give any object, and each one
joined what it touched. Joining only with evidence leaves no such struct (the biggest has 1.6 %), and no struct with objects of two classes among those the
running game showed.

## Constraints

- The structs are computed for the whole game once. The physics is computed and converted again with the rest: a class has one struct, whoever uses it.
- A struct that lies is worse than two that are pieces of one class. Without evidence, two pointers stay apart and the call says `pointer_cast`.
- Verification as in the spec: same instructions, or random inputs; then routes, scenes, both forms of the header, and a full verdict per PR.
- Nothing by hand unless the tools cannot do it, and each such line with its reason.

## Tasks

### 1. Structs with evidence (`tools/types.py`)
- [x] A class has one method table: two pointers with different tables are never joined.
- [x] What a call gives is an object of its own until something says what it is.
- [x] A parameter joins what it gets when it gets one object, when those agree on three fields, or when the function knows enough of it.
- [x] Two structs never share a name.
- [x] The whole game in under a minute, and in 3 GB.

### 2. Headers and rewriter for the whole game
- [x] The structs in pages, each source includes those it uses.
- [x] Every source converted compiles in both forms.

### 3. The pilot's two checks in the tools
- [x] `tools.types_header --places`: a source that asserts the size of every struct and the place of every field in the plain form; the unit tests build it.
- [x] `tools/both_forms.sh`: three routes with each form, and memory, frames, file reads and saves compared.

### 4. Conversion
- [x] Everything converted; `tools.same_code`; random inputs for what is not the same.
- [x] Routes and scenes against the original, both forms compared.
- [x] PRs with a full verdict each.

### 5. Results
- [x] The spec's results page, ROADMAP and README.
