#!/bin/bash

set -u

cd "$(dirname "$0")" || exit 1

results="../Results/Lab_7"

output="$results/ordering_validation.csv"
raw="$results/ordering_validation_raw.txt"

echo "Trial,Elapsed_ms,Exit_Code,Status" > "$output"

{
    date --iso-8601=seconds
    echo "Timeout threshold: 30 seconds"
    echo "Method: Resource ordering"
} > "$raw"

for trial in {1..5}
do
    echo "Running validation trial $trial"

    start=$(date +%s%N)

    result=$(timeout 30s ./build/resource_ordering 2>&1)
    code=$?

    end=$(date +%s%N)

    elapsed=$(( (end - start) / 1000000 ))

    if [ "$code" -eq 0 ]
    then
        status="Completed"
    elif [ "$code" -eq 124 ]
    then
        status="Timeout"
    else
        status="Error"
    fi

    {
        echo "Trial: $trial"
        echo "$result"
        echo "Elapsed time: $elapsed ms"
        echo "Exit code: $code"
        echo "Status: $status"
        echo "--------------------------"
    } >> "$raw"

    echo "$trial,$elapsed,$code,$status" >> "$output"

done

echo "Validation completed."
