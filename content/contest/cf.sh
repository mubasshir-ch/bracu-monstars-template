#!/bin/bash
code=$1
g++ --std=c++23 -DLOCAL -Wall -Wextra -Wshadow -O2 -lm -g -fsanitize=address,undefined -o $code ${code}.cpp && ./$code
