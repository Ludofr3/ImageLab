#!/usr/bin/env bash

set -euo pipefail

PROJECT_ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$PROJECT_ROOT/build"
DEBUG_BUILD_DIR="$PROJECT_ROOT/build-debug"
TEST_BUILD_DIR="$PROJECT_ROOT/build-tests"

usage() {
  cat <<'EOF'
Usage: ./run.sh <action>

Actions:
  run,     --run,     -r   Configure, build incrementally, then launch ImageLab
  build,   --build,   -b   Configure and build ImageLab
  debug,   --debug,   -d   Build a Debug version and launch it in gdb
  test,    --test,    -t   Build and run the test suite
  help,    --help,    -h   Show this help

Examples:
  ./run.sh run
  ./run.sh --build
  ./run.sh -d
  ./run.sh test
EOF
}

fail() {
  printf 'Error: %s\n' "$*" >&2
  exit 1
}

configure_and_build() {
  local build_dir="$1"
  shift

  cmake -S "$PROJECT_ROOT" -B "$build_dir" "$@"
  cmake --build "$build_dir" --parallel
}

run_app() {
  configure_and_build "$BUILD_DIR" -DBUILD_TESTING=OFF
  exec "$BUILD_DIR/imagelab"
}

build_app() {
  configure_and_build "$BUILD_DIR" -DBUILD_TESTING=OFF
}

debug_app() {
  command -v gdb >/dev/null 2>&1 || fail "gdb est requis pour l'action debug."
  configure_and_build "$DEBUG_BUILD_DIR" -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=OFF
  exec gdb --args "$DEBUG_BUILD_DIR/imagelab"
}

run_tests() {
  configure_and_build "$TEST_BUILD_DIR" -DBUILD_TESTING=ON
  ctest --test-dir "$TEST_BUILD_DIR" --output-on-failure
}

if (($# != 1)); then
  usage >&2
  exit 2
fi

case "$1" in
  run|--run|-r)
    cd "$PROJECT_ROOT"
    run_app
    ;;
  build|--build|-b)
    build_app
    ;;
  debug|--debug|-d)
    cd "$PROJECT_ROOT"
    debug_app
    ;;
  test|tests|--test|--tests|-t)
    run_tests
    ;;
  help|--help|-h)
    usage
    ;;
  *)
    usage >&2
    fail "action inconnue: $1"
    ;;
esac
