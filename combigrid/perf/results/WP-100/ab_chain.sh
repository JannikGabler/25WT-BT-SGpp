#!/bin/bash
# WP-100: chain of A/B runs (lines "A B NAME FILTER [extra args]"), one after another on an idle machine.
cd "$(dirname "$0")/../../../.."
while read -r a b name filter extra; do
  [ -z "$a" ] && continue
  until awk '{exit !($1<1.0)}' /proc/loadavg; do sleep 5; done
  echo "=== $name: $a vs $b ($filter $extra)"
  python3 combigrid/perf/scripts/perf.py ab e2e "$a" "$b" --filter "$filter" $extra \
    --save combigrid/perf/results/WP-100 --name "$name" 2>&1 | grep -E "Sum of medians|WARN|error|Error" 
  grep -E "\| total \|" combigrid/perf/results/WP-100/$name.md | awk -F'|' '{printf "  %-34s %s %s\n", $2, $6, $7}'
done < "$1"
