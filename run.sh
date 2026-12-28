#!/bin/sh
set -e
gcc -O3 -o bb356 bb356.c
gcc -O3 -o alt356 alt356.c
nice -n 10 ./bb356 42 541
nice -n 10 ./bb356 43 569
nice -n 10 ./alt356 43 569
python3 verify.py
echo "RUN.SH ALL CHECKS PASS"
