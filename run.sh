#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
cc -O2 -o alt_verify alt_verify.c
./alt_verify witness.txt
