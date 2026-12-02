#!/bin/sh

sort ./input.txt | uniq -c | sort -r | head -n3 | awk 'BEGIN {s=1} {s*=$2} END {print s}'
sort ./input.txt | uniq -c | sort | head -n3 | awk 'BEGIN {s=1} {s*=$2} END {print s}'
