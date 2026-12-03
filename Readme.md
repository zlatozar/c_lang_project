## C project template

### Needed tools

- git
- a C23 compiler (GCC 14+ or Clang 18+)
- CMake 3.24+ and Ninja
- [just](https://github.com/casey/just)
- lex/yacc
- cppcheck and astyle (`brew install cppcheck astyle` on macOS)
- fortune

### Build

```text
$ just submodules          # fetch greatest and doxygen-awesome-css at the pinned versions
$ just submodules-upgrade  # move them to the newest upstream commit, then commit the change
$ just build               # debug preset; links compile_commands.json to the root
$ just test                # all tests; `just test lang`, or `just test` inside src/libs/lang, runs one library
$ just asan                # debug build with AddressSanitizer, UBSan and plain malloc
$ just release             # optimized build without DEBUG
$ just format              # reformat the sources with astyle
$ just cppcheck            # static analysis; fails on any finding
$ just hooks               # once per clone: format and cppcheck before a commit, tests before a push
$ just --list
```

Each recipe calls a preset from `CMakePresets.json`, so plain CMake works too:

```text
$ cmake --preset debug && cmake --build --preset debug && ctest --preset debug
```

CMake writes the [compilation database](https://sarcasm.github.io/notes/dev/compilation-database.html)
to `build/<preset>/compile_commands.json`.

### Dependencies

#### Unit Testing

[greatest](https://github.com/silentbicycle/greatest)

#### Protothreads (co-routines)

[pt.h](http://dunkels.com/adam/pt/)

### Tools

1. [Doxygen](https://www.doxygen.nl/index.html), with the [doxygen-awesome-css](https://github.com/jothepro/doxygen-awesome-css) theme <br/>
2. Cppcheck _(use linux package)_               <br/>
3. [AStyle](http://astyle.sourceforge.net/)
