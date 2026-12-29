#!/usr/bin/env python3
"""Runs splat and writes build.ninja. Same interface and build layout as the SSX 3 decomp's configure.py
(SSX-Universe/SSX3Decomp), without that project's later machinery (compiled-unit linking, PAL ports, static
initialiser renames). Port those from SSX 3 when this project needs them.

    python3 configure.py -a && ninja    objdiff objects (obj/target, obj/current) and the full link, incremental
    python3 configure.py -o && ninja    objdiff objects only
    python3 configure.py -c && ninja    clean, then the full link only
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import sys
from pathlib import Path
from typing import Dict, List, Set, Union

import ninja_syntax
import splat
import splat.scripts.split as split
from splat.segtypes.linker_entry import LinkerEntry

from scripts import varargs_compiler

ROOT = Path(__file__).parent.resolve()
TOOLS_DIR = "tools"
OUTDIR = "out"

# Game versions. NTSC-U is the only target for now. Other versions get their own entry, splat config under
# config/<version>/ and build directory build/<version>/, the way SSX 3's PAL builds are set up.
VERSIONS = {
    "us": ("config/ssx_us.yaml", "SLUS_200.95"),
}
VERSION = "us"
for _i, _a in enumerate(sys.argv):
    if _a == "--version" and _i + 1 < len(sys.argv):
        VERSION = sys.argv[_i + 1]
    elif _a.startswith("--version="):
        VERSION = _a.split("=", 1)[1]
if VERSION not in VERSIONS:
    sys.exit(f"unknown version {VERSION!r}: use one of {', '.join(VERSIONS)}")
YAML_FILE = ROOT / VERSIONS[VERSION][0]
BASENAME = VERSIONS[VERSION][1]
BUILD_DIR = "" if VERSION == "us" else f"build/{VERSION}/"
if BUILD_DIR:
    OUTDIR = f"build/{VERSION}/out"
NINJA_FILE = "build.ninja" if VERSION == "us" else f"{BUILD_DIR}build.ninja"
LD_PATH = f"{BUILD_DIR}{BASENAME}.ld"
ELF_PATH = f"{OUTDIR}/{BASENAME}"
MAP_PATH = f"{OUTDIR}/{BASENAME}.map"
PRE_ELF_PATH = f"{OUTDIR}/{BASENAME}.elf"
VERSION_DEFINE = f"-DVERSION_{VERSION.upper()}"

COMMON_INCLUDES = "-Iinclude -Isrc"

# --- Compiler -------------------------------------------------------------------------------------------------
# Settled on 2026-12-24 by matching util/menu: ee-gcc 2.9-ee-991111 with -O2 -fno-edge-lcm and its own `as`.
# The evidence is in docs/notes/compiler_versions.md. EA's libraries: LIBRARY_GROUPS below.
CC_DIR = f"{TOOLS_DIR}/cc/ee-991111"
CC_EXE = f"{CC_DIR}/bin/ee-gcc"
CC_NEEDS_WINE = False
# The assembler of the decompiled code (obj/current): the compiler writes assembly and this `as` assembles it.
AS_DIR = os.environ.get("SSXOG_AS_DIR", f"{TOOLS_DIR}/cc/ee-991111")
EE_AS = f"{AS_DIR}/ee/bin/as -O2 -mabi=eabi"
DECOMPME_COMPILER = "ee-gcc2.9-991111"
# The compiler proper comes from a copy with two places changed, so that variadic functions save the float argument
# registers as retail's do and so that store motion works (EA's libraries): scripts/varargs_compiler.py makes it and says why.
DRIVER_PATH_FLAG = f"-B{TOOLS_DIR}/cc/ee-991111-patched/"
# Default -G (8): the executable has a large .lit4 and .sdata, so game code used small data.
COMMON_CFLAGS = f"-O2 -fno-edge-lcm {VERSION_DEFINE}"
# No type-info names were found in the executable, so RTTI is assumed off.
COMMON_CXXFLAGS = "-fno-exceptions -fno-rtti"
COMPILE_C_RULE = f"{CC_EXE} -c {COMMON_INCLUDES} {DRIVER_PATH_FLAG} {COMMON_CFLAGS} $in"
COMPILE_CXX_RULE = f"{CC_EXE} -xc++ -c {COMMON_INCLUDES} {DRIVER_PATH_FLAG} {COMMON_CFLAGS} {COMMON_CXXFLAGS} $in"

# EA's libraries (measured 2026-12-25, docs/notes/libraries.md): sound and REAL with the game's compiler and plain -O2
# (the later -fedge-lcm undoes the game's flag), speech with ee-gcc 2.9-ee-990721 and its own `as`. Only the decompiled
# code (obj/current) is affected.
LIBRARY_RANGE = (0x125638, 0x144A00)
SPEECH_PREFIX = "lib/spch/"
LIBRARY_CFLAGS = "-fedge-lcm"
# The sound library, up to REAL's first file, was assembled without small data: `li.s` becomes lui/ori, not a load from
# .lit4. Measured on 2026-12-25 on all library units: every changed function gains here and loses in REAL.
SOUND_RANGE = (0x125638, 0x135290)
SOUND_AS = f"{EE_AS} -G0"
SPEECH_DIR = f"{TOOLS_DIR}/cc/ee-990721"
SPEECH_AS = f"{SPEECH_DIR}/ee/bin/as -O2 -mabi=eabi"
SPEECH_RULE = (f"{SPEECH_DIR}/bin/ee-gcc -xc++ -c {COMMON_INCLUDES} -B{SPEECH_DIR}/lib/gcc-lib/ee/2.9-ee-990721/ -O2 "
               f"{VERSION_DEFINE} {COMMON_CXXFLAGS} $in")

WINE = "wine"
# One wine prefix per checkout (see SSX 3's configure.py): used only if ~/.wine-pool/<dir> exists.
_WINE_POOL = os.path.expanduser(os.path.join("~/.wine-pool", os.path.basename(os.path.abspath("."))))
if os.path.isdir(_WINE_POOL):
    WINE = f"WINEPREFIX={_WINE_POOL} wine"
if CC_NEEDS_WINE and sys.platform.startswith("linux"):
    COMPILE_C_RULE = f"{WINE} {COMPILE_C_RULE}"
    COMPILE_CXX_RULE = f"{WINE} {COMPILE_CXX_RULE}"

CATEGORY_MAP = {
    "sce": "Libs",
    "data": "Data",
}


def clean():
    if BUILD_DIR:
        shutil.rmtree(BUILD_DIR, ignore_errors=True)
        return
    for filename in [".splache", ".ninja_log", "build.ninja", "permuter_settings.toml", "objdiff.json", LD_PATH]:
        if os.path.exists(filename):
            os.remove(filename)
    for folder in ["asm", "assets", "obj", "out"]:
        shutil.rmtree(folder, ignore_errors=True)


def write_permuter_settings():
    with open("permuter_settings.toml", "w", encoding="utf-8") as f:
        f.write(f"""compiler_command = "{COMPILE_CXX_RULE} -D__GNUC__"
assembler_command = "mips-linux-gnu-as -march=r5900 -mabi=eabi -Iinclude"
compiler_type = "gcc"

[preserve_macros]

[decompme.compilers]
"{CC_EXE}" = "{DECOMPME_COMPILER}"
""")


_INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
_ASM_RE = re.compile(r'INCLUDE_(?:ASM_FILE|ASM|RODATA)\("([^"]+)",\s*([^,)\s]+)(?:,\s*[^)\s]+)?\s*\)')
_dep_cache: Dict[str, Set[str]] = {}


def source_deps(path: str) -> List[str]:
    """Everything a source file's objects depend on besides itself: the headers it includes (transitively) and
    the asm files its INCLUDE_ASM/INCLUDE_RODATA lines pull in. The compiler may run under wine, so ninja gets
    these from this scan instead of compiler depfiles."""
    search = ["src", "include"]
    asm_root = f"{BUILD_DIR}asm" if BUILD_DIR else "asm"

    def headers(f: str, seen: Set[str]):
        if f in _dep_cache:
            seen |= _dep_cache[f]
            return
        if f in visiting:   # headers that include each other (the ones copied from SSX Tricky do)
            return
        visiting.add(f)
        try:
            text = open(f, encoding="utf-8", errors="replace").read()
        except OSError:
            return
        mine: Set[str] = set()
        for inc in _INCLUDE_RE.findall(text):
            for base in [os.path.dirname(f)] + search:
                cand = os.path.normpath(os.path.join(base, inc))
                if os.path.isfile(cand):
                    if cand not in mine and cand not in seen:
                        mine.add(cand)
                        sub: Set[str] = set()
                        headers(cand, sub)
                        mine |= sub
                    break
        visiting.discard(f)
        if not visiting:    # a set computed inside a cycle can be short: only the outermost file's is kept
            _dep_cache[f] = mine
        seen |= mine

    deps: Set[str] = set()
    visiting: Set[str] = set()
    headers(path, deps)
    try:
        text = open(path, encoding="utf-8", errors="replace").read()
        for folder, name in _ASM_RE.findall(text):
            s = f"{asm_root}/nonmatchings/{folder}/{name}.s"
            if os.path.isfile(s):
                deps.add(s)
    except OSError:
        pass
    if os.path.isfile("include/macro.inc"):
        deps.add("include/macro.inc")
    # ninja reads $ as a variable: destructor and vtable names (_$_..., _vt$...) need $$
    return sorted(d.replace("$", "$$") for d in deps)


def unit_name(src: Path) -> str:
    """The objdiff unit name: the path under asm/ or src/ without its extension (ai/rider, sce/crt0)."""
    parts = src.parts
    if BUILD_DIR and len(parts) > 2 and parts[0] == "build":
        parts = parts[2:]
    if parts and parts[0] in ("asm", "src", "assets"):
        parts = parts[1:]
    return str(Path(*parts).with_suffix(""))


def build_stuff(linker_entries: List[LinkerEntry], objects_only=False, dual_objects=False, link_too=False):
    """Writes build.ninja. dual_objects builds every unit twice: obj/target (retail asm) and obj/current
    (the same source with -DSKIP_ASM, i.e. the decompiled C++), which is what objdiff compares."""
    built_objects: Set[Path] = set()
    link_objects: Set[Path] = set()
    objdiff_units = []

    ninja = ninja_syntax.Writer(open(str(ROOT / NINJA_FILE), "w", encoding="utf-8"), width=9999)
    cross = "mips-linux-gnu-"
    auto_dir = f"{BUILD_DIR}" if BUILD_DIR else "config/"
    ld_args = f"-EL -T {auto_dir}undefined_syms_auto.txt -T {auto_dir}undefined_funcs_auto.txt -Map $mapfile -T $in -o $out"
    gas = f"{cross}as -no-pad-sections -EL -march=5900 -mabi=eabi -Iinclude"
    strip = f"{cross}strip $out -N dummy-symbol-name"

    ninja.rule("as", description="as $in", command=f"cpp {COMMON_INCLUDES} $in -o - | {gas} -o $out")
    # INCLUDE_ASM code is assembled with binutils; compiled code (the -DSKIP_ASM objects) keeps the compiler's own
    # assembler, as in SSX 3 (EE GCC's assembler pads short loops and encodes `move` its own way).
    ninja.rule("cc", description="cc $in", command=f"{COMPILE_C_RULE} $cflags -S -o $out.s && {gas} $out.s -o $out && {strip}")
    ninja.rule("cc_ee_as", description="cc $in", command=f"{COMPILE_C_RULE} $cflags -S -o $out.s && {EE_AS} -o $out $out.s && {strip}")
    ninja.rule("cpp", description="cpp $in", command=f"{COMPILE_CXX_RULE} $cflags -S -o $out.s && {gas} $out.s -o $out && {strip}")
    ninja.rule("cpp_ee_as", description="cpp $in", command=f"{COMPILE_CXX_RULE} $cflags -S -o $out.s && {EE_AS} -o $out $out.s && {strip}")
    ninja.rule("cpp_sound", description="cpp $in", command=f"{COMPILE_CXX_RULE} $cflags -S -o $out.s && {SOUND_AS} -o $out $out.s && {strip}")
    ninja.rule("cc_sound", description="cc $in", command=f"{COMPILE_C_RULE} $cflags -S -o $out.s && {SOUND_AS} -o $out $out.s && {strip}")
    ninja.rule("cpp_speech", description="cpp $in", command=f"{SPEECH_RULE} $cflags -S -o $out.s && {SPEECH_AS} -o $out $out.s && {strip}")
    ninja.rule("vu", description="vu $in", command=f"{sys.executable} scripts/vuasm.py $in -o $out.s && {gas} $out.s -o $out")
    ninja.rule("ld", description="link $out", command=f"{cross}ld {ld_args}")
    ninja.rule("copy", description="copy $out", command="cp $in $out")
    ninja.rule("elf", description="elf $out", command=f"{cross}objcopy $in $out -O binary")

    def build(object_path: Path, src_paths: List[Path], rule: str, out_dir: str = None, cflags: str = "",
              collect: bool = False) -> Path:
        src = Path(src_paths[0])
        if out_dir:
            object_path = Path(out_dir) / (unit_name(src) + ".o")
        object_path = Path(object_path)
        implicit = []
        for s in src_paths:
            if str(s).endswith((".c", ".cpp")):
                implicit += source_deps(str(s))
            elif rule == "vu":
                implicit += ["scripts/vuasm.py"] + sorted(str(f) for f in Path(s).parent.glob("*.vu") if f != Path(s))
        ninja.build(outputs=[str(object_path)], rule=rule, inputs=[str(s) for s in src_paths], implicit=implicit,
                    variables={"cflags": cflags} if cflags else {})
        built_objects.add(object_path)
        if collect:
            name = unit_name(src)
            unit = {"name": name, "target_path": str(object_path),
                    "metadata": {"progress_categories": [name.split("/")[0]]}}
            if src.suffix in (".c", ".cpp"):
                unit["base_path"] = str(object_path).replace("obj/target", "obj/current", 1)
            objdiff_units.append(unit)
        return object_path

    def link_copy(entry, target_object: Path):
        obj = Path(entry.object_path)
        ninja.build(outputs=[str(obj)], rule="copy", inputs=[str(target_object)])
        link_objects.add(obj)
        built_objects.add(obj)

    common = splat.segtypes.common
    asm_like = (common.asm.CommonSegAsm, common.data.CommonSegData, common.databin.CommonSegDatabin,
                common.rodatabin.CommonSegRodatabin, common.textbin.CommonSegTextbin, common.bin.CommonSegBin)

    for entry in linker_entries:
        seg = entry.segment
        if seg.type[0] == "." or entry.object_path is None:
            continue
        # CommonSegCpp subclasses CommonSegC, so it is checked first
        if isinstance(seg, common.cpp.CommonSegCpp):
            target_rule, current_rule = "cpp", "cpp_ee_as"
        elif isinstance(seg, common.c.CommonSegC):
            target_rule, current_rule = "cc", "cc_ee_as"
        elif isinstance(seg, asm_like):
            target_rule, current_rule = "as", None
        elif seg.type == "vu":  # the vector units' programs (tools/splat_ext/vu.py)
            t = build(Path(f"{BUILD_DIR}obj/target/data/{seg.name}.o") if link_too else entry.object_path,
                      [seg.source_path()], "vu")
            if link_too:
                link_copy(entry, t)
            continue
        else:
            sys.exit(f"ERROR: Unsupported build segment type {seg.type}")

        if dual_objects:
            t = build(entry.object_path, entry.src_paths, target_rule, out_dir=f"{BUILD_DIR}obj/target", collect=True)
            if current_rule:
                cflags = "-DSKIP_ASM"
                if unit_name(Path(entry.src_paths[0])).startswith(SPEECH_PREFIX):
                    current_rule = "cpp_speech"
                elif LIBRARY_RANGE[0] <= (seg.rom_start or 0) < LIBRARY_RANGE[1]:
                    cflags += " " + LIBRARY_CFLAGS
                    if seg.rom_start < SOUND_RANGE[1]:
                        current_rule = "cc_sound" if current_rule == "cc_ee_as" else "cpp_sound"
                build(entry.object_path, entry.src_paths, current_rule, out_dir=f"{BUILD_DIR}obj/current",
                      cflags=cflags)
            if link_too:
                link_copy(entry, t)
        else:
            build(entry.object_path, entry.src_paths, target_rule)

    if dual_objects:
        objdiff = {
            "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
            "custom_make": "ninja",
            "custom_args": [],
            "build_target": False,
            "build_base": True,
            "watch_patterns": ["src/**/*.c", "src/**/*.cpp", "src/**/*.h", "src/**/*.s", "include/**/*.h"],
            "units": objdiff_units,
            "progress_categories": [{"id": id, "name": name} for id, name in CATEGORY_MAP.items()],
        }
        with open(f"{BUILD_DIR}objdiff.json" if BUILD_DIR else "objdiff.json", "w", encoding="utf-8") as f:
            json.dump(objdiff, f, indent=2)
    remove_stale_objects(built_objects)
    if objects_only:
        return

    ninja.build(PRE_ELF_PATH, "ld", LD_PATH,
                implicit=[str(obj) for obj in sorted(link_objects if link_too else built_objects)],
                variables={"mapfile": MAP_PATH})
    ninja.build(ELF_PATH, "elf", PRE_ELF_PATH)
    # No sha1 rule here, as in SSX 3: scripts/verify_build.sh compares out/ with disc/ byte for byte.


def fix_generated_include_paths():
    """When splat creates the source file of a new cpp/c segment, it writes the asm folder as an absolute path
    (INCLUDE_ASM("/home/.../asm/nonmatchings/ai/rider", ...)). The macro wants the unit path alone ("ai/rider")."""
    prefix = str(ROOT / BUILD_DIR / "asm" / "nonmatchings") + "/"
    for pattern in ("*.cpp", "*.c"):
        for path in (ROOT / "src").rglob(pattern):
            text = path.read_text(encoding="utf-8", errors="replace")
            if prefix in text:
                path.write_text(text.replace(prefix, ""), encoding="utf-8")
                print(f"{path.relative_to(ROOT)}: INCLUDE_ASM folders made relative")


def fix_vu_acc_registers():
    """splat writes the VU0 special registers (ACC, Q, I, R) without a '$' in C/C++ segments, for EE GCC's old
    assembler, but the cpp rule assembles with binutils, which needs the '$' (SSX 3's fix)."""
    vu_line = re.compile(r"^(\s*(?:/\*.*?\*/\s*)?v\w*(?:\.\w+)?\s)(.*)$")
    reg = re.compile(r"(?<![\w$])(ACC|Q|I|R)\b")
    for path in (ROOT / BUILD_DIR / "asm" / "nonmatchings").rglob("*.s"):
        lines = path.read_text(encoding="utf-8").split("\n")
        fixed = []
        for line in lines:
            m = vu_line.match(line)
            fixed.append(m.group(1) + reg.sub(r"$\1", m.group(2)) if m else line)
        if fixed != lines:
            path.write_text("\n".join(fixed), encoding="utf-8")


def drop_vu_symbols():
    """The labels of the vector units' programs are defined by their own source (src/render/vu), so the linker script
    must not give them a value as well: splat, which doesn't read that source, lists them as undefined."""
    path = ROOT / (BUILD_DIR or "config") / "undefined_syms_auto.txt"
    names = set()
    for source in (ROOT / "src" / "render" / "vu").glob("*.vu"):
        names.update(re.findall(r"^\s*\.global\s+(\w+)", source.read_text(encoding="utf-8"), re.M))
    lines = path.read_text(encoding="utf-8").splitlines(keepends=True)
    kept = [line for line in lines if line.split(" = ")[0] not in names]
    if kept != lines:
        path.write_text("".join(kept), encoding="utf-8")


def remove_generated(path: Path, root: Path):
    """Deletes one generated file and the folders it leaves empty. Only for files inside root, which is asm/ or obj/ of
    this checkout: anything else, or a path that leads out of them through a link, stops the script."""
    real, real_root = path.resolve(), root.resolve()
    allowed = [(ROOT / BUILD_DIR / name) for name in ("asm", "obj")]
    if root not in allowed or real_root != root or real_root not in real.parents or path.is_symlink():
        sys.exit(f"refusing to delete {path}: not a generated file of {root}")
    if path.suffix not in (".s", ".o"):
        sys.exit(f"refusing to delete {path}: neither assembly nor an object")
    path.unlink()
    folder = path.parent
    while folder != root and not any(folder.iterdir()):
        folder.rmdir()
        folder = folder.parent


def remove_stale_objects(outputs: Set[Path]):
    """Deletes the objects of units that are gone or have another name: check_data.py and the reports read whatever is
    in obj/. Only in the folders this build writes to, so -o leaves the objects of the full link alone."""
    obj_root = ROOT / BUILD_DIR / "obj"
    if not obj_root.is_dir():
        return
    keep = {ROOT / path for path in outputs}
    keep |= {path.with_name(path.name + ".s") for path in keep}  # the compiler's assembly, beside its object
    top = {path.relative_to(obj_root).parts[0] for path in keep if obj_root in path.parents}
    stale = [path for name in sorted(top) for path in (obj_root / name).rglob("*")
             if path.is_file() and path.suffix in (".o", ".s") and path not in keep]
    for path in stale:
        remove_generated(path, obj_root)
    if stale:
        print(f"obj: {len(stale)} files of units that are gone deleted")


def run_splat():
    """Run splat without its cache (cached segments keep old symbol names after a rename), then give every asm
    file whose content didn't change its old timestamp back, so ninja only rebuilds what really changed. splat writes
    every file again but never deletes one, so a file it didn't write is of a symbol or unit that is gone: deleted."""
    asm_root = ROOT / BUILD_DIR / "asm"
    before = {}
    if asm_root.exists():
        for path in asm_root.rglob("*.s"):
            st = path.stat()
            before[path] = (hashlib.sha1(path.read_bytes()).digest(), st.st_atime_ns, st.st_mtime_ns)
    cache = ROOT / (BUILD_DIR + ".splache" if BUILD_DIR else ".splache")
    if cache.exists():
        cache.unlink()
    split.main([YAML_FILE], modes="all", verbose=False)
    stale = [path for path, (_, _, mtime) in before.items() if path.exists() and path.stat().st_mtime_ns == mtime]
    if len(stale) > len(before) // 2:  # a rename or two leaves a few: this many means that splat didn't write
        print(f"asm: {len(stale)} of {len(before)} files not written by splat; none deleted, use configure.py -c")
    else:
        for path in stale:
            remove_generated(path, asm_root)
            del before[path]
        if stale:
            print(f"asm: {len(stale)} files of symbols or units that are gone deleted")
    fix_generated_include_paths()
    fix_vu_acc_registers()
    drop_vu_symbols()
    kept = 0
    for path, (digest, atime, mtime) in before.items():
        if path.exists() and hashlib.sha1(path.read_bytes()).digest() == digest:
            os.utime(path, ns=(atime, mtime))
            kept += 1
    if before:
        print(f"asm: {kept} of {len(before)} files unchanged")


def main():
    parser = argparse.ArgumentParser(description="Configure the project")
    parser.add_argument("-c", "--clean", help="Clean artifacts and build", action="store_true")
    parser.add_argument("-C", "--only-clean", help="Only clean artifacts", action="store_true")
    parser.add_argument("-o", "--objects", action="store_true",
                        help="Build objects to obj/target and obj/current (with -DSKIP_ASM), skip linking")
    parser.add_argument("-a", "--all", action="store_true",
                        help="One incremental build of everything: the objdiff objects and the full link")
    parser.add_argument("--version", help="Game version to configure (default: us)", default="us")
    args = parser.parse_args()

    if args.clean or args.only_clean:
        clean()
        if args.only_clean:
            return

    varargs_compiler.make()
    run_splat()
    linker_entries = split.linker_writer.entries

    if args.all:
        build_stuff(linker_entries, dual_objects=True, link_too=True)
    elif args.objects:
        build_stuff(linker_entries, objects_only=True, dual_objects=True)
    else:
        build_stuff(linker_entries)

    if not BUILD_DIR:
        write_permuter_settings()


if __name__ == "__main__":
    main()
