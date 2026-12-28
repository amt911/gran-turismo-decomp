"""Does a PR need the synthetic gate? (tools/verdict.sh; user decision 2026-11-10, docs/agents/pr-verification.md)

The synthetic gate compares decompiled functions with their recompiled originals on generated cases. A PR whose changed paths
cannot reach that comparison (docs, mods' checks, pad routes, the renderer and the mod host) skips it; everything else runs it.
The rule is an allowlist: a path that is not listed counts as needing the gate, so a new kind of file errs on the safe side.
A changed lcs-recomp patch skips only when every file it modifies is renderer/display/menu code (lcs/host/ge_*, display*, lcs_*).

  python -m tools.verdict_scope BASE HEAD   -> prints "synthetic" or "skip"
  python -m tools.verdict_scope BASE HEAD --only-file F
      -> "only N" (and the N addresses in F) when the PR changes nothing but decomp sources (src/game/**.cpp) and
         config/synth_shapes.txt (and config/synth_corpus/ADDR.txt): the synthetic gate then installs only the functions
         those files register (and the addresses whose shape lines or corpus recipes changed). A decomp source the PR deletes
         keeps this answer when changed sources register all its functions (they moved); one that only lost functions which moved
         adds none of those it keeps. A PR cannot change what another function compares except through shared
         code (headers, host, harness, build, patches), and any of those runs every function as before. User 2026-11-24
         ("y no se pueden acelerar mas las verificaciones"): each scene spent 650-950 s comparing all ~17.5k functions.
"""
import ast
import re
import subprocess
import sys
from fnmatch import fnmatch
from pathlib import Path

# config/proven.txt, config/fuzzed.txt and config/scripted.txt: the proof, fuzz and scripted-import lists, read only by
# tools/progress.py (proven batches ran every function, verdict 1438).
SKIP = ["docs/*", "*.md", "config/pad_routes/*", "config/proven.txt", "config/fuzzed.txt",
        "config/scripted.txt", "tools/mod_*",
        "tools/mods_together_*", "tools/tests/test_mod*",
        "tools/tests/test_verdict_scope.py", "tools/verdict_scope.py",
        "tools/disasm.py", "tools/call_audit.py",  # reading aids: neither the build nor the gate imports them (tested)
        # and so are the family cloner, the reader of a function's constants, and the prover (tested the same way)
        "tools/family_members.py", "tools/equiv/*",
        "tools/both_forms.sh",  # run by hand over two finished builds (tested)
        "tools/signatures.py", "config/signatures.tsv", "config/signatures_by_hand.tsv",  # the build reads the pages written from the table
        "tools/tests/test_disasm.py", "tools/tests/test_call_audit.py", "host/mod_*", "host/mini_json*", "host/pad_menu*",
        "host/play_backends.cpp", "host/ge_*", "host/frame_dump*", "host/dump_bucket*", "host/tests/*"]
PATCH_SKIP = ["lcs/host/ge_*", "lcs/host/vulkan/*", "lcs/host/display*", "lcs/host/lcs_*"]
PATCH = re.compile(r"^tools/patches/lcs-recomp/[^/]+\.patch$")
# The function list and the reports made from it, a tool that writes sources, and the tools' own tests, which the verdict's pytest runs and nothing imports.
SKIP += ["config/function_list.txt", "tools/function_list.py", "tools/progress_map.py", "tools/tests/*",
         "tools/family_clone.py"]
# tools/progress.py counts functions, but the recompiler and the gate read these names of it (the registrations under src/).
PROGRESS = "tools/progress.py"
PROGRESS_NAMES = ("LOAD_BASE", "decompiled_functions", "registered_addresses")


def _patch_skips(path, read):
    text = read(path)
    if not text:
        return False
    files = re.findall(r"^\+\+\+ b/(\S+)", text, re.M)
    return bool(files) and all(any(fnmatch(f, p) for p in PATCH_SKIP) for f in files)


def _definitions(source, names):
    """The source text of the top-level definitions of `names` and of everything in the module they use."""
    nodes = {}
    for node in ast.parse(source).body:
        targets = node.targets if isinstance(node, ast.Assign) else [node.target] if isinstance(node, ast.AnnAssign) else []
        for name in [t.id for t in targets if isinstance(t, ast.Name)] or [getattr(node, "name", None)]:
            if name:
                nodes[name] = node
    found, todo = {}, list(names)
    while todo:
        name = todo.pop()
        if name in nodes and name not in found:
            found[name] = ast.get_source_segment(source, nodes[name])
            todo.extend(n.id for n in ast.walk(nodes[name]) if isinstance(n, ast.Name))
    return found


def _progress_skips(read_head, read_base):
    """True when tools/progress.py changed only in what neither the recompiler nor the gate reads."""
    head, base = read_head(PROGRESS), read_base(PROGRESS)
    if not head or not base:
        return False
    try:
        new, old = _definitions(head, PROGRESS_NAMES), _definitions(base, PROGRESS_NAMES)
    except SyntaxError:
        return False
    return new == old and set(PROGRESS_NAMES) <= set(new)


def needs_synthetic(paths, read, read_base=lambda path: None):
    for path in paths:
        if path == PROGRESS and _progress_skips(read, read_base):
            continue
        if PATCH.match(path):
            if not _patch_skips(path, read):
                return True
        elif not any(fnmatch(path, p) for p in SKIP):
            return True
    return False


ONLY_SOURCES = re.compile(r"^src/game/.+\.cpp$")
ANY_SOURCE = re.compile(r"^src/.+\.cpp$")
SHAPES = "config/synth_shapes.txt"
REGISTRATION = re.compile(r"^[A-Z0-9_]+\(0x(0[89][0-9A-Fa-f]{6})", re.M)
SHAPE_LINE = re.compile(r"^0x(0[89][0-9A-Fa-f]{6})\b")
NEW_HEADER = re.compile(r"^(include|src)/.+\.(h|hpp)$")
CORPUS = re.compile(r"^config/synth_corpus/(0[89][0-9A-Fa-f]{6})\.txt$")


NEW_FUNCTION = re.compile(r"^void func_(0[89][0-9A-Fa-f]{6})\([^;]*\{")


def _without(source, new):
    """The lines of `source` that are code, without the functions `func_ADDRESS` and the registration rows of the addresses `new`;
    None when one of those stands where it could change the line before or after it."""
    out, lines, i = [], source.splitlines(), 0
    while i < len(lines):
        line = lines[i]
        i += 1
        if (not line.strip() or line.lstrip().startswith("//")) and not line.endswith("\\"):
            continue
        function, row = NEW_FUNCTION.match(line), REGISTRATION.match(line)
        address = int((function or row).group(1), 16) if function or row else None
        if address not in new:
            out.append(line)
            continue
        if out and not (out[-1].rstrip().endswith(("}", ";", "{")) or (out[-1].startswith("#") and not out[-1].endswith("\\"))):
            return None
        if line.count("{") != line.count("}"):  # the body, also of a GT_FUNCTION(0x..) {
            while i < len(lines) and lines[i] != "}":
                i += 1
            i += 1
    return out


def _gained(head, base):
    """The addresses `head` registers and `base` does not when nothing else changed between them, else None: a function that was there
    compares what it compared before. (6,799 rows added to 146 shared files listed 18,504 functions, more than one environment
    string holds.)"""
    new = {int(a, 16) for a in REGISTRATION.findall(head)} - {int(a, 16) for a in REGISTRATION.findall(base)}
    left = _without(head, new)
    return new if new and left is not None and left == _without(base, set()) else None


DECLARATIONS = re.compile(r"^include/gt/functions/[0-9A-F]{4}\.hpp$")
DECLARATION = re.compile(r"^GT_DECLARE(?:_GUEST|_VARIADIC)?\(0x([0-9A-F]{8})u, \w+, (\w+), \(([^()]*)\)")


def _declared(source):
    """What a page of declarations says: address -> (kind, parameter types), and its other lines."""
    said, rest = {}, []
    for line in source.splitlines():
        row = DECLARATION.match(line)
        if row:
            said[int(row[1], 16)] = (row[2], [one.split()[0] for one in row[3].split(", ")[1:]])
        else:
            rest.append(line)
    return said, rest


def _declarations_changed(head, base):
    """The addresses whose kind or parameter types differ between two versions of a page, None when anything else but a name or
    GT_DECLARE_GUEST -> GT_DECLARE does. Under the gate every call goes through the dispatcher, so whether a function has real
    parameters says nothing about its callers."""
    (new, rest), (old, before) = _declared(head), _declared(base)
    return {a for a in new.keys() | old.keys() if new.get(a) != old.get(a)} if rest == before else None


DEFINED = re.compile(r"([A-Za-z_]\w*)\s*[(={;\[]")
UNNAMED_USE = re.compile(r"\boperator\b|^using namespace\b|^(alignas|decltype|__attribute__)\b")


def _items(source):
    """The top-level items of a source without blank and comment lines: a definition with its body, a registration row, a directive, a
    namespace line. None when the braces do not come out even (a brace in a string)."""
    items, current, depth = [], [], 0
    for line in source.splitlines():
        if (not line.strip() or line.lstrip().startswith("//")) and not (current and current[-1].endswith("\\")):
            continue
        if not current and (line.startswith("}") or line.startswith("namespace")):
            items.append(line)
            continue
        current.append(line)
        if current[0].startswith("#"):
            if not line.endswith("\\"):
                items.append("\n".join(current))
                current = []
            continue
        code = re.sub(r"\s*//.*$", "", line)
        depth += code.count("{") - code.count("}")
        if depth < 0:
            return None
        if depth == 0 and (code.endswith((";", "}")) or REGISTRATION.match(current[0])):
            items.append("\n".join(current))
            current = []
    return None if current else items


def _lost(head, base):
    """The addresses `base` registers and `head` does not when `head` is `base` without some whole items, else None: a function that is
    still there is the same text and compares what it compared before. A lost item other than a registration row must leave no
    trace of its name, or what still uses the name now finds another one (an overload here, the same name in a header)."""
    old, new = _items(base), _items(head)
    if old is None or new is None:
        return None
    gone, k = [], 0
    for item in old:
        if k < len(new) and new[k] == item:
            k += 1
        else:
            gone.append(item)
    if k < len(new) or not gone:
        return None
    rows, code = set(), "\n".join(new)
    for item in gone:
        row = REGISTRATION.match(item)
        if row:
            rows.add(int(row.group(1), 16))
            continue
        text = re.sub(r"^template\s*<[^{}()]*>\s*|^\[\[[^\]]*\]\]\s*", "", item)
        name = re.match(r"#define\s+(\w+)", text) if text.startswith("#") else None if UNNAMED_USE.search(text.split("{")[0]) else DEFINED.search(text)
        if name is None or re.search(rf"\b{name.group(1)}\b", code):
            return None
    return rows


# The gate hands the list to the harness in one environment string (GT_DECOMP_ONLY, 11 bytes an address); Linux takes 128 KiB for
# one. A longer list starts no route at all (verdict 1617, 16,004 functions): every function is installed instead, without a list.
MOST_FUNCTIONS = (128 * 1024 - len("GT_DECOMP_ONLY=") - 1) // 11


def only_functions(paths, read_head, read_base, users=lambda names: None):
    """The functions the synthetic gate must install for these changed paths, or None for every registered one.

    Only when every path the gate can see is a decomp source (src/game/**.cpp) or config/synth_shapes.txt: the
    registrations of those sources at HEAD (only the new ones of a source that gained functions and changed nothing else) plus
    the addresses of shape lines HEAD has and BASE has not. A deleted decomp source is fine when every function it registered
    is registered by a changed source (the functions moved, so they are in the list); one that takes a function with it, one
    that registered none, or an empty result gives None (the safe side). A source that only lost functions and helpers adds none
    of its others, and the same rule holds for what it lost. A list longer than MOST_FUNCTIONS gives None too.
    A function declared with another kind or other parameter types (include/gt/functions) adds every function of the sources that
    name it: `users` gives those sources for a set of names, None when it cannot tell."""
    found, moved = set(), set()
    for path in paths:
        if any(fnmatch(path, p) for p in SKIP) or (path == PROGRESS and _progress_skips(read_head, read_base)):
            continue
        if path == SHAPES:
            head, base = read_head(path) or "", read_base(path) or ""
            old = set(base.splitlines())
            for line in head.splitlines():
                m = SHAPE_LINE.match(line)
                if m and line not in old:
                    found.add(int(m.group(1), 16))
            continue
        corpus = CORPUS.match(path)
        if corpus:  # one function's synthetic input recipes (PR 817)
            found.add(int(corpus.group(1), 16))
            continue
        if NEW_HEADER.match(path) and read_base(path) is None and read_head(path) is not None:
            continue  # a header BASE does not have: only the PR's changed sources can include it (PR 721)
        text, base = read_head(path), read_base(path)
        if DECLARATIONS.match(path) and text and base:
            changed = _declarations_changed(text, base)
            sources = None if changed is None else users({f"func_{a:08X}" for a in changed}) if changed else []
            if sources is None:
                return None
            for source in sources:
                found.update(int(a, 16) for a in REGISTRATION.findall(read_head(source) or ""))
            continue
        if text is None and base and ONLY_SOURCES.match(path) and REGISTRATION.search(base):
            moved.update(int(a, 16) for a in REGISTRATION.findall(base))
            continue
        lost = _lost(text, base) if text and base and ONLY_SOURCES.match(path) else None
        if lost is not None:
            moved.update(lost)
            continue
        gained = _gained(text, base) if text and base and ANY_SOURCE.match(path) else None
        if text is None or (gained is None and not ONLY_SOURCES.match(path)):
            return None
        found.update(gained if gained is not None else (int(a, 16) for a in REGISTRATION.findall(text)))
    return sorted(found) if found and moved <= found and len(found) <= MOST_FUNCTIONS else None


def _changed(base, head):
    return subprocess.run(["git", "diff", "--name-only", f"{base}...{head}"], capture_output=True, text=True,
                          check=True).stdout.split()


def _reader(ref):
    def read(path):
        result = subprocess.run(["git", "show", f"{ref}:{path}"], capture_output=True, text=True)
        return result.stdout if result.returncode == 0 else None
    return read


def _users(ref):  # pragma: no cover - git
    def users(names):
        result = subprocess.run(["git", "grep", "-l", "-w", "-F", *(part for name in sorted(names) for part in ("-e", name)), ref, "--", "src"],
                                capture_output=True, text=True)
        return [line.split(":", 1)[1] for line in result.stdout.splitlines()] if result.returncode in (0, 1) else None
    return users


def main(argv):
    base, head = argv[1], argv[2]
    only_file = argv[argv.index("--only-file") + 1] if "--only-file" in argv else None
    paths = _changed(base, head)
    read = _reader(head)
    if not needs_synthetic(paths, read, _reader(base)):
        print("skip")
        return 0
    only = only_functions(paths, read, _reader(base), _users(head)) if only_file else None
    if only is None:
        print("synthetic")
        return 0
    Path(only_file).write_text("".join(f"0x{a:08X}\n" for a in only))
    print(f"only {len(only)}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
