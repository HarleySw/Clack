build local test

cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

build rpm
cmake -S . -B build-rpm -DCMAKE_INSTALL_PREFIX=/usr -DCMAKE_BUILD_TYPE=Release
cmake --build build-rpm
cpack --config build-rpm/CPackConfig.cmake -B build-rpm
