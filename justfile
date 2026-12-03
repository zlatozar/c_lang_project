# Every recipe calls a CMake preset (see CMakePresets.json).

default: build

# Configure and build the debug preset; link compile_commands.json for editors
build:
    cmake --preset debug
    cmake --build --preset debug
    ln -sf build/debug/compile_commands.json compile_commands.json

# The library whose directory you are in (src/libs/<library>/...), or "" anywhere else
current_library := replace_regex(invocation_directory(), '^(?:.*/src/libs/([^/]+).*|.*)$', '${1}')

# Run the tests of the library you are in, of one label (just test lang | program), or all
test label=current_library: build
    ctest --preset debug {{ if label != "" { "-L " + label } else { "" } }}

# Optimized build without DEBUG, then the tests
release:
    cmake --preset release
    cmake --build --preset release
    ctest --preset release

# Debug build with AddressSanitizer and UndefinedBehaviorSanitizer, then the tests
asan:
    cmake --preset asan
    cmake --build --preset asan
    ctest --preset asan

# Run the program
run: build
    build/debug/src/bin/c-lang-project

# Compile every public header by itself
headers:
    tools-setup/check_headers.sh

format:
    astyle --recursive "src/libs/*.c,*.h" "src/bin/*.c,*.h" --verbose --options=tools-setup/astylerc

cppcheck:
    cppcheck --language=c --std=c17 --enable=all --quiet --suppressions-list=tools-setup/cppcheck.supp src/libs src/bin --error-exitcode=1

# API documentation in Docs/api/html (needs Doxygen)
docs: build
    cmake --build --preset debug --target docs

submodules:
    git submodule update --init --recursive

clean:
    rm -rf build compile_commands.json
