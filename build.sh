#!/bin/bash

rootDir=$(pwd)
buildDir=$rootDir/build/

(
    cd "$rootDir" && \
    cmake . -B "$buildDir" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && \
    cmake --build "$buildDir"
)
