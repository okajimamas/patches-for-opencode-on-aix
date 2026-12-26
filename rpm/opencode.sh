#!/usr/bin/ksh
# OpenCode for AIX (unofficial). Starts the bundled Node.js with OpenCode.
prefix=$(cd "$(dirname "$0")/.." 2>/dev/null && pwd)
[ -f "$prefix/lib/opencode/opencode.mjs" ] || prefix=/opt/opencode

for lib in libc++.a libc++abi.a libunwind.a; do
    if [ ! -f "/usr/lib/$lib" ]; then
        print -u2 "opencode: /usr/lib/$lib is missing. Install the IBM Open XL C++ Runtime filesets"
        print -u2 "opencode: libc++.rte, libc++abi.rte and libunwind.rte. See $prefix/share/doc/README.AIX."
        exit 1
    fi
done

# ripgrep, git and bash from the AIX Toolbox.
PATH=${PATH:-/usr/bin:/etc:/usr/sbin}:/opt/freeware/bin
export PATH
# OpenCode runs commands with $SHELL and expects bash syntax.
case ${SHELL:-} in
*/bash) ;;
*)
    for shell in /usr/bin/bash /opt/freeware/bin/bash; do
        if [ -x "$shell" ]; then
            SHELL=$shell
            export SHELL
            break
        fi
    done
    ;;
esac
export OPENCODE_DISABLE_AUTOUPDATE=${OPENCODE_DISABLE_AUTOUPDATE:-1}
# Prompts must not reach an outside service that nobody configured. OpenCode would pick a free hosted
# model, or any provider with a key in the environment, and download the model list at startup.
# Set a variable to 0 to turn that behavior back on.
export OPENCODE_DISABLE_FREE_MODELS=${OPENCODE_DISABLE_FREE_MODELS:-1}
export OPENCODE_DISABLE_MODELS_FETCH=${OPENCODE_DISABLE_MODELS_FETCH:-1}
export OPENCODE_DISABLE_ENV_PROVIDERS=${OPENCODE_DISABLE_ENV_PROVIDERS:-1}

# Without arguments, keep the server in this session instead of leaving it in the background.
[ $# -eq 0 ] && set -- --standalone

exec "$prefix/lib/node" --experimental-ffi --use-system-ca --disable-warning=ExperimentalWarning \
    "$prefix/lib/opencode/opencode.mjs" "$@"
