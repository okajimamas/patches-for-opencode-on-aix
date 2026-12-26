#!/bin/sh
# Run on AIX in the unpacked source directory (see README.md). Usage: build-aix.sh [jobs]
# Compiles the C and C++ parts and links them with the cross-compiled opentui.o.
set -u
CC=${CC:-/opt/llvm-22/bin/clang}
CXX=${CXX:-/opt/freeware/bin/g++}
JOBS=${1:-2}
OUT=obj
mkdir -p $OUT
INC="-Isrc -Isrc/vendor/lcms2/include -Isrc/vendor/lcms2/src -Isrc/vendor/libwebp -Izig-deps/yoga"
rm -f $OUT/failed $OUT/list

add() { # flags, files...
    flags=$1; shift
    for f in "$@"; do
        o=$OUT/$(echo "$f" | tr '/' '_').o
        case $f in
            *.cpp) echo "$CXX -maix64 -pthread -mcpu=power8 -O2 -fPIC -w $flags $INC -c $f -o $o" ;;
            *) echo "$CC -m64 -mcpu=pwr8 -O2 -w $flags $INC -c $f -o $o" ;;
        esac >> $OUT/list
    done
}

add "-std=gnu11 -D_ALL_SOURCE -D_LARGE_FILES" aix/aix-shim.c aix/aix-audio-stub.c
add "-std=c99 -ffp-contract=off -D_ALL_SOURCE" src/image-shim.c $(grep /lcms2/ aix/sources.txt) src/image-resize-shim.c
add "-std=c99 -DWEBP_EXTERN=extern -D_ALL_SOURCE" src/image-webp-config.c $(grep /libwebp/ aix/sources.txt)
add "-std=gnu11 -DOTV_NO_FFMPEG -D_ALL_SOURCE" src/video-shim.c
add "-std=c++20 -fexceptions -frtti -fno-semantic-interposition" $(grep /yoga/yoga/ aix/sources.txt) src/yoga-bridge.cpp

# AIX xargs has neither -0 nor -P: run $JOBS workers, each taking every $JOBS-th line.
w=0
while [ $w -lt "$JOBS" ]; do
    awk -v j="$JOBS" -v w=$w 'NR % j == w' $OUT/list | while IFS= read -r c; do
        eval "$c" </dev/null || echo "$c" >>$OUT/failed
    done &
    w=$((w + 1))
done
wait
if [ -s $OUT/failed ]; then echo "failed:"; cat $OUT/failed; exit 1; fi

# g++ must bring its own runtime: mixing in another libstdc++ aborts Node.
$CXX -maix64 -pthread -shared -static-libstdc++ -static-libgcc -Wl,-bbigtoc -Wl,-bnoipath \
    -o libopentui.so opentui.o $OUT/*.o -lpthreads -lm || exit 1
strip -X64 libopentui.so
ls -l libopentui.so
