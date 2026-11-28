#!/bin/bash

while getopts ":b:d:a:r" opt; do
  case $opt in
    b)
      rm -rf build/ & cmake -S . -B build && cmake --build build
      ;;
    d)

      #rm -rf build-debug/ & cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug && cmake --build build-debug && gdb --args ./build-debug/imagelab
      cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug && cmake --build build-debug && gdb --args ./build-debug/imagelab
      ;;
    a)
      rm -rf build-asan/ & cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined" && cmake --build build-asan && ./build-asan/imagelab
      ;;
    r)
      cmake --build build && ./build/imagelab
      ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      ;;
  esac
done

