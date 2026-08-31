#!/bin/bash
set -e
cd /home/yusufbek/Documents/project/ShadowGram/
echo "Cloning official submodules..."
if [ ! -d "tdesktop_temp" ]; then
  git clone --recursive -b v7.1.3 https://github.com/telegramdesktop/tdesktop.git tdesktop_temp
fi
echo "Copying submodules to ShadowGram-Desktop..."
cp -a tdesktop_temp/cmake ShadowGram-Desktop/
cp -a tdesktop_temp/Telegram/lib_* ShadowGram-Desktop/Telegram/
cp -a tdesktop_temp/Telegram/ThirdParty ShadowGram-Desktop/Telegram/
echo "Submodules copied successfully!"
