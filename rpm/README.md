# Build an rpm (optional)

You do not need this to use OpenCode. This repository offers no ready-made packages.

`collect-licenses.sh` collects the license texts of the native library, of the JavaScript parts, and of npm packages that come
without one. The build of the bundle collects those of the other npm packages. Two npm packages publish no license text:
`@npmcli/agent` (ISC) and `spdx-license-ids` (CC0-1.0).

On Linux, in the directory that holds `opencode`, `opentui` and `native` from steps 1 and 2 of the [main README](../README.md):

```sh
P=/path/to/this/repository
mkdir -p SOURCES SPECS
sh $P/rpm/collect-licenses.sh opencode opentui native/licenses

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
