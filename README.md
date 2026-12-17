# SALD Breakout

A breakout game built using [SALD](https://github.com/mayuso/SALD).

![](otherResources/sald-breakout.gif)

## Usage

### Build from source

Ensure you have **CMake** and a **C++ compiler** installed.

**1. Clone the repository**

```bash
git clone https://github.com/mayuso/SALD-breakout.git --recursive
cd SALD-breakout
```

**2. Build and Run (Debug)**

For quick testing or development:

```bash
mkdir build
cd build
cmake ..
cmake --build . --parallel
./sald-breakout
```

The build copies `Textures/` and `Levels/` next to the executable (shaders are built into the SALD library), which loads them from its own folder, whatever the working directory. With a multi-config generator (Visual Studio) the executable is in `Debug/`. `--assets <dir>` loads them from another folder, e.g. `--assets ../src`.

### Release Build

To create a standalone `release` folder containing the optimized executable and all necessary assets (Textures, Levels):

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release --parallel
cmake --install . --config Release
```

This will generate a `release/` directory in the project root (pass `--prefix <dir>` to `cmake --install` to put it elsewhere). You can then run the game directly from there:

```bash
cd ../release
./sald-breakout
```

### Other useful commands (mainly for me)

```bash
# Update submodules
git submodule update --remote --recursive
```

## About

A classic Breakout clone created to demonstrate and test the capabilities of the **SALD** engine (OpenGL wrapper).

## Resources

*   [SALD Engine](https://github.com/mayuso/SALD)
