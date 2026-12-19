#!/bin/bash

set -euo pipefail

cd "$(dirname "$0")/.."

result_dir="results/final_$(date +%Y%m%d_%H%M%S)"

mkdir -p "$result_dir"

for fs in 100 200 1000; do

    sample_count=$((fs * 10))

    config="$result_dir/config_${fs}hz.conf"

    cat > "$config" <<EOF
fs $fs
sampleCount $sample_count
queueCapacity 64
usefulFrequency 5
noiseFrequency 30
noiseAmplitude 0.3
cutoffFrequency 10
firWindow 3
EOF

    for run in 1 2 3; do

        echo "Benchmark: ${fs} Hz, run ${run}"

        prefix="$result_dir/benchmark_${fs}hz_run${run}"

        ./build-release/linux_threaded "$config" "$prefix" > /dev/null

        grep -E '^(Processed samples|Dropped samples|Deadline misses|CPU usage):' "$prefix.txt"

        echo ""

    done

done

echo "Results saved in: $result_dir"