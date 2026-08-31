#!/bin/bash
set -e
cd /tmp
export PATH=/tmp/gperf_install/bin:$PATH
git clone https://github.com/tdlib/td.git td
cd td
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/tmp/tde2e_install -DTD_E2E_ONLY=ON -Wno-dev
cmake --build . -j$(nproc)
cmake --install .
