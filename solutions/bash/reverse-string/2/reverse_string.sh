#!/usr/bin/env bash

s=$1
out=""

for (( i = 0; i < ${#s}; i++ )); do
    out=${s:i:1}$out
done

printf '%s\n' "$out"
