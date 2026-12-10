#!/usr/bin/env bash

s=$1
out=""
len=${#s}

for (( i = 0; i < len; i++ )); do
    out=${s:i:1}$out
done

printf '%s\n' "$out"
