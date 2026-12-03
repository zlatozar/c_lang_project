# Every recipe calls a CMake preset (see CMakePresets.json).

# List the recipes
default:
    @just --list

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

# Debug build with plain malloc, AddressSanitizer and UndefinedBehaviorSanitizer, then the tests
asan:
    cmake --preset asan
    cmake --build --preset asan
    ctest --preset asan

# Run the program
run: build
    build/debug/src/bin/c-lang-project

# Reformat the sources with astyle (tools-setup/astylerc)
format:
    astyle --recursive "src/libs/*.c,*.h" "src/bin/*.c,*.h" --verbose --options=tools-setup/astylerc

# Static analysis with the compiler flags from compile_commands.json
cppcheck:
    @cmake --preset debug > /dev/null
    cppcheck --project=build/debug/compile_commands.json --enable=all --check-level=exhaustive \
        --inline-suppr --quiet --suppressions-list=tools-setup/cppcheck.supp \
        -i src/ext-libs -i src/bin/paradigms/tiny_c --error-exitcode=1

# Use the project's git hooks: format and cppcheck on commit, tests on push
hooks:
    git config core.hooksPath tools-setup/git-hooks

# API documentation in Docs/api/html (needs Doxygen)
docs: build
    cmake --build --preset debug --target docs

# Fetch greatest and doxygen-awesome-css at the commits this repo records
submodules:
    git submodule update --init --recursive

# Move submodules to the newest upstream commit; review, then commit the new pointers
submodules-upgrade:
    git submodule update --init --recursive --remote
    git submodule status

# Remove all build output
clean:
    rm -rf build compile_commands.json
