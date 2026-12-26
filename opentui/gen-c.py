#!/usr/bin/env python3
"""Turn OpenTUI's Zig code into an AIX object file. Runs on Linux.

usage: gen-c.py <opentui checkout> <zig dir> <probe output> <output dir>

Zig has no AIX target, so the code is emitted as C for `powerpc64-other` against a copy of Zig's
standard library in which `.other` means AIX (zig-std/gen-aix.py), and clang compiles that C for AIX.
Needs clang 18 or later. Apply patches/opentui first and run scripts/prepare-zig-deps.sh.
"""
import pathlib, re, shlex, shutil, subprocess, sys, tempfile

here = pathlib.Path(__file__).resolve().parent
native = pathlib.Path(sys.argv[1]).resolve() / "packages/native"
zig = pathlib.Path(sys.argv[2]).resolve()
probe = pathlib.Path(sys.argv[3]).resolve()
out = pathlib.Path(sys.argv[4]).resolve()
out.mkdir(parents=True, exist_ok=True)
work = pathlib.Path(tempfile.mkdtemp(prefix="aix-zig-", dir=out))

lib = work / "lib"
shutil.copytree(zig / "lib", lib)
subprocess.run([sys.executable, here.parent / "zig-std/gen-aix.py", lib, probe], check=True)

# OpenTUI's own build generates modules (tables, translated headers). Build it for big-endian Linux
# and reuse the arguments of its library step. The later static archive step fails on big-endian; ignore it.
log = subprocess.run(
    [zig / "zig", "build", "-Dlibrary-target=powerpc64-linux-musl", "-Doptimize=ReleaseSafe", "--verbose"],
    cwd=native, stderr=subprocess.PIPE, text=True,
).stderr
line = next((l for l in log.splitlines() if "zig build-lib" in l and " -dynamic" in l), None)
if line is None:
    sys.exit(log[-4000:] + "\nno build-lib command; remove packages/native/.zig-cache and retry")
args = shlex.split(line.split("info(verbose): ")[1])
args = args[args.index("-Osafe"):]

keep, i = [], 0
while i < len(args):
    if args[i] in ("--name", "--cache-dir", "--global-cache-dir", "--build-root", "--zig-lib-dir"):
        i += 2
        continue
    if args[i] not in ("-lc++", "-dynamic", "--build-id=sha1", "--listen=-"):
        keep.append("powerpc64-other" if args[i] == "powerpc64-linux-musl" else args[i])
    i += 1

source = work / "opentui.c"
subprocess.run(
    [zig / "zig", "build-lib", "-dynamic", "-ofmt=c", f"-femit-bin={source}", "-fno-strip", "-fPIC", *keep,
     "--name", "opentui", "--zig-lib-dir", lib, "--cache-dir", work / "cache"],
    cwd=native, check=True,
)

# AIX aligns double to 4 bytes inside structs ("power" alignment); Zig and the JavaScript side expect 8.
header = (zig / "lib/zig.h").read_text()
header, n = re.subn(r"(?m)^typedef double zig_f64;", "typedef double zig_f64 __attribute__((aligned(8)));", header)
assert n == 1
(work / "zig.h").write_text(header)
# long double is 8 bytes on AIX. The generated code only checks its size and never uses it.
text, n = re.subn(r"(?m)^zig_static_assert\(sizeof\(long double\).*\n", "", source.read_text())
assert n == 1
source.write_text(text)

subprocess.run(
    ["clang", "-target", "powerpc64-ibm-aix7.3.0.0", "-mcpu=pwr8", "-mcmodel=large", "-ffreestanding", "-w", "-O2",
     "-I", ".", "-include", here / "aix-rename.h", "-c", source.name, "-o", out / "opentui.o"],
    cwd=work, check=True,
)
print(out / "opentui.o")
