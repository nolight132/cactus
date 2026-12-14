
# Don't print commands before running them
set quiet

default:
    just --list --unsorted

name := "cactus"

build: (_setup "debug" "--buildtype=debug")
    ninja -C build/debug --quiet

release: (_setup "release" "--buildtype=release")
    ninja -C build/release --quiet

run *args: build
    ./build/debug/{{name}} {{args}}

asan *args: (_setup "asan" "--buildtype=debug -Db_sanitize=address,undefined -Db_lundef=false")
    ninja -C build/asan --quiet
    ./build/asan/{{name}} {{args}}

[linux]
valgrind *args: build
    valgrind -q --leak-check=full --error-exitcode=1 ./build/debug/{{name}} {{args}}

[linux]
debug *args: build
    gdb -q --args ./build/debug/{{name}} {{args}}

[macos]
debug *args: build
    lldb -- ./build/debug/{{name}} {{args}}

test: build
    meson test -C build/debug --quiet

fmt:
    clang-format -i src/*.c $(ls src/*.h 2>/dev/null)

clean:
    rm -rf build

_setup flavour *opts:
    [ -d build/{{flavour}}/meson-info ] || { out=$(meson setup build/{{flavour}} {{opts}} 2>&1) || { echo "$out"; exit 1; }; }
