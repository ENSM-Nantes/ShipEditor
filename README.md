# Ship Editor

## Main features
- View the ships available in the simulator
- Add or remove ships
- Edit ship characteristics

## Linux dependencies
```
sudo apt-get install libgtk-4-dev libgtkmm-4.0-dev libjsoncpp-dev
```

## Windows dependencies
- Install [MSYS2](https://www.msys2.org/)
- In the UCRT64 environment, install the dependencies with pacman:

```
pacman -Syu
pacman -S mingw-w64-ucrt-x86_64-gtk4
pacman -S mingw-w64-ucrt-x86_64-gtkmm-4.0
pacman -S mingw-w64-ucrt-x86_64-jsoncpp
pacman -S mingw-w64-ucrt-x86_64-cmake
pacman -S mingw-w64-ucrt-x86_64-toolchain

```

## Building on Linux
```
mkdir build
cd build
cmake ../src
make
```

## Building on Windows
```
cd src
windres resources.rc -o resources.o
cd ..
mkdir build
cd build
cmake ../src
cmake --build .
```

## Building the Win64 installer
- Run `install.nsi` from the `install/` folder

## Wiki

More information is available in the [wiki](https://github.com/ENSM-Nantes/bc/wiki/ShipEditor).

## Example
![alt text](https://github.com/ENSM-Nantes/ShipEditor/blob/main/res/Screenshot_ShipEditorv3.3.png)
