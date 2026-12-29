# Patches for OpenCode on AIX (unofficial)

Patches and build scripts that run [OpenCode](https://github.com/anomalyco/opencode) and its terminal UI library,
[OpenTUI](https://github.com/anomalyco/opentui), on AIX (ppc64).

This is part of a personal project to port modern software to AIX, using AI. The full list is at
[porting-to-aix-with-ai](https://github.com/okajimamas/porting-to-aix-with-ai).

Not built by the OpenCode team, and not affiliated with or endorsed by Anomaly, the makers of OpenCode and OpenTUI.
OpenCode is a trademark of Anomaly.

## Why this exists

I like AIX, and it made me sad that there is not a single supported web browser for it. So I decided to see modern
software running on AIX, using AI.

This is an experimental project, not a polished or production-ready port, and it has only been tested lightly, on AIX 7.3
on POWER10 and POWER11. No warranty. If you use AIX, I hope it saves you some time.

## Credits

The software itself is the work of these projects. Thank you to everyone who built them.

- [OpenCode](https://github.com/anomalyco/opencode), by Anomaly and its
  [contributors](https://github.com/anomalyco/opencode/graphs/contributors)
- [OpenTUI](https://github.com/anomalyco/opentui), by Anomaly and its
  [contributors](https://github.com/anomalyco/opentui/graphs/contributors)
- [Zig](https://ziglang.org/), by the Zig contributors

This repository only contains the changes for AIX. If you find a problem with these patches, please open an issue here,
not in the original projects.

## How this was made

[Claude Code](https://claude.com/product/claude-code), Anthropic's AI coding tool, wrote the code and documentation.
okajimamas directed the work.

## What works

`run`, `serve` and the terminal UI work. Sound, video, the built-in terminal, file watching and the Claude Agent SDK
provider do not.

## Contents

- `patches/opencode/`: adds an `aix-ppc64` Node.js bundle to OpenCode
  (development version `d31628b0d7cfbd9cb68dad2ad7cdec9c70736371`, three days after the 2.6.7 release), and replaces
  one symbol of the progress display (U+2B1D) that DejaVu Sans Mono does not have
- `patches/opentui/`: a small patch for OpenTUI 0.9.18
- `zig-std/`: adds AIX to a copy of the Zig 0.17.1 standard library
- `opentui/`: builds OpenTUI's native library for AIX
- `tools/`: measures AIX constants and structure sizes, and tests C++ exceptions
- `rpm/`: files and steps to build an rpm (optional)
- `docs/porting-notes.md`: how the port works

## 1. Build the OpenCode bundle (Linux or Windows)

You need git and the Bun version that OpenCode asks for in its `package.json` (1.4.4).

```sh
P=/path/to/this/repository
git clone https://github.com/anomalyco/opencode && cd opencode
git checkout d31628b0d7cfbd9cb68dad2ad7cdec9c70736371
git apply $P/patches/opencode/0001-aix-node-target.patch $P/patches/opencode/0002-spinner-symbol.patch
bun install --ignore-scripts
cd packages/cli
export OPENCODE_CHANNEL=aix OPENCODE_VERSION=2.6.7 OPENCODE_TARGET=aix-ppc64
bun run script/build-node.ts --bundle-only --skip-install --skip-web-ui
```

The channel name becomes part of the name of the history database, `opencode-aix.db`. Keep it the same between builds.

The result is in `dist-node`. Copy it to AIX. There you need [Node.js](https://nodejs.org/) 26.4.0 or later
(tested with 26.15.1), the IBM Open XL C++ Runtime filesets that Node.js uses (`libc++.rte`, `libc++abi.rte`,
`libunwind.rte`), and `ripgrep` from the AIX Toolbox.

Put Node.js and `/opt/freeware/bin` in your `PATH`. The AIX Toolbox installs `rg` there, and the default AIX `PATH` does
not include it. OpenCode runs commands with `$SHELL` and expects bash.

**Set these variables before you start OpenCode.** Without them, it can send your prompts to a hosted model that you did
not choose. See [Where your prompts go](#where-your-prompts-go).

```sh
export OPENCODE_DISABLE_FREE_MODELS=1 OPENCODE_DISABLE_MODELS_FETCH=1 OPENCODE_DISABLE_ENV_PROVIDERS=1
export OPENCODE_DISABLE_AUTOUPDATE=1
```

Then, in `dist-node`:

```sh
node --experimental-ffi --use-system-ca opencode.mjs --version
```

The ExperimentalWarning is expected. `run` and `serve` work now. The terminal UI also needs step 2.

## 2. Build the terminal UI library (libopentui.so)

On Linux, with Zig 0.17.1 and clang 18 or later. `/path/to/zig-0.17.1` is the directory that holds the `zig` program and
`lib`:

```sh
P=/path/to/this/repository
git clone --branch v0.9.18 https://github.com/anomalyco/opentui
git -C opentui apply $P/patches/opentui/0001-aix-clipboard-worker.patch
(cd opentui/packages/native && sh scripts/prepare-zig-deps.sh)
python3 $P/opentui/gen-c.py opentui /path/to/zig-0.17.1 $P/tools/aix-abi-7.3.txt out

mkdir -p native/zig-deps
cp -R opentui/packages/native/src opentui/packages/native/include native/
cp -R opentui/packages/native/zig-deps/yoga native/zig-deps/
cp -R $P/opentui native/aix
cp out/opentui.o native/
```

Copy `native` to AIX, next to `dist-node`. To build there you need clang (tested with 22.1.8), g++ 13 from the AIX Toolbox
(`gcc-c++`, tested with 13.3.0), and the filesets `bos.adt.base` and `bos.adt.include`. The script looks for clang at
`/opt/llvm-22/bin/clang`, which is only where our copy is, and for g++ at `/opt/freeware/bin/g++`. Set `CC` and `CXX` to
yours. The argument is the number of parallel jobs.

```sh
cd native
sh aix/build-aix.sh 2
node --experimental-ffi aix/smoke.mjs $PWD/libopentui.so
```

Put the library where OpenCode looks for it, and start the terminal UI. Set the variables from step 1 first.

```sh
cd ..
mkdir -p dist-node/assets/@opentui/core-aix-ppc64
cp native/libopentui.so dist-node/assets/@opentui/core-aix-ppc64/
cd dist-node
node --experimental-ffi --use-system-ca --disable-warning=ExperimentalWarning opencode.mjs --standalone
```

`--standalone` stops the server when you leave the UI. Without it, a server process stays in the background.

That is all you need to use OpenCode. If you want an rpm, see [rpm/](rpm/README.md).

## Where your prompts go

With no model configured, OpenCode can pick a free hosted model, so your prompts leave the machine. `rpm/opencode.sh`
turns this off by default. Without the rpm, set these variables yourself:

| Variable set to `1` | Effect |
|---|---|
| `OPENCODE_DISABLE_FREE_MODELS` | Do not use OpenCode's free hosted models |
| `OPENCODE_DISABLE_MODELS_FETCH` | Do not download the model list at startup |
| `OPENCODE_DISABLE_ENV_PROVIDERS` | Do not use a provider only because its credentials are in the environment (added by this port) |
| `OPENCODE_DISABLE_AUTOUPDATE` | Do not check for updates. The updater does not know about this port |

OpenCode also looks for model servers on 127.0.0.1 (ports 1234, 8000 and 11434), and downloads syntax highlighting files
from GitHub the first time it shows a language. `rpm/README.AIX` lists the other traffic that remains.

## License

MIT, see [LICENSE](LICENSE). Parts from OpenCode, OpenTUI and Zig keep their own notices, see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
