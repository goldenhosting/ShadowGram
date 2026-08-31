@echo off
echo Building ShadowGram for Windows...

cd tdesktop-7.1.3
mkdir build
cd build

cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release

echo Build complete.
echo See tdesktop-7.1.3\Telegram\build\setup.iss for Inno Setup installer creation.
