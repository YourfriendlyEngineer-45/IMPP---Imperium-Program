#!/bin/bash
set -e
./impp compiler.c$
mv out compiler_bin
./compiler_bin app.c$
clang++ -std=c++20 out_app.cpp -o app
echo "Build done"
./app
