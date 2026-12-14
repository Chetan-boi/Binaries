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
```

![crun building and running a project](Screenshots/Crun.png)

## Installation (MacOS)

```bash
curl -L https://github.com/Chetan-boi/Binaries/releases/latest/download/binaries-macos.tar.gz | tar xz
./cnew myproject && cd myproject
../crun
```


# How it works

## cnew
When you run `cnew <name>`, it checks if a folder with that name already exists so it doesn't overwrite anything. 
Then it sets up the project layout.
It creates `<name>/src` and `<name>/include`.
Then it creates a hardocded template from `contents.hpp`, swaps out `@NAME@` for project name and writes it to the root.

For CMAKE File API query, it creates `build/.cmake/api/v1/query/codemodel-v2` as an empty file. This tells CMake to spit out JSON metadata about build targets the time it configuers.
This is also how `crun` firgures out where the compiled binary is.

It also drops a basic Hello World template into `src/main.cpp`.

## crun
`crun` needs a `CMakeLists.txt` in the folder you're in, so it checks for that first. Then it builds your project. It only runs `cmake -B build` again when it has to, like the first time, or when you use `-f`, `debug` or `release`.

After building, it has to find your program, which can have any name and be anywhere inside `build/`. CMake writes that down in JSON files in `build/.cmake/api/v1/reply`, because of the empty `codemodel-v2` file from before. `crun` reads those, picks the first target that is an `EXECUTABLE` and runs it with whatever you put after `--`.
