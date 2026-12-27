# Third-party notices

The files in this repository are under the MIT license in [LICENSE](LICENSE), except for the parts below,
which stay under the license and copyright of their authors.

| Where | What it contains | Copyright | License text |
|---|---|---|---|
| `patches/opencode/` | Lines from OpenCode (commit `d31628b0`, after 2.6.7) | Copyright (c) 2025 opencode | [MIT](licenses/opencode.txt) |
| `patches/opencode/` | A few lines of JavaScript from OpenTUI 0.9.18, which the patch replaces during the build | Copyright (c) 2025 opentui | [MIT](licenses/opentui.txt) |
| `patches/opentui/` | Lines from OpenTUI 0.9.18 | Copyright (c) 2025 opentui | [MIT](licenses/opentui.txt) |
| `zig-std/gen-aix.py` | Declarations from the Zig 0.17.1 standard library | Copyright (c) Zig contributors | [MIT](licenses/zig.txt) |

This repository holds no binaries. The programs you build with it contain more third-party code,
such as Node.js, npm packages, Yoga, lcms2, libwebp and the GCC runtime. If you distribute a build, you must
include the license texts of those parts.
