# Porting notes

Notes from porting OpenCode (commit `d31628b0`, after 2.6.7) and OpenTUI 0.9.18 to AIX 7.3 on ppc64, in December 2026.

## Approach

- OpenCode 2.x can be built as a Node.js bundle, so Bun does not have to run on AIX. The bundle is built on another
  system, and AIX only runs the JavaScript.
- `run` and `serve` work without OpenTUI. The terminal UI needs OpenTUI's native library, which is written in Zig.
- Zig 0.17.1 has no AIX target. The Zig code is emitted as C (`-ofmt=c -target powerpc64-other`) against a copy of the
  standard library in which the `other` OS means AIX. clang then compiles that C (about 40 MB) to an XCOFF object on
  Linux. The remaining C and C++ files are compiled and linked on AIX.
- The constants and structure sizes come from a program that was run on AIX (`tools/aix-abi-probe.c`).
- The finished library depends only on the system's `libc.a` and `libpthreads.a`.

## Byte order

- AIX is big-endian. OpenTUI's JavaScript writes native structures in little-endian order, so the first build showed an
  empty screen (`ot_scene_flush failed: InvalidArgument`). The build now rewrites those accesses to use the byte order of
  the host. Each rewrite checks how often it applies, so a new OpenTUI version fails the build and not the screen.
- Keep OpenTUI at the version that OpenCode pins. The structures shared by JavaScript and native code change between
  versions.
- Zig's C output can compare the unused bits of a `packed struct(u24)`. Two equal values may then compare as different.
  We found this only in a type that the tests use.

## Compiler and linker

- AIX aligns a `double` inside a structure to 4 bytes. Zig and the JavaScript side expect 8, so `zig.h` is changed to use
  `aligned(8)`.
- AIX headers map functions such as `fstat` and `recvmsg` to other symbols. The generated C calls small wrappers that are
  compiled with the real headers (`opentui/aix-shim.c`).
- Link the C++ code with `-static-libstdc++ -static-libgcc`. Node.js brings its own C++ runtime, and mixing in another one
  aborts the process.
- On powerpc64 Linux, LLVM's libunwind does not restore the condition registers CR2 to CR4 after a C++ exception. The
  same test (`tools/eh-probe.cpp`) passes on AIX with g++ 13.3.0.
- AIX `xargs` has neither `-0` nor `-P`.

## Node.js on AIX

- `node:ffi` works in the official AIX build of Node.js 26.15.1. Passing `libc.a(shr_64.o)` to `dlopen` fails; use
  `dlopen(null)` for libc functions.
- node-pty has no AIX support. OpenCode loaded it at startup, so the patch loads it on first use.

## Using it

- With a local model, the first request is slow because the instructions and tool descriptions take about 6,000 tokens.
  Later requests reuse the cache.
- With a 32K context, reading a large file in full can exceed the limit. After the automatic summary, the model may
  forget what it was asked to do. Asking it to search the file works better.
- No UTF-8 locale is needed on AIX. The terminal itself must use UTF-8.
- At startup alone, OpenCode needs about 1 GB of free memory.
