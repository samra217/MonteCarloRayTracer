#  Monte Carlo Ray-Tracing

This is a system that renders images based on random walks paths take from the camera.

### How to build

You need CMake 3.29 or newer, a C++20 compiler with OpenMP support, and the libraries [GLM](https://github.com/g-truc/glm) and [stb](https://github.com/nothings/stb). The steps below install the libraries with [vcpkg](https://github.com/microsoft/vcpkg).

On macOS, install CMake and the OpenMP library with Homebrew. Apple Clang does not include it:

```bash
brew install cmake libomp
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

Configure, build and run:

```bash
cmake -B cmake-build-release -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE=$HOME/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build cmake-build-release
cd cmake-build-release
./BDPT
```

On a Mac with an Intel processor, add `-DOpenMP_ROOT=/usr/local/opt/libomp` to the first command.

The image is saved as `out.png` in the folder you run the program from (cmake-build-release). 
To get less noise, raise `RAYS_PER_PIXEL` at the top of `main.cpp` and build again. The render time grows at the same rate.


## Team

- Samuel Swahn Rasch
- Adam Johansson
- Alexander Hasselström

## License

This project is developed as a part of the course TNCG15 at Linköping University.
