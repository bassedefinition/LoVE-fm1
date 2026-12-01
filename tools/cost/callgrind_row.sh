#!/bin/sh
# One bench's callgrind file -> a Markdown row (instructions a block, the device's CPU estimate) and the functions
# that cost the most, inclusive.   callgrind_row.sh LABEL FILE BLOCKS
set -eu
L=$1 F=$2 N=$3
callgrind_annotate --inclusive=yes --threshold=99 "$F" > "$F.txt"
TOT=$(grep "PROGRAM TOTALS" "$F.txt" | head -1 | awk '{gsub(",","",$1); print $1}')
awk -v l="$L" -v t="$TOT" -v n="$N" 'BEGIN { b = t / n; printf "| %s | %d | %.1f%% |\n", l, b, b * 2.1 / 522449 * 100 }' >> rows.md
{
  echo "### $L"; echo; echo '```'
  grep -E "^ *[0-9,]+ \(" "$F.txt" | grep -v "PROGRAM TOTALS" | head -40 |
    awk -v n="$N" '{ x = $1; gsub(",", "", x); $1 = ""; $2 = ""; printf "%9d a block %s\n", x / n, $0 }'
  echo '```'; echo
} >> detail.md
