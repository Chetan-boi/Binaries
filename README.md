# Binaries
Small CLI utilities I made to help with my CMake/C++ workflow. Inspired by Rust's Cargo.

## cnew
Lets you initialise a new CMake/C++ project. It creates a `CMakeLists.txt`, an `include/` folder and a `src/` folder with `main.cpp` and a simple hello world program in it. Super helpful to skip cmake boilerplate.

```bash
cnew myproject
cd myproject
crun
```

![cnew creating a project](Screenshots/Cnew.png)

## crun
Lets you run your code if it's run from a folder where `CMakeLists.txt` exists. It runs `cmake -B build` and `cmake --build build`, and then runs the executable.

```bash
crun              # build and run
crun -q           # don't show the cmake output
crun -f           # remove the build/ folder first
crun release      # or debug
crun -- hello     # pass "hello" to your program
crun clean        # just delete build/
```

![crun building and running a project](Screenshots/Crun.png)

## Installation (MacOS)

```bash
curl -L https://github.com/Chetan-boi/Binaries/releases/latest/download/binaries-macos.tar.gz | tar xz
./cnew myproject && cd myproject
./crun
```


# How it works

## cnew

