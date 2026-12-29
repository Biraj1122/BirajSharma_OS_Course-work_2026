#!/bin/bash

set -u

cd "$(dirname "$0")" || exit 1

results="../Results/Lab_7"

mkdir -p "$results"

output="$results/deadlock_trials.csv"
raw="$results/deadlock_raw.txt"

echo "Trial,Method,Exit_Code,Status" > "$output"

{
    date --iso-8601=seconds
    uname -r
    gcc --version | head -n 1
    echo "Processors: $(nproc)"
    echo "Timeout: 10 seconds"
} > "$raw"

for trial in {1..5}
do
    for method in deadlock resource_ordering
    do
        echo "Running trial $trial: $method"

        result=$(timeout 10s ./build/"$method" 2>&1)
        code=$?

        if [ "$code" -eq 124 ]
        then
            status="Timeout"
        elif [ "$code" -eq 0 ]
        then
            status="Completed"
        else
            status="Error"
        fi

        {
            echo "Trial: $trial"
            echo "Method: $method"
            echo "$result"
            echo "Exit code: $code"
            echo "Status: $status"
            echo "----------------------------"
        } >> "$raw"

        echo "$trial,$method,$code,$status" >> "$output"

    done
done

echo "All experimental trials completed."
