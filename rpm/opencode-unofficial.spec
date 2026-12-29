%global prefix_dir /opt/opencode
%global node_version 26.15.1
%global opentui_version 0.9.18
# Keep the name of the build machine out of the package.
%global _buildhost aix-build.invalid

# Prebuilt parts: leave Node.js as published, and make no debug package.
%global debug_package %{nil}
%global __os_install_post %{nil}
%{!?jobs: %global jobs 2}

Name:           opencode-unofficial
Version:        2.6.7
Release:        6%{?dist}
Summary:        OpenCode, an AI coding agent for the terminal (unofficial AIX port)
License:        MIT AND Apache-2.0 AND ISC AND BSD-3-Clause AND BSD-2-Clause AND BlueOak-1.0.0 AND 0BSD AND CC0-1.0 AND CC-BY-3.0 AND Unicode-3.0 AND ICU AND NAIST-2003 AND Zlib AND GPL-3.0-or-later WITH GCC-exception-3.1
URL:            https://github.com/anomalyco/opencode
Group:          Applications/Engineering
Vendor:         Unofficial AIX port
Packager:       Unofficial AIX port

Source0:        opencode-%{version}-aix-bundle.tar.gz
Source1:        opentui-%{opentui_version}-aix-native.tar.gz
Source2:        https://nodejs.org/dist/v%{node_version}/node-v%{node_version}-aix-ppc64.tar.gz
Source3:        opencode-aix-port.tar.gz
Source4:        opencode.sh
Source5:        README.AIX

# File search. The IBM Open XL C++ Runtime that Node.js needs is a set of installp filesets,
# which show up here through the generated library requirements.
Requires:       ripgrep

# libopentui.so is private.
AutoProv:       no

%description
OpenCode is an AI coding agent that runs in the terminal. This is an unofficial port to AIX with
its own copy of Node.js. It is not affiliated with, endorsed by or supported by Anomaly, the makers
of OpenCode and OpenTUI. See %{prefix_dir}/share/doc/README.AIX.

%prep
%setup -q -c -T
mkdir bundle native
gzip -dc %{SOURCE0} | (cd bundle && tar xf -)
gzip -dc %{SOURCE1} | (cd native && tar xf -)
gzip -dc %{SOURCE2} | tar xf - node-v%{node_version}-aix-ppc64/bin/node node-v%{node_version}-aix-ppc64/LICENSE

%build
cd native
sh aix/build-aix.sh %{jobs}
$OLDPWD/node-v%{node_version}-aix-ppc64/bin/node --experimental-ffi aix/smoke.mjs $PWD/libopentui.so

%install
rm -rf %{buildroot}
root=%{buildroot}%{prefix_dir}
mkdir -p $root/bin $root/lib $root/share/doc/licenses
cp node-v%{node_version}-aix-ppc64/bin/node $root/lib/node
cp -R bundle $root/lib/opencode
mv $root/lib/opencode/THIRD_PARTY_LICENSES.txt $root/share/doc/licenses/npm-packages.txt
mkdir -p "$root/lib/opencode/assets/@opentui/core-aix-ppc64"
cp native/libopentui.so "$root/lib/opencode/assets/@opentui/core-aix-ppc64/"
cp %{SOURCE4} $root/bin/opencode
cp %{SOURCE5} $root/share/doc/README.AIX
cp node-v%{node_version}-aix-ppc64/LICENSE $root/share/doc/licenses/nodejs.txt
cp native/licenses/* $root/share/doc/licenses/
find $root -type d -exec chmod 755 {} \;
find $root -type f -exec chmod 644 {} \;
chmod 755 $root/bin/opencode $root/lib/node "$root/lib/opencode/assets/@opentui/core-aix-ppc64/libopentui.so"

%files
%defattr(-,root,system,-)
%{prefix_dir}

%changelog
* Tue Dec 29 2026 Unofficial AIX port - 2.6.7-6
- Replace a symbol of the progress display that DejaVu Sans Mono does not have.

* Sun Dec 27 2026 Unofficial AIX port - 2.6.7-5
- Add missing license texts and complete the License tag.

* Sun Dec 27 2026 Unofficial AIX port - 2.6.7-4
- Update README.AIX and take the license texts from their upstream sources.

* Sat Dec 26 2026 Unofficial AIX port - 2.6.7-3
- Do not use free hosted models, providers known only from the environment, or the online model list
  unless asked to.

* Sat Dec 26 2026 Unofficial AIX port - 2.6.7-2
- Keep the name of the build machine out of the package. Correct the disk space in README.AIX.

* Sat Dec 26 2026 Unofficial AIX port - 2.6.7-1
- First package.
