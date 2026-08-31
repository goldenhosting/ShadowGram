#!/bin/bash
set -e

echo "Building ShadowGram for Linux..."

# Navigate to ShadowGram directory
cd ShadowGram-Desktop
export PATH=/tmp/gir/usr/bin:$PATH
export PYTHONPATH=/tmp/gir/usr/lib/x86_64-linux-gnu/gobject-introspection:$PYTHONPATH
export PKG_CONFIG_PATH=/tmp/libudev/usr/lib/x86_64-linux-gnu/pkgconfig:$PKG_CONFIG_PATH
export PATH=/tmp/qsb/usr/bin:/tmp/qsb/usr/lib/qt6/bin:$PATH
export LD_LIBRARY_PATH=/tmp/qsb/usr/lib/x86_64-linux-gnu:$LD_LIBRARY_PATH
export CMAKE_PREFIX_PATH=/tmp/qsb/usr/lib/x86_64-linux-gnu/cmake:$CMAKE_PREFIX_PATH

# Configure with CMake
mkdir -p build
cd build
cmake -DCMAKE_BUILD_TYPE=Release -DDESKTOP_APP_DISABLE_CRASH_REPORTS=ON -Dtg_owt_DIR=/tmp/qsb/usr/lib/x86_64-linux-gnu/cmake/tg_owt -Dtde2e_DIR=/tmp/tde2e_install/lib/cmake/tde2e -Dtdutils_DIR=/tmp/tde2e_install/lib/cmake/tde2e -DTDESKTOP_API_ID=611335 -DTDESKTOP_API_HASH=d524b414d21f4d37f08684c1df41ac9c -DQt6ShaderTools_DIR=/tmp/qsb/usr/lib/x86_64-linux-gnu/cmake/Qt6ShaderTools ..

# Build
make -j$(nproc)

echo "Build complete."

# Minimal package script
echo "Packaging into .deb..."
mkdir -p ShadowGram-deb/usr/bin
cp Telegram ShadowGram-deb/usr/bin/ShadowGram

mkdir -p ShadowGram-deb/DEBIAN
cat <<EOF > ShadowGram-deb/DEBIAN/control
Package: shadowgram
Version: 7.1.3
Section: net
Priority: optional
Architecture: amd64
Maintainer: YOU <you@example.com>
Description: ShadowGram Desktop messenger
EOF

dpkg-deb --build ShadowGram-deb shadowgram_7.1.3_amd64.deb
echo "Packaging complete: shadowgram_7.1.3_amd64.deb"
