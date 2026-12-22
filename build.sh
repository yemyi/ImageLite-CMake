mkdir build
cd build
cmake ..
cmake --build .
cd ..
cmake -B build -S .
cmake -B build
cmake --build build
cmake -B build --fresh
cmake --build build --target run