#!/usr/bin/env bash

product=1
selector="tail"

if [ "$1" = "-l" ]; then
    selector="head"
fi

ids="$(
    sort | \
    uniq -c | \
    sort -n | \
    $selector -n 3 | \
    while read -r -a count_id_pair; do
        echo "${count_id_pair[1]}"
    done
)"

for item_id in $ids; do
    product=$((product * item_id))
done

echo "$product"
