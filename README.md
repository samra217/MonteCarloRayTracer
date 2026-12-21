#  Monte Carlo Ray-Tracing

This is a system that renders images based on random walks paths take from the camera.

### How to build

You need CMake 3.29 or newer, a C++20 compiler with OpenMP support, and the libraries [GLM](https://github.com/g-truc/glm) and [stb](https://github.com/nothings/stb). The steps below install the libraries with [vcpkg](https://github.com/microsoft/vcpkg).

On macOS, the built-in Apple Clang does not support OpenMP out of the box, so use GCC from Homebrew:

```bash
brew install cmake gcc
```

Then get the code and the libraries:

```bash
# Clone the repo
git clone https://github.com/samra217/MonteCarloRayTracer.git
cd MonteCarloRayTracer

# Install the libraries with vcpkg
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh
~/vcpkg/vcpkg install glm stb
```

Configure the project on macOS. Change 16 if Homebrew installed another version of GCC:

```bash
cmake -B cmake-build-release -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=$HOME/vcpkg/scripts/buildsystems/vcpkg.cmake \
  -DCMAKE_C_COMPILER=gcc-16 -DCMAKE_CXX_COMPILER=g++-16 \
  -DCMAKE_OSX_SYSROOT=$(xcrun --show-sdk-path)
```

On Linux, GCC is usually the default, so leave out the last two lines:

```bash
cmake -B cmake-build-release -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=$HOME/vcpkg/scripts/buildsystems/vcpkg.cmake
```

Build and run:

```bash
cmake --build cmake-build-release
cd cmake-build-release
./BDPT
```

The image is saved as `out.png` in the folder you run the program from (cmake-build-release). 
To get less noise, raise `RAYS_PER_PIXEL` at the top of `main.cpp` and build again. The render time grows at the same rate.


## Team

- Samuel Swahn Rasch
- Adam Johansson
- Alexander Hasselström

## License

This project is developed as a part of the course TNCG15 at Linköping University.
