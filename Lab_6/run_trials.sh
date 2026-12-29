#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")"

results="../Results/Lab_6"
mkdir -p "$results"

output="$results/counter_trials.csv"
raw="$results/counter_raw.txt"

echo "Trial,Method,Expected,Actual,Difference" > "$output"

{
    date --iso-8601=seconds
    uname -r
    gcc --version | head -n 1
    echo "Processors: $(nproc)"
} > "$raw"

for trial in {1..10}
do
    for method in unlocked mutex
    do
        result=$(./build/counter_"$method")

        {
            echo "Trial $trial - $method"
            echo "$result"
            echo "-------------------------"
        } >> "$raw"

        expected=$(echo "$result" |
            awk '/Expected counter:/ {print $3}')

        actual=$(echo "$result" |
            awk '/Actual counter:/ {print $3}')

        difference=$(echo "$result" |
            awk '/Difference:/ {print $2}')

        if [[ ! "$expected" =~ ^[0-9]+$ ||
              ! "$actual" =~ ^-?[0-9]+$ ||
              ! "$difference" =~ ^-?[0-9]+$ ]]
        then
            echo "Invalid experimental output"
            exit 1
        fi

        if (( expected != 2000000 ||
              expected - actual != difference ))
        then
            echo "Inconsistent experimental output"
            exit 1
        fi

        echo "$trial,$method,$expected,$actual,$difference" >> "$output"

    done
done

echo "Experimental trials completed."
echo "Results saved in $output"
echo "Raw observations saved in $raw"
