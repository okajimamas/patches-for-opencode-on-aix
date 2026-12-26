# Build an rpm (optional)

You do not need this to use OpenCode. This repository offers no ready-made packages. The rpm carries the license texts of the code built into the library.
On Linux, in the directory that holds `opencode`, `opentui` and `native` from steps 1 and 2 of the [main README](../README.md):

```sh
P=/path/to/this/repository
N=opentui/packages/native
mkdir -p native/licenses SOURCES SPECS
cp $P/licenses/*.txt native/licenses/
cp opentui/packages/core/THIRD_PARTY_LICENSES/GHOSTTY native/licenses/opentui-core-ghostty.txt
cp $N/zig-deps/yoga/LICENSE native/licenses/yoga.txt
cp $N/zig-deps/uucode-opentui/LICENSE.md native/licenses/uucode.txt
cp $N/src/vendor/lcms2/LICENSE native/licenses/lcms2.txt
cp $N/src/vendor/stb/LICENSE native/licenses/stb.txt
cp $N/src/vendor/wuffs/LICENSE native/licenses/wuffs.txt
cp $N/src/vendor/libwebp/COPYING native/licenses/libwebp.txt
cp $N/src/vendor/libwebp/PATENTS native/licenses/libwebp-patents.txt
G=https://raw.githubusercontent.com/gcc-mirror/gcc/releases/gcc-13.3.0
curl -fsSL $G/COPYING3 -o native/licenses/gcc-gpl-3.0.txt
curl -fsSL $G/COPYING.RUNTIME -o native/licenses/gcc-runtime-exception.txt

tar --owner=root --group=root -czf SOURCES/opencode-2.6.7-aix-bundle.tar.gz -C opencode/packages/cli/dist-node .
tar --owner=root --group=root -czf SOURCES/opentui-0.9.18-aix-native.tar.gz -C native .
git -C $P archive --format=tar.gz HEAD > SOURCES/opencode-aix-port.tar.gz
cp $P/rpm/opencode.sh $P/rpm/README.AIX SOURCES/
cp $P/rpm/opencode-unofficial.spec SPECS/
curl -fsSL https://nodejs.org/dist/v26.15.1/node-v26.15.1-aix-ppc64.tar.gz -o SOURCES/node-v26.15.1-aix-ppc64.tar.gz
```

Copy `SOURCES` and `SPECS` to AIX. `rpmbuild` is part of the `rpm.rte` fileset (tested with 4.20.1.2002).

Then, on AIX, from the directory above `SPECS`:

```sh
rpmbuild --define "_topdir $PWD" -bb SPECS/opencode-unofficial.spec
rpmbuild --define "_topdir ." --define "_srcrpmdir <output directory>" -bs SPECS/opencode-unofficial.spec
```

The `--owner` and `--group` options and the relative `_topdir` keep your user name and build path out of the source package.
The package you built is in `RPMS/ppc/`.
