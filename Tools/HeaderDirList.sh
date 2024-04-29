#!/bin/bash

header_files=$(find $1 -type f -name '*.hpp' -exec dirname '{}' \; | sort | uniq)

header_dirs=()
hi=0

for i in ${header_files[@]}; do
    header_dirs[$hi]=${i:2}
    hi=$((hi + 1))
done

header_dirs_list_file=".header_dirs.txt"

true > $header_dirs_list_file

for i in ${header_dirs[@]}; do
    echo "-I$i"
    echo "-I$i" >> $header_dirs_list_file
done
